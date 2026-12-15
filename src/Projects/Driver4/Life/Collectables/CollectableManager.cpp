// STATUS: PORTED untested: 0x1d5ce8(PS2 crash on garbage list node) 0x1d5d78(PS2 crash on garbage list node) 0x1d64f0(PS2 null m_end.next every trial) 0x1d7540(PS2 crash on garbage list node) | all untested asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Life/Collectables/CollectableManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Collectables/CollectableManager.cpp
#include "dpl.h"
#include "ps2_stub.h"
#include <new>
#include <string.h>
#include <math.h>

// fuz::fixed_list<SCollectableObject, 96> node: value sits after the prev/next pointers.
typedef fixed_node_SCollectableObject_fuz__fixed_list_node_pointers_ CollectableNode;

static inline SCollectableObject &CollectableNodeValue(fixed_list_node_pointers *node) {
	return static_cast<CollectableNode *>(node)->value;
}

static inline float CollectableBitsToFloat(uint32_t bits) {
	float f;
	memcpy(&f, &bits, 4);
	return f;
}

static inline void CollectableLoad4(float out[4], const void *src) { memcpy(out, src, 16); }
static inline void CollectableStore4(void *dst, const float in[4]) { memcpy(dst, in, 16); }

static inline MAv4 CollectableColumn(const MAm4 &m, int i) {
	MAv4 r;
	memcpy(&r.m_Vector, &m.m_Matrix.col[i], 16);
	return r;
}

// VU0: vmul then vaddy/vaddz/vaddw: ((x*x + y*y) + z*z) + w*w
static inline float CollectableDot4(const float a[4], const float b[4]) {
	float px = a[0] * b[0];
	float py = a[1] * b[1];
	float pz = a[2] * b[2];
	float pw = a[3] * b[3];
	float s = px + py;
	s = s + pz;
	s = s + pw;
	return s;
}

static inline bool CollectableAttractorHandleInvalid(const AttractorHandle &h) {
	return h.m_element == INVALID_ATTRACTOR_HANDLE.m_element && h.m_issue == INVALID_ATTRACTOR_HANDLE.m_issue;
}

static inline bool CollectablePropHandleInvalid(const Handle &h) {
	return h.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop &&
	       h.m_issue_number == _4prop_InvalidHandle.m_issue_number;
}

// inlined fixed_list::erase(it): unlink the node and push it on the allocator free list
static inline void CollectableEraseNode(CCollectableManager *mgr, fixed_list_node_pointers *node) {
	fixed_list_node_pointers *prev = node->prev;
	fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	node->prev = mgr->m_collectableObjects.m_allocator.m_next_free;
	mgr->m_collectableObjects.m_allocator.m_next_free = node;
	mgr->m_collectableObjects.m_allocator.m_num_freed = (uint32_t)(mgr->m_collectableObjects.m_allocator.m_num_freed + 1);
	mgr->m_collectableObjects.m_allocator.m_size = (uint32_t)(mgr->m_collectableObjects.m_allocator.m_size - 1);
}

// libgcc soft-float fptoui (0x308d20): zero/NaN/negative -> 0, +inf or >= 2^32 -> 0xffffffff, else truncation
static inline uint32_t CollectableFpToUi(float f) {
	if (!(f > 0.0f)) {
		return 0;
	}
	if (f >= 4294967296.0f) {
		return 0xffffffffu;
	}
	return (uint32_t)f;
}

// attractor::AccessorObject<attractor::pred::AlwaysTrue>: dpl.h gives it a reference member and no
// constructor, so it cannot be built on the PC. Same behaviour: forward every result to the collector.
struct CollectableAlwaysTrueAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	explicit CollectableAlwaysTrueAccessor(ICollector &collector) : m_collector(collector) {
		__vtable = nullptr;
	}
	void AddResult(struct attractor__Base &attractor, float distSq) override {
		m_collector.AddResult(attractor, distSq);
	}
};

