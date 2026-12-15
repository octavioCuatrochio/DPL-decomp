// STATUS: PORTED untested: 0x2b84d8(PS2 never returns: random m_size countdown loops) 0x2b9470(PS2 crashes on every input) fails: 0x2b82e8/0x2b83f8(tester/dpl.h: PS2 vtable ptr at offset 0 is mapped to m_nChunkID; virtual base not modelled) 0x2b8f38(2/400 trials: random glyph index reads outside pFontData, PC/PS2 test worlds differ) | asm-reviewed line by line 2026-12-12: 0x2b9470 0x2b84d8
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: ctor FAIL only on in_chrg=0 trials (C++ ctor always builds the virtual base); GetDimensions/Print stringBuf FAIL was CTextStrings::GetString returning a 1-byte char "" read as UTF16 (fixed 2026-12-14, now PASS)
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Font/CFont.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Font/CFont.cpp
#include "dpl.h"
#include "ps2_varargs.h"
#include "ps2_stub.h"
#include <string.h>

// CHARDATA is only forward-declared in dpl.h. Layout from the asm (8 bytes, font file data):
//   +0 u16 unicode code point (sorted table)
//   +2 u16 width:6 | height:6 | texture page:4
//   +4 u32 u:8 | v:8 | xoffset:5 | yoffset:5 | ybaseline:5 | ... | substance:1 (bit 31)
struct CHARDATA {
	uint16 unicode;
	uint16 sizeInfo;
	uint32 texInfo;
};

// CGameFont::LINEINFO / FONTCHAR / FONTWINDOW are opaque in dpl.h; their layouts from the asm.
struct GameFontLineInfo {   // CGameFont::LINEINFO, 16 bytes
	int32 offset;           // first processed char of the line
	int32 count;            // number of processed chars
	float width;
	float y;
};
struct GameFontChar {       // CGameFont::FONTCHAR, 8 bytes
	uint16 index;           // CHARDATA index
	uint16 pad;             // never written by the PS2 (stale stack bytes)
	float x;
};
struct GameFontWindow {     // FONTWINDOW, 16 bytes
	int32 x;
	int32 y;
	int32 w;
	int32 h;
};

static inline GameFontWindow font_window(const FONTWINDOW &w) {
	GameFontWindow r;
	memcpy(&r, &w, sizeof(r));
	return r;
}

static inline GameFontLineInfo font_line(const CGameFont *f, uint32 i) {
	GameFontLineInfo r;
	memcpy(&r, &f->processedLines.m_array[i * 4], sizeof(r));
	return r;
}

static inline void font_push_line(CGameFont *f, const GameFontLineInfo &li) {
	if (f->processedLines.m_size < 20) {
		memcpy(&f->processedLines.m_array[f->processedLines.m_size * 4], &li, sizeof(li));
		f->processedLines.m_size = f->processedLines.m_size + 1;
	}
}

static inline uint16 font_char_index(const CGameFont *f, uint32 i) {
	uint16 r;
	memcpy(&r, &f->processedChars.m_array[i * 2], sizeof(r));
	return r;
}

static inline float font_char_x(const CGameFont *f, uint32 i) {
	float r;
	memcpy(&r, &f->processedChars.m_array[i * 2 + 1], sizeof(r));
	return r;
}

static inline void font_set_char_x(CGameFont *f, uint32 i, float x) {
	memcpy(&f->processedChars.m_array[i * 2 + 1], &x, sizeof(x));
}

// PS2 cvt.w.s: truncate toward zero, saturating.
static inline int32 ps2_cvt_w_s(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32)0x80000000;
	return (int32)f;
}

// PS2 max.s
static inline float ps2_max(float a, float b) {
	return (a < b) ? b : a;
}

