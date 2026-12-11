// STATUS: PORTED intended: PC sizes (remaining FAILs are only allocation sizes / raw bytes holding 8-byte pointers or vptrs; reviewed 2026-12-11)
// bucket: vecmath   PS2 file: Projects/Driver4/Sfx/cBlobShadows.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/cBlobShadows.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>

// 0x200770 cBlobShadows::Shutdown
void cBlobShadows::Shutdown() {
	if (this->m_pBucket != nullptr) {
		delete this->m_pBucket;   // deleting destructor (0x2c5d88, flag 3)
		this->m_pBucket = nullptr;
	}
	IModelContainer *container = this->m_piRTMMC.m_pPointer;
	if (container != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ noDraw;
		noDraw.m_pPointer = nullptr;
		container->SetDrawInterface(noDraw);
		CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Driver4/Sfx/cBlobShadows.cpp"), 0x2d);
		new (task) CDeleteRuntimeModelContainer();   // PS2: vtable store only
		container = this->m_piRTMMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piRTMMC.m_pPointer = nullptr;
	}
	if (this->m_pCarBucket != nullptr) {
		delete this->m_pCarBucket;   // deleting destructor (0x2c5d88, flag 3)
		this->m_pCarBucket = nullptr;
	}
	container = this->m_piCarRTMMC.m_pPointer;
	if (container != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ noDraw;
		noDraw.m_pPointer = nullptr;
		container->SetDrawInterface(noDraw);
		CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Driver4/Sfx/cBlobShadows.cpp"), 0x3c);
		new (task) CDeleteRuntimeModelContainer();   // PS2: vtable store only
		container = this->m_piCarRTMMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piCarRTMMC.m_pPointer = nullptr;
	}
}

// 0x2008d0 cBlobShadows::Initialise
void cBlobShadows::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SRTModel createmodel;
	// struct cBlobShadows *pToCopy;
	// struct cBlobShadows *from;
	// struct cBlobShadows *p;
	// struct IDrawToModelContainer *from;
	// unsigned int containerId;
	this->m_piRTMMC.m_pPointer = nullptr;
	this->m_pBucket = nullptr;
	this->m_piCarRTMMC.m_pPointer = nullptr;
	this->m_pCarBucket = nullptr;
	this->m_nCarDrawn = 0;
	this->m_nDrawn = 0;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	SRTModel createmodel;
	createmodel.nNumVerticesPerRTModel = 0x28;
	createmodel.nModelContainerID = 0x42d;
	createmodel.hMaterial.handle_m = 0x3b0014;
	createmodel.eType = ST_QUAD_LIST;
	createmodel.nNumRTModels = 1;
	this->m_piRTMMC.m_pPointer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &createmodel).m_pPointer;
	if (this->m_piRTMMC.m_pPointer != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ self;
		self.m_pPointer = this;
		this->m_piRTMMC.m_pPointer->SetDrawInterface(self);
		PI_MODEL_HANDLE hModel;
		hModel.handle_m = (uint32)createmodel.nModelContainerID << 0x10;
		void *mem = operator_new(sizeof(cQuadDecalBucket), const_cast<char *>("z:/Projects/Driver4/Sfx/cBlobShadows.cpp"), 0x61);
		this->m_pBucket = new (mem) cQuadDecalBucket(10, hModel, createmodel.hMaterial, this->m_piRTMMC, nullptr);
	}
	createmodel.eType = ST_QUAD_LIST;
	createmodel.nNumRTModels = 1;
	createmodel.nNumVerticesPerRTModel = 0x40;
	createmodel.nModelContainerID = 0x42c;
	createmodel.hMaterial.handle_m = 0x3b0013;
	this->m_piCarRTMMC.m_pPointer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &createmodel).m_pPointer;
	if (this->m_piCarRTMMC.m_pPointer != nullptr) {
		CAutoPtr_IDrawToModelContainer_int_ self;
		self.m_pPointer = this;
		this->m_piCarRTMMC.m_pPointer->SetDrawInterface(self);
		PI_MODEL_HANDLE hModel;
		hModel.handle_m = (uint32)createmodel.nModelContainerID << 0x10;
		void *mem = operator_new(sizeof(cQuadDecalBucket), const_cast<char *>("z:/Projects/Driver4/Sfx/cBlobShadows.cpp"), 0x76);
		this->m_pCarBucket = new (mem) cQuadDecalBucket(0x10, hModel, createmodel.hMaterial, this->m_piCarRTMMC, nullptr);
	}
}

