// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Actors/Prop/LifeActor_Prop.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Prop/LifeActor_Prop.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

static inline bool prop_handle_invalid(const struct Handle &h) {
	return h.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop && h.m_issue_number == _4prop_InvalidHandle.m_issue_number;
}

static inline bool anim_handle_invalid(const struct Handle__183_10039 &h) {
	return h.m_anim_prop == _8anim_obj_InvalidHandle.m_anim_prop && h.m_issue_number == _8anim_obj_InvalidHandle.m_issue_number;
}

// 0x196dd8 CLifeActor_Prop::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Prop::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, unsigned int nObjectIndex, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// int gadgetID;
	// int flags;
	// struct CLifeActor_Prop *pToCopy;
	// struct CLifeActor_Prop *from;
	// struct CLifeActor_Prop *p;
	// struct ILifeActor *from;
  CLifeEventData *pCVar1;
  PI_HANDLE PVar2;
  int gadgetID = 0;  // PS2: uninitialised stack slot (only written when the property exists)
  int flags = 0;  // PS2: uninitialised stack slot (only written when the property exists)
  
  pCVar1 = (pDataObjects->m_lifeEventData).m_pPointer;
  this->m_uid = uid;
  (this->m_pOwner).m_pPointer = pCVar1;
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetMatrix((char *)"Matrix", this->m_matrix);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Gadget Type", gadgetID);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags)
  ;
  PVar2 = ((CGadgetHandler *)(_7hamster_g_aSingletons[0xab]))->CGadgetHandler::GetGadgetModelHandle(gadgetID);
  (this->m_propModelHandle).handle_m = PVar2.handle_m;
  this->m_bCreated = false;
  this->m_bCanBeTargeted = (bool)((byte)((uint)flags >> 0x10) & 1);
  if ((flags & 1U) != 0) {
    (this)->Create();
  }
  this->m_propState = ESmashResult_Unaffected;
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((ILifeActor *)this)};
}

// 0x196e98 CLifeActor_Prop::Create
bool CLifeActor_Prop::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CreationData creationData;
	// uint128_t t2;
	// uint128_t t1;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct CLifeActor_Prop *pToCopy;
	// struct CLifeActor_Prop *from;
	// struct CLifeActor_Prop *p;
	// struct ILifeActor_Prop *from;
	if (!this->m_bCreated) {
		CreationData creationData;
		memset(&creationData, 0, sizeof(creationData));
		creationData.m_instance_to_world = this->m_matrix;
		uint32_t h = this->m_propModelHandle.handle_m;
		creationData.m_model_handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
		creationData.m_region_id.xz = 0xffffffffu;
		creationData.m_overrides.m_overrides = 0;
		creationData.m_callback_receiver = static_cast<prop__ICallbackReceiver *>(this);
		creationData.m_user_data = nullptr;
		creationData.m_creation_flags = 0;
		this->m_propHandle = ((PropManager *)_7hamster_g_aSingletons[0x58])->CreateRuntimeProp(creationData);
		if (!prop_handle_invalid(this->m_propHandle)) {
			this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"Mission Prop", (char *)"Enable");
			this->m_bCreated = true;
		}
		if (this->m_bCanBeTargeted) {
			((CTargetManager *)_7hamster_g_aSingletons[0xb2])->RegisterTargetProp(CAutoPtr_ILifeActor_Prop_int_{static_cast<ILifeActor_Prop *>(this)});
		}
	}
	return this->m_bCreated;
}

// 0x196fd8 CLifeActor_Prop::Delete
void CLifeActor_Prop::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	// struct CLifeActor_Prop *pToCopy;
	// struct CLifeActor_Prop *from;
	// struct CLifeActor_Prop *p;
	// struct ILifeActor_Prop *from;
	if (this->m_bCreated) {
		((PropManager *)_7hamster_g_aSingletons[0x58])->DeleteRuntimeProp(this->m_propHandle, true);
		if (this->m_bCanBeTargeted) {
			((CTargetManager *)_7hamster_g_aSingletons[0xb2])->UnregisterTargetProp(CAutoPtr_ILifeActor_Prop_int_{static_cast<ILifeActor_Prop *>(this)});
		}
		this->m_bCreated = false;
		this->m_pOwner.m_pPointer->m_debug.AddActorLogMessage(this->m_uid, (char *)"Mission Prop", (char *)"Disable");
	}
}