// 0x2b82e8 CGameFont::CGameFont
CGameFont::CGameFont(int unused0) {
	// unused0 is the compiler's "in charge" flag: it sets up the virtual CChunkDataReceiver base.
	// asm: the virtual base is set up when __in_chrg ($5) != 0; unused0 ($6) is never read. Built most-derived only (PC callers and the PS2 ones): always in charge.
	_vb9632 = static_cast<CChunkDataReceiver *>(this);
	_vb9632->m_nChunkID = 0x4b4e4246; // 'FBNK'
	spriteInstance.whichSubstance = 0;
	spriteInstance.materialID.handle_m = 0xcccccccc;
	processedLines.m_size = 0;
	processedChars.m_size = 0;
	bFontLoaded = false;
	pFontBuffer = nullptr;
	pFontData = nullptr;
	pKerningData = nullptr;
	nUnicodeChars = 0;
	iFontHeight = 0;
	iSpaceWidth = 0;
	iTabWidth = 0;
	iFixedWidth = 0;
	fontFlags = 0;
	spriteInstance.numSprites = 0;
	justifyMode = EJustify_Left;
	{
		float one[4] = {1.0f, 1.0f, 1.0f, 1.0f};
		memcpy(&fontColour.m_Vector, one, sizeof(one));
	}
	fXScaleFactor = 1.0f;
	fYScaleFactor = 1.0f;
	CGameFont::SetPosition(0.0f, 0.0f, -1.0f);
	fSpacing = 0.0f;
}

// 0x2b83f8 CGameFont::~CGameFont
CGameFont::~CGameFont() {
	// The PS2 body only runs the (empty) element destructors of processedChars / processedLines;
	// mainChunk and the IDebugGameFont base are destroyed by the compiler.
	// empty in original
}

