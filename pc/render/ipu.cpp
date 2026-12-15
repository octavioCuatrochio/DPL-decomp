// IPU intra decode (FDEC 0 / FDEC 8 / IDEC with CSC to RGB32), see ipu.h. The frame starts with one flag byte
// (MovieFrame::startFrameDma: IPU_CTRL = (flags & 0xfb) << 16, i.e. bits 0-1 intra DC precision, 4 alternate scan,
// 5 intra VLC format, 6 q scale type, 7 MPEG-1; bit 2 = IDEC DTD), then macroblocks as IDEC reads them: macroblock
// type, [dct_type], [quantiser_scale_code], 6 blocks (DC size/differential, AC run/level), each later macroblock
// preceded by its address increment, until a start code. IDEC starts with quantiser_scale_code 1. The quantiser
// matrix is the MPEG default intra matrix (sceIpuInit's SETIQ); thresholds 0 (alpha 0x80 everywhere).
#include "ipu.h"
#include "../rt/sys_alloc.h"

#include <cmath>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace ipu {
namespace {

struct Bits {
	const uint8_t *p;
	uint32_t size;
	uint64_t pos = 0;   // in bits
	uint32_t peek(int n) const {   // n <= 32; past the end reads zeros
		uint64_t v = 0;
		uint64_t byte = pos >> 3;
		for (int i = 0; i < 5; i++) v = (v << 8) | (byte + i < size ? p[byte + i] : 0);
		v <<= 24;   // 40 bits at the top of 64
		v <<= (pos & 7);
		return (uint32_t)(v >> (64 - n));
	}
	void skip(int n) { pos += (uint64_t)n; }
	uint32_t get(int n) { uint32_t v = peek(n); skip(n); return v; }
	bool done() const { return (pos >> 3) >= size; }
};

// variable length code table: "code bits" (spaces ignored) -> value
struct Vlc {
	std::unordered_map<uint32_t, int> map;   // (len << 24) | code
	int maxLen = 0;
	void add(const char *code, int value) {
		uint32_t c = 0;
		int len = 0;
		for (const char *s = code; *s; s++) {
			if (*s == ' ') continue;
			c = (c << 1) | (uint32_t)(*s == '1');
			len++;
		}
		map[(uint32_t)len << 24 | c] = value;
		if (len > maxLen) maxLen = len;
	}
	int decode(Bits &b) const {
		for (int len = 1; len <= maxLen; len++) {
			auto it = map.find((uint32_t)len << 24 | b.peek(len));
			if (it != map.end()) { b.skip(len); return it->second; }
		}
		return -1;
	}
};

constexpr int kEob = -2, kEsc = -3;
inline int rl(int run, int level) { return run << 8 | level; }

const uint8_t kZigzag[64] = {0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20,
		13, 6, 7, 14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31, 39,
		46, 53, 60, 61, 54, 47, 55, 62, 63};
const uint8_t kAlternate[64] = {0, 8, 16, 24, 1, 9, 2, 10, 17, 25, 32, 40, 48, 56, 57, 49, 41, 33, 26, 18, 3, 11, 4, 12, 19,
		27, 34, 42, 50, 58, 35, 43, 51, 59, 20, 28, 5, 13, 6, 14, 21, 29, 36, 44, 52, 60, 37, 45, 53, 61, 22, 30, 7, 15, 23,
		31, 38, 46, 54, 62, 39, 47, 55, 63};
const uint8_t kIntraMatrix[64] = {8, 16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37, 19, 22, 26, 27, 29, 34, 34,
		38, 22, 22, 26, 27, 29, 34, 37, 40, 22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58, 26, 27, 29, 34,
		38, 46, 56, 69, 27, 29, 35, 38, 46, 56, 69, 83};
const uint8_t kNonLinearQ[32] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 16, 18, 20, 22, 24, 28, 32, 36, 40, 44, 48, 52, 56,
		64, 72, 80, 88, 96, 104, 112};

