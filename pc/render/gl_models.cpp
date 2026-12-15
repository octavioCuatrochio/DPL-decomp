// Native drawing of the renderer's models (static sub-models first).
//
// On the PS2 a sub-model's geometry is a pre-built VIF stream (SubModel::rawGeometry_m): per batch, UNPACKs of the
// vertex data into VU1 memory, ITOP (vertex count) and MSCNT, which runs the geometry type's microprogram
// (vuRenderers_g / vuRendererSets_g) on it once per instance. The per-instance data (VuD4DLInstance...) is built
// by the StaticSubModel::add*Instance functions. Here those builders are wrapped (ld --wrap): after the PS2 builder
// ran, the instance block it wrote and the sub-model's VIF stream are turned into a native draw: the stream is
// decoded once (VIF UNPACK emulation + the microprogram's vertex layout) into a GL triangle list, the instance
// block gives the matrices / texture transform / lights the microprogram would have used.
//
// Microprogram layouts (pc/tools/vudis.py on the ELF's .vutext):
//   vuD4DL (geometry types 9, 10; routine set 3, MSCAL 0x46d): 4 quadwords per vertex at TOP + 4k + 1..3
//     qw1: V4-5 normal, x/y/z = 5-bit << 3 (the program subtracts 128), w bit 7 = ADC (no triangle kick)
//     qw2: w = texture parameter a (S-16), xyz = pre-lighting colour (not in the stream)
//     qw3: V4-16 position xyz, w = texture parameter b
//     s, t = stScale * (st1 rotation of (a, b)) + st2;  colour = ambient + lights, clamped to 255 (0x80 = 1.0)
#include <execinfo.h>
#include "dpl.h"
#include "../rt/sys_alloc.h"

#include "gl_device.h"
#include "gl_frame.h"
#include "ps2_texture.h"
#include "ps2_data.h"
#include "autoport.h"

#include <array>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <unordered_map>
#include <vector>

#define WRAP(ret, sym, ...)                         \
	extern "C" ret __real_##sym(__VA_ARGS__);   \
	extern "C" ret __wrap_##sym(__VA_ARGS__)

namespace {

// ---- VIF decoding -------------------------------------------------------------------------------------------
struct VuMem {
	int32_t q[1024][4];
};

struct Decoded {
	uint64_t signature = 0;
	pcrt::vector<pcgl::Vertex3D> tris;   // triangle list
	pcrt::vector<uint32_t> batchEnds;    // car meshes: where each VU batch's triangles end (tris index)
	bool uploaded = false;
	bool ok = false;
};
pcrt::unordered_map<const void *, Decoded> g_meshCache;

// all of the data (spooled data is reused, and the game rewrites parts of some models in place, e.g. vertex colours):
// a cached mesh is the current data's, so what is drawn does not depend on what the renderer saw before (a run that
// started drawing later, after DPL_PC_FAST_UNTIL or a snapshot load, draws the same picture)
uint64_t geometry_signature(const uint8_t *data, size_t bytes) {
	uint64_t h = 1469598103934665603ull ^ bytes;
	size_t words = bytes / 8;
	for (size_t k = 0; k < words; k++) {
		uint64_t v;
		memcpy(&v, data + k * 8, 8);
		h = (h ^ v) * 0x100000001b3ull;
	}
	for (size_t i = words * 8; i < bytes; i++) h = (h ^ data[i]) * 1099511628211ull;
	return h;
}

int32_t sext(uint32_t v, int bits) { return (int32_t)(v << (32 - bits)) >> (32 - bits); }

// Runs the VIF codes of one sub-model's stream; calls batch(mem, top, itop) at each MSCAL / MSCNT.
template <class F>
bool run_vif(const uint8_t *data, size_t bytes, F &&batch) {
	static VuMem mem;
	memset(&mem, 0, sizeof mem);
	unsigned cl = 1, wl = 1, mode = 0, itop = 0;
	uint32_t mask = 0;
	int32_t row[4] = {0, 0, 0, 0}, col[4] = {0, 0, 0, 0};
	size_t p = 0;
	auto word = [&](size_t at) { uint32_t w; memcpy(&w, data + at, 4); return w; };
	while (p + 4 <= bytes) {
		uint32_t code = word(p);
		p += 4;
		unsigned cmd = (code >> 24) & 0x7f, num = (code >> 16) & 0xff, imm = code & 0xffff;
		if (cmd >= 0x60) {   // UNPACK
			unsigned vn = (cmd >> 2) & 3, vl = cmd & 3;
			bool masked = (cmd & 0x10) != 0, usn = (imm & 0x4000) != 0;
			unsigned addr = imm & 0x3ff, n = num ? num : 256;
			unsigned comps = vn + 1, bits = vl == 0 ? 32 : vl == 1 ? 16 : vl == 2 ? 8 : 5;
			if (vl == 3 && vn != 3) return false;   // only V4-5 has 5-bit fields
			size_t elemBits = vl == 3 ? 16 : (size_t)comps * bits;
			size_t dataBytes = ((size_t)n * elemBits + 31) / 32 * 4;
			if (p + dataBytes > bytes) return false;
			if (wl > cl) return false;   // fill mode: not used by the model streams
			const uint8_t *src = data + p;
			for (unsigned i = 0; i < n; i++) {
				unsigned cyc = i % wl;
				unsigned dst = addr + (i / wl) * cl + cyc;
				if (dst >= 1024) return false;
				int32_t v[4] = {0, 0, 0, 0};
				if (vl == 3) {
					uint16_t h;
					memcpy(&h, src + i * 2, 2);
					v[0] = (h & 0x1f) << 3;
					v[1] = ((h >> 5) & 0x1f) << 3;
					v[2] = ((h >> 10) & 0x1f) << 3;
					v[3] = ((h >> 15) & 1) << 7;
				} else {
					for (unsigned c = 0; c < comps; c++) {
						size_t bit = (size_t)i * elemBits + (size_t)c * bits;
						uint32_t raw = 0;
						memcpy(&raw, src + bit / 8, bits / 8);
						v[c] = usn ? (int32_t)raw : sext(raw, (int)bits);
					}
					if (vn == 0) v[1] = v[2] = v[3] = v[0];   // S-xx: the value in every field
				}
				unsigned fields = vn == 0 ? 4 : comps;
				for (unsigned f = 0; f < 4; f++) {
					unsigned m = masked ? (mask >> ((cyc < 3 ? cyc : 3) * 8 + f * 2)) & 3 : 0;
					if (m == 3) continue;
					int32_t val;
					if (m == 1) val = row[f];
					else if (m == 2) val = col[cyc < 3 ? cyc : 3];
					else {
						if (f >= fields) continue;   // V2 / V3: the missing fields are left as they are
						val = v[f];
						if (mode == 1) val += row[f];
						else if (mode == 2) { row[f] += val; val = row[f]; }
					}
					mem.q[dst][f] = val;
				}
			}
			p += dataBytes;
			continue;
		}
		switch (cmd) {
		case 0x00: case 0x02: case 0x03: case 0x06: case 0x07: case 0x10: case 0x11: case 0x13: break;
		case 0x01: cl = imm & 0xff; wl = (imm >> 8) & 0xff; if (!cl) cl = 256; if (!wl) wl = 256; break;   // STCYCL
		case 0x04: itop = imm & 0x3ff; break;                                                          // ITOP
		case 0x05: mode = imm & 3; break;                                                              // STMOD
		case 0x14: case 0x15: case 0x17: batch(mem, itop); break;                                      // MSCAL(F) / MSCNT
		case 0x20: if (p + 4 > bytes) return false; mask = word(p); p += 4; break;                     // STMASK
		case 0x30: case 0x31:                                                                          // STROW / STCOL
			if (p + 16 > bytes) return false;
			for (int f = 0; f < 4; f++) (cmd == 0x30 ? row : col)[f] = (int32_t)word(p + 4 * f);
			p += 16;
			break;
		case 0x4a: p += (size_t)(num ? num : 256) * 8; break;                                          // MPG
		case 0x50: case 0x51: p += (size_t)(imm ? imm : 65536) * 16; break;                            // DIRECT(HL)
		default: return false;
		}
	}
	return true;
}

// vuD4DL: strips with ADC flags -> triangles
void check_normals(const char *label, const pcrt::vector<pcgl::Vertex3D> &strip, const pcrt::vector<uint8_t> &adc);
bool decode_d4dl(const uint8_t *data, size_t bytes, pcrt::vector<pcgl::Vertex3D> &out) {
	return run_vif(data, bytes, [&](const VuMem &mem, unsigned itop) {
		pcrt::vector<pcgl::Vertex3D> strip;
		pcrt::vector<uint8_t> adc;
		for (unsigned k = 0; k < itop && 4 * k + 3 < 1024; k++) {
			const int32_t *nrm = mem.q[4 * k + 1], *tex = mem.q[4 * k + 2], *pos = mem.q[4 * k + 3];
			pcgl::Vertex3D v{};
			v.x = (float)pos[0];
			v.y = (float)pos[1];
			v.z = (float)pos[2];
			v.a = (float)tex[3];
			v.b = (float)pos[3];
			v.nx = (float)(nrm[0] - 128);
			v.ny = (float)(nrm[1] - 128);
			v.nz = (float)(nrm[2] - 128);
			v.cr = (float)tex[0];
			v.cg = (float)tex[1];
			v.cb = (float)tex[2];
			strip.push_back(v);
			adc.push_back(nrm[3] != 0);
		}
		for (size_t i = 2; i < strip.size(); i++) {
			if (adc[i]) continue;
			out.push_back(strip[i - 2]);
			out.push_back(strip[i - 1]);
			out.push_back(strip[i]);
		}
		check_normals("d4dl", strip, adc);
	});
}

// debug (DPL_PC_CHECK_NORMALS): each strip's vertex normals against its triangles' face normals
void check_normals(const char *label, const pcrt::vector<pcgl::Vertex3D> &strip, const pcrt::vector<uint8_t> &adc) {
	static const bool check = getenv("DPL_PC_CHECK_NORMALS") != nullptr;   // debug: vertex vs face normals
	if (check && strip.size() >= 3) {
		int n = 0, agreeSame = 0, agreeFlip = 0, weak = 0;
		double sumAbs = 0;
		for (size_t i = 2; i < strip.size(); i++) {
			if (adc[i]) continue;
			const pcgl::Vertex3D &a = strip[i - 2], &b = strip[i - 1], &c = strip[i];
			float e1[3] = {b.x - a.x, b.y - a.y, b.z - a.z}, e2[3] = {c.x - a.x, c.y - a.y, c.z - a.z};
			float f[3] = {e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0]};
			const float fl = sqrtf(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]);
			if (fl < 1e-3f) continue;
			if ((i & 1) == 1) { f[0] = -f[0]; f[1] = -f[1]; f[2] = -f[2]; }   // strip winding alternates
			for (const pcgl::Vertex3D *v : {&a, &b, &c}) {
				const float vl = sqrtf(v->nx * v->nx + v->ny * v->ny + v->nz * v->nz);
				if (vl < 1e-3f) continue;
				const float cs = (f[0] * v->nx + f[1] * v->ny + f[2] * v->nz) / (fl * vl);
				n++;
				sumAbs += fabsf(cs);
				if (cs > 0.5f) agreeSame++;
				else if (cs < -0.5f) agreeFlip++;
				else weak++;
			}
		}
		if (n) fprintf(stderr, "dpl_pc: normals %s: %d samples, mean |cos| %.2f, same %d flipped %d weak %d\n", label, n,
				sumAbs / n, agreeSame, agreeFlip, weak);
	}
}

