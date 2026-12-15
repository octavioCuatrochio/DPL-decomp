// STATUS: PORTED untested: 0x214be8(PS2 crashed on all inputs, reviewed vs asm)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/TrafficLights.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/TrafficLights.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstring>
#include <new>

// VU0 vrsqrt Q = vf0.w / sqrt(|x|), truncated, clamped to FLT_MAX
static inline float vu0RsqrtQ(float x) {
	return vu0_rsqrt(1.0f, x);   // the root rounded to a float first, then 1 / root (both toward zero), as PCSX2
}

// attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> > (built inline on the PS2): the
// reference member has no constructor in dpl.h, so a local equivalent with the same layout; AddResult forwards to
// the original method.
struct CTLMAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	struct IgnoreSmashed_SAttractorTrafficLight_ m_pred;
	explicit CTLMAccessor(ICollector &collector) : m_collector(collector) {
		m_pred.m_region = nullptr;
	}
	void AddResult(struct attractor__Base &attractor, float distSq) override {
		reinterpret_cast<attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorTrafficLight___ *>(this)
			->attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorTrafficLight___::AddResult(attractor, distSq);
	}
};

// vf = v * rsqrt(dot(v, v)) over all four lanes
static inline void tlNormalise4(float out[4], const float v[4]) {
	float d = ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3];
	float q = vu0RsqrtQ(d);
	for (int l = 0; l < 4; l++) out[l] = v[l] * q;
}

// 0x2143b8 CTrafficLightManager::CTrafficLightManager
CTrafficLightManager::CTrafficLightManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CTrafficLightManager *pToCopy;
	// struct CTrafficLightManager *from;
	// struct CTrafficLightManager *p;
	// struct IDataObserver *from;
	// struct SObserverData obs;
	// struct SObserverData observer;
	// size_t index;
	// Hand-written from the asm (0x2143b8); PS2 vtable store: no PC equivalent
	this->m_fLightOffset = 0.35f;
	this->m_piRTTrafficLights.m_pPointer = nullptr;
	this->m_bVertsPresent = false;
	// inlined DataObservee<33>::RegisterObserver; std::find (0x3a20d8, a library template with no port symbol)
	// is written inline: first entry whose observer pointer equals this, else the end
	DataObservee_33_ *observee = (PropManager *)_7hamster_g_aSingletons[0x58];
	SObserverData observer;
	observer.m_observer.m_pPointer = this;
	observer.m_user_data = nullptr;
	random_access_iterator_tag tag = {};
	SObserverData *found = find_SObserverData____SObserverData_(&observee->m_observers.m_array[0], &observee->m_observers.m_array[0] + observee->m_observers.m_size, observer, tag);
	if (found == &observee->m_observers.m_array[0] + observee->m_observers.m_size) {
		*found = observer;
		observee->m_observers.m_size = observee->m_observers.m_size + 1;
	} else {
		found->m_user_data = observer.m_user_data;
	}
}

