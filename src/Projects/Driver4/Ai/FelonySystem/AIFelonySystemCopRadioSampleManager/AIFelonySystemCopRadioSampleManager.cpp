// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemCopRadioSampleManager/AIFelonySystemCopRadioSampleManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemCopRadioSampleManager/AIFelonySystemCopRadioSampleManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x13c8d0 AIFelonySystemCopRadioSampleManagerClass::GenerateEventReportage
void AIFelonySystemCopRadioSampleManagerClass::GenerateEventReportage(CopRadioEventEnum eCopRadioEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// ECopSpeech copRadioStatement[10];
	// uint8 copRadioStatementInsertIndex;
	// bool playerIsHidingInVehicle;
	// CopRadioEventEnum eCopRadioEvent;
	// uint32 inTimeOfLastEventReportage;
  IPlayer *pIVar1;
  CAutoPtr_CCharacter_int_ CVar2;
  uint uVar3;
  long lVar4;
  int iVar5;
  int *piVar6;
  ECopSpeech EVar7;
  int iVar8;
  bool directionAllowed;
  bool playerIsHidingInVehicle;
  CopRadioHeadingEnum CVar10;
  bool vehicleAllowed;
  HamsterRandomClass *pHVar11;
  ECopSpeech copRadioStatement [10];
  uint8 copRadioStatementInsertIndex;
  
  copRadioStatementInsertIndex = '\0';
  switch(eCopRadioEvent) {
  case E_CRE_START_CHASE:
    uVar3 = 0;
    EVar7 = ECopSpeech_ChaseInProgress;
    goto LAB_0013c9f8;
  case E_CRE_RESUME_CHASE:
    uVar3 = 0;
    EVar7 = ECopSpeech_DriveOnPath;
    goto LAB_0013c9f8;
  case E_CRE_VEHICLE_CHECK:
    if ((this->m_bPlayerIsBeingChased == false) || (this->m_bPlayerHasBeenDealtWith != false))
    goto switchD_0013c910_default;
    playerIsHidingInVehicle = false;
    pIVar1 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
    if (pIVar1 != (IPlayer *)0x0) {
      CVar2 = (pIVar1)->GetCharacter();
      lVar4 = ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->GetRelevantFelonyLevelIsVehicles(CAutoPtr_const_ICharacter_int_{(decltype(CAutoPtr_const_ICharacter_int_::m_pPointer))(CVar2.m_pPointer)}, (AIFelonySystemPatrolCarTypeEnum)(0));
      playerIsHidingInVehicle = lVar4 != 0;
    }
    uVar3 = (uint)copRadioStatementInsertIndex;
    if (playerIsHidingInVehicle) {
      EVar7 = ECopSpeech_Olive;
    }
    else {
      EVar7 = ECopSpeech_RunningACheck;
    }
    goto LAB_0013c9f8;
  case E_CRE_LOSE_CONTACT:
    uVar3 = 0;
    EVar7 = ECopSpeech_Escaped;
    goto LAB_0013c9f8;
  case E_CRE_PLAYER_FELONY_WIPED:
    uVar3 = 0;
    EVar7 = ECopSpeech_FelonyWiped;
    goto LAB_0013c9f8;
  case E_CRE_PLAYER_ARRESTED:
    uVar3 = 0;
    if (this->m_bFelonyIsAnonymous != false) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_Arrested;
    goto LAB_0013c9f8;
  case E_CRE_PLAYER_KILLED:
    uVar3 = 0;
    if (this->m_bFelonyIsAnonymous != false) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_Dead;
LAB_0013c9f8:
    copRadioStatementInsertIndex = (char)uVar3 + '\x01';
    copRadioStatement[uVar3] = EVar7;
    goto switchD_0013c910_default;
  case E_CRE_VEHICLE_FELONY:
    if (this->m_eLastVehicleFelonyType == E_FEL_VEHICLE_NONE) goto switchD_0013c910_default;
    copRadioStatementInsertIndex = this->m_bFelonyIsAnonymous != false;
    if ((bool)copRadioStatementInsertIndex) {
      copRadioStatement[0] = ECopSpeech_ReportsOf;
    }
    this->AppendCurrentVehicleFelonyPhrase(copRadioStatement, copRadioStatementInsertIndex);
    if (this->m_bPlayerIsBeingChased == false) {
      this->AppendLocationPhrase(copRadioStatement, copRadioStatementInsertIndex);
    }
    uVar3 = (uint)copRadioStatementInsertIndex;
    if (this->m_bFelonyIsAnonymous == false) {
      if (this->m_bPlayerIsBeingChased == false) {
        CVar10 = this->m_eCurrentHeading;
      }
      else {
        if (this->m_bPlayerHasBeenDealtWith == false) {
          iVar8 = (this->m_HamsterRandom).m_index;
          iVar5 = 0x10;
          if (iVar8 != 0) {
            iVar5 = iVar8 + -1;
          }
          (this->m_HamsterRandom).m_index = iVar5;
          piVar6 = (this->m_HamsterRandom).m_state + iVar5;
          *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
          pHVar11 = &this->m_HamsterRandom;
          playerIsHidingInVehicle = (float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] *
                  2.3283064e-10f < 0.25f;
          iVar8 = (this->m_HamsterRandom).m_index;
          iVar5 = 0x10;
          if (iVar8 != 0) {
            iVar5 = iVar8 + -1;
          }
          pHVar11->m_index = iVar5;
          piVar6 = (this->m_HamsterRandom).m_state + iVar5;
          *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
          directionAllowed = false;
          if ((float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.25f)
          {
            directionAllowed = this->m_eCurrentHeading != E_CRH_NONE;
            iVar8 = (this->m_HamsterRandom).m_index;
          }
          else {
            iVar8 = (this->m_HamsterRandom).m_index;
          }
          iVar5 = 0x10;
          if (iVar8 != 0) {
            iVar5 = iVar8 + -1;
          }
          pHVar11->m_index = iVar5;
          piVar6 = (this->m_HamsterRandom).m_state + iVar5;
          *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
          vehicleAllowed =
               (float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.25f
          ;
          goto LAB_0013d890;
        }
        CVar10 = this->m_eCurrentHeading;
      }
LAB_0013d1e4:
      playerIsHidingInVehicle = CVar10 != E_CRH_NONE;
LAB_0013d1fc:
      this->AppendSuspectDescriptionPhrase(copRadioStatement, copRadioStatementInsertIndex, false, playerIsHidingInVehicle, true);
      goto switchD_0013c910_default;
    }
    EVar7 = ECopSpeech_UnitDeployed;
    break;
  case E_CRE_WEAPON_FELONY:
    if (this->m_eLastWeaponFelonyType == E_FEL_WEAPON_NONE) goto switchD_0013c910_default;
    copRadioStatementInsertIndex = this->m_bFelonyIsAnonymous != false;
    if ((bool)copRadioStatementInsertIndex) {
      copRadioStatement[0] = ECopSpeech_ReportsOf;
    }
    this->AppendCurrentWeaponFelonyPhrase(copRadioStatement, copRadioStatementInsertIndex);
    if (this->m_bPlayerIsBeingChased == false) {
      this->AppendLocationPhrase(copRadioStatement, copRadioStatementInsertIndex);
    }
    uVar3 = (uint)copRadioStatementInsertIndex;
    if (this->m_bFelonyIsAnonymous == false) {
      if ((this->m_bPlayerIsBeingChased != false) && (this->m_bPlayerHasBeenDealtWith == false)) {
        iVar8 = (this->m_HamsterRandom).m_index;
        iVar5 = 0x10;
        if (iVar8 != 0) {
          iVar5 = iVar8 + -1;
        }
        (this->m_HamsterRandom).m_index = iVar5;
        piVar6 = (this->m_HamsterRandom).m_state + iVar5;
        *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
        uVar3 = (this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index];
        iVar8 = (this->m_HamsterRandom).m_index;
        iVar5 = 0x10;
        if (iVar8 != 0) {
          iVar5 = iVar8 + -1;
        }
        (this->m_HamsterRandom).m_index = iVar5;
        piVar6 = (this->m_HamsterRandom).m_state + iVar5;
        *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
        this->AppendSuspectDescriptionPhrase(copRadioStatement, copRadioStatementInsertIndex, (float)uVar3 * 2.3283064e-10f < 0.25f, false, (float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.25f);
        goto switchD_0013c910_default;
      }
      playerIsHidingInVehicle = false;
      goto LAB_0013d1fc;
    }
    EVar7 = ECopSpeech_UnitDeployed;
    break;
  case E_CRE_INCAR_WEAPON_FELONY:
    if (this->m_eLastInCarWeaponFelonyType == E_FEL_INCAR_WEAPON_NONE)
    goto switchD_0013c910_default;
    copRadioStatementInsertIndex = this->m_bFelonyIsAnonymous != false;
    if ((bool)copRadioStatementInsertIndex) {
      copRadioStatement[0] = ECopSpeech_ReportsOf;
    }
    this->AppendCurrentInCarWeaponFelonyPhrase(copRadioStatement, copRadioStatementInsertIndex);
    if (this->m_bPlayerIsBeingChased == false) {
      this->AppendLocationPhrase(copRadioStatement, copRadioStatementInsertIndex);
    }
    uVar3 = (uint)copRadioStatementInsertIndex;
    if (this->m_bFelonyIsAnonymous == false) {
      if (this->m_bPlayerIsBeingChased == false) {
        CVar10 = this->m_eCurrentHeading;
      }
      else {
        if (this->m_bPlayerHasBeenDealtWith == false) {
          iVar8 = (this->m_HamsterRandom).m_index;
          iVar5 = 0x10;
          if (iVar8 != 0) {
            iVar5 = iVar8 + -1;
          }
          (this->m_HamsterRandom).m_index = iVar5;
          piVar6 = (this->m_HamsterRandom).m_state + iVar5;
          *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
          pHVar11 = &this->m_HamsterRandom;
          playerIsHidingInVehicle = (float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] *
                  2.3283064e-10f < 0.25f;
          iVar8 = (this->m_HamsterRandom).m_index;
          iVar5 = 0x10;
          if (iVar8 != 0) {
            iVar5 = iVar8 + -1;
          }
          pHVar11->m_index = iVar5;
          piVar6 = (this->m_HamsterRandom).m_state + iVar5;
          *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
          directionAllowed = false;
          if ((float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.25f)
          {
            directionAllowed = this->m_eCurrentHeading != E_CRH_NONE;
            iVar8 = (this->m_HamsterRandom).m_index;
          }
          else {
            iVar8 = (this->m_HamsterRandom).m_index;
          }
          iVar5 = 0x10;
          if (iVar8 != 0) {
            iVar5 = iVar8 + -1;
          }
          pHVar11->m_index = iVar5;
          piVar6 = (this->m_HamsterRandom).m_state + iVar5;
          *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
          vehicleAllowed =
               (float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.25f
          ;
          goto LAB_0013d890;
        }
        CVar10 = this->m_eCurrentHeading;
      }
      goto LAB_0013d1e4;
    }
    EVar7 = ECopSpeech_UnitDeployed;
    break;
  case E_CRE_CHANGE_HEADING:
    if ((this->m_bPlayerIsBeingChased == false) || ((this->m_bPlayerHasBeenDealtWith != false || (this->m_bFelonyIsAnonymous != false))))
    goto switchD_0013c910_default;
    iVar8 = (this->m_HamsterRandom).m_index;
    iVar5 = 0x10;
    if (iVar8 != 0) {
      iVar5 = iVar8 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar5;
    piVar6 = (this->m_HamsterRandom).m_state + iVar5;
    copRadioStatementInsertIndex = '\x01';
    copRadioStatement[0] = ECopSpeech_SuspectIs;
    *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      this->AppendLocationPhrase(copRadioStatement, copRadioStatementInsertIndex);
    }
    goto LAB_0013d43c;
  case E_CRE_CHANGE_LOCATION:
    if (((this->m_bPlayerIsBeingChased == false) || (this->m_bPlayerHasBeenDealtWith != false)) || (this->m_bFelonyIsAnonymous != false)) goto switchD_0013c910_default;
    copRadioStatementInsertIndex = '\x01';
    copRadioStatement[0] = ECopSpeech_SuspectIs;
    this->AppendLocationPhrase(copRadioStatement, copRadioStatementInsertIndex);
    iVar8 = (this->m_HamsterRandom).m_index;
    iVar5 = 0x10;
    if (iVar8 != 0) {
      iVar5 = iVar8 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar5;
    piVar6 = (this->m_HamsterRandom).m_state + iVar5;
    *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
    if ((0.5f <= (float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f) || (this->m_eCurrentHeading == E_CRH_NONE))
    goto switchD_0013c910_default;
LAB_0013d43c:
    this->AppendDirectionPhrase(copRadioStatement, copRadioStatementInsertIndex);
    goto switchD_0013c910_default;
  case E_CRE_CHANGE_VEHICLE:
    if (((this->m_bPlayerIsBeingChased != false) && (this->m_bPlayerHasBeenDealtWith == false)) && (this->m_bFelonyIsAnonymous == false)) {
      copRadioStatementInsertIndex = '\x01';
      copRadioStatement[0] = ECopSpeech_SuspectIs;
      this->AppendVehiclePhrase(copRadioStatement, copRadioStatementInsertIndex);
    }
    goto switchD_0013c910_default;
  case E_CRE_UNIT_DEPLOYED:
    if ((this->m_bPlayerIsBeingChased == false) || (uVar3 = 0, this->m_bPlayerHasBeenDealtWith != false)) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_UnitDeployed;
    break;
  case E_CRE_BACKUP_UNITS_DEPLOYED:
    if ((this->m_bPlayerIsBeingChased == false) || (uVar3 = 0, this->m_bPlayerHasBeenDealtWith != false)) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_BackupDeployed;
    break;
  case E_CRE_SWAT_DEPLOYED:
    if ((this->m_bPlayerIsBeingChased == false) || (uVar3 = 0, this->m_bPlayerHasBeenDealtWith != false)) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_SWATDeployed;
    break;
  case E_CRE_HELIPCOPTER_DEPLOYED:
    if ((this->m_bPlayerIsBeingChased == false) || (uVar3 = 0, this->m_bPlayerHasBeenDealtWith != false)) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_ChopperDeployed;
    break;
  case E_CRE_ROADBLOCK:
    if ((this->m_bPlayerIsBeingChased == false) || (uVar3 = 0, this->m_bPlayerHasBeenDealtWith != false)) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_BackupDeployed;
    break;
  case E_CRE_COP_CAR_DESTROYED:
    if ((this->m_bPlayerIsBeingChased == false) || (uVar3 = 0, this->m_bPlayerHasBeenDealtWith != false)) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_DriveOffRoad;
    break;
  case E_CRE_HELICOPTER_DESTROYED:
    if ((this->m_bPlayerIsBeingChased == false) || (uVar3 = 0, this->m_bPlayerHasBeenDealtWith != false)) goto switchD_0013c910_default;
    EVar7 = ECopSpeech_ChopperDown;
    break;
  case E_CRE_CHATTER_REQUIRED:
    if ((this->m_bPlayerIsBeingChased == false) || (this->m_bPlayerHasBeenDealtWith != false))
    goto switchD_0013c910_default;
    iVar8 = (this->m_HamsterRandom).m_index;
    iVar5 = 0x10;
    if (iVar8 != 0) {
      iVar5 = iVar8 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar5;
    piVar6 = (this->m_HamsterRandom).m_state + iVar5;
    *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
    pHVar11 = &this->m_HamsterRandom;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.25f) {
      iVar8 = (this->m_HamsterRandom).m_index;
      iVar5 = 0x10;
      if (iVar8 != 0) {
        iVar5 = iVar8 + -1;
      }
      pHVar11->m_index = iVar5;
      piVar6 = (this->m_HamsterRandom).m_state + iVar5;
      *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
      playerIsHidingInVehicle = (float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.75f;
      iVar8 = (this->m_HamsterRandom).m_index;
      iVar5 = 0x10;
      if (iVar8 != 0) {
        iVar5 = iVar8 + -1;
      }
      pHVar11->m_index = iVar5;
      piVar6 = (this->m_HamsterRandom).m_state + iVar5;
      *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
      directionAllowed = false;
      if ((float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.75f) {
        directionAllowed = this->m_eCurrentHeading != E_CRH_NONE;
        iVar8 = (this->m_HamsterRandom).m_index;
      }
      else {
        iVar8 = (this->m_HamsterRandom).m_index;
      }
      iVar5 = 0x10;
      if (iVar8 != 0) {
        iVar5 = iVar8 + -1;
      }
      pHVar11->m_index = iVar5;
      piVar6 = (this->m_HamsterRandom).m_state + iVar5;
      *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
      vehicleAllowed =
           (float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.75f;
LAB_0013d890:
      this->AppendSuspectDescriptionPhrase(copRadioStatement, copRadioStatementInsertIndex, playerIsHidingInVehicle, directionAllowed, vehicleAllowed);
      goto switchD_0013c910_default;
    }
    iVar8 = (this->m_HamsterRandom).m_index;
    iVar5 = 0x10;
    if (iVar8 != 0) {
      iVar5 = iVar8 + -1;
    }
    pHVar11->m_index = iVar5;
    piVar6 = (this->m_HamsterRandom).m_state + iVar5;
    *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
    uVar3 = 0;
    if ((float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.33f) {
      EVar7 = ECopSpeech_ResistingArrest;
    }
    else {
      iVar8 = (this->m_HamsterRandom).m_index;
      iVar5 = 0x10;
      if (iVar8 != 0) {
        iVar5 = iVar8 + -1;
      }
      pHVar11->m_index = iVar5;
      piVar6 = (this->m_HamsterRandom).m_state + iVar5;
      *piVar6 = *piVar6 + (this->m_HamsterRandom).m_state[(iVar5 + 5) % 0x11];
      uVar3 = 0;
      if ((float)(uint)(this->m_HamsterRandom).m_state[pHVar11->m_index] * 2.3283064e-10f < 0.5f) {
        EVar7 = ECopSpeech_ShootOnSight;
      }
      else {
        EVar7 = ECopSpeech_RunningACheck;
      }
    }
    break;
  default:
    goto switchD_0013c910_default;
  }
  copRadioStatementInsertIndex = (char)uVar3 + '\x01';
  copRadioStatement[uVar3] = EVar7;
switchD_0013c910_default:
  if (copRadioStatementInsertIndex != '\0') {
    this->m_CopRadioEventStatusClassArray[eCopRadioEvent].m_ui32TimeOfLastEventReportage =
         this->m_ui32EventTimer;
    this->m_ui8SizeOfLastReportage = copRadioStatementInsertIndex;
    this->m_ui32TimeOfLastReportage = this->m_ui32EventTimer;
    ((CCopSoundManager *)(_7hamster_g_aSingletons[0x67]))->CCopSoundManager::TriggerSpeech(copRadioStatement, (uint)copRadioStatementInsertIndex);
  }
  return;
}

// 0x13da90 AIFelonySystemCopRadioSampleManagerClass::AppendDirectionPhrase
void AIFelonySystemCopRadioSampleManagerClass::AppendDirectionPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {
  byte bVar1;
  uint uVar2;
  ECopSpeech EVar3;
  
  bVar1 = copRadioStatementInsertIndex;
  copRadioStatementInsertIndex = bVar1 + 1;
  copRadioStatement[bVar1] = ECopSpeech_Heading;
  switch(this->m_eCurrentHeading) {
  default:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_North;
    break;
  case E_CRH_NORTH_EAST:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_NorthEast;
    break;
  case E_CRH_EAST:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_East;
    break;
  case E_CRH_SOUTH_EAST:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_SouthEast;
    break;
  case E_CRH_SOUTH:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_South;
    break;
  case E_CRH_SOUTH_WEST:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_SouthWest;
    break;
  case E_CRH_WEST:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_West;
    break;
  case E_CRH_NORTH_WEST:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_NorthWest;
  }
  copRadioStatementInsertIndex = (char)uVar2 + '\x01';
  copRadioStatement[uVar2] = EVar3;
  return;
}

// 0x13db58 AIFelonySystemCopRadioSampleManagerClass::AppendLocationPhrase
void AIFelonySystemCopRadioSampleManagerClass::AppendLocationPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {
  byte bVar1;
  uint uVar2;
  ECopSpeech EVar3;
  
  switch(this->m_eCurrentLocation) {
  case E_CRL_NEW_JERSEY:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_NewJersey;
    break;
  case E_CRL_BRONX:
    bVar1 = copRadioStatementInsertIndex;
    copRadioStatementInsertIndex = bVar1 + 1;
    copRadioStatement[bVar1] = ECopSpeech_Bronx;
    return;
  case E_CRL_HARLEM:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_Harlem;
    break;
  default:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_Manhattan;
    break;
  case E_CRL_QUEENS:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_Queens;
    break;
  case E_CRL_BROOKLYN:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar3 = ECopSpeech_Brooklyn;
  }
  copRadioStatementInsertIndex = (char)uVar2 + '\x01';
  copRadioStatement[uVar2] = EVar3;
  return;
}

// 0x13dbf8 AIFelonySystemCopRadioSampleManagerClass::AppendVehiclePhrase
void AIFelonySystemCopRadioSampleManagerClass::AppendVehiclePhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ pCharacter;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification;
	IPlayer *pPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
	if (pPlayer == nullptr) return;
	CAutoPtr_CCharacter_int_ pCharacter = pPlayer->GetCharacter();
	if (pCharacter.m_pPointer == nullptr) return;
	CAutoPtr_IVehicle_int_ piVehicle = pCharacter.m_pPointer->GetVehicle();
	ECopSpeech speech;
	if (piVehicle.m_pPointer == nullptr) {
		speech = ECopSpeech_OnFoot;
	} else {
		CAutoPtr_const_IVehicleSpecification_int_ piSpecification = piVehicle.m_pPointer->GetSpecification();
		CVehicleSpecification *spec = (CVehicleSpecification *)piSpecification.m_pPointer;
		eVehicleType cls = spec->GetVehicleClass();
		if (cls == eVehicleType_Bike || cls == eVehicleType_RoadBike || cls == eVehicleType_Moped) {
			copRadioStatement[copRadioStatementInsertIndex++] = ECopSpeech_OnA;
			copRadioStatement[copRadioStatementInsertIndex++] = ECopSpeech_Vehicle_Motorcycle;
			return;
		}
		copRadioStatement[copRadioStatementInsertIndex++] = ECopSpeech_InA;
		IVehicleSoundSpecManager *mgr = (IVehicleSoundSpecManager *)_7hamster_g_aSingletons[0x69];
		SVehicleSoundSpec *vs = mgr->GetVehicleSoundSpec(spec->GetVehicleType());
		switch (vs->vehicleType) {
		case 2: return;
		case 4: speech = ECopSpeech_Vehicle_Truck; break;
		case 8: speech = ECopSpeech_Vehicle_FireTruck; break;
		case 0x10: speech = ECopSpeech_Vehicle_Coupe; break;
		case 0x20: speech = ECopSpeech_Vehicle_Convertible; break;
		case 0x40: speech = ECopSpeech_Vehicle_Bus; break;
		case 0x80: speech = ECopSpeech_Vehicle_Bulldozer; break;
		case 0x100: speech = ECopSpeech_Vehicle_Ambulance; break;
		case 0x200: speech = ECopSpeech_Vehicle_4x4; break;
		case 0x400: speech = ECopSpeech_Vehicle_Hatchback; break;
		case 0x800: speech = ECopSpeech_Vehicle_Hotrod; break;
		case 0x1000: speech = ECopSpeech_Vehicle_Limo; break;
		case 0x2000: speech = ECopSpeech_Vehicle_PatrolCar; break;
		case 0x4000: speech = ECopSpeech_Vehicle_Sportscar; break;
		case 0x8000: speech = ECopSpeech_Vehicle_StationWagon; break;
		case 0x10000: speech = ECopSpeech_Vehicle_Tank; break;
		case 0x20000: speech = ECopSpeech_Vehicle_Taxi; break;
		case 0x40000: speech = ECopSpeech_Vehicle_Van; break;
		default: speech = ECopSpeech_Vehicle_Sedan; break;
		}
	}
	copRadioStatement[copRadioStatementInsertIndex++] = speech;
}

// 0x13df80 AIFelonySystemCopRadioSampleManagerClass::AppendSuspectDescriptionPhrase
void AIFelonySystemCopRadioSampleManagerClass::AppendSuspectDescriptionPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex, bool locationAllowed, bool directionAllowed, bool vehicleAllowed) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int permutation[3];
	// uint8 permutationIndex;
	if (locationAllowed || directionAllowed || vehicleAllowed) {
		copRadioStatement[copRadioStatementInsertIndex++] = ECopSpeech_SuspectIs;
	}
	HamsterRandomClass &rnd = this->m_HamsterRandom;
	// inlined HamsterRandomClass::asInt32 (twice)
	rnd.m_index = (rnd.m_index != 0) ? rnd.m_index - 1 : 0x10;
	rnd.m_state[rnd.m_index] += rnd.m_state[(rnd.m_index + 5) % 0x11];
	uint32 first = (uint32)rnd.m_state[rnd.m_index];
	rnd.m_index = (rnd.m_index != 0) ? rnd.m_index - 1 : 0x10;
	rnd.m_state[rnd.m_index] += rnd.m_state[(rnd.m_index + 5) % 0x11];
	uint32 permutation[3];
	permutation[0] = first % 3;
	permutation[1] = (permutation[0] + ((uint32)rnd.m_state[rnd.m_index] & 1u) + 1) % 3;
	permutation[2] = (3 - permutation[1]) - permutation[0];
	for (uint32 permutationIndex = 0; permutationIndex < 3; permutationIndex++) {
		switch (permutation[permutationIndex]) {
		case 1:
			if (directionAllowed) AppendDirectionPhrase(copRadioStatement, copRadioStatementInsertIndex);
			break;
		case 0:
			if (locationAllowed) AppendLocationPhrase(copRadioStatement, copRadioStatementInsertIndex);
			break;
		case 2:
			if (vehicleAllowed) AppendVehiclePhrase(copRadioStatement, copRadioStatementInsertIndex);
			break;
		default:
			break;
		}
	}
}

// 0x13e198 AIFelonySystemCopRadioSampleManagerClass::AppendCurrentVehicleFelonyPhrase
void AIFelonySystemCopRadioSampleManagerClass::AppendCurrentVehicleFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {
  int iVar1;
  uint uVar2;
  int iVar3;
  int *piVar4;
  ECopSpeech EVar5;
  
  switch(this->m_eLastVehicleFelonyType) {
  case E_FEL_COLLISION_CIV_VEHICLE_MEDIUM:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_Collision;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_CarelessDriving;
    }
    break;
  case E_FEL_COLLISION_CIV_VEHICLE_HARD:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_Collision;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_RecklessDriving;
    }
    break;
  case E_FEL_COLLISION_CIV_PED_WOUNDED:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_HitAndRun;
    break;
  case E_FEL_COLLISION_CIV_PED_KILLED:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_HitAndRun;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_PedKilledRunOver;
    }
    break;
  case E_FEL_COLLISION_COP_PED_WOUNDED:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_CopRunover;
    break;
  case E_FEL_COLLISION_COP_PED_KILLED:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_CopRunover;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_CopKilled;
    }
    break;
  case E_FEL_COLLISION_SCENERY_MEDIUM:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_Collision;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_CarelessDriving;
    }
    break;
  case E_FEL_COLLISION_SCENERY_HARD:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_Collision;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_RecklessDriving;
    }
    break;
  case E_FEL_COLLISION_SMASHABLE:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_CarelessDriving;
    break;
  case E_FEL_OFFROAD:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_DriveOffRoad;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_DriveOnPath;
    }
    break;
  case E_FEL_TRAFFIC_SPEEDING:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_Speeding;
    break;
  case E_FEL_TRAFFIC_REDLIGHT:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_RunRedLight;
    break;
  case E_FEL_TRAFFIC_SKIDDING:
    iVar1 = (this->m_HamsterRandom).m_index;
    iVar3 = 0x10;
    if (iVar1 != 0) {
      iVar3 = iVar1 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar3;
    piVar4 = (this->m_HamsterRandom).m_state + iVar3;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar3 + 5) % 0x11];
    EVar5 = ECopSpeech_CarelessDriving;
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < 0.5f) {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
    }
    else {
      uVar2 = (uint)*(&copRadioStatementInsertIndex);
      EVar5 = ECopSpeech_RecklessDriving;
    }
    break;
  case E_FEL_TRAFFIC_SCARING_PEDS:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_EndangeringPeds;
    break;
  case E_FEL_TRAFFIC_SPEEDING_DANGEROUS:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_ExcessiveSpeeding;
    break;
  case E_FEL_TRAFFIC_WRONGWAY:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_WrongWay;
    break;
  case E_FEL_TRAFFIC_EVADING_ARREST:
    uVar2 = (uint)*(&copRadioStatementInsertIndex);
    EVar5 = ECopSpeech_ResistingArrest;
    break;
  default:
    goto switchD_0013e1c4_default;
  }
  copRadioStatementInsertIndex = (char)uVar2 + '\x01';
  copRadioStatement[uVar2] = EVar5;