// vuDLC (type 6: routine set 3 = vuCodeDmaChain4, VU 0x1938): 4 qw per vertex from TOP: qw0 integer position xyz,
// qw1 integer normal xyz (w: the GIF ADC bit 0x8000 = no triangle kick), qw2 vertex colour rgba, qw3 integer s, t
// (times the instance's stScale; no st transform).
bool decode_dlc(const uint8_t *data, size_t bytes, pcrt::vector<pcgl::Vertex3D> &out) {
	return run_vif(data, bytes, [&](const VuMem &mem, unsigned itop) {
		pcrt::vector<pcgl::Vertex3D> strip;
		pcrt::vector<uint8_t> adc;
		for (unsigned k = 0; k < itop && 4 * k + 3 < 1024; k++) {
			const int32_t *pos = mem.q[4 * k], *nrm = mem.q[4 * k + 1], *col = mem.q[4 * k + 2], *st = mem.q[4 * k + 3];
			pcgl::Vertex3D v{};
			v.x = (float)pos[0];
			v.y = (float)pos[1];
			v.z = (float)pos[2];
			v.a = (float)st[0];
			v.b = (float)st[1];
			v.nx = (float)nrm[0];
			v.ny = (float)nrm[1];
			v.nz = (float)nrm[2];
			v.cr = (float)col[0];
			v.cg = (float)col[1];
			v.cb = (float)col[2];
			v.ca = (float)col[3];
			strip.push_back(v);
			adc.push_back((nrm[3] & 0x8000) != 0);
		}
		for (size_t i = 2; i < strip.size(); i++) {
			if (adc[i]) continue;
			out.push_back(strip[i - 2]);
			out.push_back(strip[i - 1]);
			out.push_back(strip[i]);
		}
		check_normals("dlc", strip, adc);
	});
}

// CarSubModel programs (vuRenderers_g: type 1 = vuCAR, VU 0x2398 in vuCodeDmaChain1; type 12 = vuD4CAR, VU 0x1948
// in vuCodeDmaChain3; pc/tools/vudis.py), 4 qw per vertex from TOP:
//   vuCAR   qw0 itof4 position xyz, w: GIF ADC bit 0x8000   qw1 itof4 position delta xyz, w = m (itof4)
//           qw2 itof0 normal xyz, w = s                      qw3 itof0 normal delta xyz, w = t
//   vuD4CAR qw0 itof0 position delta xyz, w = m * 16         qw1 itof0 position xyz, w = s
//           qw2 itof0 normal delta xyz (- 128), w = t        qw3 itof0 normal xyz (- 128), w = ADC (128 + 0x7f80)
// Damage morph (both): weight = damage1 + (damage2 - damage1) * m; position += delta * weight, normal too.
// s, t times stScale. Lighting = vuDLC's with the vertex colour at 128: colour = min(ambient * 128 + col1 d1 + col2 d2,
// 255), sun = min(col0 d0, 255), d_i = max(n . L_i, 0) on the raw normal; alpha = the instance alpha.
void check_car_outward(bool d4, const pcrt::vector<pcgl::Vertex3D> &out);
bool decode_car_vif(bool d4, const uint8_t *data, size_t bytes, pcrt::vector<pcgl::Vertex3D> &out, pcrt::vector<uint32_t> &ends);
bool decode_car(unsigned type, const uint8_t *data, size_t bytes, pcrt::vector<pcgl::Vertex3D> &out, pcrt::vector<uint32_t> &ends) {
	const bool d4 = type == 12;
	const bool ok = decode_car_vif(d4, data, bytes, out, ends);
	check_car_outward(d4, out);
	return ok;
}

// debug (DPL_PC_CHECK_NORMALS): per car mesh, how often each normal component has the sign of (vertex - centre)
void check_car_outward(bool d4, const pcrt::vector<pcgl::Vertex3D> &out) {
	static const bool check = getenv("DPL_PC_CHECK_NORMALS") != nullptr;
	if (!check || out.size() < 300) return;
	double c[3] = {0, 0, 0};
	for (const auto &v : out) { c[0] += v.x; c[1] += v.y; c[2] += v.z; }
	for (double &k : c) k /= (double)out.size();
	int agree[3] = {0, 0, 0}, total[3] = {0, 0, 0}, out3 = 0, n3 = 0;
	for (const auto &v : out) {
		const double d[3] = {v.x - c[0], v.y - c[1], v.z - c[2]}, n[3] = {v.nx, v.ny, v.nz};
		for (int a = 0; a < 3; a++) {
			if (fabs(n[a]) < 40 || fabs(d[a]) < 1e-6) continue;
			total[a]++;
			if ((n[a] > 0) == (d[a] > 0)) agree[a]++;
		}
		n3++;
		if (n[0] * d[0] + n[1] * d[1] + n[2] * d[2] > 0) out3++;
	}
	fprintf(stderr, "dpl_pc: car mesh %s %zu verts: outward %.2f, per-axis agreement x %.2f y %.2f z %.2f\n", d4 ? "d4car" : "car",
			out.size(), n3 ? (double)out3 / n3 : 0.0, total[0] ? (double)agree[0] / total[0] : 0.0,
			total[1] ? (double)agree[1] / total[1] : 0.0, total[2] ? (double)agree[2] / total[2] : 0.0);
}

bool decode_car_vif(bool d4, const uint8_t *data, size_t bytes, pcrt::vector<pcgl::Vertex3D> &out, pcrt::vector<uint32_t> &ends) {
	return run_vif(data, bytes, [&](const VuMem &mem, unsigned itop) {
		pcrt::vector<pcgl::Vertex3D> strip;
		pcrt::vector<uint8_t> adc;
		for (unsigned k = 0; k < itop && 4 * k + 3 < 1024; k++) {
			const int32_t *q0 = mem.q[4 * k], *q1 = mem.q[4 * k + 1], *q2 = mem.q[4 * k + 2], *q3 = mem.q[4 * k + 3];
			pcgl::Vertex3D v{};
			if (d4) {
				v.x = (float)q1[0]; v.y = (float)q1[1]; v.z = (float)q1[2];
				v.dx = (float)q0[0]; v.dy = (float)q0[1]; v.dz = (float)q0[2];
				v.m = (float)q0[3] * 0.0625f;
				v.nx = (float)(q3[0] - 128); v.ny = (float)(q3[1] - 128); v.nz = (float)(q3[2] - 128);
				v.dnx = (float)(q2[0] - 128); v.dny = (float)(q2[1] - 128); v.dnz = (float)(q2[2] - 128);
				v.a = (float)q1[3];
				v.b = (float)q2[3];
				adc.push_back(((q3[3] + 0x7f80) & 0x8000) != 0);
			} else {
				v.x = (float)q0[0] * 0.0625f; v.y = (float)q0[1] * 0.0625f; v.z = (float)q0[2] * 0.0625f;
				v.dx = (float)q1[0] * 0.0625f; v.dy = (float)q1[1] * 0.0625f; v.dz = (float)q1[2] * 0.0625f;
				v.m = (float)q1[3] * 0.0625f;
				v.nx = (float)q2[0]; v.ny = (float)q2[1]; v.nz = (float)q2[2];
				v.dnx = (float)q3[0]; v.dny = (float)q3[1]; v.dnz = (float)q3[2];
				v.a = (float)q2[3];
				v.b = (float)q3[3];
				adc.push_back((q0[3] & 0x8000) != 0);
			}
			v.cr = v.cg = v.cb = v.ca = 128.0f;
			strip.push_back(v);
		}
		for (size_t i = 2; i < strip.size(); i++) {
			if (adc[i]) continue;
			out.push_back(strip[i - 2]);
			out.push_back(strip[i - 1]);
			out.push_back(strip[i]);
		}
		check_normals(d4 ? "d4car" : "car", strip, adc);
		ends.push_back((uint32_t)out.size());   // the VU kicks every pass of this batch before the next one
	});
}

// vuD4PED (PedSubModel geometry type 11: vuRenderers_g 0x327, routine set 4 = vuCodeDmaChain5, VU 0x1938), 4 qw per
// vertex from TOP: qw0 xy = the two bones' VU offsets (bone k at instance + 15 + 8k), qw1 xyz = normal + 128, w = GIF
// ADC (((w & 0xffff) + 0x7fff) bit 15), qw2 xy = the bones' integer weights, w = s, qw3 xyz = position, w = t.
// The preprocess turns each bone into bone-to-screen * positionScale / 248 (col0 = col1 x col2); the draw sums
// w_x * boneX(p) + w_y * boneY(p) and lights the normal in bone x's space like vuD4DL without pre-lighting
// (always the directional ambient term).
bool decode_ped(const uint8_t *data, size_t bytes, pcrt::vector<pcgl::Vertex3D> &out) {
	return run_vif(data, bytes, [&](const VuMem &mem, unsigned itop) {
		pcrt::vector<pcgl::Vertex3D> strip;
		pcrt::vector<uint8_t> adc;
		for (unsigned k = 0; k < itop && 4 * k + 3 < 1024; k++) {
			const int32_t *q0 = mem.q[4 * k], *q1 = mem.q[4 * k + 1], *q2 = mem.q[4 * k + 2], *q3 = mem.q[4 * k + 3];
			pcgl::Vertex3D v{};
			v.x = (float)q3[0]; v.y = (float)q3[1]; v.z = (float)q3[2];
			v.nx = (float)(q1[0] - 128); v.ny = (float)(q1[1] - 128); v.nz = (float)(q1[2] - 128);
			v.a = (float)q2[3];
			v.b = (float)q3[3];
			v.dx = (float)(((uint32_t)q0[0] & 0xffff) >> 3);   // bone x
			v.dy = (float)(((uint32_t)q0[1] & 0xffff) >> 3);   // bone y
			v.dz = (float)q2[0];
			v.m = (float)q2[1];
			strip.push_back(v);
			adc.push_back(((((uint32_t)q1[3] & 0xffff) + 0x7fff) & 0x8000) != 0);
		}
		for (size_t i = 2; i < strip.size(); i++) {
			if (adc[i]) continue;
			out.push_back(strip[i - 2]);
			out.push_back(strip[i - 1]);
			out.push_back(strip[i]);
		}
	});
}

