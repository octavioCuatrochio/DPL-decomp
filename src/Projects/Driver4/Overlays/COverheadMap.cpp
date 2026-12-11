// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Overlays/COverheadMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/COverheadMap.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstring>

// cvt.w.s: truncate toward zero, saturating on overflow
static inline int ps2CvtWS(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// COverheadMap::Step reads ptab.4436 (0x4088d0, 12 ints) with an index that can reach 12 (0x408900, the next
// global) or go negative (into ptab.4435 at 0x408890, which sits right before it).
static inline int overheadFlashTable(int index) {
	if (index >= 0 && index < 12) return COverheadMap__Step__ptab_4088d0[index];
	if (index == 12) { int bits; memcpy(&bits, &COverlays__CalculatePositions__rot, 4); return bits; }
	if (index < 0 && index >= -16) return COverheadMap__Step__ptab_408890[16 + index];
	return 0;   // outside the PS2 data block: garbage input
}

static inline void overheadDrawTile(COverheadMap *self, CAutoPtr_IViewport_int_ &piViewport, SLitStaticInstance &instance, int row, int column, int8 value) {
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[3], (float)column * 3.0f + -16.5f, 16.5f - (float)row * 3.0f, 0.0f, 1.0f);
	instance.eLOD = LT_HIGH;
	instance.hModel.handle_m = (uint32)(int)value | 0x350000;
	instance.fAlpha = 1.0f;
	((CPS2Viewport *)(piViewport.m_pPointer))->AddStaticInstance(&instance);
	(void)self;
}

// 0x1f2740 COverheadMap::COverheadMap
COverheadMap::COverheadMap() {
  // PS2 vtable stores for IDrawToViewport / IUserCommand have no PC equivalent
  (this->m_cMapMarkers).m_MapMarker.type = EMapItem_Uninitialised;
  (this->m_cMapMarkers).m_MapMarker.utfDescription = nullptr;
  for (int i = 0; i < 32; i++) {
    (this->m_cMapMarkers).m_sItems[i].type = EMapItem_Uninitialised;
    (this->m_cMapMarkers).m_sItems[i].utfDescription = nullptr;
  }
  (this->m_cMapMarkers).m_player.utfDescription = nullptr;
  (this->m_cMapMarkers).m_camera.type = EMapItem_Uninitialised;
  (this->m_cMapMarkers).m_camera.utfDescription = nullptr;
  (this->m_cMapMarkers).m_player.type = EMapItem_Uninitialised;
  (this->m_copSpriteInstance).materialID.handle_m = 0xcccccccc;
  (this->m_camera).type = EMapItem_Uninitialised;
  (this->m_camera).utfDescription = nullptr;
  (this->m_player).type = EMapItem_Uninitialised;
  (this->m_player).utfDescription = nullptr;
  (this->m_copSpriteInstance).whichSubstance = 0;
  (this->m_piViewport).m_pPointer = nullptr;
  (this->m_piRTMM).m_pPointer = nullptr;
  this->m_pMapGraphic = nullptr;
  this->m_bCMDRegistered = false;
}