// 0x1d5a30 CreateProp
struct Handle CreateProp(MAm4ref _matrix, struct PI_HANDLE _handle, struct prop__ICallbackReceiver *pCallback) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CreationData creationData;
	// uint128_t t2;
	// uint128_t t1;
	// unsigned int nContainerID;
	// unsigned int nId;
	struct CreationData creationData;
	memset(&creationData, 0, sizeof(creationData));
	memcpy(&creationData.m_instance_to_world, &_matrix, sizeof(MAm4));
	// velocity / angular velocity = 0 (memset)
	unsigned int handle = _handle.handle_m & 0xffffu;
	unsigned int nContainerID = handle >> 10;
	unsigned int nId = handle & 0x3ffu;
	creationData.m_model_handle.handle_m = (nContainerID << 16) | nId;
	creationData.m_region_id.xz = 0xffffffffu;
	creationData.m_overrides.m_overrides = 1;
	creationData.m_overrides.m_prop_flags = 0x23;
	creationData.m_callback_receiver = pCallback;
	creationData.m_user_data = nullptr;
	creationData.m_creation_flags = 0;
	return ((PropManager *)_7hamster_g_aSingletons[ESingletonType_PropManager])->CreateRuntimeProp(creationData);
}

// 0x1d5ae0 CCollectableManager::AddCollectable
AttractorHandle CCollectableManager::AddCollectable(MAm4ref matrix, int type, MAreal value, MAreal respawnTime, bool physical, struct CAutoPtr_CLifeActor_Collectable_int_ pOwner) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base attractorObject;
	// AttractorHandle handle;
	// struct SCollectableObject collectableObject;
	if ((uint32_t)this->m_collectableObjects.m_allocator.m_size == 0x60) {
		return INVALID_ATTRACTOR_HANDLE;
	}
	AttractorManager *attractorManager = (AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager];
	struct attractor__Base attractorObject;
	memset(&attractorObject, 0, sizeof(attractorObject));
	attractorObject.SetPosition(CollectableColumn(matrix, 3), false);
	attractorObject.SetType(EAttractorType_Collectable);
	AttractorHandle handle = attractorManager->m_dynamic_map.Add(&attractorObject);
	if (!CollectableAttractorHandleInvalid(handle)) {
		struct SCollectableObject collectableObject;
		memset(&collectableObject, 0, sizeof(collectableObject));
		memcpy(&collectableObject.m_matrix, &matrix, sizeof(MAm4));
		collectableObject.m_propHandle.m_runtime_prop = nullptr;
		collectableObject.m_propHandle.m_issue_number = 0;
		collectableObject.m_collectableType = type;
		collectableObject.m_attractorHandle = handle;
		collectableObject.m_modelHandle =
		    ((CGadgetHandler *)_7hamster_g_aSingletons[ESingletonType_GadgetHandler])->GetGadgetModelHandle((uint)type);
		collectableObject.m_bDisplay = true;
		collectableObject.m_value = value;
		collectableObject.m_respawnTime = respawnTime;
		collectableObject.m_internalCounter = 0.0f;
		collectableObject.m_pOwner = pOwner;
		if (pOwner.m_pPointer == nullptr) {
			collectableObject.m_respawnTime = 7200.0f;
		}
		if (physical) {
			collectableObject.m_propHandle = CreateProp(matrix, collectableObject.m_modelHandle, this);
			collectableObject.m_bDisplay = false;
		}
		else {
			collectableObject.m_propHandle = _4prop_InvalidHandle;
		}
		this->m_collectableObjects.push_back(collectableObject);
	}
	return handle;
}

// 0x1d5ce8 CCollectableManager::RemoveCollectable
void CCollectableManager::RemoveCollectable(struct CAutoPtr_CLifeActor_Collectable_int_ toRemove) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	fixed_list_node_pointers *end = &this->m_collectableObjects.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		SCollectableObject &object = CollectableNodeValue(node);
		if (object.m_pOwner.m_pPointer == toRemove.m_pPointer) {
			this->DeleteCollectable(object);
			CollectableEraseNode(this, node);
			return;
		}
	}
}

// 0x1d5d78 CCollectableManager::GetCollectablePosition
struct MAv4 CCollectableManager::GetCollectablePosition(struct CAutoPtr_const_CLifeActor_Collectable_int_ owner) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
	// uint128_t t1;
	// uint128_t t2;
	fixed_list_node_pointers *end = &this->m_collectableObjects.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		SCollectableObject &object = CollectableNodeValue(node);
		if (object.m_pOwner.m_pPointer == owner.m_pPointer) {
			return CollectableColumn(object.m_matrix, 3);
		}
	}
	MAv4 zero;
	memset(&zero, 0, sizeof(zero));
	return zero;
}

