// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Overlays/MapEdgeMarkers.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/MapEdgeMarkers.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

static inline void mapSetColour(MAv4 &v, float r, float g, float b, float a) {
	AP_SET4(v.m_Vector, r, g, b, a);
}
static inline void mapColourBytes(MAv4 &v, uint8 r, uint8 g, uint8 b, uint8 a) {
	const float k = 0.003921569f;   // 0x3b808081 = 1/255
	AP_SET4(v.m_Vector, (float)(int)r * k, (float)(int)g * k, (float)(int)b * k, (float)(int)a * k);
}

// 0x1f7a30 CMapMarkers::Initialise
bool CMapMarkers::Initialise(struct COverlays *pOverlays, int mapID, int northID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pSpec;
	// float w;
	// float h;
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  bool bVar2;
  SGameOverlaySpec *pSpec;
  SGameOverlayGraphic *pSVar4;
  long lVar5;
  MAreal MVar6;
  MAreal MVar7;
  float fVar8;
  
  this->m_nItems = 0;
  if ((pOverlays == (COverlays *)0x0) || (pSpec = ((COverlays *)(pOverlays))->COverlays::GetOverlay(mapID, 1), pSpec == (SGameOverlaySpec *)0x0)) {
    bVar2 = false;
  }
  else {
    this->m_width = *(float *)(pSpec->buffer + 0x18);
    fVar8 = *(float *)(pSpec->buffer + 0x1c);
    lVar5 = ((CSystemConfig *)(_7hamster_g_aSingletons[8]))->GetDisplayAspect();
    if (lVar5 != 2) {
      fVar8 = fVar8 * 0.75f;
    }
    fVar1 = 1.0f;
    this->m_zoom = 1.0f;
    this->m_height = fVar8;
    MVar6 = maSin(0.3926991f);
    MVar7 = maCos(0.3926991f);
    this->m_highlight = 0.0f;
    this->m_selectedItem = -1;
    this->m_minDistance = (MVar6 / MVar7) * this->m_zoom * 500.0f;
    pSVar4 = this->GetGraphic(pOverlays, (EOverlayID)(northID));
    this->m_pNorth = pSVar4;
    (this->m_player).type = EMapItem_Player;
    bVar2 = true;
    AP_F4((this->m_player).position.m_Vector)[0] = 0.0f;
    AP_F4((this->m_player).position.m_Vector)[1] = 0.0f;
    AP_F4((this->m_player).position.m_Vector)[2] = 0.0f;
    AP_F4((this->m_player).position.m_Vector)[3] = fVar1;
    (this->m_player).orientation = 0.0f;
    this->m_northDir = 0.52359885f;
    this->m_MapMarkerActive = false;
    this->m_iCounter = 0;
  }
  return bVar2;
}

// 0x1f7b98 CMapMarkers::SetMapMarker
void CMapMarkers::SetMapMarker(struct MAv4 _position) {
	// locals in the PS2 build (incl. inlined callees):
	// bool deleteme;
	// MAreal result;
  float position_x;
  float position_y;
  float position_z;
  float position_w;
  int numItems;
  
  if (this->m_MapMarkerActive == false) {
    this->m_MapMarkerActive = true;
  }
  else {
    position_x = AP_F4(_position.m_Vector)[0] - AP_F4((this->m_MapMarker).position.m_Vector)[0];
    position_y = AP_F4(_position.m_Vector)[1] - AP_F4((this->m_MapMarker).position.m_Vector)[1];
    position_z = AP_F4(_position.m_Vector)[2] - AP_F4((this->m_MapMarker).position.m_Vector)[2];
    position_w = AP_F4(_position.m_Vector)[3] - AP_F4((this->m_MapMarker).position.m_Vector)[3];
    if (SQRT(position_x * position_x + position_y * position_y + position_z * position_z + position_w * position_w) < 10.0f) {
      numItems = this->GetNumItems();
      if (this->m_selectedItem == numItems) {
        this->m_selectedItem = this->m_selectedItem + -1;
        this->m_MapMarkerActive = false;
      }
      else {
        this->m_MapMarkerActive = false;
      }
    }
  }
  AP_COPY4((this->m_MapMarker).position.m_Vector, _position.m_Vector);
  (this->m_MapMarker).type = EMapItem_Target;
  (this->m_MapMarker).subItem.target.a = 0xff;
  (this->m_MapMarker).subItem.target.bUseColour = true;
  (this->m_MapMarker).subItem.target.bShowArrow = false;
  (this->m_MapMarker).subItem.target.eMapIcon = EMapIcon_Default;
  (this->m_MapMarker).subItem.target.r = '\0';
  (this->m_MapMarker).subItem.target.g = 0xff;
  (this->m_MapMarker).subItem.target.b = '\0';
  return;
}

