// STATUS: PORTED untested: 0x2c72e0(PS2 crashes on random self) | untested asm-reviewed line by line 2026-12-12
// note (retest 2026-12-11, ticked per policy): SetAmbientLight port crash 8/40 = garbage actualViewport_m / tester setup crash (CMovie ctor RPC); the body is the one-line forward the asm does
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Viewport.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/PS2/CPS2Viewport.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <alloca.h>

// 0x2c4ec8 CPS2Viewport::SetCameraToWorldTransform
void CPS2Viewport::SetCameraToWorldTransform(struct MAm4 &mtxCamera) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 worldToCamera;
	auto *mtxCamera__p = &mtxCamera;
  float fVar1;
  float fVar2;
  float fVar3;
  MAm4 worldToCamera;
  
                    /* end of inlined section */
  fVar1 = AP_F4((mtxCamera__p->m_Matrix).col[0])[1];
  fVar2 = AP_F4((mtxCamera__p->m_Matrix).col[0])[2];
  fVar3 = AP_F4((mtxCamera__p->m_Matrix).col[0])[3];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[0])[0] = AP_F4((mtxCamera__p->m_Matrix).col[0])[0];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((mtxCamera__p->m_Matrix).col[1])[1];
  fVar2 = AP_F4((mtxCamera__p->m_Matrix).col[1])[2];
  fVar3 = AP_F4((mtxCamera__p->m_Matrix).col[1])[3];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[1])[0] = AP_F4((mtxCamera__p->m_Matrix).col[1])[0];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((mtxCamera__p->m_Matrix).col[2])[1];
  fVar2 = AP_F4((mtxCamera__p->m_Matrix).col[2])[2];
  fVar3 = AP_F4((mtxCamera__p->m_Matrix).col[2])[3];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[2])[0] = AP_F4((mtxCamera__p->m_Matrix).col[2])[0];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((mtxCamera__p->m_Matrix).col[3])[1];
  fVar2 = AP_F4((mtxCamera__p->m_Matrix).col[3])[2];
  fVar3 = AP_F4((mtxCamera__p->m_Matrix).col[3])[3];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[3])[0] = AP_F4((mtxCamera__p->m_Matrix).col[3])[0];
  AP_F4((this->cameraToWorld_m).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->cameraToWorld_m).m_Matrix.col[3])[3] = fVar3;
  AP_F4(worldToCamera.m_Matrix.col[0])[0] = 0.0f - AP_F4((mtxCamera__p->m_Matrix).col[0])[0];
  AP_F4(worldToCamera.m_Matrix.col[0])[1] = 0.0f - AP_F4((mtxCamera__p->m_Matrix).col[0])[1];
  AP_F4(worldToCamera.m_Matrix.col[0])[2] = 0.0f - AP_F4((mtxCamera__p->m_Matrix).col[0])[2];
  AP_F4(worldToCamera.m_Matrix.col[2])[0] = 0.0f - AP_F4((mtxCamera__p->m_Matrix).col[2])[0];
  AP_F4(worldToCamera.m_Matrix.col[2])[1] = 0.0f - AP_F4((mtxCamera__p->m_Matrix).col[2])[1];
  AP_F4(worldToCamera.m_Matrix.col[2])[2] = 0.0f - AP_F4((mtxCamera__p->m_Matrix).col[2])[2];
  AP_F4(worldToCamera.m_Matrix.col[0])[3] = (1.0f - AP_F4((mtxCamera__p->m_Matrix).col[0])[3]) - 1.0f;
  AP_F4(worldToCamera.m_Matrix.col[3])[0] = AP_F4((mtxCamera__p->m_Matrix).col[3])[0];
  AP_F4(worldToCamera.m_Matrix.col[3])[1] = AP_F4((mtxCamera__p->m_Matrix).col[3])[1];
  AP_F4(worldToCamera.m_Matrix.col[3])[2] = AP_F4((mtxCamera__p->m_Matrix).col[3])[2];
  AP_F4(worldToCamera.m_Matrix.col[3])[3] = AP_F4((mtxCamera__p->m_Matrix).col[3])[3];
  AP_F4(worldToCamera.m_Matrix.col[1])[0] = AP_F4((mtxCamera__p->m_Matrix).col[1])[0];
  AP_F4(worldToCamera.m_Matrix.col[1])[1] = AP_F4((mtxCamera__p->m_Matrix).col[1])[1];
  AP_F4(worldToCamera.m_Matrix.col[1])[2] = AP_F4((mtxCamera__p->m_Matrix).col[1])[2];
  AP_F4(worldToCamera.m_Matrix.col[1])[3] = AP_F4((mtxCamera__p->m_Matrix).col[1])[3];
  AP_F4(worldToCamera.m_Matrix.col[2])[3] = (1.0f - AP_F4((mtxCamera__p->m_Matrix).col[2])[3]) - 1.0f;
  ((MAm4 *)(&worldToCamera))->MAm4::invertRotateTranslate(worldToCamera);
  ((PS2Viewport *)(this->actualViewport_m))->PS2Viewport::setWorldToCamera(worldToCamera);
  return;
}

