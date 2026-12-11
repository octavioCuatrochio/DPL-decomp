// STATUS: PORTED fails: 0x1ef0f8 Activate (port crash 11 inside the in-file Update call on a random CLifeActor_Prop actor while PS2 returns normally; Update itself PASSES alone; tester?)
// bucket: vecmath   PS2 file: Projects/Driver4/Overlays/CBarFiller.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/CBarFiller.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1eecf0 CBarFiller::Update
void CBarFiller::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeInstance_Character_int_ piCharacterInstance;
	// struct ILifeInstance_Character *result;
	// struct CAutoPtr_ILifeInstance_Vehicle_int_ piVehicleInstance;
	// struct ILifeInstance_Vehicle *result;
	// struct ILifeActor *p;
	// struct SMapItem item;
	// int r;
	// int g;
	// int b;
	// int a;
	if (m_pGraphic == 0) return;
	ILifeActor *actor = m_piActor.m_pPointer;
	if (actor == 0) return;
	EFactoryType type = actor->hamsterFactoryType();
	float fillMax;
	if (type == EFactoryType_LifeActor_Character) {
		CAutoPtr_IQueryActorInterface_int_ q = m_piActor.m_pPointer->QueryInterface(EActorInterface_Atom);
		ILifeInstance_Character *ch = static_cast<ILifeInstance_Character *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q.m_pPointer)));
		float h = ch->health();
		if (h > 1.0f || 0.0f <= ch->health()) {
			if (ch->health() > 1.0f) m_fValue = 1.0f;
			else m_fValue = ch->health();
		} else {
			m_fValue = 0.0f;
		}
	} else if ((int)type < 0x72) {
		if (type == EFactoryType_LifeActor_Vehicle) {
			CAutoPtr_IQueryActorInterface_int_ q = m_piActor.m_pPointer->QueryInterface(EActorInterface_Atom);
			ILifeInstance_Vehicle *veh = static_cast<ILifeInstance_Vehicle *>(static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(q.m_pPointer)));
			IGetDamage *dmg = static_cast<IGetDamage *>(static_cast<VehicleInstanceActorInterfaces *>(veh));
			float d = dmg->GetDamage();
			if (d <= 1.0f && !(0.0f <= dmg->GetDamage())) {
				m_fValue = 1.0f;
			} else if (dmg->GetDamage() > 1.0f) {
				m_fValue = 0.0f;
			} else {
				m_fValue = 1.0f - dmg->GetDamage();
			}
		} else {
			m_fValue = 0.0f;
		}
	} else if (type == EFactoryType_LifeActor_Marker) {
		CLifeActor_Marker *marker = (CLifeActor_Marker *)m_piActor.m_pPointer;
		COverheadMap *map;
		if (marker == 0 || (map = ((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->m_piOHMap.m_pPointer) == 0) {
			// PS2 falls through to the width update below
		} else {
			SMapItem item;
			item.utfDescription = 0;
			SGameOverlayGraphic *g = m_pGraphic;
			float col[4];
			memcpy(col, &g->vColour, 16);
			float a = col[3] * 255.0f;
			float r = col[0] * 255.0f;
			float gr = col[1] * 255.0f;
			float b = col[2] * 255.0f;
			item.type = EMapItem_Positional_Marker;
			item.position = marker->GetPosition();
			item.utfDescription = 0;
			item.orientation = 0.0f;
			if (m_pText != 0) item.utfDescription = (UTF16 *)(long)m_pText->args[0];
			item.subItem.target.r = (uint8)(int)(r < 255.0f ? r : 255.0f);
			item.subItem.target.g = (uint8)(int)(gr < 255.0f ? gr : 255.0f);
			item.subItem.target.b = (uint8)(int)(b < 255.0f ? b : 255.0f);
			item.subItem.target.a = (uint8)(int)(a < 255.0f ? a : 255.0f);
			item.subItem.target.eMapIcon = EMapIcon_Default;
			item.subItem.target.bUseColour = false;
			map->AddItem(item);
		}
	} else {
		m_fValue = 0.0f;
	}
	fillMax = m_fMaxWidth;
	m_pGraphic->fW = m_fValue * fillMax;
}

// 0x1ef038 CBarFiller::CBarFiller
CBarFiller::CBarFiller() {
                    /* end of inlined section */
  this->m_pGraphic = nullptr;
  this->m_pText = nullptr;
  (this->m_piActor).m_pPointer = nullptr;
  this->m_fValue = 0.0f;
  this->m_fMaxWidth = 0.0f;
}

// 0x1ef058 CBarFiller::Initialise
void CBarFiller::Initialise(struct COverlays *pcOverlays, int *pIDs, int groupID) {
  SGameOverlayGraphic *overlayGraphic;
  SGameOverlayText *overlayText;
  
  overlayGraphic = pcOverlays->GetOverlayGraphic(*pIDs);
  this->m_pGraphic = overlayGraphic;
  overlayText = pcOverlays->GetOverlayText(pIDs[1]);
  this->m_pText = overlayText;
  if (this->m_pGraphic != nullptr) {
    this->m_fMaxWidth = this->m_pGraphic->fW;
  }
  pcOverlays->EnableGroup(groupID, false);
  return;
}

// 0x1ef0e0 CBarFiller::Release
void CBarFiller::Release() {
  this->m_fValue = 0.0f;
  this->m_pGraphic = nullptr;
  this->m_pText = nullptr;
  (this->m_piActor).m_pPointer = nullptr;
  return;
}

// 0x1ef0f8 CBarFiller::Activate
void CBarFiller::Activate(struct CAutoPtr_ILifeActor_int_ piActor) {
  (this->m_piActor).m_pPointer = piActor.m_pPointer;
  this->Update();
  return;
}

// 0x1ef118 CBarFiller::Deactivate
void CBarFiller::Deactivate() {
  (this->m_piActor).m_pPointer = nullptr;
  return;
}

// 0x1ef120 CBarFiller::SetValue
void CBarFiller::SetValue(int32 iVal) {
  float fVar1;
  
  fVar1 = (float)iVal * 0.01f;
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000 );
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(0.0f < fVar1));
  this->m_fValue = fVar1;
  if (this->m_pGraphic != nullptr) {
    this->m_pGraphic->fW = fVar1 * this->m_fMaxWidth;
  }
  return;
}

// 0x1ef170 CBarFiller::GetValue
float CBarFiller::GetValue() {
  return this->m_fValue;
}

// 0x1ef178 CBarFiller::IsActive
bool CBarFiller::IsActive() {
  ILifeActor *pIVar1;
  bool bVar2;
  EFactoryType hamsterFactoryType2;
  
  if (this->m_pGraphic == nullptr) {
    bVar2 = false;
  }
  else {
    pIVar1 = (this->m_piActor).m_pPointer;
    if (pIVar1 == nullptr) {
      bVar2 = false;
    }
    else {
      hamsterFactoryType2 = (pIVar1)->hamsterFactoryType();
      bVar2 = true;
      if (hamsterFactoryType2 == EFactoryType_LifeActor_Marker) {
        bVar2 = false;
      }
    }
  }
  return bVar2;
}