// 0x200a78 cBlobShadows::AddBlobShadow
void cBlobShadows::AddBlobShadow(struct sBlobShadow &req) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v1;
	// struct MAv4 v2;
	// struct MAv4 v3;
	// struct MAv4 v4;
	// struct MAv4 col;
	// MAreal dummy;
	// MAreal w;
	// uint128_t t1;
	// uint128_t t2;
	auto *req__p = &req;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAv4 *pMVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  MAv4 MStack_b0;
  MAv4 MStack_a0;
  MAv4 MStack_90;
  MAv4 MStack_80;
  MAv4 MStack_70;
  MAv4 col;
  MAv4 v1;
  MAv4 v2;
  MAv4 v3;
  MAv4 v4;
  
  if (req__p->iscarshadow == false) {
    pMVar6 = req__p->axis + 1;
    if (this->m_nDrawn < 10) {
      fVar10 = req__p->hwidth;
      fVar8 = req__p->hlength;
      fVar11 = AP_F4((req__p->point).m_Vector)[0];
      fVar12 = AP_F4((req__p->point).m_Vector)[1];
      fVar13 = AP_F4((req__p->point).m_Vector)[2];
      fVar1 = AP_F4(req__p->axis[0].m_Vector)[0] * fVar10;
      fVar7 = AP_F4(req__p->axis[0].m_Vector)[1] * fVar10;
      fVar10 = AP_F4(req__p->axis[0].m_Vector)[2] * fVar10;
      fVar3 = fVar11 - fVar1;
      fVar4 = fVar12 - fVar7;
      fVar5 = fVar13 - fVar10;
      fVar9 = AP_F4(req__p->axis[2].m_Vector)[0] * fVar8;
      fVar2 = AP_F4(req__p->axis[2].m_Vector)[1] * fVar8;
      fVar8 = AP_F4(req__p->axis[2].m_Vector)[2] * fVar8;
      fVar11 = fVar11 + fVar1;
      fVar12 = fVar12 + fVar7;
      fVar13 = fVar13 + fVar10;
      AP_F4(v4.m_Vector)[0] = fVar3 - fVar9;
      AP_F4(v4.m_Vector)[1] = fVar4 - fVar2;
      AP_F4(v4.m_Vector)[2] = fVar5 - fVar8;
      AP_F4(v3.m_Vector)[0] = fVar11 - fVar9;
      AP_F4(v3.m_Vector)[1] = fVar12 - fVar2;
      AP_F4(v3.m_Vector)[2] = fVar13 - fVar8;
      AP_F4(col.m_Vector)[3] = req__p->fade;
      AP_F4(v1.m_Vector)[0] = fVar11 + fVar9;
      AP_F4(v1.m_Vector)[1] = fVar12 + fVar2;
      AP_F4(v1.m_Vector)[2] = fVar13 + fVar8;
      AP_F4(v2.m_Vector)[0] = fVar3 + fVar9;
      AP_F4(v2.m_Vector)[1] = fVar4 + fVar2;
      AP_F4(v2.m_Vector)[2] = fVar5 + fVar8;
      AP_F4(col.m_Vector)[0] = 1.0f;
      AP_F4(col.m_Vector)[1] = 1.0f;
      AP_F4(col.m_Vector)[2] = 1.0f;
      AP_F4(v1.m_Vector)[3] = 1.0f;
      AP_F4(v2.m_Vector)[3] = 1.0f;
      AP_F4(v3.m_Vector)[3] = 1.0f;
      AP_F4(v4.m_Vector)[3] = 1.0f;
      ((cQuadDecalBucket *)(this->m_pBucket))->cQuadDecalBucket::AddQuadNoUpdate(v1, *(pMVar6), 1.0f, 0.0f, col, v2, *(pMVar6), 0.0f, 0.0f, col, v3, *(pMVar6), 1.0f, 1.0f, col, v4, *(pMVar6), 0.0f, 1.0f, col);
      this->m_nDrawn = this->m_nDrawn + 1;
    }
  }
  else {
    pMVar6 = req__p->axis + 1;
    if (this->m_nCarDrawn < 0x10) {
      fVar9 = req__p->hwidth;
      fVar7 = req__p->hlength;
      AP_F4(MStack_a0.m_Vector)[0] = AP_F4((req__p->point).m_Vector)[0];
      AP_F4(MStack_a0.m_Vector)[1] = AP_F4((req__p->point).m_Vector)[1];
      AP_F4(MStack_a0.m_Vector)[2] = AP_F4((req__p->point).m_Vector)[2];
      fVar11 = AP_F4(req__p->axis[0].m_Vector)[0] * fVar9;
      fVar13 = AP_F4(req__p->axis[0].m_Vector)[1] * fVar9;
      fVar9 = AP_F4(req__p->axis[0].m_Vector)[2] * fVar9;
      AP_F4(MStack_90.m_Vector)[0] = AP_F4(MStack_a0.m_Vector)[0] - fVar11;
      AP_F4(MStack_90.m_Vector)[1] = AP_F4(MStack_a0.m_Vector)[1] - fVar13;
      AP_F4(MStack_90.m_Vector)[2] = AP_F4(MStack_a0.m_Vector)[2] - fVar9;
      fVar12 = AP_F4(req__p->axis[2].m_Vector)[0] * fVar7;
      fVar1 = AP_F4(req__p->axis[2].m_Vector)[1] * fVar7;
      fVar7 = AP_F4(req__p->axis[2].m_Vector)[2] * fVar7;
      AP_F4(MStack_a0.m_Vector)[0] = AP_F4(MStack_a0.m_Vector)[0] + fVar11;
      AP_F4(MStack_a0.m_Vector)[1] = AP_F4(MStack_a0.m_Vector)[1] + fVar13;
      AP_F4(MStack_a0.m_Vector)[2] = AP_F4(MStack_a0.m_Vector)[2] + fVar9;
      AP_F4(MStack_70.m_Vector)[0] = AP_F4(MStack_90.m_Vector)[0] - fVar12;
      AP_F4(MStack_70.m_Vector)[1] = AP_F4(MStack_90.m_Vector)[1] - fVar1;
      AP_F4(MStack_70.m_Vector)[2] = AP_F4(MStack_90.m_Vector)[2] - fVar7;
      AP_F4(MStack_80.m_Vector)[0] = AP_F4(MStack_a0.m_Vector)[0] - fVar12;
      AP_F4(MStack_80.m_Vector)[1] = AP_F4(MStack_a0.m_Vector)[1] - fVar1;
      AP_F4(MStack_80.m_Vector)[2] = AP_F4(MStack_a0.m_Vector)[2] - fVar7;
      AP_F4(MStack_b0.m_Vector)[3] = req__p->fade;
      AP_F4(MStack_a0.m_Vector)[0] = AP_F4(MStack_a0.m_Vector)[0] + fVar12;
      AP_F4(MStack_a0.m_Vector)[1] = AP_F4(MStack_a0.m_Vector)[1] + fVar1;
      AP_F4(MStack_a0.m_Vector)[2] = AP_F4(MStack_a0.m_Vector)[2] + fVar7;
      AP_F4(MStack_90.m_Vector)[0] = AP_F4(MStack_90.m_Vector)[0] + fVar12;
      AP_F4(MStack_90.m_Vector)[1] = AP_F4(MStack_90.m_Vector)[1] + fVar1;
      AP_F4(MStack_90.m_Vector)[2] = AP_F4(MStack_90.m_Vector)[2] + fVar7;
      AP_F4(MStack_b0.m_Vector)[0] = 1.0f;
      AP_F4(MStack_b0.m_Vector)[1] = 1.0f;
      AP_F4(MStack_b0.m_Vector)[2] = 1.0f;
      AP_F4(MStack_a0.m_Vector)[3] = 1.0f;
      AP_F4(MStack_90.m_Vector)[3] = 1.0f;
      AP_F4(MStack_80.m_Vector)[3] = 1.0f;
      AP_F4(MStack_70.m_Vector)[3] = 1.0f;
      ((cQuadDecalBucket *)(this->m_pCarBucket))->cQuadDecalBucket::AddQuadNoUpdate(MStack_a0, *(pMVar6), 1.0f, 0.0f, MStack_b0, MStack_90, *(pMVar6), 0.0f, 0.0f, MStack_b0, MStack_80, *(pMVar6), 1.0f, 1.0f, MStack_b0, MStack_70, *(pMVar6), 0.0f, 1.0f, MStack_b0);
      this->m_nCarDrawn = this->m_nCarDrawn + 1;
    }
  }
  return;
}