struct Tables {
	Vlc mba, mbType, dcLuma, dcChroma, ac0, ac1;
	Tables() {
		// B.1 macroblock_address_increment
		const char *mbaCodes[] = {"1", "011", "010", "0011", "0010", "00011", "00010", "0000111", "0000110", "00001011",
				"00001010", "00001001", "00001000", "00000111", "00000110", "0000010111", "0000010110", "0000010101",
				"0000010100", "0000010011", "0000010010", "00000100011", "00000100010", "00000100001", "00000100000",
				"00000011111", "00000011110", "00000011101", "00000011100", "00000011011", "00000011010", "00000011001",
				"00000011000"};
		for (int i = 0; i < 33; i++) mba.add(mbaCodes[i], i + 1);
		mba.add("00000001000", 100);   // escape: +33
		mba.add("00000001111", 0);     // stuffing (MPEG-1)
		// B.2 macroblock_type, I pictures: bit 0 intra, bit 1 quant
		mbType.add("1", 1);
		mbType.add("01", 3);
		// B.12 / B.13 dct_dc_size
		const char *l[] = {"100", "00", "01", "101", "110", "1110", "11110", "111110", "1111110", "11111110", "111111110", "111111111"};
		const char *c[] = {"00", "01", "10", "110", "1110", "11110", "111110", "1111110", "11111110", "111111110", "1111111110", "1111111111"};
		for (int i = 0; i < 12; i++) { dcLuma.add(l[i], i); dcChroma.add(c[i], i); }
		// B.14 DCT coefficients table zero (sign bit not included); "10" EOB, "11" (0,1) after the first coefficient
		struct E { const char *code; int run, level; };
		const E shared[] = {   // identical in both tables (codes from 0000 0001 ... on)
			{"0000 0001 1101", 0, 8}, {"0000 0001 1000", 0, 9}, {"0000 0001 0011", 0, 10}, {"0000 0001 0000", 0, 11},
			{"0000 0001 1011", 1, 5}, {"0000 0001 0100", 2, 4}, {"0000 0001 1100", 3, 3}, {"0000 0001 0010", 4, 3},
			{"0000 0001 1110", 6, 2}, {"0000 0001 0101", 7, 2}, {"0000 0001 0001", 8, 2}, {"0000 0001 1111", 17, 1},
			{"0000 0001 1010", 18, 1}, {"0000 0001 1001", 19, 1}, {"0000 0001 0111", 20, 1}, {"0000 0001 0110", 21, 1},
			{"0000 0000 1101 0", 0, 12}, {"0000 0000 1100 1", 0, 13}, {"0000 0000 1100 0", 0, 14}, {"0000 0000 1011 1", 0, 15},
			{"0000 0000 1011 0", 1, 6}, {"0000 0000 1010 1", 1, 7}, {"0000 0000 1010 0", 2, 5}, {"0000 0000 1001 1", 3, 4},
			{"0000 0000 1001 0", 5, 3}, {"0000 0000 1000 1", 9, 2}, {"0000 0000 1000 0", 10, 2}, {"0000 0000 1111 1", 22, 1},
			{"0000 0000 1111 0", 23, 1}, {"0000 0000 1110 1", 24, 1}, {"0000 0000 1110 0", 25, 1}, {"0000 0000 1101 1", 26, 1},
			{"0000 0000 0111 11", 0, 16}, {"0000 0000 0111 10", 0, 17}, {"0000 0000 0111 01", 0, 18}, {"0000 0000 0111 00", 0, 19},
			{"0000 0000 0110 11", 0, 20}, {"0000 0000 0110 10", 0, 21}, {"0000 0000 0110 01", 0, 22}, {"0000 0000 0110 00", 0, 23},
			{"0000 0000 0101 11", 0, 24}, {"0000 0000 0101 10", 0, 25}, {"0000 0000 0101 01", 0, 26}, {"0000 0000 0101 00", 0, 27},
			{"0000 0000 0100 11", 0, 28}, {"0000 0000 0100 10", 0, 29}, {"0000 0000 0100 01", 0, 30}, {"0000 0000 0100 00", 0, 31},
			{"0000 0000 0011 000", 0, 32}, {"0000 0000 0010 111", 0, 33}, {"0000 0000 0010 110", 0, 34}, {"0000 0000 0010 101", 0, 35},
			{"0000 0000 0010 100", 0, 36}, {"0000 0000 0010 011", 0, 37}, {"0000 0000 0010 010", 0, 38}, {"0000 0000 0010 001", 0, 39},
			{"0000 0000 0010 000", 0, 40}, {"0000 0000 0011 111", 1, 8}, {"0000 0000 0011 110", 1, 9}, {"0000 0000 0011 101", 1, 10},
			{"0000 0000 0011 100", 1, 11}, {"0000 0000 0011 011", 1, 12}, {"0000 0000 0011 010", 1, 13}, {"0000 0000 0011 001", 1, 14},
			{"0000 0000 0001 0011", 1, 15}, {"0000 0000 0001 0010", 1, 16}, {"0000 0000 0001 0001", 1, 17}, {"0000 0000 0001 0000", 1, 18},
			{"0000 0000 0001 0100", 6, 3}, {"0000 0000 0001 1010", 11, 2}, {"0000 0000 0001 1001", 12, 2}, {"0000 0000 0001 1000", 13, 2},
			{"0000 0000 0001 0111", 14, 2}, {"0000 0000 0001 0110", 15, 2}, {"0000 0000 0001 0101", 16, 2}, {"0000 0000 0001 1111", 27, 1},
			{"0000 0000 0001 1110", 28, 1}, {"0000 0000 0001 1101", 29, 1}, {"0000 0000 0001 1100", 30, 1}, {"0000 0000 0001 1011", 31, 1},
		};
		const E zero[] = {
			{"11", 0, 1}, {"011", 1, 1}, {"0100", 0, 2}, {"0101", 2, 1}, {"0010 1", 0, 3}, {"0011 1", 3, 1}, {"0011 0", 4, 1},
			{"0001 10", 1, 2}, {"0001 11", 5, 1}, {"0001 01", 6, 1}, {"0001 00", 7, 1}, {"0000 110", 0, 4}, {"0000 100", 2, 2},
			{"0000 111", 8, 1}, {"0000 101", 9, 1}, {"0010 0110", 0, 5}, {"0010 0001", 0, 6}, {"0010 0101", 1, 3},
			{"0010 0100", 3, 2}, {"0010 0111", 10, 1}, {"0010 0011", 11, 1}, {"0010 0010", 12, 1}, {"0010 0000", 13, 1},
			{"0000 0010 10", 0, 7}, {"0000 0011 00", 1, 4}, {"0000 0010 11", 2, 3}, {"0000 0011 11", 4, 2},
			{"0000 0010 01", 5, 2}, {"0000 0011 10", 14, 1}, {"0000 0011 01", 15, 1}, {"0000 0010 00", 16, 1},
		};
		// B.15 DCT coefficients table one (intra_vlc_format 1)
		const E one[] = {
			{"10", 0, 1}, {"010", 1, 1}, {"110", 0, 2}, {"0010 1", 2, 1}, {"0111", 0, 3}, {"0011 1", 3, 1}, {"0001 10", 4, 1},
			{"0011 0", 1, 2}, {"0001 11", 5, 1}, {"0000 110", 6, 1}, {"0000 100", 7, 1}, {"1110 0", 0, 4}, {"0000 111", 2, 2},
			{"0000 101", 8, 1}, {"1111 000", 9, 1}, {"1110 1", 0, 5}, {"0001 01", 0, 6}, {"1111 001", 1, 3},
			{"0010 0110", 3, 2}, {"1111 010", 10, 1}, {"0010 0001", 11, 1}, {"0010 0101", 12, 1}, {"0010 0100", 13, 1},
			{"0001 00", 0, 7}, {"0010 0111", 1, 4}, {"1111 1100", 2, 3}, {"1111 1101", 4, 2}, {"0000 0010 0", 5, 2},
			{"0000 0010 1", 14, 1}, {"0000 0011 1", 15, 1}, {"0000 0011 01", 16, 1}, {"1111 011", 0, 8}, {"1111 100", 0, 9},
			{"0010 0011", 0, 10}, {"0010 0010", 0, 11}, {"0010 0000", 1, 5}, {"0000 0011 00", 2, 4},
			{"1111 1010", 0, 12}, {"1111 1011", 0, 13}, {"1111 1110", 0, 14}, {"1111 1111", 0, 15},
		};
		// codes with the sign bit appended: both signs
		auto addSigned = [](Vlc &t, const E &e) {
			std::string s0 = std::string(e.code) + "0", s1 = std::string(e.code) + "1";
			t.add(s0.c_str(), rl(e.run, e.level));
			t.add(s1.c_str(), -rl(e.run, e.level) - 1000000);   // negative marker
		};
		for (const E &e : zero) addSigned(ac0, e);
		for (const E &e : one) addSigned(ac1, e);
		for (const E &e : shared) {
			addSigned(ac0, e);
			bool inOne = false;   // table one overrides a few 12/13-bit codes? (no: shared codes start 0000 0001 / 0000 0000)
			(void)inOne;
			addSigned(ac1, e);
		}
		ac0.add("10", kEob);
		ac0.add("0000 01", kEsc);
		ac1.add("0110", kEob);
		ac1.add("0000 01", kEsc);
	}
};