// 0x1d5dc8 CCollectableManager::CollectCollectible
void CCollectableManager::CollectCollectible(struct SCollectableObject &_object) {
	// locals in the PS2 build (incl. inlined callees):
	// AttractorHandle handle;
	// struct Handle prop_handle;
	_object.m_bDisplay = false;
	if (_object.m_respawnTime == 0.0f || _object.m_pOwner.m_pPointer == nullptr) {
		_object.m_internalCounter = -1.0f;
	}
	else {
		_object.m_internalCounter = _object.m_respawnTime * 120.0f;
	}
	if (!CollectableAttractorHandleInvalid(_object.m_attractorHandle)) {
		AttractorManager *attractorManager = (AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager];
		attractorManager->m_dynamic_map.Delete(_object.m_attractorHandle);
		_object.m_attractorHandle = INVALID_ATTRACTOR_HANDLE;
	}
	if (!CollectablePropHandleInvalid(_object.m_propHandle)) {
		((PropManager *)_7hamster_g_aSingletons[ESingletonType_PropManager])->DeleteRuntimeProp(_object.m_propHandle, true);
		_object.m_propHandle = _4prop_InvalidHandle;
	}
	if (_object.m_pOwner.m_pPointer != nullptr) {
		_object.m_pOwner.m_pPointer->SetStatus(eCollectableStatus_Collected);
	}
}

