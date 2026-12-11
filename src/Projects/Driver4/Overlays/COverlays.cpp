// STATUS: PORTED untested: 0x1f4d60(PS2 crashed on every random input; reviewed against asm twice) fails: 0x1f4648 DrawOverlay (2 trials: CFontManager::Print arg3 is a random garbage pString pointer PS2 0x2000100 port 0xffffffff, unmappable pointer; tester?; also Print is variadic on PS2 and dpl.h has no varargs)
// bucket: manual   PS2 file: Projects/Driver4/Overlays/COverlays.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/COverlays.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f43c0 COverlays::Initialise
void COverlays::Initialise(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// struct COverlays *pToCopy;
	// struct COverlays *from;
	// struct COverlays *p;
	// struct ITask *from;
  float *pfVar1;
  RI_HFILE iHandle;
  unsigned int _size;
  void *pvVar2;
  long lVar3;
  bool *pbVar4;
  int i;
  
  i = 0x1f;
  this->m_bInitialised = true;
  pbVar4 = this->m_bGroupsEnabled;
  this->m_pOverlays = (SGameOverlaySpec *)0x0;
  pfVar1 = this->m_fGroupAlpha;
  this->m_nOverlays = 0;
  this->m_pChaseArrow = (SGameOverlaySpec *)0x0;
  do {
    *pbVar4 = true;
    i = i + -1;
    *pfVar1 = 1.0f;
    pbVar4 = pbVar4 + 1;
    pfVar1 = pfVar1 + 1;
  } while (-1 < i);
  lVar3 = ((CTextManager *)(_7hamster_g_aSingletons[0xb]))->LoadText((char *)"LANG:TEXT\134OVERLAYS.TXT");
  this->m_hText = (RI_HTEXT)lVar3;
  if (lVar3 != -1) {
    iHandle = fileOpen(szFilename,0);
    this->m_handle = iHandle;
    if (iHandle != -1) {
      _size = fileSize(iHandle);
      this->m_dataSize = _size;
      pvVar2 = memalign_dbg(0x40,_size,(char *)"z:/Projects/Driver4/Overlays/COverlays.cpp",0x4b);
      this->m_pData = pvVar2;
      ((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{(decltype(CAutoPtr_ITask_int_::m_pPointer))(this)});
      this->m_eState = eState_Opened;
    }
  }
  return;
}

static float ov_c(uint32_t u) {
	float f;
	memcpy(&f, &u, 4);
	return f;
}

// 0x1f44d8 COverlays::AreYouDoneYet
bool COverlays::AreYouDoneYet() {
	if (this->m_eState != EState__70_20012__eState_Reading) {
		if ((int)this->m_eState >= 2) {
			if (this->m_eState == EState__70_20012__eState_Idle) {
				return true;
			}
			this->m_eState = EState__70_20012__eState_Idle;
			return true;
		}
		if (this->m_eState != eState_Opened) {
			this->m_eState = EState__70_20012__eState_Idle;
			return true;
		}
		fileRead(this->m_handle, this->m_pData, this->m_dataSize);
		this->m_eState = EState__70_20012__eState_Reading;
	}
	if (fileIsBusy(this->m_handle)) {
		return false;
	}
	fileClose(this->m_handle);
	this->m_handle = -1;
	OVERLAY_HEADER *pHeader = (OVERLAY_HEADER *)this->m_pData;
	if (pHeader->id == 0xf1a690bdu) {
		this->m_nOverlays = pHeader->nOverlays;
		this->m_pOverlays = (SGameOverlaySpec *)((char *)pHeader + pHeader->offsetOverlays);
		if (this->m_nOverlays == 0) {
			this->m_nOverlays = 0;
		} else {
			uint32 i = 0;
			SGameOverlaySpec *pOvl = this->m_pOverlays;
			do {
				uint8 type = pOvl->type;
				if (type == 1 || type == 3) {
					SGameOverlayGraphic *g = (SGameOverlayGraphic *)pOvl;
					g->fW = g->fW * 0.0015625f;
					g->fH = g->fH * 0.0020833334f;
				} else if (type == 2) {
					SGameOverlayText *t = (SGameOverlayText *)pOvl;
					t->specs.textType = this->m_hText;
					t->specs.w = t->specs.w * 0.0015625f;
				} else {
					this->m_nOverlays = 0;
					break;
				}
				i = i + 1;
				pOvl = pOvl + 1;
			} while (i < this->m_nOverlays);
		}
	}
	this->m_eState = EState__70_20012__eState_Idle;
	return true;
}

// 0x1f4648 COverlays::DrawOverlay
void COverlays::DrawOverlay(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct SGameOverlaySpec *pOvl) {
	uint8 type = pOvl->type;
	if (type == 1) {
		SGameOverlayGraphic *g = (SGameOverlayGraphic *)pOvl;
		Sprite sprite;
		SSpriteInstance instance;
		memset(&sprite, 0, sizeof(sprite));
		memset(&instance, 0, sizeof(instance));
		sprite.colour = g->vColour;
		float alpha = this->m_fGroupAlpha[(int16)pOvl->group];
		AP_F4(sprite.colour.m_Vector)[3] = AP_F4(sprite.colour.m_Vector)[3] * alpha;
		sprite.positionX = g->fX;
		sprite.positionY = g->fY;
		sprite.sizeX = g->fW;
		sprite.sizeY = g->fH;
		sprite.topLeftU = g->fU0;
		sprite.topLeftV = g->fV0;
		sprite.bottomRightU = g->fU1;
		sprite.bottomRightV = g->fV1;
		instance.numSprites = type;
		instance.materialID.handle_m = (uint32)g->texID | 0x3c0000u;
		instance.sprites = &sprite;
		instance.whichSubstance = 0;
		piViewport.m_pPointer->AddSpriteInstance(&instance);
	} else if (type == 2) {
		SGameOverlayText *t = (SGameOverlayText *)pOvl;
		CFontManager *fonts = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
		CAutoPtr_IViewport_int_ view;
		view.m_pPointer = piViewport.m_pPointer;
		// PS2: the Print overloads are variadic; the 4 trailing format args (t->args) are passed in registers
		if (t->pString == nullptr) {
			fonts->Print(view, t->specs, (uint32)t->stringID);
		} else {
			fonts->Print(view, t->specs, t->pString);
		}
	} else if (type == 3) {
		SGameOverlayGraphic *g = (SGameOverlayGraphic *)pOvl;
		SStripVertexSCT poly[4];
		SStripInstanceSCT instance;
		memset(poly, 0, sizeof(poly));
		memset(&instance, 0, sizeof(instance));
		this->CalculatePositions(*pOvl, poly);
		float alpha = this->m_fGroupAlpha[(int16)pOvl->group];
		for (int k = 0; k < 4; k++) {
			poly[k].colour = g->vColour;
			AP_F4(poly[k].colour.m_Vector)[3] = AP_F4(poly[k].colour.m_Vector)[3] * alpha;
		}
		poly[0].u = g->fU0;
		poly[0].v = g->fV0;
		poly[1].u = g->fU1;
		poly[1].v = g->fV0;
		poly[2].u = g->fU0;
		poly[2].v = g->fV1;
		poly[3].u = g->fU1;
		poly[3].v = g->fV1;
		instance.type = ST_TRIANGLE;
		instance.numVertices = 4;
		instance.materialID.handle_m = (uint32)g->texID | 0x3c0000u;
		instance.pVertices = poly;
		piViewport.m_pPointer->AddStripInstance(&instance);
	}
}

// column-major 4x4 times vector, VU0 vmulax/vmadday/vmaddaz/vmaddw order
static void ov_xform(const MAm4 &m, const float *v, float *out) {
	for (int j = 0; j < 4; j++) {
		float acc = AP_F4(m.m_Matrix.col[0])[j] * v[0];
		acc = acc + AP_F4(m.m_Matrix.col[1])[j] * v[1];
		acc = acc + AP_F4(m.m_Matrix.col[2])[j] * v[2];
		acc = acc + AP_F4(m.m_Matrix.col[3])[j] * v[3];
		out[j] = acc;
	}
}

// 0x1f48e0 COverlays::DrawChaseCarIndicators
void COverlays::DrawChaseCarIndicators(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	if (this->m_pChaseArrow == nullptr) {
		SGameOverlaySpec *pOvl = nullptr;
		SGameOverlaySpec *cur = this->m_pOverlays;
		for (uint32 i = 0; i < this->m_nOverlays; i++) {
			if (cur->overlayId == 0x53) {
				pOvl = (cur->type == 1) ? cur : nullptr;
				break;
			}
			cur = cur + 1;
		}
		this->m_pChaseArrow = pOvl;
		if (pOvl == nullptr) {
			return;
		}
	}
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player == nullptr) {
		return;
	}
	CCharacter *character = (CCharacter *)player->GetCharacter__c().m_pPointer;
	if (character == nullptr) {
		return;
	}
	if (!character->IsDriving()) {
		return;
	}
	MAv4 posV = player->GetPosition();
	float playerPosition[4];
	memcpy(playerPosition, AP_F4(posV.m_Vector), 16);
	playerPosition[1] = 0.0f;
	MAv4 headV = player->GetHeadingVector();
	const float *h = AP_F4(headV.m_Vector);
	float back[4] = {0.0f - h[0], 0.0f - h[1], 0.0f - h[2], 1.0f - h[3]};
	back[3] = back[3] - 1.0f;
	back[1] = 0.0f;
	float sumsq = back[0] * back[0];
	sumsq = sumsq + back[1] * back[1];
	sumsq = sumsq + back[2] * back[2];
	// PS2 FPU: vrsqrt of 0 clamps to max
	float q = (sumsq == 0.0f) ? 3.4028235e38f : 1.0f / sqrtf(fabsf(sumsq));
	for (int k = 0; k < 4; k++) {
		back[k] = back[k] * q;
	}
	float right[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	right[0] = -back[2];
	right[2] = back[0];
	IFelonyManager *felony = (IFelonyManager *)_7hamster_g_aSingletons[ESingletonType_FelonyManager];
	ICopCarAIManager *copCars = (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
	int i = 0;
	while (i < 3) {
		int next = i + 1;
		if (i != 2) {
			CAutoPtr_const_ICharacter_int_ chr;
			chr.m_pPointer = static_cast<ICharacter *>(character);
			float level = felony->GetFelonyLevel(chr, (AIFelonySystemPatrolCarTypeEnum)i);
			if (level < 0.0001f) {
				i = next;
				continue;
			}
		}
		uint32 count = copCars->GetNumChasePursuers((AIFelonySystemChaseCarTypeEnum)i);
		for (uint32 j = 0; j < count; j++) {
			AIChasePursuerClass *pursuer = copCars->GetChasePursuerPtr(j, (AIFelonySystemChaseCarTypeEnum)i).m_pPointer;
			MAv4 carV = pursuer->GetPursuerPosition();
			float car[4];
			memcpy(car, AP_F4(carV.m_Vector), 16);
			car[1] = 0.0f;
			float d[4];
			for (int k = 0; k < 4; k++) {
				d[k] = car[k] - playerPosition[k];
			}
			float dist2 = d[0] * d[0];
			dist2 = dist2 + d[1] * d[1];
			dist2 = dist2 + d[2] * d[2];
			dist2 = dist2 + d[3] * d[3];
			float dist = sqrtf(fabsf(dist2));
			if (90.0f < dist) {
				continue;
			}
			// PS2 FPU: division by zero clamps to max
			float inv = (dist == 0.0f) ? 3.4028235e38f : 1.0f / dist;
			float dir[4];
			for (int k = 0; k < 4; k++) {
				dir[k] = d[k] * inv;
			}
			float front = dir[0] * back[0];
			front = front + dir[1] * back[1];
			front = front + dir[2] * back[2];
			front = front + dir[3] * back[3];
			if (front < 0.6f) {
				continue;
			}
			float alpha = 1.0f - (dist - 5.0f) * ov_c(0x3c40c0c1);
			float rdot = dir[0] * right[0];
			rdot = rdot + dir[1] * right[1];
			rdot = rdot + dir[2] * right[2];
			rdot = rdot + dir[3] * right[3];
			float posX = ov_c(0x3eeb851f) - rdot * 0.5f;
			if (1.0f < alpha) {
				alpha = 1.0f;
			}
			Sprite sprite;
			SSpriteInstance instance;
			memset(&sprite, 0, sizeof(sprite));
			memset(&instance, 0, sizeof(instance));
			AP_SET4(sprite.colour.m_Vector, ov_c(0x3f666666), 0.0f, 0.0f, alpha);
			sprite.positionX = posX;
			sprite.positionY = ov_c(0x3f666666);
			sprite.sizeX = ov_c(0x3da3d70a);
			sprite.sizeY = ov_c(0x3da3d70a);
			sprite.topLeftU = 0.0f;
			sprite.topLeftV = 0.0f;
			sprite.bottomRightU = 1.0f;
			sprite.bottomRightV = 1.0f;
			instance.numSprites = 1;
			instance.materialID.handle_m = (uint32)((SGameOverlayGraphic *)this->m_pChaseArrow)->texID | 0x3c0000u;
			instance.sprites = &sprite;
			instance.whichSubstance = 0;
			piViewport.m_pPointer->AddSpriteInstance(&instance);
		}
		i = next;
	}
}

// 0x1f4d60 COverlays::CalculatePositions
void COverlays::CalculatePositions(struct SGameOverlaySpec &overlay, struct SStripVertexSCT *pVerts) {
	SGameOverlayGraphic *g = (SGameOverlayGraphic *)&overlay;
	MAm4 mat;
	AP_SET4(mat.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(mat.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(mat.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(mat.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	COverlays__CalculatePositions__rot = COverlays__CalculatePositions__rot + ov_c(0x3c23d70a);
	mat.setYRotation(COverlays__CalculatePositions__rot);
	float cx = (float)(int)g->centreX;
	float cy = (float)(int)g->centreY;
	float negx = -cx;
	float negy = -cy;
	float sx = cx * 0.0015625f;
	float sy = cy * 0.0020833334f;
	float xs[4] = {negx, negx + g->texW, negx, negx + g->texW};
	float zs[4] = {negy, negy, negy + g->texH, negy + g->texH};
	for (int k = 0; k < 4; k++) {
		float in[4] = {xs[k], 0.0f, zs[k], 1.0f};
		float v[4];
		ov_xform(mat, in, v);
		float px = g->fX + sx;
		px = px + v[0] * 0.0015625f;
		float py = g->fY + sy;
		py = py + v[2] * 0.0020833334f;
		pVerts[k].positionX = px;
		pVerts[k].positionY = py;
	}
}

// 0x1f50e8 COverlays::COverlays
COverlays::COverlays() {
                    /* end of inlined section */
  this->m_bInitialised = false;
}

// 0x1f5100 COverlays::~COverlays
COverlays::~COverlays() {

  return;
}

// 0x1f5130 COverlays::Release
void COverlays::Release() {
	if (this->m_bInitialised != false) {
		if (this->m_hText != -1) {
			((ITextManager *)_7hamster_g_aSingletons[0xb])->UnloadText(this->m_hText);
			this->m_hText = -1;
		}
		if (this->m_pData == nullptr) {
			this->m_bInitialised = false;
		} else {
			free_dbg(this->m_pData);
			this->m_pData = nullptr;
			this->m_bInitialised = false;
		}
	}
}

// 0x1f51a8 COverlays::GetOverlay
struct SGameOverlaySpec *COverlays::GetOverlay(int id, int type) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pOvl;
	// uint32 i;
  SGameOverlaySpec *pOvl;
  uint i;
  
  i = 0;
  if (-1 < (long)id) {
    pOvl = this->m_pOverlays;
    for (; i < this->m_nOverlays; i = i + 1) {
      if ((long)(short)pOvl->overlayId == (long)id) {
        if ((type == -1) || ((uint)pOvl->type == type)) {
          return pOvl;
        }
        return nullptr;
      }
      pOvl = pOvl + 1;
    }
  }
  return nullptr;
}

// 0x1f5208 COverlays::GetOverlayGraphic
struct SGameOverlayGraphic *COverlays::GetOverlayGraphic(int id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pSpec;
	// int id;
	// struct SGameOverlaySpec *pOvl;
	// uint32 i;
  uint uVar1;
  uint uVar2;
  SGameOverlaySpec *pSVar3;
  
  if (-1 < (long)id) {
    uVar2 = 0;
    pSVar3 = this->m_pOverlays;
    uVar1 = this->m_nOverlays;
    while (uVar1 != 0) {
      if ((long)(short)pSVar3->overlayId == (long)id) {
        if (pSVar3->type == '\x01') {
          return (SGameOverlayGraphic *)pSVar3;
        }
        return nullptr;
      }
      uVar2 = uVar2 + 1;
      pSVar3 = pSVar3 + 1;
      uVar1 = (uint)(uVar2 < this->m_nOverlays);
    }
  }
  return nullptr;
}

// 0x1f5260 COverlays::GetOverlayText
struct SGameOverlayText *COverlays::GetOverlayText(int id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pSpec;
	// int id;
	// struct SGameOverlaySpec *pOvl;
	// uint32 i;
  uint uVar1;
  uint uVar2;
  SGameOverlaySpec *pSVar3;
  
  if (-1 < (long)id) {
    uVar2 = 0;
    pSVar3 = this->m_pOverlays;
    uVar1 = this->m_nOverlays;
    while (uVar1 != 0) {
      if ((long)(short)pSVar3->overlayId == (long)id) {
        if (pSVar3->type == '\x02') {
          return (SGameOverlayText *)pSVar3;
        }
        return nullptr;
      }
      uVar2 = uVar2 + 1;
      pSVar3 = pSVar3 + 1;
      uVar1 = (uint)(uVar2 < this->m_nOverlays);
    }
  }
  return nullptr;
}

// 0x1f52c8 COverlays::EnableGroup
void COverlays::EnableGroup(int group, bool enabled) {
  this->m_bGroupsEnabled[group] = enabled;
  return;
}

// 0x1f52d8 COverlays::SetGroupAlpha
void COverlays::SetGroupAlpha(int group, float alpha) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal y;
  float y;
  
  y = BITCAST(float,BITCAST(int,alpha) * (uint)(alpha < 1.0f) | (uint)(alpha >= 1.0f) * 0x3f800000 );
  this->m_fGroupAlpha[group] = BITCAST(float,BITCAST(int,y) * (uint)(0.0f < y));
  return;
}

// 0x1f5300 COverlays::Draw
void COverlays::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SGameOverlaySpec *pOvl;
	// uint32 i;
  uint uVar1;
  int16 *piVar2;
  SGameOverlaySpec *pOvl;
  uint uVar3;
  
  uVar3 = 0;
  pOvl = this->m_pOverlays;
  if (this->m_nOverlays != 0) {
    piVar2 = &pOvl->group;
    do {
      if (*(uint8 *)(piVar2 + -1) == '\0') {
        uVar1 = this->m_nOverlays;
      }
      else {
        if (this->m_bGroupsEnabled[(short)*piVar2] != false) {
          this->DrawOverlay(piViewport, pOvl);
        }
        uVar1 = this->m_nOverlays;
      }
      uVar3 = uVar3 + 1;
      piVar2 = piVar2 + 0x38;
      pOvl = pOvl + 1;
    } while (uVar3 < uVar1);
  }
  this->DrawChaseCarIndicators(piViewport);
  return;
}

