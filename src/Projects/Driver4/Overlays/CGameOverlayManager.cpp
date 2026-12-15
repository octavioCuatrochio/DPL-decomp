// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Overlays/CGameOverlayManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/CGameOverlayManager.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>

// 0x1f18f8 CGameOverlayManager::Activate
void CGameOverlayManager::Activate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pOvl;
	// struct CGameOverlayManager *pToCopy;
	// struct CGameOverlayManager *from;
	// struct CGameOverlayManager *p;
	// struct IDrawToViewport *from;
	// creator_function_return_type p;
  CGameOverlay *this_00;
  SGameOverlaySpec *pOvl;
  long lVar2;
  int *piVar3;
  int *piVar4;
  SHit *pSVar5;
  COverlays *pcOverlays;
  float fVar6;
  
  (this->m_viewportInfo).x = 0.0f;
  lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[8]))->GetDisplayAspect();
  fVar6 = 0.125f;
  if (lVar2 == 2) {
    fVar6 = 0.0f;
  }
  (this->m_viewportInfo).y = fVar6;
  (this->m_viewportInfo).w = 1.0f;
  lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[8]))->GetDisplayAspect();
  fVar6 = 0.75f;
  if (lVar2 == 2) {
    fVar6 = 1.0f;
  }
  (this->m_viewportInfo).h = fVar6;
  pcOverlays = &this->m_overlays;
  (this->m_viewportInfo).aspectRatio = 1.7777778f;
  ((CGenericViewport *)(_7hamster_g_aSingletons[0x7f]))->RegisterViewport(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(this)});
  this_00 = (CGameOverlay *)(hamster__CreateObject(EFactoryType_GameOverlay));
  hamster__GetFactoryName(EFactoryType_GameOverlay);
  (this->m_piGameOverlay).m_pPointer = this_00;
  ((CGameOverlay *)(this_00))->CGameOverlay::Initialise(pcOverlays);
  this->CreateOverheadMap();
  pOvl = ((COverlays *)(pcOverlays))->COverlays::GetOverlay(0x3c, 1);
  if (pOvl == (SGameOverlaySpec *)0x0) {
    this->m_hitLR = 0;
  }
  else {
    this->m_hitLR = (uint)*(ushort *)(pOvl->buffer + 0x38);
    pOvl->enabled = '\0';
  }
  pOvl = ((COverlays *)(pcOverlays))->COverlays::GetOverlay(0x3d, 1);
  if (pOvl == (SGameOverlaySpec *)0x0) {
    this->m_hitTB = 0;
  }
  else {
    this->m_hitTB = (uint)*(ushort *)(pOvl->buffer + 0x38);
    pOvl->enabled = '\0';
  }
  piVar3 = &this->m_hits[0].time;
  pSVar5 = this->m_hits;
  piVar4 = piVar3;
  do {
    pSVar5->bActive = false;
    piVar3 = piVar3 + 2;
    *piVar4 = 0;
    pSVar5 = pSVar5 + 1;
    piVar4 = piVar4 + 2;
  } while ((uintptr_t)(piVar3) < (uintptr_t)(&this->m_hitTB));
  this->m_bCrosshairEnabled = true;
  return;
}

// 0x1f1a90 CGameOverlayManager::Deactivate
void CGameOverlayManager::Deactivate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// struct CGameOverlayManager *pToCopy;
	// struct CGameOverlayManager *from;
	// struct CGameOverlayManager *p;
	// struct IDrawToViewport *from;
  CGameOverlay *this_00;
  void_hamster__SHamsterDelete d;
  
  this_00 = (this->m_piGameOverlay).m_pPointer;
  if (this_00 != (CGameOverlay *)0x0) {
    ((CGameOverlay *)(this_00))->CGameOverlay::Release();
    d = void_hamster__SHamsterDelete();
    (&d)->operator()((this->m_piGameOverlay).m_pPointer);
    (this->m_piGameOverlay).m_pPointer = (CGameOverlay *)0x0;
  }
  this->DeleteOverheadMap();
  ((CGenericViewport *)(_7hamster_g_aSingletons[0x7f]))->UnregisterViewport(CAutoPtr_IDrawToViewport_int_{(decltype(CAutoPtr_IDrawToViewport_int_::m_pPointer))(this)});
  this->m_bCrosshairEnabled = false;
  return;
}

