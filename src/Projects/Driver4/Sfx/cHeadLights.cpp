// STATUS: PORTED intended: PC sizes (Shutdown/Initialise/~cHeadLights: operator new of PC-sized objects, 8->24 and 20->40 bytes)
// bucket: manual   PS2 file: Projects/Driver4/Sfx/cHeadLights.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/cHeadLights.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>
#include <float.h>

// 0x201b48 cHeadLights::Shutdown
void cHeadLights::Shutdown() {
	if (this->m_pBucket != nullptr) {
		delete this->m_pBucket;   // deleting destructor (0x2c5d88, flag 3)
		this->m_pBucket = nullptr;
	}
	IModelContainer *container = this->m_piRTMMC.m_pPointer;
	if (container != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ noDraw;
		noDraw.m_pPointer = nullptr;
		container->SetDrawInterface(noDraw);
		CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Driver4/Sfx/cHeadLights.cpp"), 0x2a);
		new (task) CDeleteRuntimeModelContainer();   // PS2: vtable store only
		container = this->m_piRTMMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piRTMMC.m_pPointer = nullptr;
	}
}

// 0x201c10 cHeadLights::Initialise
void cHeadLights::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SRTModel createmodel;
	// unsigned int containerId;
	this->m_HLReq.m_pNext = &this->m_HLReq.m_Stack[0];
	// the PS2 stores the VU0 constants (1,0,0,0)(0,1,0,0)(0,0,1,0)(0,0,0,1): identity, not zero
	AP_SET4(this->m_lastcam.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_lastcam.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(this->m_lastcam.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(this->m_lastcam.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_cachemaxL = FLT_MAX;   // 0x7f7fffff
	this->m_piRTMMC.m_pPointer = nullptr;
	this->m_pBucket = nullptr;
	this->m_bHaveValidCamera = false;
	this->m_cachemaxI = 0;
	SRTModel createmodel;
	createmodel.nModelContainerID = 0x42f;
	createmodel.nNumRTModels = 1;
	createmodel.nNumVerticesPerRTModel = 0x28;
	createmodel.hMaterial.handle_m = 0x3b0012;
	createmodel.eType = ST_QUAD_LIST;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	this->m_piRTMMC.m_pPointer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &createmodel).m_pPointer;
	if (this->m_piRTMMC.m_pPointer != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ self;
		self.m_pPointer = this;
		this->m_piRTMMC.m_pPointer->SetDrawInterface(self);
		PI_MODEL_HANDLE hModel;
		hModel.handle_m = (uint32)createmodel.nModelContainerID << 0x10;
		void *mem = operator_new(sizeof(cQuadDecalBucket), const_cast<char *>("z:/Projects/Driver4/Sfx/cHeadLights.cpp"), 0x52);
		PI_MATERIAL_HANDLE hMat;
		hMat.handle_m = 0x3b0012;
		this->m_pBucket = new (mem) cQuadDecalBucket(10, hModel, hMat, this->m_piRTMMC, nullptr);
		this->m_intensity = 0.0f;
	}
}

// 0x201d48 cHeadLights::Draw
void cHeadLights::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matid;
	// struct MAv4 v1;
	// struct MAv4 v2;
	// struct MAv4 v3;
	// struct MAv4 v4;
	MAm4 &camera = ((CPS2Viewport *)piViewport.m_pPointer)->CPS2Viewport::GetCameraToWorldTransform();
	for (int c = 0; c < 4; c++) {
		AP_SET4(this->m_lastcam.m_Matrix.col[c], AP_F4(camera.m_Matrix.col[c])[0], AP_F4(camera.m_Matrix.col[c])[1],
			AP_F4(camera.m_Matrix.col[c])[2], AP_F4(camera.m_Matrix.col[c])[3]);
	}
	this->m_bHaveValidCamera = true;
	if (this->m_pBucket == nullptr) {
		return;
	}
	// PS2: (pNext - stack) in bytes / 0x50 as a 32-bit unsigned divide
	auto requestCount = [this]() -> int {
		uint32_t bytes = (uint32_t)((this->m_HLReq.m_pNext - &this->m_HLReq.m_Stack[0]) * 0x50);
		return (int)(bytes / 0x50);
	};
	if (requestCount() > 0) {
		do {
			sHeadlightsOnRoad *req = this->m_HLReq.m_pNext - 1;
			float hwidth = req->hwidth;
			float length = req->length;
			float A[4], B[4], P[4];
			for (int l = 0; l < 4; l++) {
				A[l] = vu0_mul(vu0_mul(AP_F4(req->axis[0].m_Vector)[l], hwidth), 4.0f);
				B[l] = vu0_mul(AP_F4(req->axis[2].m_Vector)[l], length);
				P[l] = AP_F4(req->point.m_Vector)[l];
			}
			MAv4 v1, v2, v3, v4;
			AP_SET4(v1.m_Vector, vu0_add(vu0_add(P[0], A[0]), B[0]), vu0_add(vu0_add(P[1], A[1]), B[1]), vu0_add(vu0_add(P[2], A[2]), B[2]), 1.0f);
			AP_SET4(v2.m_Vector, vu0_add(vu0_sub(P[0], A[0]), B[0]), vu0_add(vu0_sub(P[1], A[1]), B[1]), vu0_add(vu0_sub(P[2], A[2]), B[2]), 1.0f);
			AP_SET4(v3.m_Vector, vu0_add(P[0], A[0]), vu0_add(P[1], A[1]), vu0_add(P[2], A[2]), 1.0f);
			AP_SET4(v4.m_Vector, vu0_sub(P[0], A[0]), vu0_sub(P[1], A[1]), vu0_sub(P[2], A[2]), 1.0f);
			float lightAmount = this->m_intensity * req->alpha;
			MAv4 colour1, colour2, colour3, colour4;
			AP_SET4(colour1.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(colour2.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(colour3.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(colour4.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			if (req->lit[0] != false && req->lit[2] != false) AP_SET4(colour1.m_Vector, lightAmount, lightAmount, lightAmount, 1.0f);
			if (req->lit[1] != false && req->lit[2] != false) AP_SET4(colour2.m_Vector, lightAmount, lightAmount, lightAmount, 1.0f);
			if (req->lit[0] != false && req->lit[3] != false) AP_SET4(colour3.m_Vector, lightAmount, lightAmount, lightAmount, 1.0f);
			if (req->lit[1] != false && req->lit[3] != false) AP_SET4(colour4.m_Vector, lightAmount, lightAmount, lightAmount, 1.0f);
			MAv4 &normal = req->axis[1];
			this->m_pBucket->AddQuadNoUpdate(v1, normal, 1.0f, 0.0f, colour1, v2, normal, 0.0f, 0.0f, colour2,
				v3, normal, 1.0f, 1.0f, colour3, v4, normal, 0.0f, 1.0f, colour4);
			this->m_HLReq.m_pNext = this->m_HLReq.m_pNext - 1;
		} while (requestCount() > 0);
	}
	MAm4 matid;
	AP_SET4(matid.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(matid.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4(matid.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(matid.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	this->m_pBucket->Draw(piViewport, matid, nullptr, false, false, 0);
	this->m_HLReq.m_pNext = &this->m_HLReq.m_Stack[0];
	this->m_cachemaxI = 0;
	this->m_cachemaxL = FLT_MAX;   // 0x7f7fffff
}

// 0x202078 cHeadLights::AddHeadlights
void cHeadLights::AddHeadlights(struct sHeadlightsOnRoad &req) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sHeadlightsOnRoad &_Val;
	// float inL;
	// uint maxI;
	// float maxL;
	// int i;
	// int index;
	// MAreal result;
  float fVar1;
  float fVar2;
  MAv4 *pMVar3;
  uint uVar4;
  sHeadlightsOnRoad *psVar5;
  sHeadlightsOnRoad *psVar6;
  sHeadlightsOnRoad *psVar7;
  sHeadlightsOnRoad *psVar8;
  sHeadlightsOnRoad *psVar9;
  int iVar10;
  uint uVar11;
  float fVar12;
  float fVar13;
  float maxL2;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float lastcam_w;
  
  if (this->m_bHaveValidCamera != false) {
    psVar9 = (this->m_HLReq).m_pNext;
    if ((int)((uint32_t)((psVar9 - &this->m_HLReq.m_Stack[0]) * 0x50) / 0x50u) < 10) { // asm 0x202094: divu, then slti
      psVar7 = (&req);
      psVar5 = psVar9;
      do {
        psVar8 = psVar5;
        psVar6 = psVar7;
        fVar12 = AP_F4(psVar6->axis[0].m_Vector)[1];
        fVar13 = AP_F4(psVar6->axis[0].m_Vector)[2];
        maxL2 = AP_F4(psVar6->axis[0].m_Vector)[3];
        fVar15 = AP_F4(psVar6->axis[1].m_Vector)[0];
        fVar16 = AP_F4(psVar6->axis[1].m_Vector)[1];
        fVar17 = AP_F4(psVar6->axis[1].m_Vector)[2];
        fVar18 = AP_F4(psVar6->axis[1].m_Vector)[3];
        AP_SET4(psVar8->axis[0].m_Vector, AP_F4(psVar6->axis[0].m_Vector)[0], fVar12, fVar13, maxL2);
        AP_SET4(psVar8->axis[1].m_Vector, fVar15, fVar16, fVar17, fVar18);
        psVar7 = (sHeadlightsOnRoad *)(psVar6->axis + 2);
        psVar5 = (sHeadlightsOnRoad *)(psVar8->axis + 2);
      } while (psVar7 != (sHeadlightsOnRoad *)&req.length);
      fVar12 = AP_F4(psVar6->axis[2].m_Vector)[1];
      fVar13 = AP_F4(psVar6->axis[2].m_Vector)[2];
      maxL2 = AP_F4(psVar6->axis[2].m_Vector)[3];
      AP_F4(((sHeadlightsOnRoad *)(psVar8->axis + 2))->axis[0].m_Vector)[0] = AP_F4(psVar7->axis[0].m_Vector)[0];
      AP_F4(psVar8->axis[2].m_Vector)[1] = fVar12;
      AP_F4(psVar8->axis[2].m_Vector)[2] = fVar13;
      AP_F4(psVar8->axis[2].m_Vector)[3] = maxL2;
      (this->m_HLReq).m_pNext = psVar9 + 1;
      return;
    }
    fVar16 = AP_F4((this->m_lastcam).m_Matrix.col[3])[0];
    fVar17 = AP_F4((this->m_lastcam).m_Matrix.col[3])[1];
    fVar18 = AP_F4((this->m_lastcam).m_Matrix.col[3])[2];
    lastcam_w = AP_F4((this->m_lastcam).m_Matrix.col[3])[3];
    fVar12 = AP_F4((req.point).m_Vector)[0] - fVar16;
    fVar13 = AP_F4((req.point).m_Vector)[1] - fVar17;
    maxL2 = AP_F4((req.point).m_Vector)[2] - fVar18;
    fVar15 = AP_F4((req.point).m_Vector)[3] - lastcam_w;
    fVar12 = fVar12 * fVar12 + fVar13 * fVar13 + maxL2 * maxL2 + fVar15 * fVar15;
    uVar11 = 0;
    if (fVar12 < this->m_cachemaxL) {
      iVar10 = 9;
      uVar4 = 9;
      pMVar3 = &(this->m_HLReq).m_Stack[9].point;
      fVar13 = 0.0f;
      do {
        maxL2 = AP_F4(pMVar3->m_Vector)[0] - fVar16;
        fVar15 = AP_F4(pMVar3->m_Vector)[1] - fVar17;
        fVar1 = AP_F4(pMVar3->m_Vector)[2] - fVar18;
        fVar2 = AP_F4(pMVar3->m_Vector)[3] - lastcam_w;
        maxL2 = maxL2 * maxL2 + fVar15 * fVar15 + fVar1 * fVar1 + fVar2 * fVar2;
        if (fVar13 < maxL2) {
          uVar11 = uVar4;
        }
        else {
          maxL2 = fVar13;
        }
        uVar4 = uVar4 - 1;
        iVar10 = iVar10 + -1;
        pMVar3 = pMVar3 + -5;
        fVar13 = maxL2;
      } while (-1 < iVar10);
      if (fVar12 < maxL2) {
        psVar9 = (&req);
        psVar7 = (this->m_HLReq).m_Stack + uVar11;
        do {
          psVar5 = psVar7;
          psVar8 = psVar9;
          fVar12 = AP_F4(psVar8->axis[0].m_Vector)[1];
          fVar13 = AP_F4(psVar8->axis[0].m_Vector)[2];
          maxL2 = AP_F4(psVar8->axis[0].m_Vector)[3];
          fVar15 = AP_F4(psVar8->axis[1].m_Vector)[0];
          fVar16 = AP_F4(psVar8->axis[1].m_Vector)[1];
          fVar17 = AP_F4(psVar8->axis[1].m_Vector)[2];
          fVar18 = AP_F4(psVar8->axis[1].m_Vector)[3];
          AP_SET4(psVar5->axis[0].m_Vector, AP_F4(psVar8->axis[0].m_Vector)[0], fVar12, fVar13, maxL2);
          AP_SET4(psVar5->axis[1].m_Vector, fVar15, fVar16, fVar17, fVar18);
          fVar12 = 3.40282347e+38f;
          psVar9 = (sHeadlightsOnRoad *)(psVar8->axis + 2);
          psVar7 = (sHeadlightsOnRoad *)(psVar5->axis + 2);
        } while (psVar9 != (sHeadlightsOnRoad *)&req.length);
        fVar13 = AP_F4(psVar8->axis[2].m_Vector)[1];
        maxL2 = AP_F4(psVar8->axis[2].m_Vector)[2];
        fVar15 = AP_F4(psVar8->axis[2].m_Vector)[3];
        AP_F4(((sHeadlightsOnRoad *)(psVar5->axis + 2))->axis[0].m_Vector)[0] = AP_F4(psVar9->axis[0].m_Vector)[0]
        ;
        AP_F4(psVar5->axis[2].m_Vector)[1] = fVar13;
        AP_F4(psVar5->axis[2].m_Vector)[2] = maxL2;
        AP_F4(psVar5->axis[2].m_Vector)[3] = fVar15;
        this->m_cachemaxL = fVar12;
        this->m_cachemaxI = 0;
        return;
      }
      this->m_cachemaxI = uVar11;
      this->m_cachemaxL = maxL2;
    }
  }
  return;
}

// 0x2021e0 cHeadLights::~cHeadLights
cHeadLights::~cHeadLights() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  this->Shutdown();

  return;
}

// 0x202238 cHeadLights::PreDraw
void cHeadLights::PreDraw(struct CAutoPtr_IViewport_Draw_int_ unused0) {
	if (this->m_pBucket != nullptr) {
		this->m_pBucket->m_nQuads = 0;
		this->m_pBucket->m_Next = 0;
	}
}

// 0x202258 cHeadLights::Draw
void cHeadLights::Draw(struct CAutoPtr_IModelContainer_int_ piMC) {
  if (this->m_pBucket != nullptr) {
    ((cQuadDecalBucket *)(this->m_pBucket))->Update(piMC);
  }
  return;
}

// 0x202280 cHeadLights::Step
void cHeadLights::Step() {
  return;
}

// 0x202288 cHeadLights::SetHeadlightsIntensity
void cHeadLights::SetHeadlightsIntensity(float intensity) {
  this->m_intensity = intensity;
  return;
}

