// STATUS: PORTED
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: ~CRuntimeModelModule trial 0 (arg0 0x104f2f0): freshly allocated CDeleteRuntimeModelContainer bytes hold PS2 vtable ptr (same gap as cBlobShadows Shutdown); Draw 0x2c5c60 trial 0 (arg0 0x1054ca0): PS2 returns normally, port crash 4 on virtual call m_piDrawToModule->Draw(this); asm matches port, other 6 functions PASS
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/CRuntimeModelModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/CRuntimeModelModule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c4158 CRuntimeModelModule::~CRuntimeModelModule
CRuntimeModelModule::~CRuntimeModelModule() {
	// PS2: vtable stores; "__in_chrg & 1 -> delete" is C++ delete
	CAutoPtr_IDrawToModelContainer_int_ noDraw;
	noDraw.m_pPointer = nullptr;
	m_modelContainer.m_pPointer->SetDrawInterface(noDraw);
	IModelContainer *container = m_modelContainer.m_pPointer;
	CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/DeleteRuntimeModelContainer.h"), 0x25);
	new (task) CDeleteRuntimeModelContainer();   // PS2: vtable store only
	task->m_piContainer.m_pPointer = container;
	container->UnRegisterData();
	((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
	int *used = m_numUsedVertices;
	m_modelContainer.m_pPointer = nullptr;
	m_piDrawToModule.m_pPointer = nullptr;
	if (used != nullptr) {
		free_dbg(used);
	}
}

// 0x2c5960 CRuntimeModelModule::Initialise
bool CRuntimeModelModule::Initialise(int containerID, EStripType stripType, int numModels, int numVertsPerModel, struct PI_MATERIAL_HANDLE hMaterial) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SRTModel RTmodel;
  int *piVar1;
  IModelContainer *pIVar2;
  SRTModel RTmodel;
  
  piVar1 = (int *)(malloc_dbg(numModels << 2,(char *)"z:/Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/CRuntimeModelModule.cpp",0x5f));
  this->m_numUsedVertices = piVar1;
  if (piVar1 != 0) {
    this->m_numModels = numModels;
    this->m_numVertsPerModel = numVertsPerModel;
    this->m_containerID = containerID;
    RTmodel.nModelContainerID = containerID;
    RTmodel.nNumRTModels = numModels;
    RTmodel.nNumVerticesPerRTModel = numVertsPerModel;
    RTmodel.hMaterial = hMaterial;
    RTmodel.eType = stripType;
    pIVar2 = (IModelContainer *)((((IRenderer *)(_7hamster_g_aSingletons[4]))->CreateModelContainer((EModelContainer)(1), &RTmodel)).m_pPointer);
    (this->m_modelContainer).m_pPointer = pIVar2;
  }
  return piVar1 != 0;
}

// 0x2c5a30 CRuntimeModelModule::GetVertexPointer
struct SStripVertexPNTC *CRuntimeModelModule::GetVertexPointer() {
  return _19CRuntimeModelModule_m_Buffer; // the static member m_Buffer has no definition; the global is the same storage
}

// 0x2c5a40 CRuntimeModelModule::UpdateModel
void CRuntimeModelModule::UpdateModel(int modelNum, int numVerts) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SUpdateModel Umodel;
	// unsigned int containerId;
	// unsigned int id;
  IModelContainer *pIVar1;
  SUpdateModel Umodel;
  
  this->m_numUsedVertices[modelNum] = numVerts;
  Umodel.pVertices = _19CRuntimeModelModule_m_Buffer;
  pIVar1 = (this->m_modelContainer).m_pPointer;
  Umodel.hModel.handle_m = this->m_containerID << 0x10 | modelNum;
  Umodel.nNumVertices = numVerts;
  (pIVar1)->UpdateModel(&Umodel);
  return;
}

