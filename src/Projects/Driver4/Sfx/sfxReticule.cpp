// STATUS: PORTED untested: 0x20fe08(PS2 hangs on random input; reviewed vs asm twice)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/sfxReticule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxReticule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x20fe08 CSfxReticule::Initialise
void CSfxReticule::Initialise() {
	this->m_RuntimeTris = ((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->CreateRuntimeModelModule((EStripType)3, 1, 0x90,
		PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(0x3b000e)});
	for (int i = 0; i < 6; i++) {
		this->m_a_Reticules[i].eState = eIdle;
		this->m_a_Reticules[i].fAlpha = 0.0f;
		this->m_a_Reticules[i].fAngle = 0.0f;
		this->m_a_Reticules[i].fTimer = 0.0f;
		this->m_a_Reticules[i].fRadius = 8.0f;
		this->m_a_Reticules[i].p_target.m_pPointer = nullptr;
	}
	this->m_iCurrentReticule = 0;
	this->m_bRenderingEnabled = true;
	this->m_iNextReticule = 0;
	this->m_fAccuracy = 0.0f;
}

// 0x20feb8 CSfxReticule::Draw
void CSfxReticule::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStripVertexPNTC *pVertexList;
	// struct MAm4 matCameraToworld;
	// struct MAm4 matCameraToworldI;
	// struct MAv4 vecZ;
	// unsigned int uiNumVertsSet;
	// uint128_t t1;
	// uint128_t t2;
	// int iReticule;
	// EReticuleState &__x;
	// struct MAv4 vecCentre;
	// float fScale;
	// float fRadius;
	// float fAngle;
	// float fAlpha;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// int i;
	// struct MAv4 a_vecVerts[4];
	// struct MAv4 a_vecVertsLocal[4];
	// struct MAm4 matRotX;
	// struct MAm4 matIdent;
	// Hand-written from the asm (0x20feb8).
	if (!this->m_bRenderingEnabled)
		return;
	int numVerts = 0;
	struct SStripVertexPNTC *vertex = this->m_RuntimeTris.m_pPointer->GetVertexPointer();
	struct MAm4 matCameraToworld = ((CPS2Viewport *)piViewport.m_pPointer)->GetCameraToWorldTransform();
	struct MAm4 matCameraToworldI;
	matCameraToworldI.invertRotateTranslate(matCameraToworld);
	float camRight[4], camUp[4], camZ[4];
	memcpy(camRight, AP_F4(matCameraToworld.m_Matrix.col[0]), sizeof camRight);
	memcpy(camUp, AP_F4(matCameraToworld.m_Matrix.col[1]), sizeof camUp);
	memcpy(camZ, AP_F4(matCameraToworld.m_Matrix.col[2]), sizeof camZ);
	const float a = BITCAST(float, 0x3ea3d70au), b = BITCAST(float, 0x3e051eb8u), c = BITCAST(float, 0x3ee66666u);   // 0.32, 0.13, 0.45
	const float localCorner[4][4] = {{-a, b, 0.0f, 1.0f}, {a, b, 0.0f, 1.0f}, {a, c, 0.0f, 1.0f}, {-a, c, 0.0f, 1.0f}};
	float camPos[4];
	{
		struct MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
		memcpy(camPos, AP_F4(cameraMatrix.m_Matrix.col[3]), sizeof camPos);
	}
	for (int i = 0; i < 6; i++) {
		struct Reticule &reticule = this->m_a_Reticules[i];
		if ((int)reticule.eState == eIdle)
			continue;
		float scale = 1.0f;
		float pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		if ((int)reticule.eState == eRelease) {
			scale = reticule.fScaleForRelease;
			memcpy(pos, AP_F4(reticule.vecPosForRelease.m_Vector), sizeof pos);
		} else if (reticule.p_target.m_pPointer->IsValid()) {
			struct MAv4 targetPos = reticule.p_target.m_pPointer->GetPosition();
			memcpy(pos, AP_F4(targetPos.m_Vector), sizeof pos);
			scale = reticule.p_target.m_pPointer->GetScale();
		}
		float toCamera[4];
		for (int l = 0; l < 4; l++)
			toCamera[l] = camPos[l] - pos[l];
		float distanceSquared = toCamera[0] * toCamera[0] + toCamera[1] * toCamera[1] + toCamera[2] * toCamera[2] + toCamera[3] * toCamera[3];
		float q = 1.0f / sqrtf(distanceSquared);   // vrsqrt
		float direction[4];
		for (int l = 0; l < 4; l++)
			direction[l] = toCamera[l] * q;
		float alpha = reticule.fAlpha;
		float radius = reticule.fRadius;
		float theta = reticule.fAngle;
		float distance = sqrtf(distanceSquared);
		if (distance - scale < 4.5f)
			scale = distance - 4.5f;
		float centre[4];
		for (int l = 0; l < 4; l++)
			centre[l] = pos[l] + direction[l] * scale;
		for (int arm = 0; arm < 3; arm++) {
			numVerts += 6;
			struct MAm4 matRotX;
			matRotX.setZRotation(theta);
			const float *r0 = AP_F4(matRotX.m_Matrix.col[0]), *r1 = AP_F4(matRotX.m_Matrix.col[1]);
			const float *r2 = AP_F4(matRotX.m_Matrix.col[2]), *r3 = AP_F4(matRotX.m_Matrix.col[3]);
			float a_vecVerts[4][4];
			for (int v = 0; v < 4; v++) {
				const float *lc = localCorner[v];
				float local[4];
				for (int l = 0; l < 4; l++)
					local[l] = r0[l] * lc[0] + r1[l] * lc[1] + r2[l] * lc[2] + r3[l] * lc[3];
				for (int l = 0; l < 4; l++)
					a_vecVerts[v][l] = centre[l] + ((camRight[l] * local[0] + camUp[l] * local[1]) * radius) * 1.5f;
			}
			static const int cornerOfVertex[6] = {0, 1, 2, 0, 2, 3};
			static const float uvOfVertex[6][2] = {{1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, 1.0f}, {0.0f, 0.0f}};
			for (int v = 0; v < 6; v++) {
				for (int l = 0; l < 3; l++)
					vertex[v].pos[l] = a_vecVerts[cornerOfVertex[v]][l];
				vertex[v].uv[0] = uvOfVertex[v][0];
				vertex[v].uv[1] = uvOfVertex[v][1];
			}
			for (int v = 0; v < 6; v++) {
				vertex[v].normal[0] = camZ[0];
				vertex[v].normal[1] = camZ[1];
				vertex[v].normal[2] = camZ[2];
				vertex[v].colour[3] = alpha;
				if ((unsigned int)((int)reticule.eState - 4) < 2u) {
					if (arm != 0) {
						vertex[v].colour[0] = 0.5f;
						vertex[v].colour[1] = 0.5f;
						vertex[v].colour[2] = 0.5f;
					} else {
						vertex[v].colour[0] = 1.0f;
						vertex[v].colour[2] = 0.0f;
						vertex[v].colour[1] = 1.0f - this->m_fAccuracy;
					}
				} else {
					vertex[v].colour[0] = 1.0f;
					vertex[v].colour[2] = 0.0f;
					vertex[v].colour[1] = 1.0f - this->m_fAccuracy;
					if (this->m_fSaturation < 1.0f)
						vertex[v].colour[3] = alpha * this->m_fSaturation;
				}
			}
			vertex += 6;
			theta = theta + BITCAST(float, 0x40060f05u);   // 2.0947
		}
	}
	if (numVerts == 0)
		return;
	this->m_RuntimeTris.m_pPointer->UpdateModel(0, numVerts);
	struct MAm4 identity;
	AP_SET4(identity.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(identity.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(identity.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(identity.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_RuntimeTris.m_pPointer->DrawModel(0, &identity, piViewport, 0);
}

// 0x2105c8 CSfxReticule::Step
void CSfxReticule::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float fT;
	// int i;
	const float step = BITCAST(float, 0x3c888889u);   // 1/60
	for (int i = 0; i < 6; i++) {
		struct Reticule &reticule = this->m_a_Reticules[i];
		if ((unsigned int)reticule.eState < 2u && !reticule.p_target.m_pPointer->IsValid())
			reticule.eState = eRelease;
		switch ((int)reticule.eState) {
		case eAttack: {
			reticule.fTimer = reticule.fTimer + BITCAST(float, 0x3cf5c28fu);   // 0.03
			if (1.0f <= reticule.fTimer) {
				reticule.fTimer = 1.0f;
				reticule.eState = eSustain;
			}
			float t = reticule.fTimer;
			reticule.fAlpha = t;
			reticule.fAngle = reticule.fAngle + step;
			reticule.fRadius = (1.0f - t) * 8.0f + t;
			reticule.vecPosForRelease = reticule.p_target.m_pPointer->GetPosition();
			reticule.fScaleForRelease = reticule.p_target.m_pPointer->GetScale();
			break;
		}
		case eSustain:
			reticule.fRadius = 1.0f;
			reticule.fAlpha = 1.0f;
			reticule.fAngle = reticule.fAngle + step;
			reticule.vecPosForRelease = reticule.p_target.m_pPointer->GetPosition();
			reticule.fScaleForRelease = reticule.p_target.m_pPointer->GetScale();
			break;
		case eRelease: {
			reticule.fTimer = reticule.fTimer - BITCAST(float, 0x3d4ccccdu);   // 0.05
			if (reticule.fTimer <= 0.0f) {
				reticule.fTimer = 0.0f;
				reticule.eState = eIdle;
			}
			float t = reticule.fTimer;
			reticule.fAlpha = t;
			reticule.fAngle = reticule.fAngle + step;
			reticule.fRadius = (1.0f - t) * 8.0f + t;
			break;
		}
		case eLeftOption:
		case eRightOption:
			reticule.fRadius = 1.0f;
			reticule.fAngle = (int)reticule.eState == eLeftOption ? BITCAST(float, 0x3fc91687u) : BITCAST(float, 0x4096d0e5u);   // 1.571 / 4.713
			reticule.fAlpha = 1.0f;
			this->m_a_Reticules[this->m_iNextReticule].fRadius = 12.0f;
			break;
		default:
			break;
		}
	}
}

// 0x210838 CSfxReticule::NewTarget
void CSfxReticule::NewTarget(struct CAutoPtr_CTarget_int_ p_target) {
  int iNextReticule;
  MAv4 position;
  float scale;
  
  this->m_a_Reticules[this->m_iNextReticule].eState = eAttack;
  this->m_a_Reticules[this->m_iNextReticule].fTimer = 0.0f;
  this->m_a_Reticules[this->m_iNextReticule].fRadius = 8.0f;
  this->m_a_Reticules[this->m_iNextReticule].fAlpha = 0.0f;
  this->m_a_Reticules[this->m_iNextReticule].fAngle = 0.0f;
  this->m_a_Reticules[this->m_iNextReticule].p_target.m_pPointer = p_target.m_pPointer;
  iNextReticule = this->m_iNextReticule;
  position = ((CTarget *)(p_target.m_pPointer))->GetPosition();
  AP_COPY4(this->m_a_Reticules[iNextReticule].vecPosForRelease.m_Vector, position.m_Vector);
  scale = ((CTarget *)(p_target.m_pPointer))->GetScale();
  this->m_a_Reticules[this->m_iNextReticule].fScaleForRelease = scale;
  this->m_iCurrentReticule = this->m_iNextReticule;
  this->m_iNextReticule = this->m_iNextReticule + 1U & 3;
  this->SetSaturation(1.0f);
  return;
}

// 0x210938 CSfxReticule::CSfxReticule
CSfxReticule::CSfxReticule() {
  bool bVar1;
  int iVar2;
  
                    /* end of inlined section */
  iVar2 = 4;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
}

// 0x210968 CSfxReticule::~CSfxReticule
CSfxReticule::~CSfxReticule() {
  this->Shutdown();
  return;
}

// 0x2109b0 CSfxReticule::Shutdown
void CSfxReticule::Shutdown() {
	((CRuntimeModelManager *)(_7hamster_g_aSingletons[6]))->DeleteRuntimeModelModule(this->m_RuntimeTris);
}

// 0x2109e8 CSfxReticule::Invalidate
void CSfxReticule::Invalidate() {
	for (int i = 0; i < 4; i++) {
		if ((unsigned int)this->m_a_Reticules[i].eState < 2u)
			this->m_a_Reticules[i].eState = eRelease;
	}
}

// 0x210a20 CSfxReticule::SetOptionalTargets
void CSfxReticule::SetOptionalTargets(struct CAutoPtr_CTarget_int_ p_targetLeft, struct CAutoPtr_CTarget_int_ p_targetRight) {
  EReticuleState EVar1;
  
  EVar1 = eLeftOption;
  if (p_targetLeft.m_pPointer == nullptr) {
    EVar1 = eIdle;
  }
  else {
    this->m_a_Reticules[4].p_target.m_pPointer = p_targetLeft.m_pPointer;
  }
  this->m_a_Reticules[4].eState = EVar1;
  if (p_targetRight.m_pPointer == nullptr) {
    this->m_a_Reticules[5].eState = eIdle;
    return;
  }
  this->m_a_Reticules[5].p_target.m_pPointer = p_targetRight.m_pPointer;
  this->m_a_Reticules[5].eState = eRightOption;
  return;
}

// 0x210a58 CSfxReticule::SetAccuracy
void CSfxReticule::SetAccuracy(float fAccuracy) {
  this->m_fAccuracy = fAccuracy;
  return;
}

// 0x210a60 CSfxReticule::SetSaturation
void CSfxReticule::SetSaturation(float fSaturation) {
  this->m_fSaturation = fSaturation;
  return;
}

