// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/packagemanager.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/packagemanager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x318290 findMaterial
struct Material *findMaterial(struct PI_MATERIAL_HANDLE handle, struct PS2ModelContainerData *thisContainer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2ModelContainerData *materialLocation;
	// unsigned int containerIndex;
	// unsigned int materialIndex;
	// struct Material *result;
	// unsigned int index;
	// int k;
  Tsc *pTVar1;
  unsigned int uVar2;
  int findEntry2;
  Material *pMVar4;
  uint key;
  PS2ModelContainerData *materialLocation;
  uint uVar6;
  
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
  key = handle.handle_m >> 0x10;
                    /* end of inlined section */
  pMVar4 = nullptr;
  uVar6 = handle.handle_m & 0xffff;
  if (key == 0xfffe) {
    pMVar4 = getMovieFrameMaterial();
    return pMVar4;
  }
  if (key < 0xffff) {
    if (key != 0xfffd) goto LAB_00318340;
    if (thisContainer == nullptr) goto LAB_003183b8;
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
    pTVar1 = dpl_ptr32<Tsc>((thisContainer->_anon24).tsc_m);
                    /* end of inlined section */
    if (pTVar1 != nullptr) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
      if (uVar6 < (ushort)pTVar1->numMaterials_m) {
        pMVar4 = (Material *)(pTVar1->identifier_m + uVar6 * 0x10 + 0x14);
      }
      goto LAB_003183b8;
    }
  }
  else {
    if (key == 0xffff) {
      uVar2 = 0xd;
      if (uVar6 != 0) {
        uVar2 = uVar6;
      }
      uVar2 = getRealBinNumber(uVar2);
      pMVar4 = getDummyMaterial(uVar2);
      return pMVar4;
    }
LAB_00318340:
                    /* end of inlined section */
    findEntry2 = ((HashTable *)(&modelContainerHashTable_g))->findEntry(key);
    if ((findEntry2 == -1) || (materialLocation = modelContainers_g[findEntry2], materialLocation == nullptr) ) {
      materialLocation = nullptr;
    }
    if (materialLocation == nullptr) goto LAB_003183b8;
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
    pTVar1 = dpl_ptr32<Tsc>((materialLocation->_anon24).tsc_m);
                    /* end of inlined section */
    if (pTVar1 != nullptr) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
      if (uVar6 < (ushort)pTVar1->numMaterials_m) {
        pMVar4 = (Material *)(pTVar1->identifier_m + uVar6 * 0x10 + 0x14);
      }
      else {
        pMVar4 = nullptr;
                    /* end of inlined section */
      }
      goto LAB_003183b8;
    }
  }
  pMVar4 = getDummyMaterial(0xd);
LAB_003183b8:
  if (pMVar4 == nullptr) {
    pMVar4 = getDummyMaterial(0xd);
  }
  return pMVar4;
}

// 0x3183e8 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x318418 initPackageManager
void initPackageManager(struct PS2Renderer *renderer) {
	(void)renderer;
	for (unsigned int i = 0; i < 128; i++) modelContainers_g[i] = nullptr;
}

// 0x318450 registerModelContainer
struct ModelContainerPrivateData *registerModelContainer(struct PS2ModelContainerData *container) {
	// locals in the PS2 build (incl. inlined callees):
	// int k;
  unsigned int k;
  
  k = ((HashTable *)(&modelContainerHashTable_g))->addEntry((uint)(ushort)container->containerID_m);
  modelContainers_g[k] = container;
  return modelContainerPrivate_g + k;
}

// 0x3184a8 unregisterModelContainer
void unregisterModelContainer(struct PS2ModelContainerData *container) {
	// locals in the PS2 build (incl. inlined callees):
	// int k;
  int k;
  
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
                    /* end of inlined section */
  k = ((HashTable *)(&modelContainerHashTable_g))->removeEntry((uint)(ushort)container->containerID_m);
  if (-1 < k) {
    modelContainers_g[k] = nullptr;
  }
  return;
}

// 0x3184e8 getFreeContainerID
int getFreeContainerID() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int result;
  int findEntry2;
  uint key;
  
  key = 0x801;
  while( true ) {
    findEntry2 = ((HashTable *)(&modelContainerHashTable_g))->findEntry(key);
    if ((findEntry2 == -1) || (0xbff < key)) break;
    key = key + 1;
  }
  return key;
}

// 0x318538 callModelContainerCallbacks
void callModelContainerCallbacks() {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2ModelContainer *modelContainer;
	if (!enableModelContainerCallbacks_g) return;
	for (unsigned int i = 0; i < 128; i++) {
		struct PS2ModelContainerData *container = modelContainers_g[i];
		if (container == nullptr) continue;
		struct PS2ModelContainer *modelContainer = dpl_ptr32<struct ModelContainerPrivateData>(container->privateData_m)->modelContainer;
		if (modelContainer != nullptr) modelContainer->draw();
	}
}

// 0x3185b0 getModel
struct Model *getModel(PI_MODEL_HANDLE modelID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2ModelContainerData *modelLocation;
	// int k;
  int k;
  Model *pMVar2;
  PS2ModelContainerData *this_;
  
  k = ((HashTable *)(&modelContainerHashTable_g))->findEntry(modelID.handle_m >> 0x10);
  if ((k == -1) || (this_ = modelContainers_g[k], this_ == nullptr)) {
    this_ = nullptr;
  }
  pMVar2 = nullptr;
  if (this_ != nullptr) {
    pMVar2 = this_->getModel(modelID);
  }
  return pMVar2;
}

// 0x318628 resetLastFrame
void resetLastFrame() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// struct PS2ModelContainerData *container;
  PS2ModelContainerData *this_;
  uint i;
  
  i = 0;
  resetLastFrameArray();
  do {
    this_ = modelContainers_g[i];
    if (this_ != nullptr) {
                    /* inlined from z:/projects/shared-all/include/ps2/modelcontainer.h */
                    /* end of inlined section */
      switch((this_->_anon16).containerTypeUINT32_m) {
      case 0:
      case 3:
      case 4:
        this_->resetLastFrame();
        break;
      case 1:
        this_->resetRuntimeLastFrame();
      default:
      }
    }
    i = i + 1;
  } while (i < 0x80);
  return;
}

// 0x3186c0 _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_packagemanager.cpp6qaaaa
void _GLOBAL__I_z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_packagemanager_cpp6qaaaa() {
	// __static_initialization_and_destruction_0(1, 0xffff), inlined
	new (&modelContainerHashTable_g) HashTable(7);
}