// 0x2c5aa8 CRuntimeModelModule::DrawModel
void CRuntimeModelModule::DrawModel(int modelNum, struct MAm4 *transform, struct CAutoPtr_IViewport_Draw_int_ piViewport, int iSubstanceNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SRunTimeModelInstance RTinstance;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int containerId;
	// unsigned int id;
  SRunTimeModelInstance RTinstance;
  
  AP_SET4(RTinstance.mtxWorldTransform.m_Matrix.col[3], AP_F4((transform->m_Matrix).col[3])[0], AP_F4((transform->m_Matrix).col[3])[1], AP_F4((transform->m_Matrix).col[3])[2], AP_F4((transform->m_Matrix).col[3])[3]);
  AP_SET4(RTinstance.mtxWorldTransform.m_Matrix.col[0], AP_F4((transform->m_Matrix).col[0])[0], AP_F4((transform->m_Matrix).col[0])[1], AP_F4((transform->m_Matrix).col[0])[2], AP_F4((transform->m_Matrix).col[0])[3]);
  AP_SET4(RTinstance.mtxWorldTransform.m_Matrix.col[1], AP_F4((transform->m_Matrix).col[1])[0], AP_F4((transform->m_Matrix).col[1])[1], AP_F4((transform->m_Matrix).col[1])[2], AP_F4((transform->m_Matrix).col[1])[3]);
  RTinstance.hModel.handle_m = this->m_containerID << 0x10 | modelNum;
  AP_SET4(RTinstance.mtxWorldTransform.m_Matrix.col[2], AP_F4((transform->m_Matrix).col[2])[0], AP_F4((transform->m_Matrix).col[2])[1], AP_F4((transform->m_Matrix).col[2])[2], AP_F4((transform->m_Matrix).col[2])[3]);
  AP_SET4(RTinstance.colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
  RTinstance.roomMask = 1;
  RTinstance.distanceFromCamera = 0.0f;
  RTinstance.nNumVerticesUsed = this->m_numUsedVertices[modelNum];
  RTinstance.whichSubstance = iSubstanceNum;
  ((CPS2Viewport *)(piViewport.m_pPointer))->AddRunTimeModelInstance(&RTinstance);
  return;
}

// 0x2c5b50 CRuntimeModelModule::DrawLitModel
void CRuntimeModelModule::DrawLitModel(int modelNum, struct MAm4 *transform, struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAv4 colour, struct sRTLitInstanceLighting &Lighting, int iSubstanceNum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SLitRunTimeModelInstance RTLitInstance;
	// uint128_t t2;
	// uint128_t t1;
	// unsigned int containerId;
	// unsigned int id;
  SLitRunTimeModelInstance RTLitInstance;
  
  AP_COPY4(RTLitInstance.colour.m_Vector, colour.m_Vector);
  AP_SET4(RTLitInstance.mtxWorldTransform.m_Matrix.col[3], AP_F4((transform->m_Matrix).col[3])[0], AP_F4((transform->m_Matrix).col[3])[1], AP_F4((transform->m_Matrix).col[3])[2], AP_F4((transform->m_Matrix).col[3])[3]);
  AP_SET4(RTLitInstance.mtxWorldTransform.m_Matrix.col[0], AP_F4((transform->m_Matrix).col[0])[0], AP_F4((transform->m_Matrix).col[0])[1], AP_F4((transform->m_Matrix).col[0])[2], AP_F4((transform->m_Matrix).col[0])[3]);
  AP_SET4(RTLitInstance.mtxWorldTransform.m_Matrix.col[1], AP_F4((transform->m_Matrix).col[1])[0], AP_F4((transform->m_Matrix).col[1])[1], AP_F4((transform->m_Matrix).col[1])[2], AP_F4((transform->m_Matrix).col[1])[3]);
  AP_SET4(RTLitInstance.mtxWorldTransform.m_Matrix.col[2], AP_F4((transform->m_Matrix).col[2])[0], AP_F4((transform->m_Matrix).col[2])[1], AP_F4((transform->m_Matrix).col[2])[2], AP_F4((transform->m_Matrix).col[2])[3]);
  RTLitInstance.hModel.handle_m = this->m_containerID << 0x10 | modelNum;
  RTLitInstance.roomMask = 1;
  RTLitInstance.distanceFromCamera = 0.0f;
  AP_COPY4(RTLitInstance.ambColour.m_Vector, (Lighting.ambColour).m_Vector);
  AP_COPY4(RTLitInstance.light.vDir.m_Vector, (Lighting.light).vDir.m_Vector);
  RTLitInstance.nNumVerticesUsed = this->m_numUsedVertices[modelNum];
  RTLitInstance.eConfig = Lighting.eConfig;
  AP_COPY4(RTLitInstance.light.vColour.m_Vector, (Lighting.light).vColour.m_Vector);
  RTLitInstance.whichSubstance = iSubstanceNum;
  ((CPS2Viewport *)(piViewport.m_pPointer))->AddRunTimeModelInstance(&RTLitInstance);
  return;
}

// 0x2c5c28 CRuntimeModelModule::SetDrawInterface
void CRuntimeModelModule::SetDrawInterface(struct CAutoPtr_IDrawToRuntimeModelModule_int_ piDrawToModule) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CRuntimeModelModule *pToCopy;
	// struct CRuntimeModelModule *from;
	// struct CRuntimeModelModule *p;
  IModelContainer *pIVar1;
  CAutoPtr_IDrawToModelContainer_int_ piDrawToModelContainer;
  
  (this->m_piDrawToModule).m_pPointer = piDrawToModule.m_pPointer;
  pIVar1 = (this->m_modelContainer).m_pPointer;
  piDrawToModelContainer.m_pPointer = (IDrawToModelContainer *)this;
  if (this == nullptr) {
    piDrawToModelContainer.m_pPointer = nullptr;
  }
  (pIVar1)->SetDrawInterface(piDrawToModelContainer);
  return;
}

// 0x2c5c60 CRuntimeModelModule::Draw
void CRuntimeModelModule::Draw(struct CAutoPtr_IModelContainer_int_ piModelContainer) {
	// the PS2 ignores the argument and passes the module itself
	CAutoPtr_const_IRuntimeModelModule_int_ self;
	self.m_pPointer = static_cast<IRuntimeModelModule *>(this);
	m_piDrawToModule.m_pPointer->Draw(self);
}
