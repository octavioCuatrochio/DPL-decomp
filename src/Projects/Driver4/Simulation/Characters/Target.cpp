// STATUS: PORTED tester gaps (reviewed vs asm): 0x266a78/0x2675d8 (mocked GetAIHelicopterObject pointer unmappable: port 0xffffffff), 0x266f10/0x267550/0x267908 (the test world types every union pointer as CCharacter, so the CLifeInstance_Character/Vehicle virtual (health/length/IVehiclePtr, vtable 66/51/15) lands on a different CCharacter slot or stray args)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: GetPosition 1/100 trials: garbage union pointer (0xbf9ca234) passed as this to mocked callee; 32-bit garbage pointer unmappable on port; code matches asm
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/Target.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/Target.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x266a08 CTarget::InvalidateIfMatches
void CTarget::InvalidateIfMatches(void *p_vObject, ETargetType eType) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInvalidate;
  bool bInvalidate;
  
  if (this->m_eType == eType) {
    bInvalidate = false;
    switch(this->m_eType) {
    case ETarget_Character:
    case ETarget_AIVehicle:
    case ETarget_AICharacter:
    case ETarget_NetVehicle:
    case ETarget_NetCharacter:
    case ETarget_Pedestrian:
    case ETarget_FelonyCharacter:
    case ETarget_FelonyVehicle:
    case ETarget_LifeSystemCharacter:
    case ETarget_LifeSystemVehicle:
    case ETarget_LifeSystemProp:
    case ETarget_LifeSystemHelicopter:
    case ETarget_FelonyHelicopter:
      bInvalidate = (this->_anon40).m_p_Character == p_vObject;
    }
    if (bInvalidate) {
      this->m_eType = ETarget_Invalid;
      AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
      (this->_anon40).m_p_Character = nullptr;
      this->m_fTimeSinceDeath = 0.0f;
    }
  }
  return;
}

// 0x266a78 CTarget::GetPosition
struct MAv4 CTarget::GetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vecPos;
	// MAreal result;
	// MAreal dummy;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  MVar1 = this->GetPosition_Internal();
  fVar2 = AP_F4((this->m_vecPosition).m_Vector)[0];
  fVar3 = AP_F4((this->m_vecPosition).m_Vector)[1];
  fVar4 = AP_F4((this->m_vecPosition).m_Vector)[2];
  fVar5 = AP_F4((this->m_vecPosition).m_Vector)[3];
  if (fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4 == 0.0f) {
    *&(this->m_vecPosition).m_Vector = MVar1.m_Vector;
  }
  else {
    AP_F4((this->m_vecPosition).m_Vector)[0] = fVar2 + (AP_F4(MVar1.m_Vector)[0] - fVar2) * 0.1f;
    AP_F4((this->m_vecPosition).m_Vector)[1] = fVar3 + (AP_F4(MVar1.m_Vector)[1] - fVar3) * 0.1f;
    AP_F4((this->m_vecPosition).m_Vector)[2] = fVar4 + (AP_F4(MVar1.m_Vector)[2] - fVar4) * 0.1f;
    AP_F4((this->m_vecPosition).m_Vector)[3] = fVar5 + (AP_F4(MVar1.m_Vector)[3] - fVar5) * 0.1f;
  }
  return AP_VEC<MAv4>(*&(this->m_vecPosition).m_Vector);
}