// 0x200cc0 cBlobShadows::~cBlobShadows
cBlobShadows::~cBlobShadows() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  this->Shutdown();

  return;
}

// 0x200d18 cBlobShadows::Draw
void cBlobShadows::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matid;
  MAm4 matid;
  
  AP_F4(matid.m_Matrix.col[3])[0] = 0.0f;
  AP_F4(matid.m_Matrix.col[3])[1] = 0.0f;
  AP_F4(matid.m_Matrix.col[3])[2] = 0.0f;
  AP_F4(matid.m_Matrix.col[3])[3] = 1.0f;
  AP_F4(matid.m_Matrix.col[0])[0] = 1.0f;
  AP_F4(matid.m_Matrix.col[0])[1] = 0.0f;
  AP_F4(matid.m_Matrix.col[0])[2] = 0.0f;
  AP_F4(matid.m_Matrix.col[0])[3] = 0.0f;
  AP_F4(matid.m_Matrix.col[2])[0] = 0.0f;
  AP_F4(matid.m_Matrix.col[2])[1] = 0.0f;
  AP_F4(matid.m_Matrix.col[2])[2] = 1.0f;
  AP_F4(matid.m_Matrix.col[2])[3] = 0.0f;
  AP_F4(matid.m_Matrix.col[1])[0] = 0.0f;
  AP_F4(matid.m_Matrix.col[1])[1] = 1.0f;
  AP_F4(matid.m_Matrix.col[1])[2] = 0.0f;
  AP_F4(matid.m_Matrix.col[1])[3] = 0.0f;
  if (this->m_pBucket != (cQuadDecalBucket *)0x0) {
    ((cQuadDecalBucket *)(this->m_pBucket))->cQuadDecalBucket::Draw(piViewport, matid, (sPassLightsAround *)0x0, false, false, 0)
    ;
  }
  if (this->m_pCarBucket != (cQuadDecalBucket *)0x0) {
    ((cQuadDecalBucket *)(this->m_pCarBucket))->cQuadDecalBucket::Draw(piViewport, matid, (sPassLightsAround *)0x0, false, false, 0);
  }
  return;
}