const Tables &tables() { static Tables t; return t; }

struct Decoder {
	Bits b;
	int idp = 0, qst = 0, ivf = 0, mpeg1 = 0, dtd = 0;
	const uint8_t *scan = kZigzag;
	int qsc = 1;
	int pred[3] = {0, 0, 0};

	void reset_pred() { pred[0] = pred[1] = pred[2] = 128 << idp; }

	bool block(int cc, float out[64]) {
		const Tables &T = tables();
		int coef[64];
		memset(coef, 0, sizeof coef);
		int size = (cc == 0 ? T.dcLuma : T.dcChroma).decode(b);
		if (size < 0) return false;
		int diff = 0;
		if (size) {
			int bits = (int)b.get(size);
			diff = bits < (1 << (size - 1)) ? bits - (1 << size) + 1 : bits;
		}
		pred[cc] += diff;
		coef[0] = pred[cc] << (3 - idp);
		int qs = qst ? kNonLinearQ[qsc] : qsc * 2;
		int sum = coef[0];
		const Vlc &ac = ivf ? T.ac1 : T.ac0;
		for (int i = 0;;) {
			int v = ac.decode(b);
			if (v == kEob) break;
			int run, level;
			if (v == kEsc) {
				run = (int)b.get(6);
				if (mpeg1) {
					level = (int8_t)b.get(8);
					if (level == 0) level = (int)b.get(8);
					else if (level == -128) level = (int)b.get(8) - 256;
				} else {
					level = (int)b.get(12);
					if (level & 0x800) level -= 0x1000;
				}
			} else if (v == -1) {
				return false;
			} else if (v < 0) {
				v = -(v + 1000000);
				run = v >> 8;
				level = -(v & 0xff);
			} else {
				run = v >> 8;
				level = v & 0xff;
			}
			i += run + 1;
			if (i > 63) return false;
			int pos = scan[i];
			int mag = level < 0 ? -level : level;
			int val;
			if (mpeg1) {
				val = (mag * qs * kIntraMatrix[pos]) >> 4;
				if (val && !(val & 1)) val -= 1;   // oddification toward zero
			} else {
				val = (mag * qs * kIntraMatrix[pos]) >> 4;
			}
			if (level < 0) val = -val;
			if (val > 2047) val = 2047;
			if (val < -2048) val = -2048;
			coef[pos] = val;
			sum += val;
		}
		if (!mpeg1 && !(sum & 1)) coef[63] ^= 1;   // mismatch control
		// inverse DCT (separable, float)
		static float cosT[8][8];
		static bool init = false;
		if (!init) {
			for (int x = 0; x < 8; x++)
				for (int u = 0; u < 8; u++)
					cosT[x][u] = (u == 0 ? std::sqrt(0.125f) : 0.5f) * std::cos((2 * x + 1) * u * 3.14159265358979f / 16.0f);
			init = true;
		}
		float tmp[64];
		for (int y = 0; y < 8; y++)
			for (int u = 0; u < 8; u++) {
				float s = 0;
				for (int v = 0; v < 8; v++) s += cosT[y][v] * (float)coef[v * 8 + u];
				tmp[y * 8 + u] = s;
			}
		for (int y = 0; y < 8; y++)
			for (int x = 0; x < 8; x++) {
				float s = 0;
				for (int u = 0; u < 8; u++) s += cosT[x][u] * tmp[y * 8 + u];
				out[y * 8 + x] = s;
			}
		return true;
	}
};