// 0x2c4f68 CPS2Viewport::AddLinearMorphInstance
bool CPS2Viewport::AddLinearMorphInstance(struct SLinearMorphInstances *pInstances) {
	// locals in the PS2 build (incl. inlined callees):
	// bool result;
	// struct SLinearMorphInstance lmInstance;
	// uint128_t t1;
	// uint128_t t2;
	// int i;
	struct SLinearMorphInstance lmInstance;
	bool result = true;
	for (int i = 0; i < pInstances->nNumInstances; i++) {
		struct SBatchedLinearMorphInstance &batched = pInstances->pBatchedInstances[i];
		// copy of the SLinearMorphInstance part (0x80 bytes); overwrites the defaults set before the loop
		*(struct SLinearMorphInstance *)&lmInstance = batched;
		if (batched.nTransformIndex != -1) {
			lmInstance.mtxWorldTransform = pInstances->pObject2WorldTransforms[batched.nTransformIndex];
		}
		bool added = this->actualViewport_m->addCarInstance(&lmInstance, false);
		result = result && added;
	}
	return result;
}

// 0x2c50a8 CPS2Viewport::AddLinearMorphInstance
bool CPS2Viewport::AddLinearMorphInstance(struct SLitLinearMorphInstances *pInstances) {
	// locals in the PS2 build (incl. inlined callees):
	// bool result;
	// struct SLitLinearMorphInstance lmInstance;
	// uint128_t t2;
	// uint128_t t1;
	// int i;
	struct SLitLinearMorphInstance lmInstance;
	lmInstance.ambColour = pInstances->ambColour;
	lmInstance.light = pInstances->light;
	lmInstance.eConfig = pInstances->eConfig;
	bool result = true;
	for (int i = 0; i < pInstances->nNumInstances; i++) {
		struct SBatchedLinearMorphInstance &batched = pInstances->pBatchedInstances[i];
		// copy of the SLinearMorphInstance part (0x80 bytes); overwrites the defaults set before the loop
		*(struct SLinearMorphInstance *)&lmInstance = batched;
		if (batched.nTransformIndex != -1) {
			lmInstance.mtxWorldTransform = pInstances->pObject2WorldTransforms[batched.nTransformIndex];
		}
		bool added = this->actualViewport_m->addCarInstance(&lmInstance, true);
		result = result && added;
	}
	return result;
}