// 0x1f7c78 CMapMarkers::DrawItems
void CMapMarkers::DrawItems(struct CAutoPtr_IViewport_int_ piViewport, bool bZoomed) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  int iVar1;
  int iVar2;
  float fVar3;
  
  fVar3 = this->m_highlight + 0.1f;
  this->m_highlight = fVar3;
  if (1.0f < fVar3) {
    this->m_highlight = 0.0f;
  }
  iVar2 = 0;
  if (0 < this->m_nItems) {
    do {
      switch(this->m_sItems[iVar2].type) {
      case EMapItem_Vehicle:
      case EMapItem_Character:
      case EMapItem_Target:
      case EMapItem_PlotMission:
      case EMapItem_MiniMission:
      case EMapItem_SafeHouse:
      case EMapItem_VEditGarage:
      case EMapItem_Positional_Marker:
        this->DrawModel(piViewport, *(this->m_sItems + iVar2), bZoomed, true, this->m_selectedItem == iVar2)
        ;
      default:
        iVar1 = this->m_nItems;
        break;
      case EMapItem_CopCar:
      case EMapItem_GoonCar:
        this->DrawModel(piViewport, *(this->m_sItems + iVar2), bZoomed, false, this->m_selectedItem == iVar2);
        iVar1 = this->m_nItems;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < iVar1);
  }
  if (this->m_MapMarkerActive != false) {
    this->DrawModel(piViewport, this->m_MapMarker, bZoomed, true, this->m_selectedItem == this->m_nItems + 2);
  }
  this->DrawModel(piViewport, this->m_player, bZoomed, true, this->m_selectedItem == this->m_nItems);
  if (!bZoomed) {
    this->DrawNorth(piViewport);
  }
  return;
}

