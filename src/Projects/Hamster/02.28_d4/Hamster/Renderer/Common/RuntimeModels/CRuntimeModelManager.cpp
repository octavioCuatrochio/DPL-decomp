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
	// asm: one pointer walks &m_modelModules[i]; container IDs count from 0x400
	int containerID = 0x400;
	for (int i = 0; i < 0x42c; i++, containerID++) {
		CAutoPtr_IRuntimeModelModule_int_ &slot = this->m_modelModules[i];
		if (slot.m_pPointer != nullptr) {
			continue;
		}
		IRuntimeModelModule *module = (IRuntimeModelModule *)(hamster__CreateObject(EFactoryType_RuntimeModelModule));
		hamster__GetFactoryName(EFactoryType_RuntimeModelModule);
		if (module->Initialise(containerID, stripType, numModels, numVertsPerModel, PI_MATERIAL_HANDLE{hMaterial.handle_m})) {
			slot.m_pPointer = module;
			return CAutoPtr_IRuntimeModelModule_int_{module};
		}
		return CAutoPtr_IRuntimeModelModule_int_{nullptr};
	}
	return CAutoPtr_IRuntimeModelModule_int_{nullptr};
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