// 0x2b84d8 CGameFont::ProcessString
void CGameFont::ProcessString(UTF16 *pString, bool bLineLooping) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 uni;
	// UTF16 lastuni;
	// LINEINFO li;
	// FONTCHAR pc;
	// float relativeX;
	// float relativeY;
	// float wordWidth;
	// float charW;
	// float kernX;
	// int c;
	// size_t size;
	// size_t index;
	// float offset;
	enum { C_NORMAL, C_NEWLINE, C_CR, C_SPACE, C_NBSP, C_HALF, C_QUARTER, C_HAIR, C_EM, C_ZERO };

	processedChars.m_size = 0;
	processedLines.m_size = 0;

	GameFontLineInfo li;
	li.width = 0.0f;
	float relativeX = li.width;
	li.offset = 0;
	li.y = fYPos;
	float relativeY = relativeX;
	li.count = 0;
	maxWidth = relativeX;
	maxHeight = (float)iFontHeight * fYScaleFactor * masterScaleFactor;
	float wordWidth = relativeX;

	GameFontChar pc;
	pc.index = 0;
	pc.pad = 0;
	pc.x = 0.0f;

	if (*pString != 0) {
		UTF16 lastuni = 0;
		do {
			UTF16 c = *pString;
			pString = pString + 1;

			int kind;
			if (c == 0x2008) {
				kind = C_HALF;
			} else if (c < 0x2009) {
				if (c < 0x1161) {
					if (c >= 0x115f || c == 0x20) {
						kind = C_SPACE;
					} else if (c < 0x21) {
						if (c < 10) kind = C_NORMAL;
						else if (c < 0xd) kind = C_NEWLINE;
						else if (c == 0xd) kind = C_CR;
						else kind = C_NORMAL;
					} else {
						if (c == 0xa0) kind = C_NBSP;
						else if (c < 0xa0) kind = C_NORMAL;
						else if (c >= 0xf0d) kind = C_NORMAL;
						else if (c < 0xf0b) kind = C_NORMAL;
						else kind = C_ZERO;
					}
				} else if (c < 0x2006) {
					if (c >= 0x2003) kind = C_SPACE;
					else if (c == 0x2001) kind = C_SPACE;
					else if (c >= 0x2002) kind = C_HALF;
					else if (c == 0x2000) kind = C_EM;
					else kind = C_NORMAL;
				} else {
					if (c == 0x2006) kind = C_HALF;
					else if (c == 0x2007) kind = C_SPACE;
					else kind = C_NORMAL;
				}
			} else if (c < 0x202f) {
				if (c >= 0x202a) kind = C_ZERO;
				else if (c >= 0x2010) {
					if (c == 0x2027) kind = C_ZERO;
					else if (c < 0x2027) kind = C_NORMAL;
					else kind = C_NEWLINE;
				} else if (c >= 0x200b) kind = C_ZERO;
				else if (c == 0x2009) kind = C_QUARTER;
				else if (c == 0x200a) kind = C_HAIR;
				else kind = C_NORMAL;
			} else if (c == 0xfeff) {
				kind = C_ZERO;
			} else if (c > 0xfeff) {
				if (c == 0xffa0) kind = C_SPACE;
				else if (c < 0xffa0) kind = C_NORMAL;
				else if (c > 0xfffb) kind = C_NORMAL;
				else if (c < 0xfff9) kind = C_NORMAL;
				else kind = C_ZERO;
			} else {
				if (c == 0x3000) kind = C_SPACE;
				else if (c >= 0x3001) kind = (c == 0x3164) ? C_SPACE : C_NORMAL;
				else kind = (c == 0x202f) ? C_HALF : C_NORMAL;
			}

			float charW = 0.0f;
			switch (kind) {
			case C_CR:
				if (*pString == 10) pString = pString + 1;
				// fallthrough
			case C_NEWLINE: {
				li.width = relativeX;
				li.count = (int32)processedChars.m_size - li.offset;
				if (li.count != 0) font_push_line(this, li);
				float lineH = (float)iFontHeight * fYScaleFactor * masterScaleFactor;
				float w = li.width;
				li.width = 0.0f;
				maxWidth = ps2_max(w, maxWidth);
				relativeX = li.width;
				li.y = li.y + lineH;
				li.offset = li.offset + li.count;
				relativeY = relativeY + lineH;
				wordWidth = relativeX;
				charW = relativeX;
				li.count = 0;
				break;
			}
			case C_SPACE: {
				float sp = (float)iSpaceWidth * fXScaleFactor * masterScaleFactor;
				li.count = (int32)processedChars.m_size - li.offset;
				wordWidth = 0.0f;
				li.width = relativeX;
				charW = 0.0f;
				relativeX = relativeX + sp;
				break;
			}
			case C_NBSP:
				charW = (float)iSpaceWidth * fXScaleFactor * masterScaleFactor;
				break;
			case C_HALF:
			case C_QUARTER: {
				float scale = fXScaleFactor * ((kind == C_HALF) ? 0.5f : 0.25f);
				li.count = (int32)processedChars.m_size - li.offset;
				wordWidth = 0.0f;
				float sp = (float)iSpaceWidth * scale;
				li.width = relativeX;
				charW = 0.0f;
				sp = sp * masterScaleFactor;
				relativeX = relativeX + sp;
				break;
			}
			case C_HAIR: {
				float sp = fXScaleFactor * masterScaleFactor;
				li.count = (int32)processedChars.m_size - li.offset;
				wordWidth = 0.0f;
				li.width = relativeX;
				relativeX = relativeX + sp;
				charW = 0.0f;
				break;
			}
			case C_EM: {
				float sp = (float)iSpaceWidth;
				sp = sp + sp;
				li.count = (int32)processedChars.m_size - li.offset;
				wordWidth = 0.0f;
				li.width = relativeX;
				sp = sp * fXScaleFactor;
				charW = 0.0f;
				sp = sp * masterScaleFactor;
				relativeX = relativeX + sp;
				break;
			}
			case C_ZERO:
				charW = 0.0f;
				break;
			default: { // C_NORMAL
				int32 index = UnicodeCharLookup(c);
				if (index == 0xffff) {
					index = UnicodeCharLookup(0xfffe);
					if (index == 0xffff) {
						charW = 0.0f;
						break;
					}
				}
				uint32 flags = fontFlags;
				float kernX;
				if ((flags & 2) != 0 && c >= 0x30 && c < 0x3a) {
					kernX = 0.0f;
					charW = (float)iNumberWidth;
				} else if ((flags & 1) != 0 || (uint16)(c + 0xff) < 0x5e) {
					int32 fixedW = iFixedWidth;
					int32 w = pFontData[index].sizeInfo & 0x3f;
					float fw = (float)fixedW;
					kernX = 0.0f;
					float offset = (float)(fixedW - w) * 0.5f;
					float off = offset * fXScaleFactor;
					charW = fw - offset;
					off = off * masterScaleFactor;
					relativeX = relativeX + off;
					wordWidth = wordWidth + off;
				} else {
					float k = CheckKerning(c, lastuni);
					kernX = -k;
					const CHARDATA *cd = &pFontData[index];
					charW = (float)(int32)(((cd->texInfo >> 16) & 0x1f) + (cd->sizeInfo & 0x3f));
				}
				float kx = kernX * fXScaleFactor * masterScaleFactor;
				pc.index = (uint16)index;
				relativeX = relativeX + kx;
				wordWidth = wordWidth + kx;
				pc.x = relativeX;
				if (processedChars.m_size < 0x180) {
					memcpy(&processedChars.m_array[processedChars.m_size * 2], &pc, sizeof(pc));
					processedChars.m_size = processedChars.m_size + 1;
				}
				charW = charW + fSpacing;
				break;
			}
			}

			float adv = charW * fXScaleFactor * masterScaleFactor;
			relativeX = relativeX + adv;
			wordWidth = wordWidth + adv;
			if (bLineLooping) {
				GameFontWindow win = font_window(window);
				if ((float)win.w < relativeX) {
					if (li.width == 0.0f) {
						li.count = (int32)processedChars.m_size - li.offset;
						li.width = wordWidth;
						wordWidth = 0.0f;
					}
					font_push_line(this, li);
					float lineH = (float)iFontHeight * fYScaleFactor * masterScaleFactor;
					relativeX = wordWidth;
					li.offset = li.offset + li.count;
					maxWidth = ps2_max(li.width, maxWidth);
					li.y = li.y + lineH;
					int32 n = (int32)processedChars.m_size - li.offset;
					relativeY = relativeY + lineH;
					li.count = n;
					li.width = 0.0f;
					for (int32 i = n - 1; i >= 0; i--) {
						float base = font_char_x(this, (uint32)li.offset);
						uint32 at = (uint32)(li.offset + i);
						font_set_char_x(this, at, font_char_x(this, at) - base);
					}
				}
			}
			lastuni = c;
		} while (*pString != 0);
	}

	li.width = relativeX;
	float mw = maxWidth;
	if (relativeX < mw) {
		maxWidth = mw * 0.0015625f;
	} else {
		maxWidth = relativeX * 0.0015625f;
	}
	maxHeight = (relativeY + (float)iFontHeight * fYScaleFactor * masterScaleFactor) * 0.0020833334f;
	li.count = (int32)processedChars.m_size - li.offset;
	if (li.count != 0) font_push_line(this, li);
}