enum class Program { D4DL, DLC, Car, CarEnv, Ped };

const void *decode_submodel(SubModel *sm, Program prog) {
	const uint8_t *raw = dpl_ptr32<const uint8_t>(sm->_anon12.rawGeometry_m);
	if (!raw || sm->rawGeometrySizeInQW_m == 0) return nullptr;
	size_t bytes = (size_t)sm->rawGeometrySizeInQW_m * 16;
	uint64_t sig = geometry_signature(raw, bytes) ^ sm->geometryType_m ^ ((uint64_t)prog << 40);
	Decoded &d = g_meshCache[raw];
	if (d.signature == sig) return d.ok ? raw : nullptr;
	d = Decoded{};
	d.signature = sig;
	unsigned type = sm->geometryType_m;
	if (prog == Program::Car) d.ok = (type == 1 || type == 12) && decode_car(type, raw, bytes, d.tris, d.batchEnds);
	else if (prog == Program::Ped) d.ok = type == 11 && decode_ped(raw, bytes, d.tris);
	else if (type == 9 || type == 10) d.ok = decode_d4dl(raw, bytes, d.tris);
	else if (type == 6) d.ok = decode_dlc(raw, bytes, d.tris);
	if (!d.ok && pcframe::verbose())
		fprintf(stderr, "dpl_pc: sub-model %p type %u (%u qw): not decoded\n", (void *)raw, type, sm->rawGeometrySizeInQW_m);
	d.ok = d.ok && !d.tris.empty();
	return d.ok ? raw : nullptr;
}

// ---- matrices ---------------------------------------------------------------------------------------------
struct M4 { float m[16]; };   // column-major

M4 mul(const M4 &a, const M4 &b) {
	M4 r;
	for (int c = 0; c < 4; c++)
		for (int l = 0; l < 4; l++) {
			float s = 0.0f;
			for (int k = 0; k < 4; k++) s += a.m[k * 4 + l] * b.m[c * 4 + k];
			r.m[c * 4 + l] = s;
		}
	return r;
}

M4 from_ma(const MAm4 &m) {
	M4 r;
	for (int c = 0; c < 4; c++) memcpy(&r.m[c * 4], AP_F4(m.m_Matrix.col[c]), 16);
	return r;
}

// camera space -> GL clip space with the PS2 projection's scales (cameraToScreen: X = col0.x * x + 2048 z,
// Y = col1.y * y + 2048 z, W = z, in GS pixels around 2048) and a GL depth range of its own.
M4 projection(PS2Viewport *vp, float w, float h) {
	const float fx = AP_F4(vp->cameraToScreen_m.m_Matrix.col[0])[0];
	const float fy = AP_F4(vp->cameraToScreen_m.m_Matrix.col[1])[1];
	const float n = pcgl::kDepthNear, f = pcgl::kDepthFar;
	M4 p{};
	p.m[0] = 2.0f * fx / w;
	p.m[5] = -2.0f * fy / h;
	p.m[10] = (f + n) / (f - n);
	p.m[11] = 1.0f;
	// the GS samples pixel i at screen coordinate i (XYOFFSET 2048 - 320 / 2048 - 256, integer), GL at i + 0.5: the
	// picture moves half a PS2 pixel right and down (clip w = camera z, so the shift is z * 2 * 0.5 / size)
	p.m[8] = 1.0f / w;
	p.m[9] = -1.0f / h;
	p.m[14] = -2.0f * f * n / (f - n);
	return p;
}

// the instance's object-to-world (columns 1..3 sent; the microprogram makes column 0 = col1 x col2), with the
// position scale
M4 object_matrix(const VuInstance *inst) {
	const float *o = inst->objectToWorld_m;
	const float c1[3] = {o[0], o[1], o[2]}, c2[3] = {o[3], o[4], o[5]}, c3[3] = {o[6], o[7], o[8]};
	const float c0[3] = {c1[1] * c2[2] - c1[2] * c2[1], c1[2] * c2[0] - c1[0] * c2[2], c1[0] * c2[1] - c1[1] * c2[0]};
	const float *s = inst->positionScale_m;
	M4 r{};
	for (int l = 0; l < 3; l++) {
		r.m[0 + l] = c0[l] * s[0];
		r.m[4 + l] = c1[l] * s[1];
		r.m[8 + l] = c2[l] * s[2];
		r.m[12 + l] = c3[l];
	}
	r.m[15] = 1.0f;
	return r;
}

void normal_matrix(const VuInstance *inst, float out[9]) {
	const float *o = inst->objectToWorld_m;
	const float c1[3] = {o[0], o[1], o[2]}, c2[3] = {o[3], o[4], o[5]};
	const float c0[3] = {c1[1] * c2[2] - c1[2] * c2[1], c1[2] * c2[0] - c1[0] * c2[2], c1[0] * c2[1] - c1[1] * c2[0]};
	for (int l = 0; l < 3; l++) {
		out[0 + l] = c0[l];
		out[3 + l] = c1[l];
		out[6 + l] = c2[l];
	}
}

unsigned g_recorded = 0, g_skipped = 0;

// what the instance block gives vuD4DL's lighting (instance qw11.y flags, qw12.z / qw13.z weights, the lit
// instances' qw14 ambient and qw16 sun colour)
struct Lights {
	uint32_t flags = 0;            // localLight_m: bits 0-1 light mode, 0x10 no directional ambient, 0x20 full sun
	float reflective = 0.0f, emissive = 0.0f;
	float localAmbient[3] = {0, 0, 0}, localSunDirection[3] = {0, 0, 0}, localSunColour[3] = {0, 0, 0};
};

// The draw being set up: its render bin and VU viewport block (instance viewport_m / 29). On the PS2 the lights a
// microprogram reads are the per-bin set GeometryChain::addBin uploads before each bin whose set differs from the
// previous bin's (bin 0 always): binInformation[viewport[v].binInformationIndex[bin]], made by makeBinInformation at
// resetDisplayList (bins >= 39: ambient 1, lights 0 / 1 off; cars: carAmbientAmount / carLightAmount; ...).
unsigned g_lightBin = ~0u, g_lightViewport = ~0u;

void viewport_lights(PS2Viewport *vp, pcgl::Draw3D &d) {
	if (vp->displayList_m && g_lightBin < 91 && g_lightViewport < 2) {
		const FrameData &fd = vp->displayList_m->geometryChain_m.rendererFrameData_m;
		const ViewportData &vd = fd.viewport[g_lightViewport];
		const unsigned set = vd.binInformationIndex[g_lightBin];
		// (vd.viewport itself is cleared again after resetDisplayList built the chain with it)
		if (set < 7) {
			const BinInformation &bi = fd.binInformation[set];
			for (int i = 0; i < 3; i++)
				for (int c = 0; c < 3; c++) {
					d.lightDir[i][c] = AP_F4(bi.lightDirection[i].m_Vector)[c];
					d.lightCol[i][c] = AP_F4(bi.lightColour[i].m_Vector)[c];   // already * brightness
				}
			for (int c = 0; c < 3; c++) d.ambient[c] = AP_F4(bi.ambientColour.m_Vector)[c];
			return;
		}
	}
	for (int i = 0; i < 3; i++) {
		const float *dir = AP_F4(vp->lightDirections_m[i].m_Vector);
		const float *col = AP_F4(vp->lightColours_m[i].m_Vector);
		for (int c = 0; c < 3; c++) {
			d.lightDir[i][c] = dir[c];
			d.lightCol[i][c] = col[c] * vp->brightness_m;
		}
	}
	const float *amb = AP_F4(vp->ambientColour_m.m_Vector);
	for (int c = 0; c < 3; c++) d.ambient[c] = amb[c];
}

// vuDLC's light set: local (flags bit 0) = the instance's ambient and sun as light 0, lights 1 and 2 off
void dlc_lights(PS2Viewport *vp, const Lights &lights, pcgl::Draw3D &d) {
	d.program = 1;
	viewport_lights(vp, d);
	if (lights.flags & 1) {
		for (int c = 0; c < 3; c++) {
			d.lightDir[0][c] = lights.localSunDirection[c];
			d.lightDir[1][c] = d.lightDir[2][c] = 0.0f;
			d.lightCol[0][c] = lights.localSunColour[c];
			d.ambient[c] = lights.localAmbient[c];
		}
	}
	for (int c = 0; c < 3; c++) d.dirAmbient[c] = 0.0f;
	d.dMin1 = d.reflect = d.emissive = 0.0f;
}

