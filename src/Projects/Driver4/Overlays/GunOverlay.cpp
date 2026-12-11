// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Overlays/GunOverlay.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/GunOverlay.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f6dd0 GunOverlay::GunOverlay
GunOverlay::GunOverlay(struct COverlays *pOverlays, int *pIDs) {
  SGameOverlaySpec *overlay;
  GunOverlay *pGVar2;
  GunOverlay *pGVar3;
  
  pGVar3 = this;
  pGVar2 = this;
  do {
    pGVar3 = (GunOverlay *)(pGVar3->m_pOvls + 1);
    overlay = pOverlays->GetOverlay(*pIDs, -1);
    pIDs = pIDs + 1;
    pGVar2->m_pOvls[0] = overlay;
    pGVar2 = (GunOverlay *)(pGVar2->m_pOvls + 1);
  } while ((uintptr_t)(pGVar3) < (uintptr_t)(&this->m_iCurrWeapon));
  this->m_iLastWeapon = 0;
  this->m_iCurrWeapon = 0;
}

// 0x1f6e60 GunOverlay::SetType
void GunOverlay::SetType(EWeapons eType) {
  if ((uint)eType < 0xf) {
                    /* WARNING: Switch is manually overridden */
    switch(eType) {
    default:
      this->m_iCurrWeapon = 0;
      return;
    case eWeapon70_Glock:
    case eWeapon00_DesertEagle:
      this->m_iCurrWeapon = 1;
      return;
    case eWeapon70_Magnum:
    case eWeapon00_P90:
      this->m_iCurrWeapon = 2;
      return;
    case eWeapon70_Uzi:
    case eWeapon00_MP7:
      this->m_iCurrWeapon = 3;
      return;
    case eWeapon70_AR10:
    case eWeapon00_Styer:
      this->m_iCurrWeapon = 4;
      return;
    case eWeapon70_Shotgun:
    case eWeapon00_Bullpup:
      this->m_iCurrWeapon = 5;
      return;
    case eWeapon70_GrenadeLauncher:
    case eWeapon00_HK69:
      this->m_iCurrWeapon = 6;
      return;
    case eWeapon00_MiniGun:
      this->m_iCurrWeapon = 7;
    }
  }
  return;
}

// 0x1f6ee8 GunOverlay::Update
void GunOverlay::Update() {
  if (this->m_iLastWeapon != this->m_iCurrWeapon) {
    this->EnableOverlay(this->m_iLastWeapon, false);
    this->EnableOverlay(this->m_iCurrWeapon, true);
    this->m_iLastWeapon = this->m_iCurrWeapon;
  }
  return;
}

// 0x1f6f38 GunOverlay::EnableOverlay
void GunOverlay::EnableOverlay(int index, bool bOn) {
  if (this->m_pOvls[index] != nullptr) {
    this->m_pOvls[index]->enabled = bOn;
  }
  return;
}

