// STATUS: PORTED fails: Initialise/dtor/Delete (port crash in unported CCollectableManager), CoreCreate+GetAttachedMatrix (callee call mismatch through garbage vtable of QueryInterface result; tester?)
// bucket: manual   PS2 file: Projects/Driver4/Life/Actors/Collectable/LifeActor_Collectable.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Collectable/LifeActor_Collectable.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x196808 CLifeActor_Collectable::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Collectable::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, unsigned int nObjectIndex, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	// struct CLifeActor_Collectable *pToCopy;
	// struct CLifeActor_Collectable *from;
	// struct CLifeActor_Collectable *p;
	// struct ILifeActor *from;
  uint32_t uVar1;
  int flags;
  
  (this->m_pOwner).m_pPointer = (pDataObjects->m_lifeEventData).m_pPointer;
  uVar1 = INVALID_ATTRACTOR_HANDLE.m_issue;
  (this->m_attractorHandle).m_element = INVALID_ATTRACTOR_HANDLE.m_element;
  (this->m_attractorHandle).m_issue = uVar1;
  this->m_value = 0.0f;
  this->m_respawnTime = 0.0f;
  (this->m_attachedTo).m_pPointer = (ILifeActor *)0x0;
  this->m_uid = uid;
  this->m_type = -1;
  this->m_eCollectableStatus = eCollectableStatus_Available;
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetMatrix((char *)"Matrix", this->m_matrix);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetAssetID((char *)"Asset Type", this->m_type);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Value", this->m_value);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Respawn Time", this->m_respawnTime)
  ;
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Attach To", this->m_attachedTo);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  this->m_physical = (bool)((byte)((uint)flags >> 0x10) & 1);
  if ((flags & 1U) != 0) {
    this->CoreCreate();
  }
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((ILifeActor *)this)};
}

// 0x196938 CLifeActor_Collectable::CoreCreate
bool CLifeActor_Collectable::CoreCreate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Collectable *pToCopy;
	// struct CLifeActor_Collectable *from;
	// struct CLifeActor_Collectable *p;
	if (m_attachedTo.m_pPointer != nullptr) {
		float col3[4];
		memcpy(col3, &m_matrix.m_Matrix.col[3], 16);
		col3[0] = -col3[0];
		col3[2] = -col3[2];
		memcpy(&m_matrix.m_Matrix.col[3], col3, 16);
		MAm4 attached = GetAttachedMatrix();
		m_matrix = attached;
	}
	if (m_type != 6 || !((CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings])->HaveCheatToken(m_uid)) {
		CAutoPtr_CLifeActor_Collectable_int_ owner;
		owner.m_pPointer = this;
		m_attractorHandle = ((CCollectableManager *)_7hamster_g_aSingletons[ESingletonType_CollectableManager])->AddCollectable(m_matrix, m_type, m_value, m_respawnTime, m_physical, owner);
		bool invalid = false;
		if (m_attractorHandle.m_element == INVALID_ATTRACTOR_HANDLE.m_element) {
			invalid = m_attractorHandle.m_issue == INVALID_ATTRACTOR_HANDLE.m_issue;
		}
		if (!invalid) {
			((CLifeDebug *)(&((m_pOwner).m_pPointer)->m_debug))->AddActorLogMessage(m_uid, (char *)"Collectable", (char *)"Enable");
		}
	}
	return true;
}

// 0x196a68 CLifeActor_Collectable::GetAttachedMatrix
struct MAm4 CLifeActor_Collectable::GetAttachedMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct CAutoPtr_const_QueryGameInterface_IMovingObject__int_ piMovingObject;
	// struct MAm4 matrix;
	// struct QueryGameInterface_IGetPosition_ *result;
	// struct QueryGameInterface_IMovingObject_ *result;
	// struct MAm4 rotMatrix;
	CAutoPtr_IQueryActorInterface_int_ qGetPosition = m_attachedTo.m_pPointer->QueryInterface(EActorInterface_GetPosition);
	QueryGameInterface_IGetPosition_ *piGetPosition = static_cast<QueryGameInterface_IGetPosition_ *>(qGetPosition.m_pPointer);
	CAutoPtr_IQueryActorInterface_int_ qMoving = m_attachedTo.m_pPointer->QueryInterface(EActorInterface_MovingObject);
	QueryGameInterface_IMovingObject_ *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(qMoving.m_pPointer);
	MAm4 matrix = m_matrix;
	if (piGetPosition != nullptr && piMovingObject != nullptr) {
		MAm4 rotMatrix = static_cast<IMovingObject *>(piMovingObject)->GetMatrix();
		matrix = rotMatrix.operator*(m_matrix);
	}
	return matrix;
}