// 0x1d5f50 CCollectableManager::Step
void CCollectableManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
	// struct attractor__Nearest_attractor__Base_ nearest;
	// struct Search search;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct SCollectableObject &object;
	// struct SCollectableObject &_object;
	// struct attractor__Base attractorObject;
	// struct MAm4 instWorld;
	// struct Handle prop_handle;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// uint128_t t2;
	// uint128_t t1;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// struct attractor__Base *other;
	// AttractorHandle handle;
	// struct void_hamster__SHamsterDelete d;
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	if (lifeSystem->GetPlayerCharacter() == nullptr) {
		return;
	}
	const float spinWrap = CollectableBitsToFloat(0x40c91687); // 6.284f
	float spin = this->m_SpinVal + CollectableBitsToFloat(0x3c23d70a); // 0.01f
	this->m_SpinVal = spin;
	if (spinWrap < spin) {
		do {
			spin = spin - spinWrap;
		} while (spinWrap < spin);
		this->m_SpinVal = spin;
	}
	this->m_flashTimer = this->m_flashTimer - 1;
	if (this->m_flashTimer < -0x78) {
		this->m_flashTimer = 0x18;
	}

	fixed_list_node_pointers *end = &this->m_collectableObjects.m_end;
	AttractorManager *attractorManager = (AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager];
	fixed_list_node_pointers *node = end->next;
	while (node != end) {
		SCollectableObject &object = CollectableNodeValue(node);
		float counter = object.m_internalCounter;
		if (0.0f < counter) {
			counter = counter - 1.0f;
			object.m_internalCounter = counter;
			if (counter <= 0.0f) {
				// respawn
				AttractorManager *am = (AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager];
				struct attractor__Base attractorObject;
				memset(&attractorObject, 0, sizeof(attractorObject));
				attractorObject.SetPosition(CollectableColumn(object.m_matrix, 3), false);
				attractorObject.SetType(EAttractorType_Collectable);
				object.m_attractorHandle = am->m_dynamic_map.Add(&attractorObject);
				object.m_bDisplay = true;
				object.m_pOwner.m_pPointer->SetStatus(eCollectableStatus_Available);
			}
		}
		else if (object.m_pOwner.m_pPointer == nullptr) {
			object.m_respawnTime = object.m_respawnTime - 1.0f;
		}
		if (!CollectablePropHandleInvalid(object.m_propHandle)) {
			struct MAm4 instWorld;
			memcpy(&instWorld, &object.m_propHandle.m_runtime_prop->GetPropToWorld(), sizeof(MAm4));
			struct attractor__Base attractorObject;
			memset(&attractorObject, 0, sizeof(attractorObject));
			attractorObject.SetPosition(CollectableColumn(instWorld, 3), false);
			attractorObject.SetType(EAttractorType_Collectable);
			memcpy(&object.m_matrix.m_Matrix.col[3], &instWorld.m_Matrix.col[3], 16);
			attractorManager->m_dynamic_map.Update(object.m_attractorHandle, &attractorObject);
		}
		bool remove;
		if (object.m_respawnTime < 0.0f && object.m_pOwner.m_pPointer == nullptr) {
			remove = true;
		}
		else {
			remove = (object.m_internalCounter == -1.0f);
		}
		if (remove) {
			this->DeleteCollectable(object);
			fixed_list_node_pointers *next = node->next;
			CollectableEraseNode(this, node);
			node = next;
		}
		else {
			node = node->next;
		}
	}

	// nearest collectable attractor around the player
	alignas(attractor__Nearest_attractor__Base_) unsigned char nearestStorage[sizeof(attractor__Nearest_attractor__Base_)];
	// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
	attractor__Nearest_attractor__Base_ &nearest = *new (nearestStorage) attractor__Nearest_attractor__Base_();
	nearest.m_nearest = nullptr;
	nearest.m_nearest_distSq_2d = CollectableBitsToFloat(0x7f7fffff); // FLT_MAX
	struct Search search;
	memset(&search, 0, sizeof(search));
	search.m_where = lifeSystem->GetPlayerCharacter()->GetPosition();
	search.m_type = EAttractorType_Collectable;
	search.m_radius = 5.0f;
	search.m_search_static_structures = false;
	search.m_search_runtime_structures = true;
	CollectableAlwaysTrueAccessor accessor(nearest);
	((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->FindAttractors(search, accessor);
	if (nearest.m_nearest != nullptr) {
		for (node = end->next; node != end; node = node->next) {
			SCollectableObject &object = CollectableNodeValue(node);
			if (CollectableAttractorHandleInvalid(object.m_attractorHandle)) {
				continue;
			}
			struct attractor__Base *other = &attractorManager->m_dynamic_map.Get(object.m_attractorHandle);
			if (other == nearest.m_nearest) {
				if (this->CollectableAction(object)) {
					this->CollectCollectible(object);
				}
			}
		}
	}

	const float frameTime = CollectableBitsToFloat(0x3c088889); // 1/120
	if (this->m_pCamera.m_pPointer != nullptr) {
		float t = this->m_cameraTimer - frameTime;
		this->m_cameraTimer = t;
		if (t <= 0.0f) {
			GameCamera::GetInstance()->GameCamera::SetOverrideCamera(CAutoPtr_ICamera_int_{nullptr}, 0);
			struct void_hamster__SHamsterDelete d;
			d(this->m_pCamera.m_pPointer);
			this->m_pCamera.m_pPointer = nullptr;
			bool effectValid = false;
			if (this->m_CollectEffect.m_pEffect != nullptr) {
				effectValid = this->m_CollectEffect.m_uiEffectIssueNum == this->m_CollectEffect.m_pEffect->GetIssueNum();
			}
			if (effectValid) {
				((CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager])->EndParticleEffect(this->m_CollectEffect);
			}
		}
	}
	float stringTimer = this->m_stringTimer;
	if (0.0f < stringTimer) {
		stringTimer = stringTimer - frameTime;
		this->m_stringTimer = stringTimer;
		if (stringTimer <= 0.0f) {
			((CLifeSystemCommentLog *)_7hamster_g_aSingletons[ESingletonType_LifeCommentLog])->RemoveMissionComment(this->m_CollectedTokenString);
		}
	}
}

// 0x1d64f0 CCollectableManager::Draw
void CCollectableManager::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
	// struct SLitStaticInstance instance;
	// struct MAm4 cammat;
	// struct MAm4 invcammatrix;
	// struct MAv4 tpos;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal result;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct SStaticInstance tokeninstance;
	struct SLitStaticInstance instance;
	memset(&instance, 0, sizeof(instance));
	{
		const float white[4] = {1.0f, 1.0f, 1.0f, 0.0f};
		CollectableStore4(&instance.colour.m_Vector, white);
	}
	instance.whichSubstance = 0;
	instance.hModel.handle_m = 0xccccccccu;
	instance.roomMask = 1;
	instance.distanceFromCamera = 0.0f;
	if (0 < this->m_flashTimer) {
		const float dir[4] = {0.0f, 1.0f, 0.0f, 1.0f};
		const float green[4] = {CollectableBitsToFloat(0x3e1fbe77), CollectableBitsToFloat(0x3f54bc6a),
		                        CollectableBitsToFloat(0x3e2c0831), 0.0f};
		CollectableStore4(&instance.light.vDir.m_Vector, dir);
		instance.whichSubstance = 1;
		CollectableStore4(&instance.light.vColour.m_Vector, green);
		CollectableStore4(&instance.ambColour.m_Vector, green);
	}
	else {
		CLifeEnvironment *env = (CLifeEnvironment *)_7hamster_g_aSingletons[ESingletonType_LifeEnvironment];
		instance.ambColour = env->GetAmbientLightColour();
		instance.light.vDir = env->GetDirectionalLightDirection();
		instance.light.vColour = env->GetDirectionalLightColour();
		instance.whichSubstance = 0;
	}
	instance.eConfig = LC_AMDIR;
	struct MAm4 cammat = GameCamera::GetInstance()->GetCameraMatrix();
	struct MAm4 invcammatrix;
	invcammatrix.invertRotateTranslate(cammat);
	fixed_list_node_pointers *end = &this->m_collectableObjects.m_end;
	float inv[4][4];
	for (int i = 0; i < 4; i++) {
		CollectableLoad4(inv[i], &invcammatrix.m_Matrix.col[i]);
	}
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		SCollectableObject &object = CollectableNodeValue(node);
		float p[4];
		CollectableLoad4(p, &object.m_matrix.m_Matrix.col[3]);
		// tpos = invcammatrix * pos (VU0 ACC: ((c0*x + c1*y) + c2*z) + c3*w)
		float tpos[4];
		for (int i = 0; i < 4; i++) {
			float a = inv[0][i] * p[0];
			float b = inv[1][i] * p[1];
			float c = inv[2][i] * p[2];
			float d = inv[3][i] * p[3];
			float s = a + b;
			s = s + c;
			s = s + d;
			tpos[i] = s;
		}
		if (!(tpos[2] < 0.0f)) {
			continue;
		}
		float dist = sqrtf(CollectableDot4(tpos, tpos)); // PS2 FPU: sqrt.s
		if (!(dist < 200.0f)) {
			continue;
		}
		if (!object.m_bDisplay) {
			continue;
		}
		unsigned int handle = object.m_modelHandle.handle_m;
		unsigned int nContainerID = handle >> 10;
		unsigned int nId = handle & 0x3ffu;
		instance.eLOD = (ELodType)0x1e;
		instance.hModel.handle_m = (nContainerID << 16) | nId;
		instance.fAlpha = 1.0f;
		instance.roomMask = 0xffffffffu;
		if (object.m_collectableType == 6) {
			struct SStaticInstance tokeninstance;
			memset(&tokeninstance, 0, sizeof(tokeninstance));
			const float white[4] = {1.0f, 1.0f, 1.0f, 0.0f};
			CollectableStore4(&tokeninstance.colour.m_Vector, white);
			tokeninstance.roomMask = 0xffffffffu;
			tokeninstance.whichSubstance = 0;
			tokeninstance.distanceFromCamera = 0.0f;
			tokeninstance.hModel.handle_m = (nContainerID << 16) | nId;
			tokeninstance.eLOD = (ELodType)0x1e;
			tokeninstance.fAlpha = 1.0f;
			const float identity[4][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f},
			                              {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
			for (int i = 0; i < 4; i++) {
				CollectableStore4(&tokeninstance.mtxWorldTransform.m_Matrix.col[i], identity[i]);
			}
			tokeninstance.mtxWorldTransform.setYRotation(this->m_SpinVal);
			memcpy(&tokeninstance.mtxWorldTransform.m_Matrix.col[3], &object.m_matrix.m_Matrix.col[3], 16);
			((CPS2Viewport *)piViewport.m_pPointer)->AddStaticInstance(&tokeninstance);
		}
		else {
			memcpy(&instance.mtxWorldTransform, &object.m_matrix, sizeof(MAm4));
			((CPS2Viewport *)piViewport.m_pPointer)->AddStaticInstance(&instance);
		}
	}
}