// 0x214490 CTrafficLightManager::Draw
void CTrafficLightManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sRTLitInstanceLighting QuadLighting;
	// struct MAm4 m4Transform;
	// uint128_t t1;
	// uint128_t t2;
  IRuntimeModelModule *pIVar1;
  ulong uVar3;
  MAv4 colour;
  unsigned __int128 auVar4;
  sRTLitInstanceLighting QuadLighting;
  MAm4 m4Transform;
  
  auVar4 = ZEXT416(0x3f800000) << 0x20 | ZEXT416(0x3f800000);
  uVar3 = SUB168(ZEXT416(0x3f800000),0) | 0x3f80000000000000;
  AP_F4(m4Transform.m_Matrix.col[3])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[3])[3] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[0] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[0])[3] = 0.0f;
  AP_F4(colour.m_Vector)[2] = BITCAST(float,(int)uVar3);
  AP_F4(colour.m_Vector)[3] = BITCAST(float,(int)(uVar3 >> 0x20));
  AP_F4(colour.m_Vector)[0] = ((float)AP_LN<0,4>(auVar4));
  AP_F4(colour.m_Vector)[1] = ((float)AP_LN<4,4>(auVar4));
  AP_F4(m4Transform.m_Matrix.col[2])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[1] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[2] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[2])[3] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[0] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[1] = 1.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[2] = 0.0f;
  AP_F4(m4Transform.m_Matrix.col[1])[3] = 0.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[0] = 0.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[1] = 1.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[2] = 0.0f;
  AP_F4(QuadLighting.light.vDir.m_Vector)[3] = 0.0f;
  AP_F4(QuadLighting.ambColour.m_Vector)[0] = AP_LN<0,4>(auVar4);
  AP_F4(QuadLighting.ambColour.m_Vector)[1] = AP_LN<4,4>(auVar4);
  AP_F4(QuadLighting.ambColour.m_Vector)[2] = 1.0f;
  AP_F4(QuadLighting.ambColour.m_Vector)[3] = 1.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[0] = 0.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[1] = 0.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[2] = 0.0f;
  AP_F4(QuadLighting.light.vColour.m_Vector)[3] = 1.0f;
  QuadLighting.eConfig = LC_AMDIR;
  pIVar1 = (this->m_piRTTrafficLights).m_pPointer;
  (pIVar1)->DrawLitModel(0, &m4Transform, piViewport, colour, QuadLighting, 0);
  return;
}

