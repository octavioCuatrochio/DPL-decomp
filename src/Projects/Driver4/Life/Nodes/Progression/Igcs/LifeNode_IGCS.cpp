// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Progression/Igcs/LifeNode_IGCS.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Progression/Igcs/LifeNode_IGCS.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c45e8 CLifeNode_IGCS::Activate
void CLifeNode_IGCS::Activate() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// struct SVehicleManipulationPacket packet;
	ILifePlayer *player = static_cast<ILifePlayer *>(((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1));
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverlays(false);
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(false);
	((CCharacterSoundManager *)_7hamster_g_aSingletons[0x60])->EnableCharacterSounds(false);
	player->Disable();
	CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour = player->GetDriverBehaviour();
	driverBehaviour.m_pPointer->InvalidateTarget();
	((CRumble *)_7hamster_g_aSingletons[ESingletonType_Rumble])->m_bEnabled = false;
	void_FragmentManager *fragments = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	fragments->RemoveFragments(EType_Rocket);
	fragments->RemoveFragments(EType_Grenade);
	fragments->RemoveFragments(EType_First);
	fragments->RemoveFragments(EType_NonPhysical);
	fragments->RemoveFragments(EType_StaticNonPhysical);
	fragments->RemoveFragments(EType_VehiclePanel);
	ICharacter *playerCharacter = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayerCharacter();
	CAutoPtr_IVehicle_int_ vehicle = playerCharacter->GetVehicle();
	if (vehicle.m_pPointer != nullptr) {
		SVehicleManipulationPacket packet;
		packet.fHornVolume = 0.0f;
		packet.bHandbrake = true;
		packet.bNitro = false;
		packet.bAction1 = false;
		packet.bBrakeIsPressed = false;
		packet.fThrust = 0.0f;
		packet.fBurnout = 0.0f;
		packet.fSteerValue = 0.0f;
		packet.fLeanFB = 0.0f;
		vehicle.m_pPointer->SendManipulationPacket(packet);
	}
}

// 0x1c4738 CLifeNode_IGCS::DeActivate
void CLifeNode_IGCS::DeActivate() {
	ILifePlayer *player = static_cast<ILifePlayer *>(((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1));
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverlays(true);
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(true);
	((CCharacterSoundManager *)_7hamster_g_aSingletons[0x60])->EnableCharacterSounds(true);
	((CRumble *)_7hamster_g_aSingletons[ESingletonType_Rumble])->m_bEnabled = true;
	player->Enable();
}

// 0x1c48f0 CLifeNode_IGCS::~CLifeNode_IGCS
CLifeNode_IGCS::~CLifeNode_IGCS() {
  bool isEnabled;

  isEnabled = (((BaseLifeNode *)this))->BaseLifeNode::IsEnabled();
  if (isEnabled) {
    this->DeActivate();
  }

  return;
}

// 0x1c4948 CLifeNode_IGCS::OnInitialise
void CLifeNode_IGCS::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  return;
}

// 0x1c4970 CLifeNode_IGCS::OnEnable
void CLifeNode_IGCS::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  ICharacter *playerCharacter;
  
  bVar1 = (this)->IsEnabled();
  if (!bVar1) {
    playerCharacter = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerCharacter();
    bVar1 = (playerCharacter)->IsDead();
    if (bVar1) {
      enabled = false;
      wireToFire = eWire_Fail;
    }
    else {
      if (this->m_activity == 1) {
        this->Activate();
        enabled = false;
      }
      else if (this->m_activity == 2) {
        this->DeActivate();
        enabled = false;
      }
      else {
        enabled = false;
      }
      wireToFire = eWire_Success;
    }
  }
  return;
}

// 0x1c4a30 CLifeNode_IGCS::OnDisable
void CLifeNode_IGCS::OnDisable() {
  return;
}

// 0x1c4a38 CLifeNode_IGCS::OnUpdate
int CLifeNode_IGCS::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

