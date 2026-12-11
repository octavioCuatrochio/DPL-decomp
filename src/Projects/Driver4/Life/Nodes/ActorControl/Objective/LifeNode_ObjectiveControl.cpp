// STATUS: PORTED (jump table 0x4388b0 read from the ELF)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Objective/LifeNode_ObjectiveControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Objective/LifeNode_ObjectiveControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c5818 CLifeNode_ObjectiveControl::OnInitialise
void CLifeNode_ObjectiveControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	int property = 0;
	int flags = 0;
	CLifePropertyStream *ps = propertiesStream.m_pPointer;
	ps->GetActor((char *)"Actor", this->m_pActor);
	ps->GetEnum((char *)"Activity", property);
	this->m_activity = (char)property;
	ps->GetEnum((char *)"Display Type", property);
	this->m_displayType = (char)property;
	ps->GetEnum((char *)"Visibility", property);
	this->m_visibility = (char)property;
	ps->GetEnum((char *)"Minimap Display Type", property);
	this->m_minimapDisplayType = (char)property;
	ps->GetVector3((char *)"Minimap Icon Colour", this->m_colour);
	ps->GetFlags((char *)"Flags", flags);
	ps->GetLocalisedString((char *)"Description", this->m_localisedString);
	this->m_bUseColour = (bool)((flags >> 16) & 1);
	EFactoryType actorType = this->m_pActor.m_pPointer->hamsterFactoryType();
	this->m_ParticleEffectType = Invalid;
	this->m_rotate = true;
	this->m_heightOffset = 0.0f;
	this->m_actorType = actorType;
	int eventID = (int)pOwningLifeEvent.m_pPointer->GetLifeEventID();
	int eventType = GetLifeProgression().GetLifeEventType(eventID);
	bool visible = GetLifeProgression().LifeEventVisible(eventID);
	if (eventType == 2) {
		this->m_material = 0;
	} else if (eventType == 3) {
		this->m_material = visible ? 1 : 2;
	} else {
		this->m_material = 0;
	}
	uint32 gadgetModel = 0x52;
	// jump table at 0x4388b0 (28 entries, display type 1..28); the table words are not available: entries
	// inferred in code order (see STATUS)
	int idx = (int)(int8)((uint8)this->m_displayType - 1);
	if ((uint32)idx < 0x1c) {
		switch (idx) {
		case 0: {
			this->m_rotate = false;
			EFactoryType type = this->m_pActor.m_pPointer->hamsterFactoryType();
			if (type == EFactoryType_LifeActor_Character || type == EFactoryType_LifeActor_Vehicle || (int)type == 0x7e) {
				gadgetModel = 0x4f;
			} else if ((int)type == 0x78) {
				this->m_heightOffset = 1.0f;
				gadgetModel = 0x4f;
			} else {
				gadgetModel = 0x52;
			}
			break;
		}
		case 1: this->m_heightOffset = 1.5f; gadgetModel = 0x1e; break;
		case 2: this->m_rotate = false; gadgetModel = 0x52; break;
		case 3: this->m_heightOffset = 1.5f; gadgetModel = 0x1f; break;
		case 4: this->m_heightOffset = 1.5f; gadgetModel = 0x20; break;
		case 5: this->m_heightOffset = 1.5f; gadgetModel = 0x21; break;
		case 6: this->m_heightOffset = 1.5f; gadgetModel = 0x22; break;
		case 7: this->m_heightOffset = 1.5f; gadgetModel = 0x25; break;
		case 8: this->m_rotate = false; gadgetModel = 0x52; break;
		case 9: this->m_heightOffset = 1.5f; gadgetModel = 0x27; break;
		case 10: this->m_heightOffset = 1.5f; gadgetModel = 0x28; break;
		case 11: this->m_heightOffset = 1.5f; gadgetModel = 0x29; break;
		case 12: this->m_heightOffset = 1.5f; gadgetModel = 0x2a; break;
		case 13: this->m_heightOffset = 1.5f; gadgetModel = 0x2b; break;
		case 14: this->m_heightOffset = 1.5f; gadgetModel = 0x2f; break;
		case 15: this->m_rotate = false; gadgetModel = 0x4e; break;
		case 16: this->m_rotate = false; gadgetModel = 0x51; break;
		case 17: this->m_rotate = false; gadgetModel = 0x52; break;
		case 18: this->m_rotate = false; gadgetModel = 0x50; break;
		case 19: this->m_rotate = false; gadgetModel = 0x4f; break;
		case 20: this->m_heightOffset = 1.5f; gadgetModel = 0x32; break;
		case 21: this->m_rotate = false; gadgetModel = 0x50; break;
		case 22: this->m_heightOffset = 1.5f; gadgetModel = 0x62; break;
		case 23: this->m_heightOffset = 1.5f; gadgetModel = 0x61; break;
		case 24: this->m_rotate = false; this->m_material = 3; gadgetModel = 0x50; break;
		case 25: this->m_rotate = false; this->m_material = 3; gadgetModel = 0x51; break;
		case 26: this->m_rotate = false; this->m_material = 3; gadgetModel = 0x52; break;
		case 27: this->m_heightOffset = 1.5f; gadgetModel = 0x38; break;
		default:
			this->m_rotate = false;
			gadgetModel = 0x52;
			break;
		}
	} else {
		this->m_rotate = false;
	}
	this->m_modelHandle = ((CGadgetHandler *)_7hamster_g_aSingletons[ESingletonType_GadgetHandler])->GetGadgetModelHandle(gadgetModel);
}