// 0x1d6860 CCollectableManager::CollectableAction
bool CCollectableManager::CollectableAction(struct SCollectableObject &object) {
	// locals in the PS2 build (incl. inlined callees):
	// bool pickedUp;
	// float distancetoobject;
	// MAreal result;
	bool pickedUp = false;
	float pos[4];
	CollectableLoad4(pos, &object.m_matrix.m_Matrix.col[3]);
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	MAv4 playerPos = lifeSystem->GetPlayerCharacter()->GetPosition();
	float pp[4];
	CollectableLoad4(pp, &playerPos.m_Vector);
	float d[4];
	for (int i = 0; i < 4; i++) {
		d[i] = pos[i] - pp[i];
	}
	float distancetoobject = sqrtf(CollectableDot4(d, d)); // PS2 FPU: sqrt.s
	int type = object.m_collectableType;
	bool defaultCase = false;
	float defaultDistance = 1.5f;
	if (type < 0x15) {
		if (type >= 7) {
			// weapons 7..20
			if (distancetoobject < 1.0f) {
				pickedUp = this->WeaponPickup(object);
			}
		}
		else if (type == 1) {
			if (distancetoobject < CollectableBitsToFloat(0x3fcccccd)) { // 1.6f
				pickedUp = this->HealthPickup(object);
			}
		}
		else if (type == 6) {
			pickedUp = this->CheatTokenPickup(object);
		}
		else {
			defaultCase = true;
		}
	}
	else if (type == 0x5c) {
		if (distancetoobject < CollectableBitsToFloat(0x3fcccccd)) { // 1.6f
			pickedUp = this->HealthPickup(object);
		}
	}
	else if (type < 0x5d) {
		if (type == 0x3a) {
			if (distancetoobject < 1.0f) {
				pickedUp = this->WeaponPickup(object);
			}
		}
		else {
			defaultCase = true;
		}
	}
	else if (type == 0x5f) {
		defaultCase = true;
		defaultDistance = CollectableBitsToFloat(0x40066666); // 2.1f
	}
	else {
		defaultCase = true;
	}
	if (defaultCase && distancetoobject < defaultDistance) {
		pickedUp = true;
	}
	return pickedUp;
}

