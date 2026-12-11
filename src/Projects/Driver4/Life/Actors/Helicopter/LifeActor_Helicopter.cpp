// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Life/Actors/Helicopter/LifeActor_Helicopter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Helicopter/LifeActor_Helicopter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x199a78 CLifeActor_Helicopter::Create
bool CLifeActor_Helicopter::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 headingVector;
	// creator_function_return_type p;
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeActor_Helicopter *pToCopy;
	// struct CLifeActor_Helicopter *from;
	// struct CLifeActor_Helicopter *p;
  MAreal x;
  char cVar1;
  AIHelicopterClass *pAVar2;
  long lVar3;
  MAreal MVar4;
  
  ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Helicopter", (char *)"Enable");
  cVar1 = this->m_created;
  if ((bool)cVar1 == false) {
    lVar3 = ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->GetNumChaseHelicopters((AIFelonySystemPatrolCarTypeEnum)(0));
    if (lVar3 != 0) {
      ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->DeleteChaseHelicopter(0, (AIFelonySystemPatrolCarTypeEnum)(0));
    }
    pAVar2 = (AIHelicopterClass *)(hamster__CreateObject(EFactoryType_Helicopter));
    hamster__GetFactoryName(EFactoryType_Helicopter);
    MVar4 = AP_F4((this->m_matrix).m_Matrix.col[2])[0];
    x = AP_F4((this->m_matrix).m_Matrix.col[2])[2];
    (this->m_helicopter).m_pPointer = pAVar2;
    MVar4 = maATan2(MVar4,x);
    ((AIHelicopterClass *)((this->m_helicopter).m_pPointer))->AIHelicopterClass::AIHelicopterInitialise(AP_VEC<MAv4ref>((this->m_matrix).m_Matrix.col[3]), AP_VEC<MAv4ref>(ZEXT816(0)), MVar4, this->m_iHelicopterType == 1, true, false, true);
    this->m_created = true;
    ((CTargetManager *)(_7hamster_g_aSingletons[0xb2]))->CTargetManager::RegisterTargetHelicopter(CAutoPtr_CLifeActor_Helicopter_int_{(decltype(CAutoPtr_CLifeActor_Helicopter_int_::m_pPointer))(this)});
    cVar1 = this->m_created;
  }
  return (bool)cVar1;
}

// 0x199ce0 CLifeActor_Helicopter::~CLifeActor_Helicopter
CLifeActor_Helicopter::~CLifeActor_Helicopter() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[ESingletonType_FelonyManager]))->SetMissionHelicopterInUse(0);
  this->Delete();

  return;
}

// 0x199d80 CLifeActor_Helicopter::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Helicopter::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Helicopter *pToCopy;
	// struct CLifeActor_Helicopter *from;
	// struct CLifeActor_Helicopter *p;
	// struct ILifeActor *from;
	((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[ESingletonType_FelonyManager]))->SetMissionHelicopterInUse(1);
	m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	m_uid = uid;
	m_created = false;
	propertyStream.m_pPointer->GetMatrix((char *)"Matrix", m_matrix);
	propertyStream.m_pPointer->GetEnum((char *)"Type", m_iHelicopterType);
	return CAutoPtr_ILifeActor_int_{static_cast<ILifeActor *>(this)};
}

// 0x199e20 CLifeActor_Helicopter::Delete
void CLifeActor_Helicopter::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// struct CLifeActor_Helicopter *pToCopy;
	// struct CLifeActor_Helicopter *from;
	// struct CLifeActor_Helicopter *p;
  void_hamster__SHamsterDelete d;
  
  ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Helicopter", (char *)"Disable");
  if (this->m_created != false) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()((this->m_helicopter).m_pPointer);
    (this->m_helicopter).m_pPointer = (AIHelicopterClass *)0x0;
    this->m_created = false;
    ((CTargetManager *)(_7hamster_g_aSingletons[0xb2]))->CTargetManager::UnregisterTargetHelicopter(CAutoPtr_CLifeActor_Helicopter_int_{(decltype(CAutoPtr_CLifeActor_Helicopter_int_::m_pPointer))(this)});
  }
  return;
}

// 0x199e98 CLifeActor_Helicopter::GetAIHelicopterObject
struct CAutoPtr_AIHelicopterClass_int_ CLifeActor_Helicopter::GetAIHelicopterObject() {
  return CAutoPtr_AIHelicopterClass_int_{(decltype(CAutoPtr_AIHelicopterClass_int_::m_pPointer))((this->m_helicopter).m_pPointer)};
}

// 0x199ea0 CLifeActor_Helicopter::GetPosition
struct MAv4 CLifeActor_Helicopter::GetPosition() {
	return m_helicopter.m_pPointer->GetPosition();
}

// 0x199ed0 CLifeActor_Helicopter::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Helicopter::QueryInterface(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Helicopter *pToCopy;
	// struct CLifeActor_Helicopter *from;
	// struct CLifeActor_Helicopter *p;
	if (eInterface != EActorInterface_GetPosition) {
		return CAutoPtr_IQueryActorInterface_int_{nullptr};
	}
	return CAutoPtr_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPosition_ *>(this))};
}

// 0x199ef8 CLifeActor_Helicopter::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Helicopter::QueryInterface__c(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Helicopter *pToCopy;
	// struct CLifeActor_Helicopter *from;
	// struct CLifeActor_Helicopter *p;
	if (eInterface != EActorInterface_GetPosition) {
		return CAutoPtr_const_IQueryActorInterface_int_{nullptr};
	}
	return CAutoPtr_const_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPosition_ *>(this))};
}