// 0x1f1b08 CGameOverlayManager::Draw
void CGameOverlayManager::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// int side;
	// float alpha;
  char cVar1;
  CGameOverlay *this_00;
  int iVar2;
  float alpha;
  int32 iVar4;
  SHit *pSVar5;
  int *piVar6;
  int side;
  float fAlpha;
  
  if (((*(char *)&((CLoadingScreen *)(_7hamster_g_aSingletons[0x9f]))->m_bActive) == '\0') && (iVar4 = ((CDebugOptions *)(_7hamster_g_aSingletons[0xc0]))->CDebugOptions::GetNamedOptionValueI32((char *)"Display HUD and Map"), iVar4 != 0))
  {
    this_00 = (this->m_piGameOverlay).m_pPointer;
    if (this_00 == (CGameOverlay *)0x0) {
      cVar1 = this->m_bShowOverlays;
    }
    else {
      ((CGameOverlay *)(this_00))->CGameOverlay::UpdateDraw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport.m_pPointer)}, this->m_bOnPauseMap);
      cVar1 = this->m_bShowOverlays;
    }
    if (cVar1 != '\0') {
      alpha = 0.016666668f;
      ((COverlays *)(&this->m_overlays))->COverlays::Draw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport.m_pPointer)});
      side = 0;
      piVar6 = &this->m_hits[0].time;
      pSVar5 = this->m_hits;
      do {
        iVar2 = *piVar6;
        if (iVar2 != 0) {
          if (iVar2 == 0x3c) {
            fAlpha = 1.0f;
          }
          else {
            fAlpha = 1.0f - SQRT(1.0f - (float)iVar2 * alpha);
          }
          this->DrawHitGraphic(piViewport, side, fAlpha);
          pSVar5->bActive = true;
        }
        side = side + 1;
        pSVar5 = pSVar5 + 1;
        piVar6 = piVar6 + 2;
      } while (side < 4);
    }
  }
  return;
}

// 0x1f1c58 CGameOverlayManager::DrawCrosshair
void CGameOverlayManager::DrawCrosshair(struct CAutoPtr_IViewport_int_ piViewport, struct STargetInfo &target, struct MAv4 *colour, bool hardcoded) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bCameraHasCrosshair;
	// struct SGameOverlaySpec *pOvl;
	// struct MAm4 camera;
	// struct MAv4 pos;
	// float x;
	// float y;
	// uint128_t t1;
	// uint128_t t2;
	// float result;
	// int128_t vec1;
	if (!m_bShowOverlays || !m_bCrosshairEnabled) {
		m_bLastCrosshairEnabled = false;
		return;
	}
	if (((CDebugOptions *)_7hamster_g_aSingletons[ESingletonType_DebugOptions])->GetNamedOptionValueI32((char *)"Display HUD and Map") == 0) return;
	SGameOverlaySpec *spec = m_overlays.GetOverlay(0x3e, 1);
	if (spec == nullptr) return;
	CPS2Viewport *viewport = (CPS2Viewport *)piViewport.m_pPointer;
	float fwd[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	float cam[16];
	memcpy(cam, &viewport->GetCameraToWorldTransform(), 64);
	const float *c0 = &cam[0], *c1 = &cam[4], *c2 = &cam[8], *c3 = &cam[12];
	float camFwd[4];
	// VU0: vmulax / vmadday / vmaddaz / vmaddw
	for (int i = 0; i < 4; i++) {
		float acc = vu0_mul(c0[i], fwd[0]);
		acc = vu0_add(acc, vu0_mul(c1[i], fwd[1]));
		acc = vu0_add(acc, vu0_mul(c2[i], fwd[2]));
		camFwd[i] = vu0_add(acc, vu0_mul(c3[i], fwd[3]));
	}
	float tp[4];
	memcpy(tp, &target.m_v4Position, 16);
	float d[4];
	for (int i = 0; i < 4; i++) d[i] = vu0_sub(tp[i], c3[i]);
	float lenSq = vu0_add(vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2])), vu0_mul(d[3], d[3]));
	// VU0 vrsqrt Q = 1 / sqrt(x)
	float q = lenSq == 0.0f ? 3.4028235e38f : vu0_rsqrt(1.0f, lenSq);
	for (int i = 0; i < 4; i++) d[i] = vu0_mul(d[i], q);
	float dot = vu0_add(vu0_add(vu0_add(vu0_mul(d[0], camFwd[0]), vu0_mul(d[1], camFwd[1])), vu0_mul(d[2], camFwd[2])), vu0_mul(d[3], camFwd[3]));
	float fovLimit = viewport->GetFOV() * 0.55f;
	float negCos = -vu0_cos(fovLimit);
	if (negCos < dot) {
		m_bLastCrosshairEnabled = false;
		return;
	}
	float halfFov = viewport->GetFOV() * 0.5f;
	float sinHalf = maSin(halfFov);
	float tanHalf = sinHalf / maCos(halfFov);
	MAm4 camera;
	memcpy(&camera, &viewport->GetCameraToWorldTransform(), 64);
	camera.invertRotateTranslate(camera);
	float ic[16];
	memcpy(ic, &camera, 64);
	float p[4];
	for (int i = 0; i < 4; i++) {
		float acc = vu0_mul(ic[i], tp[0]);
		acc = vu0_add(acc, vu0_mul(ic[4 + i], tp[1]));
		acc = vu0_add(acc, vu0_mul(ic[8 + i], tp[2]));
		p[i] = vu0_add(acc, vu0_mul(ic[12 + i], tp[3]));
	}
	float screenX = (-p[0] / p[2]) / tanHalf;
	float aspect = viewport->GetAspectRatio();
	float screenY = ((p[1] / p[2]) / tanHalf) * aspect;
	if (hardcoded) {
		m_bLastCrosshairEnabled = false;
	} else if (!m_bLastCrosshairEnabled) {
		m_fLastCrosshairX = screenX;
		m_bLastCrosshairEnabled = true;
		m_fLastCrosshairY = screenY;
	} else {
		screenX = m_fLastCrosshairX + (screenX - m_fLastCrosshairX);
		screenY = m_fLastCrosshairY + (screenY - m_fLastCrosshairY);
		m_fLastCrosshairX = screenX;
		m_fLastCrosshairY = screenY;
	}
	float specW = *(float *)(spec->buffer + 0x30);
	float specH = *(float *)(spec->buffer + 0x34);
	DrawGraphic(piViewport, (screenX * 0.5f + 0.5f) - specW * 0.5f * 0.0015625f, (screenY * 0.5f + 0.5f) - specH * 0.5f * 0.0020833334f, *spec, colour);
}