// 0x214540 CTrafficLightManager::SearchForTrafficLights
void CTrafficLightManager::SearchForTrafficLights() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Search TrafficLightSearch;
	// struct SAttractorTrafficLight *pAttractors[20];
	// struct attractor__ArrayInserter_SAttractorTrafficLight_ AttractorInserter;
	// uint32_t uiVertNum;
	// struct static_inst__Region *pRegion;
	// struct attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorTrafficLight___ accessor;
	// uint uiAttractor;
	// struct SAttractorTrafficLight *pCurTrafficLight;
	// struct MAm4 m4Transform;
	// Enum__8_14926 eState;
	// struct MAv4 v4Colour;
	// struct MAv4 v4TopLeft;
	// struct MAv4 v4BottomLeft;
	// struct MAv4 v4TopRight;
	// struct MAv4 v4BottomRight;
	// uint128_t t1;
	// uint128_t t2;
	// Hand-written from the asm (0x214540)
	MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
	Search TrafficLightSearch;
	memcpy(&TrafficLightSearch.m_where, &cameraMatrix.m_Matrix.col[3], sizeof(TrafficLightSearch.m_where));
	TrafficLightSearch.m_type = EAttractorType_TrafficLight;
	TrafficLightSearch.m_radius = 60.0f;
	TrafficLightSearch.m_search_static_structures = true;
	TrafficLightSearch.m_search_runtime_structures = false;
	SAttractorTrafficLight *pAttractors[20];
	// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
	alignas(attractor__ArrayInserter_SAttractorTrafficLight_) unsigned char inserterStorage[sizeof(attractor__ArrayInserter_SAttractorTrafficLight_)];
	attractor__ArrayInserter_SAttractorTrafficLight_ &AttractorInserter = *new (inserterStorage) attractor__ArrayInserter_SAttractorTrafficLight_();
	AttractorInserter.m_array = pAttractors;
	AttractorInserter.m_num_elements = 0;
	AttractorInserter.m_max_elements = 0x14;
	CTLMAccessor accessor(AttractorInserter);
	((AttractorManager *)_7hamster_g_aSingletons[0x30])->FindAttractors(TrafficLightSearch, accessor);
	if (AttractorInserter.m_num_elements == 0 && this->m_bVertsPresent) {
		SStripVertexPNTC *verts = this->m_piRTTrafficLights.m_pPointer->GetVertexPointer();
		memset(verts, 0, 0x1f8 * sizeof(SStripVertexPNTC));
		this->m_piRTTrafficLights.m_pPointer->UpdateModel(0, 0x1f8);
		this->m_bVertsPresent = false;
	}
	uint32_t uiVertexNum = 0;
	static_inst__Region *pRegion = nullptr;
	for (uint uiAttractor = 0; uiAttractor < AttractorInserter.m_num_elements; uiAttractor++) {
		SAttractorTrafficLight *pAttractor = pAttractors[uiAttractor];
		if (pRegion == nullptr || pAttractor->m_region_id.GetRegionId().xz != pRegion->m_config.m_region_id.xz) {
			StaticInstanceManager *sim = (StaticInstanceManager *)_7hamster_g_aSingletons[0x57];
			pRegion = sim->GetRegion(pAttractor->m_region_id.GetRegionId());
		}
		uint32_t index = pAttractor->m_instance_index.m_instance_index;
		if (((pRegion->m_instance_state.m_disabled.m_bits[index >> 5] >> (index & 0x1f)) & 1) != 0) continue;
		MAm4 m4Transform;
		MAv4 position = pAttractor->m_base.GetPosition();
		MAv4 direction = pAttractor->m_direction.GetDirection();
		const float *d = AP_F4(direction.m_Vector);
		float *c0 = AP_F4(m4Transform.m_Matrix.col[0]);
		float *c1 = AP_F4(m4Transform.m_Matrix.col[1]);
		float *c2 = AP_F4(m4Transform.m_Matrix.col[2]);
		float *c3 = AP_F4(m4Transform.m_Matrix.col[3]);
		memcpy(c3, AP_F4(position.m_Vector), 16);
		// side = cross((0,1,0), dir), w = 0
		const float up[3] = {0.0f, 1.0f, 0.0f};
		float side[4];
		side[0] = up[1] * d[2] - d[1] * up[2];
		side[1] = up[2] * d[0] - d[2] * up[0];
		side[2] = up[0] * d[1] - d[0] * up[1];
		side[3] = 0.0f;
		tlNormalise4(c2, d);
		tlNormalise4(c0, side);
		// col1 = cross(col2, col0), w = 0
		float y[4];
		y[0] = c2[1] * c0[2] - c0[1] * c2[2];
		y[1] = c2[2] * c0[0] - c0[2] * c2[0];
		y[2] = c2[0] * c0[1] - c0[0] * c2[1];
		y[3] = 0.0f;
		tlNormalise4(c1, y);
		uint32 indexCode = ((uint32)pAttractor->m_traffic_light_index_hi << 16) | pAttractor->m_traffic_light_index_lo;
		int state = (int)((AITrafficlightSingletonClass *)_7hamster_g_aSingletons[0x28])->getTrafficlightState(indexCode);
		float colour[4] = {1.0f, 0.67f, 0.078f, 1.0f};
		if (state == 1) {
			c3[1] = c3[1] - this->m_fLightOffset;
			colour[0] = 0.027f; colour[1] = 0.827f; colour[2] = 0.521f; colour[3] = 1.0f;
		} else if (state == 0) {
			c3[1] = c3[1] + this->m_fLightOffset;
			colour[0] = 1.0f; colour[1] = 0.0827f; colour[2] = 0.0f; colour[3] = 1.0f;
		}
		this->CreateTrafficLightVert(uiVertexNum, m4Transform, -0.18f, 0.18f, -0.1f, 0.0f, 0.0f, colour[0], colour[1], colour[2]);
		this->CreateTrafficLightVert(uiVertexNum + 1, m4Transform, -0.18f, -0.18f, 0.1f, 0.0f, 1.0f, colour[0], colour[1], colour[2]);
		this->CreateTrafficLightVert(uiVertexNum + 2, m4Transform, 0.18f, 0.18f, -0.1f, 1.0f, 0.0f, colour[0], colour[1], colour[2]);
		this->CreateTrafficLightVert(uiVertexNum + 3, m4Transform, 0.18f, -0.18f, 0.1f, 1.0f, 1.0f, colour[0], colour[1], colour[2]);
		uiVertexNum = uiVertexNum + 4;
		if (uiVertexNum >= 0x1f8) break;
	}
	if (uiVertexNum != 0) {
		this->m_piRTTrafficLights.m_pPointer->UpdateModel(0, (int)uiVertexNum);
		this->m_bVertsPresent = true;
	}
}

