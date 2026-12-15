// STATUS: PORTED fails: 0x195ae0 Create, 0x195d38 Delete, 0x195cd0 ~CLifeActor_OnlineLobby (port crash 4 in the CLifeEntityManager::RegisterUpdate/RegisterRender/UnregisterUpdate call; that file is only auto-ported and BLOCKED on dpl.h (m_array of 4-byte pointers); PS2 returns normally; tester?)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Actors/LifeActor_OnlineLobby.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/LifeActor_OnlineLobby.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1959f0 CLifeActor_OnlineLobby::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_OnlineLobby::Initialise(struct CAutoPtr_CLifePropertyStream_int_ piPropertyStream, unsigned int unused1, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matrix;
	// struct SPrimitiveData primData;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeActor_OnlineLobby *pToCopy;
	// struct CLifeActor_OnlineLobby *from;
	// struct CLifeActor_OnlineLobby *p;
	// struct ILifeActor *from;
	m_bEnabled = false;
	m_pOwner = pDataObjects->m_lifeEventData;
	MAm4 matrix;
	memset(&matrix, 0, sizeof(matrix));  // PS2 stack scratch is zero in the test; GetMatrix may not write it
	piPropertyStream.m_pPointer->GetMatrix((char *)"Matrix", matrix);
	SPrimitiveData primData;
	memset(&primData, 0, sizeof(primData));
	piPropertyStream.m_pPointer->GetPrimitive((char *)"Primitive", primData);
	m_Message = false;
	float matrixF[16];
	memcpy(matrixF, &matrix, sizeof(matrixF));
	float position[4] = {matrixF[12], matrixF[13], matrixF[14], 1.0f};
	memcpy(&m_v4Position, position, 16);
	m_activationDistance = primData._anon4.fWidth;
	m_select.input_ = static_cast<FrontendInputManager *>(_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend])->get_input(EInputAction_Menu_Select);
	m_select.was_pressed_ = false;
	m_uID = uid;
	CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = this;
	return result;
}

// 0x195ae0 CLifeActor_OnlineLobby::Create
bool CLifeActor_OnlineLobby::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_OnlineLobby *pToCopy;
	// struct CLifeActor_OnlineLobby *from;
	// struct CLifeActor_OnlineLobby *p;
  CAutoPtr_ILifeEntity_int_ entity;
  
  if (this->m_bEnabled == false) {
    this->m_Triggered = false;
    this->m_bEnabled = true;
    entity.m_pPointer = static_cast<ILifeEntity *>(this);
    if (this == nullptr) {
      entity.m_pPointer = nullptr;
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEntityManager]))->RegisterUpdate(entity);
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEntityManager]))->RegisterRender(entity);
    ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uID, (char *)"Online Lobby", (char *)"Enable");
  }
  return true;
}

// 0x195b78 CLifeActor_OnlineLobby::Update
int CLifeActor_OnlineLobby::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMapItem item;
  
  return 0x78;
}

// 0x195b88 CLifeActor_OnlineLobby::Render
void CLifeActor_OnlineLobby::Render(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs spec;
	// unsigned short ntext[40];
	// uint128_t t2;
	// uint128_t t1;
	// UTF16 *dest;
	if (m_Message != false) {
		FontSpecs spec;
		spec.justify = EJustify_Centered;
		spec.y = 0.1f;
		spec.w = 1.0f;
		spec.yScale = 0.8f;
		spec.spacing = 0.0f;
		spec.flags = 0;
		spec.x = 0.0f;
		spec.fontType = 0;
		spec.textType = 0;
		spec.xScale = 0.8f;
		unsigned short ntext[40];
		const char *text = "Network Not Available";
		unsigned short *dest = ntext;
		while (*text != '\0') {
			*dest++ = (unsigned short)(short)*text++;
		}
		*dest = 0;
		float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
		memcpy(&spec.colour, white, 16);
		CAutoPtr_IViewport_int_ piView;
		piView.m_pPointer = piViewport.m_pPointer;
		((CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager])->Print(piView, spec, (UTF16 *)ntext);
	}
}

// 0x195cd0 CLifeActor_OnlineLobby::~CLifeActor_OnlineLobby
CLifeActor_OnlineLobby::~CLifeActor_OnlineLobby() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;


  this->Delete();

  return;
}

// 0x195d38 CLifeActor_OnlineLobby::Delete
void CLifeActor_OnlineLobby::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_OnlineLobby *pToCopy;
	// struct CLifeActor_OnlineLobby *from;
	// struct CLifeActor_OnlineLobby *p;
  CAutoPtr_ILifeEntity_int_ entity;
  
  if (this->m_bEnabled != false) {
    this->m_bEnabled = false;
    entity.m_pPointer = static_cast<ILifeEntity *>(this);
    if (this == nullptr) {
      entity.m_pPointer = nullptr;
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[ESingletonType_LifeEntityManager]))->UnregisterUpdate(entity);
    ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_uID, (char *)"Online  Lobby", (char *)"Disable");
  }
  return;
}

// 0x195d98 CLifeActor_OnlineLobby::GetUID
uint64 CLifeActor_OnlineLobby::GetUID() {
  return this->m_uID;
}

// 0x195da0 CLifeActor_OnlineLobby::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_OnlineLobby::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x195da8 CLifeActor_OnlineLobby::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_OnlineLobby::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x3a1c38 CLifeActor_OnlineLobby::hamsterFactoryType
EFactoryType CLifeActor_OnlineLobby::hamsterFactoryType() {
  return EFactoryType_LifeActor_OnlineLobby;
}