// 0x1f1f80 CGameOverlayManager::DrawHitGraphic
void CGameOverlayManager::DrawHitGraphic(struct CAutoPtr_IViewport_int_ piViewport, int side, float fAlpha) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance si;
	// struct Sprite spr;
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int id;
  uint id;
  SSpriteInstance si;
  Sprite spr;
  
  if (this->m_bShowOverlays == false) {
    return;
  }
  si.materialID.handle_m = 0xcccccccc;
  si.whichSubstance = 0;
  si.sprites = &spr;
  AP_SET3(spr.colour.m_Vector, 1.0f, 1.0f, 1.0f);
  si.numSprites = 1;
  if (side == 1) {
    id = this->m_hitTB;
    spr.sizeY = 0.25f;
    spr.sizeX = 1.0f;
  }
  else {
    if (1 < side) {
      if (side == 2) {
        si.materialID.handle_m = this->m_hitLR | 0x3c0000;
        spr.positionX = 0.8f;
        spr.sizeX = 0.2f;
        spr.bottomRightV = 1.0f;
        spr.positionY = 0.0f;
        spr.sizeY = 1.0f;
        spr.topLeftU = 1.0f;
        spr.topLeftV = 0.0f;
        spr.bottomRightU = 0.0f;
      }
      else if (side == 3) {
        si.materialID.handle_m = this->m_hitTB | 0x3c0000;
        spr.positionY = 0.75f;
        spr.sizeY = 0.25f;
        spr.bottomRightU = 1.0f;
        spr.positionX = 0.0f;
        spr.sizeX = 1.0f;
        spr.topLeftU = 0.0f;
        spr.topLeftV = 1.0f;
        spr.bottomRightV = 0.0f;
      }
      goto LAB_001f2110;
    }
    if (side != 0) goto LAB_001f2110;
    id = this->m_hitLR;
    spr.sizeX = 0.2f;
    spr.sizeY = 1.0f;
  }
  si.materialID.handle_m = id | 0x3c0000;
  spr.bottomRightV = 1.0f;
  spr.positionY = 0.0f;
  spr.positionX = 0.0f;
  spr.topLeftU = 0.0f;
  spr.topLeftV = 0.0f;
  spr.bottomRightU = 1.0f;