// 0x1d69f8 CCollectableManager::DeleteCollectable
void CCollectableManager::DeleteCollectable(struct SCollectableObject &object) {
	// locals in the PS2 build (incl. inlined callees):
	// AttractorHandle handle;
	// struct Handle prop_handle;
	if (!CollectableAttractorHandleInvalid(object.m_attractorHandle)) {
		AttractorManager *attractorManager = (AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager];
		attractorManager->m_dynamic_map.Delete(object.m_attractorHandle);
	}
	if (!CollectablePropHandleInvalid(object.m_propHandle)) {
		((PropManager *)_7hamster_g_aSingletons[ESingletonType_PropManager])->DeleteRuntimeProp(object.m_propHandle, true);
		object.m_propHandle = _4prop_InvalidHandle;
	}
}

// 0x1d6b10 CCollectableManager::HealthPickup
bool CCollectableManager::HealthPickup(struct SCollectableObject &object) {
	// locals in the PS2 build (incl. inlined callees):
	// bool pickedUp;
	// struct CAutoPtr_CCharacter_int_ pCharacter;
	// MAreal current;
	// MAreal maxhealth;
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	struct CAutoPtr_CCharacter_int_ pCharacter = lifeSystem->GetPlayer(EPlayer1)->GetCharacter();
	if (pCharacter.m_pPointer->IsDriving()) {
		if (!pCharacter.m_pPointer->IsDriving()) {
			return false;
		}
		if (!pCharacter.m_pPointer->IsOnABike()) {
			return false;
		}
	}
	CLifeActor_Character *actor = static_cast<CLifeActor_Character *>(lifeSystem->GetPlayerActor().m_pPointer);
	MAreal current = actor->health();
	MAreal maxhealth = static_cast<ILifePlayer *>(lifeSystem->GetPlayer(EPlayer1))->GetMaxHealth();
	if (!(current < maxhealth)) {
		return false;
	}
	current = current + object.m_value;
	if (maxhealth < current) {
		current = maxhealth;
	}
	actor->setHealth(current);
	((CCharacterSoundManager *)_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager])->HealthPickup();
	return true;
}