// 0x1f7e28 CMapMarkers::DrawModel
void CMapMarkers::DrawModel(struct CAutoPtr_IViewport_int_ piViewport, struct SMapItem &item, bool bZoomed, bool bZoomIcon, bool bSelected) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vec;
	// float dist;
	// float dir;
	// int modelOverride;
	// struct SLitStaticInstance instance;
	// MAreal result;
	// MAreal dummy;
	// float dX;
	// float dY;
	// float dIcon;
	// float dMap;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal z;
	// unsigned int id;
	// float rV;
	// float gV;
	// float bV;
	// Hand-written from the asm (0x1f7e28)
	int forcedModel = -1;
	float vec[4];
	const float *itemPos = AP_F4(item.position.m_Vector);
	const float *camPos = AP_F4(this->m_camera.position.m_Vector);
	for (int l = 0; l < 4; l++) vec[l] = itemPos[l] - camPos[l];
	vec[1] = 0.0f;
	float dist = __builtin_sqrtf(__builtin_fabsf(((vec[0] * vec[0] + vec[1] * vec[1]) + vec[2] * vec[2]) + vec[3] * vec[3]));
	float theta;
	int type = (int)item.type;
	if (!bZoomed && this->m_minDistance < dist) {
		if (type >= 5) {
			if (type < 7) return;
			if (type < 13 && !(type < 9)) return;
		}
		forcedModel = 15;
		theta = maATan2(vec[0], vec[2]);
		float f = this->m_minDistance / dist;
		for (int l = 0; l < 4; l++) vec[l] = vec[l] * f + camPos[l];
	} else {
		for (int l = 0; l < 4; l++) vec[l] = itemPos[l];
		if (type < 12 && !(type < 9))
			theta = this->m_camera.orientation + 3.1415927f;
		else
			theta = item.orientation;
	}
	if (!bZoomIcon) {
		vec[1] = 0.0f;
	} else if (bZoomed) {
		float zoom = this->m_zoom;
		if (7.0f < zoom) {
			float cx = camPos[0], cz = camPos[2];
			vec[1] = zoom - 7.0f;
			if (item.type == EMapItem_MiniMission) forcedModel = 2;
			float ox = ((cx - vec[0]) * 7.0f) / zoom;
			float oz = ((cz - vec[2]) * 7.0f) / zoom;
			vec[0] = cx - ox;
			vec[2] = cz - oz;
		} else {
			vec[1] = 0.0f;
		}
	} else {
		float cx = camPos[0], cz = camPos[2];
		float zoom = this->m_zoom;
		float ox = (cx - vec[0]) / zoom;
		float oz = (cz - vec[2]) / zoom;
		if (item.type == EMapItem_MiniMission) forcedModel = 2;
		vec[1] = zoom - 1.0f;
		vec[0] = cx - ox;
		vec[2] = cz - oz;
	}
	SLitStaticInstance instance;
	AP_SET4(instance.colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
	instance.hModel.handle_m = 0xcccccccc;
	instance.roomMask = 1;
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	instance.whichSubstance = 0;
	instance.distanceFromCamera = 0.0f;
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	instance.mtxWorldTransform.setZRotation(theta);
	AP_SET4(instance.mtxWorldTransform.m_Matrix.col[3], (-vec[0]) * 0.002f, vec[2] * 0.002f, vec[1], 1.0f);
	AP_SET4(instance.light.vDir.m_Vector, 0.0f, 0.0f, 1.0f, 1.0f);
	AP_SET4(instance.light.vColour.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	mapSetColour(instance.ambColour, 1.0f, 1.0f, 1.0f, 1.0f);
	instance.fAlpha = 1.0f;
	instance.eLOD = LT_HIGH;
	instance.eConfig = (ELightingConfig)0;
	const UMapSubItem &sub = item.subItem;
	bool useIcon = false;
	switch (type) {
	case EMapItem_Player:
		mapSetColour(instance.ambColour, 1.0f, 1.0f, 1.0f, 1.0f);
		instance.hModel.handle_m = 0x350001;
		break;
	case EMapItem_Vehicle:
	case EMapItem_Character:
		if (sub.vehicle.bUseColour)
			mapColourBytes(instance.ambColour, sub.vehicle.r, sub.vehicle.g, sub.vehicle.b, sub.vehicle.a);
		else
			mapSetColour(instance.ambColour, 1.0f, 0.8313726f, 0.16470589f, 1.0f);
		instance.hModel.handle_m = type == EMapItem_Vehicle ? 0x350001 : 0x35000e;
		break;
	case EMapItem_CopCar:
		if ((sub.cop_goon.status & 1) == 0)
			instance.hModel.handle_m = 0x350004;
		else if ((this->m_iCounter & 0x3f) < 0x20)
			instance.hModel.handle_m = 0x350005;
		else
			instance.hModel.handle_m = 0x350006;
		if (sub.cop_goon.status & 2) {
			instance.eLOD = (ELodType)0x82;
			instance.fAlpha = 0.5f;
		}
		break;
	case EMapItem_GoonCar:
		instance.hModel.handle_m = 0x350001;
		mapSetColour(instance.ambColour, 0.9490197f, 0.3803922f, 0.0f, 1.0f);
		break;
	case EMapItem_SafeHouse:
	case EMapItem_VEditGarage:
		instance.hModel.handle_m = type == EMapItem_SafeHouse ? 0x35000a : 0x35000d;
		mapSetColour(instance.ambColour, 0.15686275f, 0.8313726f, 0.16862746f, 1.0f);
		break;
	case EMapItem_Target:
		if (sub.target.bUseColour)
			mapColourBytes(instance.ambColour, sub.target.r, sub.target.g, sub.target.b, sub.target.a);
		else
			mapSetColour(instance.ambColour, 1.0f, 0.8313726f, 0.16470589f, 1.0f);
		useIcon = true;
		break;
	case EMapItem_PlotMission:
		if (sub.mission.bUseColour)
			mapColourBytes(instance.ambColour, sub.mission.r, sub.mission.g, sub.mission.b, sub.mission.a);
		else
			mapSetColour(instance.ambColour, 1.0f, 0.8313726f, 0.16470589f, 1.0f);
		useIcon = true;
		break;
	case EMapItem_MiniMission:
		if (sub.mission.bUseColour)
			mapColourBytes(instance.ambColour, sub.mission.r, sub.mission.g, sub.mission.b, sub.mission.a);
		else
			mapSetColour(instance.ambColour, 1.0f, 0.098039225f, 0.0f, 1.0f);
		useIcon = true;
		break;
	case EMapItem_Positional_Marker:
		if (sub.posmarker.bUseColour)
			mapColourBytes(instance.ambColour, sub.posmarker.r, sub.posmarker.g, sub.posmarker.b, sub.posmarker.a);
		else
			mapSetColour(instance.ambColour, 1.0f, 0.8313726f, 0.16470589f, 1.0f);
		useIcon = true;
		break;
	default:   // Uninitialised, Camera, Network_Portal, Network_Player, out of range: nothing drawn
		return;
	}
	if (useIcon) instance.hModel.handle_m = this->GetModel(sub.target.eMapIcon) | 0x350000;
	if (forcedModel >= 0) instance.hModel.handle_m = (uint32)forcedModel | 0x350000;
	if (bSelected) {
		float *amb = AP_F4(instance.ambColour.m_Vector);
		float h = this->m_highlight;
		for (int l = 0; l < 3; l++) amb[l] = 1.0f - (1.0f - amb[l]) * h;
	}
	((CPS2Viewport *)(piViewport.m_pPointer))->AddStaticInstance(&instance);
}

// 0x1f8800 CMapMarkers::DrawPoly
void CMapMarkers::DrawPoly(struct SGameOverlayGraphic *pSpec, float x, float y, float dir, struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStripInstanceSCT pi;
	// struct SStripVertexSCT poly[4];
	// float texW;
	// float viewW;
	// float texH;
	// float viewH;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// Hand-written from the asm (0x1f8800)
	float cx = (x + 1.0f) * 0.5f;
	float cy = (y + 1.0f) * 0.5f;
	if (!(-0.25f <= cx) || !(cx <= 1.25f) || !(-0.25f <= cy) || !(cy <= 1.25f)) return;
	SStripVertexSCT vertices[4] = {};
	SStripInstanceSCT strip;
	float w = (pSpec->texW * 0.5f) / (this->m_width * 640.0f);
	float h = (pSpec->texH * 0.5f) / (this->m_height * 480.0f);
	float c = vu0_cos(dir);
	float sn = vu0_sin(dir);
	float nw = -w, nh = -h;
	float ws = w * sn, hc = h * c, nws = nw * sn, wc = w * c, hs = h * sn, nhc = nh * c, nwc = nw * c, nhs = nh * sn;
	vertices[0].positionX = cx + (nwc - nhs);
	vertices[0].positionY = cy + (nws + nhc);
	vertices[1].positionX = cx + (wc - nhs);
	vertices[1].positionY = cy + (ws + nhc);
	vertices[2].positionX = cx + (nwc - hs);
	vertices[2].positionY = cy + (nws + hc);
	vertices[3].positionX = cx + (wc - hs);
	vertices[3].positionY = cy + (ws + hc);
	for (int v = 0; v < 4; v++) vertices[v].colour = pSpec->vColour;
	vertices[0].u = pSpec->fU0; vertices[0].v = pSpec->fV0;
	vertices[1].u = pSpec->fU1; vertices[1].v = pSpec->fV0;
	vertices[2].u = pSpec->fU0; vertices[2].v = pSpec->fV1;
	vertices[3].u = pSpec->fU1; vertices[3].v = pSpec->fV1;
	strip.type = (EStripType)0;
	strip.numVertices = 4;
	strip.materialID.handle_m = (uint32)pSpec->texID | 0x3c0000;
	strip.pVertices = vertices;
	((CPS2Viewport *)(piViewport.m_pPointer))->AddStripInstance(&strip);
}

// 0x1f8a18 CMapMarkers::Release
void CMapMarkers::Release() {
                    /* end of inlined section */
  this->m_nItems = 0;
  return;
}

// 0x1f8a20 CMapMarkers::Step
void CMapMarkers::Step() {
  this->m_iCounter = this->m_iCounter + 1;
  return;
}

// 0x1f8a30 CMapMarkers::SetWidthHeight
void CMapMarkers::SetWidthHeight(float w, float h) {
  this->m_height = h;
  this->m_width = w;
  return;
}

// 0x1f8a40 CMapMarkers::SetZoom
void CMapMarkers::SetZoom(float zoom) {
  MAreal maSin2;
  MAreal maCos2;
  
  this->m_zoom = zoom;
  maSin2 = maSin(0.3926991f);
  maCos2 = maCos(0.3926991f);
  this->m_minDistance = (maSin2 / maCos2) * this->m_zoom * 462.5f;
  return;
}

// 0x1f8ab8 CMapMarkers::ResetItems
void CMapMarkers::ResetItems() {
  this->m_nItems = 0;
  return;
}

// 0x1f8ac0 CMapMarkers::GetNumItems
int CMapMarkers::GetNumItems() {
	// locals in the PS2 build (incl. inlined callees):
	// int retv;
  int retv;
  
  retv = this->m_nItems + 1;
  if (this->m_MapMarkerActive != false) {
    retv = this->m_nItems + 2;
  }
  return retv;
}

// 0x1f8ad8 CMapMarkers::AddItem
void CMapMarkers::AddItem(struct SMapItem &item) {
	// Hand-written from the asm (0x1f8ad8)
	switch ((int)item.type) {
	case EMapItem_Uninitialised:
		return;
	case EMapItem_Camera:
		this->m_camera = item;
		return;
	case EMapItem_Player:
		this->m_player = item;
		return;
	default:
		if (this->m_nItems < 32) {
			this->m_sItems[this->m_nItems] = item;
			this->m_nItems = this->m_nItems + 1;
		}
		return;
	}
}

// 0x1f8b88 CMapMarkers::GetItem
bool CMapMarkers::GetItem(struct SMapItem &item) {
	// Hand-written from the asm (0x1f8b88)
	if (item.type == EMapItem_Camera) {
		item = this->m_camera;
		return true;
	}
	if (item.type == EMapItem_Player) {
		item = this->m_player;
		return true;
	}
	return false;
}

// 0x1f8bf8 CMapMarkers::GetItem
bool CMapMarkers::GetItem(int index, struct SMapItem &item) {
	// Hand-written from the asm (0x1f8bf8)
	if (this->m_MapMarkerActive && index == this->m_nItems + 1) {
		item = this->m_MapMarker;
		return true;
	}
	if (index >= 0 && index < this->m_nItems) {
		item = this->m_sItems[index];
		return true;
	}
	if (index == this->m_nItems) {
		item = this->m_player;
		return true;
	}
	return false;
}

// 0x1f8ca0 CMapMarkers::SetSelectedItem
void CMapMarkers::SetSelectedItem(int index) {
	// locals in the PS2 build (incl. inlined callees):
	// int retv;
  int retv;
  
  if (-1 < index) {
    retv = this->m_nItems + 1;
    if (this->m_MapMarkerActive != false) {
      retv = this->m_nItems + 2;
    }
    if (index <= retv) {
      this->m_selectedItem = index;
      return;
    }
  }
  this->m_selectedItem = -1;
  return;
}

// 0x1f8ce0 CMapMarkers::GetGraphic
struct SGameOverlayGraphic *CMapMarkers::GetGraphic(struct COverlays *pOverlays, EOverlayID id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pSpec;
  SGameOverlaySpec *pSpec;
  
  pSpec = pOverlays->GetOverlay(id, 1);
  if (pSpec == nullptr) {
    pSpec = pOverlays->GetOverlay(id, 3);
    if (pSpec == nullptr) {
      pSpec = nullptr;
    }
    else {
      pSpec->enabled = '\0';
    }
  }
  else {
    pSpec->enabled = '\0';
  }
  return (SGameOverlayGraphic *)pSpec;
}

// 0x1f8d40 CMapMarkers::DrawNorth
void CMapMarkers::DrawNorth(struct CAutoPtr_IViewport_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float dir;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// Hand-written from the asm (0x1f8d40)
	if (this->m_pNorth == nullptr) return;
	float a = this->m_camera.orientation - this->m_northDir;
	float sn = vu0_sin(a);
	float c = vu0_cos(a);
	this->DrawPoly(this->m_pNorth, sn * -0.925f, c * 0.925f, 0.0f, piViewport);
}

// 0x1f8dc0 CMapMarkers::GetModel
uint CMapMarkers::GetModel(EMapIcon icon) {
	// Hand-written from the asm (0x1f8dc0): jump table at 0x43ceb0
	switch ((unsigned int)icon) {
	case 1: return 8;
	case 2: return 9;
	case 3: return 10;
	case 4: return 11;
	case 5: return 12;
	case 6: return 13;
	case 7: return 3;
	case 8: return 3;
	default: return 2;   // 0 and out of range
	}
}

