// STATUS: PORTED untested: 0x2c4080(CreateRuntimeModelModule: PS2 crashes on random input; reviewed by hand)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/CRuntimeModelManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/Common/RuntimeModels/CRuntimeModelManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c4080 CRuntimeModelManager::CreateRuntimeModelModule
struct CAutoPtr_IRuntimeModelModule_int_ CRuntimeModelManager::CreateRuntimeModelModule(EStripType stripType, int numModels, int numVertsPerModel, struct PI_MATERIAL_HANDLE hMaterial) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// creator_function_return_type p;
  CRuntimeModelManager *this_l = this;
  bool bVar1;
  IRuntimeModelModule *pIVar2;
  int i;
  int containerID;
  
                    /* end of inlined section */
  i = 0;
  containerID = 0x400;
  do {
    this_l = (CRuntimeModelManager *)this_l->m_modelModules;
    i = i + 1;
    if (((CAutoPtr_IRuntimeModelModule_int_ *)this_l)->m_pPointer == (IRuntimeModelModule *)0x0) {
      pIVar2 = (IRuntimeModelModule *)(hamster__CreateObject(EFactoryType_RuntimeModelModule));
      hamster__GetFactoryName(EFactoryType_RuntimeModelModule);
      bVar1 = (pIVar2)->Initialise(containerID, stripType, numModels, numVertsPerModel, PI_MATERIAL_HANDLE{(decltype(PI_MATERIAL_HANDLE::handle_m))(hMaterial.handle_m)});
      if (bVar1) {
        ((CAutoPtr_IRuntimeModelModule_int_ *)this_l)->m_pPointer = pIVar2;
        return CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))(pIVar2)};
      }
      return CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))((IRuntimeModelModule *)0x0)};
    }
    containerID = containerID + 1;
  } while (i < 0x42c);
  return CAutoPtr_IRuntimeModelModule_int_{(decltype(CAutoPtr_IRuntimeModelModule_int_::m_pPointer))((IRuntimeModelModule *)0x0)};
}

// 0x2c5888 CRuntimeModelManager::~CRuntimeModelManager
CRuntimeModelManager::~CRuntimeModelManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// int __in_chrg;
  for (int i = 0; i < 0x42c; i++) {
    this->m_modelModules[i].m_pPointer = nullptr;
  }

  return;
}

// 0x2c58e8 CRuntimeModelManager::DeleteRuntimeModelModule
void CRuntimeModelManager::DeleteRuntimeModelModule(struct CAutoPtr_IRuntimeModelModule_int_ &piRegister) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
	// struct void_hamster__SHamsterDelete d;
  IRuntimeModelModule *pPointer;
  CAutoPtr_IRuntimeModelModule_int_ *pCVar1;
  int i;
  void_hamster__SHamsterDelete d;
  
  pCVar1 = this->m_modelModules;
  pPointer = piRegister.m_pPointer;
  piRegister.m_pPointer = nullptr;
                    /* inlined from
                       z:/Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Hacky_Release_Policy_Remover.h
                        */
                    /* end of inlined section */
  if (this->m_modelModules[0].m_pPointer == pPointer) {
                    /* end of inlined section */
    this->m_modelModules[0].m_pPointer = nullptr;
  }
  else {
    i = 1;
    do {
      pCVar1 = pCVar1 + 1;
      if (0x42b < i) goto LAB_002c593c;
      i = i + 1;
    } while (pCVar1->m_pPointer != pPointer);
    pCVar1->m_pPointer = nullptr;
  }
LAB_002c593c:
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(pPointer);
  return;
}