// The microprogram's light set (vuD4DL preprocess + draw setup; viewport block qw13-15 directions, qw16-18
// colours * brightness, qw19 ambient). Local modes take the instance's lights; the preprocess copies the instance
// ambient (qw14) over qw15 before it reads qw15 as the local light's direction, so on the PS2 the local light's
// direction is the ambient colour (the sun direction the CPU stores is never used): reproduced.
void d4_lights(PS2Viewport *vp, const Lights &lights, pcgl::Draw3D &d) {
	d.program = 0;
	viewport_lights(vp, d);
	unsigned mode = lights.flags & 3;
	if (mode != 0) {
		for (int c = 0; c < 3; c++) d.lightDir[2][c] = 0.0f;
		if (mode == 1) {   // the local light replaces the sun
			for (int c = 0; c < 3; c++) {
				d.lightDir[0][c] = lights.localAmbient[c];
				d.lightDir[1][c] = 0.0f;
				d.lightCol[0][c] = lights.localSunColour[c];
			}
		} else {           // the local light is light 1
			for (int c = 0; c < 3; c++) {
				d.lightDir[1][c] = lights.localAmbient[c];
				d.lightCol[1][c] = lights.localSunColour[c];
			}
		}
		for (int c = 0; c < 3; c++) d.ambient[c] = lights.localAmbient[c];
	}
	static const float dirAmb[3] = {0.433f, 0.866f, 0.25f};
	// preprocess VU 0x2570..0x25b0: flags & 0x10 clears vf27 (move.xyzw vf27, vf00), i.e. the bit turns the
	// directional ambient OFF; clear, the branch to D4DL_DIRECTIONAL_AMBIENT keeps it
	for (int c = 0; c < 3; c++) d.dirAmbient[c] = (lights.flags & 0x10) ? 0.0f : dirAmb[c] * 0.35f * 0.0078125f;
	d.dMin1 = 0.0f;
	if (lights.flags & 0x20) {   // full sun: light 1 at full strength, no light 0
		d.dMin1 = 128.0f;
		for (int c = 0; c < 3; c++) d.lightCol[0][c] = 0.0f;
	}
	d.reflect = lights.reflective * 0.0040322598f;   // 1 / 248 (loi 0x3b84210c)
	d.emissive = lights.emissive;
}

// vuCAR's light set (preprocess at 0x23c0, draw setup at 0x2670): localLight_m 1 = the local light replaces the
// sun (L0, col0), 2 = it is light 1 (L1, col1); both: the instance ambient, light 2 off.
void car_lights(PS2Viewport *vp, const Lights &lights, pcgl::Draw3D &d) {
	d.program = 1;   // vuDLC's formulas with the vertex colour 128 (decode_car)
	viewport_lights(vp, d);
	if (lights.flags == 1 || lights.flags == 2) {
		int which = lights.flags == 1 ? 0 : 1;   // the light slot the local light takes
		for (int c = 0; c < 3; c++) {
			d.lightDir[0][c] = which == 0 ? lights.localSunDirection[c] : d.lightDir[0][c];
			d.lightDir[1][c] = which == 1 ? lights.localSunDirection[c] : 0.0f;
			d.lightDir[2][c] = 0.0f;
			d.lightCol[which][c] = lights.localSunColour[c];
			d.ambient[c] = lights.localAmbient[c];
		}
	}
	for (int c = 0; c < 3; c++) d.dirAmbient[c] = 0.0f;
	d.dMin1 = d.reflect = d.emissive = 0.0f;
}

struct Munge { const float *colour; float damage; };   // CarSubModel::addModel's addSubstance colour / damage
struct EnvPass { unsigned which; uint64_t alphaReg, testReg; unsigned alpha; };   // a vuD4SCAR env-map pass
struct Skin { int numBones; const float (*bones)[16]; float posScale[3]; unsigned viewportIndex; };   // vuD4PED

// vuD4PED's light set: local mode 1 = the local light is light 0 / colour 0, 2 = light 1 / colour 1, the local
// ambient for both; light 2 stays the viewport's. The preprocess tests mode 1 against (viewport * 29 + 1), so outside
// viewport 0 a mode-1 light takes light 1's direction (and still colour 0): reproduced.
void ped_lights(PS2Viewport *vp, const Lights &lights, unsigned viewportIndex, pcgl::Draw3D &d) {
	d.program = 0;
	viewport_lights(vp, d);
	unsigned mode = lights.flags;
	if (mode != 0) {
		int dirSlot = mode == viewportIndex * 29 + 1 ? 0 : 1;
		int colSlot = mode == 1 ? 0 : 1;
		for (int c = 0; c < 3; c++) {
			d.lightDir[dirSlot][c] = lights.localSunDirection[c];
			d.lightCol[colSlot][c] = lights.localSunColour[c];
			d.ambient[c] = lights.localAmbient[c];
		}
	}
	static const float dirAmb[3] = {0.433f, 0.866f, 0.25f};
	for (int c = 0; c < 3; c++) d.dirAmbient[c] = dirAmb[c] * 0.35f * 0.0078125f;
	d.dMin1 = d.reflect = d.emissive = 0.0f;
}

