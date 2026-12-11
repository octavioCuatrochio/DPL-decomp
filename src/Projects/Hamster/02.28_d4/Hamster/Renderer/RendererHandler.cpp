// STATUS: PORTED untested: 0x3cb390(CreateRenderer: PS2 crashes on random inputs; reviewed twice against asm: main renderer branch creates singleton 4 and stores this+0x1c, else CreateObject(Renderer)+GetFactoryName, push_back node, Initialise, DeleteRenderer on failure)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/RendererHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/RendererHandler.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"
#include <float.h>
#include <limits.h>
#include <cmath>

// PS2 FPU: x / 0 gives +-max float (no Inf/NaN); cvt.w.s truncates and saturates.
static float ps2_div(float a, float b) {
	if (b == 0.0f) {
		bool neg = (std::signbit(a) != std::signbit(b));
		return neg ? -FLT_MAX : FLT_MAX;
	}
	return a / b;
}
static int32_t ps2_cvt_w(float x) {
	if (x >= 2147483648.0f) return INT_MAX;
	if (x <= -2147483648.0f) return INT_MIN;
	return (int32_t)x;
}

// 0x3caf60 CRendererHandler::CRendererHandler
CRendererHandler::CRendererHandler() {
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = &(this->m_contRenderers).m_end;
  this->m_next = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;

  (this->m_contRenderers).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_contRenderers;
  (this->m_contRenderers).m_end.prev = pfVar1;
  this->m_prev = (link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next;
  (this->m_contRenderers).m_allocator.m_num_freed = 0;
  (this->m_contRenderers).m_allocator.m_size = 0;
  (this->m_contRenderers).m_end.next = pfVar1;
}

// 0x3cb1b8 CRendererHandler::~CRendererHandler
CRendererHandler::~CRendererHandler() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct void_hamster__SHamsterDelete d;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IRenderer_int__2_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
  IRenderer *pPointer;
  size_t sVar1;
  size_t sVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  void_hamster__SHamsterDelete d;

  ((CLoop *)(_7hamster_g_aSingletons[0xe]))->CLoop::RemoveTimeFrame((ITimeFrame *)this);
  if ((this->m_contRenderers).m_allocator.m_size != 0) {
    pfVar4 = (this->m_contRenderers).m_end.prev;
    while( true ) {
      pfVar3 = pfVar4->prev;
      pfVar4->prev = (this->m_contRenderers).m_allocator.m_next_free;
      pPointer = (IRenderer *)pfVar4[1].prev;
      sVar1 = (this->m_contRenderers).m_allocator.m_num_freed;
      sVar2 = (this->m_contRenderers).m_allocator.m_size;
      (this->m_contRenderers).m_allocator.m_next_free = pfVar4;
      (this->m_contRenderers).m_allocator.m_num_freed = sVar1 + 1;
      (this->m_contRenderers).m_allocator.m_size = sVar2 - 1;
      pfVar3->next = &(this->m_contRenderers).m_end;
      (this->m_contRenderers).m_end.prev = pfVar3;
      d = void_hamster__SHamsterDelete();
      (&d)->operator()(pPointer);
      if ((this->m_contRenderers).m_allocator.m_size == 0) break;
      pfVar4 = (this->m_contRenderers).m_end.prev;
    }
  }
  pfVar4 = (this->m_contRenderers).m_end.next;
  pfVar3 = &(this->m_contRenderers).m_end;
  if (pfVar4 != pfVar3) {
    for (pfVar4 = pfVar4->next; pfVar4 != pfVar3; pfVar4 = pfVar4->next) {
    }
  }

  void_ri__chain__unlink_ITimeFrame__ri__chain__impl__DefaultGroupId_(*((link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *)&this->m_next));

  return;
}

// 0x3cb2d8 CRendererHandler::Initialise
void CRendererHandler::Initialise() {
  (this->m_piMainRenderer).m_pPointer = nullptr;
  ((CLoop *)(_7hamster_g_aSingletons[EObjectType_Loop]))->AddTimeFrame((ITimeFrame *)this, 10.0f);
  this->m_min_framerate = 10.0f;
  this->m_max_framerate = 1000.0f;
  return;
}

// 0x3cb330 CRendererHandler::DrawIfReady
void CRendererHandler::DrawIfReady() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IRenderer_int__2_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IRenderer_int__2_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	if (m_contRenderers.m_end.next != &m_contRenderers.m_end) {
		struct fixed_list_node_pointers *first = m_contRenderers.m_end.next;
		struct fixed_list_node_pointers *p = m_contRenderers.m_end.prev;
		for (;;) {
			fuz_inline::value<fuz_inline::node_t<decltype(m_contRenderers)>>(p).m_pPointer->DrawIfReady();
			if (first == p) break;
			p = p->prev;
		}
	}
}

