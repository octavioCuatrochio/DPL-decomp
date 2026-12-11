// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/Common/COccluderManager_new.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/Common/COccluderManager_new.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c3b28 COccluderManager::COccluderManager
COccluderManager::COccluderManager() {
	m_maxOccludersInFrustum = 0;
	// the CFrustrum member constructors (empty loops on the PS2) are C++ member initialisation
	memset(&m_Frustra, 0, sizeof(m_Frustra));
	for (int i = 0; i < 9; i++) {
		m_pModules[i].nNumOccluders = 0;
		m_pModules[i].piModule.m_pPointer = nullptr;
		m_pModules[i].pOccluderData = nullptr;
	}
}

// 0x2c3c30 COccluderManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ COccluderManager::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bFound;
	// creator_function_return_type p;
	// uint i;
  bool bFound;
  IOccluderModule *pIVar2;
  IOccluderModule *pIVar3;
  uint i;
  
  pIVar2 = (IOccluderModule *)(hamster__CreateObject(EFactoryType_OccluderModule));
  hamster__GetFactoryName(EFactoryType_OccluderModule);
                    /* inlined from
                       z:/Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Hacky_Release_Policy_Remover.h
                        */
                    /* end of inlined section */
  bFound = false;
  if (this->m_pModules[0].piModule.m_pPointer == (IOccluderModule *)0x0) {
    this->m_pModules[0].piModule.m_pPointer = pIVar2;
LAB_002c3c94:
    bFound = true;
  }
  else {
    for (i = 1; i < 9; i = i + 1) {
      if (this->m_pModules[i].piModule.m_pPointer == (IOccluderModule *)0x0) {
        this->m_pModules[i].piModule.m_pPointer = pIVar2;
        goto LAB_002c3c94;
      }
    }
  }
  pIVar3 = (IOccluderModule *)0x0;
  if (bFound) {
    pIVar3 = pIVar2;
  }
  return CAutoPtr_IChunkDataModule_int_{(decltype(CAutoPtr_IChunkDataModule_int_::m_pPointer))((IChunkDataModule *)pIVar3)};
}

// 0x2c3cb8 COccluderManager::Build
void COccluderManager::Build(struct CAutoPtr_IViewport_int_ piViewportConst) {
	// locals in the PS2 build (incl. inlined callees):
	// int nCurrentRegion;
	// struct MAv4 cameraPos;
	// uint i;
	// struct MAv4 centre;
	// float lowerX;
	// float upperX;
	// float lowerZ;
	// float upperZ;
	// struct MAv4 boundingPoints[8];
	// MAreal x;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// struct OCCLUDER *pOccluders;
	// uint j;
	piViewportConst.m_pPointer->SetOccluders(&m_Frustra);
	if (m_Frustra.m_nNumUsedQuadFrustra != 0) {
		m_Frustra.SetViewFrustrumPresent(true);
	}
	MAv4 cameraPos = m_Frustra.m_vecCameraPos;
	int nCurrentRegion = -1;
	for (uint i = 0; i < 9; i++) {
		if (m_pModules[i].piModule.m_pPointer == nullptr) {
			m_pModules[i].nAddToFrustum = 0;
			continue;
		}
		MAv4 centre;
		memset(&centre, 0, sizeof(centre));
		if (!m_pModules[i].piModule.m_pPointer->GetCentre(centre)) {
			m_pModules[i].nAddToFrustum = 1;
			continue;
		}
		float upperZ = AP_F4(centre.m_Vector)[2] + 240.0f;
		float upperX = AP_F4(centre.m_Vector)[0] + 240.0f;
		float lowerX = AP_F4(centre.m_Vector)[0] - 240.0f;
		float lowerZ = AP_F4(centre.m_Vector)[2] - 240.0f;
		MAv4 boundingPoints[8];
		const float px[8] = {upperX, upperX, upperX, upperX, lowerX, lowerX, lowerX, lowerX};
		const float py[8] = {500.0f, 500.0f, -500.0f, -500.0f, 500.0f, 500.0f, -500.0f, -500.0f};
		const float pz[8] = {upperZ, lowerZ, upperZ, lowerZ, upperZ, lowerZ, upperZ, lowerZ};
		for (int k = 0; k < 8; k++) {
			AP_F4(boundingPoints[k].m_Vector)[0] = px[k];
			AP_F4(boundingPoints[k].m_Vector)[1] = py[k];
			AP_F4(boundingPoints[k].m_Vector)[2] = pz[k];
			AP_F4(boundingPoints[k].m_Vector)[3] = 1.0f;
		}
		if (m_Frustra.IsBoxFullyOccluded(boundingPoints)) {
			m_pModules[i].nAddToFrustum = 0;
			continue;
		}
		m_pModules[i].nAddToFrustum = 1;
		if (lowerX <= AP_F4(cameraPos.m_Vector)[0] && AP_F4(cameraPos.m_Vector)[0] <= upperX && lowerZ <= AP_F4(cameraPos.m_Vector)[2] && AP_F4(cameraPos.m_Vector)[2] <= upperZ) {
			nCurrentRegion = i;
		}
	}
	if (nCurrentRegion >= 0) {
		SOccluderModule &mod = m_pModules[nCurrentRegion];
		mod.piModule.m_pPointer->GetOccluders(&mod.nNumOccluders, &mod.pOccluderData);
		if (mod.nNumOccluders != 0) {
			OCCLUDER *pOccluders = mod.pOccluderData;
			uint j = 0;
			do {
				j++;
				m_Frustra.AddQuadOccluder(pOccluders->points[0], pOccluders->points[1], pOccluders->points[3], pOccluders->points[2]);
				pOccluders++;
			} while (j < mod.nNumOccluders);
		}
		mod.nAddToFrustum = 0;
	}
	for (uint i = 0; i < 9; i++) {
		if (m_pModules[i].nAddToFrustum != 0) {
			SOccluderModule &mod = m_pModules[i];
			mod.piModule.m_pPointer->GetOccluders(&mod.nNumOccluders, &mod.pOccluderData);
			if (mod.nNumOccluders != 0) {
				OCCLUDER *pOccluders = mod.pOccluderData;
				uint j = 0;
				do {
					j++;
					m_Frustra.AddQuadOccluder(pOccluders->points[0], pOccluders->points[1], pOccluders->points[3], pOccluders->points[2]);
					pOccluders++;
				} while (j < mod.nNumOccluders);
			}
		}
	}
	if (m_maxOccludersInFrustum < (uint)m_Frustra.m_nNumUsedQuadFrustra) {
		m_maxOccludersInFrustum = m_Frustra.m_nNumUsedQuadFrustra;
	}
}