// 0x200db8 cBlobShadows::PreDraw
void cBlobShadows::PreDraw(struct CAutoPtr_IViewport_Draw_int_ unused0) {
	this->m_nCarDrawn = 0;
	this->m_nDrawn = 0;
	if (this->m_pBucket != nullptr) {
		this->m_pBucket->m_nQuads = 0;
		this->m_pBucket->m_Next = 0;
	}
	if (this->m_pCarBucket != nullptr) {
		this->m_pCarBucket->m_nQuads = 0;
		this->m_pCarBucket->m_Next = 0;
	}
}

// 0x200df0 cBlobShadows::Draw
void cBlobShadows::Draw(struct CAutoPtr_IModelContainer_int_ piMC) {
  cQuadDecalBucket *this_00;
  
  if (this->m_pBucket != nullptr) {
    if ((this->m_piRTMMC).m_pPointer != piMC.m_pPointer) {
      this_00 = this->m_pCarBucket;
      goto LAB_00200e28;
    }
    ((cQuadDecalBucket *)(this->m_pBucket))->Update(piMC);
  }
  this_00 = this->m_pCarBucket;
LAB_00200e28:
  if ((this_00 != nullptr) && ((this->m_piCarRTMMC).m_pPointer == piMC.m_pPointer))
  {
    this_00->Update(piMC);
  }
  return;
}

// 0x200e58 cBlobShadows::Step
void cBlobShadows::Step() {
  return;
}

