// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Life/Nodes/Character/Shoot/CharacterShootNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/Shoot/CharacterShootNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// PS2 divu (unsigned) remainder: no trap on division by zero (HI = rs)
static int shoot_divu_rem(int rs, int rt) {
	uint32_t a = (uint32_t)rs, b = (uint32_t)rt;
	return (int)(b == 0 ? a : a % b);
}

// PS2 cvt.w.s saturates
static int shoot_cvtws(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x1a9e08 Life::Node::Character::Shoot::Class::OnInitialise
void Life__Node__Character__Shoot__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	CLifePropertyStream *props = lifePropertyStreamPtr.m_pPointer;
	this->m_usingActorset = props->GetActorSet((char *)"Character Actor Set Index", this->m_actorSet);
	if (!this->m_usingActorset) {
		CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
		characterLifeActorPtr.m_pPointer = nullptr;
		if (!props->GetActor((char *)"Character", characterLifeActorPtr)) {
			return;
		}
		this->m_lifeActor_CharacterPtr.m_pPointer = (CLifeActor_Character *)characterLifeActorPtr.m_pPointer;
	}
	float shootSpeed = 1.0f;
	props->GetScalar((char *)"Shoot Speed", shootSpeed);
	// out-of-range speeds (> 20 or < 0.01) fall back to 5
	if (20.0f < shootSpeed || shootSpeed < 0.01f) {
		shootSpeed = 5.0f;
	}
	this->m_shootSpeed = shootSpeed;
	// inlined HamsterRandomClass reseed from the EE COP0 Count register (time-based, not reproducible)
	uint32 t = AP_COP0_COUNT();
	int32 constructionTime = ((ISimulation *)_7hamster_g_aSingletons[0x54])->constructionTime().time_;
	t = t - (uint32)constructionTime;
	float f = (float)(int)t * 3.390842e-09f;
	f = f * 12345.0f;
	int fi;
	// PS2 FPU: cvt.w.s saturates
	if (f >= 2147483648.0f) fi = 0x7fffffff;
	else if (f <= -2147483648.0f) fi = (int)0x80000000;
	else fi = (int)f;
	uint32 seed = (uint32)fi | 1u;
	this->m_hamsterRandom.m_index = 0;
	for (int i = 0; i <= 16; i++) {
		this->m_hamsterRandom.m_state[i] = (int)seed;
		seed = seed * 0x1e0f3u + 0x23ec4eu;
	}
	for (int i = 0x13; i >= 0; i--) {
		this->m_hamsterRandom.asInt32();
	}
	this->m_numberOfLifeActorCharacterStepsUntilShoot = 0;
	this->m_actorCharacterShoot = true;
}

// 0x1a9fc0 Life::Node::Character::Shoot::Class::OnEnable
void Life__Node__Character__Shoot__Class::OnEnable(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// int i;
	// struct Life__Node__Character__Shoot__Class *pToCopy;
	// struct Life__Node__Character__Shoot__Class *from;
	// struct Life__Node__Character__Shoot__Class *p;
	auto *param_2 = &unused0;
	auto *returnWireToFire__p = &returnWireToFire;
  int size;
  CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ CVar2;
  CAutoPtr_ILifeActor_int_ this_00 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  long lVar3;
  unsigned int i;
  float fVar4;
  
  *returnWireToFire__p = eWire_None;
  lVar3 = (this)->IsEnabled();
  if (lVar3 == 0) {
    this->m_actorCharacterShoot = true;
    this->m_numberOfLifeActorCharacterStepsUntilShoot = 0;
    if (this->m_usingActorset == false) {
      CVar2.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)this;
      if (this == (Life__Node__Character__Shoot__Class *)0x0) {
        CVar2.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)0x0;
      }
      ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::pushShootIfWeaponDrawnCallBackPtr(CVar2);
      fVar4 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->CLifeActor_Character::health();
      if (fVar4 <= 0.0f) {
        (this)->Disable()
        ;
        *returnWireToFire__p = eWire_Fail;
      }
      else {
        *returnWireToFire__p = eWire_Success;
      }
    }
    else {
      i = 0;
      size = ((CActorSetCollection *)(&this->m_actorSet))->CActorSetCollection::SizeOfSet();
      CVar2.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)this;
      if (0 < size) {
        if (this == (Life__Node__Character__Shoot__Class *)0x0) {
          CVar2.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)0x0;
        }
        do {
          this_00 = (&this->m_actorSet)->CActorSetCollection::operator[](i);
          i = i + 1;
          ((CLifeActor_Character *)((CLifeActor_Character *)this_00.m_pPointer))->CLifeActor_Character::pushShootIfWeaponDrawnCallBackPtr(CVar2);
        } while ((int)i < size);
      }
    }
  }
  return;
}