// 0x2c5670 COccluderManager::~COccluderManager
COccluderManager::~COccluderManager() {

  return;
}

// 0x2c56a0 COccluderManager::DeleteModule
void COccluderManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &rpiModule) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bFound;
	// uint i;
	// struct IOccluderModule *p;
	// struct IChunkDataModule *from;
	// struct CAutoPtr_IChunkDataModule_int_ &rhs;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
  bool bFound;
  SOccluderModule *pSVar2;
  uint i;
  void_hamster__SHamsterDelete d;
  
                    /* end of inlined section */
  pSVar2 = this->m_pModules;
  bFound = false;
  i = 0;
  do {
    i = i + 1;
    if ((pSVar2->piModule).m_pPointer == (IOccluderModule *)rpiModule.m_pPointer) {
      (pSVar2->piModule).m_pPointer = nullptr;
      bFound = true;
    }
    pSVar2 = pSVar2 + 1;
  } while (i < 9);
  if (bFound) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()(rpiModule.m_pPointer);
  }
  return;
}

// 0x2c5700 COccluderManager::Clear
void COccluderManager::Clear(struct CAutoPtr_IViewport_int_ piViewport) {
  ((CPS2Viewport *)(piViewport.m_pPointer))->SetOccluders((CFrustrum *)0x0);
  return;
}

// 0x2c5720 COccluderManager::AddAntiOccluder
void COccluderManager::AddAntiOccluder(MAm4ref antiOccluder, uint32 roomMask) {
  if (g_bUseAntiOccluders) {
    ((CFrustrum *)(&this->m_Frustra))->CFrustrum::AddQuadAntiOccluder(AP_VEC<MAv4>((antiOccluder.m_Matrix).col[0]), AP_VEC<MAv4>((antiOccluder.m_Matrix).col[1]), AP_VEC<MAv4>((antiOccluder.m_Matrix).col[2]), AP_VEC<MAv4>((antiOccluder.m_Matrix).col[3]), roomMask);
  }
  return;
}

// 0x2c5760 COccluderManager::SetCurrentCameraRoomMask
void COccluderManager::SetCurrentCameraRoomMask(uint32 roomMask) {
  (this->m_Frustra).m_currentCameraRoomMask = roomMask;
  return;
}

