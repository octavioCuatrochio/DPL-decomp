// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/LifeActor_LifeEventLoad.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/LifeActor_LifeEventLoad.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1955f8 CLifeActor_LifeEventLoad::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_LifeEventLoad::Initialise(struct CAutoPtr_CLifePropertyStream_int_ properties, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matrix;
	// int icon;
	// EMapIcon iconType;
	// int iFlags;
	// int eventType;
	// char *fmvName;
	// EMS_MissionID parentID;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeActor_LifeEventLoad *pToCopy;
	// struct CLifeActor_LifeEventLoad *from;
	// struct CLifeActor_LifeEventLoad *p;
	// struct ILifeActor *from;
	this->m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	this->m_uID = uid;
	this->m_bEnabled = false;
	int iFlags = 0;
	int eventType = 0;
	int icon = 0;
	char *fmvName = nullptr;
	MAm4 matrix;
	memset(&matrix, 0, sizeof(matrix));  // uninitialised on the PS2 when GetMatrix fails
	properties.m_pPointer->GetMatrix((char *)"Matrix", matrix);
	properties.m_pPointer->GetEnum((char *)"Sub Mission ID", this->m_lifeEventID);
	properties.m_pPointer->GetEnum((char *)"Event Type", eventType);
	properties.m_pPointer->GetFlags((char *)"Flags", iFlags);
	properties.m_pPointer->GetEnum((char *)"Icon Type", icon);
	properties.m_pPointer->GetLocalisedString((char *)"Mission Name", this->m_localisedString);
	properties.m_pPointer->GetString((char *)"FMV Filename", fmvName);
	if (fmvName != nullptr && *fmvName == '\0') {
		fmvName = nullptr;
	}
	int iconType;
	switch (icon) {
	case 2: iconType = 1; break;
	case 3: iconType = 8; break;
	case 7: iconType = 2; break;
	case 8: iconType = 3; break;
	case 10: iconType = 4; break;
	case 0xd: iconType = 5; break;
	case 0xe: iconType = 7; break;
	default: iconType = 0; break;
	}
	AP_SET4(this->m_position.m_Vector, AP_F4(matrix.m_Matrix.col[3])[0], AP_F4(matrix.m_Matrix.col[3])[1], AP_F4(matrix.m_Matrix.col[3])[2], 1.0f);
	EMS_MissionID parentID = this->m_pOwner.m_pPointer->GetLifeEventID();
	GetLifeProgression().AddLifeEventData(this->m_lifeEventID, parentID, (char *)0x0, &this->m_localisedString, fmvName, this->m_position, eventType, iFlags, iconType);
	return CAutoPtr_ILifeActor_int_{static_cast<ILifeActor *>(this)};
}

// 0x195820 CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad
CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;


  this->Delete();

  return;
}

// 0x1958b8 CLifeActor_LifeEventLoad::Create
bool CLifeActor_LifeEventLoad::Create() {
  CLifeEventData *pCVar1;
  
  if (this->m_bEnabled == false) {
    pCVar1 = (this->m_pOwner).m_pPointer;
    this->m_bEnabled = true;
    ((CLifeDebug *)(&pCVar1->m_debug))->AddActorLogMessage(this->m_uID, (char *)"Life Event", (char *)"Enable");
  }
  return true;
}

// 0x195908 CLifeActor_LifeEventLoad::Delete
void CLifeActor_LifeEventLoad::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_LifeEventLoad *pToCopy;
	// struct CLifeActor_LifeEventLoad *from;
	// struct CLifeActor_LifeEventLoad *p;
  CAutoPtr_ILifeEntity_int_ entity;
  
  if (this->m_bEnabled != false) {
    this->m_bEnabled = false;
    entity.m_pPointer = (ILifeEntity *)this;
    if (this == nullptr) {
      entity.m_pPointer = nullptr;
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEntityManager]))->UnregisterUpdate(entity);
    ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uID, (char *)"Life Event", (char *)"Disable");
  }
  return;
}

// 0x195968 CLifeActor_LifeEventLoad::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_LifeEventLoad::QueryInterface(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_LifeEventLoad *pToCopy;
	// struct CLifeActor_LifeEventLoad *from;
	// struct CLifeActor_LifeEventLoad *p;
	if (eInterface == EActorInterface_GetPosition) {
		return CAutoPtr_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPosition_ *>(this))};
	}
	return CAutoPtr_IQueryActorInterface_int_{nullptr};
}

// 0x195990 CLifeActor_LifeEventLoad::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_LifeEventLoad::QueryInterface__c(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_LifeEventLoad *pToCopy;
	// struct CLifeActor_LifeEventLoad *from;
	// struct CLifeActor_LifeEventLoad *p;
	if (eInterface == EActorInterface_GetPosition) {
		return CAutoPtr_const_IQueryActorInterface_int_{static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPosition_ *>(this))};
	}
	return CAutoPtr_const_IQueryActorInterface_int_{nullptr};
}

// 0x1959b8 CLifeActor_LifeEventLoad::GetUID
uint64 CLifeActor_LifeEventLoad::GetUID() {
  return this->m_uID;
}

// 0x1959c0 CLifeActor_LifeEventLoad::Update
int CLifeActor_LifeEventLoad::Update() {
  return 0x78;
}

// 0x1959c8 CLifeActor_LifeEventLoad::Render
void CLifeActor_LifeEventLoad::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
  return;
}

// 0x3a1b98 CLifeActor_LifeEventLoad::CLifeActor_LifeEventLoad
CLifeActor_LifeEventLoad::CLifeActor_LifeEventLoad() {

	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3a1c00 CLifeActor_LifeEventLoad::hamsterFactoryType
EFactoryType CLifeActor_LifeEventLoad::hamsterFactoryType() {
  return EFactoryType_LifeActor_LifeEventLoad;
}

// 0x3a1c08 CLifeActor_LifeEventLoad::GetPosition
struct MAv4 CLifeActor_LifeEventLoad::GetPosition() {
  return AP_VEC<MAv4>(*&(this->m_position).m_Vector);
}