// 0x266b00 CTarget::GetPosition_Internal
struct MAv4 CTarget::GetPosition_Internal() {
	MAv4 result;
	switch (m_eType) {
	case ETarget_Position:
		result.m_Vector = m_vecPosition.m_Vector;
		return result;
	case ETarget_Character:
		return _anon40.m_p_Character->GetTargettablePositionInterp();
	case ETarget_AIVehicle:
	case ETarget_FelonyVehicle:
	case ETarget_LifeSystemVehicle: {
		bool hasDriver = false;
		if (GetIVehicle().m_pPointer != nullptr) {
			CAutoPtr_IVehicle_int_ veh = GetIVehicle();
			hasDriver = veh.m_pPointer->GetDriver().m_pPointer != nullptr;
		}
		if (!hasDriver) {
			if (m_eType == ETarget_AIVehicle) {
				return _anon40.m_p_aiVehicle->position();
			}
			if (m_eType == ETarget_FelonyVehicle) {
				IVehicle *veh = _anon40.m_p_felVehicle->m_piVehicle.m_pPointer;
				return static_cast<IMovingObject *>(veh)->GetPosition();
			}
			return _anon40.m_p_lsVehicle->position(0);
		}
		CAutoPtr_IVehicle_int_ veh = GetIVehicle();
		CAutoPtr_ICharacter_int_ driver = veh.m_pPointer->GetDriver();
		return driver.m_pPointer->GetTargettablePositionInterp();
	}
	case ETarget_AICharacter: {
		if (_anon40.m_p_aiCharacter->AIManagerCharacterCharacterAutoPtr().m_pPointer == nullptr) {
			AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			return result;
		}
		CAutoPtr_ICharacter_int_ character = _anon40.m_p_aiCharacter->AIManagerCharacterCharacterAutoPtr();
		return character.m_pPointer->GetTargettablePosition();
	}
	case ETarget_NetVehicle:
		AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		return result;
	case ETarget_NetCharacter:
		AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		return result;
	case ETarget_Pedestrian: {
		CCharacter *character = _anon40.m_p_Pedestrian->m_pCCharacter.m_pPointer;
		if (character == nullptr) {
			// asm 0x266c4c: the PS2 loads the vtable from *(NULL) here and calls through it (crashes on the PS2); not reproduced
			AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			return result;
		}
		return character->GetTargettablePosition();
	}
	case ETarget_FelonyCharacter: {
		CCharacter *character = _anon40.m_p_felCharacter->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
		return character->GetTargettablePositionInterp();
	}
	case ETarget_LifeSystemCharacter: {
		if (_anon40.m_p_lsCharacter->GetCharacter() == nullptr) {
			return _anon40.m_p_lsCharacter->GetTargettablePosition();
		}
		CCharacter *character = _anon40.m_p_lsCharacter->GetCharacter();
		return character->GetTargettablePositionInterp();
	}
	case ETarget_LifeSystemProp:
		return _anon40.m_p_lsProp->GetPosition();
	case ETarget_LifeSystemHelicopter: {
		CAutoPtr_AIHelicopterClass_int_ heli = _anon40.m_p_lsHelicopter->GetAIHelicopterObject();
		return heli.m_pPointer->GetTargetablePosition();
	}
	case ETarget_FelonyHelicopter:
		return _anon40.m_p_felHelicopter->GetTargetablePosition();
	default:
		AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		return result;
	}
}

// 0x266e58 CTarget::GetScale_Internal
float CTarget::GetScale_Internal() {
	switch (m_eType) {
	case ETarget_AIVehicle:
		return _anon40.m_p_aiVehicle->length();
	case ETarget_FelonyVehicle: {
		IVehicle *veh = _anon40.m_p_felVehicle->m_piVehicle.m_pPointer;
		if (veh == nullptr) {
			return 2.0f;
		}
		return static_cast<IMovingObject *>(veh)->GetBoundingRadius();
	}
	case ETarget_LifeSystemVehicle:
		return _anon40.m_p_lsVehicle->length();
	case ETarget_LifeSystemHelicopter:
	case ETarget_FelonyHelicopter:
		return 12.0f;
	default:
		return 1.0f;
	}
}

// 0x266f10 CTarget::GetHealth
float CTarget::GetHealth() {
	switch (m_eType) {
	case ETarget_Character:
		return _anon40.m_p_Character->GetHealth();
	case ETarget_AIVehicle: {
		if (_anon40.m_p_aiVehicle->vehicleAutoPtr().m_pPointer == nullptr) {
			return 1.0f;
		}
		CAutoPtr_IVehicle_int_ veh = _anon40.m_p_aiVehicle->vehicleAutoPtr();
		float damage = veh.m_pPointer->QueryVehicleDamage(true);
		return 1.0f - damage;
	}
	case ETarget_AICharacter: {
		if (_anon40.m_p_aiCharacter->AIManagerCharacterCharacterAutoPtr().m_pPointer == nullptr) {
			return 1.0f;
		}
		CAutoPtr_ICharacter_int_ character = _anon40.m_p_aiCharacter->AIManagerCharacterCharacterAutoPtr();
		return character.m_pPointer->GetHealth();
	}
	case ETarget_Pedestrian: {
		CCharacter *character = _anon40.m_p_Pedestrian->m_pCCharacter.m_pPointer;
		if (character == nullptr) {
			return 1.0f;
		}
		return character->GetHealth();
	}
	case ETarget_FelonyCharacter:
		return _anon40.m_p_felCharacter->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer->GetHealth();
	case ETarget_FelonyVehicle: {
		float damage = _anon40.m_p_felVehicle->m_piVehicle.m_pPointer->QueryVehicleDamage(true);
		return 1.0f - damage;
	}
	case ETarget_LifeSystemCharacter:
		return _anon40.m_p_lsCharacter->health();
	case ETarget_LifeSystemVehicle: {
		float damage = _anon40.m_p_lsVehicle->GetDamage();
		return 1.0f - damage;
	}
	case ETarget_LifeSystemProp:
		if (_anon40.m_p_lsProp->IsDestroyed()) {
			return 0.0f;
		}
		if (_anon40.m_p_lsProp->IsSmashed()) {
			return 0.0f;
		}
		return 1.0f;
	case ETarget_LifeSystemHelicopter: {
		CAutoPtr_AIHelicopterClass_int_ heli = _anon40.m_p_lsHelicopter->GetAIHelicopterObject();
		float damage = heli.m_pPointer->GetDamage();
		return 1.0f - damage;
	}
	case ETarget_FelonyHelicopter: {
		float damage = _anon40.m_p_felHelicopter->GetDamage();
		return 1.0f - damage;
	}
	default:
		return 1.0f;
	}
}