switchD_0013e1c4_default:
  return;
}

// 0x13e878 AIFelonySystemCopRadioSampleManagerClass::AppendCurrentWeaponFelonyPhrase
void AIFelonySystemCopRadioSampleManagerClass::AppendCurrentWeaponFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {
  uint uVar1;
  ECopSpeech EVar2;
  
  switch(this->m_eLastWeaponFelonyType) {
  case E_FEL_WEAPON_DRAW:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_ChaseInProgress;
    break;
  case E_FEL_WEAPON_FIRE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_ShotsFired;
    break;
  case E_FEL_WEAPON_DAMAGE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_ShotsFired;
    break;
  case E_FEL_WEAPON_DAMAGE_VEHICLE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_ShotsFired;
    break;
  case E_FEL_WEAPON_DAMAGE_VEHICLE_COP:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_CopShot;
    break;
  case E_FEL_WEAPON_CIV_WOUND:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_PedShot;
    break;
  case E_FEL_WEAPON_COP_WOUND:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_CopShot;
    break;
  case E_FEL_WEAPON_CIV_KILL:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_PedKilled;
    break;
  case E_FEL_WEAPON_COP_KILL:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_CopKilled;
    break;
  case E_FEL_WEAPON_GRENADE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_Explosion;
    break;
  case E_FEL_WEAPON_STANDONCOPVEHICLE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_ChaseInProgress;
    break;
  default:
    goto switchD_0013e898_caseD_b;
  case E_FEL_GTA_OCCUPIED_CIV:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_GTA;
    break;
  case E_FEL_GTA_UNOCCUPIED_COP:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_GTA;
    break;
  case E_FEL_GTA_OCCUPIED_COP:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_CopMeleed;
  }
  copRadioStatementInsertIndex = (char)uVar1 + '\x01';
  copRadioStatement[uVar1] = EVar2;
switchD_0013e898_caseD_b:
  return;
}