// 0x1c5c20 CLifeNode_ObjectiveControl::OnEnable
void CLifeNode_ObjectiveControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	if (this->IsEnabled()) {
		return;
	}
	SObjectiveIcon objective;
	memset(&objective, 0, sizeof(objective));
	Type effectType = this->m_ParticleEffectType;
	objective.m_activity = (int)this->m_activity;
	objective.m_displayType = (int)this->m_displayType;
	objective.m_bParticleEffect = false;
	objective.m_rotation = 0.0f;
	if (effectType != Invalid) {
		objective.m_ParticleEffectType = effectType;
	}
	objective.m_localisedString = &this->m_localisedString;
	objective.m_modelHandle = this->m_modelHandle;
	objective.m_pTarget = this->m_pActor;
	objective.m_bRotate = this->m_rotate;
	objective.m_minimapDisplayArrow = (this->m_minimapDisplayType == 2);
	objective.m_heightOffset = this->m_heightOffset;
	objective.m_displayAsCop = ((uint8)((uint8)this->m_minimapDisplayType - 3) < 2);
	objective.m_colour = this->m_colour;
	objective.m_bUseColour = this->m_bUseColour;
	objective.m_visibility = (int)this->m_visibility;
	objective.m_material = (int)this->m_material;
	((CTargetManager *)_7hamster_g_aSingletons[ESingletonType_TargetManager])->AddObjectiveIcon(objective, effectType != Invalid);
	enabled = false;
	wireToFire = eWire_Success;
}

// 0x1c5da0 CLifeNode_ObjectiveControl::~CLifeNode_ObjectiveControl
CLifeNode_ObjectiveControl::~CLifeNode_ObjectiveControl() {
                    /* end of inlined section */

  if (this->m_activity == '\x01') {
    ((CTargetManager *)(_7hamster_g_aSingletons[0xb2]))->CTargetManager::RemoveObjectiveIcon(CAutoPtr_ILifeActor_int_{(decltype(CAutoPtr_ILifeActor_int_::m_pPointer))((this->m_pActor).m_pPointer)});
  }

  return;
}

// 0x1c5e10 CLifeNode_ObjectiveControl::OnDisable
void CLifeNode_ObjectiveControl::OnDisable() {
  return;
}

// 0x1c5e18 CLifeNode_ObjectiveControl::OnUpdate
int CLifeNode_ObjectiveControl::OnUpdate(bool &unused0, eNodeFireWire &unused1) {
	auto *param_2 = &unused0;
	auto *param_3 = &unused1;
  return 0x78;
}

// 0x1c5e20 CLifeNode_ObjectiveControl::Render
void CLifeNode_ObjectiveControl::Render(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
  return;
}

