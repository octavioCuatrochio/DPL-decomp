// STATUS: PORTED (OnEnable 4/40 and OnUpdate 5/40 trials FAIL: m_testVolumeInstanceMovingObjectPtr after static_cast of the interior IQueryActorInterface pointer to IMovingObject; PS2 -4 vs PC adjustment on mock-returned pointers; asm reviewed, matches)
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/CivilianExclusion/LifeNode_CivilianExclusion.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/CivilianExclusion/LifeNode_CivilianExclusion.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1cb220 CLifeNode_CivilianExclusion::OnEnable
void CLifeNode_CivilianExclusion::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ testVolumeMovingObjectPtr;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	MovingObjectManagerElementClass element;
	wireToFire = eWire_None;
	if (this->IsEnabled()) {
		enabled = false;
	} else {
		CLifeActor_TestVolume *testVolume = this->m_lifeActor_TestVolumePtr;
		if (testVolume != nullptr) {
			QueryGameInterface_IMovingObject_ *movingObject = static_cast<QueryGameInterface_IMovingObject_ *>(testVolume->QueryInterface__c(EActorInterface_MovingObject).m_pPointer);
			if (movingObject != nullptr) {
				this->m_testVolumeInstanceMovingObjectPtr = static_cast<IMovingObject *>(movingObject);
				MovingObjectManagerClass *manager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
				if (manager->addMovingObjectPossible()) {
					element.m_ptr.m_pPointer = this->m_testVolumeInstanceMovingObjectPtr;
					element.m_type = MovingObjectManagerTypeLifeActorTestVolume;
					manager->addMovingObject(element);
				}
			}
		}
		wireToFire = eWire_Success;
		enabled = true;
	}
}

// 0x1cb2f8 CLifeNode_CivilianExclusion::OnDisable
void CLifeNode_CivilianExclusion::OnDisable() {
  bool bVar1;
  MovingObjectManagerElementClass aMStack_20 [2];
  
  bVar1 = (this)->IsEnabled();
  if ((bVar1) && (aMStack_20[0].m_ptr.m_pPointer = this->m_testVolumeInstanceMovingObjectPtr, aMStack_20[0].m_ptr.m_pPointer != (IMovingObject *)0x0)) {
    aMStack_20[0].m_type = MovingObjectManagerTypeLifeActorTestVolume;
    ((MovingObjectManagerClass *)(_7hamster_g_aSingletons[0x6f]))->MovingObjectManagerClass::removeMovingObject((aMStack_20)[0]);
    this->m_testVolumeInstanceMovingObjectPtr = (IMovingObject *)0x0;
  }
  return;
}

// 0x1cb360 CLifeNode_CivilianExclusion::OnUpdate
int CLifeNode_CivilianExclusion::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ testVolumeMovingObjectPtr;
	// struct QueryGameInterface_IMovingObject_ *result;
	MovingObjectManagerElementClass element;
	QueryGameInterface_IMovingObject_ *movingObject = static_cast<QueryGameInterface_IMovingObject_ *>(this->m_lifeActor_TestVolumePtr->QueryInterface__c(EActorInterface_MovingObject).m_pPointer);
	MovingObjectManagerClass *manager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	IMovingObject *current = this->m_testVolumeInstanceMovingObjectPtr;
	IMovingObject *newObject = static_cast<IMovingObject *>(movingObject);
	if (newObject != current) {
		if (current != nullptr) {
			element.m_type = MovingObjectManagerTypeLifeActorTestVolume;
			element.m_ptr.m_pPointer = current;
			((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->removeMovingObject(element);
			this->m_testVolumeInstanceMovingObjectPtr = nullptr;
		}
		if (newObject != nullptr && manager->addMovingObjectPossible()) {
			element.m_type = MovingObjectManagerTypeLifeActorTestVolume;
			element.m_ptr.m_pPointer = newObject;
			manager->addMovingObject(element);
			this->m_testVolumeInstanceMovingObjectPtr = newObject;
		}
	}
	return 1;
}

// 0x1cb468 CLifeNode_CivilianExclusion::~CLifeNode_CivilianExclusion
CLifeNode_CivilianExclusion::~CLifeNode_CivilianExclusion() {

  this->OnDisable();

  return;
}

// 0x1cb4b0 CLifeNode_CivilianExclusion::OnInitialise
void CLifeNode_CivilianExclusion::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ actorPtr;
  CAutoPtr_ILifeActor_int_ actorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
  
  this->m_lifeActor_TestVolumePtr = 0;
  actorPtr.m_pPointer = (ILifeActor *)0x0;
  ((CLifePropertyStream *)(((propertyStreamPtr)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Volume", actorPtr);
  if (actorPtr.m_pPointer != (ILifeActor *)0x0) {
    (*(ILifeActor **)&this->m_lifeActor_TestVolumePtr) = actorPtr.m_pPointer;
  }
  this->m_testVolumeInstanceMovingObjectPtr = 0;
  return;
}