LAB_001f2110:
  AP_F4(spr.colour.m_Vector)[3] = fAlpha;
  ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&si);
  return;
}

// 0x1f2250 CGameOverlayManager::~CGameOverlayManager
CGameOverlayManager::~CGameOverlayManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;


  return;
}

// 0x1f22c0 CGameOverlayManager::Initialise
bool CGameOverlayManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// char hudname[128];
  char *hUDFilename;
  char hudname [128];
  
  (this->m_piGameOverlay).m_pPointer = nullptr;
  (this->m_piOHMap).m_pPointer = nullptr;
  this->m_iEnableCount = 0;
  hUDFilename = ((CLevelList *)(&gs_LevelList))->GetHUDFilename();
  sprintf(hudname,(char *)"%s.BIN",hUDFilename);
  ((COverlays *)(&this->m_overlays))->Initialise(hudname);
  this->m_bOnPauseMap = false;
  this->m_bPauseMapInputEnabled = true;
  this->m_bShowOverlays = false;
  this->m_bCrosshairEnabled = false;
  this->m_bLastCrosshairEnabled = false;
  this->m_bInitialised = true;
  return true;
}

// 0x1f2348 CGameOverlayManager::Release
void CGameOverlayManager::Release() {
  this->Deactivate();
  ((COverlays *)(&this->m_overlays))->Release();
  this->m_bInitialised = false;
  return;
}

// 0x1f2378 CGameOverlayManager::Reset
void CGameOverlayManager::Reset() {
  CGameOverlay *this_00;
  int *piVar1;
  COverheadMap *this_01;
  int *piVar2;
  SHit *pSVar3;
  
  this_00 = (this->m_piGameOverlay).m_pPointer;
  if (this_00 == nullptr) {
    this_01 = (this->m_piOHMap).m_pPointer;
  }
  else {
    this_00->Reset();
    this_01 = (this->m_piOHMap).m_pPointer;
  }
  if (this_01 != nullptr) {
    this_01->Reset();
  }
  piVar1 = &this->m_hits[0].time;
  this->m_bCrosshairEnabled = true;
  pSVar3 = this->m_hits;
  this->m_iEnableCount = 0;
  this->m_bShowOverlays = false;
  this->m_bLastCrosshairEnabled = false;
  piVar2 = piVar1;
  do {
    pSVar3->bActive = false;
    piVar1 = piVar1 + 2;
    *piVar2 = 0;
    pSVar3 = pSVar3 + 1;
    piVar2 = piVar2 + 2;
  } while ((uintptr_t)(piVar1) < (uintptr_t)(&this->m_hitTB));
  return;
}

// 0x1f2408 CGameOverlayManager::Step
void CGameOverlayManager::Step() {
	if (m_piGameOverlay.m_pPointer != nullptr) {
		m_piGameOverlay.m_pPointer->Step();
	}
	if (m_piOHMap.m_pPointer != nullptr) {
		((COverheadMap *)m_piOHMap.m_pPointer)->Step();
	}
	for (int i = 0; i < 4; i++) {
		SHit *hit = &m_hits[i];
		if (hit->bActive != false) {
			int remaining = (int)hit->time - 1;
			hit->time = remaining;
			if (remaining == 0) {
				hit->bActive = false;
			}
		}
	}
}

// 0x1f2490 CGameOverlayManager::EnableOverlays
void CGameOverlayManager::EnableOverlays(bool on) {
  int iVar1;
  
  if (on) {
    iVar1 = this->m_iEnableCount + 1;
  }
  else {
    iVar1 = this->m_iEnableCount + -1;
  }
  this->m_iEnableCount = iVar1;
  this->m_bShowOverlays = 0 < iVar1;
  return;
}

// 0x1f24b8 CGameOverlayManager::CreateOverheadMap
void CGameOverlayManager::CreateOverheadMap() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  COverheadMap *this_00;
  
  if ((this->m_piOHMap).m_pPointer == (COverheadMap *)0x0) {
    this_00 = (COverheadMap *)(hamster__CreateObject(EFactoryType_OverheadMap));
    hamster__GetFactoryName(EFactoryType_OverheadMap);
    (this->m_piOHMap).m_pPointer = this_00;
    ((COverheadMap *)(this_00))->COverheadMap::Initialise(&this->m_overlays);
  }
  return;
}