// 0x214ad8 CTrafficLightManager::~CTrafficLightManager
CTrafficLightManager::~CTrafficLightManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CTrafficLightManager *pToCopy;
	// struct CTrafficLightManager *from;
	// struct CTrafficLightManager *p;
	// struct IDataObserver *from;
	// int __in_chrg;

  ((DataObservee_33_ *)(((DataObservee_33_ *)((PropManager *)(_7hamster_g_aSingletons[0x58])))))->DataObservee_33_::UnregisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))(this)});
  if ((this->m_piRTTrafficLights).m_pPointer != (IRuntimeModelModule *)0x0) {
    ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_piRTTrafficLights)
    ;
  }

  return;
}

// 0x214b70 CTrafficLightManager::Initialise
void CTrafficLightManager::Initialise() {
  IRuntimeModelModule *pIVar1;
  
  pIVar1 = (IRuntimeModelModule *)((((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)(4), 1, 0x1f8, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b0008)})).m_pPointer);
  (this->m_piRTTrafficLights).m_pPointer = pIVar1;
  return;
}

// 0x214bc8 CTrafficLightManager::Step
void CTrafficLightManager::Step() {
  this->SearchForTrafficLights();
  return;
}

// 0x214be8 CTrafficLightManager::CreateTrafficLightVert
void CTrafficLightManager::CreateTrafficLightVert(uint32_t uiVertexNum, MAm4ref m4Transform, float fXOffset, float fYOffset, float fZOffset, float fU, float fV, float fR, float fG, float fB) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4TransformPos;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
  IRuntimeModelModule *pIVar1;
  SStripVertexPNTC *pSVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  
  pIVar1 = (this->m_piRTTrafficLights).m_pPointer;
  pSVar3 = (pIVar1)->GetVertexPointer();
  fVar10 = AP_F4((m4Transform.m_Matrix).col[3])[1];
  fVar11 = AP_F4((m4Transform.m_Matrix).col[3])[2];
  fVar8 = AP_F4((m4Transform.m_Matrix).col[0])[1];
  fVar9 = AP_F4((m4Transform.m_Matrix).col[0])[2];
  fVar6 = AP_F4((m4Transform.m_Matrix).col[1])[1];
  fVar7 = AP_F4((m4Transform.m_Matrix).col[1])[2];
  fVar4 = AP_F4((m4Transform.m_Matrix).col[2])[1];
  fVar5 = AP_F4((m4Transform.m_Matrix).col[2])[2];
  pSVar3 = pSVar3 + uiVertexNum;
  pSVar3->pos[0] =
       AP_F4((m4Transform.m_Matrix).col[0])[0] * fXOffset + AP_F4((m4Transform.m_Matrix).col[1])[0] * fYOffset +
       AP_F4((m4Transform.m_Matrix).col[2])[0] * fZOffset + AP_F4((m4Transform.m_Matrix).col[3])[0] * 1.0f;
  pSVar3->pos[1] = fVar8 * fXOffset + fVar6 * fYOffset + fVar4 * fZOffset + fVar10 * 1.0f;
  pSVar3->uv[1] = fV;
  pSVar3->colour[0] = fR;
  pSVar3->colour[1] = fG;
  pSVar3->colour[2] = fB;
  pSVar3->uv[0] = fU;
  pSVar3->pos[2] = fVar9 * fXOffset + fVar7 * fYOffset + fVar5 * fZOffset + fVar11 * 1.0f;
  pSVar3->colour[3] = 1.0f;
  pSVar3->normal[0] = 1.0f;
  return;
}

// 0x214d18 CTrafficLightManager::OnDataEvent
void CTrafficLightManager::OnDataEvent(void *event_data, void *user_data) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t instance_index;
	// uint32_t index;
	// Hand-written from the asm (0x214d18)
	struct SearchEvent {
		int type;
		StaticInstSmashData *data;
	};
	SearchEvent *event = (SearchEvent *)event_data;
	if (event->type != 0) return;
	struct static_inst__Region *region = event->data->m_instance_ref.m_region;
	uint32_t index = event->data->m_instance_ref.m_index;
	// the instance's m_position_x word, bit 22
	if (((dpl_ptr32<static_inst__Instance>(region->m_config.m_instance_data->m_instances)[index].m_position_x >> 0x14) & 4) != 0) {
		this->SearchForTrafficLights();
	}
}

