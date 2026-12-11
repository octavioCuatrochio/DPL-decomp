// STATUS: PORTED untested: 0x2a6230(Initialise: PS2 crashes on every random input; hand-reviewed twice vs asm)
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CSkeleton.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CSkeleton.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a6230 CSkeleton::Initialise
void CSkeleton::Initialise(uint8 *pDataBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 bindpose[22];
	// struct MAm4 inversebindpose[22];
	// unsigned int uiNumHeirDefs;
	// unsigned int *p_uiPropData;
	// unsigned int i;
	// unsigned int j;
	// creator_function_return_type p;
	this->m_pSkeletonHeader = (s_SkeletonHeader *)pDataBuffer;
	this->m_pBones = (s_BoneData *)(pDataBuffer + 0x30);
	this->m_pParents = (uint32 *)(this->m_pBones + this->m_pSkeletonHeader->nBones);
	MAm4 bindpose[22];
	MAm4 inversebindpose[22];
	bindpose[0] = this->m_pBones[0].baseTransform;
	inversebindpose[0] = this->m_pBones[0].inverseTransform;
	inversebindpose[0].invertRotateTranslate(bindpose[0]);
	{
		AnimLib__Id id(this->m_pBones[0].boneName);
		this->m_pBones[0].boneHashedName = id.operator uint32();
	}
	if (1 < this->m_pSkeletonHeader->nBones) {
		uint32 *parents = this->m_pParents;
		unsigned int i = 1;
		while (true) {
			MAm4 product = bindpose[parents[i]].operator*(this->m_pBones[i].baseTransform);
			bindpose[i] = product;
			inversebindpose[i].invertRotateTranslate(bindpose[i]);
			this->m_pBones[i].inverseTransform = inversebindpose[i];
			{
				AnimLib__Id id(this->m_pBones[i].boneName);
				this->m_pBones[i].boneHashedName = id.operator uint32();
			}
			if (this->m_pSkeletonHeader->nBones <= i + 1) {
				break;
			}
			parents = this->m_pParents;
			i = i + 1;
		}
	}
	unsigned int paddedBones = this->m_pSkeletonHeader->nBones;
	uint32 *parents = this->m_pParents;
	if ((paddedBones & 3) != 0) {
		paddedBones = (paddedBones + 4) - (paddedBones & 3);
	}
	CPropLocatorManager *propLocators = (CPropLocatorManager *)hamster__CreateObject(EFactoryType_PropLocatorManager);
	hamster__GetFactoryName(EFactoryType_PropLocatorManager);
	this->m_piPropLocatorManager.m_pPointer = propLocators;
	propLocators->Initialise(parents[paddedBones], (uint8 *)(parents + paddedBones + 4));
}

// 0x2a64e8 CSkeleton::BuildHierarchyEx
void CSkeleton::BuildHierarchyEx(struct MAm4 *jointMatrices) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 *results;
	// unsigned int i;
	// The PS2 builds the world-space matrices in scratchpad RAM (0x70000f60); a local array is the PC equivalent.
	MAm4 results[22];
	results[0] = jointMatrices[0];
	jointMatrices[0] = results[0];
	for (unsigned int i = 1; i < 0x16; ++i) {
		if (i < this->m_pSkeletonHeader->nBones) {
			MAm4 product = results[(int)this->m_pParents[i]].operator*(jointMatrices[i]);
			results[i] = product;
			jointMatrices[i] = results[i];
		}
	}
}

// 0x2a7ed0 CSkeleton::~CSkeleton
CSkeleton::~CSkeleton() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  void_hamster__SHamsterDelete d;
  
  d = void_hamster__SHamsterDelete();

  (&d)->operator()((this->m_piPropLocatorManager).m_pPointer);

  return;
}

// 0x2a7f38 CSkeleton::BufferSize
uint32 CSkeleton::BufferSize() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 sizeOfBuffer;
	// uint32 nBones;
  CPropLocatorManager *pCVar1;
  int iVar3;
  uint32 uVar4;
  uint uVar5;
  uint32 uVar6;
  
  if (this->m_pSkeletonHeader == nullptr) {
    uVar6 = 0;
  }
  else {
    uVar5 = this->m_pSkeletonHeader->nBones;
    iVar3 = uVar5 * 0xb0;
    if ((uVar5 & 3) != 0) {
      uVar5 = (uVar5 + 4) - (uVar5 & 3);
    }
    pCVar1 = (this->m_piPropLocatorManager).m_pPointer;
    uVar6 = iVar3 + uVar5 * 4 + 0x40;
    if (pCVar1 != nullptr) {
      uVar4 = (pCVar1)->GetCount();
      if (uVar4 == 0) {
        return uVar6;
      }
      pCVar1 = (this->m_piPropLocatorManager).m_pPointer;
      uVar4 = (pCVar1)->GetCount();
      uVar6 = uVar4 * 0x50 + uVar6;
    }
  }
  return uVar6;
}