inline uint8_t clamp8(float v) { int i = (int)std::lround(v); return (uint8_t)(i < 0 ? 0 : i > 255 ? 255 : i); }

}  // namespace

bool decode_frame(const uint8_t *data, uint32_t size, int w, int h, uint32_t *rgba) {
	pcrt::SysHeapScope sysHeap;   // the VLC tables and temporaries: not in the game arena
	if (!data || w <= 0 || h <= 0 || (w & 15) || (h & 15)) return false;
	Decoder d;
	d.b = Bits{data, size};
	uint32_t flags = d.b.get(8);
	d.idp = flags & 3;
	d.dtd = (flags >> 2) & 1;
	d.scan = (flags & 0x10) ? kAlternate : kZigzag;
	d.ivf = (flags >> 5) & 1;
	d.qst = (flags >> 6) & 1;
	d.mpeg1 = (flags >> 7) & 1;
	d.reset_pred();
	const Tables &T = tables();
	const int mbw = w / 16, total = mbw * (h / 16);
	int mb = 0;
	bool ok = true;
	while (mb < total) {
		int type = T.mbType.decode(d.b);
		if (type < 0) { ok = false; break; }
		int dctType = 0;
		if (d.dtd) dctType = (int)d.b.get(1);
		if (type & 2) d.qsc = (int)d.b.get(5);
		float blk[6][64];
		for (int k = 0; k < 6 && ok; k++) ok = d.block(k < 4 ? 0 : k - 3, blk[k]);
		if (!ok) break;
		// YCbCr 4:2:0 -> RGB (IPU CSC), alpha 0x80
		const int mx = mb % mbw, my = mb / mbw;
		for (int y = 0; y < 16; y++)
			for (int x = 0; x < 16; x++) {
				int bi, by;
				if (dctType) { bi = (x >> 3) + ((y & 1) << 1); by = y >> 1; }
				else { bi = (x >> 3) + ((y >> 3) << 1); by = y & 7; }
				float Y = blk[bi][by * 8 + (x & 7)];
				float Cb = blk[4][(y >> 1) * 8 + (x >> 1)] - 128.0f, Cr = blk[5][(y >> 1) * 8 + (x >> 1)] - 128.0f;
				Y = (float)clamp8(Y);
				Cb = (float)clamp8(Cb + 128.0f) - 128.0f;
				Cr = (float)clamp8(Cr + 128.0f) - 128.0f;
				float yy = 1.164f * (Y - 16.0f);
				uint8_t r = clamp8(yy + 1.596f * Cr), g = clamp8(yy - 0.391f * Cb - 0.813f * Cr), bl = clamp8(yy + 2.018f * Cb);
				rgba[(size_t)(my * 16 + y) * w + mx * 16 + x] = r | g << 8 | bl << 16 | 0x80u << 24;
			}
		mb++;
		if (mb >= total) break;
		if (d.b.peek(23) == 0) break;   // start code: IDEC ends
		int inc = 0;
		for (;;) {
			int v = T.mba.decode(d.b);
			if (v == 100) { inc += 33; continue; }
			if (v == 0) continue;   // stuffing
			if (v < 0) { ok = false; break; }
			inc += v;
			break;
		}
		if (!ok) break;
		if (inc > 1) { d.reset_pred(); mb += inc - 1; }
	}
	return ok && mb >= total;
}

}  // namespace ipu
