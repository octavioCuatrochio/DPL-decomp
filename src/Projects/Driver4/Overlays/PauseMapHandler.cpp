// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Overlays/PauseMapHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/PauseMapHandler.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>

// Inlined ContiguousActionArray ctor: one get_input per action, was_pressed_ = false.
static ContiguousActionArray_EInputAction_Pause_MapOrientation_EInputAction_Movie_Skip_ESingletonType_InputManager_Frontend_ pausemap_make_inputs() {
	ContiguousActionArray_EInputAction_Pause_MapOrientation_EInputAction_Movie_Skip_ESingletonType_InputManager_Frontend_ val;
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend];
	for (int i = 0; i < 15; i++) {
		val.inputs[i].input_ = manager->get_input((EInputAction)(EInputAction_Pause_MapOrientation + i));
		val.inputs[i].was_pressed_ = false;
	}
	return val;
}

// Inlined CNumberSlew::Step
static void pausemap_slew(struct CNumberSlew &slew) {
	if (slew.value < slew.target) {
		slew.value = slew.value + slew.incStep;
		if (slew.target < slew.value)
			slew.value = slew.target;
	} else if (slew.target < slew.value) {
		slew.value = slew.value - slew.decStep;
		if (slew.value < slew.target)
			slew.value = slew.target;
	}
	if (slew.value < slew.minVal)
		slew.value = slew.minVal;
	else if (slew.maxVal < slew.value)
		slew.value = slew.maxVal;
}

// Inlined clamp of an input value into a slew target
static void pausemap_target(struct CNumberSlew &slew, struct Input &input) {
	float v = input.input_.m_pPointer->value_;
	if (v < slew.minVal)
		slew.target = slew.minVal;
	else if (slew.maxVal < v)
		slew.target = slew.maxVal;
	else
		slew.target = v;
}

static bool pausemap_pressed_now(struct Input &input) {
	return input.input_.m_pPointer->IsPressed() && !input.was_pressed_;
}

// 0x1f9410 CPauseMapHandler::CPauseMapHandler
CPauseMapHandler::CPauseMapHandler() : m_test(pausemap_make_inputs()) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int n;
	// PS2 vtable store: no PC equivalent.
	for (int i = 0; i < 9; i++) {
		this->m_buttonVals[i].value = 0.0f;
		this->m_buttonVals[i].target = 0.0f;
		this->m_buttonVals[i].incStep = 0.0f;
		this->m_buttonVals[i].decStep = 0.0f;
		this->m_buttonVals[i].maxVal = 0.0f;
		this->m_buttonVals[i].minVal = 0.0f;
	}
	this->m_oldMapPos.type = EMapItem_Uninitialised;
	this->m_oldMapPos.utfDescription = nullptr;
	this->m_newMapPos.type = EMapItem_Uninitialised;
	this->m_newMapPos.utfDescription = nullptr;
	this->m_sItemOfInterest.type = EMapItem_Uninitialised;
	this->m_sItemOfInterest.utfDescription = nullptr;
	// m_MapMarkerSound* COneTimeSound ctors run as member constructors.
	this->m_piOHMap.m_pPointer = nullptr;
}