// 0x1aa0d8 Life::Node::Character::Shoot::Class::OnDisable
void Life__Node__Character__Shoot__Class::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// int size;
	// int i;
	// struct Life__Node__Character__Shoot__Class *pToCopy;
	// struct Life__Node__Character__Shoot__Class *from;
	// struct Life__Node__Character__Shoot__Class *p;
  int size;
  CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ CVar2;
  CAutoPtr_ILifeActor_int_ this_00 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  long isEnabled;
  unsigned int i;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled != 0) {
    if (this->m_usingActorset == false) {
      CVar2.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)this;
      if (this == nullptr) {
        CVar2.m_pPointer = nullptr;
      }
      ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->removeShootIfWeaponDrawnCallBackPtr(CVar2);
    }
    else {
      i = 0;
      size = ((CActorSetCollection *)(&this->m_actorSet))->SizeOfSet();
      CVar2.m_pPointer = (ShootIfWeaponDrawnCallBackClass *)this;
      if (0 < size) {
        if (this == nullptr) {
          CVar2.m_pPointer = nullptr;
        }
        do {
          this_00 = (&this->m_actorSet)->CActorSetCollection::operator[](i);
          i = i + 1;
          (((CLifeActor_Character *)this_00.m_pPointer))->CLifeActor_Character::removeShootIfWeaponDrawnCallBackPtr(CVar2);
        } while ((int)i < size);
      }
    }
  }
  return;
}

// 0x1aa198 Life::Node::Character::Shoot::Class::OnUpdate
int Life__Node__Character__Shoot__Class::OnUpdate(bool &unused0, eNodeFireWire &returnWireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// int stepsUntillUpdate;
	// float framesStepsPerSecond;
	// float framesBetweenShotsAverage;
	// float minTimeBetweenShots;
	// float halfTimeBetweenShots;
	// unsigned int minimumNumberOfLifeActorCharacterStepsUntilShoot;
	// unsigned int numberOfLifeActorCharacterStepsUntilShootRange;
	auto *param_2 = &unused0;
  char cVar1;
  CLifeActor_Character *this_00;
  int iVar2;
  CAutoPtr_ILifeActor_int_ this_01 = {};   // null: GetActor-style out-params leave it unwritten on a miss
  unsigned int stepsUntillUpdate2;
  int iVar4;
  int *piVar5;
  float fVar6;
  
  returnWireToFire = eWire_None;
  this_00 = (this->m_lifeActor_CharacterPtr).m_pPointer;
  if (this_00 == nullptr) {
    this_01 = (&this->m_actorSet)->CActorSetCollection::operator[](0);
    stepsUntillUpdate2 = (((CLifeActor_Character *)this_01.m_pPointer))->CLifeActor_Character::numberOfGameStepsUntilUpdate();
  }
  else {
    stepsUntillUpdate2 = this_00->numberOfGameStepsUntilUpdate();
  }
  if (stepsUntillUpdate2 == 0) {
    if (this->m_numberOfLifeActorCharacterStepsUntilShoot == 0) {
      if (this->m_usingActorset == false) {
        iVar2 = (this->m_hamsterRandom).m_index;
        this->m_actorCharacterShoot = true;
        iVar4 = 0x10;
        if (iVar2 != 0) {
          iVar4 = iVar2 + -1;
        }
        fVar6 = this->m_shootSpeed * 30.0f;
        (this->m_hamsterRandom).m_index = iVar4;
        piVar5 = (this->m_hamsterRandom).m_state + iVar4;
        *piVar5 = *piVar5 + (this->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
        this->m_numberOfLifeActorCharacterStepsUntilShoot =
             shoot_cvtws(fVar6 * 0.75f) +
             shoot_divu_rem((this->m_hamsterRandom).m_state[(this->m_hamsterRandom).m_index],
                            shoot_cvtws(fVar6 * 0.5f));
      }
      else {
        iVar2 = (this->m_hamsterRandom).m_index;
        this->m_actorCharacterShoot = true;
        iVar4 = 0x10;
        if (iVar2 != 0) {
          iVar4 = iVar2 + -1;
        }
        fVar6 = this->m_shootSpeed * 30.0f;
        (this->m_hamsterRandom).m_index = iVar4;
        piVar5 = (this->m_hamsterRandom).m_state + iVar4;
        *piVar5 = *piVar5 + (this->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
        iVar2 = (this->m_hamsterRandom).m_index;
        iVar4 = 0x10;
        if (iVar2 != 0) {
          iVar4 = iVar2 + -1;
        }
        iVar2 = (this->m_hamsterRandom).m_state[iVar2];
        (this->m_hamsterRandom).m_index = iVar4;
        piVar5 = (this->m_hamsterRandom).m_state + iVar4;
        this->m_numberOfLifeActorCharacterStepsUntilShoot =
             shoot_cvtws(fVar6 * 0.75f) + shoot_divu_rem(iVar2, shoot_cvtws(fVar6 * 0.5f));
        *piVar5 = *piVar5 + (this->m_hamsterRandom).m_state[(iVar4 + 5) % 0x11];
        iVar2 = (this->m_hamsterRandom).m_state[(this->m_hamsterRandom).m_index];
        iVar4 = ((CActorSetCollection *)(&this->m_actorSet))->SizeOfSet();
        this->m_characterToFireSuccessFor = shoot_divu_rem(iVar2, iVar4);
      }
    }
    else {
      this->m_actorCharacterShoot = false;
      this->m_numberOfLifeActorCharacterStepsUntilShoot =
           this->m_numberOfLifeActorCharacterStepsUntilShoot - 1;
    }
    cVar1 = this->m_usingActorset;
  }
  else {
    cVar1 = this->m_usingActorset;
  }
  if ((cVar1 == '\0') && (fVar6 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->health(), fVar6 <= 0.0f)) {
    (this)->Disable();
    returnWireToFire = eWire_Fail;
  }
  return 1;
}

// 0x1aa470 Life::Node::Character::Shoot::Class::~Class
Life__Node__Character__Shoot__Class::~Life__Node__Character__Shoot__Class() {


  this->OnDisable();

  return;
}