void record_model(SubModel *sm, Substance *substance, Program prog, const VuInstance *inst, const float st1[2], const float st2[2],
		int alpha, const Lights &lights, const float morph[2], const Munge *munge = nullptr, const EnvPass *env = nullptr,
		const Skin *skin = nullptr, uint32_t rangeFirst = 0, int rangeCount = -1) {
	PS2Viewport *vp = currentViewport_g;
	if (!vp || !substance || !vp->displayList_m) return;
	{   // debug: DPL_PC_CAR_PASS=lit / env draws only that car pass
		static const char *carPass = getenv("DPL_PC_CAR_PASS");
		if (carPass && prog == Program::Car && carPass[0] == 'e') return;
		if (carPass && prog == Program::CarEnv && carPass[0] == 'l') return;
	}
	if ((sm->flags_m & 2) != 0) { g_skipped++; return; }   // line primitives
	const void *key = decode_submodel(sm, prog == Program::CarEnv ? Program::Car : prog);
	if (!key) { g_skipped++; return; }
	pcframe::FrameCommands &fc = pcframe::frame(vp->displayList_m);
	pcframe::Draw3DRec r{};
	r.meshKey = key;
	r.d.dbgMesh = key;
	r.first = rangeFirst;
	r.count = rangeCount;
	float left, top, width, height;
	pcframe::viewport_rect(vp, left, top, width, height);
	M4 clip = skin ? mul(projection(vp, width, height), from_ma(vp->worldToCamera_m))
	               : mul(mul(projection(vp, width, height), from_ma(vp->worldToCamera_m)), object_matrix(inst));
	memcpy(r.d.clip, clip.m, sizeof clip.m);
	normal_matrix(inst, r.d.normalToWorld);
	const float k = inst->stScale_m;
	r.d.st[0] = st1[0] * k;
	r.d.st[1] = st1[1] * k;
	r.d.st[2] = st2[0];
	r.d.st[3] = st2[1];
	g_lightBin = substance->bin_m;
	g_lightViewport = skin ? skin->viewportIndex : (inst->viewport_m & 0x7f) / 29;
	if (prog == Program::CarEnv) {   // object -> camera for the sphere map: worldToCamera (3 x 3) * the object axes
		car_lights(vp, lights, r.d);
		r.d.program = 2;
		float n[9];
		memcpy(n, r.d.normalToWorld, sizeof n);
		const float *wc[3] = {AP_F4(vp->worldToCamera_m.m_Matrix.col[0]), AP_F4(vp->worldToCamera_m.m_Matrix.col[1]),
				AP_F4(vp->worldToCamera_m.m_Matrix.col[2])};
		for (int c = 0; c < 3; c++)
			for (int l = 0; l < 3; l++) r.d.normalToWorld[c * 3 + l] = wc[0][l] * n[c * 3] + wc[1][l] * n[c * 3 + 1] + wc[2][l] * n[c * 3 + 2];
	} else if (prog == Program::Ped) {
		ped_lights(vp, lights, skin->viewportIndex, r.d);
		r.d.numBones = skin->numBones;
		memcpy(r.d.bones, skin->bones, sizeof(float) * 16 * skin->numBones);
		memcpy(r.d.posScale, skin->posScale, sizeof r.d.posScale);
	} else if (prog == Program::Car) {
		car_lights(vp, lights, r.d);
		static const bool showNormals = getenv("DPL_PC_SHOW_NORMALS") != nullptr;
		if (showNormals) {   // camera-space normals (as the env-map pass builds them): r g b = x y z
			r.d.program = 3;
			float n[9];
			memcpy(n, r.d.normalToWorld, sizeof n);
			const float *wc[3] = {AP_F4(vp->worldToCamera_m.m_Matrix.col[0]), AP_F4(vp->worldToCamera_m.m_Matrix.col[1]),
					AP_F4(vp->worldToCamera_m.m_Matrix.col[2])};
			for (int c = 0; c < 3; c++)
				for (int l = 0; l < 3; l++) r.d.normalToWorld[c * 3 + l] = wc[0][l] * n[c * 3] + wc[1][l] * n[c * 3 + 1] + wc[2][l] * n[c * 3 + 2];
		}
	}
	else if (prog == Program::DLC) dlc_lights(vp, lights, r.d);
	else d4_lights(vp, lights, r.d);
	r.d.morph[0] = morph[0];
	r.d.morph[1] = morph[1];
	r.d.alpha = (float)alpha / 128.0f;
	r.d.viewport[0] = (int)left;
	r.d.viewport[1] = (int)top;
	r.d.viewport[2] = (int)width;
	r.d.viewport[3] = (int)height;
	r.d.depthWrite = true;
	r.d.test = enableAlpha_g ? 0x5360d : 0x5360c;   // the geometry chain's GIF packet (ATE GREATER 0x60 RGB_ONLY, Z GEQUAL)
	pcframe::Batch b{};
	b.bin = substance->bin_m;
	b.seq = pcframe::next_seq();
	b.is3d = true;
	b.first = (uint32_t)fc.draws.size();
	b.count = 1;
	b.texture = env ? getEnvMapTexture(env->which) : pcframe::first_texture(substance);
	if (env) {   // the instance's ALPHA / TEST registers (CarSubModel::addInstance), vertex alpha envMapAlpha
		r.d.alpha = (float)env->alpha / 128.0f;
		r.d.test = env->testReg;
	} else r.d.test = pcframe::texture_reg(b.texture, 0x47, r.d.test);   // the texture's register settings override
	// TEX1 (Texture::fillDecompressHeader): trilinear, else bilinear unless the substance's type has bit 0x10
	r.d.pointSample = !env && !enableTrilinear_g && (substance->substanceType_m & 0x10) != 0;
	if (!env && b.texture) {   // TEX1 MXL / K (Texture::fillDecompressTexture*): K = k_m + k_bias_g, 12 bits signed, 1/16
		r.d.mxl = b.texture->numPixmapsAndNumMipmaps_m >> 4;
		const int k12 = (int)((uint16_t)(b.texture->k_m + (uint16_t)k_bias_g) & 0xfff);
		r.d.lodK = (float)(k12 >= 0x800 ? k12 - 0x1000 : k12) / 16.0f;
		r.d.trilinear = enableTrilinear_g;
	}
	static const bool pedNoDepth = getenv("DPL_PC_PED_NODEPTH") != nullptr;   // debug: peds drawn over everything
	if (pedNoDepth && skin) r.d.test = (r.d.test & ~(3ull << 17)) | (1ull << 17);
	if (!env && munge && (substance->substanceType_m & 0xf) == 2) {   // DisplayList::addSubstance: MungedCluts::addMunger
		b.munge = substance;
		memcpy(b.mungeColour, munge->colour, sizeof b.mungeColour);
		b.mungeDamage = munge->damage;
	}
	const uint64_t alphaReg = env ? env->alphaReg : pcframe::substance_alpha(substance, b.texture, 0x44);
	b.blend = pcframe::blend_of(alphaReg);
	// env-map passes: the GS writes Z whatever the blend (ZBUF ZMSK 0); the instance's TEST decides per pixel (0x50000:
	// every pixel, Z GEQUAL: the batch's front surface, which the texture pass after it, alpha-failing RGB_ONLY, is
	// tested against; 0x51001: ATST NEVER, FB_ONLY: none)
	r.d.depthWrite = env || b.blend == pcgl::Blend::Opaque || b.blend == pcgl::Blend::Alpha || b.blend == pcgl::Blend::DestScaledAdd;
	// (Cs - Cs) * C + Cd keeps the colour: only the frame's alpha (As) is written (the map mask)
	r.d.frameAlpha = (alphaReg & 3) == ((alphaReg >> 2) & 3) && ((alphaReg >> 6) & 3) == 1;
	r.d.date = (r.d.test >> 14) & 1 ? 1 + (int)((r.d.test >> 15) & 1) : 0;
	b.scissor[0] = (int)left;
	b.scissor[1] = (int)top;
	b.scissor[2] = (int)(left + width) - 1;
	b.scissor[3] = (int)(top + height) - 1;
	// the lighting pass goes to the PS2 lighting buffer, added onto the frame by the lighting packet (bin 0x23 with
	// headlights, else 0x26; renderer.cpp): later bins' lighting never shows. PreRoad (bin 8) sets the buffer's alpha
	// bit, the lighting pass (vertex alpha < 0x80) clears it: between bins 8 and 10 that marks the road for the
	// specular packet (bin 10, DATE). A later surface (before the buffer is applied) replaces the road's lighting
	// where it is opaque (As >= 0x80 under ALPHA 0x44); additive / subtractive ones only add, so the mark stays
	const uint32_t lightingBin = pcframe::lighting_bin();
	r.d.sun = b.bin < lightingBin;
	if (env) {
		// GeometryChain::init: env map 1 goes to the lighting buffer when the env maps are shadowed (outdoors with
		// shadowEnvMaps_m; added onto the frame by the Lighting packet, after the shadows), else to the frame; env
		// map 2 to the other buffer, under ALPHA 0x88 (Cs * As)
		const bool shadowed = renderer_g && renderer_g->shadowEnvMaps_m && !renderer_g->moodSettings_m.indoors;
		r.d.toLight = (env->which == 0) == shadowed;
		if (env->which == 1) b.blend = pcframe::blend_of(0x88);
		r.d.sun = false;
		if (r.d.toLight && b.bin >= lightingBin) return;   // the lighting buffer was already applied: lost
	}
	if (b.bin > 8 && b.bin < 10) r.d.stencil = 1;
	else if (b.bin < lightingBin && (b.blend == pcgl::Blend::Opaque || b.blend == pcgl::Blend::Alpha || b.blend == pcgl::Blend::DestScaledAdd))
		r.d.stencil = 0;
	else r.d.stencil = -1;
	{
		// debug: DPL_PC_TRACE_VERTS=n[:bin]
		static const long traceVerts = getenv("DPL_PC_TRACE_VERTS") ? atol(getenv("DPL_PC_TRACE_VERTS")) : -1;
		static const long traceBin = getenv("DPL_PC_TRACE_VERTS") && strchr(getenv("DPL_PC_TRACE_VERTS"), ':') ? atol(strchr(getenv("DPL_PC_TRACE_VERTS"), ':') + 1) : -1;
		static int traced = 0;
		if (traceVerts >= 0 && (long)g_meshCache[key].tris.size() == traceVerts && (traceBin < 0 || traceBin == (long)b.bin) && traced < 2) {
			traced++;
			void *pcs[20];
			int n = backtrace(pcs, 20);
			fprintf(stderr, "dpl_pc: %ld-vertex model alpha %d bin %u from:", traceVerts, alpha, b.bin);
			for (int i = 0; i < n; i++) fprintf(stderr, " %p", pcs[i]);
			fprintf(stderr, "\n   objectToWorld");
			for (int i = 0; i < 12; i++) fprintf(stderr, " %g", inst->objectToWorld_m[i]);
			fprintf(stderr, " munge %s\n", munge ? "yes" : "no");
		}
	}
	static const long dumpFrame = getenv("DPL_PC_DUMP_DRAWS") ? atol(getenv("DPL_PC_DUMP_DRAWS")) : -1;
	if ((long)pcgl::frame_number() == dumpFrame) {   // one line per model drawn that frame
		const Decoded &dec = g_meshCache[key];
		const pcgl::Vertex3D *v0 = dec.tris.empty() ? nullptr : &dec.tris[0];
		fprintf(stderr, "dpl_pc: draw type %u mesh %p (%zu verts) bin %u blend %d tex %p fmt %s substance %p alpha %d flags %#x pos %g %g %g"
				" vc %g %g %g %g n %g %g %g\n", sm->geometryType_m, key, dec.tris.size(), b.bin, (int)b.blend, (void *)b.texture,
				b.texture ? pctex::format_name(b.texture) : "-", (void *)substance, alpha, lights.flags, inst->objectToWorld_m[6],
				inst->objectToWorld_m[7], inst->objectToWorld_m[8], v0 ? v0->cr : 0, v0 ? v0->cg : 0, v0 ? v0->cb : 0, v0 ? v0->ca : 0,
				v0 ? v0->nx : 0, v0 ? v0->ny : 0, v0 ? v0->nz : 0);
		fprintf(stderr, "dpl_pc:   stype %#x point %d mxl %d K %g tex %ux%u\n", (unsigned)substance->substanceType_m, (int)r.d.pointSample,
				r.d.mxl, r.d.lodK, b.texture ? b.texture->widthInPixels_m : 0, b.texture ? b.texture->heightInPixels_m : 0);
		if (b.texture) {   // the texture's GS register overrides
			unsigned n = b.texture->compressionTypeAndNumRegisterSettings_m >> 4;
			RegisterSetting *rs = dpl_ptr32<RegisterSetting>(b.texture->_anon20.firstRegisterSetting_m);
			for (unsigned i = 0; rs && i < n; i++)
				fprintf(stderr, "dpl_pc:   reg %#x = %#llx\n", (unsigned)rs[i].registerNumber_m, (unsigned long long)rs[i].registerValue_m);
		}
		const float *wc[4] = {AP_F4(vp->worldToCamera_m.m_Matrix.col[0]), AP_F4(vp->worldToCamera_m.m_Matrix.col[1]),
				AP_F4(vp->worldToCamera_m.m_Matrix.col[2]), AP_F4(vp->worldToCamera_m.m_Matrix.col[3])};
		float cam[3];   // -R^T t
		for (int i = 0; i < 3; i++) cam[i] = -(wc[i][0] * wc[3][0] + wc[i][1] * wc[3][1] + wc[i][2] * wc[3][2]);
		{
			const float *o = inst->objectToWorld_m;
			float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
			for (const auto &v : dec.tris) {
				const float p[3] = {v.x, v.y, v.z};
				for (int i = 0; i < 3; i++) { lo[i] = fminf(lo[i], p[i]); hi[i] = fmaxf(hi[i], p[i]); }
			}
			static const char *meshEnv = getenv("DPL_PC_DUMP_MESH");   // every vertex of that mesh (hex pointer)
			if (meshEnv && strtoull(meshEnv, nullptr, 16) == (unsigned long long)(uintptr_t)key)
				for (const auto &v : dec.tris)
					fprintf(stderr, "  v %g %g %g uv %g %g c %g %g %g %g\n", v.x, v.y, v.z, v.a, v.b, v.cr, v.cg, v.cb, v.ca);
			fprintf(stderr, "  col1 %g %g %g col2 %g %g %g scale %g %g %g bbox %g %g %g .. %g %g %g\n", o[0], o[1], o[2], o[3], o[4],
					o[5], inst->positionScale_m[0], inst->positionScale_m[1], inst->positionScale_m[2], lo[0], lo[1], lo[2], hi[0],
					hi[1], hi[2]);
		}
		if (prog == Program::Car) {
			float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f};
			for (const auto &v : dec.tris) {
				const float p[3] = {v.x, v.y, v.z};
				for (int i = 0; i < 3; i++) { lo[i] = fminf(lo[i], p[i]); hi[i] = fmaxf(hi[i], p[i]); }
			}
			fprintf(stderr, "  car scale %g %g %g stScale %g bbox %g %g %g .. %g %g %g damage %g %g\n", inst->positionScale_m[0],
					inst->positionScale_m[1], inst->positionScale_m[2], inst->stScale_m, lo[0], lo[1], lo[2], hi[0], hi[1], hi[2],
					r.d.morph[0], r.d.morph[1]);
		}
		fprintf(stderr, "  instance viewport %u current %u\n", (inst->viewport_m & 0x7f) / 29, vp->index_m);
		fprintf(stderr, "  viewport light w %g %g %g brightness %g ambient w %g\n", AP_F4(vp->lightColours_m[0].m_Vector)[3],
				AP_F4(vp->lightColours_m[1].m_Vector)[3], AP_F4(vp->lightColours_m[2].m_Vector)[3], vp->brightness_m,
				AP_F4(vp->ambientColour_m.m_Vector)[3]);
		fprintf(stderr, "  camera %g %g %g fwd %g %g %g\n", cam[0], cam[1], cam[2], wc[0][2], wc[1][2], wc[2][2]);
		fprintf(stderr, "  program %d st %g %g %g %g emissive %g reflect %g ambient %g %g %g", r.d.program, r.d.st[0], r.d.st[1],
				r.d.st[2], r.d.st[3], r.d.emissive, r.d.reflect, r.d.ambient[0], r.d.ambient[1], r.d.ambient[2]);
		for (int i = 0; i < 3; i++)
			fprintf(stderr, " L%d dir %g %g %g col %g %g %g", i, r.d.lightDir[i][0], r.d.lightDir[i][1], r.d.lightDir[i][2],
					r.d.lightCol[i][0], r.d.lightCol[i][1], r.d.lightCol[i][2]);
		fprintf(stderr, "\n");
	}
	static const char *skipMesh = getenv("DPL_PC_SKIP_MESH");   // debug: comma-separated hex mesh pointers not drawn
	if (skipMesh)
		for (const char *p = skipMesh; *p;) {
			char *e;
			unsigned long long m = strtoull(p, &e, 16);
			if (e == p) break;
			if (m == (unsigned long long)(uintptr_t)key) return;
			p = *e == ',' ? e + 1 : e;
		}
	fc.draws.push_back(r);
	fc.batches.push_back(b);
	g_recorded++;
}

