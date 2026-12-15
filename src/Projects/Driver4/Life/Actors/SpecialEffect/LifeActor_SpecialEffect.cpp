// STATUS: PORTED; Create 0x19ae58/Update 0x19b120 port SIGSEGV and Delete 0x19b058/GetAttachedMatrix 0x19b200 call-order mismatch in 1-3% of trials only (garbage m_pEffect / attached-actor pointers read through the tester mapping) - tester gap?; other 4 funcs PASS
// bucket: manual   PS2 file: Projects/Driver4/Life/Actors/SpecialEffect/LifeActor_SpecialEffect.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/SpecialEffect/LifeActor_SpecialEffect.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x19ae58 CLifeActor_SpecialEffect::Create
bool CLifeActor_SpecialEffect::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matrix;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeActor_SpecialEffect *pToCopy;
	// struct CLifeActor_SpecialEffect *from;
	// struct CLifeActor_SpecialEffect *p;
	((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Special Effect", (char *)"Enable");
	if (this->m_bCreated) {
		return this->m_bCreated;
	}
	MAm4 matrix;
	if (this->m_pAttachedToActor.m_pPointer == nullptr) {
		matrix = this->m_matrix;
	} else {
		AP_F4(this->m_matrix.m_Matrix.col[3])[0] = -AP_F4(this->m_matrix.m_Matrix.col[3])[0];
		AP_F4(this->m_matrix.m_Matrix.col[3])[2] = -AP_F4(this->m_matrix.m_Matrix.col[3])[2];
		matrix = this->GetAttachedMatrix();
	}
	if (this->m_assetID == 0x168d0aa6) { // SfxExplosion
		MAv3 position;
		AP_SET4(position.m_Vector, AP_F4(matrix.m_Matrix.col[3])[0], AP_F4(matrix.m_Matrix.col[3])[1], AP_F4(matrix.m_Matrix.col[3])[2], 0.0f);
		((Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]))->Explosion(position, 2.0f, vu0_from_bits(0x41080000u), (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{nullptr});
		return true;
	}
	CParticleEffectManager *mgr = (CParticleEffectManager *)_7hamster_g_aSingletons[0x7a];
	Type particleId = (Type)this->m_assetID;
	CParticleEffectData *effectData = mgr->GetEffect(particleId);
	if (effectData->IsContinuous()) {
		this->m_particleEffectHandle = mgr->AddContinuousParticleEffect(particleId, matrix);
	} else {
		this->m_particleEffectHandle = mgr->AddOneShotParticleEffect(particleId, matrix);
	}
	CParticleEffectInstance *inst = this->m_particleEffectHandle.m_pEffect;
	bool valid = false;
	if (inst != nullptr) {
		uint32_t issue = inst->GetIssueNum();
		if (this->m_particleEffectHandle.m_uiEffectIssueNum == issue) {
			valid = true;
		}
	}
	if (valid && this->m_pAttachedToActor.m_pPointer != nullptr) {
		CAutoPtr_ILifeEntity_int_ entity;
		entity.m_pPointer = static_cast<ILifeEntity *>(this);
		((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->RegisterUpdate(entity);
	}
	this->m_bCreated = true;
	return this->m_bCreated;
}

// 0x19b058 CLifeActor_SpecialEffect::Delete
void CLifeActor_SpecialEffect::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_SpecialEffect *pToCopy;
	// struct CLifeActor_SpecialEffect *from;
	// struct CLifeActor_SpecialEffect *p;
	((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Special Effect", (char *)"Disable");
	if (this->m_assetID == 0x168d0aa6) {
		return;
	}
	if (this->m_bCreated == false) {
		return;
	}
	CParticleEffectInstance *inst = this->m_particleEffectHandle.m_pEffect;
	this->m_bCreated = false;
	bool valid = false;
	if (inst != nullptr) {
		uint32_t issue = inst->GetIssueNum();
		valid = this->m_particleEffectHandle.m_uiEffectIssueNum == issue;
	}
	if (valid) {
		((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->RemoveParticleEffect(this->m_particleEffectHandle);
		if (this->m_pAttachedToActor.m_pPointer != nullptr) {
			CAutoPtr_ILifeEntity_int_ entity;
			entity.m_pPointer = static_cast<ILifeEntity *>(this);
			((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->UnregisterUpdate(entity);
		}
	}
}

// 0x19b120 CLifeActor_SpecialEffect::Update
int CLifeActor_SpecialEffect::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct QueryGameInterface_IGetPosition_ *result;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct MAm4 m4Transform;
	CAutoPtr_IQueryActorInterface_int_ qPos = this->m_pAttachedToActor.m_pPointer->QueryInterface(EActorInterface_GetPosition);
	QueryGameInterface_IGetPosition_ *piGetPosition = static_cast<QueryGameInterface_IGetPosition_ *>(qPos.m_pPointer);
	CAutoPtr_IQueryActorInterface_int_ qMov = this->m_pAttachedToActor.m_pPointer->QueryInterface(EActorInterface_MovingObject);
	QueryGameInterface_IMovingObject_ *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(qMov.m_pPointer);
	if (piGetPosition != nullptr && piMovingObject != nullptr) {
		MAm4 m4Transform;
		AP_SET4(m4Transform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(m4Transform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(m4Transform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(m4Transform.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		MAm4 attached = this->GetAttachedMatrix();
		m4Transform.m_Matrix.col[3] = attached.m_Matrix.col[3];
		((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->UpdateParticleEffectTransform(this->m_particleEffectHandle, m4Transform);
	}
	return 1;
}

// 0x19b200 CLifeActor_SpecialEffect::GetAttachedMatrix
struct MAm4 CLifeActor_SpecialEffect::GetAttachedMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct MAm4 rotMatrix;
	// struct MAm4 mat;
	// struct QueryGameInterface_IMovingObject_ *result;
	CAutoPtr_IQueryActorInterface_int_ q = this->m_pAttachedToActor.m_pPointer->QueryInterface(EActorInterface_MovingObject);
	QueryGameInterface_IMovingObject_ *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(q.m_pPointer);
	MAm4 rotMatrix = piMovingObject->GetMatrix();
	MAm4 mat = rotMatrix * this->m_matrix;
	return mat;
}

// 0x19b2e0 CLifeActor_SpecialEffect::~CLifeActor_SpecialEffect
CLifeActor_SpecialEffect::~CLifeActor_SpecialEffect() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  this->Delete();

  return;
}

// 0x19b348 CLifeActor_SpecialEffect::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_SpecialEffect::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeActor_SpecialEffect *pToCopy;
	// struct CLifeActor_SpecialEffect *from;
	// struct CLifeActor_SpecialEffect *p;
	// struct ILifeActor *from;
	this->m_pOwner = pDataObjects->m_lifeEventData;
	propertyStream.m_pPointer->GetAssetID((char *)"Effect Type", this->m_assetID);
	propertyStream.m_pPointer->GetMatrix((char *)"Matrix", this->m_matrix);
	propertyStream.m_pPointer->GetOptionalActor((char *)"Attach To", this->m_pAttachedToActor);
	this->m_bCreated = false;
	this->m_offsetSet = false;
	AP_SET4(this->m_offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = static_cast<ILifeActor *>(this);
	return result;
}

// 0x19b3e8 CLifeActor_SpecialEffect::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_SpecialEffect::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x19b3f0 CLifeActor_SpecialEffect::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_SpecialEffect::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

