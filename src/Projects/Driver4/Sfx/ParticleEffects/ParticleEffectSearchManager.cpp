// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/ParticleEffects/ParticleEffectSearchManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/ParticleEffects/ParticleEffectSearchManager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>
#include <string.h>
#include <math.h>

// attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorParticleEffect> > (inlined on the PS2): the
// reference member has no constructor in dpl.h, so a local equivalent (same AddResult, 0x3b1318).
struct CPESMAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	struct attractor__pred__IgnoreSmashed_SAttractorParticleEffect_ m_pred;
	explicit CPESMAccessor(ICollector &collector) : m_collector(collector) {
		__vtable = nullptr;
		m_pred.m_region = nullptr;
	}
	void AddResult(struct attractor__Base &attractor, float distSq) override {
		if (m_pred(attractor, distSq)) {
			m_collector.AddResult(attractor, distSq);
		}
	}
};

// inlined std::find over the observers: first entry whose observer pointer equals p, else the end
static SObserverData *CPESMFindObserver(DataObservee_33_ *obs, IDataObserver *p) {
	SObserverData *it = &obs->m_observers.m_array[0];
	SObserverData *end = it + obs->m_observers.m_size;
	for (; it != end; ++it) {
		if (it->m_observer.m_pPointer == p) {
			return it;
		}
	}
	return end;
}

// 0x2184a8 CParticleEffectSearchManager::CParticleEffectSearchManager
CParticleEffectSearchManager::CParticleEffectSearchManager() {
	// locals in the PS2 build (incl. inlined callees):
	// PS2 vtable store: no PC equivalent
	m_pCurEffectList = &m_EffectList2;
	AP_SET4(m_v4PrevSearchPos.m_Vector, 0.0f, 1000.0f, 0.0f, 1.0f);
	m_pPrevEffectList = &m_EffectList1;
	m_EffectList1.m_size = 0;
	m_EffectList2.m_size = 0;
	// inlined DataObservee<33>::RegisterObserver
	PropManager *pm = (PropManager *)_7hamster_g_aSingletons[0x58];
	DataObservee_33_ *observee = pm;
	SObserverData observer;
	observer.m_user_data = nullptr;
	observer.m_observer.m_pPointer = this;
	random_access_iterator_tag tag = {}; // empty tag; PS2 passes $7 = 0
	SObserverData *found = find_SObserverData____SObserverData_(&observee->m_observers.m_array[0], &observee->m_observers.m_array[0] + observee->m_observers.m_size, observer, tag);
	SObserverData *end = &observee->m_observers.m_array[0] + observee->m_observers.m_size;
	if (found == end) {
		*found = observer;
		observee->m_observers.m_size = observee->m_observers.m_size + 1;
	} else {
		found->m_user_data = observer.m_user_data;
	}
}

// 0x2185a8 CParticleEffectSearchManager::~CParticleEffectSearchManager
CParticleEffectSearchManager::~CParticleEffectSearchManager() {
	// locals in the PS2 build (incl. inlined callees):
	((DataObservee_33_ *)((PropManager *)_7hamster_g_aSingletons[0x58]))->UnregisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))(this)});
	// the fixed_vector destructors (element destructors are empty): size reset only
	m_EffectList1.m_size = 0;
	m_EffectList2.m_size = 0;
	// PS2 base vtable store and the deleting-destructor `delete`: no PC equivalent
}

