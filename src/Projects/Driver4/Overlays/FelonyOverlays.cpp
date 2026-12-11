// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Overlays/FelonyOverlays.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/FelonyOverlays.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f5778 FelonyOverlays::FelonyOverlays
FelonyOverlays::FelonyOverlays(struct COverlays *pcOvl, int *pIDs, ESlideDirection vehicleDir, ESlideDirection playerDir) {
  bool bVar1;
  int iVar2;
  SGameOverlayGraphic *pSVar3;
  SGameOverlaySpec *pSVar4;
  long era;
  
  iVar2 = 0x12;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  iVar2 = 0x12;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  this->m_pcOverlays = pcOvl;
  pSVar3 = pcOvl->GetOverlayGraphic(*pIDs);
  this->m_pVehicleBG = pSVar3;
  pSVar3 = pcOvl->GetOverlayGraphic(pIDs[2]);
  this->m_pPlayerBG = pSVar3;
  era = ((CInitialisationData *)(_7hamster_g_aSingletons[ESingletonType_InitialisationData]))->GetEra();
  if (era == 0) {
    pSVar4 = pcOvl->GetOverlay(0xb2, -1);
    ((CFelonyDot *)(this->m_vehicleDots))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb3, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 1))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb4, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 2))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb5, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 3))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb6, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 4))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb7, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 5))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb8, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 6))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb9, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 7))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xba, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 8))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xbb, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 9))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xbc, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xbd, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xb))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xbe, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xc))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xbf, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xd))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc0, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xe))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc1, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xf))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc2, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc3, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x11))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc4, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x12))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc5, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x13))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0x9e, -1);
    ((CFelonyDot *)(this->m_characterDots))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0x9f, -1);
    ((CFelonyDot *)(this->m_characterDots + 1))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa0, -1);
    ((CFelonyDot *)(this->m_characterDots + 2))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa1, -1);
    ((CFelonyDot *)(this->m_characterDots + 3))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa2, -1);
    ((CFelonyDot *)(this->m_characterDots + 4))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa3, -1);
    ((CFelonyDot *)(this->m_characterDots + 5))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa4, -1);
    ((CFelonyDot *)(this->m_characterDots + 6))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa5, -1);
    ((CFelonyDot *)(this->m_characterDots + 7))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa6, -1);
    ((CFelonyDot *)(this->m_characterDots + 8))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa7, -1);
    ((CFelonyDot *)(this->m_characterDots + 9))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa8, -1);
    ((CFelonyDot *)(this->m_characterDots + 10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xa9, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xb))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xaa, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xc))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xab, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xd))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xac, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xe))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xad, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xf))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xae, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xaf, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x11))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb0, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x12))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xb1, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x13))->Initialise(pSVar4);
  }
  else {
    pSVar4 = pcOvl->GetOverlay(0xda, -1);
    ((CFelonyDot *)(this->m_vehicleDots))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xdb, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 1))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xdc, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 2))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xdd, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 3))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xde, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 4))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xdf, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 5))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe0, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 6))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe1, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 7))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe2, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 8))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe3, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 9))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe4, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe5, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xb))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe6, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xc))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe7, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xd))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe8, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xe))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xe9, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0xf))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xea, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xeb, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x11))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xec, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x12))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xed, -1);
    ((CFelonyDot *)(this->m_vehicleDots + 0x13))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc6, -1);
    ((CFelonyDot *)(this->m_characterDots))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(199, -1);
    ((CFelonyDot *)(this->m_characterDots + 1))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(200, -1);
    ((CFelonyDot *)(this->m_characterDots + 2))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xc9, -1);
    ((CFelonyDot *)(this->m_characterDots + 3))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xca, -1);
    ((CFelonyDot *)(this->m_characterDots + 4))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xcb, -1);
    ((CFelonyDot *)(this->m_characterDots + 5))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xcc, -1);
    ((CFelonyDot *)(this->m_characterDots + 6))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xcd, -1);
    ((CFelonyDot *)(this->m_characterDots + 7))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xce, -1);
    ((CFelonyDot *)(this->m_characterDots + 8))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xcf, -1);
    ((CFelonyDot *)(this->m_characterDots + 9))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd0, -1);
    ((CFelonyDot *)(this->m_characterDots + 10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd1, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xb))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd2, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xc))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd3, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xd))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd4, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xe))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd5, -1);
    ((CFelonyDot *)(this->m_characterDots + 0xf))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd6, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x10))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd7, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x11))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd8, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x12))->Initialise(pSVar4);
    pSVar4 = pcOvl->GetOverlay(0xd9, -1);
    ((CFelonyDot *)(this->m_characterDots + 0x13))->Initialise(pSVar4);
  }
}