// 0x2c5210 CPS2Viewport::AddLinearMorphInstance
bool CPS2Viewport::AddLinearMorphInstance(struct SMultiLightLinearMorphInstances *pInstances) {
	// locals in the PS2 build (incl. inlined callees):
	// bool result;
	// struct SLitLinearMorphInstance lmInstance;
	// uint128_t t2;
	// uint128_t t1;
	// int i;
	// int lindex;
	struct SLitLinearMorphInstance lmInstance;
	bool result = true;
	for (int i = 0; i < pInstances->nNumInstances; i++) {
		struct SBatchedLinearMorphInstance &batched = pInstances->pBatchedInstances[i];
		// copy of the SLinearMorphInstance part (0x80 bytes); overwrites the defaults set before the loop
		*(struct SLinearMorphInstance *)&lmInstance = batched;
		if (batched.nTransformIndex != -1) {
			lmInstance.mtxWorldTransform = pInstances->pObject2WorldTransforms[batched.nTransformIndex];
		}
		struct sLight &l = pInstances->pLights[batched.nLightIndex];
		lmInstance.ambColour = l.ambColour;
		lmInstance.light = l.light;
		lmInstance.eConfig = l.eConfig;
		bool added = this->actualViewport_m->addCarInstance(&lmInstance, true);
		result = result && added;
	}
	return result;
}

// 0x2c5390 CPS2Viewport::AddStripInstance
void CPS2Viewport::AddStripInstance(struct SStripInstanceSCT *pInstance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2StripInstance screenInstance;
	// struct PS2StripVertex *vertices;
	// unsigned int i;
	struct PS2StripInstance screenInstance;
	if (pInstance->type == ST_TRIANGLE) {
		screenInstance.stripType = ST_TRIANGLE;
	}
	else if (pInstance->type == ST_TRIANGLE_LIST) {
		screenInstance.stripType = ST_LINE;
	}
	else {
		return;
	}
	unsigned int n = pInstance->numVertices;
	screenInstance.materialID = pInstance->materialID;
	// vertices live on the stack (the PS2 grows the frame by n * 0x30)
	struct PS2StripVertex *vertices = (struct PS2StripVertex *)alloca(n * sizeof(struct PS2StripVertex) + 1);
	for (unsigned int i = 0; i < n; i++) {
		struct SStripVertexSCT &in = pInstance->pVertices[i];
		vertices[i].positionX = in.positionX;
		vertices[i].positionZ = 0xffffff;
		vertices[i].positionY = in.positionY;
		vertices[i].colour = in.colour;
		vertices[i].u = in.u;
		vertices[i].v = in.v;
	}
	screenInstance.vertices = vertices;
	screenInstance.numVertices = pInstance->numVertices;
	this->actualViewport_m->addStrips(&screenInstance);
}

// 0x2c6e38 CPS2Viewport::CPS2Viewport
CPS2Viewport::CPS2Viewport() {
                    /* end of inlined section */
  this->actualViewport_m = nullptr;
}

// 0x2c6e48 CPS2Viewport::~CPS2Viewport
CPS2Viewport::~CPS2Viewport() {
  this->actualViewport_m = nullptr;
  return;
}

// 0x2c6e80 CPS2Viewport::SetViewportSize
void CPS2Viewport::SetViewportSize(float fWidth, float fHeight) {
  ((PS2Viewport *)(this->actualViewport_m))->setViewportSize(fWidth, fHeight);
  return;
}

// 0x2c6eb0 CPS2Viewport::SetViewportPosition
void CPS2Viewport::SetViewportPosition(float fX, float fY) {
  ((PS2Viewport *)(this->actualViewport_m))->setViewportPosition(fX, fY);
  return;
}

// 0x2c6ed0 CPS2Viewport::GetFOV
float CPS2Viewport::GetFOV() {
  return this->actualViewport_m->fieldOfView_m;
}

// 0x2c6ee0 CPS2Viewport::SetFOV
void CPS2Viewport::SetFOV(float fFOV) {
  ((PS2Viewport *)(this->actualViewport_m))->setFieldOfView(fFOV);
  return;
}

// 0x2c6f00 CPS2Viewport::GetAspectRatio
float CPS2Viewport::GetAspectRatio() {
  return this->actualViewport_m->aspectRatio_m;
}

// 0x2c6f10 CPS2Viewport::SetAspectRatio
void CPS2Viewport::SetAspectRatio(float fAspect) {
  this->actualViewport_m->aspectRatio_m = fAspect;
  return;
}