// 0x2b8da0 CGameFont::DrawLines
void CGameFont::DrawLines(CViewport *piView) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 line;
	// size_t index;
	EJustify mode = justifyMode;
	if (mode == EJustify_Right) {
		for (uint32 line = 0; line < processedLines.m_size; line++) {
			GameFontLineInfo li = font_line(this, line);
			GameFontWindow win = font_window(window);
			DrawProcessedCharacters(piView, (uint32)li.offset, (uint32)li.count,
			                        (float)(win.x + win.w) - li.width, li.y);
		}
	} else if (mode == EJustify_Centered) {
		for (uint32 line = 0; line < processedLines.m_size; line++) {
			GameFontLineInfo li = font_line(this, line);
			GameFontWindow win = font_window(window);
			DrawProcessedCharacters(piView, (uint32)li.offset, (uint32)li.count,
			                        (float)win.x + ((float)win.w - li.width) * 0.5f, li.y);
		}
	} else {
		for (uint32 line = 0; line < processedLines.m_size; line++) {
			GameFontLineInfo li = font_line(this, line);
			GameFontWindow win = font_window(window);
			DrawProcessedCharacters(piView, (uint32)li.offset, (uint32)li.count, (float)win.x, li.y);
		}
	}
	DrawSprites(piView);
}

