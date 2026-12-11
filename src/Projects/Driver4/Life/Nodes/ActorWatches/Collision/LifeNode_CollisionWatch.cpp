// STATUS: PORTED fails (tester gap): 0x1c2e08 CollisionCallback / 0x1c31c8 GetPhysicsObject: only when QueryInterface returns a pointer: static_cast<QueryGameInterface_IGetPhysicsObject_*> subtracts the PC base offset (8) vs PS2 4, the tester maps the this arg of the virtual GetPhysicsObject call to 4/12 instead of PS2 0x1020910
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Collision/LifeNode_CollisionWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Collision/LifeNode_CollisionWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c2e08 CLifeNode_CollisionWatch::CollisionCallback
void CLifeNode_CollisionWatch::CollisionCallback(struct SCollisionInfo info) {
	// locals in the PS2 build (incl. inlined callees):
	// bool fire;
	// struct CAutoPtr_QueryGameInterface_IGetPhysicsObject__int_ piGetPhys;
	// struct QueryGameInterface_IGetPhysicsObject_ *result;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// PHbaseObj *pObj;
	bool fire = false;
	PHbaseObj *pObject = info.pObject;
	if (m_collisionWatchType == 2) {
		if (info.eType != ECollisionWatchType_Bullet) {
			return;
		}
		m_wireCollection.WireCollection::NotifySuccess();
		if (m_bSingleShot == false) {
			return;
		}
		this->Disable();
		return;
	}
	if (!(m_fThreshold < info.fForce)) {
		return;
	}
	ILifeActor *second = m_pSecondActor.m_pPointer;
	if (second == nullptr) {
		if (m_bPlayerVehicleIsSecondActor == false) {
			fire = true;
		} else {
			ICharacter *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->CLifeSystem::GetPlayerCharacter();
			CAutoPtr_IVehicle_int_ vehicle = player->GetVehicle();
			if (vehicle.m_pPointer != nullptr) {
				CAutoPtr_IHandling_int_ handling = vehicle.m_pPointer->GetHandling();
				PHbaseObj *vehicleObj = (PHbaseObj *)static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();   // PHobject: same object as PHbaseObj on the PS2
				if (vehicleObj != nullptr) {
					fire = (vehicleObj == pObject);
				}
			}
		}
	} else {
		CAutoPtr_IQueryActorInterface_int_ q = second->QueryInterface(EActorInterface_GetPhysicsObject);
		if (q.m_pPointer != nullptr) {
			QueryGameInterface_IGetPhysicsObject_ *piGetPhys = static_cast<QueryGameInterface_IGetPhysicsObject_ *>(q.m_pPointer);
			PHbaseObj *secondObj = piGetPhys->GetPhysicsObject();
			fire = (pObject == secondObj);
		}
	}
	if (fire) {
		m_wireCollection.WireCollection::NotifySuccess();
		if (m_bSingleShot != false) {
			this->Disable();
		}
	}
}

// 0x1c2fe8 CLifeNode_CollisionWatch::~CLifeNode_CollisionWatch
CLifeNode_CollisionWatch::~CLifeNode_CollisionWatch() {
                    /* end of inlined section */

  (((BaseLifeNode *)this))->BaseLifeNode::Disable();

  return;
}

// 0x1c3058 CLifeNode_CollisionWatch::OnInitialise
void CLifeNode_CollisionWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	int flags = 0;
	m_pActor.m_pPointer = nullptr;
	m_pSecondActor.m_pPointer = nullptr;
	propertiesStream.m_pPointer->GetWireCollection("pWireCollection", m_wireCollection);
	propertiesStream.m_pPointer->GetActor("Actor", m_pActor);
	propertiesStream.m_pPointer->GetEnum("Collision Type", m_collisionWatchType);
	propertiesStream.m_pPointer->GetOptionalActor("Second Actor", m_pSecondActor);
	propertiesStream.m_pPointer->GetScalar("Impact Threshold", m_fThreshold);
	propertiesStream.m_pPointer->GetFlags("Flags", flags);
	m_bSingleShot = flags & 1;
	m_bPlayerVehicleIsSecondActor = (flags >> 4) & 1;
}

// 0x1c3128 CLifeNode_CollisionWatch::OnEnable
void CLifeNode_CollisionWatch::OnEnable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_CollisionWatch *pToCopy;
	// struct CLifeNode_CollisionWatch *from;
	// struct CLifeNode_CollisionWatch *p;
  bool isEnabled;
  CAutoPtr_IWatchPhysicsObject_int_ pWatch;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    pWatch.m_pPointer = (IWatchPhysicsObject *)this;
    if (this == nullptr) {
      pWatch.m_pPointer = nullptr;
    }
    ((CCollisionWatchList *)(_7hamster_g_aSingletons[ESingletonType_CollisionWatchList]))->RegisterPhysicsWatch(pWatch);
  }
  return;
}

// 0x1c3178 CLifeNode_CollisionWatch::OnDisable
void CLifeNode_CollisionWatch::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_CollisionWatch *pToCopy;
	// struct CLifeNode_CollisionWatch *from;
	// struct CLifeNode_CollisionWatch *p;
  bool isEnabled;
  CAutoPtr_IWatchPhysicsObject_int_ pWatch;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled) {
    pWatch.m_pPointer = (IWatchPhysicsObject *)this;
    if (this == nullptr) {
      pWatch.m_pPointer = nullptr;
    }
    ((CCollisionWatchList *)(_7hamster_g_aSingletons[ESingletonType_CollisionWatchList]))->UnRegisterPhysicsWatch(pWatch);
  }
  return;
}

// 0x1c31c8 CLifeNode_CollisionWatch::GetPhysicsObject
PHbaseObj *CLifeNode_CollisionWatch::GetPhysicsObject() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_QueryGameInterface_IGetPhysicsObject__int_ piGetPhys;
	// struct QueryGameInterface_IGetPhysicsObject_ *result;
	ILifeActor *actor = m_pActor.m_pPointer;
	CAutoPtr_IQueryActorInterface_int_ q = actor->QueryInterface(EActorInterface_GetPhysicsObject);
	if (q.m_pPointer == nullptr) {
		return nullptr;
	}
	return static_cast<QueryGameInterface_IGetPhysicsObject_ *>(q.m_pPointer)->GetPhysicsObject();
}