// 0x1d6c48 CCollectableManager::WeaponPickup
bool CCollectableManager::WeaponPickup(struct SCollectableObject &object) {
	// locals in the PS2 build (incl. inlined callees):
	// bool pickedUp;
	// struct CAutoPtr_CCharacter_int_ pCharacter;
	// struct CAutoPtr_CCharacterWeapons_int_ cw;
	// struct CAutoPtr_CCharacter_int_ pPlayerCharacter;
	// struct IWeapon *p;
	// uint gadgetID;
	// EWeapons id;
	// uint32 clips;
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
	struct CAutoPtr_CCharacter_int_ pCharacter = player->GetCharacter();
	if (pCharacter.m_pPointer->IsDriving()) {
		if (!pCharacter.m_pPointer->IsDriving()) {
			return false;
		}
		if (!pCharacter.m_pPointer->IsOnABike()) {
			return false;
		}
	}
	struct CAutoPtr_CCharacterWeapons_int_ cw = player->GetDriverBehaviour().m_pPointer->GetGunBelt();
	struct CAutoPtr_CCharacter_int_ pPlayerCharacter = player->GetCharacter();
	struct IWeapon *p = pPlayerCharacter.m_pPointer->GetWeapon__c().m_pPointer;
	EWeapons id;
	switch (object.m_collectableType) {
	case 7: id = eWeapon70_Uzi; break;
	case 8: id = eWeapon70_Glock; break;
	case 9: id = eWeapon70_GrenadeLauncher; break;
	case 10: id = eWeapon70_Magnum; break;
	case 11: id = eWeapon70_Revolver; break;
	case 12: id = eWeapon70_Shotgun; break;
	case 13: id = eWeapon70_AR10; break;
	case 14: id = eWeapon00_Beretta; break;
	case 15: id = eWeapon00_DesertEagle; break;
	case 16: id = eWeapon00_MiniGun; break;
	case 17: id = eWeapon00_MP7; break;
	case 18: id = eWeapon00_P90; break;
	case 19: id = eWeapon00_HK69; break;
	case 20: id = eWeapon00_Styer; break;
	case 0x3a: id = eWeapon00_Bullpup; break;
	default: id = eWeapon_Invalid; break;
	}
	if (id == eWeapon_Invalid) {
		return true;
	}
	uint32 clips = 1;
	if (object.m_pOwner.m_pPointer != nullptr) {
		clips = CollectableFpToUi(object.m_value);
	}
	if (p != nullptr && p->GetWeaponType() == id) {
		p->AddClip(clips != 0 ? clips : 1);
	}
	else if (!cw.m_pPointer->AddWeapon(id, clips, false)) {
		if (cw.m_pPointer->CheckWeaponPriority(id) && cw.m_pPointer->SetBestWeapon(false) &&
		    cw.m_pPointer->SelectWeapon() && p != nullptr) {
			pPlayerCharacter.m_pPointer->DrawWeapon(cw.m_pPointer->GetWeapon());
		}
	}
	((CGunSoundManager *)_7hamster_g_aSingletons[ESingletonType_GunSoundManager])->Reload(CollectableColumn(object.m_matrix, 3), id);
	return true;
}

// shared tail of CheatTokenPickup: fade wipe, cheat token, comment, auto save
static void CollectableAwardCheatToken(CCollectableManager *mgr, struct SCollectableObject &object, float commentTime, float stringTime) {
	alignas(wipe__fade_from_colour) unsigned char wipeStorage[sizeof(wipe__fade_from_colour)];
	memset(wipeStorage, 0, sizeof(wipeStorage));
	// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
	wipe__fade_from_colour &wipe = *new (wipeStorage) wipe__fade_from_colour();
	const float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
	CollectableStore4(&wipe.m_colour.m_Vector, white);
	wipe.m_duration = CollectableBitsToFloat(0x3f4ccccd); // 0.8f
	wipe.m_bAdditive = true;
	((CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager])->AddWipe(wipe, EAddWipe_Replace, true);
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	uint64 uid = object.m_pOwner.m_pPointer->GetUID();
	mgr->m_CollectedTokenString.SetUTFString(profile->AddCheatToken(uid));
	((CLifeSystemCommentLog *)_7hamster_g_aSingletons[ESingletonType_LifeCommentLog])->AddMissionComment(mgr->m_CollectedTokenString, commentTime, true);
	mgr->m_stringTimer = stringTime;
	((CAutoSaveHandler *)_7hamster_g_aSingletons[ESingletonType_AutoSaveHandler])->RequestAutoSave(EAutoSaveType_All);
}