// 0x2b8f38 CGameFont::DrawProcessedCharacters
void CGameFont::DrawProcessedCharacters(CViewport *piView, uint32 offset, uint32 count, float xPos, float yPos) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Sprite *spr;
	// float x;
	// float y;
	// float xo;
	// float yo;
	// float w;
	// float h;
	// int u;
	// int v;
	// int uw;
	// int vh;
	// uint32 page;
	// unsigned int containerId;
	// unsigned int id;
	// uint32 sub;
	// uint32 i;
	// size_t index;
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
	if (uMaxTPages == 0) return;
	uint32 page = 0;
	do {
		uint32 sub = 0;
		spriteInstance.materialID.handle_m = (uContainerID << 16) | page;
		if (uMaxSubstances != 0) {
			do {
				spriteInstance.whichSubstance = (int)sub;
				uint32 end = offset + count;
				for (uint32 i = offset; i < end; i++) {
					const CHARDATA *cd = &pFontData[font_char_index(this, i)];
					uint32 sizeInfo = cd->sizeInfo;
					if ((sizeInfo >> 12) != page) continue;
					uint32 texInfo = cd->texInfo;
					if ((texInfo >> 31) != sub) continue;

					float xo = (float)(int32)((texInfo >> 16) & 0x1f);
					float yo = (float)(int32)(((texInfo >> 21) & 0x1f) - ((texInfo >> 26) & 0x1f));
					uint32 h = (sizeInfo >> 6) & 0x3f;
					uint32 w = sizeInfo & 0x3f;
					float xs = fXScaleFactor;
					float ys = fYScaleFactor;
					float ms = masterScaleFactor;
					float x = xPos + xo * xs * ms;
					float y = yPos + yo * ys * ms;
					float hh = (float)(int32)h * ys * ms;
					float ww = (float)(int32)w * xs * ms;
					x = x + font_char_x(this, i);
					uint32 u = texInfo & 0xff;
					uint32 v = (texInfo >> 8) & 0xff;

					Sprite *spr = &sprites[spriteInstance.numSprites];
					float colour[4];
					if ((uint32)(cd->unicode - 0x2460) < 0x11) {
						float fc[4];
						memcpy(fc, &fontColour.m_Vector, sizeof(fc));
						colour[0] = 1.0f;
						colour[1] = 1.0f;
						colour[2] = 1.0f;
						colour[3] = fc[3];
					} else {
						memcpy(colour, &fontColour.m_Vector, sizeof(colour));
					}
					memcpy(&spr->colour.m_Vector, colour, sizeof(colour));
					spr->positionX = x * 0.0015625f;
					spr->positionY = y * 0.0020833334f;
					spr->sizeX = ww * 0.0015625f;
					spr->sizeY = hh * 0.0020833334f;
					spr->topLeftU = (float)(int32)u * 0.00390625f;
					spr->topLeftV = (float)(int32)v * 0.00390625f;
					spr->bottomRightU = (float)(int32)(u + w) * 0.00390625f;
					spr->bottomRightV = (float)(int32)(v + h) * 0.00390625f;
					spriteInstance.numSprites = spriteInstance.numSprites + 1;
					if (spriteInstance.numSprites == 0x80) {
						DrawSprites(piView);
					}
				}
				DrawSprites(piView);
				sub = sub + 1;
			} while (sub < uMaxSubstances);
		}
		page = page + 1;
	} while (page < uMaxTPages);
}

// 0x2b9270 CGameFont::UnicodeCharLookup
int32 CGameFont::UnicodeCharLookup(UTF16 c) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int v;
	int32 step = nUnicodeChars >> 2;
	int32 i = nUnicodeChars >> 1;
	while (step != 0) {
		uint16 code = pFontData[i].unicode;
		if (code == c) return i;
		if (code < c) i = i + step;
		else i = i - step;
		step = step >> 1;
	}
	const CHARDATA *data = pFontData;
	uint16 code = data[i].unicode;
	if (code < c) {
		int32 last = nUnicodeChars - 1;
		if (i < last) {
			const CHARDATA *p = &data[i + 1];
			for (;;) {
				uint16 pcode = p->unicode;
				i = i + 1;
				if (!(pcode < c)) break;
				if (!(i < last)) break;
				p = p + 1;
			}
		}
	} else if (c < code) {
		if (i > 0) {
			const CHARDATA *p = &data[i - 1];
			for (;;) {
				uint16 pcode = p->unicode;
				i = i - 1;
				if (!(c < pcode)) break;
				if (!(i > 0)) break;
				p = p - 1;
			}
		}
	}
	return (data[i].unicode == c) ? i : 0xffff;
}

// 0x2b9370 CGameFont::TranslateSpecial
void CGameFont::TranslateSpecial(UTF16 &uni) {
	switch (uni) {
	case 0xc0: case 0xc1: case 0xc2: case 0xc3: case 0xc4: case 0xc5:
		uni = 0x41;
		return;
	case 0xc7:
		uni = 0x43;
		return;
	case 0xc8: case 0xc9: case 0xca: case 0xcb:
		uni = 0x45;
		return;
	case 0xcc: case 0xcd: case 0xce: case 0xcf:
		uni = 0x49;
		return;
	case 0xd0:
		uni = 0x44;
		return;
	case 0xd1:
		uni = 0x4e;
		return;
	case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6: case 0xd8:
		uni = 0x4f;
		return;
	case 0xd9: case 0xda: case 0xdb: case 0xdc:
		uni = 0x55;
		return;
	case 0xdd:
		uni = 0x59;
		return;
	case 0xe0: case 0xe1: case 0xe2: case 0xe3: case 0xe4: case 0xe5:
		uni = 0x61;
		return;
	case 0xe7:
		uni = 0x63;
		return;
	case 0xe8: case 0xe9: case 0xea: case 0xeb:
		uni = 0x65;
		return;
	case 0xec: case 0xed: case 0xee: case 0xef:
		uni = 0x69;
		return;
	case 0xf1:
		uni = 0x6e;
		return;
	case 0xf2: case 0xf3: case 0xf4: case 0xf5: case 0xf6: case 0xf8:
		uni = 0x6f;
		return;
	case 0xf9: case 0xfa: case 0xfb: case 0xfc:
		uni = 0x75;
		return;
	case 0xfd: case 0xff:
		uni = 0x79;
		return;
	default:
		return;
	}
}