// 0x2c6f20 CPS2Viewport::SetLightingConfig
void CPS2Viewport::SetLightingConfig(ELightingConfig eConfig) {
  return;
}

// 0x2c6f28 CPS2Viewport::SetAmbientLight
void CPS2Viewport::SetAmbientLight(struct MAv4 *ambient) {
  ((PS2Viewport *)(this->actualViewport_m))->setAmbientLight(*ambient);
  return;
}

// 0x2c6f48 CPS2Viewport::SetDirectionalLight
void CPS2Viewport::SetDirectionalLight(struct SDirLight *sun, struct SDirLight *shadow) {
  PS2Viewport *pPVar1;
  MAv4 direction;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  fVar9 = 1.0f;
  fVar8 = 0.0f;
  fVar7 = 0.0f;
  fVar6 = 0.0f;
  AP_F4(direction.m_Vector)[1] = 0.0f - AP_F4((sun->vDir).m_Vector)[1];
  AP_F4(direction.m_Vector)[0] = 0.0f - AP_F4((sun->vDir).m_Vector)[0];
  AP_F4(direction.m_Vector)[2] = 0.0f - AP_F4((sun->vDir).m_Vector)[2];
  AP_F4(direction.m_Vector)[3] = (1.0f - AP_F4((sun->vDir).m_Vector)[3]) - 1.0f;
  ((PS2Viewport *)(this->actualViewport_m))->PS2Viewport::setDirectionalLight(0, direction, AP_VEC<MAv4>(*&(sun->vColour).m_Vector));
  if (shadow == (SDirLight *)0x0) {
    fVar2 = AP_F4((sun->vDir).m_Vector)[0];
    fVar3 = AP_F4((sun->vDir).m_Vector)[1];
    fVar4 = AP_F4((sun->vDir).m_Vector)[2];
    fVar5 = AP_F4((sun->vDir).m_Vector)[3];
  }
  else {
    fVar2 = AP_F4((shadow->vDir).m_Vector)[0];
    fVar3 = AP_F4((shadow->vDir).m_Vector)[1];
    fVar4 = AP_F4((shadow->vDir).m_Vector)[2];
    fVar5 = AP_F4((shadow->vDir).m_Vector)[3];
  }
  pPVar1 = this->actualViewport_m;
  AP_F4((pPVar1->shadowDirection_m).m_Vector)[0] = fVar6 - fVar2;
  AP_F4((pPVar1->shadowDirection_m).m_Vector)[1] = fVar7 - fVar3;
  AP_F4((pPVar1->shadowDirection_m).m_Vector)[2] = fVar8 - fVar4;
  AP_F4((pPVar1->shadowDirection_m).m_Vector)[3] = (fVar9 - fVar5) - fVar9;
  return;
}

// 0x2c6fc8 CPS2Viewport::GetCameraToWorldTransform
struct MAm4 &CPS2Viewport::GetCameraToWorldTransform() {
  return this->cameraToWorld_m;
}

// 0x2c6fd0 CPS2Viewport::SetFog
void CPS2Viewport::SetFog(struct SFog *pFog) {
  ((PS2Viewport *)(this->actualViewport_m))->PS2Viewport::setFog(pFog->fNearDistance, pFog->fNearValue, pFog->fFarDistance, pFog->fFarValue, AP_VEC<MAv4>(*&(pFog->colour).m_Vector));
  return;
}

// 0x2c7008 CPS2Viewport::SetMotionBlur
void CPS2Viewport::SetMotionBlur(float fMotionBlur) {
  this->actualViewport_m->motionBlur_m = fMotionBlur;
  return;
}

// 0x2c7018 CPS2Viewport::SetDrawInterface
void CPS2Viewport::SetDrawInterface(struct CAutoPtr_IDrawToViewport_int_ piDrawToViewport) {
  (this->drawToViewport_m).m_pPointer = piDrawToViewport.m_pPointer;
  return;
}