// 0x267100 CTarget::Matches
bool CTarget::Matches(struct CAutoPtr_CTarget_int_ p_target) {
	bool bMatch;
	if (p_target.m_pPointer->m_eType != m_eType) {
		return false;
	}
	bMatch = false;
	switch (m_eType) {
	case ETarget_Character:
	case ETarget_AIVehicle:
	case ETarget_AICharacter:
	case ETarget_NetVehicle:
	case ETarget_NetCharacter:
	case ETarget_Pedestrian:
	case ETarget_FelonyCharacter:
	case ETarget_FelonyVehicle:
	case ETarget_LifeSystemCharacter:
	case ETarget_LifeSystemVehicle:
	case ETarget_LifeSystemProp:
	case ETarget_LifeSystemHelicopter:
	case ETarget_FelonyHelicopter:
		bMatch = (_anon40.m_p_Character == p_target.m_pPointer->_anon40.m_p_Character);
	default:
		break;
	}
	return bMatch;
}

// 0x267160 CTarget::GetICharacter
struct CAutoPtr_ICharacter_int_ CTarget::GetICharacter() {
	CAutoPtr_ICharacter_int_ result;
	result.m_pPointer = nullptr;
	switch (m_eType) {
	case ETarget_Character:
		result.m_pPointer = _anon40.m_p_Character;
		return result;
	case ETarget_AICharacter:
		return _anon40.m_p_aiCharacter->AIManagerCharacterCharacterAutoPtr();
	case ETarget_Pedestrian:
		result.m_pPointer = _anon40.m_p_Pedestrian->m_pCCharacter.m_pPointer;
		return result;
	case ETarget_FelonyCharacter:
		result.m_pPointer = _anon40.m_p_felCharacter->m_theChasePurser.m_pPointer->m_piPursuerCharacter.m_pPointer;
		return result;
	case ETarget_LifeSystemCharacter:
		result.m_pPointer = _anon40.m_p_lsCharacter->GetCharacter();
		return result;
	case ETarget_AIVehicle:
	case ETarget_NetVehicle:
	case ETarget_FelonyVehicle:
	case ETarget_LifeSystemVehicle: {
		// the PS2 evaluates the vehicle pointer twice (null test, then the call)
		IVehicle *veh = nullptr;
		if (m_eType == ETarget_FelonyVehicle) {
			veh = _anon40.m_p_felVehicle->m_piVehicle.m_pPointer;
		} else if (m_eType == ETarget_AIVehicle) {
			veh = _anon40.m_p_aiVehicle->vehicleAutoPtr().m_pPointer;
		} else if (m_eType == ETarget_LifeSystemVehicle) {
			veh = _anon40.m_p_lsVehicle->IVehiclePtr().m_pPointer;
		}
		if (veh == nullptr) {
			return result;
		}
		if (m_eType == ETarget_FelonyVehicle) {
			veh = _anon40.m_p_felVehicle->m_piVehicle.m_pPointer;
		} else if (m_eType == ETarget_AIVehicle) {
			veh = _anon40.m_p_aiVehicle->vehicleAutoPtr().m_pPointer;
		} else if (m_eType == ETarget_LifeSystemVehicle) {
			veh = _anon40.m_p_lsVehicle->IVehiclePtr().m_pPointer;
		} else {
			veh = nullptr;
		}
		return veh->GetDriver();
	}
	default:
		return result;
	}
}

// 0x267440 CTarget::CTarget
CTarget::CTarget() {
                    /* end of inlined section */
  (this->m_p_targetNext).m_pPointer = nullptr;
  (this->m_p_targetPrev).m_pPointer = nullptr;
  this->Invalidate();
}