// 0x1f6268 FelonyOverlays::SetValues
void FelonyOverlays::SetValues(float fVehicleFelony, float fCharacterFelony, float fSuspicion, bool bReleventFelonyIsVehicles) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 vehicleFelonyAsUint;
	// uint8 characterFelonyAsUint;
	// uint8 suspicionAsUint;
	// uint8 dotIndex;
	// uint128_t t1;
	// uint128_t t2;
	uint32 nVehicle = 0, nCharacter = 0, nSuspicion = 0;  // dot counts (uint8 range)
	if (fVehicleFelony == 1.0f) nVehicle = 0x14;
	else if (0.0f < fVehicleFelony) nVehicle = (uint32)((int)(fVehicleFelony * 20.0f + 1.0f)) & 0xff;
	if (fCharacterFelony == 1.0f) nCharacter = 0x14;
	else if (0.0f < fCharacterFelony) nCharacter = (uint32)((int)(fCharacterFelony * 20.0f + 1.0f)) & 0xff;
	if (fSuspicion == 1.0f) nSuspicion = 0x14;
	else if (0.0f < fSuspicion) nSuspicion = (uint32)((int)(fSuspicion * 20.0f + 1.0f)) & 0xff;
	const float redFaded[4] = {1.0f, 0.0f, 0.0f, 0.4f};
	const float red[4] = {1.0f, 0.0f, 0.0f, 1.0f};
	const float yellow[4] = {1.0f, 1.0f, 0.0f, 1.0f};
	MAv4 cRedFaded, cRed, cYellow;
	memcpy(&cRedFaded, redFaded, 16);
	memcpy(&cRed, red, 16);
	memcpy(&cYellow, yellow, 16);
	for (uint32 i = 0; i < 0x14; i++) {
		m_vehicleDots[i].Deactivate();
		m_characterDots[i].Deactivate();
	}
	if (bReleventFelonyIsVehicles) {
		for (uint32 i = 0; i < nCharacter; i++) m_characterDots[i].Activate(cRedFaded, cRedFaded, 1.0f);
		if (m_pPlayerBG != nullptr) {
			float c[4];
			memcpy(c, &m_pPlayerBG->vColour, 16);
			c[3] = 0.4f;
			memcpy(&m_pPlayerBG->vColour, c, 16);
		}
		if (0.0f < fVehicleFelony) {
			for (uint32 i = 0; i < nVehicle; i++) m_vehicleDots[i].Activate(cRed, cRed, 1.0f);
		} else {
			for (uint32 i = 0; i < nSuspicion; i++) m_vehicleDots[i].Activate(cYellow, cYellow, 1.0f);
		}
	} else {
		if (m_pPlayerBG != nullptr) {
			float c[4];
			memcpy(c, &m_pPlayerBG->vColour, 16);
			c[3] = 1.0f;
			memcpy(&m_pPlayerBG->vColour, c, 16);
		}
		if (0.0f < fCharacterFelony) {
			for (uint32 i = 0; i < nCharacter; i++) m_characterDots[i].Activate(cRed, cRed, 1.0f);
			IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
			CAutoPtr_CCharacter_int_ character = player->GetCharacter();
			CAutoPtr_IVehicle_int_ vehicle = character.m_pPointer->GetVehicle();
			if (vehicle.m_pPointer != nullptr) {
				for (uint32 i = 0; i < nVehicle; i++) m_vehicleDots[i].Activate(cRed, cRed, 1.0f);
			}
		} else {
			for (uint32 i = 0; i < nSuspicion; i++) m_characterDots[i].Activate(cYellow, cYellow, 1.0f);
		}
	}
}

// 0x1f6818 FelonyOverlays::~FelonyOverlays
FelonyOverlays::~FelonyOverlays() {
                    /* end of inlined section */
  return;
}

// 0x1f6840 FelonyOverlays::Update
void FelonyOverlays::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 dotIndex;
	for (uint32 i = 0; i < 0x14; i++) {
		m_vehicleDots[i].Update();
		m_characterDots[i].Update();
	}
}

