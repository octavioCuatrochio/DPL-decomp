// STATUS: PARTIAL Draw 0x2970b8 loops directly (PS2 calls boost::bind 0x3c2890 + out-of-line for_each 0x3c28f0: no dpl.h prototype for for_each, test sees the calls); 0x296f60 fails only on garbage m_size > 8 (tester?); 0x296fd8 port crashes in host strcasecmp on garbage szCommand pointer (tester?)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: Draw rewritten as PS2 (bind 0x3c2890 + for_each 0x3c28f0 out of line): PASS. Remaining: ctor/dtor diffs only in the mocked viewport <bytes> object that the real ported CPS2Viewport setters fill in PC layout; deleteViewport arg is that unmapped PC object; ProcessCommand garbage strcasecmp input
// bucket: manual   PS2 file: Projects/Driver4/Visuals/CGenericViewport.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/CGenericViewport.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x296c30 CGenericViewport::CGenericViewport
CGenericViewport::CGenericViewport() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CGenericViewport *pToCopy;
	// struct CGenericViewport *from;
	// struct CGenericViewport *p;
	m_vViewports.m_size = 0;
	CAutoPtr_IDrawToViewport_int_ drawToViewport = {static_cast<IDrawToViewport *>(this)};
	m_piViewport = ((IRenderer *)_7hamster_g_aSingletons[4])->CreateViewport2D(drawToViewport);
	CPS2Viewport *viewport = static_cast<CPS2Viewport *>(m_piViewport.m_pPointer);
	long aspect = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetDisplayAspect();
	float y = 0.125f;
	if (aspect == 2) {
		y = 0.0f;
	}
	viewport->CPS2Viewport::SetViewportPosition(0.0f, y);
	viewport = static_cast<CPS2Viewport *>(m_piViewport.m_pPointer);
	aspect = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetDisplayAspect();
	float h = 0.75f;
	if (aspect == 2) {
		h = 1.0f;
	}
	viewport->CPS2Viewport::SetViewportSize(1.0f, h);
	CAutoPtr_IUserCommand_int_ cmd = {static_cast<IUserCommand *>(this)};
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(cmd);
}

// 0x296d70 CGenericViewport::~CGenericViewport
CGenericViewport::~CGenericViewport() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CGenericViewport *pToCopy;
	// struct CGenericViewport *from;
	// struct CGenericViewport *p;
	// size_t size;
	// int __in_chrg;
	CAutoPtr_IUserCommand_int_ cmd = {static_cast<IUserCommand *>(this)};
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(cmd);
	((IRenderer *)_7hamster_g_aSingletons[4])->DeleteViewport(m_piViewport);
	// the PS2 deleting-destructor tail (vptr resets, __builtin_delete) is handled by C++
}

// 0x296e70 CGenericViewport::UnregisterViewport
void CGenericViewport::UnregisterViewport(struct CAutoPtr_IDrawToViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct CAutoPtr_IDrawToViewport_int_ *from;
	// size_t size;
	CAutoPtr_IDrawToViewport_int_ *first = &m_vViewports.m_array[0];
	CAutoPtr_IDrawToViewport_int_ *last = first + m_vViewports.m_size;
	// the PS2 calls the out-of-line std::find instance (0x3c2790); the iterator tag is passed as 0
	CAutoPtr_IDrawToViewport_int_ *it = find_hamster__CAutoPtr_IDrawToViewport__int_____hamster__CAutoPtr_IDrawToViewport__int___(
		first, last, piViewport, (random_access_iterator_tag)0);
	last = &m_vViewports.m_array[0] + m_vViewports.m_size;   // the asm re-reads the size after the call
	if (it == last) {
		return;
	}
	int remaining = (int)(m_vViewports.m_size - (size_t)(it - first)) - 2;
	CAutoPtr_IDrawToViewport_int_ *dst = it;
	CAutoPtr_IDrawToViewport_int_ *src = it + 1;
	while (remaining != -1) {
		dst->m_pPointer = src->m_pPointer;
		dst++;
		src++;
		remaining--;
	}
	m_vViewports.m_size = m_vViewports.m_size - 1;
}

// 0x296f60 CGenericViewport::RegisterViewport
void CGenericViewport::RegisterViewport(struct CAutoPtr_IDrawToViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	CAutoPtr_IDrawToViewport_int_ *first = &m_vViewports.m_array[0];
	CAutoPtr_IDrawToViewport_int_ *last = first + m_vViewports.m_size;
	// the PS2 calls the out-of-line std::find instance (0x3c2790); the iterator tag is passed as 0
	CAutoPtr_IDrawToViewport_int_ *it = find_hamster__CAutoPtr_IDrawToViewport__int_____hamster__CAutoPtr_IDrawToViewport__int___(
		first, last, piViewport, (random_access_iterator_tag)0);
	last = &m_vViewports.m_array[0] + m_vViewports.m_size;   // the asm re-reads the size after the call
	if (it == last) {
		it->m_pPointer = piViewport.m_pPointer;
		m_vViewports.m_size = m_vViewports.m_size + 1;
	}
}

// 0x296fd8 CGenericViewport::ProcessCommand
void CGenericViewport::ProcessCommand(char *szCommand, char *unused1) {
	// the PS2 compares the FIRST string ($5; $6 unused): dpl.h's parameter names are swapped
	if (strcasecmp(szCommand, "update_viewports") != 0) {
		return;
	}
	CPS2Viewport *viewport = static_cast<CPS2Viewport *>(m_piViewport.m_pPointer);
	long aspect = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetDisplayAspect();
	float y = 0.125f;
	if (aspect == 2) {
		y = 0.0f;
	}
	viewport->CPS2Viewport::SetViewportPosition(0.0f, y);
	viewport = static_cast<CPS2Viewport *>(m_piViewport.m_pPointer);
	aspect = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetDisplayAspect();
	float h = 0.75f;
	if (aspect == 2) {
		h = 1.0f;
	}
	viewport->CPS2Viewport::SetViewportSize(1.0f, h);
}

// 0x2970b8 CGenericViewport::Draw
void CGenericViewport::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// PS2: for_each(begin, end, boost::bind(&IDrawToViewport::Draw, _1, piViewport)), both out of line (0x3c2890, 0x3c28f0)
	dpl_anon_1 pmf{};                        // PS2 pointer-to-member constant at 0x4435e8: delta 0, index 3 (virtual slot), delta2 0
	pmf.__delta = 0;
	pmf.__index = 3;
	pmf.__pfn_or_delta2.__delta2 = 0;
	CAutoPtr_IDrawToViewport_int_ *first = &m_vViewports.m_array[0];
	CAutoPtr_IDrawToViewport_int_ *last = first + m_vViewports.m_size;
	auto bound = boost___bi__bind_t_void__boost___mfi__cmf1_void__IDrawToViewport__hamster__CAutoPtr_IViewport__int_____boost___bi__list_av_2_boost__arg_1___hamster__CAutoPtr_IViewport__int_____type__boost__bind_void__IDrawToViewport__hamster__CAutoPtr_IViewport__int___boost__arg_1___hamster__CAutoPtr_IViewport__int___(pmf, arg_1_{}, piViewport);
	for_each_hamster__CAutoPtr_IDrawToViewport__int_____boost___bi__bind_t_void__boost___mfi__cmf1_void__IDrawToViewport__hamster__CAutoPtr_IViewport__int_____boost___bi__list2_boost__arg_1___boost___bi__value_hamster__CAutoPtr_IViewport__int_________(first, last, bound);
}