void record_static(StaticSubModel *sm, const VuInstance *inst, const float st1[2], const float st2[2], int alpha, const Lights &lights) {
	static const float noMorph[2] = {0.0f, 0.0f};
	record_model(sm, subModelSubstance, sm->geometryType_m == 6 ? Program::DLC : Program::D4DL, inst, st1, st2, alpha, lights, noMorph);
}

template <class I>
const I *instance_of(DmaEntry *entry) {
	return (const I *)&entry->_anon0.refEntry.nextTag;
}

}  // namespace

// ---- shadow volumes -----------------------------------------------------------------------------------------
// The raw shadow geometry (ShadowModel::shadowModels_m[which].rawGeometry) is a VIF stream of batches, each run
// by vuSH (chain 2, SH_DRAW) with TOP = the batch, ITOP = its triangle count: qw i (< 26) = the triangle's vertex
// offsets xyz, qw 26 + i its 3 neighbours (triangle offsets), qw 52 + i its normal (1.15 fixed), qw 78 + k the
// vertex positions (integers, scaled by positionScale).
namespace {
struct ShadowBatch {
	unsigned itop;
	pcrt::vector<std::array<int32_t, 4>> q;   // the batch's qwords from TOP
};
struct ShadowGeometry {
	uint64_t signature = 0;
	bool ok = false;
	pcrt::vector<ShadowBatch> batches;
};
pcrt::unordered_map<const void *, ShadowGeometry> g_shadowCache;

const ShadowGeometry *shadow_geometry(const uint8_t *raw, size_t bytes) {
	ShadowGeometry &g = g_shadowCache[raw];
	const uint64_t sig = geometry_signature(raw, bytes);
	if (g.signature == sig && g.ok) return &g;
	g.signature = sig;
	g.batches.clear();
	g.ok = run_vif(raw, bytes, [&](const VuMem &mem, unsigned itop) {
		ShadowBatch b;
		b.itop = itop;
		unsigned top = 78;   // through the highest vertex the triangles use
		for (unsigned i = 0; i < itop && i < 26; i++)
			for (int k = 0; k < 3; k++) top = std::max(top, 78u + ((unsigned)mem.q[i][k] & 0x3ff) + 1);
		top = std::min(top, 1024u);
		b.q.resize(std::max(top, 82u));
		for (unsigned k = 0; k < b.q.size(); k++) memcpy(b.q[k].data(), mem.q[k], 16);
		g.batches.push_back(std::move(b));
	});
	static bool logged = false;
	if (pcframe::verbose() && !logged && !g.batches.empty()) {
		logged = true;
		const ShadowBatch &b = g.batches[0];
		fprintf(stderr, "dpl_pc: shadow geometry %zu bytes, %zu batches, first itop %u tri0 %d %d %d nb0 %d %d %d n0 %d %d %d p0 %d %d %d\n",
				bytes, g.batches.size(), b.itop, b.q[0][0], b.q[0][1], b.q[0][2], b.q[26][0], b.q[26][1], b.q[26][2], b.q[52][0],
				b.q[52][1], b.q[52][2], b.q[78][0], b.q[78][1], b.q[78][2]);
	}
	return g.ok ? &g : nullptr;
}
}  // namespace

namespace pcframe {
// vuSH for one instance (geometry types 0 and 2: an unboned matrix at the instance): per batch, each triangle's
// flag = (normal . L < 0) xor invertShadows_g (L = the shadow direction in object space, qw13); flagged triangles
// are drawn as they are (c, b, a), the others moved by the extrusion e = -L * length / positionScale (c, b, a) + e,
// with a quad (b, a, a + e, b + e) / (c, b, b + e, c + e) / (a, c, c + e, a + e) on each edge whose neighbour is
// flagged. The count's sign is the screen winding (vB / vA), which GL's two-sided stencil reproduces.
void record_shadow(ShadowModel *model, DisplayList *dl, void *parent, unsigned viewport, unsigned which, float extrusion) {
	auto &sm = model->shadowModels_m[which];
	const uint8_t type = sm.shadowGeometryType_m;
	if (type > 2) return;
	if (!sm.rawGeometry.rawGeometry_m || !renderer_g) return;
	PS2Viewport *vp = nullptr;
	for (int i = 0; i < 8; i++)
		if (renderer_g->viewports_m[i] && renderer_g->viewports_m[i]->index_m == viewport) vp = renderer_g->viewports_m[i];
	if (!vp) return;
	const ShadowGeometry *geo = shadow_geometry(dpl_ptr32<uint8_t>(sm.rawGeometry.rawGeometry_m), (size_t)sm.rawGeometrySizeInQW_m * 16);
	if (!geo) return;
	// the instance matrix (MAm4 columns 0..3): the parent itself, or the boned instance's world transform
	const float *m = type == 1 ? (const float *)&((SPS2SimpleBonedInstance *)parent)->mtxWorldTransform : (const float *)parent;
	const float c1[3] = {m[4], m[5], m[6]}, c2[3] = {m[8], m[9], m[10]}, c3[3] = {m[12], m[13], m[14]};
	const float c0[3] = {c1[1] * c2[2] - c1[2] * c2[1], c1[2] * c2[0] - c1[0] * c2[2], c1[0] * c2[1] - c1[1] * c2[0]};
	const float *ps = sm.positionScale_m;
	const float *sd = AP_F4(vp->shadowDirection_m.m_Vector);
	const float L[3] = {c0[0] * sd[0] + c0[1] * sd[1] + c0[2] * sd[2], c1[0] * sd[0] + c1[1] * sd[1] + c1[2] * sd[2],
			c2[0] * sd[0] + c2[1] * sd[1] + c2[2] * sd[2]};
	const float e[3] = {-(L[0] * extrusion) * (1.0f / ps[0]), -(L[1] * extrusion) * (1.0f / ps[1]), -(L[2] * extrusion) * (1.0f / ps[2])};
	const int invert = invertShadows_g ? 0x80 : 0;
	FrameCommands &fc = frame(dl);
	FrameCommands::Volume vol{};
	vol.first = (uint32_t)(fc.volVerts.size() / 3);
	auto put = [&](const float p[3]) {   // object (quantised) -> world
		for (int l = 0; l < 3; l++) fc.volVerts.push_back(c0[l] * ps[0] * p[0] + c1[l] * ps[1] * p[1] + c2[l] * ps[2] * p[2] + c3[l]);
	};
	auto tri = [&](const float *a, const float *b, const float *c) { put(a); put(b); put(c); };
	// type 1, vuPEDShadow: the bones as VuPedSHInstance::setBoneToWorld sends them, S^-1 boneToObject S
	float boneM[32][4][3];
	unsigned numBones = 0;
	if (type == 1) {
		const MAm4 *bones = ((SPS2SimpleBonedInstance *)parent)->mtxBoneTransforms;
		if (!bones) return;
		numBones = std::min<unsigned>(sm.numBones_m, 32);
		for (unsigned bn = 0; bn < numBones; bn++)
			for (int c = 0; c < 4; c++) {
				const float *v = AP_F4(bones[bn].m_Matrix.col[c]);
				const float sc = c < 3 ? ps[c] : 1.0f;
				for (int l = 0; l < 3; l++) boneM[bn][c][l] = v[l] * (1.0f / ps[l]) * sc;
			}
	}
	auto ftoi = [](float f, float scale) {   // ftoi0 / ftoi15: truncating, saturating
		f *= scale;
		if (f >= 2147483648.0f) return (int32_t)0x7fffffff;
		if (f <= -2147483648.0f || f != f) return (int32_t)0x80000000u;
		return (int32_t)f;
	};
	for (const ShadowBatch &b : geo->batches) {
		pcrt::vector<std::array<int32_t, 4>> q = b.q;
		if (type == 1) {   // PED_SHADOW_BATCH_PREPROCESS: 18 vertices skinned in place (bone = w), then 26 normals
			if (q.size() < 96) q.resize(96);
			for (unsigned k = 78; k < 96; k++) {
				const unsigned bn = (unsigned)q[k][3];
				if (bn >= numBones) continue;
				const float p[3] = {(float)q[k][0], (float)q[k][1], (float)q[k][2]};
				for (int l = 0; l < 3; l++)
					q[k][l] = ftoi(boneM[bn][3][l] + boneM[bn][0][l] * p[0] + boneM[bn][1][l] * p[1] + boneM[bn][2][l] * p[2], 1.0f);
			}
			for (unsigned k = 0; k < 26; k++) {
				float v[3][3];
				for (int j = 0; j < 3; j++) {
					const unsigned at = 78u + ((unsigned)q[k][j] & 0x3ff);
					for (int l = 0; l < 3; l++) v[j][l] = at < q.size() ? (float)q[at][l] : 0.0f;
				}
				float u[3], w[3];
				for (int l = 0; l < 3; l++) {
					u[l] = (v[1][l] - v[0][l]) * ps[l];
					w[l] = (v[2][l] - v[0][l]) * ps[l];
				}
				q[52 + k][0] = ftoi(u[1] * w[2] - w[1] * u[2], 32768.0f);
				q[52 + k][1] = ftoi(u[2] * w[0] - w[2] * u[0], 32768.0f);
				q[52 + k][2] = ftoi(u[0] * w[1] - w[0] * u[1], 32768.0f);
			}
		}
		// SH_NORMAL_LOOP: the flags of entries 52..79 (into their w)
		for (unsigned k = 52; k < 80 && k < q.size(); k++) {
			const float n[3] = {(float)q[k][0] / 32768.0f, (float)q[k][1] / 32768.0f, (float)q[k][2] / 32768.0f};
			const float d = n[1] * L[1] + n[0] * L[0] + L[2] * n[2];
			q[k][3] = ((d < 0.0f ? 0x80 : 0) + invert) & 0x80;
		}
		auto pos = [&](int32_t off, float o[3]) {
			const unsigned k = 78u + ((unsigned)off & 0x3ff);
			for (int l = 0; l < 3; l++) o[l] = k < q.size() ? (float)q[k][l] : 0.0f;
		};
		auto flagged = [&](int32_t off) {
			const unsigned k = 52u + ((unsigned)off & 0x3ff);
			return k < q.size() && q[k][3] != 0;
		};
		for (unsigned i = 0; i < b.itop && i < 26; i++) {
			float a[3], bb[3], c[3];
			pos(q[i][0], a);
			pos(q[i][1], bb);
			pos(q[i][2], c);
			if (q[52 + i][3] != 0) {   // SH_FAR_FACE
				tri(c, bb, a);
				continue;
			}
			float ae[3], be[3], ce[3];
			for (int l = 0; l < 3; l++) { ae[l] = a[l] + e[l]; be[l] = bb[l] + e[l]; ce[l] = c[l] + e[l]; }
			tri(ce, be, ae);
			// quads (v1, v2, v3, v4) as the strip v1 v2 v4 v3
			auto quad = [&](const float *v1, const float *v2, const float *v3, const float *v4) { tri(v1, v2, v4); tri(v4, v2, v3); };
			if (flagged(q[26 + i][0])) quad(bb, a, ae, be);
			if (flagged(q[26 + i][1])) quad(c, bb, be, ce);
			if (flagged(q[26 + i][2])) quad(a, c, ce, ae);
		}
	}
	vol.count = (uint32_t)(fc.volVerts.size() / 3) - vol.first;
	if (!vol.count) return;
	float left, top, width, height;
	viewport_rect(vp, left, top, width, height);
	M4 clip = mul(projection(vp, width, height), from_ma(vp->worldToCamera_m));
	memcpy(vol.clip, clip.m, sizeof vol.clip);
	vol.viewport[0] = (int)left;
	vol.viewport[1] = (int)top;
	vol.viewport[2] = (int)width;
	vol.viewport[3] = (int)height;
	vol.scissor[0] = (int)left;
	vol.scissor[1] = (int)top;
	vol.scissor[2] = (int)(left + width) - 1;
	vol.scissor[3] = (int)(top + height) - 1;
	Batch bt{};
	{   // the shadow substance's bin (ShadowModel::addModel adds the geometry under it)
		Material *material = getShadowMaterial();
		Substance *s = material->materialType_m == 1 ? material->getAnimatedSubstance()
				: dpl_ptr32<Substance>(dpl_ptr32<SubstanceReference>(material->_anon12.firstSubstanceReference_m)->_anon0.substance_m);
		bt.bin = s ? s->bin_m : 0x23;
	}
	bt.seq = next_seq();
	bt.special = 8;
	bt.first = (uint32_t)fc.vols.size();
	fc.vols.push_back(vol);
	fc.batches.push_back(bt);
}

uint32_t mesh_vao(const void *key, int *count) {
	auto it = g_meshCache.find(key);
	if (it == g_meshCache.end() || !it->second.ok) return 0;
	Decoded &d = it->second;
	if (!d.uploaded) {
		pcgl::mesh(key, d.tris.data(), (int)d.tris.size());
		d.uploaded = true;
	}
	return pcgl::find_mesh(key, count);
}
}  // namespace pcframe

