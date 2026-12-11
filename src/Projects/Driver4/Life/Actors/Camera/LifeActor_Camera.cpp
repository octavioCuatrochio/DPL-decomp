// STATUS: PORTED untested: 0x197598(PS2 crashed on every random input; reviewed twice against asm; character-branch ignored call is vtable[22] GetCharacter, dpl.h has one GetCharacter)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/Camera/LifeActor_Camera.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Camera/LifeActor_Camera.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x197598 CLifeActor_Camera::CreateCamera
struct CAutoPtr_ICamera_int_ CLifeActor_Camera::CreateCamera() {
	CAutoPtr_ICamera_int_ piCamera;
	if (this->m_pAttachTo.m_pPointer != nullptr) {
		CMatrixOffsetCamera *camera = (CMatrixOffsetCamera *)hamster__CreateObject(EFactoryType_Camera_MatrixOffset);
		hamster__GetFactoryName(EFactoryType_Camera_MatrixOffset);
		if (this->m_pLookAt.m_pPointer != nullptr) {
			CAutoPtr_IQueryActorInterface_int_ lookAtQi = this->m_pLookAt.m_pPointer->QueryInterface(EActorInterface_GetPosition);
			QueryGameInterface_IGetPosition_ *pLookAtPosition = static_cast<QueryGameInterface_IGetPosition_ *>(lookAtQi.m_pPointer);
			CAutoPtr_IQueryActorInterface_int_ attachQi = this->m_pAttachTo.m_pPointer->QueryInterface(EActorInterface_MovingObject);
			QueryGameInterface_IMovingObject_ *piGetObject = static_cast<QueryGameInterface_IMovingObject_ *>(attachQi.m_pPointer);
			MAm4 moffset = piGetObject->GetMatrix();
			// VU0 vsub.xyzw: this->m_matrix.col[3] - moffset.col[3]; w is then set to 1.0
			MAv4 voffset;
			AP_SET4(voffset.m_Vector, AP_F4(this->m_matrix.m_Matrix.col[3])[0] - AP_F4(moffset.m_Matrix.col[3])[0], AP_F4(this->m_matrix.m_Matrix.col[3])[1] - AP_F4(moffset.m_Matrix.col[3])[1], AP_F4(this->m_matrix.m_Matrix.col[3])[2] - AP_F4(moffset.m_Matrix.col[3])[2], 1.0f);
			camera->Initialise(piGetObject, voffset, pLookAtPosition);
		} else {
			CAutoPtr_IQueryActorInterface_int_ attachQi = this->m_pAttachTo.m_pPointer->QueryInterface(EActorInterface_MovingObject);
			QueryGameInterface_IMovingObject_ *piGetObject = static_cast<QueryGameInterface_IMovingObject_ *>(attachQi.m_pPointer);
			MAm4 attached = piGetObject->GetMatrix();
			MAm4 moffset;
			AP_SET4(moffset.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(moffset.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
			AP_SET4(moffset.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
			AP_SET4(moffset.m_Matrix.col[3], AP_F4(this->m_matrix.m_Matrix.col[3])[0] - AP_F4(attached.m_Matrix.col[3])[0], AP_F4(this->m_matrix.m_Matrix.col[3])[1] - AP_F4(attached.m_Matrix.col[3])[1], AP_F4(this->m_matrix.m_Matrix.col[3])[2] - AP_F4(attached.m_Matrix.col[3])[2], 1.0f);
			camera->Initialise(piGetObject, moffset);
		}
		piCamera.m_pPointer = static_cast<ICamera *>(camera);
		return piCamera;
	}
	if (this->m_pLookAt.m_pPointer != nullptr) {
		float offset = 0.0f;
		int nCameraStepsPerUpdate = 1;
		CAutoPtr_IQueryActorInterface_int_ lookAtQi = this->m_pLookAt.m_pPointer->QueryInterface(EActorInterface_GetPosition);
		CAutoPtr_const_IGetPosition_int_ piInterest;
		piInterest.m_pPointer = static_cast<IGetPosition *>(static_cast<QueryGameInterface_IGetPosition_ *>(lookAtQi.m_pPointer));
		EFactoryType factoryType = this->m_pLookAt.m_pPointer->hamsterFactoryType();
		if (factoryType == EFactoryType_LifeActor_Character) {
			nCameraStepsPerUpdate = 4;
			offset = 1.8f;
			// 0x3fe66666; the result of the call is unused
			static_cast<CLifeActor_Character *>(this->m_pLookAt.m_pPointer)->m_piCharacterInstance.m_pPointer->GetCharacter();
		} else if (factoryType == EFactoryType_LifeActor_Vehicle) {
			static_cast<CLifeActor_Vehicle *>(this->m_pLookAt.m_pPointer)->m_piVehicleInstance.m_pPointer->IVehiclePtr();
		}
		CTrackingCamera *camera = (CTrackingCamera *)hamster__CreateObject(EFactoryType_Camera_Tracking);
		hamster__GetFactoryName(EFactoryType_Camera_Tracking);
		CAutoPtr_const_ILodHint_int_ piLod;
		piLod.m_pPointer = nullptr;
		CTrackingCamera *result = camera->Initialise(AP_VEC<MAv4>(this->m_matrix.m_Matrix.col[3]), piInterest, 1.0f, 0.0f, 1.0f, offset, piLod, ELodHint_Whatever, nCameraStepsPerUpdate);
		piCamera.m_pPointer = static_cast<ICamera *>(result);
		return piCamera;
	}
	CFixedCamera *camera = (CFixedCamera *)hamster__CreateObject(EFactoryType_Camera_Fixed);
	hamster__GetFactoryName(EFactoryType_Camera_Fixed);
	CFixedCamera *result = camera->Initialise(this->m_matrix, 1.0f, 0.0f, 1.0f);
	piCamera.m_pPointer = static_cast<ICamera *>(result);
	return piCamera;
}

// 0x1979c0 CLifeActor_Camera::~CLifeActor_Camera
CLifeActor_Camera::~CLifeActor_Camera() {

  return;
}

// 0x1979f0 CLifeActor_Camera::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_Camera::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, unsigned int nObjectIndex, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_Camera *pToCopy;
	// struct CLifeActor_Camera *from;
	// struct CLifeActor_Camera *p;
	// struct ILifeActor *from;
  CLifeEventData *pCVar1;
  
                    /* end of inlined section */
  pCVar1 = (pDataObjects->m_lifeEventData).m_pPointer;
  this->m_uid = uid;
  (this->m_pOwner).m_pPointer = pCVar1;
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetMatrix((char *)"Matrix", this->m_matrix);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetOptionalActor((char *)"Attach To", this->m_pAttachTo);
  ((CLifePropertyStream *)(propStream.m_pPointer))->CLifePropertyStream::GetOptionalActor((char *)"Look At", this->m_pLookAt);
  return CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((ILifeActor *)this)};
}

// 0x197a68 CLifeActor_Camera::Create
bool CLifeActor_Camera::Create() {
  CAutoPtr_ICamera_int_ createCamera;
  uint64 uid;
  
  this->m_created = true;
  createCamera = this->CreateCamera();
  uid = this->m_uid;
  (this->m_pCamera).m_pPointer = createCamera.m_pPointer;
  ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(uid, (char *)"Camera", (char *)"Enable");
  return true;
}

// 0x197ac0 CLifeActor_Camera::Delete
void CLifeActor_Camera::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
  ICamera *pPointer;
  void_hamster__SHamsterDelete d;
  
  if ((this->m_created != false) && (pPointer = (this->m_pCamera).m_pPointer, pPointer != nullptr)) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()(pPointer);
    (this->m_pCamera).m_pPointer = nullptr;
    ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uid, (char *)"Camera", (char *)"Disable");
    this->m_created = false;
  }
  return;
}

// 0x197b28 CLifeActor_Camera::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_Camera::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x197b30 CLifeActor_Camera::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_Camera::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x197b38 CLifeActor_Camera::GetPosition
struct MAv4 CLifeActor_Camera::GetPosition() {
  return AP_VEC<MAv4>((this->m_matrix).m_Matrix.col[3]);
}

// 0x197b40 CLifeActor_Camera::GetCamera
struct CAutoPtr_ICamera_int_ CLifeActor_Camera::GetCamera() {
  return CAutoPtr_ICamera_int_{(decltype(CAutoPtr_ICamera_int_::m_pPointer))((this->m_pCamera).m_pPointer)};
}