// 0x2c7020 CPS2Viewport::IsBoxVisible
bool CPS2Viewport::IsBoxVisible(struct MAv4 *box, bool bOccluderCheck, bool bUseAntiOccluders, uint32 roomMask) {
  bool boxVisible2;
  
  boxVisible2 = ((PS2Viewport *)(this->actualViewport_m))->boxVisible(box, bOccluderCheck, bUseAntiOccluders, roomMask);
  return boxVisible2;
}

// 0x2c7040 CPS2Viewport::IsModelVisible
bool CPS2Viewport::IsModelVisible(struct SInstanceBase *instance) {
	return this->actualViewport_m->modelVisible(instance->hModel, instance->mtxWorldTransform, 100.0f, instance->roomMask);
}

// 0x2c7070 CPS2Viewport::AddStaticInstance
void CPS2Viewport::AddStaticInstance(struct SStaticInstance *pInstance) {
  ((PS2Viewport *)(this->actualViewport_m))->addStaticInstance(pInstance, false);
  return;
}

// 0x2c7090 CPS2Viewport::AddStaticInstances
int CPS2Viewport::AddStaticInstances(struct SStaticInstance *pInstance, int n) {
  unsigned int addStaticInstances2;
  
  addStaticInstances2 = ((PS2Viewport *)(this->actualViewport_m))->addStaticInstances(pInstance, n);
  return addStaticInstances2;
}

// 0x2c70b8 CPS2Viewport::AddStaticInstance
void CPS2Viewport::AddStaticInstance(struct SLitStaticInstance *pInstance) {
  ((PS2Viewport *)(this->actualViewport_m))->addStaticInstance((SStaticInstance *)pInstance, true);
  return;
}

// 0x2c70d8 CPS2Viewport::AddLinearMorphInstance
bool CPS2Viewport::AddLinearMorphInstance(struct SLinearMorphInstance *pInstance) {
  bool addCarInstance2;
  
  addCarInstance2 = ((PS2Viewport *)(this->actualViewport_m))->addCarInstance(pInstance, false);
  return addCarInstance2;
}

// 0x2c70f8 CPS2Viewport::AddLinearMorphInstance
bool CPS2Viewport::AddLinearMorphInstance(struct SLitLinearMorphInstance *pInstance) {
  bool bVar1;
  
  bVar1 = ((PS2Viewport *)(this->actualViewport_m))->addCarInstance((SLinearMorphInstance *)pInstance, true)
  ;
  return bVar1;
}

// 0x2c7118 CPS2Viewport::AddRunTimeModelInstance
void CPS2Viewport::AddRunTimeModelInstance(struct SRunTimeModelInstance *pInstance) {
  if (pInstance->nNumVerticesUsed != 0) {
    ((PS2Viewport *)(this->actualViewport_m))->addRuntimeModelInstance(pInstance, false);
  }
  return;
}

// 0x2c7148 CPS2Viewport::AddRunTimeModelInstance
void CPS2Viewport::AddRunTimeModelInstance(struct SLitRunTimeModelInstance *pInstance) {
  if (pInstance->nNumVerticesUsed != 0) {
    ((PS2Viewport *)(this->actualViewport_m))->addRuntimeModelInstance((SRunTimeModelInstance *)pInstance, true);
  }
  return;
}