// 0x1f9588 CPauseMapHandler::Initialise
void CPauseMapHandler::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct COverheadMap *p;
	// struct COverheadMap *from;
	// struct CPauseMapHandler *pToCopy;
	// struct CPauseMapHandler *from;
	// struct CPauseMapHandler *p;
	// struct IUserCommand *from;
	CGameOverlayManager *overlays = (CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager];
	this->m_piOHMap.m_pPointer = overlays->m_piOHMap.m_pPointer;
	if (this->m_piOHMap.m_pPointer == nullptr)
		return;
	this->m_oldMapPos.type = EMapItem_Camera;
	this->m_oldMapZoom = this->m_piOHMap.m_pPointer->m_zoom;
	this->m_piOHMap.m_pPointer->GetItem(this->m_oldMapPos);
	this->m_newMapZoom = 10.0f;
	this->m_piOHMap.m_pPointer->SetZoomLevel(10.0f);
	this->m_piOHMap.m_pPointer->SetZoomed(true);
	this->m_newMapPos = this->m_oldMapPos;
	int numItems = this->m_piOHMap.m_pPointer->GetNumItems();
	this->m_currentItem = numItems - 1;
	this->m_piOHMap.m_pPointer->GetItem(numItems - 1, this->m_sItemOfInterest);
	this->m_piOHMap.m_pPointer->SetSelectedItem(this->m_currentItem);
	const float step = BITCAST(float, 0x3d23d70au);   // 0.04
	for (int i = 0; i < 9; i++) {
		if (i == 2)
			continue;
		this->m_buttonVals[i].target = 0.0f;
		this->m_buttonVals[i].value = 0.0f;
		this->m_buttonVals[i].incStep = step;
		this->m_buttonVals[i].decStep = step;
		this->m_buttonVals[i].minVal = 0.0f;
		this->m_buttonVals[i].maxVal = 1.0f;
	}
	this->m_bOverlays = overlays->m_bShowOverlays;
	if (this->m_bOverlays)
		((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverlays(false);
	this->m_iEnableCount = 0;
	while (!((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->OverheadMapEnabled()) {
		((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverheadMap(true);
		this->m_iEnableCount = this->m_iEnableCount + 1;
	}
	int mood = 0;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetMoodPrivate((ERendererMood)0x10, &mood);
	((CLifeVisuals *)_7hamster_g_aSingletons[ESingletonType_LifeVisuals])->Enable(false);
	((CInGameSubtitles *)_7hamster_g_aSingletons[ESingletonType_InGameSubtitles])->m_bEnabled = false;
	((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->SetVolume(SoundSource_MASTER, 1.0f);
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	((IInputManager_detail *)_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend])->Reconnect();
}

// 0x1f9800 CPauseMapHandler::Release
void CPauseMapHandler::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPauseMapHandler *pToCopy;
	// struct CPauseMapHandler *from;
	// struct CPauseMapHandler *p;
	// struct IUserCommand *from;
	if (this->m_piOHMap.m_pPointer == nullptr)
		return;
	((IInputManager_detail *)_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend])->Reconnect();
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	this->m_piOHMap.m_pPointer->SetSelectedItem(-1);
	this->m_piOHMap.m_pPointer->AddItem(this->m_oldMapPos);
	this->m_piOHMap.m_pPointer->SetZoomLevel(this->m_oldMapZoom);
	this->m_piOHMap.m_pPointer->SetZoomed(false);
	this->m_piOHMap.m_pPointer = nullptr;
	if (this->m_bOverlays)
		((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverlays(true);
	this->m_iEnableCount = this->m_iEnableCount - 1;
	while (this->m_iEnableCount != -1) {
		((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverheadMap(false);
		this->m_iEnableCount = this->m_iEnableCount - 1;
	}
	((CLifeVisuals *)_7hamster_g_aSingletons[ESingletonType_LifeVisuals])->Enable(true);
	((CInGameSubtitles *)_7hamster_g_aSingletons[ESingletonType_InGameSubtitles])->m_bEnabled = true;
}

// 0x1f9920 CPauseMapHandler::Step
void CPauseMapHandler::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vector;
	// struct MAm4 matrix;
	// float val[4];
	// uint128_t t1;
	// uint128_t t2;
	// MAreal y;
	// int numitems;
	// struct SMapItem item;
	// struct CLifeProgression &life;
	// float metresToEdge;
	// unsigned int n;
	// Hand-written from the asm (0x1f9920).
	COverheadMap *map = this->m_piOHMap.m_pPointer;
	if (map == nullptr)
		return;
	this->m_newMapZoom = map->m_zoom;
	float vector[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	map->GetItem(this->m_newMapPos);
	pausemap_target(this->m_buttonVals[0], this->m_test.inputs[1]);
	pausemap_target(this->m_buttonVals[1], this->m_test.inputs[2]);
	pausemap_target(this->m_buttonVals[3], this->m_test.inputs[7]);
	pausemap_target(this->m_buttonVals[4], this->m_test.inputs[8]);
	pausemap_target(this->m_buttonVals[5], this->m_test.inputs[3]);
	pausemap_target(this->m_buttonVals[6], this->m_test.inputs[4]);
	pausemap_target(this->m_buttonVals[7], this->m_test.inputs[5]);
	pausemap_target(this->m_buttonVals[8], this->m_test.inputs[6]);
	const float threshold = BITCAST(float, 0x3c23d70au);   // 0.01
	const float zoomStep = BITCAST(float, 0x3e4ccccdu);    // 0.2
	float v = this->m_buttonVals[0].value;
	if (threshold <= v)
		this->m_newMapZoom = this->m_newMapZoom + v * (v * zoomStep);
	v = this->m_buttonVals[1].value;
	if (threshold <= v)
		this->m_newMapZoom = this->m_newMapZoom - v * (v * zoomStep);
	float zoom = this->m_newMapZoom;
	zoom = zoom > 1.0f ? zoom : 1.0f;     // max.s
	zoom = zoom < 35.0f ? zoom : 35.0f;   // min.s
	this->m_newMapZoom = zoom;
	const float rotStep = BITCAST(float, 0x3c8efa36u);   // pi/180
	const float twoPi = BITCAST(float, 0x40c90fdbu);
	if (this->m_test.inputs[0].input_.m_pPointer->IsPressed()) {
		this->m_sItemOfInterest = this->m_oldMapPos;
		this->m_newMapPos = this->m_oldMapPos;
	} else {
		v = this->m_buttonVals[3].value;
		if (threshold <= v) {
			float o = this->m_newMapPos.orientation + (v * v) * rotStep;
			this->m_newMapPos.orientation = o;
			if (twoPi < o)
				this->m_newMapPos.orientation = o - twoPi;
		}
		v = this->m_buttonVals[4].value;
		if (threshold <= v) {
			float o = this->m_newMapPos.orientation - (v * v) * rotStep;
			this->m_newMapPos.orientation = o;
			if (o < 0.0f)
				this->m_newMapPos.orientation = o + twoPi;
		}
	}
	if (pausemap_pressed_now(this->m_test.inputs[13])) {
		int before = this->m_piOHMap.m_pPointer->GetNumItems();
		this->m_piOHMap.m_pPointer->SetMapMarker(this->m_newMapPos.position);
		if (before < this->m_piOHMap.m_pPointer->GetNumItems()) {
			int last = this->m_piOHMap.m_pPointer->GetNumItems() - 1;
			this->m_currentItem = last;
			this->m_piOHMap.m_pPointer->SetSelectedItem(last);
			this->m_MapMarkerSoundOn.Trigger(0, 1, 1.0f, 1.0f);
		} else if (this->m_piOHMap.m_pPointer->GetNumItems() < before) {
			this->m_MapMarkerSoundOff.Trigger(0, 2, 1.0f, 1.0f);
		} else {
			this->m_MapMarkerSoundMove.Trigger(0, 1, 1.0f, 1.0f);
		}
	}
	if (pausemap_pressed_now(this->m_test.inputs[14])) {
		struct SMapItem item;
		item.type = EMapItem_Camera;
		item.utfDescription = nullptr;
		this->m_piOHMap.m_pPointer->GetItem(item);
		((ITeleport *)_7hamster_g_aSingletons[0x96])->RequestTeleport(item.position, 0.0f, true);
		((IStateHandler *)_7hamster_g_aSingletons[0x91])->SetNextState(EStateType_Teleport);
	} else if (pausemap_pressed_now(this->m_test.inputs[9])) {
		this->FindNextItem();
		this->m_newMapPos.position = this->m_sItemOfInterest.position;
	} else if (pausemap_pressed_now(this->m_test.inputs[10])) {
		this->FindPrevItem();
		this->m_newMapPos.position = this->m_sItemOfInterest.position;
	} else if (pausemap_pressed_now(this->m_test.inputs[11])) {
		this->m_piOHMap.m_pPointer->GetItem(this->m_currentItem, this->m_sItemOfInterest);
		this->m_newMapPos.position = this->m_sItemOfInterest.position;
	} else if (pausemap_pressed_now(this->m_test.inputs[12])) {
		CLifeProgression &progression = GetLifeProgression();
		int type = (int)this->m_sItemOfInterest.type;
		if (0 < type) {
			if (type < 3) {
				if (progression.HaveActiveMissionPreview())
					progression.PlayActiveMissionPreview();
			} else if (type == EMapItem_PlotMission) {
				if (progression.HaveMissionPreview((EMS_MissionID)this->m_sItemOfInterest.subItem.mission.missionID))
					progression.PlayMissionPreview((EMS_MissionID)this->m_sItemOfInterest.subItem.mission.missionID, false);
			}
		}
	} else {
		float sn = maSin(BITCAST(float, 0x3ec90fdbu));   // pi/8
		float cs = maCos(BITCAST(float, 0x3ec90fdbu));
		float speed = ((sn / cs) * this->m_newMapZoom) * 500.0f;
		float b5 = this->m_buttonVals[5].value, b6 = this->m_buttonVals[6].value;
		float b7 = this->m_buttonVals[7].value, b8 = this->m_buttonVals[8].value;
		if (threshold <= b5) {
			float d = (speed * (b5 * b5)) * threshold;
			vector[0] = vector[0] - d; vector[1] = vector[1] - 0.0f; vector[2] = vector[2] - 0.0f; vector[3] = vector[3] - 0.0f;
		}
		if (threshold <= b6) {
			float d = (speed * (b6 * b6)) * threshold;
			vector[0] = vector[0] + d; vector[1] = vector[1] + 0.0f; vector[2] = vector[2] + 0.0f; vector[3] = vector[3] + 0.0f;
		}
		if (threshold <= b7) {
			float d = (speed * (b7 * b7)) * threshold;
			vector[0] = vector[0] - 0.0f; vector[1] = vector[1] - 0.0f; vector[2] = vector[2] - d; vector[3] = vector[3] - 0.0f;
		}
		if (threshold <= b8) {
			float d = (speed * (b8 * b8)) * threshold;
			vector[0] = vector[0] + 0.0f; vector[1] = vector[1] + 0.0f; vector[2] = vector[2] + d; vector[3] = vector[3] + 0.0f;
		}
		struct MAm4 matrix;
		AP_SET4(matrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(matrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(matrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(matrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		matrix.setYRotation(this->m_newMapPos.orientation);
		const float *c0 = AP_F4(matrix.m_Matrix.col[0]), *c1 = AP_F4(matrix.m_Matrix.col[1]);
		const float *c2 = AP_F4(matrix.m_Matrix.col[2]), *c3 = AP_F4(matrix.m_Matrix.col[3]);
		float *pos = AP_F4(this->m_newMapPos.position.m_Vector);
		float delta[4];
		for (int l = 0; l < 4; l++)
			delta[l] = ((c0[l] * vector[0] + c1[l] * vector[1]) + c2[l] * vector[2]) + c3[l] * vector[3];
		for (int l = 0; l < 4; l++)
			pos[l] = pos[l] - delta[l];
	}
	this->m_piOHMap.m_pPointer->SetZoomLevel(this->m_newMapZoom);
	this->m_piOHMap.m_pPointer->AddItem(this->m_newMapPos);
	this->m_piOHMap.m_pPointer->GetItem(this->m_newMapPos);
	this->FindItemOfInterest(this->m_newMapPos.position, this->m_sItemOfInterest);
	pausemap_slew(this->m_buttonVals[0]);
	pausemap_slew(this->m_buttonVals[1]);
	pausemap_slew(this->m_buttonVals[3]);
	pausemap_slew(this->m_buttonVals[4]);
	pausemap_slew(this->m_buttonVals[5]);
	pausemap_slew(this->m_buttonVals[6]);
	pausemap_slew(this->m_buttonVals[7]);
	pausemap_slew(this->m_buttonVals[8]);
	for (int i = 0; i < 15; i++)
		this->m_test.inputs[i].was_pressed_ = this->m_test.inputs[i].input_.m_pPointer->IsPressed();
	((CReverbSoundManager *)_7hamster_g_aSingletons[ESingletonType_ReverbSoundManager])->PausedStep();
}

// 0x1fa630 CPauseMapHandler::FindItemOfInterest
void CPauseMapHandler::FindItemOfInterest(MAv4ref pos, struct SMapItem &interest) {
	// locals in the PS2 build (incl. inlined callees):
	// float radius;
	// struct MAv4 dist;
	// MAreal result;
	// int i;
	// struct SMapItem item;
	// Hand-written from the asm (0x1fa630).
	float range = 10.0f;
	if (7.0f < this->m_newMapZoom)
		range = (this->m_newMapZoom - 7.0f) * 5.0f + 10.0f;
	const float *p = AP_F4(pos.m_Vector);
	if (interest.type != EMapItem_Camera) {
		const float *ip = AP_F4(interest.position.m_Vector);
		float dx = ip[0] - p[0], dz = ip[2] - p[2], dw = ip[3] - p[3];
		if (sqrtf(((dx * dx + 0.0f) + dz * dz) + dw * dw) < range)
			return;
	}
	for (int index = 0; index < this->m_piOHMap.m_pPointer->GetNumItems(); index++) {
		struct SMapItem item;
		item.type = EMapItem_Uninitialised;
		item.utfDescription = nullptr;
		this->m_piOHMap.m_pPointer->GetItem(index, item);
		const float *ip = AP_F4(item.position.m_Vector);
		float dx = ip[0] - p[0], dz = ip[2] - p[2], dw = ip[3] - p[3];
		if (!(sqrtf(((dx * dx + 0.0f) + dz * dz) + dw * dw) < range))
			continue;
		if ((unsigned int)((int)item.type - EMapItem_CopCar) < 2u)
			continue;
		if (item.type == EMapItem_Network_Portal)
			continue;
		interest = item;
		this->m_piOHMap.m_pPointer->SetSelectedItem(index);
		return;
	}
	interest.type = EMapItem_Camera;
	interest.position = pos;
	interest.utfDescription = nullptr;
	this->m_piOHMap.m_pPointer->SetSelectedItem(-1);
}

// 0x1fa7f0 CPauseMapHandler::ProcessCommand
void CPauseMapHandler::ProcessCommand(char *unused0, char *szCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *pDesc;
	// bool bHavePreview;
	// Hand-written from the asm (0x1fa7f0): the PS2 compares the FIRST string argument.
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	if (strcmp(unused0, "pm_txt_overlay") == 0) {
		UTF16 *text;
		int type = (int)this->m_sItemOfInterest.type;
		if (type < 3 && 0 < type)
			text = GetLifeProgression().GetActiveMissionDescription();
		else
			text = this->m_sItemOfInterest.utfDescription;
		if (text == nullptr)
			link->SetText((UTF16 *)u"");   // PS2: "" at 0x43cfc0, followed by 0: an empty UTF16 string (a 1-byte "" read the next PC byte)
		else
			link->SetText(text);
		return;
	}
	if (strcmp(unused0, "stat_preview") != 0)
		return;
	bool bPreview = false;
	switch ((int)this->m_sItemOfInterest.type) {
	case EMapItem_Camera:
	case EMapItem_Player:
	case EMapItem_CopCar:
	case EMapItem_GoonCar:
	case EMapItem_Network_Portal:
		bPreview = GetLifeProgression().HaveActiveMissionPreview();
		break;
	case EMapItem_PlotMission:
		bPreview = GetLifeProgression().HaveMissionPreview((EMS_MissionID)this->m_sItemOfInterest.subItem.mission.missionID);
		break;
	default:
		break;
	}
	link->SetState((EMenuState)(bPreview ? 0 : 2));
}

// 0x1fa948 CPauseMapHandler::~CPauseMapHandler
CPauseMapHandler::~CPauseMapHandler() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CPauseMapHandler *pToCopy;
	// struct CPauseMapHandler *from;
	// struct CPauseMapHandler *p;
	// struct IUserCommand *from;
	// int __in_chrg;
	// PS2 vtable store: no PC equivalent.
	if (this->m_piOHMap.m_pPointer != nullptr)
		((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	// m_MapMarkerSoundMove/Off/On destructors run as member destructors (same order).
}

// 0x1fa9e8 CPauseMapHandler::FindNextItem
void CPauseMapHandler::FindNextItem() {
  COverheadMap *this_00;
  bool bVar1;
  int iVar2;
  EMapItem EVar3;
  
  this_00 = (this->m_piOHMap).m_pPointer;
  iVar2 = this->m_currentItem + 1;
  this->m_currentItem = iVar2;
  bVar1 = ((COverheadMap *)(this_00))->COverheadMap::GetItem(iVar2, this->m_sItemOfInterest);
  if (bVar1) {
    EVar3 = (this->m_sItemOfInterest).type;
  }
  else {
    this->m_currentItem = 0;
    ((COverheadMap *)((this->m_piOHMap).m_pPointer))->COverheadMap::GetItem(0, this->m_sItemOfInterest);
    EVar3 = (this->m_sItemOfInterest).type;
  }
  if (((unsigned int)((int)EVar3 - EMapItem_CopCar) < 2u) || (EVar3 == EMapItem_Network_Portal)) {
    this->FindNextItem();
    iVar2 = this->m_currentItem;
  }
  else {
    iVar2 = this->m_currentItem;
  }
  ((COverheadMap *)((this->m_piOHMap).m_pPointer))->COverheadMap::SetSelectedItem(iVar2);
  return;
}

// 0x1faa80 CPauseMapHandler::FindPrevItem
void CPauseMapHandler::FindPrevItem() {
  COverheadMap *pCVar1;
  bool bVar2;
  int iVar3;
  EMapItem EVar4;
  
  pCVar1 = (this->m_piOHMap).m_pPointer;
  iVar3 = this->m_currentItem + -1;
  this->m_currentItem = iVar3;
  bVar2 = ((COverheadMap *)(pCVar1))->COverheadMap::GetItem(iVar3, this->m_sItemOfInterest);
  if (bVar2) {
    EVar4 = (this->m_sItemOfInterest).type;
  }
  else {
    iVar3 = ((COverheadMap *)((this->m_piOHMap).m_pPointer))->COverheadMap::GetNumItems();
    pCVar1 = (this->m_piOHMap).m_pPointer;
    this->m_currentItem = iVar3 + -1;
    ((COverheadMap *)(pCVar1))->COverheadMap::GetItem(iVar3 + -1, this->m_sItemOfInterest);
    EVar4 = (this->m_sItemOfInterest).type;
  }
  if (((unsigned int)((int)EVar4 - EMapItem_CopCar) < 2u) || (EVar4 == EMapItem_Network_Portal)) {
    this->FindPrevItem();
    iVar3 = this->m_currentItem;
  }
  else {
    iVar3 = this->m_currentItem;
  }
  ((COverheadMap *)((this->m_piOHMap).m_pPointer))->COverheadMap::SetSelectedItem(iVar3);
  return;
}