// 0x1d6f28 CCollectableManager::CheatTokenPickup
bool CCollectableManager::CheatTokenPickup(struct SCollectableObject &object) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ v;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAv4 vvel;
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	struct CAutoPtr_IVehicle_int_ v = lifeSystem->GetPlayerCharacter()->GetVehicle();
	float pos[4];
	CollectableLoad4(pos, &object.m_matrix.m_Matrix.col[3]);
	if (v.m_pPointer == nullptr) {
		struct CAutoPtr_CCharacter_int_ pCharacter = lifeSystem->GetPlayer(EPlayer1)->GetCharacter();
		MAv4 charPos = static_cast<ICharacter *>(pCharacter.m_pPointer)->GetPosition();
		float cp[4];
		CollectableLoad4(cp, &charPos.m_Vector);
		const float offset[4] = {0.0f, CollectableBitsToFloat(0x3f4ccccd), 0.0f, 0.0f}; // 0.8f up
		float d[4];
		for (int i = 0; i < 4; i++) {
			float t = cp[i] + offset[i];
			d[i] = pos[i] - t;
		}
		float dist = sqrtf(CollectableDot4(d, d)); // PS2 FPU: sqrt.s
		if (!(dist < 1.0f)) {
			return false;
		}
		CollectableAwardCheatToken(this, object, 3.0f, 4.0f);
		return true;
	}
	MAv4 vehiclePos = static_cast<IMovingObject *>(v.m_pPointer)->GetPosition();
	float vp[4];
	CollectableLoad4(vp, &vehiclePos.m_Vector);
	float t1[4];
	for (int i = 0; i < 4; i++) {
		t1[i] = pos[i] - vp[i];
	}
	if (this->m_pCamera.m_pPointer != nullptr) {
		float dist = sqrtf(CollectableDot4(t1, t1)); // PS2 FPU: sqrt.s
		if (!(dist < 3.0f)) {
			return false;
		}
		CollectableAwardCheatToken(this, object, 3.0f, CollectableBitsToFloat(0x3ecccccd)); // 0.4f
		this->m_CollectEffect = ((CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager])
		                            ->AddOneShotParticleEffect((Type)0x168d0a94, object.m_matrix);
		return true;
	}
	MAv4 vvel = static_cast<IMovingObject *>(v.m_pPointer)->GetVelocity();
	float vel[4];
	CollectableLoad4(vel, &vvel.m_Vector);
	float velLen2 = CollectableDot4(vel, vel);
	float speed = sqrtf(velLen2); // PS2 FPU: sqrt.s
	if (!(1.0f < speed)) {
		return false;
	}
	float t1Len2 = CollectableDot4(t1, t1);
	float qv = 1.0f / sqrtf(velLen2); // vrsqrt
	float qt = 1.0f / sqrtf(t1Len2);  // vrsqrt; PS2 VU0: no Inf on zero length
	float nv[4];
	float nt[4];
	for (int i = 0; i < 4; i++) {
		nv[i] = vel[i] * qv;
		nt[i] = t1[i] * qt;
	}
	float result = CollectableDot4(nv, nt);
	if (CollectableBitsToFloat(0x3f680347) < result) { // 0.907f
		this->SetupThrillCam();
	}
	return false;
}

// 0x1d7350 CCollectableManager::SetupThrillCam
void CCollectableManager::SetupThrillCam() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
	struct CAutoPtr_IVehicle_int_ pVehicle = lifeSystem->GetPlayerCharacter()->GetVehicle();
	if (pVehicle.m_pPointer != nullptr) {
		this->m_pCamera.m_pPointer = camera__CreateThrillCam(CAutoPtr_const_IVehicle_int_{pVehicle.m_pPointer}, 1.5f,
		                                                     CollectableBitsToFloat(0x3f4ccccd), CollectableBitsToFloat(0x3dcccccd), 0.0f);
		GameCamera::GetInstance()->GameCamera::SetOverrideCamera(CAutoPtr_ICamera_int_{this->m_pCamera.m_pPointer}, 0);
		this->m_cameraTimer = CollectableBitsToFloat(0x3ecccccd); // 0.4f
	}
}

// 0x1d7528 CCollectableManager::Initialise
void CCollectableManager::Initialise() {
	this->m_stringTimer = 0.0f;
	this->m_cameraTimer = 0.0f;
	this->m_pCamera.m_pPointer = nullptr;
	this->m_SpinVal = 0.0f;
	this->m_flashTimer = 0;
}

// 0x1d7540 CCollectableManager::RemoveDroppedCollectables
void CCollectableManager::RemoveDroppedCollectables() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_SCollectableObject_96_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ itCurrent;
	fixed_list_node_pointers *end = &this->m_collectableObjects.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		SCollectableObject &object = CollectableNodeValue(node);
		if (object.m_pOwner.m_pPointer == nullptr) {
			object.m_respawnTime = -1.0f;
		}
	}
}

// 0x1d7590 ConvertFlagToWeaponEnum
EWeapons ConvertFlagToWeaponEnum(uint gadgetID) {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons id;
	switch (gadgetID) {
	case 7: return eWeapon70_Uzi;
	case 8: return eWeapon70_Glock;
	case 9: return eWeapon70_GrenadeLauncher;
	case 10: return eWeapon70_Magnum;
	case 0xb: return eWeapon70_Revolver;
	case 0xc: return eWeapon70_Shotgun;
	case 0xd: return eWeapon70_AR10;
	case 0xe: return eWeapon00_Beretta;
	case 0xf: return eWeapon00_DesertEagle;
	case 0x10: return eWeapon00_MiniGun;
	case 0x11: return eWeapon00_MP7;
	case 0x12: return eWeapon00_P90;
	case 0x13: return eWeapon00_HK69;
	case 0x14: return eWeapon00_Styer;
	case 0x3a: return eWeapon00_Bullpup;
	default: return eWeapon_Invalid;
	}
}