// ---- the hook ---------------------------------------------------------------------------------------------
// StaticSubModel::addModel (called from Lod::addModel in another file, so --wrap reaches it; the add*Instance
// builders it calls live in its own file and cannot be wrapped). Its last allocation from the display list's DMA
// buffer is the instance entry: a NEXT tag + UNPACK V3-32 of `count` qwords + the instance block; the count tells
// which builder made it.
namespace {
DmaEntry *last_instance_entry(DmaBuffer *buffer, unsigned &count) {
	uint8_t *end = (uint8_t *)buffer->firstEmpty;
	for (unsigned c : {6u, 7u, 8u, 9u, 10u, 11u, 14u}) {
		unsigned qwc = (c * 3 + 3) >> 2;
		DmaEntry *e = (DmaEntry *)(end - (qwc * 16 + 16));
		if ((uint8_t *)e < (uint8_t *)buffer->bufferStart) continue;
		const auto &tag = e->_anon0.refEntry.refTag;
		uint32_t unpack = tag.p[1];
		if (tag.id == 0x20 && tag.qwc == qwc && (unpack >> 24) == 0x68 && ((unpack >> 16) & 0xff) == c) {
			count = c;
			return e;
		}
	}
	return nullptr;
}

template <class I>
Lights d4_instance_lights(const I *inst) {
	Lights l;
	l.flags = inst->localLight_m;
	l.reflective = inst->reflectiveWeight_m;
	l.emissive = inst->emissiveWeight_m;
	return l;
}
template <class I>
Lights d4_local_lights(const I *inst) {
	Lights l = d4_instance_lights(inst);
	memcpy(l.localAmbient, inst->ambientColour_m, sizeof l.localAmbient);
	memcpy(l.localSunColour, inst->sunColour_m, sizeof l.localSunColour);
	return l;
}
template <class I>
Lights dl_lights(const I *inst) {
	Lights l;
	l.flags = inst->localLight_m;
	return l;
}
}  // namespace

WRAP(void, _ZN14StaticSubModel8addModelEP11DisplayListP4MAm4Pv4MAv4jbib, StaticSubModel *self, DisplayList *displayList,
		MAm4 *subModelToInstance, void *instance, MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha,
		bool fadeTest) {
	__real__ZN14StaticSubModel8addModelEP11DisplayListP4MAm4Pv4MAv4jbib(self, displayList, subModelToInstance, instance,
			positionAndStScale, viewport, localLights, alpha, fadeTest);
	if (pcgl::fast_frame()) return;   // DPL_PC_FAST_UNTIL: not drawn
	unsigned count = 0;
	DmaEntry *e = last_instance_entry(&displayList->dmaBuffer_m, count);
	if (!e) { g_skipped++; return; }
	static const float identity1[2] = {1.0f, 0.0f}, zero2[2] = {0.0f, 0.0f};
	switch (count) {
	case 8: {
		const VuD4DLInstance *inst = instance_of<VuD4DLInstance>(e);
		record_static(self, inst, inst->stTransform1_m, inst->stTransform2_m, alpha, d4_instance_lights(inst));
		break;
	}
	case 11: {
		const VuD4LitDLInstance *inst = instance_of<VuD4LitDLInstance>(e);
		record_static(self, inst, inst->stTransform1_m, inst->stTransform2_m, alpha, d4_local_lights(inst));
		break;
	}
	case 14: {
		const VuD4LitDLInstanceWithGif *inst = instance_of<VuD4LitDLInstanceWithGif>(e);
		record_static(self, inst, inst->stTransform1_m, inst->stTransform2_m, alpha, d4_local_lights(inst));
		break;
	}
	case 6:
		record_static(self, instance_of<VuDLInstance>(e), identity1, zero2, alpha, dl_lights(instance_of<VuDLInstance>(e)));
		break;
	case 9: {
		const VuLitDLInstance *inst = instance_of<VuLitDLInstance>(e);
		Lights l = dl_lights(inst);
		memcpy(l.localAmbient, inst->ambientColour_m, sizeof l.localAmbient);
		memcpy(l.localSunDirection, inst->sunDirection_m, sizeof l.localSunDirection);
		memcpy(l.localSunColour, inst->sunColour_m, sizeof l.localSunColour);
		record_static(self, inst, identity1, zero2, alpha, l);
		break;
	}
	}
}

// CarSubModel::addModel (called from Model::addModel in model.cpp): its instance entry is firstInstance_m; the
// substance is picked as addModel picks it (no side effects).
WRAP(void, _ZN11CarSubModel8addModelEP11DisplayListPv4MAv4jbi, CarSubModel *self, DisplayList *displayList, void *instance,
		MAv4 positionAndStScale, unsigned int viewport, bool localLights, int alpha) {
	__real__ZN11CarSubModel8addModelEP11DisplayListPv4MAv4jbi(self, displayList, instance, positionAndStScale, viewport, localLights, alpha);
	if (pcgl::fast_frame()) return;
	DmaEntry *e = dpl_ptr32<DmaEntry>(self->firstInstance_m);
	if (!e) { g_skipped++; return; }
	unsigned count = (e->_anon0.refEntry.refTag.p[1] >> 16) & 0xff;
	Material *material = dpl_ptr32<Material>(self->_anon0.material_m);
	Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else {
		unsigned n = material->numSubstances_m, which = (unsigned)((SLinearMorphInstance *)instance)->whichSubstance;
		substance = dpl_ptr32<Substance>(dpl_ptr32<SubstanceReference>(material->_anon12.firstSubstanceReference_m)[n ? which % n : which]._anon0.substance_m);
	}
	static const float identity1[2] = {1.0f, 0.0f}, zero2[2] = {0.0f, 0.0f};
	auto record = [&](const VuInstance *inst, uint32_t localLight, float damage1, float damage2, const float *amb, const float *dir,
			const float *col, uint32_t first = 0, int n = -1) {
		Lights l;
		l.flags = localLight;
		if (amb) {
			memcpy(l.localAmbient, amb, sizeof l.localAmbient);
			memcpy(l.localSunDirection, dir, sizeof l.localSunDirection);
			memcpy(l.localSunColour, col, sizeof l.localSunColour);
		}
		const float morph[2] = {damage1, damage2 - damage1};   // ACC.w = vf00.w + (damage1 - 1)
		const SLinearMorphInstance *morphInstance = (const SLinearMorphInstance *)instance;
		const Munge munge = {AP_F4(morphInstance->colour.m_Vector), (morphInstance->fZone1 + morphInstance->fZone1) * 0.5f};
		record_model(self, substance, Program::Car, inst, identity1, zero2, alpha, l, morph, &munge, nullptr, nullptr, first, n);
	};
	switch (count) {
	case 7: {
		const VuCarInstance *inst = instance_of<VuCarInstance>(e);
		record(inst, inst->localLight_m, inst->damage1_m, inst->damage2_m, nullptr, nullptr, nullptr);
		break;
	}
	case 10: {
		const VuLitCarInstance *inst = instance_of<VuLitCarInstance>(e);
		record(inst, inst->localLight_m, inst->damage1_m, inst->damage2_m, inst->ambientColour_m, inst->sunDirection_m, inst->sunColour_m);
		break;
	}
	case 14: {   // shiny (lit or not: the unlit one has localLight_m 0)
		const VuShinyLitCarInstance *inst = instance_of<VuShinyLitCarInstance>(e);
		bool lit = inst->localLight_m != 0;
		// Texture::fillDecompressHeader's passes: shiny 1 = env map 1, env map 2, texture, lighting; shiny 2 = texture,
		// lighting, env map 1 (vuD4SCAR, type 12 only; the other car types' vuSHINYCAR is not decoded)
		unsigned shiny = (unsigned)substance->numTextures_m >> 5;
		EnvPass env = {0, (uint64_t)inst->envMapALPHAReg_m[0] | (uint64_t)inst->envMapALPHAReg_m[1] << 32,
				(uint64_t)inst->envMapTESTReg_m[0] | (uint64_t)inst->envMapTESTReg_m[1] << 32, inst->envMapAlpha_m};
		const float morph[2] = {inst->damage1_m, inst->damage2_m - inst->damage1_m};
		Lights none;
		auto envPass = [&](unsigned which, uint32_t first, int n) {
			env.which = which;
			record_model(self, substance, Program::CarEnv, inst, identity1, zero2, alpha, none, morph, nullptr, &env, nullptr, first, n);
		};
		bool d4 = self->geometryType_m == 12;
		// The VU kicks every pass of one vertex batch before it reads the next batch, so the texture pass of a batch
		// writes Z before a later batch's env-map passes (Z tested, Z not written) draw: the passes go batch by batch
		const void *key = d4 && shiny != 0 ? decode_submodel(self, Program::Car) : nullptr;
		const pcrt::vector<uint32_t> *ends = key ? &g_meshCache[key].batchEnds : nullptr;
		if (!ends || ends->empty()) {
			record(inst, inst->localLight_m, inst->damage1_m, inst->damage2_m, lit ? inst->ambientColour_m : nullptr,
					inst->sunDirection_m, inst->sunColour_m);
			break;
		}
		uint32_t first = 0;
		for (uint32_t end : *ends) {
			if (end == first) continue;
			const int n = (int)(end - first);
			if (shiny == 1) { envPass(0, first, n); envPass(1, first, n); }
			record(inst, inst->localLight_m, inst->damage1_m, inst->damage2_m, lit ? inst->ambientColour_m : nullptr,
					inst->sunDirection_m, inst->sunColour_m, first, n);
			if (shiny == 2) envPass(0, first, n);
			first = end;
		}
		break;
	}
	default: g_skipped++; break;
	}
}