// 0x197080 CLifeActor_Prop::AnimateProp
void CLifeActor_Prop::AnimateProp(MAreal speed, bool forwards) {
	AnimatedObjectManager *animManager = (AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a];
	if (this->m_bCreated) {
		if (!prop_handle_invalid(this->m_propHandle)) {
			this->m_bPlayingForwards = forwards;
			this->m_animPropHandle = animManager->CreateAnimatedProp(this->m_propHandle);
			if (!anim_handle_invalid(this->m_animPropHandle)) {
				if (!forwards) {
					speed = -speed;
				}
				animManager->SetAnimSpeed(this->m_animPropHandle, speed);
				animManager->Play(this->m_animPropHandle);
			}
		}
	}
}

// 0x1971b0 CLifeActor_Prop::IsAnimating
bool CLifeActor_Prop::IsAnimating() {
	// locals in the PS2 build (incl. inlined callees):
	// bool animating;
	// MAreal animTime;
	// MAreal checkValue;
	bool animating = false;
	if (!anim_handle_invalid(this->m_animPropHandle)) {
		float animTime = ((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->GetAnimTime(this->m_animPropHandle);
		float checkValue = this->m_bPlayingForwards ? 1.0f : 0.0f;
		animating = animTime != checkValue;
	}
	return animating;
}

// 0x197260 CLifeActor_Prop::Move
void CLifeActor_Prop::Move(MAm4ref matrix) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 propMatrix;
	// struct Handle prop_handle;
	PropManager *propManager = (PropManager *)_7hamster_g_aSingletons[0x58];
	if (!prop_handle_invalid(this->m_propHandle)) {
		struct MAm4 propMatrix = this->m_matrix;
		propMatrix.m_Matrix.col[3] = matrix.m_Matrix.col[3];
		propMatrix = propMatrix * this->m_propHandle.m_runtime_prop->m_prop_data.m_inertial_frame_to_model;
		propManager->UpdateRuntimeProp(this->m_propHandle, propMatrix);
	}
}

// 0x1973a8 CLifeActor_Prop::~CLifeActor_Prop
CLifeActor_Prop::~CLifeActor_Prop() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  this->Delete();

  return;
}

// 0x197438 CLifeActor_Prop::GetMatrix
struct MAm4 CLifeActor_Prop::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_matrix).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_matrix).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_matrix).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_matrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_matrix).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_matrix).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x197460 CLifeActor_Prop::GetPosition
struct MAv4 CLifeActor_Prop::GetPosition() {
  return AP_VEC<MAv4>((this->m_matrix).m_Matrix.col[3]);
}

// 0x197468 CLifeActor_Prop::IsSmashed
bool CLifeActor_Prop::IsSmashed() {
  return this->m_propState == ESmashResult_Broken;
}

// 0x197478 CLifeActor_Prop::IsDestroyed
bool CLifeActor_Prop::IsDestroyed() {
  return this->m_propState == ESmashResult_Destroyed;
}

// 0x197488 CLifeActor_Prop::HideProp
void CLifeActor_Prop::HideProp(bool unused0) {
  return;
}

// 0x197490 CLifeActor_Prop::StopAnimation
void CLifeActor_Prop::StopAnimation() {
	if (!anim_handle_invalid(this->m_animPropHandle)) {
		((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->Pause(this->m_animPropHandle);
	}
}

// 0x1974f8 CLifeActor_Prop::GetInstance
struct static_inst__Instance *CLifeActor_Prop::GetInstance() {
  return nullptr;
}

// 0x197500 CLifeActor_Prop::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Prop::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x197508 CLifeActor_Prop::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Prop::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x197510 CLifeActor_Prop::OnRuntimePropSmashed
void CLifeActor_Prop::OnRuntimePropSmashed(struct Handle propHandle, struct RuntimeInstSmashData &smash_data, void *unused2) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle &lhs;
	// struct CLifeActor_Prop *pToCopy;
	// struct CLifeActor_Prop *from;
	// struct CLifeActor_Prop *p;
	// struct ILifeActor_Prop *from;
	if (propHandle.m_runtime_prop == this->m_propHandle.m_runtime_prop && propHandle.m_issue_number == this->m_propHandle.m_issue_number) {
		this->m_propState = smash_data.m_smash_result;
		if (this->m_bCanBeTargeted) {
			((CTargetManager *)_7hamster_g_aSingletons[0xb2])->RegisterTargetProp(CAutoPtr_ILifeActor_Prop_int_{static_cast<ILifeActor_Prop *>(this)});
		}
	}
}