// 0x1f2510 CGameOverlayManager::DeleteOverheadMap
void CGameOverlayManager::DeleteOverheadMap() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
  COverheadMap *this_00;
  void_hamster__SHamsterDelete d;
  
  this_00 = (this->m_piOHMap).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    d = void_hamster__SHamsterDelete();
    (&d)->operator()((this->m_piOHMap).m_pPointer);
    (this->m_piOHMap).m_pPointer = nullptr;
  }
  return;
}

// 0x1f2558 CGameOverlayManager::EnableOverheadMap
void CGameOverlayManager::EnableOverheadMap(bool on) {
  COverheadMap *this_00;
  
  this_00 = (this->m_piOHMap).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Enable(on);
  }
  return;
}

// 0x1f2580 CGameOverlayManager::OverheadMapEnabled
bool CGameOverlayManager::OverheadMapEnabled() {
  COverheadMap *pCVar1;
  
  pCVar1 = (this->m_piOHMap).m_pPointer;
  if (pCVar1 == nullptr) {
    return false;
  }
  return pCVar1->m_bDrawMap;
}

// 0x1f25a0 CGameOverlayManager::RegisterHit
void CGameOverlayManager::RegisterHit(EHitSide side) {
  if (this->m_bShowOverlays != false) {
    this->m_hits[side].bActive = false;
    this->m_hits[side].time = 0x3c;
  }
  return;
}

// 0x1f25d0 CGameOverlayManager::DrawGraphic
void CGameOverlayManager::DrawGraphic(struct CAutoPtr_IViewport_int_ piViewport, float x, float y, struct SGameOverlaySpec &spec, struct MAv4 *colour) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance si;
	// struct Sprite spr;
  SGameOverlaySpec *pSVar1;
  SSpriteInstance si;
  Sprite spr;
  
  spr.sizeX = *(float *)(spec.buffer + 0x18);
  pSVar1 = (&spec);
  if (colour != nullptr) {
    pSVar1 = (SGameOverlaySpec *)colour;
  }
  spr.sizeY = *(float *)(spec.buffer + 0x1c);
  spr.topLeftU = *(float *)(spec.buffer + 0x20);
  spr.topLeftV = *(float *)(spec.buffer + 0x24);
  si.sprites = &spr;
  spr.bottomRightU = *(float *)(spec.buffer + 0x28);
  spr.bottomRightV = *(float *)(spec.buffer + 0x2c);
  si.whichSubstance = 0;
  AP_SET4(spr.colour.m_Vector, *(float *)pSVar1->buffer, *(float *)(pSVar1->buffer + 4), *(float *)(pSVar1->buffer + 8), *(float *)(pSVar1->buffer + 0xc));
  si.materialID.handle_m = *(ushort *)(spec.buffer + 0x38) | 0x3c0000;
  si.numSprites = 1;
  spr.positionX = x;
  spr.positionY = y;
  ((CPS2Viewport *)(piViewport.m_pPointer))->AddSpriteInstance(&si);
  return;
}

// 0x1f2668 CGameOverlayManager::UpdateFullscreenMap
void CGameOverlayManager::UpdateFullscreenMap() {
  if (((this->m_piOHMap).m_pPointer != nullptr) && (this->m_bPauseMapInputEnabled != false)) {
    ((CPauseMapHandler *)(&this->m_cPauseMapHandler))->Step();
  }
  return;
}

// 0x1f26a0 CGameOverlayManager::EnableFullscreenMap
void CGameOverlayManager::EnableFullscreenMap() {
  if ((this->m_piOHMap).m_pPointer != nullptr) {
    ((CPauseMapHandler *)(&this->m_cPauseMapHandler))->Initialise();
    this->m_bOnPauseMap = true;
    this->m_bPauseMapInputEnabled = true;
  }
  return;
}

// 0x1f26e0 CGameOverlayManager::DisableFullscreenMap
void CGameOverlayManager::DisableFullscreenMap() {
  if ((this->m_piOHMap).m_pPointer != nullptr) {
    ((CPauseMapHandler *)(&this->m_cPauseMapHandler))->Release();
    this->m_bOnPauseMap = false;
    this->m_bPauseMapInputEnabled = false;
  }
  return;
}