// 0x1f27d0 COverheadMap::Initialise
bool COverheadMap::Initialise(struct COverlays *pOverlays) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pSpec;
	// int overheadMapID;
	// int northIconID;
	// struct SDirLight dirLight;
	// struct MAv4 colour;
	// float x;
	// float y;
	// float w;
	// float h;
	// uint128_t t1;
	// uint128_t t2;
	// struct COverheadMap *pToCopy;
	// struct COverheadMap *from;
	// struct COverheadMap *p;
	// struct IDrawToViewport *from;
	// Hand-written from the asm (0x1f27d0)
	this->Release();
	if (pOverlays == nullptr) return false;
	int id, northID;
	if ((int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 0) {
		id = 0x3b;
		this->m_pMapLookup = _12COverheadMap_m_mapLookup78;
		northID = 0x3f;
	} else {
		id = 0x89;
		this->m_pMapLookup = _12COverheadMap_m_mapLookup06;
		northID = 0x87;
	}
	SGameOverlaySpec *pSpec = pOverlays->GetOverlay(id, 1);
	if (pSpec == nullptr) return false;
	pSpec->enabled = 0;
	this->m_pMapGraphic = (SGameOverlayGraphic *)pSpec;
	ISystemConfig *config = (ISystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig];
	this->m_xPos = this->m_pMapGraphic->fX + 0.0015625f;
	float y = this->m_pMapGraphic->fY;
	if ((int)config->GetDisplayAspect() != 2) {
		if (0.5f < y) y = (y - 0.5f) * 0.75f + 0.5f;
		else y = 0.5f - (0.5f - y) * 0.75f;
	}
	this->m_yPos = y + 0.0020833334f;
	this->m_width = this->m_pMapGraphic->fW;
	float h = this->m_pMapGraphic->fH;
	if ((int)config->GetDisplayAspect() != 2) h = h * 0.75f;
	this->m_copSpriteInstance.sprites = &this->m_copSprite;
	this->m_height = h;
	AP_SET4(this->m_cameraMinPos.m_Vector, -4435.0f, 0.0f, -4930.0f, 0.0f);
	AP_SET4(this->m_cameraMaxPos.m_Vector, 5135.0f, 0.0f, 5165.0f, 0.0f);
	this->m_player.type = EMapItem_Player;
	this->m_copSpriteInstance.materialID.handle_m = 0x2c0002;
	this->m_iEnableCount = 0;
	this->m_bDrawMap = false;
	this->m_bZoomed = false;
	this->m_zoom = 1.0f;
	this->m_aspect = 1.0f;
	this->m_counter = 0;
	this->m_flashtimer = 0;
	this->m_bCopsWereAware = false;
	this->m_bCopsAware = false;
	this->m_lastOrientation = 0.0f;
	this->m_camera.type = EMapItem_Camera;
	AP_SET4(this->m_camera.position.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_camera.orientation = 0.0f;
	AP_SET4(this->m_player.position.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_player.orientation = 0.0f;
	this->m_copSprite.positionX = 0.0f;
	this->m_copSprite.positionY = 0.0f;
	this->m_copSprite.sizeX = 1.0f;
	this->m_copSprite.sizeY = 1.0f;
	AP_SET4(this->m_copSprite.colour.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_copSprite.topLeftU = 0.0f;
	this->m_copSprite.topLeftV = 0.0f;
	this->m_copSprite.bottomRightU = 1.0f;
	this->m_copSprite.bottomRightV = 1.0f;
	this->m_copSpriteInstance.numSprites = 1;
	PI_MATERIAL_HANDLE material;
	material.handle_m = 0x2c0002;
	this->m_piRTMM = ((IRuntimeModelManager *)_7hamster_g_aSingletons[ESingletonType_RuntimeModelManager])->CreateRuntimeModelModule((EStripType)0, 6, 5, material);
	if (this->m_piRTMM.m_pPointer == nullptr) return false;
	this->ResetItems();
	this->m_piViewport = ((IRenderer *)_7hamster_g_aSingletons[4])->CreateViewport(CAutoPtr_IDrawToViewport_int_{static_cast<IDrawToViewport *>(this)});
	if (this->m_piViewport.m_pPointer == nullptr) return false;
	SDirLight dirLight;
	AP_SET4(dirLight.vDir.m_Vector, -1.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(dirLight.vColour.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	MAv4 colour;
	AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	CPS2Viewport *viewport = (CPS2Viewport *)this->m_piViewport.m_pPointer;
	viewport->SetFOV(0.7853982f);
	((CPS2Viewport *)this->m_piViewport.m_pPointer)->SetAspectRatio(this->m_aspect);
	((CPS2Viewport *)this->m_piViewport.m_pPointer)->SetLightingConfig((ELightingConfig)0);
	((CPS2Viewport *)this->m_piViewport.m_pPointer)->SetAmbientLight(&colour);
	((CPS2Viewport *)this->m_piViewport.m_pPointer)->SetDirectionalLight(&dirLight, nullptr);
	this->m_cMapMarkers.Initialise(pOverlays, id, northID);
	if (this->m_bCMDRegistered) return true;
	((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	this->m_bCMDRegistered = true;
	return true;
}

// 0x1f2be8 COverheadMap::Release
void COverheadMap::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct COverheadMap *pToCopy;
	// struct COverheadMap *from;
	// struct COverheadMap *p;
	// Hand-written from the asm (0x1f2be8)
	if (this->m_bCMDRegistered) {
		((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
		this->m_bCMDRegistered = false;
	}
	this->m_cMapMarkers.Release();
	if (this->m_piRTMM.m_pPointer != nullptr) {
		((IRuntimeModelManager *)_7hamster_g_aSingletons[ESingletonType_RuntimeModelManager])->DeleteRuntimeModelModule(this->m_piRTMM);
		this->m_piRTMM.m_pPointer = nullptr;
	}
	if (this->m_piViewport.m_pPointer != nullptr) {
		((IRenderer *)_7hamster_g_aSingletons[4])->DeleteViewport(this->m_piViewport);
		this->m_piViewport.m_pPointer = nullptr;
	}
	this->m_pMapGraphic = nullptr;
}

// 0x1f2ca0 COverheadMap::Step
void COverheadMap::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// int counter;
	// int ptab[16];
	// uint128_t t1;
	// uint128_t t2;
	// int ptab[12];
	// int index;
	// float intensity;
	// MAreal w;
	// Hand-written from the asm (0x1f2ca0)
	if (this->m_bZoomed) return;
	this->m_cMapMarkers.Step();
	int counter = this->m_counter + 1;
	this->m_counter = counter;
	if ((counter & 3) != 0) return;
	int phase = counter >> 2;
	const float k = 0.003921569f;
	if (this->m_bCopsAware) {
		if (this->m_bCopsWereAware) {
			float r = (float)COverheadMap__Step__ptab_408890[phase & 0xf] * k;
			float b = (float)COverheadMap__Step__ptab_408890[(phase + 8) & 0xf] * k;
			AP_SET4(this->m_copSprite.colour.m_Vector, r, 0.0f, b, 0.4f);
		}
	} else {
		if (this->m_bCopsWereAware) this->m_flashtimer = 0x30;
		int t = this->m_flashtimer;
		if (t <= 0) {
			AP_SET4(this->m_copSprite.colour.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		} else {
			int base = 0x2f - t;
			int sum = overheadFlashTable(base / 4) + overheadFlashTable((base + 1) / 4) + overheadFlashTable((base + 2) / 4) + overheadFlashTable((base + 3) / 4);
			this->m_flashtimer = t - 1;
			AP_SET4(this->m_copSprite.colour.m_Vector, 1.0f, 1.0f, 1.0f, (float)(sum / 4) * k);
		}
	}
	this->m_bCopsWereAware = this->m_bCopsAware;
}

// 0x1f2e98 COverheadMap::Reset
void COverheadMap::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// float x;
	// float y;
	// float w;
	// float h;
	// uint128_t t1;
	// uint128_t t2;
  float lastOrientation;
  long lVar2;
  float fVar3;
  
  this->m_xPos = this->m_pMapGraphic->fX + 0.0015625f;
  fVar3 = this->m_pMapGraphic->fY;
  lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
  if (lVar2 != 2) {
    if (0.5f < fVar3) {
      fVar3 = (fVar3 - 0.5f) * 0.75f + 0.5f;
    }
    else {
      fVar3 = 0.5f - (0.5f - fVar3) * 0.75f;
    }
  }
  this->m_yPos = fVar3 + 0.0020833334f;
  this->m_width = this->m_pMapGraphic->fW;
  fVar3 = this->m_pMapGraphic->fH;
  lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
  if (lVar2 != 2) {
    fVar3 = fVar3 * 0.75f;
  }
  this->m_lastOrientation = 0.0f;
  lastOrientation = this->m_lastOrientation;
  this->m_iEnableCount = 0;
  this->m_counter = 0;
  this->m_flashtimer = 0;
  this->m_bDrawMap = false;
  this->m_bZoomed = false;
  this->m_bCopsAware = false;
  this->m_bCopsWereAware = false;
  this->m_height = fVar3;
  this->m_aspect = 1.0f;
  (this->m_camera).type = EMapItem_Camera;
  (this->m_player).type = EMapItem_Player;
  AP_SET4((this->m_player).position.m_Vector, lastOrientation, lastOrientation, lastOrientation, lastOrientation);
  (this->m_player).orientation = lastOrientation;
  this->m_zoom = 1.0f;
  AP_SET4((this->m_camera).position.m_Vector, lastOrientation, lastOrientation, lastOrientation, lastOrientation);
  (this->m_camera).orientation = lastOrientation;
  this->ResetItems();
  return;
}

// 0x1f3028 COverheadMap::SetZoomed
void COverheadMap::SetZoomed(bool zoomed) {
	// locals in the PS2 build (incl. inlined callees):
	// float x;
	// float y;
	// float w;
	// float h;
  SGameOverlayGraphic *pMapGraphic;
  long lVar2;
  float fVar3;
  
  pMapGraphic = this->m_pMapGraphic;
  if (pMapGraphic != nullptr) {
    if (zoomed) {
      this->m_xPos = 0.0f;
      lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
      fVar3 = 0.125f;
      if (lVar2 == 2) {
        fVar3 = 0.0f;
      }
      this->m_yPos = fVar3;
      this->m_width = 1.0f;
      lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
      fVar3 = 0.75f;
      if (lVar2 == 2) {
        fVar3 = 1.0f;
      }
      this->m_height = fVar3;
      this->m_aspect = 1.7777778f;
    }
    else {
      this->m_xPos = pMapGraphic->fX + 0.0015625f;
      fVar3 = pMapGraphic->fY;
      lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
      if (lVar2 != 2) {
        if (0.5f < fVar3) {
          fVar3 = (fVar3 - 0.5f) * 0.75f + 0.5f;
        }
        else {
          fVar3 = 0.5f - (0.5f - fVar3) * 0.75f;
        }
      }
      this->m_yPos = fVar3 + 0.0020833334f;
      this->m_width = this->m_pMapGraphic->fW - 0.0015625f;
      fVar3 = this->m_pMapGraphic->fH;
      lVar2 = ((CSystemConfig *)(_7hamster_g_aSingletons[ESingletonType_SystemConfig]))->GetDisplayAspect();
      if (lVar2 != 2) {
        fVar3 = fVar3 * 0.75f;
      }
      this->m_aspect = 1.0f;
      this->m_height = fVar3 - 0.0020833334f;
    }
    ((CMapMarkers *)(&this->m_cMapMarkers))->SetWidthHeight(this->m_width, this->m_height);
  }
  this->m_bZoomed = zoomed;
  return;
}

// 0x1f3238 COverheadMap::AddItem
void COverheadMap::AddItem(struct SMapItem &item) {
	// Hand-written from the asm (0x1f3238): jump table at 0x43ca70
	switch ((unsigned int)item.type) {
	case EMapItem_Uninitialised:
		return;
	case EMapItem_Camera:
		this->m_lastOrientation = this->m_camera.orientation;
		this->m_camera = item;
		this->CheckCameraPosition();
		this->m_cMapMarkers.AddItem(this->m_camera);
		return;
	case EMapItem_Player:
		this->m_player = item;
		break;
	case EMapItem_Vehicle:
	case EMapItem_Character:
		if (item.subItem.vehicle.bShowArrow) this->AddTargetArrow(item);
		break;
	case EMapItem_Target:
		if (item.subItem.target.bShowArrow) this->AddTargetArrow(item);
		break;
	case EMapItem_Network_Player:
		if (item.subItem.network.bShowArrow) this->AddTargetArrow(item);
		break;
	default:
		break;
	}
	this->m_cMapMarkers.AddItem(item);
}

// 0x1f3338 COverheadMap::Draw
void COverheadMap::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance si;
	// struct Sprite spr;
	// struct SLitStaticInstance instance;
	// struct MAm4 matrix;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal result;
	// MAreal z;
	// int y;
	// int x;
	// int px1;
	// int px2;
	// int py2;
	// Hand-written from the asm (0x1f3338)
	if (((CDebugOptions *)_7hamster_g_aSingletons[0xc0])->GetNamedOptionValueI32((char *)"Display HUD and Map") == 0) {
		if (!this->m_bZoomed) return;
	}
	if (!this->m_bDrawMap) return;
	CPS2Viewport *viewport = (CPS2Viewport *)piViewport.m_pPointer;
	SSpriteInstance si;
	Sprite spr;
	SLitStaticInstance instance;
	MAm4 matrix;
	AP_SET4(instance.colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
	instance.hModel.handle_m = 0xcccccccc;
	instance.roomMask = 1;
	si.materialID.handle_m = 0xcccccccc;
	si.whichSubstance = 0;
	instance.whichSubstance = 0;
	instance.distanceFromCamera = 0.0f;
	AP_SET4(matrix.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(matrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(matrix.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(matrix.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	matrix.setZRotation(this->CalcOrientation(this->m_lastOrientation, this->m_camera.orientation));
	{
		const float *cam = AP_F4(this->m_camera.position.m_Vector);
		AP_SET4(matrix.m_Matrix.col[3], (-cam[0]) * 0.002f, cam[2] * 0.002f, this->m_zoom, 1.0f);
	}
	viewport->SetAspectRatio(this->m_aspect);
	viewport->SetViewportPosition(this->m_xPos, this->m_yPos);
	viewport->SetViewportSize(this->m_width, this->m_height);
	viewport->SetCameraToWorldTransform(matrix);
	SGameOverlayGraphic *graphic = this->m_pMapGraphic;
	spr.positionX = 0.0f;
	spr.positionY = 0.0f;
	spr.sizeX = 1.0f;
	spr.sizeY = 1.0f;
	spr.topLeftU = graphic->fU0;
	spr.topLeftV = graphic->fV0;
	spr.bottomRightU = graphic->fU1;
	spr.bottomRightV = graphic->fV1;
	if (this->m_bZoomed) {
		AP_SET4(spr.colour.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		si.materialID.handle_m = 0xffff002f;
	} else {
		AP_SET4(spr.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
		si.materialID.handle_m = (uint32)graphic->texID | 0x3c0000;
	}
	si.numSprites = 1;
	si.sprites = &spr;
	viewport->AddSpriteInstance(&si);
	AP_SET4(instance.ambColour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	AP_SET4(instance.light.vDir.m_Vector, 0.0f, 0.0f, 1.0f, 1.0f);
	AP_SET4(instance.light.vColour.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	instance.hModel.handle_m = 0x350000;
	instance.eLOD = LT_HIGH;
	instance.eConfig = (ELightingConfig)0;
	instance.fAlpha = 1.0f;
	viewport->AddStaticInstance(&instance);
	if (this->m_bZoomed) {
		for (int row = 0; row < 11; row++) {
			for (int column = 0; column < 11; column++) {
				int8 value = this->m_pMapLookup[row * 11 + column];
				if (value != -1) overheadDrawTile(this, piViewport, instance, row, column, value);
			}
		}
		this->DrawTargetArrows(piViewport);
	} else {
		const float *cam = AP_F4(this->m_camera.position.m_Vector);
		float negZ = -cam[2];
		float cx = cam[0];
		const float k = 0.00066666666f;
		int rowEnd = ps2CvtWS((negZ + 9500.0f) * k);
		int row = ps2CvtWS((negZ + 8500.0f) * k);
		int columnStart = ps2CvtWS((8500.0f - cx) * k);
		int columnEnd = ps2CvtWS((9500.0f - cx) * k);
		for (; !(rowEnd < row); row++) {
			if ((unsigned int)row >= 11) continue;
			int column = columnStart;
			if (columnEnd < column) continue;
			int index = row * 11 + column;
			for (; !(columnEnd < column); column++, index++) {
				if ((unsigned int)column >= 11) continue;
				int8 value = this->m_pMapLookup[index];
				if (value != -1) overheadDrawTile(this, piViewport, instance, row, column, value);
			}
		}
	}
	if (this->m_bCopsAware || this->m_flashtimer > 0) {
		if (this->m_bZoomed) AP_SET4(this->m_copSprite.colour.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		viewport->AddSpriteInstance(&this->m_copSpriteInstance);
	}
	this->m_cMapMarkers.DrawItems(piViewport, this->m_bZoomed);
}

// 0x1f3960 COverheadMap::CheckCameraPosition
void COverheadMap::CheckCameraPosition() {
  float fVar1;
  float position_z;
  
  fVar1 = AP_F4((this->m_cameraMinPos).m_Vector)[0];
  if (AP_F4((this->m_camera).position.m_Vector)[0] < fVar1) {
    AP_F4((this->m_camera).position.m_Vector)[0] = fVar1;
  }
  fVar1 = AP_F4((this->m_cameraMaxPos).m_Vector)[0];
  if (fVar1 < AP_F4((this->m_camera).position.m_Vector)[0]) {
    AP_F4((this->m_camera).position.m_Vector)[0] = fVar1;
  }
  position_z = AP_F4((this->m_camera).position.m_Vector)[2];
  fVar1 = AP_F4((this->m_cameraMinPos).m_Vector)[2];
  AP_F4((this->m_camera).position.m_Vector)[1] = 0.0f;
  if (position_z < fVar1) {
    AP_F4((this->m_camera).position.m_Vector)[2] = fVar1;
  }
  fVar1 = AP_F4((this->m_cameraMaxPos).m_Vector)[2];
  if (fVar1 < AP_F4((this->m_camera).position.m_Vector)[2]) {
    AP_F4((this->m_camera).position.m_Vector)[2] = fVar1;
  }
  fVar1 = (this->m_camera).orientation;
  AP_F4((this->m_camera).position.m_Vector)[3] = 1.0f;
  if (6.2831855f < fVar1) {
    (this->m_camera).orientation = fVar1 - 6.2831855f;
    return;
  }
  if (fVar1 < 0.0f) {
    (this->m_camera).orientation = fVar1 + 6.2831855f;
  }
  return;
}

// 0x1f3a20 COverheadMap::AddTargetArrow
void COverheadMap::AddTargetArrow(struct SMapItem &item) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 mat;
	// struct MAv4 p1;
	// struct MAv4 p2;
	// struct MAv4 p3;
	// struct MAv4 pos;
	// struct MAv2 tripos[5];
	// float dist;
	// float length;
	// struct SStripVertexPNTC *pVerts;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// MAreal y;
	// MAreal x;
	// struct MAv2 result;
	// MAreal rhs;
	auto *item__p = &item;
  IRuntimeModelModule *pIVar1;
  float fVar3;
  MAv2 *pMVar4;
  SStripVertexPNTC *pVerts;
  int iVar6;
  unsigned __int128 auVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  MAreal MVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  uint uVar19;
  MAm4 mat;
  MAv2 tripos [5];
  MAv4 pos;
  
  if (((this->m_piRTMM).m_pPointer != (IRuntimeModelModule *)0x0) && (this->m_nTargetArrows != 6)) {
    fVar14 = AP_F4((this->m_player).position.m_Vector)[2] * 0.002f;
    fVar13 = -AP_F4((this->m_player).position.m_Vector)[0] * 0.002f;
    fVar10 = AP_F4((item__p->position).m_Vector)[2] * 0.002f;
    fVar15 = -AP_F4((item__p->position).m_Vector)[0] * 0.002f;
    fVar8 = fVar13 - fVar15;
    fVar12 = fVar14 - fVar10;
    iVar6 = 4;
    pMVar4 = tripos;
    do {
      (pMVar4->m_Vector).v[1] = 0.0f;
      iVar6 = iVar6 + -1;
      (pMVar4->m_Vector).v[0] = 0.0f;
      pMVar4 = pMVar4 + 1;
    } while (iVar6 != -1);
    fVar17 = 0.0f;
    fVar3 = 1.0f;
    fVar18 = SQRT(fVar8 * fVar8 + fVar12 * fVar12 + 0.0f + 0.0f) * 0.2f;
    MVar11 = maATan2(fVar12,fVar8);
    this->m_targetArrows[this->m_nTargetArrows].fAngle = MVar11 - 1.5707964f;
    AP_F4(mat.m_Matrix.col[2])[2] = 1.0f;
    AP_F4(mat.m_Matrix.col[2])[0] = 0.0f;
    AP_F4(mat.m_Matrix.col[2])[1] = 0.0f;
    AP_F4(mat.m_Matrix.col[1])[2] = 0.0f;
    AP_F4(mat.m_Matrix.col[1])[3] = 0.0f;
    AP_F4(mat.m_Matrix.col[1])[0] = BITCAST(float,SUB124(ZEXT412(0x3f800000) << 0x40,4));
    AP_F4(mat.m_Matrix.col[1])[1] = BITCAST(float,SUB124(ZEXT412(0x3f800000) << 0x40,8));
    { unsigned __int128 ap_v = (ZEXT416(0x3f800000)); memcpy((void *)&(mat.m_Matrix.col[0]), &ap_v, 16); }
    AP_F4(mat.m_Matrix.col[3])[0] = 0.0f;
    AP_F4(mat.m_Matrix.col[3])[1] = 0.0f;
    AP_F4(mat.m_Matrix.col[3])[2] = 0.0f;
    AP_F4(mat.m_Matrix.col[3])[3] = 1.0f;
    fVar18 = BITCAST(float,BITCAST(int,fVar18) * (uint)(fVar18 < 0.15f) | (uint)(fVar18 >= 0.15f) * 0x3e19999a);
    this->m_targetArrows[this->m_nTargetArrows].fDistance =
         SQRT(fVar8 * fVar8 + fVar12 * fVar12 + 0.0f + 0.0f);
    uVar19 = BITCAST(int,fVar18) * (uint)(0.05f < fVar18) | (uint)(0.05f >= fVar18) * 0x3d4ccccd;
    AP_F4(mat.m_Matrix.col[2])[3] = 0.0f;
    ((MAm4 *)(&mat))->MAm4::setZRotation(MVar11 - 1.5707964f);
    auVar7 = ZEXT416((uint)(BITCAST(int,fVar17) >> 0x1f)) << 0x60 |
             ZEXT416((uint)((int)uVar19 >> 0x1f)) << 0x40 | ZEXT416(BITCAST(uint,fVar17)) << 0x20 |
             ZEXT416(uVar19);
    fVar12 = AP_LN<0,4>(auVar7);
    fVar18 = AP_LN<4,4>(auVar7);
    fVar8 = AP_F4(mat.m_Matrix.col[0])[0] * fVar12 + AP_F4(mat.m_Matrix.col[1])[0] * fVar18 +
            AP_F4(mat.m_Matrix.col[2])[0] * fVar17 + AP_F4(mat.m_Matrix.col[3])[0] * fVar3;
    fVar12 = AP_F4(mat.m_Matrix.col[0])[1] * fVar12 + AP_F4(mat.m_Matrix.col[1])[1] * fVar18 +
             AP_F4(mat.m_Matrix.col[2])[1] * fVar17 + AP_F4(mat.m_Matrix.col[3])[1] * fVar3;
    tripos[0].m_Vector.v[0] = fVar13 + fVar8;
    tripos[1].m_Vector.v[0] = fVar13 - fVar8;
    fVar13 = fVar15 - tripos[0].m_Vector.v[0];
    fVar18 = fVar15 - tripos[1].m_Vector.v[0];
    tripos[0].m_Vector.v[1] = fVar14 + fVar12;
    tripos[1].m_Vector.v[1] = fVar14 - fVar12;
    fVar8 = fVar10 - tripos[0].m_Vector.v[1];
    fVar12 = fVar10 - tripos[1].m_Vector.v[1];
    fVar14 = SQRT(fVar13 * fVar13 + fVar8 * fVar8);
    fVar16 = fVar14 * 0.2f;
    if (0.2f < fVar16) {
      fVar16 = 0.2f;
    }
    pIVar1 = (this->m_piRTMM).m_pPointer;
    fVar9 = SQRT(fVar18 * fVar18 + fVar12 * fVar12);
    tripos[2].m_Vector.v[1] = (fVar8 / fVar14) * fVar16 + tripos[0].m_Vector.v[1];
    tripos[2].m_Vector.v[0] = (fVar13 / fVar14) * fVar16 + tripos[0].m_Vector.v[0];
    tripos[3].m_Vector.v[1] = (fVar12 / fVar9) * fVar16 + tripos[1].m_Vector.v[1];
    tripos[3].m_Vector.v[0] = (fVar18 / fVar9) * fVar16 + tripos[1].m_Vector.v[0];
    tripos[4].m_Vector.v[0] = fVar15;
    tripos[4].m_Vector.v[1] = fVar10;
    pVerts = (pIVar1)->GetVertexPointer();
    pVerts->colour[0] = 0.9803922f;
    pVerts->colour[1] = 0.90196085f;
    pVerts->colour[2] = 0.627451f;
    pVerts->colour[3] = fVar17;
    pVerts->normal[0] = fVar17;
    pVerts->normal[1] = fVar3;
    pVerts->normal[2] = fVar17;
    pVerts->pos[0] = tripos[0].m_Vector.v[0];
    pVerts->pos[2] = fVar17;
    pVerts->pos[1] = tripos[0].m_Vector.v[1];
    pVerts->uv[0] = fVar17;
    pVerts->uv[1] = fVar17;
    pVerts[1].colour[0] = 0.9803922f;
    pVerts[1].colour[1] = 0.90196085f;
    pVerts[1].colour[2] = 0.627451f;
    pVerts[1].colour[3] = fVar17;
    pVerts[1].normal[0] = fVar17;
    pVerts[1].normal[1] = fVar3;
    pVerts[1].normal[2] = fVar17;
    pVerts[1].pos[0] = tripos[1].m_Vector.v[0];
    pVerts[1].pos[2] = fVar17;
    pVerts[1].pos[1] = tripos[1].m_Vector.v[1];
    pVerts[1].uv[0] = fVar17;
    pVerts[1].uv[1] = fVar17;
    pVerts[2].colour[0] = 0.9803922f;
    pVerts[2].colour[1] = 0.90196085f;
    pVerts[2].colour[2] = 0.627451f;
    pVerts[2].colour[3] = 0.6f;
    pVerts[2].normal[0] = fVar17;
    pVerts[2].normal[1] = fVar3;
    pVerts[2].normal[2] = fVar17;
    pVerts[2].pos[0] = tripos[2].m_Vector.v[0];
    pVerts[2].pos[2] = fVar17;
    pVerts[2].pos[1] = tripos[2].m_Vector.v[1];
    pVerts[2].uv[0] = fVar17;
    pVerts[2].uv[1] = fVar17;
    pVerts[3].colour[3] = 0.6f;
    pVerts[3].colour[0] = 0.9803922f;
    pVerts[3].colour[1] = 0.90196085f;
    pVerts[3].colour[2] = 0.627451f;
    pVerts[3].normal[0] = fVar17;
    pVerts[3].normal[1] = fVar3;
    pVerts[3].normal[2] = fVar17;
    pVerts[3].pos[0] = tripos[3].m_Vector.v[0];
    pVerts[3].pos[2] = fVar17;
    pVerts[3].pos[1] = tripos[3].m_Vector.v[1];
    pVerts[3].uv[0] = fVar17;
    pVerts[3].uv[1] = fVar17;
    pVerts[4].colour[0] = 0.9803922f;
    pVerts[4].colour[1] = 0.90196085f;
    pVerts[4].colour[2] = 0.627451f;
    pVerts[4].colour[3] = 0.8f;
    pVerts[4].normal[1] = fVar3;
    pVerts[4].normal[0] = fVar17;
    pVerts[4].normal[2] = fVar17;
    pVerts[4].pos[0] = tripos[4].m_Vector.v[0];
    pVerts[4].pos[1] = tripos[4].m_Vector.v[1];
    pVerts[4].pos[2] = fVar17;
    pVerts[4].uv[1] = fVar17;
    pVerts[4].uv[0] = fVar17;
    pIVar1 = (this->m_piRTMM).m_pPointer;
    (pIVar1)->UpdateModel(this->m_nTargetArrows, 5);
    this->m_nTargetArrows = this->m_nTargetArrows + 1;
  }
  return;
}

// 0x1f3fe8 COverheadMap::SetMapMarker
void COverheadMap::SetMapMarker(struct MAv4 _position) {
                    /* end of inlined section */
  ((CMapMarkers *)(&this->m_cMapMarkers))->SetMapMarker(_position);
  return;
}

// 0x1f4008 COverheadMap::Enable
void COverheadMap::Enable(bool on) {
  int iVar1;
  
  if (on) {
    iVar1 = this->m_iEnableCount + 1;
  }
  else {
    iVar1 = this->m_iEnableCount + -1;
  }
  this->m_iEnableCount = iVar1;
  this->m_bDrawMap = 0 < iVar1;
  return;
}

// 0x1f4030 COverheadMap::SetZoomLevel
void COverheadMap::SetZoomLevel(float zoom) {
  this->m_zoom = zoom;
  ((CMapMarkers *)(&this->m_cMapMarkers))->SetZoom(zoom);
  return;
}

// 0x1f4058 COverheadMap::ResetItems
void COverheadMap::ResetItems() {
  this->m_nTargetArrows = 0;
  ((CMapMarkers *)(&this->m_cMapMarkers))->ResetItems();
  return;
}

// 0x1f4080 COverheadMap::GetItem
bool COverheadMap::GetItem(struct SMapItem &item) {
	// Hand-written from the asm (0x1f4080)
	if (item.type == EMapItem_Camera) {
		item = this->m_camera;
		return true;
	}
	if (item.type == EMapItem_Player) {
		item = this->m_player;
		return true;
	}
	return this->m_cMapMarkers.GetItem(item);
}

// 0x1f4100 COverheadMap::GetItem
bool COverheadMap::GetItem(int index, struct SMapItem &item) {
	auto *item__p = &item;
  bool bVar1;
  
  bVar1 = ((CMapMarkers *)(&this->m_cMapMarkers))->CMapMarkers::GetItem(index, *item__p);
  return bVar1;
}

// 0x1f4120 COverheadMap::GetNumItems
int COverheadMap::GetNumItems() {
  int numItems;
  
  numItems = ((CMapMarkers *)(&this->m_cMapMarkers))->GetNumItems();
  return numItems;
}

// 0x1f4140 COverheadMap::SetSelectedItem
void COverheadMap::SetSelectedItem(int index) {
  ((CMapMarkers *)(&this->m_cMapMarkers))->SetSelectedItem(index);
  return;
}

// 0x1f4160 COverheadMap::SetCopsAware
void COverheadMap::SetCopsAware(bool bAware) {
  this->m_bCopsAware = bAware;
  if ((bAware) && (this->m_bCopsWereAware == false)) {
    ((CRumble *)(_7hamster_g_aSingletons[ESingletonType_Rumble]))->SetCopAware(EPlayer1);
  }
  return;
}

// 0x1f4198 COverheadMap::CalcOrientation
float COverheadMap::CalcOrientation(float lastOrientation, float currOrientation) {
	// locals in the PS2 build (incl. inlined callees):
	// float fraction;
  if (3.1415927f <= ABS(currOrientation - lastOrientation)) {
    if (lastOrientation < 3.1415927f) {
      lastOrientation = lastOrientation + 6.2831855f;
    }
    else {
      currOrientation = currOrientation + 6.2831855f;
    }
    return lastOrientation -
           (lastOrientation - currOrientation) * *(float *)_7hamster_g_aSingletons[ESingletonType_Time];
  }
  return lastOrientation +
         (currOrientation - lastOrientation) * *(float *)_7hamster_g_aSingletons[ESingletonType_Time];
}

// 0x1f4218 COverheadMap::DrawTargetArrows
void COverheadMap::DrawTargetArrows(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 tm;
	// int i;
  IRuntimeModelModule *pIVar1;
  int modelNum;
  MAm4 tm;
  
  AP_F4(tm.m_Matrix.col[3])[0] = 0.0f;
  AP_F4(tm.m_Matrix.col[3])[1] = 0.0f;
  AP_F4(tm.m_Matrix.col[3])[2] = 0.0f;
  AP_F4(tm.m_Matrix.col[3])[3] = 1.0f;
  AP_F4(tm.m_Matrix.col[0])[0] = 1.0f;
  AP_F4(tm.m_Matrix.col[0])[1] = 0.0f;
  AP_F4(tm.m_Matrix.col[0])[2] = 0.0f;
  AP_F4(tm.m_Matrix.col[0])[3] = 0.0f;
  AP_F4(tm.m_Matrix.col[2])[0] = 0.0f;
  AP_F4(tm.m_Matrix.col[2])[1] = 0.0f;
  AP_F4(tm.m_Matrix.col[2])[2] = 1.0f;
  AP_F4(tm.m_Matrix.col[2])[3] = 0.0f;
  AP_F4(tm.m_Matrix.col[1])[0] = 0.0f;
  AP_F4(tm.m_Matrix.col[1])[1] = 1.0f;
  AP_F4(tm.m_Matrix.col[1])[2] = 0.0f;
  AP_F4(tm.m_Matrix.col[1])[3] = 0.0f;
  if (((this->m_piRTMM).m_pPointer != (IRuntimeModelModule *)0x0) && (0 < this->m_nTargetArrows)) {
    pIVar1 = (this->m_piRTMM).m_pPointer;
    modelNum = 0;
    while( true ) {
      (pIVar1)->DrawModel(modelNum, &tm, CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport.m_pPointer)}, 0);
      if (this->m_nTargetArrows <= modelNum + 1) break;
      pIVar1 = (this->m_piRTMM).m_pPointer;
      modelNum = modelNum + 1;
    }
  }
  return;
}

// 0x1f42d0 COverheadMap::ProcessCommand
void COverheadMap::ProcessCommand(char *szCommand, char *szParams) {
	// Hand-written from the asm (0x1f42d0)
	if (strcmp(szCommand, "update_viewports") != 0) return;
	if (!this->m_bZoomed) return;
	ISystemConfig *config = (ISystemConfig *)_7hamster_g_aSingletons[ESingletonType_SystemConfig];
	this->m_xPos = 0.0f;
	this->m_yPos = (int)config->GetDisplayAspect() == 2 ? 0.0f : 0.125f;
	this->m_width = 1.0f;
	this->m_height = (int)config->GetDisplayAspect() == 2 ? 1.0f : 0.75f;
}