// 0x267470 CTarget::~CTarget
CTarget::~CTarget() {
  this->Invalidate();
  return;
}

// 0x2674b8 CTarget::IsValid
bool CTarget::IsValid() {
  return this->m_eType != ETarget_Invalid;
}

// 0x2674c8 CTarget::Invalidate
void CTarget::Invalidate() {
  this->m_eType = ETarget_Invalid;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->_anon40).m_p_Character = nullptr;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x2674e8 CTarget::AssignTarget
void CTarget::AssignTarget(struct CTarget &NewTargetRef) {
	auto *NewTargetRef__p = &NewTargetRef;
  this->AssignTarget(CAutoPtr_CTarget_int_{(decltype(CAutoPtr_CTarget_int_::m_pPointer))(NewTargetRef__p)});
  return;
}

// 0x267508 CTarget::AssignTarget
void CTarget::AssignTarget(struct CAutoPtr_CTarget_int_ p_NewTarget) {
	if (p_NewTarget.m_pPointer == nullptr) {
		m_eType = ETarget_Invalid;
		AP_SET4(m_vecPosition.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		_anon40.m_p_Character = nullptr;
		m_fTimeSinceDeath = 0.0f;
		return;
	}
	m_eType = p_NewTarget.m_pPointer->m_eType;
	AP_COPY4(m_vecPosition.m_Vector, p_NewTarget.m_pPointer->m_vecPosition.m_Vector);
	_anon40.m_p_Character = p_NewTarget.m_pPointer->_anon40.m_p_Character;
	m_fTimeSinceDeath = p_NewTarget.m_pPointer->m_fTimeSinceDeath;
}

// 0x267550 CTarget::GetScale
float CTarget::GetScale() {
  float fVar1;
  
  fVar1 = this->GetScale_Internal();
  fVar1 = this->m_fScale + (fVar1 - this->m_fScale) * 0.1f;
  this->m_fScale = fVar1;
  return fVar1;
}

// 0x267598 CTarget::GetInstance
struct static_inst__Instance *CTarget::GetInstance() {
	static_inst__Instance *instance = nullptr;
	if (m_eType == ETarget_LifeSystemProp) {
		instance = _anon40.m_p_lsProp->GetInstance();
	}
	return instance;
}

// 0x2675d8 CTarget::GetPhysicsObject
PHobject *CTarget::GetPhysicsObject() {
  CAutoPtr_AIHelicopterClass_int_ this_00;
  PHobject *pPVar1;
  
  if (this->m_eType == ETarget_LifeSystemHelicopter) {
    this_00 = ((CLifeActor_Helicopter *)((this->_anon40).m_p_lsHelicopter))->GetAIHelicopterObject();
    pPVar1 = ((AIHelicopterClass *)(this_00.m_pPointer))->GetPhysicsObject();
  }
  else {
    pPVar1 = nullptr;
    if (this->m_eType == ETarget_FelonyHelicopter) {
      pPVar1 = ((AIHelicopterClass *)((this->_anon40).m_p_felHelicopter))->GetPhysicsObject();
    }
  }
  return pPVar1;
}

// 0x267630 CTarget::IsAggressiveToPlayer
bool CTarget::IsAggressiveToPlayer() {
  bool bVar1;
  CAutoPtr_IVehicle_int_ CVar2;
  CAutoPtr_ICharacter_int_ driver;
  
  switch(this->m_eType) {
  default:
    bVar1 = false;
    break;
  case ETarget_NetVehicle:
  case ETarget_NetCharacter:
  case ETarget_FelonyCharacter:
  case ETarget_LifeSystemCharacter:
  case ETarget_LifeSystemProp:
  case ETarget_LifeSystemHelicopter:
  case ETarget_FelonyHelicopter:
    bVar1 = true;
    break;
  case ETarget_FelonyVehicle:
  case ETarget_LifeSystemVehicle:
    CVar2 = this->GetIVehicle();
    if (CVar2.m_pPointer == nullptr) {
      bVar1 = false;
    }
    else {
      CVar2 = this->GetIVehicle();
      driver = ((CVar2.m_pPointer))->GetDriver();
      bVar1 = driver.m_pPointer != nullptr;
    }
  }
  return bVar1;
}

// 0x2676d0 CTarget::SetAsPosition
void CTarget::SetAsPosition(MAv4ref pos) {
  AP_COPY4((this->m_vecPosition).m_Vector, pos.m_Vector);
  this->m_fTimeSinceDeath = 0.0f;
  (this->_anon40).m_p_Character = nullptr;
  this->m_eType = ETarget_Position;
  return;
}

// 0x2676e8 CTarget::SetAsCharacter
void CTarget::SetAsCharacter(struct CAutoPtr_ICharacter_int_ character) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_Character = character.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_Character;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267710 CTarget::GetCharacter
struct CAutoPtr_ICharacter_int_ CTarget::GetCharacter() {
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))((this->_anon40).m_p_Character)};
}