// 0x2b9470 CGameFont::GetDimensions
struct MAv2 CGameFont::GetDimensions(bool bLineLooping, uint32 textID, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// GetString inlined: direct TextManager call.
	UTF16 *buffer = ((ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager])->GetString(hText, textID);
	// PS2 MakeString<const UTF16 *>(stringBuf, buffer, marker, true).
	MakeString(stringBuf, buffer, marker, true);
	ProcessString(stringBuf, bLineLooping);
	processedChars.m_size = 0;
	processedLines.m_size = 0;
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2b95c0 CGameFont::DebugPrint
struct MAv2 CGameFont::DebugPrint(struct CAutoPtr_IViewport_int_ piView, char *szString, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// PS2 MakeString<const char *>(stringBuf, szString, marker, false).
	MakeString(stringBuf, szString, marker, false);
	if (bFontLoaded) {
		ProcessString(stringBuf, true);
		DrawLines(piView.m_pPointer);
		processedChars.m_size = 0;
		processedLines.m_size = 0;
	}
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2b96e8 CGameFont::DebugPrint
struct MAv2 CGameFont::DebugPrint(struct CAutoPtr_IViewport_int_ piView, UTF16 *szString, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// PS2 MakeString<const UTF16 *>(stringBuf, szString, marker, false).
	MakeString(stringBuf, szString, marker, false);
	if (bFontLoaded) {
		ProcessString(stringBuf, true);
		DrawLines(piView.m_pPointer);
		processedChars.m_size = 0;
		processedLines.m_size = 0;
	}
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2b9810 CGameFont::RegisterData
void CGameFont::RegisterData(uint32 containerID, struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// FONTHEADER *header;
	// unsigned int containerId;
	// FONTHEADER (not in dpl.h, font file data): u32 magic, u16 nChars, u8 height, u8 fixedWidth,
	// u8 spaceWidth, u8 tabWidth, u8 numberWidth, u8 maxTPages, u8 maxSubstances, pad; CHARDATA[] at +16.
	uint8 *header = (uint8 *)pFileChunker->GetChunkData(nChunk);
	uint32 magic;
	memcpy(&magic, header, sizeof(magic));
	if (magic != 0x40218f3e) return;
	uint16 nChars;
	memcpy(&nChars, header + 4, sizeof(nChars));
	CHARDATA *chars = (CHARDATA *)(header + 16);
	nUnicodeChars = nChars;
	iFontHeight = header[6];
	iSpaceWidth = header[8];
	iTabWidth = header[9];
	iFixedWidth = header[7];
	iNumberWidth = header[10];
	uMaxTPages = header[11];
	pKerningData = (uint8 *)(chars + nChars);
	uMaxSubstances = header[12];
	bFontLoaded = true;
	spriteInstance.sprites = sprites;
	spriteInstance.materialID.handle_m = containerID << 16;
	uContainerID = containerID;
	pFontData = chars;
	spriteInstance.numSprites = 0;
	masterScaleFactor = ((ISystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig])->GetMasterFontScale();
}

// 0x2baf20 CGameFont::SetPosition
void CGameFont::SetPosition(float x, float y, float w) {
	if (w <= 0.0f) {
		w = 1.0f;
	}
	GameFontWindow win;
	win.h = 0x400;
	win.w = ps2_cvt_w_s(w * 640.0f);
	win.x = ps2_cvt_w_s(x * 640.0f);
	win.y = ps2_cvt_w_s(y * 480.0f);
	memcpy(&window, &win, sizeof(win));
	fXPos = (float)win.x;
	fYPos = (float)win.y;
}

// 0x2bafa8 CGameFont::Print
struct MAv2 CGameFont::Print(struct CAutoPtr_IViewport_int_ piView, uint32 textID, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	UTF16 *buffer = GetString(textID);
	// PS2 MakeString<const UTF16 *>(stringBuf, buffer, marker, true).
	MakeString(stringBuf, buffer, marker, true);
	DrawString(piView.m_pPointer, stringBuf);
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2bb050 CGameFont::Print
struct MAv2 CGameFont::Print(struct CAutoPtr_IViewport_int_ piView, char *szString, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// PS2 MakeString<const char *>(stringBuf, szString, marker, true).
	MakeString(stringBuf, szString, marker, true);
	DrawString(piView.m_pPointer, stringBuf);
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2bb0e0 CGameFont::Print
struct MAv2 CGameFont::Print(struct CAutoPtr_IViewport_int_ piView, UTF16 *szString, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// PS2 MakeString<const UTF16 *>(stringBuf, szString, marker, true).
	MakeString(stringBuf, szString, marker, true);
	DrawString(piView.m_pPointer, stringBuf);
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2bb170 CGameFont::DrawString
void CGameFont::DrawString(CViewport *piView, UTF16 *pString) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	if (bFontLoaded) {
		ProcessString(pString, true);
		DrawLines(piView);
		processedChars.m_size = 0;
		processedLines.m_size = 0;
	}
}

// 0x2bb240 CGameFont::DrawSprites
void CGameFont::DrawSprites(CViewport *piView) {
	if (spriteInstance.numSprites != 0) {
		piView->AddSpriteInstance(&spriteInstance);
		spriteInstance.numSprites = 0;
	}
}

// 0x2bb280 CGameFont::CheckKerning
float CGameFont::CheckKerning(UTF16 uni, UTF16 lastuni) {
	// locals in the PS2 build (incl. inlined callees):
	// int x;
	// int y;
	UTF16 pair[2];
	pair[0] = uni;
	pair[1] = lastuni;
	TranslateSpecial(pair[0]);
	TranslateSpecial(pair[1]);
	uint32 a = pair[0];
	int32 x;
	if ((uint32)(a - 0x61) < 0x1a) {
		x = (int32)a - 0x47;
	} else if ((uint32)(a - 0x41) < 0x1a) {
		x = (int32)a - 0x41;
	} else {
		return 0.0f;
	}
	uint32 b = pair[1];
	int32 y;
	if ((uint32)(b - 0x61) < 0x1a) {
		y = (int32)b - 0x47;
	} else if ((uint32)(b - 0x41) < 0x1a) {
		y = (int32)b - 0x41;
	} else {
		return 0.0f;
	}
	return (float)(int32)pKerningData[y * 0x34 + x];
}

// 0x2bb350 CGameFont::GetString
UTF16 *CGameFont::GetString(uint32 textID) {
	return ((ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager])->GetString(hText, textID);
}

// 0x2bb388 CGameFont::GetDimensions
struct MAv2 CGameFont::GetDimensions(bool bLineLooping, char *szString, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// PS2 MakeString<const char *>(stringBuf, szString, marker, true).
	MakeString(stringBuf, szString, marker, true);
	ProcessString(stringBuf, bLineLooping);
	processedChars.m_size = 0;
	processedLines.m_size = 0;
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2bb4a0 CGameFont::GetDimensions
struct MAv2 CGameFont::GetDimensions(bool bLineLooping, UTF16 *szString, va_list marker) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// PS2 MakeString<const UTF16 *>(stringBuf, szString, marker, true).
	MakeString(stringBuf, szString, marker, true);
	ProcessString(stringBuf, bLineLooping);
	processedChars.m_size = 0;
	processedLines.m_size = 0;
	MAv2 result;
	result.m_Vector.v[0] = maxWidth;
	result.m_Vector.v[1] = maxHeight;
	return result;
}

// 0x2bb5b8 CGameFont::UnRegisterData
void CGameFont::UnRegisterData() {
	pKerningData = nullptr;
	bFontLoaded = false;
	pFontData = nullptr;
}

// ---- MakeString: shared body of both template instances ----
// Real PS2 signature: MakeString<T>(UTF16 *buffer, T szString, va_list marker, bool) (the bool is unused).
// marker is the PS2 va_list (8-byte slots).
static inline uint16 ms_fetch(const char *p) { return (uint16)(int16)(int8)*p; }
static inline uint16 ms_fetch(const UTF16 *p) { return *p; }

static inline bool ms_room(CGameFont *f, UTF16 *out) {
	return ((int32)((uintptr_t)out - (uintptr_t)f->stringBuf) >> 1) < 0x17e;
}

template <typename CH>
static void ms_make_string(CGameFont *f, UTF16 *out, const CH *fmt, dpl_va &va) {   // va: the PS2 8-byte argument slots (ps2_varargs.h)
	// numBuf: "%" then the digits / '.' of the spec; the index is a signed char on the PS2.
	char numStore[256];
	memset(numStore, 0, sizeof(numStore));
	char *numBuf = numStore + 128;
	numBuf[0] = '%';
	char tmp[512];

	for (;;) {
		if (fmt == nullptr) break;
		if (*fmt == 0) break;
		uint16 c = ms_fetch(fmt);
		fmt = fmt + 1;
		if (c != 0x25) {
			if (ms_room(f, out)) {
				*out = c;
				out = out + 1;
			}
			continue;
		}
		int8 numIdx = 1;
		bool bHaveNumbers;
		do {
			c = ms_fetch(fmt);
			bHaveNumbers = false;
			fmt = fmt + 1;
			switch (c) {
			case 0x25: // '%'
				if (ms_room(f, out)) {
					*out = 0x25;
					out = out + 1;
				}
				break;
			case 0x2e: case 0x30: case 0x31: case 0x32: case 0x33: case 0x34:
			case 0x35: case 0x36: case 0x37: case 0x38: case 0x39:
				bHaveNumbers = true;
				numBuf[numIdx] = (char)c;
				numIdx = (int8)(numIdx + 1);
				numBuf[numIdx] = '\0';
				break;
			case 0x43: case 0x63: { // 'C' 'c'
				uint16 ch = (uint16)va.w();
				if (ms_room(f, out)) {
					*out = ch;
					out = out + 1;
				}
				break;
			}
			case 0x58: case 0x64: case 0x69: case 0x75: case 0x78: // 'X' 'd' 'i' 'u' 'x'
			case 0x66: { // 'f'
				numBuf[numIdx] = (char)c;
				numIdx = (int8)(numIdx + 1);
				numBuf[numIdx] = '\0';
				if (c == 0x66) {
					double d = va.d();
					sprintf(tmp, numBuf, d);
				} else {
					int32 v = (int32)va.w();
					sprintf(tmp, numBuf, v);
				}
				if (tmp[0] != '\0') {
					const char *p = tmp;
					do {
						uint16 ch = (uint16)(int16)(int8)*p;
						p = p + 1;
						if (ms_room(f, out)) {
							*out = ch;
							out = out + 1;
						}
					} while (*p != '\0');
				}
				break;
			}
			case 0x73: { // 's'
				const char *s = (const char *)va.p();
				if (s != nullptr && *s != '\0') {
					const char *p = s;
					for (;;) {
						uint16 ch = (uint16)(int16)(int8)*p;
						p = p + 1;
						if (ms_room(f, out)) {
							*out = ch;
							out = out + 1;
						}
						if (p == nullptr) break;
						if (*p == '\0') break;
					}
				}
				break;
			}
			case 0x53:   // 'S'
			case 0x74: { // 't'
				const UTF16 *s;
				if (c == 0x53) {
					s = (const UTF16 *)va.p();
				} else {
					uint32 id = va.w();
					s = ((ITextManager *)_7hamster_g_aSingletons[ESingletonType_TextManager])->GetString(f->hText, id);
				}
				if (s != nullptr && *s != 0) {
					const UTF16 *p = s;
					for (;;) {
						uint16 ch = *p;
						p = p + 1;
						if (ms_room(f, out)) {
							*out = ch;
							out = out + 1;
						}
						if (p == nullptr) break;
						if (*p == 0) break;
					}
				}
				break;
			}
			default:
				break;
			}
		} while (bHaveNumbers);
	}
	*out = 0;
}

// 0x3c7be8 void CGameFont::MakeString<unsigned short *>
void CGameFont::MakeString(UTF16 *buffer, UTF16 *szString, va_list marker, bool unused3) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 c;
	// UTF16 *pStr;
	// char tmp[40];
	// char numBuf[16];
	// char n;
	// bool bHaveNumbers;
	// UTF16 *start;
	// char *pS;
	// UTF16 character;
	(void)unused3;
	dpl_va args(marker);
	ms_make_string<UTF16>(this, buffer, szString, args);
}

// 0x3c7ff8 void CGameFont::MakeString<char *>
void CGameFont::MakeString(UTF16 *buffer, char *szString, va_list marker, bool unused3) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 c;
	// UTF16 *pStr;
	// char tmp[40];
	// char numBuf[16];
	// char n;
	// bool bHaveNumbers;
	// UTF16 *start;
	// char *pS;
	// UTF16 character;
	(void)unused3;
	dpl_va args(marker);
	ms_make_string<char>(this, buffer, szString, args);
}