// 0x3cb390 CRendererHandler::CreateRenderer
struct CAutoPtr_IRenderer_int_ CRendererHandler::CreateRenderer() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bMainRendererCreated;
	// struct CAutoPtr_IRenderer_int_ piRenderer;
	// creator_function_return_type p;
	// struct fixed_node_hamster__CAutoPtr_IRenderer_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_IRenderer_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  bool bMainRendererCreated;
  CAutoPtr_IRenderer_int_ CVar4;
  CAutoPtr_IRenderer_int_ piRenderer;
  
  if ((this->m_piMainRenderer).m_pPointer == (IRenderer *)0x0) {
    piRenderer.m_pPointer = (struct IRenderer *)(hamster__CreateObject(EObjectType_MainRenderer));
    _7hamster_g_aSingletons[4] = piRenderer.m_pPointer;
    (this->m_piMainRenderer).m_pPointer = piRenderer.m_pPointer;
  }
  else {
    CVar4.m_pPointer = (struct IRenderer *)(hamster__CreateObject(EObjectType_Renderer));
    hamster__GetFactoryName(EObjectType_Renderer);
    piRenderer.m_pPointer = CVar4.m_pPointer;
  }
  pfVar1 = (this->m_contRenderers).m_allocator.m_next_free;
  if ((this->m_contRenderers).m_allocator.m_num_freed == 0) {
    pfVar1[1].prev = (fixed_list_node_pointers *)piRenderer.m_pPointer;
    (this->m_contRenderers).m_allocator.m_next_free = (fixed_list_node_pointers *)&pfVar1[1].next;
  }
  else {
    pfVar2 = ((this->m_contRenderers).m_allocator.m_next_free)->prev;
    pfVar1[1].prev = (fixed_list_node_pointers *)piRenderer.m_pPointer;
    (this->m_contRenderers).m_allocator.m_next_free = pfVar2;
    (this->m_contRenderers).m_allocator.m_num_freed =
         (this->m_contRenderers).m_allocator.m_num_freed - 1;
  }
  pfVar2 = (this->m_contRenderers).m_end.prev;
  (this->m_contRenderers).m_allocator.m_size = (this->m_contRenderers).m_allocator.m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &(this->m_contRenderers).m_end;
  ((this->m_contRenderers).m_end.prev)->next = pfVar1;
  (this->m_contRenderers).m_end.prev = pfVar1;
  bMainRendererCreated = ((piRenderer.m_pPointer))->Initialise();
  if (!bMainRendererCreated) {
    (this)->DeleteRenderer(piRenderer);
  }
  return CAutoPtr_IRenderer_int_{(decltype(CAutoPtr_IRenderer_int_::m_pPointer))(piRenderer.m_pPointer)};
}

// 0x3cb4b0 CRendererHandler::DeleteRenderer
void CRendererHandler::DeleteRenderer(struct CAutoPtr_IRenderer_int_ &rpiRenderer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IRenderer_int_ &__val;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IRenderer_int__2_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct CAutoPtr_IRenderer_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct CAutoPtr_IRenderer_int_ &lhs;
	// struct CAutoPtr_IRenderer_int_ &r;
	// struct CAutoPtr_IRenderer_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// std::find over the list for rpiRenderer, then fixed_list::erase (both inlined on the PS2)
	using Node = fuz_inline::node_t<decltype(m_contRenderers)>;
	struct fixed_list_node_pointers *it = fuz_inline::find_if(m_contRenderers, [&](CAutoPtr_IRenderer_int_ &v) { return v.m_pPointer == rpiRenderer.m_pPointer; });
	fuz_inline::erase(m_contRenderers, it);
	if (rpiRenderer.m_pPointer == m_piMainRenderer.m_pPointer) {
		m_piMainRenderer.m_pPointer = nullptr;
		void_hamster__DeleteSingletonObjectVar_IRenderer_(EObjectType_MainRenderer);
	} else {
		void_hamster__SHamsterDelete d;
		d(rpiRenderer.m_pPointer);
	}
}

// 0x3cb568 CRendererHandler::Step
void CRendererHandler::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IRenderer_int__2_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IRenderer_int__2_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// uint32 t;
	// float &__b;
	// float hz;
	if (m_contRenderers.m_end.next != &m_contRenderers.m_end) {
		struct fixed_list_node_pointers *first = m_contRenderers.m_end.next;
		struct fixed_list_node_pointers *p = m_contRenderers.m_end.prev;
		for (;;) {
			fuz_inline::value<fuz_inline::node_t<decltype(m_contRenderers)>>(p).m_pPointer->DrawIfReady();
			if (first == p) break;
			p = p->prev;
		}
	}
	int32 now = (int32)AP_COP0_COUNT();
	int32 elapsed = (int32)((uint32)now - (uint32)m_previous_render_time.time_);
	float maxRate = m_max_framerate;
	m_previous_render_time.time_ = now;
	float rate = ps2_div(1.0f, (float)elapsed * vu0_from_bits(0x31690453)) + 1.0f;
	float *chosen = &rate;
	if (maxRate < rate) chosen = &m_max_framerate;
	if (*chosen < m_min_framerate) chosen = &m_min_framerate;
	float fps = *chosen;
	m_paused = (fps == 0.0f);
	if (fps != 0.0f) {
		float k = vu0_from_bits(0x31690453);
		float big = vu0_from_bits(0x4d8ca000);
		float stepRemainF = (float)m_step_remain.difference_;
		float oldStepTimeF = (float)m_step_time.difference_;
		float newStepF = ps2_div(1.0f, fps) * big;
		stepRemainF = stepRemainF * k;
		oldStepTimeF = oldStepTimeF * k;
		float ratio = ps2_div(stepRemainF, oldStepTimeF);
		int32 newStep = ps2_cvt_w(newStepF);
		m_step_time.difference_ = newStep;
		float r = ratio * ((float)newStep * k);
		r = r * big;
		m_step_remain.difference_ = ps2_cvt_w(r);
	}
}

// 0x3cb6e8 CRendererHandler::SetMinimumFrameRate
void CRendererHandler::SetMinimumFrameRate(float fps) {
  this->m_min_framerate = fps;
  return;
}

// 0x3cb6f0 CRendererHandler::SetMaximumFrameRate
void CRendererHandler::SetMaximumFrameRate(float fps) {
  this->m_max_framerate = fps;
  return;
}