// 0x267718 CTarget::SetAsAIVehicle
void CTarget::SetAsAIVehicle(struct CAutoPtr_AIVehicleClass_int_ p_aiVehicle) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_aiVehicle = p_aiVehicle.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_AIVehicle;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267740 CTarget::SetAsAICharacter
void CTarget::SetAsAICharacter(struct CAutoPtr_AIManagerCharacterClass_int_ p_aiCharacter) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_aiCharacter = p_aiCharacter.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_AICharacter;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267768 CTarget::SetAsNetworkCharacter
void CTarget::SetAsNetworkCharacter(struct CNetworkCharacter *p_netCharacter) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_netCharacter = p_netCharacter;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_NetCharacter;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267790 CTarget::SetAsNetworkVehicle
void CTarget::SetAsNetworkVehicle(struct CNetworkVehicle *p_netVehicle) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_netVehicle = p_netVehicle;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_NetVehicle;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x2677b8 CTarget::SetAsPedestrian
void CTarget::SetAsPedestrian(struct CAutoPtr_PedestrianClass_int_ p_pedestrian) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_Pedestrian = p_pedestrian.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_Pedestrian;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x2677e0 CTarget::SetAsFelonyVehicle
void CTarget::SetAsFelonyVehicle(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ p_felVehicle) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_felVehicle = p_felVehicle.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_FelonyVehicle;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267808 CTarget::SetAsFelonyCharacter
void CTarget::SetAsFelonyCharacter(struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ p_felCharacter) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_felCharacter = p_felCharacter.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_FelonyCharacter;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267830 CTarget::SetAsLifeSystemCharacter
void CTarget::SetAsLifeSystemCharacter(struct CAutoPtr_CLifeInstance_Character_int_ p_lsCharacter) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_lsCharacter = p_lsCharacter.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_LifeSystemCharacter;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267858 CTarget::SetAsLifeSystemVehicle
void CTarget::SetAsLifeSystemVehicle(struct CAutoPtr_CLifeInstance_Vehicle_int_ p_lsVehicle) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_lsVehicle = p_lsVehicle.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_LifeSystemVehicle;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x267880 CTarget::SetAsLifeSystemProp
void CTarget::SetAsLifeSystemProp(struct CAutoPtr_ILifeActor_Prop_int_ p_lsProp) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_lsProp = p_lsProp.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_LifeSystemProp;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x2678a8 CTarget::SetAsLifeSystemHelicopter
void CTarget::SetAsLifeSystemHelicopter(struct CAutoPtr_CLifeActor_Helicopter_int_ p_lsHelicopter) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_lsHelicopter = p_lsHelicopter.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_LifeSystemHelicopter;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x2678d0 CTarget::SetAsFelonyHelicopter
void CTarget::SetAsFelonyHelicopter(struct CAutoPtr_AIHelicopterClass_int_ p_felHelicopter) {
  this->m_eType = ETarget_Invalid;
  (this->_anon40).m_p_felHelicopter = p_felHelicopter.m_pPointer;
  AP_SET4((this->m_vecPosition).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_eType = ETarget_FelonyHelicopter;
  this->m_fTimeSinceDeath = 0.0f;
  return;
}

// 0x2678f8 CTarget::GetPedestrianPtr
struct CAutoPtr_PedestrianClass_int_ CTarget::GetPedestrianPtr() {
  return CAutoPtr_PedestrianClass_int_{(decltype(CAutoPtr_PedestrianClass_int_::m_pPointer))((this->_anon40).m_p_Pedestrian)};
}

// 0x267908 CTarget::GetIVehicle
struct CAutoPtr_IVehicle_int_ CTarget::GetIVehicle() {
	CAutoPtr_IVehicle_int_ result;
	result.m_pPointer = nullptr;
	if (m_eType == ETarget_FelonyVehicle) {
		result.m_pPointer = _anon40.m_p_felVehicle->m_piVehicle.m_pPointer;
	} else if (m_eType == ETarget_AIVehicle) {
		return _anon40.m_p_aiVehicle->vehicleAutoPtr();
	} else if (m_eType == ETarget_LifeSystemVehicle) {
		return _anon40.m_p_lsVehicle->IVehiclePtr();
	}
	return result;
}