// 0x2c7180 CPS2Viewport::AddBonedInstance
void CPS2Viewport::AddBonedInstance(struct SLitBonedInstance *pInstance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SPS2LitSimpleBonedInstance simpleInstance;
  SPS2LitSimpleBonedInstance simpleInstance;
  
  simpleInstance.bMorphing = false;
  simpleInstance.hModel.handle_m = (pInstance->hModel).handle_m;
  simpleInstance.whichSubstance = pInstance->whichSubstance;
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[0])[0] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[0])[0];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[0])[1] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[0])[1];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[0])[2] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[0])[2];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[0])[3] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[0])[3];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[1])[0] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[1])[0];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[1])[1] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[1])[1];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[1])[2] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[1])[2];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[1])[3] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[1])[3];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[2])[0] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[2])[0];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[2])[1] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[2])[1];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[2])[2] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[2])[2];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[2])[3] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[2])[3];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[3])[0] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[3])[0];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[3])[1] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[3])[1];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[3])[2] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[3])[2];
  AP_F4(simpleInstance.mtxWorldTransform.m_Matrix.col[3])[3] =
       AP_F4((pInstance->mtxWorldTransform).m_Matrix.col[3])[3];
  simpleInstance.eLOD = pInstance->eLod;
  simpleInstance.alpha = pInstance->fAlpha;
  simpleInstance.mtxBoneTransforms = pInstance->pBoneTransforms;
  AP_COPY4(simpleInstance.sunDirection.m_Vector, (pInstance->light).vDir.m_Vector);
  AP_COPY4(simpleInstance.sunColour.m_Vector, (pInstance->light).vColour.m_Vector);
  AP_COPY4(simpleInstance.ambientColour.m_Vector, (pInstance->ambColour).m_Vector);
  simpleInstance.eConfig = pInstance->eConfig;
  simpleInstance.scale = pInstance->fScale;
  simpleInstance.roomMask = pInstance->roomMask;
  ((PS2Viewport *)(this->actualViewport_m))->addPedInstance((SPS2SimpleBonedInstance *)&simpleInstance, true);
  return;
}

// 0x2c7240 CPS2Viewport::AddSpriteInstance
void CPS2Viewport::AddSpriteInstance(struct SSpriteInstance *pInstance) {
  ((PS2Viewport *)(this->actualViewport_m))->addSprites(pInstance);
  return;
}

// 0x2c7268 CPS2Viewport::AddAntiShadowConeInstance
void CPS2Viewport::AddAntiShadowConeInstance(struct SAntiShadowConeInstance *instance) {
  ((PS2Viewport *)(this->actualViewport_m))->addAntiShadowConeInstance(instance);
  return;
}

// 0x2c7288 CPS2Viewport::AddParticleGroupInstance
void CPS2Viewport::AddParticleGroupInstance(struct SParticleGroupInstance *pInstance) {
  ((PS2Viewport *)(this->actualViewport_m))->addParticleInstance(pInstance);
  return;
}

// 0x2c72a8 CPS2Viewport::SetOccluders
void CPS2Viewport::SetOccluders(struct CFrustrum *pFrustrum) {
  ((PS2Viewport *)(this->actualViewport_m))->addOccluders(pFrustrum);
  return;
}

// 0x2c72c8 CPS2Viewport::SetActualViewport
void CPS2Viewport::SetActualViewport(struct PS2Viewport *viewport) {
  this->actualViewport_m = viewport;
  return;
}

// 0x2c72d0 CPS2Viewport::GetActualViewport
struct PS2Viewport *CPS2Viewport::GetActualViewport() {
  return this->actualViewport_m;
}

// 0x2c72d8 CPS2Viewport::GetPointer
struct CPS2Viewport *CPS2Viewport::GetPointer() {
  return this;
}

// 0x2c72e0 CPS2Viewport::Draw
void CPS2Viewport::Draw(void *self) {
	CPS2Viewport *viewport = (CPS2Viewport *)self;
	IDrawToViewport *draw = viewport->drawToViewport_m.m_pPointer;
	if (draw != nullptr) {
		draw->Draw(CAutoPtr_IViewport_int_{(CViewport *)self}); // vtable[2]
	}
}

// 0x2c7318 CPS2Viewport::GetViewportPosition
void CPS2Viewport::GetViewportPosition(struct MAv4 &viewportPosition, struct MAv4 worldPosition) {
  MAv4 viewportPosition2;
  
  viewportPosition2 = ((PS2Viewport *)(this->actualViewport_m))->getViewportPosition(worldPosition);
  AP_COPY4(viewportPosition.m_Vector, viewportPosition2.m_Vector);
  return;
}