// 0x13e968 AIFelonySystemCopRadioSampleManagerClass::AppendCurrentInCarWeaponFelonyPhrase
void AIFelonySystemCopRadioSampleManagerClass::AppendCurrentInCarWeaponFelonyPhrase(ECopSpeech *copRadioStatement, uint8 &copRadioStatementInsertIndex) {
  uint uVar1;
  ECopSpeech EVar2;
  
  switch(this->m_eLastInCarWeaponFelonyType) {
  case E_FEL_INCAR_WEAPON_DRAW:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_ChaseInProgress;
    break;
  case E_FEL_INCAR_WEAPON_FIRE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_ShotsFired;
    break;
  case E_FEL_INCAR_WEAPON_DAMAGE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_PedShotDriveBy;
    break;
  case E_FEL_INCAR_WEAPON_DAMAGE_VEHICLE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_PedShotDriveBy;
    break;
  case E_FEL_INCAR_WEAPON_DAMAGE_VEHICLE_COP:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_CopShot;
    break;
  case E_FEL_INCAR_WEAPON_CIV_WOUND:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_PedShotDriveBy;
    break;
  case E_FEL_INCAR_WEAPON_COP_WOUND:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_CopShotDriveBy;
    break;
  case E_FEL_INCAR_WEAPON_CIV_KILL:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_PedKilled;
    break;
  case E_FEL_INCAR_WEAPON_COP_KILL:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_CopKilled;
    break;
  case E_FEL_INCAR_WEAPON_GRENADE:
    uVar1 = (uint)*(&copRadioStatementInsertIndex);
    EVar2 = ECopSpeech_Explosion;
    break;
  default:
    goto switchD_0013e988_default;
  }
  copRadioStatementInsertIndex = (char)uVar1 + '\x01';
  copRadioStatement[uVar1] = EVar2;
switchD_0013e988_default:
  return;
}