// 0x196bd0 CLifeActor_Collectable::~CLifeActor_Collectable
CLifeActor_Collectable::~CLifeActor_Collectable() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  this->Delete();

  return;
}

// 0x196c48 CLifeActor_Collectable::Create
bool CLifeActor_Collectable::Create() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_attractorHandle).m_element == INVALID_ATTRACTOR_HANDLE.m_element) {
    bVar1 = (this->m_attractorHandle).m_issue == INVALID_ATTRACTOR_HANDLE.m_issue;
  }
  if (bVar1) {
    this->CoreCreate();
  }
  return true;
}

// 0x196ca0 CLifeActor_Collectable::Delete
void CLifeActor_Collectable::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Collectable *pToCopy;
	// struct CLifeActor_Collectable *from;
	// struct CLifeActor_Collectable *p;
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_attractorHandle).m_element == INVALID_ATTRACTOR_HANDLE.m_element) {
    bVar1 = (this->m_attractorHandle).m_issue == INVALID_ATTRACTOR_HANDLE.m_issue;
  }
  if (!bVar1) {
    ((CCollectableManager *)(_7hamster_g_aSingletons[0xb7]))->CCollectableManager::RemoveCollectable(CAutoPtr_CLifeActor_Collectable_int_{(decltype(CAutoPtr_CLifeActor_Collectable_int_::m_pPointer))(this)});
    ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Collectable", (char *)"Disable");
  }
  return;
}

// 0x196d20 CLifeActor_Collectable::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Collectable::QueryInterface(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Collectable *pToCopy;
	// struct CLifeActor_Collectable *from;
	// struct CLifeActor_Collectable *p;
	if (eInterface != EActorInterface_GetPosition) return CAutoPtr_IQueryActorInterface_int_{nullptr};
	QueryGameInterface_IGetPosition_ *sub = static_cast<QueryGameInterface_IGetPosition_ *>(this);
	return CAutoPtr_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(sub)};
}

// 0x196d48 CLifeActor_Collectable::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Collectable::QueryInterface__c(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Collectable *pToCopy;
	// struct CLifeActor_Collectable *from;
	// struct CLifeActor_Collectable *p;
	if (eInterface != EActorInterface_GetPosition) return CAutoPtr_const_IQueryActorInterface_int_{nullptr};
	QueryGameInterface_IGetPosition_ *sub = static_cast<QueryGameInterface_IGetPosition_ *>(this);
	return CAutoPtr_const_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(sub)};
}

// 0x196d70 CLifeActor_Collectable::SetStatus
void CLifeActor_Collectable::SetStatus(EStatus eStatus) {
  this->m_eCollectableStatus = eStatus;
  return;
}

// 0x196d78 CLifeActor_Collectable::GetStatus
EStatus CLifeActor_Collectable::GetStatus() {
  return this->m_eCollectableStatus;
}

// 0x196d80 CLifeActor_Collectable::GetPosition
struct MAv4 CLifeActor_Collectable::GetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Collectable *pToCopy;
	// struct CLifeActor_Collectable *from;
	// struct CLifeActor_Collectable *p;
  MAv4 MVar1;
  
  if (this->m_physical == false) {
    MVar1.m_Vector = (this->m_matrix).m_Matrix.col[3];
  }
  else {
    MVar1 = ((CCollectableManager *)(_7hamster_g_aSingletons[0xb7]))->CCollectableManager::GetCollectablePosition(CAutoPtr_const_CLifeActor_Collectable_int_{(decltype(CAutoPtr_const_CLifeActor_Collectable_int_::m_pPointer))(this)});
  }
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