// PedSubModel::addModel (from Model::addModel in model.cpp): the bones are taken from the parent instance as the
// add*Instance builders take them (subModelToWorld * boneToObject[i]); vuD4PED replaces col0 by col1 x col2.
WRAP(void, _ZN11PedSubModel8addModelEP11DisplayListPv4MAv4jjb, PedSubModel *self, DisplayList *displayList, void *parent,
		MAv4 positionAndStScale, unsigned int viewport, unsigned int numBones, bool localLights) {
	__real__ZN11PedSubModel8addModelEP11DisplayListPv4MAv4jjb(self, displayList, parent, positionAndStScale, viewport, numBones, localLights);
	if (pcgl::fast_frame()) return;
	if (self->geometryType_m != 11) { g_skipped++; return; }
	DmaEntry *e = dpl_ptr32<DmaEntry>(self->firstInstance_m);
	if (!e) { g_skipped++; return; }
	SPS2SimpleBonedInstance *pi = (SPS2SimpleBonedInstance *)parent;
	if (numBones > 0x20) numBones = 0x20;
	Material *material = dpl_ptr32<Material>(self->_anon0.material_m);
	Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else {
		unsigned n = material->numSubstances_m, which = pi->whichSubstance;
		substance = dpl_ptr32<Substance>(dpl_ptr32<SubstanceReference>(material->_anon12.firstSubstanceReference_m)[n ? which % n : which]._anon0.substance_m);
	}
	static float bones[32][16];
	const MAm4 *boneToObject = pi->mtxBoneTransforms;
	if (!boneToObject) { g_skipped++; return; }
	M4 subModelToWorld = from_ma(pi->mtxWorldTransform);
	for (unsigned b = 0; b < numBones; b++) {
		M4 m = mul(subModelToWorld, from_ma(boneToObject[b]));
		const float *c1 = &m.m[4], *c2 = &m.m[8];
		m.m[0] = c1[1] * c2[2] - c1[2] * c2[1];
		m.m[1] = c1[2] * c2[0] - c1[0] * c2[2];
		m.m[2] = c1[0] * c2[1] - c1[1] * c2[0];
		m.m[3] = 0.0f;
		memcpy(bones[b], m.m, sizeof m.m);
	}
	const VuPedInstance *inst = instance_of<VuPedInstance>(e);
	Lights l;
	l.flags = inst->localLight_m;
	if (localLights) {
		const VuLitPedInstance *lit = instance_of<VuLitPedInstance>(e);
		memcpy(l.localAmbient, lit->ambientColour_m, sizeof l.localAmbient);
		memcpy(l.localSunDirection, lit->sunDirection_m, sizeof l.localSunDirection);
		memcpy(l.localSunColour, lit->sunColour_m, sizeof l.localSunColour);
	}
	Skin skin = {(int)numBones, bones, {inst->positionScale_m[0], inst->positionScale_m[1], inst->positionScale_m[2]},
			(inst->viewport_m & 0x7f) / 29};
	static const float identity1[2] = {1.0f, 0.0f}, zero2[2] = {0.0f, 0.0f}, noMorph[2] = {0.0f, 0.0f};
	static const float white[4] = {1.0f, 1.0f, 1.0f, 0.0f};   // DisplayList::addSubstance with no munge colour
	const Munge munge = {white, 0.0f};
	int alpha = (int)(inst->alpha_m * 128.0f);   // ftoi0
	record_model(self, substance, Program::Ped, inst, identity1, zero2, alpha, l, noMorph, &munge, nullptr, &skin);
	static const long boneFrame = getenv("DPL_PC_PED_BONES") ? atol(getenv("DPL_PC_PED_BONES")) : -1;   // debug
	if ((long)pcgl::frame_number() == boneFrame) {
		const void *key = decode_submodel(self, Program::Ped);
		float lo = 1e9f, hi = -1e9f;
		if (key)
			for (const auto &v : g_meshCache[key].tris) {
				lo = fminf(lo, fminf(v.dx, v.dy));
				hi = fmaxf(hi, fmaxf(v.dx, v.dy));
			}
		const M4 wc = from_ma(currentViewport_g->worldToCamera_m);
		auto cam = [&](const float *w) {
			float c[3];
			for (int r = 0; r < 3; r++) c[r] = wc.m[r] * w[0] + wc.m[4 + r] * w[1] + wc.m[8 + r] * w[2] + wc.m[12 + r];
			fprintf(stderr, " world %.2f %.2f %.2f cam %.2f %.2f %.2f", w[0], w[1], w[2], c[0], c[1], c[2]);
		};
		fprintf(stderr, "dpl_pc: ped sub-model %p: %zu verts, numBones %u, bone index %g..%g, root", (void *)self,
				key ? g_meshCache[key].tris.size() : (size_t)0, numBones, lo, hi);
		cam(&subModelToWorld.m[12]);
		fprintf(stderr, " bone0 w-row %g %g %g %g, t", bones[0][3], bones[0][7], bones[0][11], bones[0][15]);
		cam(&bones[0][12]);
		fprintf(stderr, " posScale %g %g %g\n   bone heights above root:", skin.posScale[0], skin.posScale[1], skin.posScale[2]);
		for (unsigned b = 0; b < numBones; b++) {
			const float *t = AP_F4(boneToObject[b].m_Matrix.col[3]);
			fprintf(stderr, " %u:%.2f/%.2f/%.2f", b, t[0], t[1], t[2]);
		}
		float ylo = 1e9f, yhi = -1e9f, wlo = 1e9f, whi = -1e9f;
		if (key)
			for (const auto &v : g_meshCache[key].tris) {
				const float pp[3] = {v.x * skin.posScale[0], v.y * skin.posScale[1], v.z * skin.posScale[2]};
				const float *bx = bones[(int)v.dx & 31], *by = bones[(int)v.dy & 31];
				const float yx = bx[1] * pp[0] + bx[5] * pp[1] + bx[9] * pp[2] + bx[13];
				const float yy = by[1] * pp[0] + by[5] * pp[1] + by[9] * pp[2] + by[13];
				const float y = (yx * v.dz + yy * v.m) / (v.dz + v.m);
				ylo = fminf(ylo, y);
				yhi = fmaxf(yhi, y);
				wlo = fminf(wlo, v.dz + v.m);
				whi = fmaxf(whi, v.dz + v.m);
			}
		fprintf(stderr, "\n   skinned world y %.2f .. %.2f, weight sum %g .. %g\n", ylo, yhi, wlo, whi);
		static bool skelOnce = false;
		if (!skelOnce) {
			skelOnce = true;
			CAutoPtr_const_CSkeleton_int_ sk = ((HAnimSystem *)_7hamster_g_aSingletons[ESingletonType_HAnimSystem])->GetSkeleton(0);
			const CSkeleton *skel = sk.m_pPointer;
			for (unsigned b = 0; skel && b < skel->m_pSkeletonHeader->nBones && b < 22; b++) {
				const float *bt = AP_F4(skel->m_pBones[b].baseTransform.m_Matrix.col[3]);
				const float *it = AP_F4(skel->m_pBones[b].inverseTransform.m_Matrix.col[3]);
				fprintf(stderr, "   skel bone %u %s parent %u base t %.2f %.2f %.2f inv t %.2f %.2f %.2f\n", b,
						skel->m_pBones[b].boneName, b ? skel->m_pParents[b] : 0, bt[0], bt[1], bt[2], it[0], it[1], it[2]);
			}
		}
	}
}

extern "C" void pc_models_frame_stats() {
	static const bool everyFrame = getenv("DPL_PC_TRACE_COP0") != nullptr;   // run-to-run diffing: the count every frame
	if (everyFrame) fprintf(stderr, "dpl_pc: drawn frame %llu models %u\n", (unsigned long long)pcgl::frame_number(), g_recorded);
	if (pcframe::verbose() && pcgl::frame_number() % 60 == 0)
		fprintf(stderr, "dpl_pc: models: %u recorded, %u skipped, %zu meshes cached\n", g_recorded, g_skipped, g_meshCache.size());
	g_recorded = g_skipped = 0;
}