// 0x13ea28 AIFelonySystemCopRadioSampleManagerClass::Step
void AIFelonySystemCopRadioSampleManagerClass::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal timeSinceLastReportage;
	// MAreal probDueToRecencyOfReportage;
	// CopRadioEventEnum copRadioEventWithGreatestProbOfEventReportage;
	// MAreal greatestProbOfEventReportage;
	// uint32 inTimeOfLastEventOccurance;
	// uint32 copRadioEventAsInt;
	// MAreal timeSinceLastEventOccurance;
	// MAreal timeSinceLastEventReportage;
	// MAreal probDueToRecencyOfEventOccurance;
	// MAreal probDueToRecencyOfEventReportage;
	// MAreal overallProbOfEventReportage;
  byte bVar1;
  int iVar2;
  uint32 uVar3;
  int *piVar4;
  uint uVar5;
  AIFelonySystemCopRadioEventStatusClass *pAVar6;
  AIFelonySystemCopRadioEventDataClass *pAVar7;
  CopRadioEventEnum CVar8;
  int iVar9;
  CopRadioEventEnum eCopRadioEvent;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  uVar3 = this->m_ui32EventTimer + 1;
  uVar5 = uVar3 - this->m_ui32TimeOfLastReportage;
  this->m_ui32EventTimer = uVar3;
  if ((int)uVar5 < 0) {
    bVar1 = this->m_ui8SizeOfLastReportage;
  }
  else {
    bVar1 = this->m_ui8SizeOfLastReportage;
  }
  fVar13 = ((float)uVar5 - (float)((uint)bVar1 * 0x78)) * 0.0020833334f + -0.75000006f;
  if (4.0f < fVar13) {
    this->m_CopRadioEventStatusClassArray[0x14].m_ui32TimeOfLastEventOccurance =
         this->m_ui32EventTimer;
  }
  if (0.0f <= fVar13) {
    if (1.0f < fVar13) {
      fVar13 = 1.0f;
    }
  }
  else {
    fVar13 = 0.0f;
  }
  eCopRadioEvent = E_CRE_NONE;
  if (0.0f < fVar13) {
    iVar2 = (this->m_HamsterRandom).m_index;
    pAVar7 = _40AIFelonySystemCopRadioSampleManagerClass_m_CopRadioEventDataClassArray;
    iVar9 = 0;
    CVar8 = E_CRE_START_CHASE;
    pAVar6 = this->m_CopRadioEventStatusClassArray;
    fVar12 = 0.0f;
    do {
      uVar5 = this->m_ui32EventTimer - pAVar6->m_ui32TimeOfLastEventOccurance;
      if ((int)uVar5 < 0) {
        uVar3 = pAVar6->m_ui32TimeOfLastEventReportage;
      }
      else {
        uVar3 = pAVar6->m_ui32TimeOfLastEventReportage;
      }
      fVar11 = (float)uVar5;
      fVar10 = (float)(this->m_ui32EventTimer - uVar3);
      if (fVar11 < fVar10) {
        fVar11 = 1.0f - fVar11 / (float)pAVar7->m_ui32MaxTimeSinceLastEventOccurance;
        if (fVar11 < 0.0f) {
          fVar11 = 0.0f;
        }
        if (fVar10 < (float)pAVar7->m_ui32MaxTimeSinceLastEventReportage) {
          fVar10 = 0.0f;
        }
        else {
          fVar10 = fVar10 / (float)pAVar7->m_ui32MaxTimeSinceLastEventReportage - 1.0f;
        }
        if (1.0f < fVar10) {
          fVar10 = 1.0f;
        }
        fVar11 = fVar13 * fVar11 * fVar10 * 0.1f * (float)pAVar7->m_ui32Priority;
        if (fVar12 < fVar11) {
          eCopRadioEvent = CVar8;
        }
        else {
          fVar11 = fVar12;
        }
      }
      else {
        fVar11 = fVar12;
      }
      CVar8 = (CopRadioEventEnum)(CVar8 + E_CRE_RESUME_CHASE);
      pAVar7 = pAVar7 + 1;
      iVar9 = iVar9 + 1;
      pAVar6 = pAVar6 + 1;
      fVar12 = fVar11;
    } while (iVar9 != 0x15);
    iVar9 = 0x10;
    if (iVar2 != 0) {
      iVar9 = iVar2 + -1;
    }
    (this->m_HamsterRandom).m_index = iVar9;
    piVar4 = (this->m_HamsterRandom).m_state + iVar9;
    *piVar4 = *piVar4 + (this->m_HamsterRandom).m_state[(iVar9 + 5) % 0x11];
    if ((float)(uint)(this->m_HamsterRandom).m_state[(this->m_HamsterRandom).m_index] * 2.3283064e-10f < fVar11) {
      this->GenerateEventReportage(eCopRadioEvent);
    }
  }
  return;
}