// 0x218720 CParticleEffectSearchManager::SearchForParticleEffects
void CParticleEffectSearchManager::SearchForParticleEffects() {
	// locals in the PS2 build (incl. inlined callees):
	MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
	Search ParticleEffectSearch;
	memcpy(&ParticleEffectSearch.m_where, &cameraMatrix.m_Matrix.col[3], sizeof(ParticleEffectSearch.m_where));
	ParticleEffectSearch.m_type = EAttractorType_ParticleEffect;
	ParticleEffectSearch.m_radius = PARTICLE_ATTRACTOR_SEARCH_DIST;
	ParticleEffectSearch.m_search_static_structures = true;
	ParticleEffectSearch.m_search_runtime_structures = false;
	SAttractorParticleEffect *pAttractors[40];
	// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
	alignas(attractor__ArrayInserterNearest_SAttractorParticleEffect_) unsigned char inserterStorage[sizeof(attractor__ArrayInserterNearest_SAttractorParticleEffect_)];
	attractor__ArrayInserterNearest_SAttractorParticleEffect_ &AttractorNearestInserter = *new (inserterStorage) attractor__ArrayInserterNearest_SAttractorParticleEffect_();
	memcpy(&AttractorNearestInserter.m_pred.m_search_centre, &cameraMatrix.m_Matrix.col[3], sizeof(AttractorNearestInserter.m_pred.m_search_centre));
	AttractorNearestInserter.m_is_sorted = false;
	AttractorNearestInserter.m_array = pAttractors;
	AttractorNearestInserter.m_num_elements = 0;
	AttractorNearestInserter.m_max_elements = 0x28;
	CPESMAccessor accessor(AttractorNearestInserter);
	((AttractorManager *)_7hamster_g_aSingletons[0x30])->FindAttractors(ParticleEffectSearch, accessor);
	uint uiAttractor = 0;
	if (AttractorNearestInserter.m_num_elements != 0) {
		do {
			SAttractorParticleEffect *pAttractor = pAttractors[uiAttractor];
			ParticleEffectReference EffectRef = {};
			EffectRef.hEffect.m_pEffect = nullptr;
			EffectRef.hEffect.m_uiEffectIssueNum = 0;
			EffectRef.uiType = ((uint32_t)pAttractor->m_effect_uid_hi << 16) | pAttractor->m_effect_uid_lo;
			MAv4 position = pAttractor->m_base.GetPosition();
			EffectRef.m4Transform = pAttractor->m_orientation.GetAttractorToWorld(position);
			EffectRef.uiCRCId = unsigned_int_ri_detail__crc2_void_(&EffectRef.m4Transform, 0x40, 0xffffffff);
			CParticleEffectData *pEffectData = ((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->GetEffect((Type)EffectRef.uiType);
			bool bContinuous = pEffectData->IsContinuous();
			uiAttractor = uiAttractor + 1;
			if (bContinuous) {
				// fixed_vector::push_back inlined: no capacity check
				TEffectList *pCur = m_pCurEffectList;
				pCur->m_array[pCur->m_size] = EffectRef;
				pCur->m_size = pCur->m_size + 1;
			}
		} while (uiAttractor < AttractorNearestInserter.m_num_elements);
	}
	// end the effects of the previous list whose id is not in the current list
	TEffectList *pPrev = m_pPrevEffectList;
	for (size_t i = 0; i != pPrev->m_size; i++) {
		ParticleEffectReference *prevRef = &pPrev->m_array[i];
		bool bFound = false;
		TEffectList *pCurList = m_pCurEffectList;
		for (size_t j = 0; j != pCurList->m_size; j++) {
			if (pCurList->m_array[j].uiCRCId == prevRef->uiCRCId) {
				bFound = true;
				break;
			}
		}
		if (!bFound) {
			((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->EndParticleEffect(prevRef->hEffect);
		}
		pPrev = m_pPrevEffectList;
	}
	// start the effects of the current list that are not already running in the previous list
	TEffectList *pCurList = m_pCurEffectList;
	TEffectList *pOldPrev = m_pPrevEffectList;
	if (pCurList->m_size == 0) {
		m_pPrevEffectList = pCurList;
	} else {
		for (size_t i = 0; i != pCurList->m_size; i++) {
			ParticleEffectReference *curRef = &pCurList->m_array[i];
			pOldPrev = m_pPrevEffectList;
			bool bFound = false;
			ParticleEffectReference *matched = nullptr;
			for (size_t j = 0; j != pOldPrev->m_size; j++) {
				ParticleEffectReference *prevRef = &pOldPrev->m_array[j];
				if (prevRef->uiCRCId == curRef->uiCRCId) {
					bool bValid = false;
					if (prevRef->hEffect.m_pEffect != nullptr) {
						uint32_t uiIssue = prevRef->hEffect.m_pEffect->GetIssueNum();
						if (prevRef->hEffect.m_uiEffectIssueNum == uiIssue) {
							bValid = true;
						}
					}
					if (bValid) {
						bFound = true;
						matched = prevRef;
						break;
					}
				}
			}
			if (bFound) {
				curRef->hEffect = matched->hEffect;
			} else {
				uint32_t uiType = curRef->uiType;
				CParticleEffectData *pEffectData = ((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->GetEffect((Type)uiType);
				if (pEffectData->IsContinuous()) {
					curRef->hEffect = ((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->AddContinuousParticleEffect((Type)uiType, curRef->m4Transform);
				}
			}
			pCurList = m_pCurEffectList;
			pOldPrev = m_pPrevEffectList;
		}
		m_pPrevEffectList = pCurList;
	}
	m_pCurEffectList = pOldPrev;
	pOldPrev->m_size = 0;
}

// 0x218ba0 CParticleEffectSearchManager::Step
void CParticleEffectSearchManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
	float *cam = AP_F4(cameraMatrix.m_Matrix.col[3]);
	float *prev = AP_F4(m_v4PrevSearchPos.m_Vector);
	float d[4] = {cam[0] - prev[0], cam[1] - prev[1], cam[2] - prev[2], cam[3] - prev[3]};
	float sum = d[0] * d[0] + d[1] * d[1];
	sum = sum + d[2] * d[2];
	sum = sum + d[3] * d[3];
	// PS2 FPU: sqrt of a negative gives sqrt(|x|) (sum of squares is never negative)
	float distance = sqrtf(sum);
	if (PARTICLE_ATTRACTOR_SEARCH_UPDATE_DIST <= distance) {
		SearchForParticleEffects();
		memcpy(&m_v4PrevSearchPos, &cameraMatrix.m_Matrix.col[3], sizeof(m_v4PrevSearchPos));
	}
}

// 0x218c30 CParticleEffectSearchManager::OnDataEvent
void CParticleEffectSearchManager::OnDataEvent(void *event_data, void *user_data) {
	// locals in the PS2 build (incl. inlined callees):
	struct SearchEvent {
		int type;
		StaticInstSmashData *data;
	};
	SearchEvent *event = (SearchEvent *)event_data;
	if (event->type != 0) {
		return;
	}
	struct static_inst__Region *region = event->data->m_instance_ref.m_region;
	uint32_t index = event->data->m_instance_ref.m_index;
	// the instance's m_position_x word, bit 20
	if (((dpl_ptr32<static_inst__Instance>(region->m_config.m_instance_data->m_instances)[index].m_position_x >> 0x14) & 1) != 0) {
		SearchForParticleEffects();
	}
}
