// STATUS: PORTED (full test run 2026-12-11: remaining diffs listed in the note below)
// note: VehicleToShootOffset returns the dpl.h ::ShootPositionOffset_Standing (0x453d50) where PS2 returns this file's same-valued static copy (0x475fc0; dpl.h drops duplicate-name file statics); EnterVehicleImmediate / CalculateAnimatedCharacterMatrix_Attached differ by float rounding on 1 trial; RemoveCharacterFromVehicle / GetAnimationRootMatrix differ on 1-2 garbage trials only
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/CCharacter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacter.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstdarg>
#include <cstdio>

// VU0 4-lane dot product as the PS2 does it (vmul, then vaddy/vaddz/vaddw into x).
static inline float cch_dot4(const float *a, const float *b) {
	return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
}

// m_piAttachMatrix holds the IGetMatrix (IMovingObject) sub-object of an IVehicle; the PS2 code
// steps back to the IVehicle with "p ? p - 4 : 0".
static inline IVehicle *cch_VehicleFromAttach(const IGetMatrix *p) {
	if (p == nullptr) {
		return nullptr;
	}
	return static_cast<IVehicle *>(static_cast<IMovingObject *>(const_cast<IGetMatrix *>(p)));
}

// .rodata float constants used by the collision functions (PS2 addresses 0x4403fc / 0x440400).
static const float kPlayerBallisticElasticity = -3.40282347e+38f; // 0x4403fc = 0xff7fffff (-FLT_MAX)
static const float kPlebBallisticElasticity = -3.40282347e+38f; // 0x440400 = 0xff7fffff (-FLT_MAX)
// PS2 strlwr (0x367d78): lower-cases A-Z in place.
static void cch_strlwr(char *p) {
	for (; *p != 0; p++) {
		if (*p >= 'A' && *p <= 'Z') {
			*p = (char)(*p + ('a' - 'A'));
		}
	}
}
static const float kRootDurationInit = -3.40282347e+38f;  // 0x4403f4 = 0xff7fffff (-FLT_MAX)
static const float kRootDurationReset = -3.40282347e+38f; // 0x4403f8 = 0xff7fffff (-FLT_MAX)

// 0x225370 CharacterData::VehicleToShootOffset
struct MAv4 &CharacterData::VehicleToShootOffset(Type__6_7852 vehicleType, eCharPositionType position) {
	// function-local statics: the globals CharacterData__VehicleToShootOffset__vehicleShootOffset(__guard)
	MAv4 (&vehicleShootOffset)[14][7] = CharacterData__VehicleToShootOffset__vehicleShootOffset;
	if (CharacterData__VehicleToShootOffset__vehicleShootOffset__guard == 0) {
		// PS2: the standing entries copy this file's static ShootPositionOffset_Standing (0x475fc0), which is not in
		// dpl.h; ::ShootPositionOffset_Standing (another file's copy) stands in for it.
		MAv4 standing = ::ShootPositionOffset_Standing;
		vehicleShootOffset[0][0] = standing;
		vehicleShootOffset[1][0] = standing;
		vehicleShootOffset[2][0] = standing;
		vehicleShootOffset[3][0] = standing;
		vehicleShootOffset[4][0] = standing;
		vehicleShootOffset[5][0] = standing;
		vehicleShootOffset[5][1] = standing;
		vehicleShootOffset[5][2] = standing;
		vehicleShootOffset[5][3] = standing;
		vehicleShootOffset[5][4] = standing;
		vehicleShootOffset[6][0] = standing;
		vehicleShootOffset[7][0] = standing;
		vehicleShootOffset[7][1] = standing;
		vehicleShootOffset[7][2] = standing;
		vehicleShootOffset[7][3] = standing;
		vehicleShootOffset[7][4] = standing;
		vehicleShootOffset[8][0] = standing;
		vehicleShootOffset[8][1] = standing;
		vehicleShootOffset[8][2] = standing;
		vehicleShootOffset[8][3] = standing;
		vehicleShootOffset[8][4] = standing;
		vehicleShootOffset[9][0] = standing;
		vehicleShootOffset[9][1] = standing;
		vehicleShootOffset[9][2] = standing;
		vehicleShootOffset[9][3] = standing;
		vehicleShootOffset[9][4] = standing;
		vehicleShootOffset[10][0] = standing;
		vehicleShootOffset[11][0] = standing;
		vehicleShootOffset[12][0] = standing;
		vehicleShootOffset[13][0] = standing;
		AP_SET4(vehicleShootOffset[0][1].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[0][2].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[0][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[0][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[1][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[1][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[2][1].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[2][2].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[2][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[2][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[3][1].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[3][2].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[3][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[3][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[4][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[4][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[6][2].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[6][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[6][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[11][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[11][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[12][2].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[12][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[12][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[13][2].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[13][3].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[13][4].m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(vehicleShootOffset[1][1].m_Vector, 0.4169999957084656f, 0.5630000233650208f, -0.1469999998807907f, 0.0f); // 0x3ed58106 0x3f1020c5 0xbe16872b
		AP_SET4(vehicleShootOffset[1][2].m_Vector, -0.45899999141693115f, 0.7630000114440918f, 0.05299999937415123f, 0.0f); // 0xbeeb020c 0x3f4353f8 0x3d591687
		AP_SET4(vehicleShootOffset[4][1].m_Vector, 0.6790000200271606f, 0.5040000081062317f, -0.029999999329447746f, 0.0f); // 0x3f2dd2f2 0x3f010625 0xbcf5c28f
		AP_SET4(vehicleShootOffset[4][2].m_Vector, -0.5860000252723694f, 0.574999988079071f, 0.26100000739097595f, 0.0f); // 0xbf160419 0x3f133333 0x3e85a1cb
		AP_SET4(vehicleShootOffset[6][1].m_Vector, -0.3529999852180481f, 0.33899998664855957f, 0.10000000149011612f, 0.0f); // 0xbeb4bc6a 0x3ead9168 0x3dcccccd
		AP_SET4(vehicleShootOffset[10][1].m_Vector, 0.4350000023841858f, 0.6029999852180481f, 0.0010000000474974513f, 0.0f); // 0x3edeb852 0x3f1a5e35 0x3a83126f
		AP_SET4(vehicleShootOffset[10][2].m_Vector, -0.3580000102519989f, 0.6970000267028809f, -0.004900000058114529f, 0.0f); // 0xbeb74bc7 0x3f326e98 0xbba0902e
		AP_SET4(vehicleShootOffset[10][3].m_Vector, 0.38100001215934753f, 0.765999972820282f, 0.5139999985694885f, 0.0f); // 0x3ec3126f 0x3f441893 0x3f039581
		AP_SET4(vehicleShootOffset[10][4].m_Vector, -0.4300000071525574f, 0.6449999809265137f, 0.04100000113248825f, 0.0f); // 0xbedc28f6 0x3f251eb8 0x3d27ef9e
		AP_SET4(vehicleShootOffset[11][1].m_Vector, 0.6650000214576721f, 0.5809999704360962f, 0.09000000357627869f, 0.0f); // 0x3f2a3d71 0x3f14bc6a 0x3db851ec
		AP_SET4(vehicleShootOffset[11][2].m_Vector, -0.46700000762939453f, 0.6800000071525574f, 0.01899999938905239f, 0.0f); // 0xbeef1aa0 0x3f2e147b 0x3c9ba5e3
		AP_SET4(vehicleShootOffset[12][1].m_Vector, -0.28999999165534973f, 0.33899998664855957f, 0.009999999776482582f, 0.0f); // 0xbe947ae1 0x3ead9168 0x3c23d70a
		AP_SET4(vehicleShootOffset[13][1].m_Vector, -0.3179999887943268f, 0.3840000033378601f, -0.050999999046325684f, 0.0f); // 0xbea2d0e5 0x3ec49ba6 0xbd50e560
		CharacterData__VehicleToShootOffset__vehicleShootOffset__guard = 1;
	}
	if (vehicleType == Pickup) {
		vehicleType = FWD;
	}
	if (vehicleType == Sedan) {
		vehicleType = Generic;
	}
	switch (vehicleType) {
	case None:
		break;
	case SportsCar:
	case Truck:
	case FWD:
		if (eCharPositionType_FrontRight < position) {
			if (position < eCharPositionType_BackLeft) {
				return vehicleShootOffset[10][position];
			}
			if (position < eCharPositionType_End) break;
		}
		return vehicleShootOffset[vehicleType][position];
	default:
		if (eCharPositionType_BackRight < position || position < eCharPositionType_BackLeft) {
			return vehicleShootOffset[vehicleType][position];
		}
		break;
	case SportsBike:
	case Motocross:
	case Chopper:
		return vehicleShootOffset[vehicleType][1];
	}
	return ::ShootPositionOffset_Standing;
}

// 0x2258d0 CharacterData::GetAnimationDuration
MAreal CharacterData::GetAnimationDuration(struct CharacterData *data, eAnimType anim, EVehicleDoor rootDoor) {
	float fDuration = -3.40282347e+38f;
	if (data == nullptr || anim < eAnimType_Bind) {
		return -1.1920929e-07f;
	}
	eCharPositionType positionType = eCharPositionType_GenericPosition;
	switch (rootDoor) {
	case EVehicleDoor_FrontLeft:
		positionType = eCharPositionType_Driver;
		break;
	case EVehicleDoor_FrontRight:
		positionType = eCharPositionType_FrontRight;
		break;
	case EVehicleDoor_MiddleLeft:
		positionType = eCharPositionType_RearLeft;
		break;
	case EVehicleDoor_MiddleRight:
		positionType = eCharPositionType_RearRight;
		break;
	case EVehicleDoor_BackLeft:
		positionType = eCharPositionType_BackLeft;
		break;
	case EVehicleDoor_BackRight:
		positionType = eCharPositionType_BackRight;
		break;
	default:
		break;
	}
	AnimLib__Id animID(GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
	                                   data->m_animDriveType, data->m_weaponAnimType, positionType, anim, false));
	if ((uint32)animID != 0) {
		HAnimClip animClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(animID);
		if (animClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
			fDuration = animClip.GetDuration();
		}
	}
	return fDuration;
}

// 0x225a08 CharacterData::GetAnimationRootTranslation
struct MAv4 CharacterData::GetAnimationRootTranslation(struct CharacterData *data, eAnimType anim, EVehicleDoor rootDoor) {
	MAv4 v4Root;
	AP_SET4(v4Root.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	if (data == nullptr || anim < eAnimType_None || eAnimType_Idle < anim) {
		return v4Root;
	}
	eCharPositionType positionType = eCharPositionType_GenericPosition;
	switch (rootDoor) {
	case EVehicleDoor_FrontLeft:
		positionType = eCharPositionType_Driver;
		break;
	case EVehicleDoor_FrontRight:
		positionType = eCharPositionType_FrontRight;
		break;
	case EVehicleDoor_MiddleLeft:
		positionType = eCharPositionType_RearLeft;
		break;
	case EVehicleDoor_MiddleRight:
		positionType = eCharPositionType_RearRight;
		break;
	case EVehicleDoor_BackLeft:
		positionType = eCharPositionType_BackLeft;
		break;
	case EVehicleDoor_BackRight:
		positionType = eCharPositionType_BackRight;
		break;
	default:
		break;
	}
	AnimLib__Id animID(GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
	                                   data->m_animDriveType, data->m_weaponAnimType, positionType, anim, false));
	if ((uint32)animID != 0) {
		HAnimClip animClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(animID);
		if (animClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
			v4Root = animClip.GetRootTranslation();
		}
	}
	return v4Root;
}

// 0x225b50 CharacterData::GetAnimationEventTime
MAreal CharacterData::GetAnimationEventTime(struct CharacterData *data, eAnimType anim, uint32 animEvent) {
	float fEventTime = -3.40282347e+38f;
	if (data != nullptr && eAnimType_Undef < anim && anim < eAnimType_End) {
		AnimLib__Id animID(GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
		                                   data->m_animDriveType, data->m_weaponAnimType, data->m_animPositionType,
		                                   anim, false));
		if ((uint32)animID != 0) {
			HAnimClip animClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(animID);
			if (animClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
				uint32 numEvents = animClip.GetNumEvents();
				CAnimClipEvent *pEventFound = nullptr;
				uint32 event = 0;
				if (numEvents != 0) {
					do {
						CAnimClipEvent *pEvent = animClip.GetEvent(event);
						event++;
						if (((1 << (pEvent->uiEventCode & 0x1f)) & animEvent) != 0) {
							pEventFound = pEvent;
						}
					} while (event < numEvents && pEventFound == nullptr);
				}
				if (pEventFound != nullptr) {
					fEventTime = pEventFound->m_fTime;
				}
			}
		}
	}
	return fEventTime;
}

// 0x225ca0 CCharacter::CCharacter
CCharacter::CCharacter() {
	// locals in the PS2 build (incl. inlined callees):
	// MAint i;
	// uint128_t t1;
	// uint128_t t2;
	// creator_function_return_type p;
  int i;
  BPPairListElement **ppBVar2;
  HAnimControl *pHVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar7 = 1.0f;
  fVar6 = 0.0f;
  fVar5 = 0.0f;
  fVar4 = 0.0f;

  for (i = 0xbe; i != -1; i = i + -1) {
  }
  ppBVar2 = (this->m_BPStaticOverlaps).m_OverlapArray.m_Elements + 0xf;
  i = 0xf;
  do {
    *ppBVar2 = (BPPairListElement *)0x0;
    i = i + -1;
    ppBVar2 = ppBVar2 + -1;
  } while (-1 < i);
  if (_10CCharacter_Static_bStaticsInitialised == false) {
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[0] = fVar4 * fVar4;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[1] = fVar5 * fVar5;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[2] = fVar6 * fVar6;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[3] = fVar7 * fVar7;
    AP_F4(_10CCharacter_Static_vecPlayerLOSCurrent.m_Vector)[3] = 1.0f;
    AP_F4(_10CCharacter_Static_vecPlayerLOSCurrent.m_Vector)[0] = 0.0f;
    AP_F4(_10CCharacter_Static_vecPlayerLOSCurrent.m_Vector)[1] = 0.0f;
    AP_F4(_10CCharacter_Static_vecPlayerLOSCurrent.m_Vector)[2] = 1.0f;
    AP_F4(_10CCharacter_Static_vecPlayerLOSPrevious.m_Vector)[0] = 0.0f;
    AP_F4(_10CCharacter_Static_vecPlayerLOSPrevious.m_Vector)[1] = 0.0f;
    AP_F4(_10CCharacter_Static_vecPlayerLOSPrevious.m_Vector)[2] = 1.0f;
    _10CCharacter_Static_bStaticsInitialised = true;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[0])[0] = fVar7;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[0])[1] = fVar4;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[0])[2] = fVar5;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[0])[3] = fVar6;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[1])[0] = fVar6;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[1])[1] = fVar7;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[1])[2] = fVar4;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[1])[3] = fVar5;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[2])[0] = fVar5;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[2])[1] = fVar6;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[2])[2] = fVar7;
    AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[2])[3] = fVar4;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[0])[0] = fVar7;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[0])[1] = fVar4;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[0])[2] = fVar5;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[0])[3] = fVar6;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[1])[0] = fVar6;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[1])[1] = fVar7;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[1])[2] = fVar4;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[1])[3] = fVar5;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[2])[0] = fVar5;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[2])[1] = fVar6;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[2])[2] = fVar7;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[2])[3] = fVar4;
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[3])[0] = AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[0];
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[3])[1] = AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[1];
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[3])[2] = AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[2];
    AP_F4(_10CCharacter_Static_matPlayerPrevious.m_Matrix.col[3])[3] = AP_F4(_10CCharacter_Static_matPlayerCurrent.m_Matrix.col[3])[3];
    AP_F4(_10CCharacter_Static_vecPlayerLOSPrevious.m_Vector)[3] = AP_F4(_10CCharacter_Static_vecPlayerLOSCurrent.m_Vector)[3];
  }
  i = 0;
  (this->m_BPStaticOverlaps).m_LastResetRegisterCounter = g_ResetRegisterCounter;
  do {
    ((BPStaticOverlaps *)(&this->m_BPStaticOverlaps))->BPStaticOverlaps::ResetLevel(i);
    i = i + 1;
  } while (i < 0x10);
  (this->m_BPStaticOverlaps).m_HighestActiveLevel = -1;
  pHVar3 = (HAnimControl *)(hamster__CreateObject(EFactoryType_HAnimControl));
  hamster__GetFactoryName(EFactoryType_HAnimControl);
  (this->m_data).m_piAnimControl.m_pPointer = pHVar3;
  (this->m_data).m_p_target.m_pPointer = (CTarget *)0x0;
  (this->m_data).m_observers = (ObserverNode *)0x0;
  (this->m_data).m_vehicle.m_pPointer = (IVehicle *)0x0;
  (this->m_data).m_requestedVehicle.m_pPointer = (IVehicle *)0x0;
}

// 0x225e60 CCharacter::~CCharacter
CCharacter::~CCharacter() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// MAint i;
	// int __in_chrg;
  CSfxReticule *this_00;
  HAnimControl *pPointer;
  int level;
  BPStaticOverlaps *this_01;
  void_hamster__SHamsterDelete d;

  AIManagerClearClimbingCharacter();
  if ((this->m_data).m_p_target.m_pPointer != (CTarget *)0x0) {
    ((CCharacterTargetManager *)(_7hamster_g_aSingletons[0x73]))->CCharacterTargetManager::DeleteTarget((this->m_data).m_p_target);
    if ((this->m_data).m_eRoleInLife != eCharacterRole_Player) {
      pPointer = (this->m_data).m_piAnimControl.m_pPointer;
      goto LAB_00225f04;
    }
    this_00 = ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::GetReticuleFX();
    ((CSfxReticule *)(this_00))->CSfxReticule::Invalidate();
  }
  pPointer = (this->m_data).m_piAnimControl.m_pPointer;
LAB_00225f04:
  d = void_hamster__SHamsterDelete();
  (&d)->operator()(pPointer);
  this_01 = &this->m_BPStaticOverlaps;
  (this->m_data).m_piAnimControl.m_pPointer = (HAnimControl *)0x0;
  (this->m_BPStaticOverlaps).m_LastResetRegisterCounter = g_ResetRegisterCounter;
  level = 0;
  do {
    ((BPStaticOverlaps *)(this_01))->BPStaticOverlaps::ResetLevel(level);
    level = level + 1;
  } while (level < 0x10);
  this_01->m_HighestActiveLevel = -1;
  ((BPStaticOverlaps *)(this_01))->BPStaticOverlaps::Reset();

  return;
}

// 0x226090 CCharacter::Initialise
void CCharacter::Initialise(struct MAv4 &v4Position, MAreal fHeading, ECharacterType characterType, EnumAnimCondition eCondition, ECharacterRoles eRole, struct MAv4 *velocity, bool strafe, struct CAutoPtr_IWeapon_int_ weapon, struct MAv4 *targetPosition, struct CAutoPtr_ICharacter_int_ targetCharacter, bool crouched, float health, bool full, bool justOutOfWater) {
	// locals in the PS2 build (incl. inlined callees):
	// bool crouched;
	// bool full;
	// bool justOutOfWater;
	// MAint i;
	auto *v4Position__p = &v4Position;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  MAv4 *pMVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  MAv4 *pMVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  int level;
  CharacterData *m_data;
  
  level = 0;
  (this->m_BPStaticOverlaps).m_LastResetRegisterCounter = g_ResetRegisterCounter;
  do {
    ((BPStaticOverlaps *)(&this->m_BPStaticOverlaps))->BPStaticOverlaps::ResetLevel(level);
    level = level + 1;
  } while (level < 0x10);
  (this->m_BPStaticOverlaps).m_HighestActiveLevel = -1;
  (this->m_data).m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
  this->CoreInitialise(characterType, eRole, full);
  if (1e-05f < health) {
    (this->m_data).m_health =
         BITCAST(MAreal,BITCAST(int,health) * (uint)(health < 1.5f) | (uint)(health >= 1.5f) * 0x3fc00000);
  }
  else {
    (this->m_data).m_health = 0.0f;
  }
  m_data = &this->m_data;
  ((MAm4 *)(&m_data->m_m4Matrix))->MAm4::setYRotation(fHeading);
  fVar13 = AP_F4(v4Position__p->m_Vector)[0];
  fVar15 = AP_F4(v4Position__p->m_Vector)[1];
  fVar16 = AP_F4(v4Position__p->m_Vector)[2];
  fVar17 = AP_F4(v4Position__p->m_Vector)[3];
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[3];
  fVar4 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[0];
  fVar5 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[1];
  fVar6 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[2];
  fVar7 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[3];
  fVar8 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[0];
  fVar10 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[1];
  fVar11 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[2];
  fVar12 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[3];
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[0] =
       AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[0];
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[3] = fVar3;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[1])[0] = fVar4;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[1])[1] = fVar5;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[1])[2] = fVar6;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[1])[3] = fVar7;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[2])[0] = fVar8;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[2])[1] = fVar10;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[2])[2] = fVar11;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[2])[3] = fVar12;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[0] = fVar13;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[1] = fVar15;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[2] = fVar16;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3])[3] = fVar17;
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0] = fVar13;
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1] = fVar15;
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2] = fVar16;
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3] = fVar17;
  (this->m_data).m_bDoNotDistanceCull = false;
  if (eRole == eCharacterRole_Player) {
    (this->m_data).m_bDoNotDistanceCull = true;
  }
  if (velocity == (MAv4 *)0x0) {
    (this->m_data).m_useStrafing = strafe;
  }
  else {
    fVar1 = AP_F4(velocity->m_Vector)[1];
    fVar2 = AP_F4(velocity->m_Vector)[2];
    fVar3 = AP_F4(velocity->m_Vector)[3];
    AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[0] = AP_F4(velocity->m_Vector)[0];
    AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[1] = fVar1;
    AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[2] = fVar2;
    AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[3] = fVar3;
    (this->m_data).m_useStrafing = strafe;
  }
  this->CopyWeapon(weapon);
  if (targetPosition != (MAv4 *)0x0) {
    ((CTarget *)((this->m_data).m_p_target.m_pPointer))->CTarget::SetAsPosition(AP_VEC<MAv4ref>(*&targetPosition->m_Vector))
    ;
  }
  if (targetCharacter.m_pPointer != (ICharacter *)0x0) {
    ((CTarget *)((this->m_data).m_p_target.m_pPointer))->CTarget::SetAsCharacter(targetCharacter);
  }
  (this->m_data).m_crouchRequested = crouched;
  SetUpDebugOptions(*(m_data));
  (this->m_data).m_animState.m_state = eAState_None;
  (this->m_data).m_animState.m_condition = eCondition;
  if (justOutOfWater) {
    (this->m_data).m_fullBodyAnimType = eAnimType_DryOff;
  }
  ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->InCarStateMachine::Initialise(this, m_data);
  ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->OnFootStateMachine::Initialise(this, m_data);
  ((OnBikeStateMachine *)(&(this->m_data).m_onBikeStateMachine))->OnBikeStateMachine::Initialise(this, m_data);
  (this)->StepAnim();
  if (crouched) {
    pMVar9 = &::ShootPositionOffset_Crouched;
    pMVar14 = &::TargetPositionOffset_Crouched;
  }
  else {
    pMVar9 = &::ShootPositionOffset_Standing;
    pMVar14 = &::TargetPositionOffset_Standing;
  }
  fVar1 = AP_F4(pMVar9->m_Vector)[1];
  fVar2 = AP_F4(pMVar9->m_Vector)[2];
  fVar3 = AP_F4(pMVar9->m_Vector)[3];
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[0] = AP_F4(pMVar9->m_Vector)[0];
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[3] = fVar3;
  fVar1 = AP_F4(pMVar9->m_Vector)[1];
  fVar2 = AP_F4(pMVar9->m_Vector)[2];
  fVar3 = AP_F4(pMVar9->m_Vector)[3];
  AP_F4((this->m_data).m_v4ShootPositionOffset_Smoothed.m_Vector)[0] = AP_F4(pMVar9->m_Vector)[0];
  AP_F4((this->m_data).m_v4ShootPositionOffset_Smoothed.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4ShootPositionOffset_Smoothed.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4ShootPositionOffset_Smoothed.m_Vector)[3] = fVar3;
  fVar1 = AP_F4(pMVar9->m_Vector)[1];
  fVar2 = AP_F4(pMVar9->m_Vector)[2];
  fVar3 = AP_F4(pMVar9->m_Vector)[3];
  AP_F4((this->m_data).m_v4ShootPositionOffsetLast_Smoothed.m_Vector)[0] = AP_F4(pMVar9->m_Vector)[0];
  AP_F4((this->m_data).m_v4ShootPositionOffsetLast_Smoothed.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4ShootPositionOffsetLast_Smoothed.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4ShootPositionOffsetLast_Smoothed.m_Vector)[3] = fVar3;
  fVar1 = AP_F4(pMVar14->m_Vector)[1];
  fVar2 = AP_F4(pMVar14->m_Vector)[2];
  fVar3 = AP_F4(pMVar14->m_Vector)[3];
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[0] = AP_F4(pMVar14->m_Vector)[0];
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[3] = fVar3;
  fVar1 = AP_F4(pMVar14->m_Vector)[1];
  fVar2 = AP_F4(pMVar14->m_Vector)[2];
  fVar3 = AP_F4(pMVar14->m_Vector)[3];
  AP_F4((this->m_data).m_v4TargettablePositionOffset_Smoothed.m_Vector)[0] = AP_F4(pMVar14->m_Vector)[0];
  AP_F4((this->m_data).m_v4TargettablePositionOffset_Smoothed.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4TargettablePositionOffset_Smoothed.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4TargettablePositionOffset_Smoothed.m_Vector)[3] = fVar3;
  fVar1 = AP_F4(pMVar14->m_Vector)[1];
  fVar2 = AP_F4(pMVar14->m_Vector)[2];
  fVar3 = AP_F4(pMVar14->m_Vector)[3];
  AP_F4((this->m_data).m_v4TargettablePositionOffsetLast_Smoothed.m_Vector)[0] = AP_F4(pMVar14->m_Vector)[0];
  AP_F4((this->m_data).m_v4TargettablePositionOffsetLast_Smoothed.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4TargettablePositionOffsetLast_Smoothed.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4TargettablePositionOffsetLast_Smoothed.m_Vector)[3] = fVar3;
  return;
}

// 0x226320 CCharacter::Initialise
void CCharacter::Initialise(struct CAutoPtr_IVehicle_int_ piVehicle, struct MAv4 &v4Offset, ECharacterType eCharacterType, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, struct CAutoPtr_IWeapon_int_ weapon, eWeaponAnimType eHanded, float health, bool full) {
	// locals in the PS2 build (incl. inlined callees):
	// bool full;
	// struct MAv4 vVehicleShootPositionOffset;
	// MAint i;
	// eCharPositionType type;
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
	// struct IWeaponsStore *weaponStore;
	// eCharPositionType position;
	// uint32 loc;
	// struct MAv4 offset;
	// uint128_t t1;
	// uint128_t t2;
	// long long dummy;
	// struct sSimpleInstruction_eMsgDriverEnterVehicle_ msg;
	// v4Offset is not read by the PS2 code.
	m_BPStaticOverlaps.m_LastResetRegisterCounter = g_ResetRegisterCounter;
	for (int i = 0; i < 16; i++) {
		m_BPStaticOverlaps.ResetLevel(i);
	}
	m_BPStaticOverlaps.m_HighestActiveLevel = -1;
	// PS2: ShootPositionOffset_* / TargetPositionOffset_* are this file's statics (0x475fc0, 0x475fe0, 0x475ff0,
	// 0x476010), not in dpl.h; the dpl.h globals of the same name stand in for them.
	if ((uint32)(eDoor - EVehicleDoor_BackLeft) < 2) {
		m_BPStaticOverlaps.m_LastResetRegisterCounter = g_ResetRegisterCounter;
		for (int i = 0; i < 16; i++) {
			m_BPStaticOverlaps.ResetLevel(i);
		}
		m_BPStaticOverlaps.m_HighestActiveLevel = -1;
		m_data.m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
		this->CoreInitialise(eCharacterType, eRole, full);
		if (1e-05f < health) {
			m_data.m_health = (health < 1.5f) ? health : 1.5f; // min.s
		} else {
			m_data.m_health = 0.0f;
		}
		m_data.m_bDoNotDistanceCull = false;
		if (eRole == eCharacterRole_Player) {
			m_data.m_bDoNotDistanceCull = true;
		}
		this->CopyWeapon(weapon);
		SetUpDebugOptions(m_data);
		this->SetShootPositionOffset(::ShootPositionOffset_Standing);
		m_data.m_animState.m_condition = eCondition;
		m_data.m_animState.m_state = eAState_None;
		m_data.m_inCarStateMachine.Initialise(this, &m_data);
		m_data.m_onMissionTruck = true;
		this->SetVehicle(piVehicle);
		m_data.m_door = eDoor;
		m_data.m_onFootStateMachine.Initialise(this, &m_data);
		{
			CAutoPtr_IVehicle_int_ none;
			none.m_pPointer = nullptr;
			this->SetVehicle(none);
		}
		m_data.m_door = EVehicleDoor_None;
		m_data.m_onBikeStateMachine.Initialise(this, &m_data);
		this->StepAnim();
		m_data.m_v4ShootPositionOffset = ::ShootPositionOffset_Standing;
		m_data.m_v4ShootPositionOffset_Smoothed = ::ShootPositionOffset_Standing;
		m_data.m_v4ShootPositionOffsetLast_Smoothed = ::ShootPositionOffset_Standing;
		m_data.m_v4TargettablePositionOffset = ::TargetPositionOffset_Standing;
		m_data.m_v4TargettablePositionOffset_Smoothed = ::TargetPositionOffset_Standing;
		m_data.m_v4TargettablePositionOffsetLast_Smoothed = ::TargetPositionOffset_Standing;
		return;
	}
	this->CoreInitialise(eCharacterType, eRole, full);
	m_data.m_cLineOfSight.Initialise(0.40142575f); // 0x3ecd87ad
	if (1e-05f < health) {
		m_data.m_health = (health < 1.5f) ? health : 1.5f; // min.s
	} else {
		m_data.m_health = 0.0f;
	}
	if (full == true) {
		m_data.m_embarkationState = EDriverEmbarkationState_Driving;
		m_data.m_enterExitReason = (EEnterExitVehicleReason)-1;
	}
	this->SetVehicle(piVehicle);
	{
		CAutoPtr_IVehicle_int_ none;
		none.m_pPointer = nullptr;
		this->SetEnteringVehicle(none, EVehicleDoor_Undef);
	}
	CAutoPtr_const_IVehicleSpecification_int_ specification = this->GetVehicle().m_pPointer->GetSpecification();
	m_data.m_animDriveType = VerifyVehicleDriveType(specification);
	m_data.m_door = eDoor;
	eCharPositionType position = eCharPositionType_None;
	switch (eDoor) {
	case EVehicleDoor_FrontLeft: position = eCharPositionType_FrontLeft; break;
	case EVehicleDoor_FrontRight: position = eCharPositionType_FrontRight; break;
	case EVehicleDoor_MiddleLeft: position = eCharPositionType_RearLeft; break;
	case EVehicleDoor_MiddleRight: position = eCharPositionType_RearRight; break;
	case EVehicleDoor_BackLeft: position = eCharPositionType_BackLeft; break;
	case EVehicleDoor_BackRight: position = eCharPositionType_BackRight; break;
	default: break;
	}
	m_data.m_animPositionType = position;
	if (m_data.m_health == 0.0f) {
		m_data.m_animState.m_condition = (eAnimCondition)5;
		m_data.m_animState.m_state = eAState_Dead;
	} else {
		if (eState == eAState_Dead) {
			eCondition = (eAnimCondition)1;
			eState = eAState_Default;
		}
		m_data.m_animState.m_condition = ((int)eCondition != 1) ? eCondition : (eAnimCondition)4;
		if ((int)eCondition == -1) {
			m_data.m_animState.m_state = (eAnimState)-1;
		} else {
			m_data.m_animState.m_state = ((int)eCondition != 0) ? eState : eAState_None;
		}
		if ((int)m_data.m_animState.m_condition == 4) {
			if (m_data.m_animState.m_state == eAState_Default) {
				if (m_data.m_animPositionType == eCharPositionType_FrontLeft) {
					m_data.m_animState.m_state = eAState_Drive;
				} else {
					m_data.m_animState.m_state = eAState_Default;
				}
			}
			m_data.m_willEnter.m_sit = 1;
		} else {
			m_data.m_willEnter.m_sit = 0;
		}
		if ((int)m_data.m_animState.m_condition == 4 && m_data.m_animState.m_state == eAState_Drive) {
			m_data.m_willEnter.m_drive = 1;
		}
	}
	if (this->GetVehicle().m_pPointer != nullptr) {
		CAutoPtr_ICharacter_int_ me;
		me.m_pPointer = this;
		if (m_data.m_animPositionType == eCharPositionType_FrontLeft) {
			this->GetVehicle().m_pPointer->SetDriver(me, true);
		} else {
			this->GetVehicle().m_pPointer->AddPassenger(me, true);
		}
	}
	m_data.m_previousDriver.m_pPointer = nullptr;
	if ((int)eHanded == -2) {
		this->InvalidateWeapon();
	} else {
		this->CopyWeapon(weapon);
	}
	m_data.m_weaponAnimType = (weapon.m_pPointer != nullptr) ? eHanded : (eWeaponAnimType)-2;
	if ((int)m_data.m_weaponAnimType == -1) {
		eCharPositionType pos = m_data.m_animPositionType;
		if (pos == eCharPositionType_FrontLeft || (pos >= eCharPositionType_FrontRight && pos < eCharPositionType_BackLeft)) {
			m_data.m_weaponAnimType = (eWeaponAnimType)1;
		} else {
			CWeaponsStore *store = (CWeaponsStore *)_7hamster_g_aSingletons[0x6a];
			m_data.m_weaponAnimType = store->GetAnimType(m_data.m_realWeapon.GetWeaponType()); // vtable[8]
			if (m_data.m_willEnter.m_sit) {
				m_data.m_weaponAnimType = (eWeaponAnimType)1;
			}
		}
	}
	{
		eCharPositionType pos = m_data.m_animPositionType;
		uint32 propLocator = (uint32)_13CharacterData_s_idPropNone;
		if (pos == eCharPositionType_FrontLeft) {
			propLocator = (uint32)_13CharacterData_s_idPropLeftHand;
		} else if (pos == eCharPositionType_None || (pos >= eCharPositionType_FrontRight && pos < eCharPositionType_End)) {
			propLocator = (uint32)_13CharacterData_s_idPropRightHand;
		}
		m_data.m_weaponPropLocator = propLocator;
	}
	{
		MAv4 vVehicleShootPositionOffset = CharacterData::VehicleToShootOffset(m_data.m_animDriveType, m_data.m_animPositionType);
		this->SetShootPositionOffset(vVehicleShootPositionOffset);
	}
	m_data.m_inCarStateMachine.Initialise(this, &m_data);
	m_data.m_onFootStateMachine.Initialise(this, &m_data);
	m_data.m_onBikeStateMachine.Initialise(this, &m_data);
	m_data.m_previousDriver.m_pPointer = nullptr;
	MAv4 offset;
	AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	{
		CAutoPtr_const_IVehicle_int_ vehicle;
		vehicle.m_pPointer = this->GetVehicle().m_pPointer;
		GetSeatedOffset(vehicle, m_data.m_door, offset);
	}
	{
		IVehicle *v = this->GetVehicle().m_pPointer;
		AP_SET4(m_data.m_qAttachOffset.m_Quaternion, 0.0f, 0.0f, 0.0f, 0.0f); // xyz = 0 + vf0, then w = vf0.w * 0
		m_data.m_piAttachMatrix.m_pPointer = (v != nullptr) ? static_cast<IGetMatrix *>(static_cast<IMovingObject *>(v)) : nullptr;
		m_data.m_v4AttachOffset = offset;
	}
	this->CalculateCharacterMatrix_Attached(0.033333335f);
	m_data.m_m4PreviousMatrix = m_data.m_m4Matrix;
	if (m_data.m_animPositionType == eCharPositionType_FrontLeft) {
		sSimpleInstruction_eMsgDriverEnterVehicle_ msg;
		msg.msgid = (eVehicleMessage)0xd;
		this->GetVehicle().m_pPointer->SendVehicleMessage(msg);
	}
	if (this->GetVehicle().m_pPointer == nullptr) {
		m_data.m_bDoNotDistanceCull = false;
	} else if (this->IsOnABike()) {
		m_data.m_bDoNotDistanceCull = false;
	} else if ((int)m_data.m_animState.m_condition != 4) {
		m_data.m_bDoNotDistanceCull = false;
	} else {
		if (m_data.m_animState.m_state != eAState_Drive) {
			bool bDrawShadow = false;
			this->SetDrawShadowFlag(bDrawShadow);
		}
		m_data.m_bDoNotDistanceCull = false;
	}
	if (eRole == eCharacterRole_Player) {
		m_data.m_bDoNotDistanceCull = true;
	}
	SetUpDebugOptions(m_data);
	this->StepAnim();
	m_data.m_v4ShootPositionOffset = ::ShootPositionOffset_Seated;
	m_data.m_v4ShootPositionOffset_Smoothed = ::ShootPositionOffset_Seated;
	m_data.m_v4ShootPositionOffsetLast_Smoothed = ::ShootPositionOffset_Seated;
	m_data.m_v4TargettablePositionOffset = ::TargetPositionOffset_Seated;
	m_data.m_v4TargettablePositionOffset_Smoothed = ::TargetPositionOffset_Seated;
	m_data.m_v4TargettablePositionOffsetLast_Smoothed = ::TargetPositionOffset_Seated;
}

// 0x226b58 CCharacter::Reset
void CCharacter::Reset(struct CAutoPtr_IVehicle_int_ piVehicle, struct MAv4 &v4Offset, ECharacterType eCharacterType, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, struct CAutoPtr_IWeapon_int_ weapon, eWeaponAnimType eHanded, float health) {
	// locals in the PS2 build (incl. inlined callees):
	// eWeaponAnimType eHanded;
	// MAint i;
	// struct CAutoPtr_const_IVehicle_int_ aciv;
	// struct IGetMatrix *p;
	// struct IVehicle *result;
	auto *v4Offset__p = &v4Offset;
  IGetMatrix *p;
  bool bVar2;
  CAutoPtr_IVehicle_int_ CVar3;
  int level;
  
  level = 0;
  (this->m_BPStaticOverlaps).m_LastResetRegisterCounter = g_ResetRegisterCounter;
  do {
    ((BPStaticOverlaps *)(&this->m_BPStaticOverlaps))->BPStaticOverlaps::ResetLevel(level);
    level = level + 1;
  } while (level < 0x10);
  (this->m_BPStaticOverlaps).m_HighestActiveLevel = -1;
  bVar2 = (this)->IsStandingOnMissionTruck();
  if (bVar2) {
    p = (this->m_data).m_piAttachMatrix.m_pPointer;
    CVar3.m_pPointer = (IVehicle *)(p + -1);
    if (p == (IGetMatrix *)0x0) {
      CVar3.m_pPointer = (IVehicle *)0x0;
    }
    this->SetEnteringVehicle(CVar3, (this->m_data).m_door);
    (this)->NotifyObservers(ENotification_StartedAttemptingToGetOut, (this->m_data).m_door, EDetails_None);
    (this)->NotifyObservers(ENotification_StartedGettingOut, (this->m_data).m_door, EDetails_None);
    (this)->NotifyObservers(ENotification_OutOfVehicle, (this->m_data).m_door, EDetails_None);
    this->ReleaseEnteringVehicle(true);
  }
  else {
    CVar3 = (this)->GetVehicle();
    if (CVar3.m_pPointer != (IVehicle *)0x0) {
      (this)->ExitVehicleImmediate();
    }
  }
  (this)->Release(false);
  this->SetEnteringVehicle(piVehicle, eDoor);
  (this)->NotifyObservers(ENotification_StartedAttemptingToGetIn, eDoor, EDetails_None);
  (this->m_data).m_embarkationState = EDriverEmbarkationState_AttemptingToGetIn;
  (this->m_data).m_enterExitReason = eChangeVehicle_Teleport;
  (this)->NotifyObservers(ENotification_StartedGettingIn, eDoor, EDetails_None);
  (this->m_data).m_embarkationState = EDriverEmbarkationState_Driving;
  (this->m_data).m_enterExitReason = eChangeVehicle_None;
  (this)->Initialise(piVehicle, *v4Offset__p, eCharacterType, eRole, eDoor, eCondition, eState, weapon, eHanded, health, false);
  (this)->NotifyObservers(ENotification_InVehicle, (this->m_data).m_door, (EDetails)((uint)((this->m_data).m_animPositionType != eCharPositionType_Driver)));
  return;
}

// 0x226de8 CCharacter::InitData
void CCharacter::InitData() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// long long dummy;
  ECharacterRoles role;
  float qAttachOffset_w;
  
  qAttachOffset_w = AP_F4((this->m_data).m_qAttachOffset.m_Quaternion)[3];
  AP_SET4((this->m_data).m_qAttachOffset.m_Quaternion, 0.0f, 0.0f, 0.0f, qAttachOffset_w);
  AP_SET4((this->m_data).m_qAttachOffset.m_Quaternion, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_data).m_v4AttachOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->m_data).m_piAttachMatrix.m_pPointer = nullptr;
  role = (this)->GetRole();
  if (role == eCharacterRole_Player) {
    (this->m_data).m_eLodHint = ELodHint_AlwaysHigh;
  }
  else {
    (this->m_data).m_eLodHint = ELodHint_Whatever;
  }
  (this->m_data).m_piGetShootingCoordinates.m_pPointer = nullptr;
  return;
}

// 0x226e78 CCharacter::Release
void CCharacter::Release(bool bFull) {
	// locals in the PS2 build (incl. inlined callees):
	// MAint i;
  HAnimControl *this_00;
  void *this_01;
  bool bVar1;
  CSfxReticule *this_02;
  HAnimInstance *pHVar2;
  int level;
  
  if (bFull) {
    this->UnregisterAllObservers();
  }
  this->InvalidateWeapon();
  pHVar2 = &(this->m_data).m_fullBodyAnim;
  if ((this->m_data).m_piAnimControl.m_pPointer != (HAnimControl *)0x0) {
    bVar1 = (pHVar2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)((this->m_data).m_piAnimControl.m_pPointer))->HAnimControl::StopAnimation(*(pHVar2));
      (this->m_data).m_fullBodyAnimType = eAnimType_Undef;
    }
    pHVar2 = &(this->m_data).m_overlayAnim;
    bVar1 = (pHVar2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)((this->m_data).m_piAnimControl.m_pPointer))->HAnimControl::StopAnimation(*(pHVar2));
      (this->m_data).m_overlayAnimType = eAnimType_Undef;
    }
    pHVar2 = &(this->m_data).m_additiveAnim;
    bVar1 = (pHVar2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)((this->m_data).m_piAnimControl.m_pPointer))->HAnimControl::StopAnimation(*(pHVar2));
      (this->m_data).m_additiveAnimType = eAnimType_Undef;
    }
    pHVar2 = &(this->m_data).m_breatheAdditiveAnim;
    bVar1 = (pHVar2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)((this->m_data).m_piAnimControl.m_pPointer))->HAnimControl::StopAnimation(*(pHVar2));
      (this->m_data).m_breatheAdditiveAnimType = eAnimType_Undef;
    }
    pHVar2 = &(this->m_data).m_turnAdditiveAnim;
    bVar1 = (pHVar2)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar1) {
      ((HAnimControl *)((this->m_data).m_piAnimControl.m_pPointer))->HAnimControl::StopAnimation(*(pHVar2));
      (this->m_data).m_turnAdditiveAnimType = eAnimType_Undef;
    }
  }
  ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->OnFootStateMachine::Release();
  level = 0;
  ((OnBikeStateMachine *)(&(this->m_data).m_onBikeStateMachine))->OnBikeStateMachine::Release();
  ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->InCarStateMachine::Release();
  (this->m_data).m_piAttachMatrix.m_pPointer = (IGetMatrix *)0x0;
  ((CCharacterRendering *)(&(this->m_data).m_CharacterRendering))->CCharacterRendering::Release();
  this->RemoveCharacterFromVehicle();
  this->ReleaseEnteringVehicle(true);
  this->ReleaseVehicle(true);
  (this->m_data).m_requestedArrested = false;
  (this->m_data).m_isArrested = false;
  (this->m_BPStaticOverlaps).m_LastResetRegisterCounter = g_ResetRegisterCounter;
  do {
    ((BPStaticOverlaps *)(&this->m_BPStaticOverlaps))->BPStaticOverlaps::ResetLevel(level);
    level = level + 1;
  } while (level < 0x10);
  (this->m_BPStaticOverlaps).m_HighestActiveLevel = -1;
  this_00 = (this->m_data).m_piAnimControl.m_pPointer;
  if (this_00 != (HAnimControl *)0x0) {
    ((HAnimControl *)(this_00))->HAnimControl::Release();
  }
  this_01 = _7hamster_g_aSingletons[0x73];
  ((CLookAt *)(&(this->m_data).m_lookat))->CLookAt::Release();
  if (this_01 != 0) {
    ((CCharacterTargetManager *)(this_01))->CCharacterTargetManager::Notify_Deletion(this, ETarget_Character);
    if ((this->m_data).m_p_target.m_pPointer != (CTarget *)0x0) {
      ((CCharacterTargetManager *)(this_01))->CCharacterTargetManager::DeleteTarget((this->m_data).m_p_target);
    }
    if ((this->m_data).m_eRoleInLife == eCharacterRole_Player) {
      this_02 = ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::GetReticuleFX();
      ((CSfxReticule *)(this_02))->CSfxReticule::Invalidate();
    }
  }
  return;
}

// 0x2270a0 CCharacter::ResetNoNotify
void CCharacter::ResetNoNotify(bool bOnFoot) {
	this->Release(false);
	MAv4 position = this->GetPosition();
	float fHeading = this->GetHeading();
	ECharacterType characterType = this->GetCharacterType();
	ECharacterRoles eRole = this->GetRole();
	float health = this->GetHealth();
	this->Initialise(position, fHeading, characterType, eACond_Default, eRole, nullptr, false, CAutoPtr_IWeapon_int_{nullptr}, nullptr, CAutoPtr_ICharacter_int_{nullptr}, false, health, false, false);
}

// 0x2271c0 CCharacter::Draw
void CCharacter::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport, MAreal stepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	// struct MAm4 m4Looking;
	// struct MAm4 m4LookFrom;
	// struct MAm4 m4LookAnimFrom;
	// struct MAv4 v4CameraPos;
	// struct MAv4 v4CharacterPos;
	// MAreal fCameraCharacterDeltaX;
	// MAreal fCameraCharacterDeltaZ;
	// MAreal fCameraDist;
	// bool is_driving;
	// bool is_on_bike;
	// MAreal fade;
	// bool bLookAt;
	// bool bBlobShadow;
	// ECheapAnim eCheapAnim;
	// MAreal fTimerStepFraction;
	// struct CAutoPtr_const_IVehicle_int_ v;
	// struct IGetMatrix *p;
	// struct IVehicle *result;
	// MAreal dummy;
	// MAreal fova;
	// MAreal LodMeasure;
	// float ped_lod_dists[3];
	// int32 tr;
	// MAreal x;
	// float carloddist;
	// uint32 uiWeaponLocator;
	ELodHint hint = (this->m_data).m_eLodHint;
	(this->m_data).m_lastDrawLod = hint;
	if (hint != ELodHint_DontDraw) {
		MAm4 &camToWorld = ((CPS2Viewport *)piViewport.m_pPointer)->GetCameraToWorldTransform();
		float v4CameraPos[4];
		AP_COPY4(v4CameraPos, camToWorld.m_Matrix.col[3]);
		MAm4 m4Matrix;
		MAm4 tmp; // PS2 sp+0x130: callee result (also reused for ped_lod_dists)
		memset(&m4Matrix, 0, sizeof m4Matrix);
		memset(&tmp, 0, sizeof tmp);
		if (this->IsStandingOnMissionTruck()) {
			IVehicle *v = cch_VehicleFromAttach((this->m_data).m_piAttachMatrix.m_pPointer);
			float fTimerStepFraction = ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_fStepFraction;
			tmp = v->GetHandling().m_pPointer->GetMatrix(fTimerStepFraction);
			const float *c0 = AP_F4(tmp.m_Matrix.col[0]);
			const float *c1 = AP_F4(tmp.m_Matrix.col[1]);
			const float *c2 = AP_F4(tmp.m_Matrix.col[2]);
			const float *c3 = AP_F4(tmp.m_Matrix.col[3]);
			const float *o = AP_F4((this->m_data).m_v4AttachOffset.m_Vector);
			float pos[4];
			for (int i = 0; i < 4; i++) {
				pos[i] = ((c0[i] * o[0] + c1[i] * o[1]) + c2[i] * o[2]) + c3[i] * o[3];
			}
			if ((this->m_data).m_eRoleInLife == eCharacterRole_Player) {
				AP_COPY4(m4Matrix.m_Matrix.col[0], (this->m_data).m_m4Matrix.m_Matrix.col[0]);
				AP_COPY4(m4Matrix.m_Matrix.col[1], (this->m_data).m_m4Matrix.m_Matrix.col[1]);
				AP_COPY4(m4Matrix.m_Matrix.col[2], (this->m_data).m_m4Matrix.m_Matrix.col[2]);
			} else {
				AP_SCALE4(m4Matrix.m_Matrix.col[0], tmp.m_Matrix.col[0], -1.0f);
				AP_COPY4(m4Matrix.m_Matrix.col[1], tmp.m_Matrix.col[1]);
				AP_SCALE4(m4Matrix.m_Matrix.col[2], tmp.m_Matrix.col[2], -1.0f);
			}
			AP_COPY4(m4Matrix.m_Matrix.col[3], pos);
		} else {
			if ((this->GetVehicle__c()).m_pPointer != nullptr) {
				float fTimerStepFraction = ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_fStepFraction;
				if (this->IsDriving()) {
					tmp = this->GetAttachedMatrix(fTimerStepFraction);
				} else {
					tmp = this->GetAnimatedAttachedMatrix(stepFraction, fTimerStepFraction);
				}
			} else {
				bool interp = false;
				if ((this->GetEnteringVehicle__c()).m_pPointer == nullptr) {
					interp = true;
				} else {
					EDriverEmbarkationState st = (this->m_data).m_embarkationState;
					if (st == EDriverEmbarkationState_AttemptingToGetIn || st == EDriverEmbarkationState_OutOfVehicle) {
						interp = true;
					}
				}
				if (!interp) {
					float fTimerStepFraction = ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_fStepFraction;
					tmp = this->GetAnimatedAttachedMatrix(stepFraction, fTimerStepFraction);
				} else {
					bool usePlayerMats = false;
					if ((this->m_data).m_eRoleInLife == eCharacterRole_Player) {
						IPlayer *piPlayer = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
						if (piPlayer->GetDriverBehaviour().m_pPointer->IsFreeAiming()) {
							usePlayerMats = true;
						}
					}
					if (usePlayerMats) {
						tmp = LinearInterpolate(_10CCharacter_Static_matPlayerPrevious, _10CCharacter_Static_matPlayerCurrent, stepFraction, 1, 2);
					} else {
						tmp = LinearInterpolate((this->m_data).m_m4PreviousMatrix, (this->m_data).m_m4Matrix, stepFraction, 1, 2);
					}
				}
			}
			m4Matrix = tmp;
		}
		float v4CharacterPos[4];
		AP_COPY4(v4CharacterPos, m4Matrix.m_Matrix.col[3]);
		float fCameraCharacterDeltaX = v4CameraPos[0] - v4CharacterPos[0];
		float fCameraCharacterDeltaZ = v4CameraPos[2] - v4CharacterPos[2];
		float dx2 = fCameraCharacterDeltaX * fCameraCharacterDeltaX;
		float dz2 = fCameraCharacterDeltaZ * fCameraCharacterDeltaZ;
		float fCameraDist = dx2 + dz2; // squared
		hint = (this->m_data).m_eLodHint;
		if (hint == ELodHint_AlwaysHigh) {
			(this->m_data).m_lod = g_PedLods.eHigh;
		} else if ((int)hint < 2) {
			if (hint != ELodHint_Whatever) {
				return;
			}
			float fova = ((CPS2Viewport *)piViewport.m_pPointer)->GetFOV();
			float LodMeasure;
			if (fova == 0.0f || fCameraDist == 0.0f) {
				LodMeasure = 100000.0f;
			} else {
				LodMeasure = 2.0f / (sqrtf(fCameraDist) * fova);
			}
			// .rodata 0x440380: 0x4116cbe4, 0x41c90fdb, 0x43858487
			float ped_lod_dists[3] = {BITCAST(float, 0x4116cbe4u), BITCAST(float, 0x41c90fdbu), BITCAST(float, 0x43858487u)};
			int tr = 0;
			while (LodMeasure < 2.0f / ped_lod_dists[tr]) {
				if (tr == 2) {
					return;
				}
				tr++;
			}
			if (tr == 1) {
				(this->m_data).m_lod = g_PedLods.eMedium;
			} else if (tr == 2) {
				(this->m_data).m_lod = g_PedLods.eLow;
			} else {
				(this->m_data).m_lod = g_PedLods.eHigh;
			}
		} else if (hint == ELodHint_AlwaysLow) {
			(this->m_data).m_lod = g_PedLods.eLow;
		} else if (hint == ELodHint_DrawShadowOnly) {
			(this->m_data).m_lod = LT_SHADOW;
		} else {
			return;
		}
		bool is_driving = this->IsCharacterDriving();
		bool is_on_bike = this->IsOnABike();
		if (is_driving && !is_on_bike) {
			float carloddist = 900.0f;
			if (((CPS2Viewport *)piViewport.m_pPointer)->GetFOV() < 1.0f) {
				carloddist = 5000.0f;
			}
			if (carloddist < fCameraDist) {
				if (!(this->m_data).m_bDoNotDistanceCull) {
					return;
				}
			}
		}
		this->GetDrawShadowFlag();
		float fade = this->CalculateFade();
		if (stepFraction < 0.0f) {
			stepFraction = 0.0f;
		}
		if (1.0f < stepFraction) {
			stepFraction = 1.0f;
		}
		bool bLookAt = this->GetLookAtIsValid();
		MAm4 m4Looking;
		if (bLookAt) {
			m4Looking = this->GetLooking(m4Matrix);
		} else {
			AP_SET4(m4Looking.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(m4Looking.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
			AP_SET4(m4Looking.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
			AP_SET4(m4Looking.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		}
		bool bBlobShadow = !is_driving && !is_on_bike;
		if (bBlobShadow) {
			CAutoPtr_const_IVehicle_int_ v;
			if ((this->GetVehicle__c()).m_pPointer != nullptr) {
				v = this->GetVehicle__c();
			} else {
				v = this->GetEnteringVehicle__c();
			}
			if (v.m_pPointer != nullptr) {
				CAutoPtr_const_IVehicleSpecification_int_ spec = v.m_pPointer->GetSpecification();
				bBlobShadow = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling;
			}
			if (this->IsBallistic()) {
				bBlobShadow = false;
			}
		}
		ECheapAnim eCheapAnim = ECheapAnim_None;
		if (!this->NeedToStepCharacter()) {
			eAnimType anim = (this->m_data).m_fullBodyAnimType;
			if (anim == eAnimType_SteerSlow) {
				Type__6_7852 drive = (this->m_data).m_animDriveType;
				if (drive == Motocross) {
					eCheapAnim = ECheapAnim_Bike_MCross;
				} else if ((int)drive < 0xd) {
					eCheapAnim = ECheapAnim_Bike_Sports;
				} else if (drive == Chopper) {
					eCheapAnim = ECheapAnim_Bike_Chopper;
				} else {
					eCheapAnim = ECheapAnim_Bike_Sports;
				}
			} else if ((int)anim < 0xbb) {
				if (anim == eAnimType_Breathing || anim == eAnimType_Walk) {
					float speed = this->GetSpeed();
					float runSpeed = (_25CCharacterCategoryManager_m_a_fAnimSpeed[1] + _25CCharacterCategoryManager_m_a_fAnimSpeed[2]) * 0.5f;
					if (runSpeed <= speed) {
						eCheapAnim = ECheapAnim_Run;
					} else {
						eCheapAnim = ECheapAnim_Idle;
						float speed2 = this->GetSpeed();
						if (_25CCharacterCategoryManager_m_a_fAnimSpeed[1] * 0.125f < speed2) {
							eCheapAnim = ECheapAnim_Walk;
						}
					}
				}
			} else {
				if (anim == eAnimType_SteerForwards || anim == eAnimType_StandardPose) {
					eCheapAnim = ECheapAnim_Car;
				}
			}
		}
		MAm4 m4LookFrom;
		MAm4 m4LookAnimFrom;
		memset(&m4LookFrom, 0, sizeof m4LookFrom);         // PS2: uninitialised (filled by CCharacterRendering::Draw)
		memset(&m4LookAnimFrom, 0, sizeof m4LookAnimFrom); // PS2: uninitialised (filled by CCharacterRendering::Draw)
		if (this->GetWeaponType() == eWeapon_Invalid) {
			(this->m_data).m_CharacterRendering.Draw(piViewport, m4Matrix, (this->m_data).m_lod, (this->m_data).m_materialSubstance, fade, stepFraction, false, REVOLVER, 0, bBlobShadow, bLookAt, bLookAt ? &m4Looking : nullptr, &m4LookFrom, &m4LookAnimFrom, eCheapAnim);
		} else {
			uint32 uiWeaponLocator = (this->m_data).m_weaponPropLocator;
			if (uiWeaponLocator == 0) {
				uiWeaponLocator = _13CharacterData_s_idPropRightHand.operator uint32();
			}
			type__6_11361 eGunType = this->GetWeaponGadget();
			(this->m_data).m_CharacterRendering.Draw(piViewport, m4Matrix, (this->m_data).m_lod, (this->m_data).m_materialSubstance, fade, stepFraction, true, eGunType, uiWeaponLocator, bBlobShadow, bLookAt, bLookAt ? &m4Looking : nullptr, &m4LookFrom, &m4LookAnimFrom, eCheapAnim);
		}
		AP_COPY4((this->m_data).m_vlookfrom.m_Vector, m4LookFrom.m_Matrix.col[3]);
		(this->m_data).m_qlookfrom = MAq::construct(m4LookFrom);
		(this->m_data).m_qlookanimfrom = MAq::construct(m4LookAnimFrom);
		unsigned char lookIdleByte; // PS2: lbu + compare with 1
		memcpy(&lookIdleByte, &(this->m_data).m_lookIdleRequested, 1);
		if (lookIdleByte == 1) {
			(this->m_data).m_qlookidle = MAq::construct(m4LookFrom);
			(this->m_data).m_lookIdleRequested = false;
		}
	}
	if ((this->m_data).m_eRoleInLife == eCharacterRole_Player) {
		this->DrawCrossHair(piViewport, stepFraction);
	}
}

// 0x227b98 CCharacter::DrawCrossHair
void CCharacter::DrawCrossHair(struct CAutoPtr_IViewport_Draw_int_ piViewport, MAreal fStepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IPlayer *piPlayer;
	// struct CGameOverlayManager *piOverlay;
	// struct MAv4 colour;
	// struct STargetInfo target;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 targetPos;
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
	// MAreal dummy;
	// float range;
	// struct MAv4 direction;
	// struct MAv4 basePosition;
	// float length;
	// struct PHLineCollisionParameters checkParams;
	// struct PHLineCollisionResult checkResult;
	// struct CAutoPtr_IVehicle_int_ piHitVehicle;
	// MAint callbackdata;
	// MAreal s;
	IPlayer *piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
	CAutoPtr_IViewport_int_ viewport;
	viewport.m_pPointer = piViewport.m_pPointer;
	STargetInfo target;
	memset(&target, 0, sizeof(target)); // PS2: only the fields written below are set
	if (piPlayer->GetCharacter().m_pPointer->IsStandingOnMissionTruck()) {
		if (!m_data.m_p_target.m_pPointer->IsValid()) {
			return;
		}
		CGameOverlayManager *piOverlay = (CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]);
		MAv4 colour;
		AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
		target.m_bValidTarget = true;
		if (g_drawBackOfTruckCursor) {
			target.m_v4Position = g_backOfTruckCursorPosition;
		} else {
			target.m_v4Position = m_data.m_p_target.m_pPointer->GetPosition();
		}
		piOverlay->DrawCrosshair(viewport, target, &colour, false);
		return;
	}
	bool draw = false;
	if (this->GetWeaponType() != (EWeapons)-1) {
		draw = piPlayer->GetDriverBehaviour().m_pPointer->DrawReticule();
	}
	if (!draw) {
		return;
	}
	CGameOverlayManager *piOverlay = (CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]);
	MAv4 colour;
	if (m_data.m_p_target.m_pPointer->GetCharacter().m_pPointer == nullptr) {
		AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	} else {
		AP_SET4(colour.m_Vector, 1.0f, 0.0f, 0.0f, 1.0f);
	}
	target.m_bValidTarget = true;
	if (m_data.m_p_target.m_pPointer->IsValid()) {
		target.m_v4Position = m_data.m_p_target.m_pPointer->GetPosition();
	} else if (!piPlayer->GetDriverBehaviour().m_pPointer->CheckReticuleLOS()) {
		float direction[4];
		{
			MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
			const float *c2 = AP_F4(camera.m_Matrix.col[2]);
			direction[0] = 0.0f - c2[0];
			direction[1] = 0.0f - c2[1];
			direction[2] = 0.0f - c2[2];
			direction[3] = (1.0f - c2[3]) - 1.0f;
		}
		MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
		float pos[4];
		for (int i = 0; i < 4; i++) {
			pos[i] = AP_F4(camera.m_Matrix.col[3])[i] + direction[i] * 20.0f;
		}
		AP_COPY4(target.m_v4Position.m_Vector, pos);
	} else {
		float length = 20.0f;
		EWeapons weapon = m_data.m_realWeapon.GetWeaponType();
		float range = ((CWeaponsStore *)(_7hamster_g_aSingletons[0x6a]))->GetRange(weapon); // vtable[4]
		MAv4 direction = this->CCharacter::GetLineOfSight(fStepFraction);
		MAv4 basePosition = this->GetShootPosition(fStepFraction);
		PHLineCollisionParameters checkParams;
		memset(&checkParams, 0, sizeof(checkParams));
		PHLineCollisionResult checkResult;
		memset(&checkResult, 0, sizeof(checkResult));
		PHobject *exclude = nullptr;
		if (m_data.m_vehicle.m_pPointer != nullptr) {
			CAutoPtr_IHandling_int_ handling = m_data.m_vehicle.m_pPointer->GetHandling();
			exclude = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
		}
		// vadd vf0+ (asm 0x227e84, 0x227e94)
		AP_SET4(checkParams.point.m_Vector, vu0_add(0.0f, AP_F4(basePosition.m_Vector)[0]), vu0_add(0.0f, AP_F4(basePosition.m_Vector)[1]), vu0_add(0.0f, AP_F4(basePosition.m_Vector)[2]), 0.0f);
		AP_SET4(checkParams.direction.m_Vector, vu0_add(0.0f, AP_F4(direction.m_Vector)[0]), vu0_add(0.0f, AP_F4(direction.m_Vector)[1]), vu0_add(0.0f, AP_F4(direction.m_Vector)[2]), 0.0f);
		checkParams.exclude = exclude;
		if (0.0f < range) {
			checkParams.length = range;
		} else {
			checkParams.length = 20.0f;
		}
		checkParams.lineCheck = 0x1ff;
		phLineCollision(g_physics_engine, &checkParams, &checkResult, (int)(checkParams.length * 0.1f) + 1, 0.0f, nullptr, nullptr, 4);
		if (checkResult.intercept <= checkParams.length) {
			IVehicle *piHitVehicle = nullptr;
			if (checkResult.hitObj != nullptr) {
				IPostCollisionCallbackHandle *callbackdata = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)checkResult.hitObj);
				if (callbackdata != nullptr) {
					piHitVehicle = callbackdata->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer; // vtable[4]
				}
			}
			if (piHitVehicle == nullptr) {
				length = checkResult.intercept;
			} else if (piHitVehicle == m_data.m_vehicle.m_pPointer) {
				length = 20.0f;
			}
		}
		float pos[4];
		for (int i = 0; i < 4; i++) {
			pos[i] = AP_F4(basePosition.m_Vector)[i] + AP_F4(direction.m_Vector)[i] * length;
		}
		AP_COPY4(target.m_v4Position.m_Vector, pos);
	}
	if (this->GetVehicle__c().m_pPointer == nullptr) {
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
		AP_F4(colour.m_Vector)[3] = player->GetDriverBehaviour().m_pPointer->GetLockTransparency();
	}
	piOverlay->DrawCrosshair(viewport, target, &colour, false);
}

// 0x228050 CCharacter::Step
void CCharacter::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vecPos;
	// struct STerrainInformation *terrainInformationPtr;
	// float fKneeHeight;
	// float fIgnoreHeight;
	// int slot;
	// int buffer;
	// int b;
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		_10CCharacter_Static_matPlayerPrevious = _10CCharacter_Static_matPlayerCurrent;
		_10CCharacter_Static_matPlayerCurrent = m_data.m_m4Matrix;
		_10CCharacter_Static_vecPlayerLOSPrevious = _10CCharacter_Static_vecPlayerLOSCurrent;
		_10CCharacter_Static_vecPlayerLOSCurrent = m_data.m_cLineOfSight.GetLineOfSight();
	}
	m_data.m_fLastStepTime = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f;
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		FrameNum = FrameNum + 1;
	}
	if (AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[1] < -30.0f) {
		m_data.m_health = 0.0f;
	}
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		StepDebugOptions(m_data);
	}
	m_data.m_m4PreviousMatrix = m_data.m_m4Matrix;
	if (g_bDisableStateMachineStepping == false) {
		m_data.m_inCarStateMachine.Step(this, &m_data, 0.033333335f);
		m_data.m_onFootStateMachine.Step(this, &m_data);
		m_data.m_onBikeStateMachine.Step(this, &m_data);
	}
	if (this->ValidWeapon()) {
		m_data.m_realWeapon.Step();
		m_data.m_realWeapon.Step();
		m_data.m_realWeapon.Step();
		m_data.m_realWeapon.Step();
	}
	this->StepCharacterMatrix(0.033333335f);
	{
		MAv4 facing;
		{
			MAm4 matrix = this->GetMatrix();
			AP_COPY4(facing.m_Vector, matrix.m_Matrix.col[2]);
		}
		MAv4 up;
		{
			MAm4 matrix = this->GetMatrix();
			AP_COPY4(up.m_Vector, matrix.m_Matrix.col[1]);
		}
		m_data.m_lookat.Step(facing, up, 0.033333335f);
	}
	if (m_data.m_stepDidCollisionCount > 0) {
		m_data.m_stepDidCollisionCount = (char)(m_data.m_stepDidCollisionCount - 1);
	}
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		this->PlayerToPhysicsCollisions();
		m_data.m_stepDidCollisionCount = 1;
	} else if (m_data.m_deadLyingOnGround == false) {
		bool doCollisions = true;
		if (!this->IsBallistic() && !this->IsDead()) {
			if (m_data.m_floorObject == nullptr && !(m_data.m_stepDidCollisionCount > 0)) {
				if (!m_data.m_onFootStateMachine.IsExitingMissionVehicle()) {
					doCollisions = false;
				}
			}
		}
		if (doCollisions) {
			if (m_data.m_floorObject != nullptr) {
				m_data.m_stepDidCollisionCount = 30;
			} else if (m_data.m_stepDidCollisionCount == 0) {
				m_data.m_stepDidCollisionCount = 1;
			}
			this->PlebsToPhysicsCollisions();
		}
	}
	if (m_data.m_eRoleInLife != eCharacterRole_Player) {
		// PS2: compares against the low bits of the object's address
		if ((uint32)(FrameNum & 0x3f) == (uint32)((uintptr_t)this & 0x3f)) {
			MAv4 vecPos;
			AP_COPY4(vecPos.m_Vector, m_data.m_m4Matrix.m_Matrix.col[3]);
			STerrainInformation *terrainInformationPtr = nullptr;
			((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(vecPos, terrainInformationPtr);
			float fWaterHeight = terrainInformationPtr->fWaterHeight;
			if (fWaterHeight != -500.0f) {
				float fKneeHeight = AP_F4(vecPos.m_Vector)[1] + 0.6f;
				float fIgnoreHeight = AP_F4(vecPos.m_Vector)[1] + 2.5f;
				if (fKneeHeight < fWaterHeight && fWaterHeight < fIgnoreHeight) {
					m_data.m_health = 0.0f;
				}
			}
		}
	}
	if (this->GetEnteringVehicle().m_pPointer != nullptr) {
		this->GetEmbarkationState(); // result unused
	}
	if (this->GetVehicle().m_pPointer != nullptr) {
		this->GetEmbarkationState(); // result unused
	}
	AP_SET4(m_data.m_requestedWalkVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	m_data.m_requestedDrawWeapon.m_pPointer = nullptr;
	m_data.m_requestedHolsterWeapon = false;
	m_data.m_crouchRequested = false;
	m_data.m_useStrafing = false;
	m_data.m_requestedEnterVehicle = false;
	m_data.m_requestedExitVehicle = false;
	m_data.m_requestedShootWeapon = false;
	m_data.m_requestedAimWeapon = false;
	m_data.m_requestedHitTarget = false;
	m_data.m_requestedCheckTarget = false;
	m_data.m_requestedReloadWeapon = false;
	m_data.m_requestedHitByMeleeFromCharacter = nullptr;
	m_data.m_requestedGetOutOfTheWayLeft = false;
	m_data.m_requestedGetOutOfTheWayRight = false;
	m_data.m_requestedMelee = false;
	m_data.m_requestedMeleeTarget = nullptr;
	m_data.m_requestedBeenShot = false;
	m_data.m_requestedScared = false;
	for (int slot = 0; slot < 2; slot++) {
		for (int buffer = 0; buffer < 2; buffer++) {
			if (m_data.m_missionAnimations[slot][buffer].m_state == eMissionAnimationPlayingState_notStarted) {
				m_data.m_missionAnimations[slot][buffer].m_state = eMissionAnimationPlayingState_failed;
			}
		}
	}
	this->StepAnim();
	m_data.m_cLineOfSight.Step(this->GetHeading());
	this->StepPositions();
	this->StepRenderingOptions();
}

// 0x228570 CCharacter::StepPositions
void CCharacter::StepPositions() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vecShoot;
	// MAreal result;
	// struct MAv4 vNoVehicleShootPositionOffset;
	// EVehicleDoor shootDoor;
	// struct MAv4 vVehicleShootPositionOffset;
	// EVehicleDoor door;
	// eCharPositionType type;
	// MAreal dummy;
	m_data.m_v4ShootPositionOffsetLast_Smoothed = m_data.m_v4ShootPositionOffset_Smoothed;
	m_data.m_v4TargettablePositionOffsetLast_Smoothed = m_data.m_v4TargettablePositionOffset_Smoothed;
	if (m_data.m_CharacterRendering.m_bBonesEvaluatedLastDraw) {
		if (this->GetVehicle().m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ specification = m_data.m_vehicle.m_pPointer->GetSpecification();
			((CVehicleSpecification *)specification.m_pPointer)->GetHandlingType(); // result unused
			MAv4 vecShoot = m_data.m_CharacterRendering.m_vecLClavLocal;
			this->SetShootPositionOffset(vecShoot);
		} else {
			MAv4 vecShoot = m_data.m_CharacterRendering.m_vecRClavLocal;
			AP_F4(vecShoot.m_Vector)[0] = AP_F4(::ShootPositionOffset_Standing.m_Vector)[0];
			AP_F4(vecShoot.m_Vector)[2] = AP_F4(::ShootPositionOffset_Standing.m_Vector)[2];
			AP_F4(vecShoot.m_Vector)[1] = AP_F4(vecShoot.m_Vector)[1] + 0.25f;
			this->SetShootPositionOffset(vecShoot);
		}
		MAv4 vecTarget = m_data.m_CharacterRendering.m_vecChestLocal;
		this->SetTargettablePositionOffset(vecTarget);
	} else {
		bool hasVehicle = this->GetVehicle().m_pPointer != nullptr;
		EDriverEmbarkationState state = m_data.m_embarkationState;
		bool standing = false;
		if (!hasVehicle) {
			if (state == EDriverEmbarkationState_OutOfVehicle || state == EDriverEmbarkationState_GettingOut) {
				if (this->IsDead()) {
					this->SetTargettablePositionOffset(::TargetPositionOffset_DeadOnFloor);
				} else {
					eCrouchState crouchState = this->GetCrouchState();
					if (crouchState == eCrouchState_crouching || crouchState == eCrouchState_crouched) {
						this->SetShootPositionOffset(::ShootPositionOffset_Crouched);
						this->SetTargettablePositionOffset(::TargetPositionOffset_Crouched);
					} else if (crouchState == eCrouchState_notCrouched || crouchState == eCrouchState_uncrouching) {
						standing = true;
					}
				}
			} else {
				MAv4 vNoVehicleShootPositionOffset = CharacterData::VehicleToShootOffset(None, eCharPositionType_GenericPosition);
				this->SetShootPositionOffset(vNoVehicleShootPositionOffset);
				this->SetTargettablePositionOffset(::TargetPositionOffset_Standing);
			}
		} else if (state == EDriverEmbarkationState_OutOfVehicle || state == EDriverEmbarkationState_GettingOut ||
		           state == EDriverEmbarkationState_AttemptingToGetIn) {
			standing = true;
		} else {
			EVehicleDoor shootDoor;
			if (this->GetRequestedVehicleDoor() == EVehicleDoor_Undef) {
				shootDoor = this->GetVehicleDoor();
			} else {
				shootDoor = this->GetRequestedVehicleDoor();
			}
			eCharPositionType type = eCharPositionType_GenericPosition;
			switch ((uint32)shootDoor) {
			case 0: type = eCharPositionType_FrontLeft; break;
			case 1: type = eCharPositionType_FrontRight; break;
			case 2: type = eCharPositionType_RearLeft; break;
			case 3: type = eCharPositionType_RearRight; break;
			case 6: type = eCharPositionType_BackLeft; break;
			case 7: type = eCharPositionType_BackRight; break;
			default: break;
			}
			MAv4 vVehicleShootPositionOffset = CharacterData::VehicleToShootOffset(m_data.m_animDriveType, type);
			this->SetShootPositionOffset(vVehicleShootPositionOffset);
			this->SetTargettablePositionOffset(::TargetPositionOffset_Seated);
		}
		if (standing) {
			this->SetShootPositionOffset(::ShootPositionOffset_Standing);
			this->SetTargettablePositionOffset(::TargetPositionOffset_Standing);
		}
	}
	for (int i = 0; i < 4; i++) {
		float shootSmoothed = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[i];
		float targetSmoothed = AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[i];
		AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[i] =
			shootSmoothed + (AP_F4(m_data.m_v4ShootPositionOffset.m_Vector)[i] - shootSmoothed) * 0.1f;
		AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[i] =
			targetSmoothed + (AP_F4(m_data.m_v4TargettablePositionOffset.m_Vector)[i] - targetSmoothed) * 0.1f;
	}
}

// 0x2288c0 CCharacter::StepRenderingOptions
void CCharacter::StepRenderingOptions() {
  IVehicle *pIVar1;
  bool bVar2;
  ECharacterType playerAvatar2;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  EFactoryType handlingType;
  eSkinState eVar5;
  float fVar6;
  
  playerAvatar2 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetPlayerAvatar();
  if ((this->m_data).m_characterType == playerAvatar2) {
    pIVar1 = (this->m_data).m_vehicle.m_pPointer;
    if (pIVar1 != nullptr) {
      this_00 = (pIVar1)->GetSpecification();
      handlingType = (((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
      if (handlingType != EFactoryType_Bike_Handling) {
        (this->m_data).m_CharacterRendering.m_bRenderShadow = false;
        goto LAB_00228930;
      }
    }
    (this->m_data).m_CharacterRendering.m_bRenderShadow = true;
  }
  else {
    (this->m_data).m_CharacterRendering.m_bRenderShadow = false;
  }
LAB_00228930:
  bVar2 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->IsCharacterLoaded((this->m_data).m_characterType);
  eVar5 = ESkinState_Unloaded;
  if (bVar2) {
    bVar2 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->IsCharacterValidForCreation((this->m_data).m_characterType);
    if (bVar2) {
      (this->m_data).m_eSkinState = ESkinState_Loaded;
      (this->m_data).m_fRenderAlpha = 1.0f;
      return;
    }
    fVar6 = (this->m_data).m_fRenderAlpha - 0.033333335f;
    (this->m_data).m_fRenderAlpha = fVar6;
    if (fVar6 < 0.0f) {
      (this->m_data).m_fRenderAlpha = 0.0f;
    }
    eVar5 = ESkinState_Unloading;
  }
  else {
    (this->m_data).m_fRenderAlpha = 0.0f;
  }
  (this->m_data).m_eSkinState = eVar5;
  return;
}

// 0x2289c0 CCharacter::StepCharacterMatrix
void CCharacter::StepCharacterMatrix(MAreal dt) {
  EDriverEmbarkationState EVar1;
  bool bVar2;
  
  if ((this->m_data).m_piAttachMatrix.m_pPointer == nullptr) {
    if ((this->m_data).m_requestedVehicle.m_pPointer != nullptr) {
      EVar1 = (this->m_data).m_embarkationState;
      bVar2 = false;
      if ((EVar1 != EDriverEmbarkationState_AttemptingToGetIn) && (EVar1 != EDriverEmbarkationState_OutOfVehicle)) {
        bVar2 = EVar1 != EDriverEmbarkationState_AttemptingToGetOut;
      }
      if (bVar2) {
        this->CalculateCharacterMatrix_Attached(dt);
        return;
      }
    }
    this->CalculateCharacterMatrix(dt);
  }
  else {
    this->CalculateCharacterMatrix_Attached(dt);
  }
  return;
}

// 0x228a40 CCharacter::Walk
void CCharacter::Walk(MAv4ref velocity, bool strafe, bool scared) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// MAreal dummy;
  float velocity_y;
  float fVar2;
  float requestedWalkVelocity_x;
  float requestedWalkVelocity_y;
  float requestedWalkVelocity_z;
  float requestedWalkVelocity_w;
  
  velocity_y = AP_F4(velocity.m_Vector)[1];
  *&(this->m_data).m_requestedWalkVelocity.m_Vector = velocity.m_Vector;
  if (velocity_y != 0.0f) {
    AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[1] = 0.0f;
    requestedWalkVelocity_x = AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[0];
    requestedWalkVelocity_y = AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[1];
    requestedWalkVelocity_z = AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[2];
    requestedWalkVelocity_w = AP_F4((this->m_data).m_requestedWalkVelocity.m_Vector)[3];
    fVar2 = SQRT(requestedWalkVelocity_x * requestedWalkVelocity_x + requestedWalkVelocity_y * requestedWalkVelocity_y + requestedWalkVelocity_z * requestedWalkVelocity_z + requestedWalkVelocity_w * requestedWalkVelocity_w);
    if (fVar2 == 0.0f) {
      (this->m_data).m_requestedScared = scared;
      goto LAB_00228ae4;
    }
    fVar2 = SQRT(AP_F4(velocity.m_Vector)[0] * AP_F4(velocity.m_Vector)[0] + velocity_y * velocity_y + AP_F4(velocity.m_Vector)[2] * AP_F4(velocity.m_Vector)[2] + AP_F4(velocity.m_Vector)[3] * AP_F4(velocity.m_Vector)[3]) / fVar2;
    AP_SET4((this->m_data).m_requestedWalkVelocity.m_Vector, requestedWalkVelocity_x * fVar2, requestedWalkVelocity_y * fVar2, requestedWalkVelocity_z * fVar2, requestedWalkVelocity_w * fVar2);
  }
  (this->m_data).m_requestedScared = scared;
LAB_00228ae4:
  (this->m_data).m_useStrafing = strafe;
  return;
}

// 0x228af0 CCharacter::FaceDirection
void CCharacter::FaceDirection(MAv4ref worldVec) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// struct MAv4 flatZ;
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = AP_F4(worldVec.m_Vector)[0];
  fVar2 = AP_F4(worldVec.m_Vector)[2];
  fVar3 = AP_F4(worldVec.m_Vector)[3];
  if (AP_F4(worldVec.m_Vector)[1] == 0.0f) {
    AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[2], fVar1, AP_F4(worldVec.m_Vector)[1], fVar2, fVar3);
  }
  else {
    fVar4 = vu0_rsqrt(1.0f, fVar1 * fVar1 + 0.0f + fVar2 * fVar2 + fVar3 * fVar3);
    AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[2], fVar1 * fVar4, fVar4 * 0.0f, fVar2 * fVar4, fVar3 * fVar4);
  }
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[0];
  fVar2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[1];
  fVar3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[2];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[0], fVar3 * 1.0f - fVar2 * 0.0f, fVar1 * 0.0f - fVar3 * 0.0f, fVar2 * 0.0f - fVar1 * 1.0f, 0.0f);
  return;
}

// 0x228ba0 CCharacter::PlayMissionAnimation
void CCharacter::PlayMissionAnimation(uint32 hashCode, bool startImmediately) {
	AnimLib__Id animId(hashCode);
	HAnimClip clip = ((HAnimSystem *)_7hamster_g_aSingletons[0x1a])->GetClip(animId);
	if (clip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
		uint32 slotSet = clip.GetFlags() & 1;
		if (slotSet < 2) {
			int slot = 0;
			if (!startImmediately) {
				for (; slot < 2; slot++) {
					if (eMissionAnimationPlayingState_playing < m_data.m_missionAnimations[slotSet][slot].m_state) {
						break;
					}
				}
			}
			if (1 < slot) {
				return;
			}
			m_data.m_missionAnimations[slotSet][slot].m_state = eMissionAnimationPlayingState_notStarted;
			m_data.m_missionAnimations[slotSet][slot].m_requestedHashCode = hashCode;
			m_data.m_missionAnimations[slotSet][slot].m_requestedStartImmediately = startImmediately;
		}
	}
}

// 0x228cf0 CCharacter::StillPlayingMissionAnimations
bool CCharacter::StillPlayingMissionAnimations() {
	// locals in the PS2 build (incl. inlined callees):
	// bool anyPlaying[2];
	// struct MAm4 m4TurnMatrix;
	// int slot;
	// int buffer;
	// struct HAnimClip clip;
	// struct MAm3 r;
	// float angle;
	// float time;
	// MAreal dummy;
	// struct MAm3 result;
	bool anyPlaying[2];
	MAm4 m4TurnMatrix;
	memset(&m4TurnMatrix, 0, sizeof(m4TurnMatrix));
	m4TurnMatrix.setYRotation(m_data.m_animLinearRotationY * 0.033333335f);
	m_data.m_m4Matrix = m_data.m_m4Matrix * m4TurnMatrix;
	for (int slot = 0; slot < 2; slot++) {
		anyPlaying[slot] = false;
		for (int buffer = 0; buffer < 2; buffer++) {
			sMissionAnimation &anim = m_data.m_missionAnimations[slot][buffer];
			if (anim.m_state != eMissionAnimationPlayingState_playing) {
				continue;
			}
			if ((slot == 0 && m_data.m_fullBodyAnim.IsFinished()) || (slot == 1 && m_data.m_overlayAnim.IsFinished())) {
				anim.m_state = eMissionAnimationPlayingState_finished;
			}
			if (slot == 0 && !m_data.m_fullBodyAnim.IsFinished()) {
				bool same;
				{
					HAnimClip playing = m_data.m_fullBodyAnim.GetClip(0);
					uint32 hash = (uint32)playing.GetId();
					same = anim.m_requestedHashCode == hash;
				}
				if (same) {
					anyPlaying[0] = true;
				}
			}
			if (slot == 1 && !m_data.m_overlayAnim.IsFinished()) {
				bool same;
				{
					HAnimClip playing = m_data.m_overlayAnim.GetClip(0);
					uint32 hash = (uint32)playing.GetId();
					same = anim.m_requestedHashCode == hash;
				}
				if (same) {
					anyPlaying[1] = true;
				}
			}
		}
	}
	for (int slot = 0; slot < 2; slot++) {
		for (int buffer = 0; buffer < 2; buffer++) {
			sMissionAnimation &anim = m_data.m_missionAnimations[slot][buffer];
			if (anim.m_state != eMissionAnimationPlayingState_notStarted) {
				continue;
			}
			if (anyPlaying[slot] && !anim.m_requestedStartImmediately) {
				continue;
			}
			HAnimSystem *animSystem = (HAnimSystem *)(_7hamster_g_aSingletons[0x1a]);
			HAnimClip clip = [&]() {
				AnimLib__Id id(anim.m_requestedHashCode);
				return animSystem->GetClip(id);
			}();
			if (clip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
				if (slot == 0) {
					HAnimInstance *full = &m_data.m_fullBodyAnim;
					if (full->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
						m_data.m_piAnimControl.m_pPointer->StopAnimation(*full);
					}
					{
						HAnimInstance started = m_data.m_piAnimControl.m_pPointer->PlayAnimation(clip, 0, -1.0f);
						*full = started;
					}
					m_data.m_fullBodyAnimType = eAnimType_Mission;
					{
						HAnimClip c = full->GetClip(0);
						m_data.m_animLinearVelocity = c.GetRootTranslation();
					}
					{
						HAnimClip c = full->GetClip(0);
						float scale = 1.0f / (c.GetDuration() * 30.0f);
						for (int i = 0; i < 4; i++) {
							AP_F4(m_data.m_animLinearVelocity.m_Vector)[i] = AP_F4(m_data.m_animLinearVelocity.m_Vector)[i] * scale;
						}
					}
					{
						float v[4];
						AP_COPY4(v, m_data.m_animLinearVelocity.m_Vector);
						float out[4];
						for (int i = 0; i < 4; i++) {
							out[i] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[0])[i] * v[0] + AP_F4(m_data.m_m4Matrix.m_Matrix.col[1])[i] * v[1] +
							         AP_F4(m_data.m_m4Matrix.m_Matrix.col[2])[i] * v[2] + AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i] * v[3];
						}
						AP_COPY4(m_data.m_animLinearVelocity.m_Vector, out);
					}
					MAm3 r;
					{
						HAnimClip c = full->GetClip(0);
						MAq q = c.GetRootRotation();
						MAm3 result;
						memset(&result, 0, sizeof(result));
						result = q;
						r = result;
					}
					float angle = maATan2(AP_F4(r.m_Matrix.col[2])[0], AP_F4(r.m_Matrix.col[2])[2]);
					float time;
					{
						HAnimClip c = full->GetClip(0);
						time = c.GetDuration();
					}
					m_data.m_animLinearRotationY = angle / time;
				}
				if (slot == 1) {
					HAnimInstance *overlay = &m_data.m_overlayAnim;
					if (overlay->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
						m_data.m_piAnimControl.m_pPointer->StopAnimation(*overlay);
					}
					{
						HAnimInstance started = m_data.m_piAnimControl.m_pPointer->PlayAnimation(clip, 1, -1.0f);
						*overlay = started;
					}
					m_data.m_overlayAnimType = eAnimType_Mission;
				}
				anyPlaying[slot] = true;
				anim.m_state = eMissionAnimationPlayingState_playing;
			}
		}
	}
	for (int i = 0; i < 2; i++) {
		if (anyPlaying[i]) {
			return true;
		}
	}
	return false;
}

// 0x229298 CCharacter::SetVehicle
void CCharacter::SetVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
  CAutoPtr_const_IVehicle_int_ piSubject;
  CAutoPtr_IVehicle_int_ piVehicle_00;
  CAutoPtr_IInformOnDeletion_int_ CVar1;
  
  if (piVehicle.m_pPointer == (IVehicle *)0x0) {
    piSubject.m_pPointer = (this->m_data).m_vehicle.m_pPointer;
    if (piSubject.m_pPointer != (IVehicle *)0x0) {
      CVar1.m_pPointer = (IInformOnDeletion *)this;
      if (this == (CCharacter *)0x0) {
        CVar1.m_pPointer = (IInformOnDeletion *)0x0;
      }
      ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::CancelInformOfDeletion(CVar1, piSubject, 0);
    }
  }
  else {
    CVar1.m_pPointer = (IInformOnDeletion *)this;
    if (this == (CCharacter *)0x0) {
      CVar1.m_pPointer = (IInformOnDeletion *)0x0;
    }
    ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::InformOfDeletion(CVar1, CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(piVehicle.m_pPointer)}, 0);
  }
  if (piVehicle.m_pPointer == (IVehicle *)0x0) {
    piVehicle_00.m_pPointer = (this->m_data).m_vehicle.m_pPointer;
    if (piVehicle_00.m_pPointer != (IVehicle *)0x0) {
      ((CCharacterTargetManager *)(_7hamster_g_aSingletons[0x73]))->CCharacterTargetManager::CharacterHasLeftVehicle(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)}, piVehicle_00);
    }
    (this->m_data).m_vehicle.m_pPointer = (IVehicle *)0x0;
  }
  else {
    (this->m_data).m_vehicle.m_pPointer = piVehicle.m_pPointer;
  }
  return;
}

// 0x229330 CCharacter::EnterVehicle
void CCharacter::EnterVehicle(struct CAutoPtr_IVehicle_int_ vehicle, EVehicleDoor door, bool willDrive, bool willSit) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bIsOnBike;
	// struct CAutoPtr_ICharacter_int_ pEnterExitCharacter;
	// struct CAutoPtr_ICharacter_int_ pPassengers[6];
	// struct CAutoPtr_ICharacter_int_ *pPassengerPtr;
	// struct CAutoPtr_ICharacter_int_ *pEntryPassengerPtr;
	if (vehicle.m_pPointer == nullptr || (int)door < 0) {
		return;
	}
	if (this->GetEmbarkationState() == EDriverEmbarkationState_OutOfVehicle) {
		if (this->IsRecovering()) {
			return;
		}
		if (this->IsBallistic()) {
			return;
		}
	}
	if (this->GetEnteringVehicle().m_pPointer != nullptr) {
		if (!this->EnterExitVehicleAbort(true, (EEnterExitVehicleReason)0)) {
			return;
		}
	}
	if (this->GetVehicle().m_pPointer != nullptr) {
		return;
	}
	if (this->IsDead()) {
		return;
	}
	if (!this->IsValidEnterVehicleBySpeed(vehicle, door)) {
		return;
	}
	if (this->GetRole() == (ECharacterRoles)0) {
		if (!this->IsValidEnterVehicleByPosition(vehicle, door)) {
			return;
		}
	}
	CAutoPtr_const_IVehicleSpecification_int_ specification = vehicle.m_pPointer->GetSpecification();
	bool bIsOnBike = ((CVehicleSpecification *)specification.m_pPointer)->GetHandlingType() == (EFactoryType)0x13e;
	if (!bIsOnBike && ((int)door == 1 || (int)door == 3 || (int)door == 7)) {
		CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = vehicle.m_pPointer;
		HasSeatAtDoor(constVehicle, door); // result unused in the original
	}
	if ((int)door == 0 || bIsOnBike) {
		if (vehicle.m_pPointer->GetDriver().m_pPointer == nullptr) {
			m_data.m_previousDriver.m_pPointer = nullptr;
		} else {
			m_data.m_previousDriver.m_pPointer = vehicle.m_pPointer->GetDriver().m_pPointer;
		}
	} else {
		CAutoPtr_ICharacter_int_ pPassengers[6];
		memset(pPassengers, 0, sizeof(pPassengers));
		CAutoPtr_ICharacter_int_ *pEntryPassengerPtr = nullptr;
		uint count = vehicle.m_pPointer->GetPassengers(pPassengers, 6);
		// PS2 walks pPassengers[0 .. count); a count above 6 would read past the array on the PS2 stack.
		uint limit = count < 6 ? count : 6;
		for (uint i = 0; i < limit; i++) {
			pEntryPassengerPtr = nullptr;
			ICharacter *passenger = pPassengers[i].m_pPointer;
			if (passenger->GetVehicleDoor() == door) {
				pEntryPassengerPtr = &pPassengers[i];
			}
			if (pEntryPassengerPtr != nullptr) {
				break;
			}
		}
		if (pEntryPassengerPtr == nullptr) {
			m_data.m_previousDriver.m_pPointer = nullptr;
		} else {
			m_data.m_previousDriver.m_pPointer = pEntryPassengerPtr->m_pPointer;
		}
	}
	ICharacter *previous = m_data.m_previousDriver.m_pPointer;
	if (previous != nullptr && !previous->IsDriving()) {
		m_data.m_previousDriver.m_pPointer = nullptr;
		return;
	}
	CCharacterManager *manager = (CCharacterManager *)(_7hamster_g_aSingletons[0x71]);
	CAutoPtr_ICharacter_int_ pEnterExitCharacter = manager->FindEnterExitCharacterInVehicle(vehicle, door);
	if (pEnterExitCharacter.m_pPointer == nullptr && willDrive == true) {
		if ((int)door == 1) {
			pEnterExitCharacter = manager->FindEnterExitCharacterInVehicle(vehicle, (EVehicleDoor)0);
		} else if ((int)door == 0) {
			pEnterExitCharacter = manager->FindEnterExitCharacterInVehicle(vehicle, (EVehicleDoor)1);
			if (pEnterExitCharacter.m_pPointer != nullptr) {
				if (!pEnterExitCharacter.m_pPointer->GetWillDrive()) {
					pEnterExitCharacter.m_pPointer = nullptr;
				}
			}
		}
	}
	if (pEnterExitCharacter.m_pPointer != nullptr) {
		return;
	}
	m_data.m_door = door;
	this->SetEnteringVehicle(vehicle, door);
	m_data.m_requestedEnterExitReason = (EEnterExitVehicleReason)0;
	m_data.m_requestedEnterVehicle = true;
	if (!bIsOnBike) {
		AP_SET4(m_data.m_v4AttachOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		{
			MAm4 matrix = this->GetMatrix();
			AP_COPY4(m_data.m_requestedCentre.m_Vector, matrix.m_Matrix.col[3]);
		}
		AP_SET4(m_data.m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		{
			MAm4 matrix = this->GetMatrix();
			AP_COPY4(m_data.m_requestedUp.m_Vector, matrix.m_Matrix.col[1]);
		}
		m_data.m_requestedHeading = this->GetHeadingVector();
	} else {
		AP_SET4(m_data.m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		MAm4 matrix = static_cast<IMovingObject *>(vehicle.m_pPointer)->GetMatrix();
		AP_SET4(m_data.m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_COPY4(m_data.m_requestedUp.m_Vector, matrix.m_Matrix.col[1]);
	}
	m_data.m_willEnter.m_drive = willDrive ? 1 : 0;
	m_data.m_willEnter.m_sit = willSit ? 1 : 0;
	AP_SET4(m_data.m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
}

// 0x229800 CCharacter::ExitVehicle
void CCharacter::ExitVehicle(EEnterExitVehicleReason reason) {
  char cVar1;
  bool bVar2;
  CAutoPtr_IVehicle_int_ CVar3;
  
  bVar2 = (this)->IsStandingOnMissionTruck();
  if (bVar2) {
    if ((this->m_data).m_allowVehicleExit != false) goto LAB_002298bc;
  }
  else {
  }
  CVar3 = (this)->GetEnteringVehicle();
  if ((CVar3.m_pPointer != nullptr) && (bVar2 = this->EnterExitVehicleAbort(false, reason), !bVar2)) {
    return;
  }
  CVar3 = (this)->GetVehicle();
  if (CVar3.m_pPointer == nullptr) {
    return;
  }
  if (reason == eChangeVehicle_ForcedExit) {
    cVar1 = (this->m_data).m_allowVehicleExit;
  }
  else {
    bVar2 = (this)->IsDead();
    if (bVar2) {
      return;
    }
    cVar1 = (this->m_data).m_allowVehicleExit;
  }
  if (cVar1 == '\0') {
    return;
  }
LAB_002298bc:
  (this->m_data).m_requestedEnterExitReason = reason;
  (this->m_data).m_requestedExitVehicle = true;
  return;
}

// 0x2298d8 CCharacter::EnterVehicleImmediate
void CCharacter::EnterVehicleImmediate(struct CAutoPtr_IVehicle_int_ vehicle, EVehicleDoor door, bool willSit) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// EVehicleDoor currentDoor;
	if (vehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft) {
		return;
	}
	EVehicleDoor currentDoor = this->GetVehicleDoor();
	if (m_data.m_embarkationState != EDriverEmbarkationState_OutOfVehicle) {
		CAutoPtr_IVehicle_int_ piVehicle;
		if (this->GetVehicle().m_pPointer != nullptr) {
			piVehicle = this->GetVehicle();
		} else {
			piVehicle = this->GetEnteringVehicle();
		}
		if (piVehicle.m_pPointer == this->GetEnteringVehicle().m_pPointer) {
			currentDoor = this->GetRequestedVehicleDoor();
		}
		if (piVehicle.m_pPointer == vehicle.m_pPointer && currentDoor == door) {
			piVehicle.m_pPointer = nullptr;
		}
		if (piVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ specification = piVehicle.m_pPointer->GetSpecification();
			if (((CVehicleSpecification *)specification.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling) {
				m_data.m_onBikeStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
			} else {
				m_data.m_inCarStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
			}
		}
	}
	this->GetEnteringVehicle();
	if (this->GetVehicle().m_pPointer != nullptr) {
		if (this->GetEmbarkationState() == EDriverEmbarkationState_Driving) {
			return;
		}
	}
	m_data.m_door = door;
	this->SetEnteringVehicle(vehicle, door);
	this->InvalidateWeapon();
	m_data.m_weaponAnimType = eWeaponAnimType_None;
	m_data.m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
	MAm4 vehicleMatrix = vehicle.m_pPointer->GetMatrix();
	m_data.m_willEnter.m_drive = (m_data.m_door == EVehicleDoor_FrontLeft) ? 1 : 0;
	m_data.m_willEnter.m_sit = willSit ? 1 : 0;
	m_data.m_previousDriver.m_pPointer = nullptr;
	AP_COPY4(m_data.m_requestedUp.m_Vector, vehicleMatrix.m_Matrix.col[1]);
	AP_SET4(m_data.m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	m_data.m_onFootStateMachine.EnterVehicleImmediate();
	bool attached = this->GetVehicle().m_pPointer != nullptr || this->GetAttached().m_pPointer != nullptr;
	if (attached) {
		this->CalculateCharacterMatrix_Attached(0.033333335f);
		m_data.m_m4PreviousMatrix = m_data.m_m4Matrix;
	}
}

// 0x229be0 CCharacter::ExitVehicleImmediate
void CCharacter::ExitVehicleImmediate() {
	CAutoPtr_IVehicle_int_ enteringVehicle = this->GetEnteringVehicle();
	EVehicleDoor door = this->GetRequestedVehicleDoor();
	if (enteringVehicle.m_pPointer != nullptr) {
		CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
		if (vehicle.m_pPointer == nullptr) {
			this->EnterVehicleImmediate(enteringVehicle, door, m_data.m_willEnter.m_sit);
		}
	}
	CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
	if (vehicle.m_pPointer == nullptr) {
		return;
	}
	if (this->RunningStateMachine() != eStateMachine_OnBike) {
		if (this->RunningStateMachine() == eStateMachine_InCar) {
			m_data.m_inCarStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
			return;
		}
		vehicle = this->GetVehicle();
		CAutoPtr_const_IVehicleSpecification_int_ specification = vehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)specification.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
			m_data.m_inCarStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
			return;
		}
	}
	m_data.m_onBikeStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
}

// 0x229d50 CCharacter::IsValidEnterVehicleBySpeed
bool CCharacter::IsValidEnterVehicleBySpeed(struct CAutoPtr_IVehicle_int_ vehicle, EVehicleDoor door) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal abortLowerBoundSpeed;
	// MAreal abortSpeedSq;
	// PHobject *phVehicleObject;
	// struct MAv3 relVehiclePos;
	if (vehicle.m_pPointer == nullptr || door < EVehicleDoor_FrontLeft) {
		return false;
	}
	if (!this->IsOnFloor()) {
		return true;
	}
	if (m_data.m_onFootStateMachine.IsEnterExitVehicleStationary(vehicle)) {
		return true;
	}
	MAreal abortLowerBoundSpeed = this->GetMaximumExitVehicleToIdleSpeed();
	MAreal abortSpeedSq = abortLowerBoundSpeed * abortLowerBoundSpeed;
	MAv4 vehicleVelocity = vehicle.m_pPointer->GetVelocity();
	const float *vv = AP_F4(vehicleVelocity.m_Vector);
	float speedSq = vv[0] * vv[0] + vv[1] * vv[1] + vv[2] * vv[2] + vv[3] * vv[3];
	if (abortSpeedSq < speedSq) {
		return false;
	}
	CAutoPtr_IHandling_int_ handling = vehicle.m_pPointer->GetHandling();
	PHobject *phVehicleObject = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject(); // vtable[60]
	if (phVehicleObject == nullptr) {
		return true;
	}
	MAv4 position = this->GetPosition();
	MAv3 relVehiclePos;
	AP_SET4(relVehiclePos.m_Vector, AP_F4(position.m_Vector)[0], AP_F4(position.m_Vector)[1], AP_F4(position.m_Vector)[2], 0.0f);
	const float *objectPosition = phObjectPosition((PHbaseObj *)phVehicleObject);
	for (int i = 0; i < 4; i++) {
		AP_F4(relVehiclePos.m_Vector)[i] = AP_F4(relVehiclePos.m_Vector)[i] - objectPosition[i];
	}
	const float *velocityAt = (const float *)phObjectVelocityAt(phVehicleObject, &relVehiclePos);
	float pointSpeedSq = velocityAt[0] * velocityAt[0] + velocityAt[1] * velocityAt[1] + velocityAt[2] * velocityAt[2] + 0.0f;
	if (abortSpeedSq < pointSpeedSq) {
		return false;
	}
	return true;
}

// 0x229ef8 CCharacter::EnterExitVehicleAbort
bool CCharacter::EnterExitVehicleAbort(bool bEnter, EEnterExitVehicleReason requestedEnterExitReason) {
	bool result;
	if (bEnter) {
		if (this->IsOnFloor()) {
			return this->GetEnteringVehicle().m_pPointer == nullptr;
		}
		if (m_data.m_embarkationState == EDriverEmbarkationState_GettingIn) {
			return false;
		}
	} else {
		if (!this->IsOnFloor()) {
			return this->GetVehicle().m_pPointer == nullptr;
		}
		if (m_data.m_embarkationState == EDriverEmbarkationState_GettingOut) {
			return false;
		}
	}
	result = false;
	if (this->RunningStateMachine() == eStateMachine_OnFoot && requestedEnterExitReason == eChangeVehicle_OnOwnAccord) {
		ICharacter *previousDriver = m_data.m_previousDriver.m_pPointer;
		result = false;
		if (previousDriver == nullptr || previousDriver->GetEmbarkationState() == EDriverEmbarkationState_Driving) {
			float brakeSpeed = this->GetMaximumExitVehicleBrakeSpeed();
			MAv4 heading = this->GetHeadingVector();
			MAv4 abortVelocity;
			for (int lane = 0; lane < 4; lane++) {
				AP_F4(abortVelocity.m_Vector)[lane] = AP_F4(heading.m_Vector)[lane] * brakeSpeed;
			}
			result = m_data.m_onFootStateMachine.EnterExitVehicleAbort(abortVelocity, true);
		}
		if (result) {
			MAv4 headingDirection = this->GetHeadingVector();
			this->FaceDirection(headingDirection);
			result = true;
		} else {
			result = false;
		}
	}
	return result;
}

// 0x22a098 CCharacter::InvalidateTarget
void CCharacter::InvalidateTarget(bool bLookAt) {
  bool checkLookAtStillValid;
  CAutoPtr_ICharacter_int_ character;
  CAutoPtr_ICharacter_int_ character2;
  
  if (bLookAt) {
    checkLookAtStillValid = (this)->CheckLookAtStillValid();
    if (checkLookAtStillValid) {
      character = ((CTarget *)((this->m_data).m_p_target.m_pPointer))->GetCharacter();
      character2 = ((CTarget *)((this->m_data).m_lookat.m_pTarget.m_pPointer))->GetCharacter();
      if (character.m_pPointer == character2.m_pPointer) {
        (this)->InvalidateLookAt(false);
      }
    }
    else {
      (this)->InvalidateLookAt(true);
    }
  }
  ((CTarget *)((this->m_data).m_p_target.m_pPointer))->Invalidate();
  return;
}

// 0x22a138 CCharacter::CheckTargetStillValid
void CCharacter::CheckTargetStillValid(bool bCheckCamera) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 disp;
	// float dist;
	// float cosAngle;
	// float minCosAngle;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 disp2;
	// struct MAv4 dir;
	if (!m_data.m_p_target.m_pPointer->IsValid()) {
		this->InvalidateLookAt(false);
		return;
	}
	if (!this->ValidWeapon() && !this->IsWeaponRequested()) {
		this->InvalidateTarget(true);
		return;
	}
	if (m_data.m_p_target.m_pPointer->GetHealth() == 0.0f) {
		CTarget *target = m_data.m_p_target.m_pPointer;
		float timeSinceDeath = target->m_fTimeSinceDeath;
		if (!(timeSinceDeath < 1.0f)) {
			this->InvalidateTarget(true);
			return;
		}
		target->m_fTimeSinceDeath = timeSinceDeath + 0.008333334f;
	}
	MAv4 targetPosition = m_data.m_p_target.m_pPointer->GetPosition();
	float disp[4];
	for (int i = 0; i < 4; i++) {
		disp[i] = AP_F4(targetPosition.m_Vector)[i] - AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i];
	}
	float dist = sqrtf(disp[0] * disp[0] + disp[1] * disp[1] + disp[2] * disp[2] + disp[3] * disp[3]);
	if (dist == 0.0f || 120.0f < dist) {
		this->InvalidateTarget(true);
		return;
	}
	float minCosAngle;
	if (m_data.m_vehicle.m_pPointer == nullptr) {
		minCosAngle = 0.75f;
		if (m_data.m_useStrafing) {
			minCosAngle = -1.0f;
		}
	} else {
		minCosAngle = -1.0f;
		if (m_data.m_animPositionType == eCharPositionType_Driver) {
			minCosAngle = -0.5f;
		}
	}
	float s = 1.0f / dist;
	float dir[4];
	for (int i = 0; i < 4; i++) {
		dir[i] = disp[i] * s;
	}
	if (!(-1.0f < minCosAngle)) {
		return;
	}
	dir[1] = 0.0f;
	float r = 1.0f / sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] + dir[3] * dir[3]);
	for (int i = 0; i < 4; i++) {
		dir[i] = dir[i] * r;
	}
	if (bCheckCamera) {
		MAm4 camera = GameCamera::GetInstance()->GetCameraMatrix();
		const float *c2 = AP_F4(camera.m_Matrix.col[2]);
		float disp2[4] = {0.0f - c2[0], 0.0f, 0.0f - c2[2], (1.0f - c2[3]) - 1.0f};
		float r2 = 1.0f / sqrtf(disp2[0] * disp2[0] + disp2[1] * disp2[1] + disp2[2] * disp2[2] + disp2[3] * disp2[3]);
		for (int i = 0; i < 4; i++) {
			disp2[i] = disp2[i] * r2;
		}
		float cosAngle = dir[0] * disp2[0] + dir[1] * disp2[1] + dir[2] * disp2[2] + dir[3] * disp2[3];
		if (cosAngle < minCosAngle) {
			this->InvalidateTarget(true);
			return;
		}
	}
	if (m_data.m_vehicle.m_pPointer == nullptr) {
		return;
	}
	MAv4 position = m_data.m_p_target.m_pPointer->GetPosition();
	if (!this->CanTarget(position)) {
		this->InvalidateTarget(true);
	}
}

// 0x22a430 CCharacter::SetLookAt
void CCharacter::SetLookAt(struct CAutoPtr_CTarget_int_ p_target, MAreal duration) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fBoundAng;
  IVehicle *pIVar1;
  MAqref lookFrom;
  MAqref lookFrom_00;
  MAqref lookIdle;
  MAqref lookIdle_00;
  MAreal boundAng;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  EFactoryType handlingType;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float qlookfrom_w;
  float fVar15;
  
  fVar15 = 1.0f;
  boundAng = 1.2217306f;
  if ((this->m_data).m_eLodHint != ELodHint_DontDraw) {
    pIVar1 = (this->m_data).m_vehicle.m_pPointer;
    if (pIVar1 == nullptr) {
      fVar15 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[0];
      fVar3 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[1];
      fVar4 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[2];
      fVar5 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[3];
      fVar10 = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[0];
      fVar11 = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[1];
      fVar12 = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[2];
      fVar13 = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[3];
      fVar6 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[0];
      fVar7 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[1];
      fVar8 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[2];
      fVar9 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[3];
      AP_F4(lookFrom_00.m_Quaternion)[1] =
           fVar3 * fVar13 + fVar11 * fVar5 + (fVar12 * fVar15 - fVar4 * fVar10);
      AP_F4(lookFrom_00.m_Quaternion)[0] =
           fVar15 * fVar13 + fVar10 * fVar5 + (fVar11 * fVar4 - fVar3 * fVar12);
      AP_F4(lookFrom_00.m_Quaternion)[2] =
           fVar4 * fVar13 + fVar12 * fVar5 + (fVar10 * fVar3 - fVar15 * fVar11);
      AP_F4(lookFrom_00.m_Quaternion)[3] =
           fVar13 * fVar5 - (fVar10 * fVar15 + fVar11 * fVar3 + fVar12 * fVar4) * 1.0f;
      AP_F4(lookIdle_00.m_Quaternion)[1] = fVar3 * fVar9 + fVar7 * fVar5 + (fVar8 * fVar15 - fVar4 * fVar6)
      ;
      AP_F4(lookIdle_00.m_Quaternion)[0] = fVar15 * fVar9 + fVar6 * fVar5 + (fVar7 * fVar4 - fVar3 * fVar8)
      ;
      AP_F4(lookIdle_00.m_Quaternion)[2] = fVar4 * fVar9 + fVar8 * fVar5 + (fVar6 * fVar3 - fVar15 * fVar7)
      ;
      AP_F4(lookIdle_00.m_Quaternion)[3] =
           fVar9 * fVar5 - (fVar6 * fVar15 + fVar7 * fVar3 + fVar8 * fVar4) * 1.0f;
      ((CLookAt *)(&(this->m_data).m_lookat))->Initialise(p_target, lookFrom_00, lookIdle_00, duration, true, 1.2217306f);
    }
    else {
      if ((this->m_data).m_embarkationState == EDriverEmbarkationState_Driving) {
        this_00 = (pIVar1)->GetSpecification();
        handlingType = (((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
        fVar3 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[0];
        fVar4 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[1];
        fVar5 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[2];
        fVar6 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[3];
        if (handlingType == EFactoryType_Bike_Handling) {
          boundAng = 0.8377581f;
        }
      }
      else {
        fVar3 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[0];
        fVar4 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[1];
        fVar5 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[2];
        fVar6 = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[3];
      }
      fVar11 = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[0];
      fVar12 = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[1];
      fVar13 = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[2];
      qlookfrom_w = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[3];
      fVar7 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[0];
      fVar8 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[1];
      fVar9 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[2];
      fVar10 = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[3];
      AP_F4(lookFrom.m_Quaternion)[1] = fVar4 * qlookfrom_w + fVar12 * fVar6 + (fVar13 * fVar3 - fVar5 * fVar11)
      ;
      AP_F4(lookFrom.m_Quaternion)[0] = fVar3 * qlookfrom_w + fVar11 * fVar6 + (fVar12 * fVar5 - fVar4 * fVar13)
      ;
      AP_F4(lookFrom.m_Quaternion)[2] = fVar5 * qlookfrom_w + fVar13 * fVar6 + (fVar11 * fVar4 - fVar3 * fVar12)
      ;
      AP_F4(lookFrom.m_Quaternion)[3] =
           qlookfrom_w * fVar6 - fVar15 * (fVar11 * fVar3 + fVar12 * fVar4 + fVar13 * fVar5);
      AP_SET3(lookIdle.m_Quaternion, fVar3 * fVar10 + fVar7 * fVar6 + (fVar8 * fVar5 - fVar4 * fVar9), fVar4 * fVar10 + fVar8 * fVar6 + (fVar9 * fVar3 - fVar5 * fVar7), fVar5 * fVar10 + fVar9 * fVar6 + (fVar7 * fVar4 - fVar3 * fVar8));
      AP_F4(lookIdle.m_Quaternion)[3] =
           fVar10 * fVar6 - fVar15 * (fVar7 * fVar3 + fVar8 * fVar4 + fVar9 * fVar5);
      ((CLookAt *)(&(this->m_data).m_lookat))->Initialise(p_target, lookFrom, lookIdle, duration, true, boundAng);
    }
  }
  return;
}

// 0x22a5f0 CCharacter::SetLookAt
void CCharacter::SetLookAt(MAv4ref lookat, MAreal duration) {
  MAqref lookFrom;
  MAqref lookIdle;
  float qlookbindInv_x;
  float qlookbindInv_y;
  float qlookbindInv_z;
  float qlookbindInv_w;
  float qlookidle_x;
  float qlookidle_y;
  float qlookidle_z;
  float qlookidle_w;
  float qlookfrom_x;
  float qlookfrom_y;
  float qlookfrom_z;
  float qlookfrom_w;
  
  if ((this->m_data).m_eLodHint != ELodHint_DontDraw) {
    qlookbindInv_x = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[0];
    qlookbindInv_y = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[1];
    qlookbindInv_z = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[2];
    qlookbindInv_w = AP_F4((this->m_data).m_qlookbindInv.m_Quaternion)[3];
    qlookfrom_x = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[0];
    qlookfrom_y = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[1];
    qlookfrom_z = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[2];
    qlookfrom_w = AP_F4((this->m_data).m_qlookfrom.m_Quaternion)[3];
    qlookidle_x = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[0];
    qlookidle_y = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[1];
    qlookidle_z = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[2];
    qlookidle_w = AP_F4((this->m_data).m_qlookidle.m_Quaternion)[3];
    AP_SET3(lookFrom.m_Quaternion, qlookbindInv_x * qlookfrom_w + qlookfrom_x * qlookbindInv_w + (qlookfrom_y * qlookbindInv_z - qlookbindInv_y * qlookfrom_z), qlookbindInv_y * qlookfrom_w + qlookfrom_y * qlookbindInv_w + (qlookfrom_z * qlookbindInv_x - qlookbindInv_z * qlookfrom_x), qlookbindInv_z * qlookfrom_w + qlookfrom_z * qlookbindInv_w + (qlookfrom_x * qlookbindInv_y - qlookbindInv_x * qlookfrom_y));
    AP_F4(lookFrom.m_Quaternion)[3] =
         qlookfrom_w * qlookbindInv_w - (qlookfrom_x * qlookbindInv_x + qlookfrom_y * qlookbindInv_y + qlookfrom_z * qlookbindInv_z) * 1.0f;
    AP_SET3(lookIdle.m_Quaternion, qlookbindInv_x * qlookidle_w + qlookidle_x * qlookbindInv_w + (qlookidle_y * qlookbindInv_z - qlookbindInv_y * qlookidle_z), qlookbindInv_y * qlookidle_w + qlookidle_y * qlookbindInv_w + (qlookidle_z * qlookbindInv_x - qlookbindInv_z * qlookidle_x), qlookbindInv_z * qlookidle_w + qlookidle_z * qlookbindInv_w + (qlookidle_x * qlookbindInv_y - qlookbindInv_x * qlookidle_y));
    AP_F4(lookIdle.m_Quaternion)[3] = qlookidle_w * qlookbindInv_w - (qlookidle_x * qlookbindInv_x + qlookidle_y * qlookbindInv_y + qlookidle_z * qlookbindInv_z) * 1.0f
    ;
    ((CLookAt *)(&(this->m_data).m_lookat))->Initialise(lookat, lookFrom, lookIdle, duration, true, 1.2217306f);
  }
  return;
}

// 0x22a6a8 CCharacter::GetLooking
struct MAm4 CCharacter::GetLooking(MAm4ref m) {
	// ori = lookfrom * lookbindInv, anim = lookanimfrom * lookbindInv (quaternion products)
	auto multiply = [](const float *a, const float *b, float *out) {
		out[0] = b[0] * a[3] + a[0] * b[3] + (a[1] * b[2] - b[1] * a[2]);
		out[1] = b[1] * a[3] + a[1] * b[3] + (a[2] * b[0] - b[2] * a[0]);
		out[2] = b[2] * a[3] + a[2] * b[3] + (a[0] * b[1] - b[0] * a[1]);
		out[3] = a[3] * b[3] - (a[0] * b[0] + a[1] * b[1] + a[2] * b[2]) * 1.0f;
	};
	MAq ori;
	MAq anim;
	multiply(AP_F4(m_data.m_qlookfrom.m_Quaternion), AP_F4(m_data.m_qlookbindInv.m_Quaternion), AP_F4(ori.m_Quaternion));
	multiply(AP_F4(m_data.m_qlookanimfrom.m_Quaternion), AP_F4(m_data.m_qlookbindInv.m_Quaternion), AP_F4(anim.m_Quaternion));
	return m_data.m_lookat.Looking(m, m_data.m_vlookfrom, ori, anim);
}

// 0x22a750 CCharacter::GetShootPosition
struct MAv4 CCharacter::GetShootPosition(MAreal sf) {
	float x = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[0];
	float y = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[1];
	float z = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[2];
	MAm4 matrix;
	if (this->GetAttached().m_pPointer == nullptr) {
		matrix = LinearInterpolate(m_data.m_m4PreviousMatrix, m_data.m_m4Matrix, sf, 1, 2);
	} else if (!this->IsDriving()) {
		matrix = this->GetAnimatedAttachedMatrix(sf, 1.0f);
	} else {
		matrix = this->GetAttachedMatrix(sf);
	}
	MAv4 shootPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(shootPosition.m_Vector)[lane] =
			AP_F4(matrix.m_Matrix.col[0])[lane] * x + AP_F4(matrix.m_Matrix.col[1])[lane] * y +
			AP_F4(matrix.m_Matrix.col[2])[lane] * z + AP_F4(matrix.m_Matrix.col[3])[lane] * 1.0f;
	}
	return shootPosition;
}

// 0x22a840 CCharacter::GetShootPosition
struct MAv4 CCharacter::GetShootPosition() {
	float x = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[0];
	float y = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[1];
	float z = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[2];
	MAm4 attachedMatrix;
	const MAm4 *matrix = &m_data.m_m4Matrix;
	if (this->GetAttached().m_pPointer != nullptr) {
		if (!this->IsDriving()) {
			attachedMatrix = this->GetAnimatedAttachedMatrix(1.0f, 1.0f);
		} else {
			attachedMatrix = this->GetAttachedMatrix(1.0f);
		}
		matrix = &attachedMatrix;
	}
	MAv4 shootPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(shootPosition.m_Vector)[lane] =
			AP_F4(matrix->m_Matrix.col[0])[lane] * x + AP_F4(matrix->m_Matrix.col[1])[lane] * y +
			AP_F4(matrix->m_Matrix.col[2])[lane] * z + AP_F4(matrix->m_Matrix.col[3])[lane] * 1.0f;
	}
	return shootPosition;
}

// 0x22a930 CCharacter::GetTargettablePosition
struct MAv4 CCharacter::GetTargettablePosition() {
	float x = AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[0];
	float y = AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[1];
	float z = AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[2];
	MAm4 attachedMatrix;
	const MAm4 *matrix = &m_data.m_m4Matrix;
	if (this->GetAttached().m_pPointer != nullptr) {
		if (!this->IsDriving()) {
			attachedMatrix = this->GetAnimatedAttachedMatrix(1.0f, 1.0f);
		} else {
			attachedMatrix = this->GetAttachedMatrix(1.0f);
		}
		matrix = &attachedMatrix;
	}
	MAv4 targetPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(targetPosition.m_Vector)[lane] =
			AP_F4(matrix->m_Matrix.col[0])[lane] * x + AP_F4(matrix->m_Matrix.col[1])[lane] * y +
			AP_F4(matrix->m_Matrix.col[2])[lane] * z + AP_F4(matrix->m_Matrix.col[3])[lane] * 1.0f;
	}
	return targetPosition;
}

// 0x22aa20 CCharacter::LockOn
bool CCharacter::LockOn() {
	bool bFoundTarget = false;
	if (this->ValidWeapon() || m_data.m_requestedDrawWeapon.m_pPointer != nullptr) {
		MAm4 m4ShootMatrix = GameCamera::GetInstance()->GetCameraMatrix();
		// camera direction: the negated camera z axis, normalised over all four lanes
		float cameraDir[4];
		for (int lane = 0; lane < 4; lane++) {
			cameraDir[lane] = 0.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[lane];
		}
		cameraDir[3] = (1.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[3]) - 1.0f;
		float scale = 1.0f / sqrtf(cameraDir[0] * cameraDir[0] + cameraDir[1] * cameraDir[1] + cameraDir[2] * cameraDir[2] + cameraDir[3] * cameraDir[3]);
		MAv4 CameraDir;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(CameraDir.m_Vector)[lane] = cameraDir[lane] * scale;
		}
		MAv4 cameraPos;
		AP_COPY4(cameraPos.m_Vector, m4ShootMatrix.m_Matrix.col[3]);
		if (this->GetVehicle().m_pPointer == nullptr) {
			MAv4 shootPosition = this->GetShootPosition();
			bFoundTarget = m_data.m_autoTargeter.GetBestTarget_OnFoot(shootPosition, cameraPos, CameraDir, m_data.m_p_target);
		} else {
			MAv4 shootPosition = this->GetShootPosition();
			MAm4 characterMatrix = this->GetMatrix();
			STargetAngleBounds shootBounds;
			this->GetShootBounds(shootBounds);
			MAv4 direction;
			MAv4 up;
			AP_COPY4(direction.m_Vector, characterMatrix.m_Matrix.col[1]);
			AP_COPY4(up.m_Vector, characterMatrix.m_Matrix.col[0]);
			CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
			bFoundTarget = m_data.m_autoTargeter.GetBestTarget_InCar(shootPosition, direction, up, cameraPos, CameraDir, shootBounds, m_data.m_p_target, vehicle);
		}
	}
	if (!bFoundTarget) {
		m_data.m_p_target.m_pPointer->Invalidate();
		this->InvalidateLookAt(false);
	}
	return bFoundTarget;
}

// 0x22abf8 CCharacter::GetOptionalTargets
void CCharacter::GetOptionalTargets(struct CAutoPtr_CTarget_int_ &p_targetLeftRef, struct CAutoPtr_CTarget_int_ &p_targetRightRef) {
	if (this->ValidWeapon()) {
		MAm4 m4ShootMatrix = GameCamera::GetInstance()->GetCameraMatrix();
		// camera direction: the negated camera z axis, flattened (y = 0) and normalised
		float cameraDir[4];
		for (int lane = 0; lane < 4; lane++) {
			cameraDir[lane] = 0.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[lane];
		}
		cameraDir[3] = (1.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[3]) - 1.0f;
		cameraDir[1] = 0.0f;
		float scale = 1.0f / sqrtf(cameraDir[0] * cameraDir[0] + cameraDir[1] * cameraDir[1] + cameraDir[2] * cameraDir[2] + cameraDir[3] * cameraDir[3]);
		MAv4 CameraDir;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(CameraDir.m_Vector)[lane] = cameraDir[lane] * scale;
		}
		MAv4 cameraPos;
		AP_COPY4(cameraPos.m_Vector, m4ShootMatrix.m_Matrix.col[3]);
		if (this->GetVehicle().m_pPointer == nullptr) {
			MAv4 shootPosition = this->GetShootPosition();
			m_data.m_autoTargeter.GetOptionalTargets_OnFoot(shootPosition, m_data.m_p_target, cameraPos, CameraDir, p_targetLeftRef, p_targetRightRef);
		} else {
			MAv4 shootPosition = this->GetShootPosition();
			MAm4 characterMatrix = this->GetMatrix();
			STargetAngleBounds shootBounds;
			this->GetShootBounds(shootBounds);
			MAv4 direction;
			MAv4 up;
			AP_COPY4(direction.m_Vector, characterMatrix.m_Matrix.col[2]);
			AP_COPY4(up.m_Vector, characterMatrix.m_Matrix.col[1]);
			CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
			m_data.m_autoTargeter.GetOptionalTargets_InCar(shootPosition, m_data.m_p_target, direction, up, cameraPos, CameraDir, shootBounds, p_targetLeftRef, p_targetRightRef, vehicle);
		}
	}
}

// 0x22adb0 CCharacter::GetShootBounds
void CCharacter::GetShootBounds(struct STargetAngleBounds &shootBounds) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fEpsilon;
  eCharPositionType eVar1;
  CAutoPtr_IVehicle_int_ vehicle;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  EFactoryType handlingType;
  MAreal *pMVar4;
  MAreal MVar5;
  MAreal MVar6;
  
  shootBounds.m_fRangeMax = 100.0f;
  shootBounds.m_fRangeScale = 1.0f;
  shootBounds.m_fWeight = 0.35f;
  shootBounds.m_fRange = 1.0f;
  shootBounds.m_bRangeBound = true;
  shootBounds.m_bCameraBound = false;
  shootBounds.m_fRangeMin = 0.0f;
  vehicle = (this)->GetVehicle();
  this_00 = ((vehicle.m_pPointer))->GetSpecification();
  handlingType = (((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
  if (handlingType == EFactoryType_Bike_Handling) {
    shootBounds.m_fMin = -1.0210177f;
    shootBounds.m_fMax = 1.5446165f;
    shootBounds.m_eBias = eTargetBias_None;
    shootBounds.m_fRangeHeading = 0.0f;
    shootBounds.m_fCentre = 0.0f;
  }
  else {
    eVar1 = (this->m_data).m_animPositionType;
    pMVar4 = &shootBounds.m_fRangeHeading;
    if (eVar1 == eCharPositionType_Driver) {
      *pMVar4 = -0.7853982f;
    }
    else if (eVar1 == eCharPositionType_FrontRight) {
      *pMVar4 = 0.7853982f;
    }
    else {
      *pMVar4 = 0.0f;
    }
    eVar1 = (this->m_data).m_animPositionType;
    if (eVar1 == eCharPositionType_Driver) {
      MVar6 = -2.0682154f;
      shootBounds.m_eBias = eTargetBias_None;
      MVar5 = 0.4974189f;
    }
    else {
      shootBounds.m_eBias = eTargetBias_None;
      if (eVar1 == eCharPositionType_FrontRight) {
        MVar6 = -0.4974189f;
        MVar5 = 3.115413f;
      }
      else {
        shootBounds.m_fRangeHeading = 0.0f;
        MVar6 = -3.1154127f;
        MVar5 = 3.1154127f;
      }
    }
    shootBounds.m_fCentre = 0.0f;
    shootBounds.m_fMin = MVar6;
    shootBounds.m_fMax = MVar5;
  }
  return;
}

// 0x22af78 CCharacter::CanTarget
bool CCharacter::CanTarget(struct CAutoPtr_ICharacter_int_ target) {
	eStateMachine runningStateMachine = this->RunningStateMachine();
	if (runningStateMachine != eStateMachine_InCar) {
		return true;
	}
	CAutoPtr_IVehicle_int_ targetVehicle = target.m_pPointer->GetVehicle();
	CAutoPtr_const_IVehicle_int_ ownVehicle = this->GetVehicle__c();
	if (targetVehicle.m_pPointer == ownVehicle.m_pPointer) {
		return false;
	}
	MAm4 matrix = this->GetMatrix();
	MAv4 targetPosition = target.m_pPointer->GetPosition();
	MAv4 &shootOffset = this->GetShootPositionOffset();
	return m_data.m_inCarStateMachine.CanTargetPosition(matrix, targetPosition, shootOffset, false);
}

// 0x22b080 CCharacter::TakeDamage
void CCharacter::TakeDamage(float amount, struct MAv4 *from, EWeapons *weapon, bool headShot, struct CAutoPtr_ICharacter_int_ fromCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
	// bool shotInBack;
	// bool big;
	// struct MAv4 &rhs;
	// MAreal result;
	// float r;
	if (amount == 0.0f) {
		return;
	}
	if (NetworkCharacterDamage(CAutoPtr_ICharacter_int_{this}, amount, from, weapon, false)) {
		return;
	}
	if (weapon != nullptr) {
		m_data.m_requestedBeenShot = true;
	}
	if (this->IsDead()) {
		return;
	}
	if (fromCharacter.m_pPointer != nullptr && fromCharacter.m_pPointer->GetRole() == eCharacterRole_Player) {
		CCharacterSoundManager *sounds = (CCharacterSoundManager *)_7hamster_g_aSingletons[0x60];
		ECharacterType type = this->GetCharacterType();
		switch (sounds->m_cLoader.FindCharacterGroup((uint)type)) {
		case 1:
			sounds->PlayCharacterSound(CAutoPtr_const_CCharacter_int_{this}, 1);
			break;
		case 2:
			sounds->PlayCharacterSound(CAutoPtr_const_CCharacter_int_{this}, 4);
			break;
		case 3:
			sounds->PlayCharacterSound(CAutoPtr_const_CCharacter_int_{this}, 4);
			break;
		default:
			break;
		}
	}
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		amount = amount * BITCAST(float, 0x3dccccceu); // 0.10000001f
		((CRumble *)_7hamster_g_aSingletons[0x70])->SetShot(EPlayer1);
	}
	this->SubtractDamage(amount, true);
	int deathAnim = 1;
	if (m_data.m_health == 0.0f && from != nullptr && weapon != nullptr) {
		float disp[4];
		for (int i = 0; i < 4; i++) {
			disp[i] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i] - AP_F4(from->m_Vector)[i];
		}
		const float *facing = AP_F4(m_data.m_m4Matrix.m_Matrix.col[2]);
		float cosAngle = facing[0] * disp[0] + facing[1] * disp[1] + facing[2] * disp[2] + facing[3] * disp[3];
		bool shotInBack = 0.0f < cosAngle;
		bool big = false;
		float dist = sqrtf(disp[0] * disp[0] + disp[1] * disp[1] + disp[2] * disp[2] + disp[3] * disp[3]);
		if (dist < 6.0f && (*weapon == eWeapon70_Shotgun || *weapon == eWeapon00_Bullpup)) {
			big = true;
		}
		if (shotInBack) {
			if (big) {
				deathAnim = 6;
			} else {
				float r = ((CCharacterManager *)_7hamster_g_aSingletons[0x71])->GetRandomFloat01();
				deathAnim = (r < 0.8f) ? 5 : 1;
			}
		} else {
			if (big) {
				deathAnim = 3;
			} else {
				float r = ((CCharacterManager *)_7hamster_g_aSingletons[0x71])->GetRandomFloat01();
				if (r < 0.4f) {
					deathAnim = 2;
				} else {
					deathAnim = (r < 0.8f) ? 4 : 1;
				}
			}
		}
	}
	m_data.m_deathAnim = deathAnim;
}

// 0x22b358 CCharacter::SubtractDamage
void CCharacter::SubtractDamage(float amount, bool useArmour) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct IMovingObject *from;
	// struct MAm4 mat;
	// struct PHLineCollisionResult collision_result;
	// struct PHLineCollisionParameters params;
	// uint128_t t1;
	// uint128_t t2;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (profile->IsCheatActive(eCheat_Invincibility) && m_data.m_eRoleInLife == eCharacterRole_Player) {
		return;
	}
	if (useArmour) {
		amount = amount * m_data.m_fArmour;
	}
	float newHealth = m_data.m_health - amount;
	m_data.m_health = newHealth;
	if (newHealth <= 1e-05f) {
		((CCharacterSoundManager *)_7hamster_g_aSingletons[0x60])->StopCharacterSound(CAutoPtr_const_IMovingObject_int_{this});
		m_data.m_health = 0.0f;
		if (this->ValidWeapon() && !this->IsDriving()) {
			CCollectableManager *collectables = (CCollectableManager *)_7hamster_g_aSingletons[0xb7];
			MAm4 mat;
			for (int c = 0; c < 4; c++) {
				AP_COPY4(mat.m_Matrix.col[c], m_data.m_m4Matrix.m_Matrix.col[c]);
			}
			PHLineCollisionResult collision_result;
			memset(&collision_result, 0, sizeof(collision_result));
			PHLineCollisionParameters params;
			memset(&params, 0, sizeof(params));
			// vadd vf0+ (asm 0x22b42c)
			AP_SET4(params.point.m_Vector, vu0_add(0.0f, AP_F4(mat.m_Matrix.col[3])[0]), vu0_add(0.0f, AP_F4(mat.m_Matrix.col[3])[1]), vu0_add(0.0f, AP_F4(mat.m_Matrix.col[3])[2]), 0.0f);
			AP_SET4(params.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
			params.length = 10.0f;
			params.lineCheck = 0x20;
			params.exclude = nullptr;
			phLineCollision(g_physics_engine, &params, &collision_result, 1, 0.0f, nullptr, nullptr, 4);
			if (collision_result.result != 1) {
				AP_F4(mat.m_Matrix.col[3])[1] = AP_F4(mat.m_Matrix.col[3])[1] - collision_result.intercept;
				type__6_11361 gadget = this->GetWeaponGadget();
				collectables->AddCollectable(mat, (int)gadget, 0.0f, 0.0f, false, CAutoPtr_CLifeActor_Collectable_int_{nullptr});
			}
		}
	}
	((CCharacterSoundManager *)_7hamster_g_aSingletons[0x60])->PlayCharacterSound(CAutoPtr_const_CCharacter_int_{this}, 0);
}

// 0x22b550 CCharacter::CoreInitialise
void CCharacter::CoreInitialise(ECharacterType eCharacterType, ECharacterRoles eRole, bool full) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ObserverNode *node;
	// struct ObserverNode *nextNode;
	// int slot;
	// int buffer;
	// MAint i;
	// uint128_t t1;
	// uint128_t t2;
	// char lcBoneName[44];
	// uint32 nB;
	// uint32 nN;
	// uint32 i;
	// uint32 iBone;
	if (full == true) {
		ObserverNode *node = m_data.m_observers;
		if (node != nullptr) {
			do {
				ObserverNode *nextNode = node->m_next;
				if (node != nullptr) {
					node->m_observer.m_pPointer = nullptr;
					node->m_next = TheObserverSystem.m_freeList;
					TheObserverSystem.m_freeList = node;
				}
				node = nextNode;
			} while (node != nullptr);
			m_data.m_observers = nullptr;
		}
		m_data.m_observers = nullptr;
	}
	for (int slot = 0; slot < 2; slot++) {
		for (int buffer = 1; buffer >= 0; buffer--) {
			m_data.m_missionAnimations[slot][buffer].m_state = eMissionAnimationPlayingState_failed;
		}
	}
	m_data.m_eRoleInLife = eRole;
	m_data.m_characterType = eCharacterType;
	CCharacterManager *manager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	m_data.m_characterAnimationType = manager->GetCharacterAnimationType(eCharacterType);
	eCharAnimType skinGeneric = ((CCharacterManager *)_7hamster_g_aSingletons[0x71])->GetSkinGenericAnimationType(eCharacterType);
	m_data.m_animDriveType = None;
	m_data.m_animPositionType = eCharPositionType_None;
	m_data.m_weaponAnimType = (eWeaponAnimType)0;
	m_data.m_skinGenericAnimType = skinGeneric;
	m_data.m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
	m_data.m_animState.m_condition = (eAnimCondition)0;
	m_data.m_animState.m_state = (eAnimState)0;
	m_data.m_onMissionTruck = false;
	m_data.m_stepDidCollisionCount = 0;
	m_data.m_deadLyingOnGround = false;
	if (full == true) {
		m_data.m_enterExitReason = (EEnterExitVehicleReason)-2;
	}
	m_data.m_requestedEnterExitReason = (EEnterExitVehicleReason)-2;
	m_BPStaticOverlaps.m_LastResetRegisterCounter = g_ResetRegisterCounter;
	for (int i = 0; i < 16; i++) {
		m_BPStaticOverlaps.ResetLevel(i);
	}
	m_BPStaticOverlaps.m_HighestActiveLevel = -1;
	m_data.m_requestedDrawWeapon.m_pPointer = nullptr;
	this->InvalidateWeapon();
	m_data.m_willEnter.m_drive = 1;
	m_data.m_willEnter.m_sit = 1;
	m_data.m_requestedHolsterWeapon = false;
	m_data.m_requestedShootWeapon = false;
	m_data.m_requestedAimWeapon = false;
	m_data.m_requestedHitTarget = false;
	m_data.m_requestedCheckTarget = false;
	m_data.m_requestedReloadWeapon = false;
	m_data.m_crouchRequested = false;
	m_data.m_crouchCowerRequested = false;
	m_data.m_requestedEnterVehicle = false;
	m_data.m_requestedExitVehicle = false;
	m_data.m_requestedTargetOrientation = (eCharacterOrientation)-1;
	m_data.m_requestedGetOutOfTheWayLeft = false;
	m_data.m_requestedGetOutOfTheWayRight = false;
	m_data.m_requestedMelee = false;
	m_data.m_requestedMeleeTarget = nullptr;
	m_data.m_requestedBeenShot = false;
	AP_SET4(m_data.m_requestedWalkVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedTargetCentre.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	m_data.m_startDecomposeTime = -1.0f;
	AP_SET4(m_data.m_requestedTargetFacing.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedTargetUp.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_requestedTargetHeading.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	{
		CAutoPtr_IVehicle_int_ none;
		none.m_pPointer = nullptr;
		this->SetVehicle(none);
	}
	{
		CAutoPtr_IVehicle_int_ none;
		none.m_pPointer = nullptr;
		this->SetEnteringVehicle(none, (EVehicleDoor)-2);
	}
	m_data.m_door = (EVehicleDoor)-1;
	m_data.m_allowVehicleExit = true;
	m_data.m_deathAnim = 1;
	AP_SET4(m_data.m_groundNormal.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	m_data.m_previousDriver.m_pPointer = nullptr;
	m_data.m_requestedArrested = false;
	m_data.m_isArrested = false;
	m_data.m_requestedHitByMeleeFromCharacter = nullptr;
	m_data.m_allowShooting = true;
	m_data.m_floorObject = nullptr;
	uint32 flags = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->GetCharacterCategoryFlags(eCharacterType);
	if ((flags & 0x804) == 0) {
		m_data.m_materialSubstance = 0;
	} else {
		float r = ((CCharacterManager *)_7hamster_g_aSingletons[0x71])->GetRandomFloat01();
		m_data.m_materialSubstance = (int)(r * 60.0f); // cvt.w.s
	}
	m_data.m_cLineOfSight.Initialise(_21CCharacterLineOfSight_MaxLOSAngle);
	m_data.m_fArmour = 1.0f;
	m_data.m_piAnimControl.m_pPointer->Initialise(0);
	m_data.m_autoTargeter.Initialise(m_data.m_eRoleInLife);
	m_data.m_lookIdleRequested = false;
	m_data.m_lookat.Reset(true);
	AP_SET4(m_data.m_vlookfrom.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_qlookfrom.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(m_data.m_qlookanimfrom.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(m_data.m_qlookidle.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(m_data.m_qlookbindInv.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	HAnimControl *animControl = m_data.m_piAnimControl.m_pPointer;
	const CSkeleton *skeleton = nullptr;
	if (animControl != nullptr) {
		skeleton = animControl->m_piSkeleton.m_pPointer;
	}
	m_data.m_uiLeftFoot = 0;
	m_data.m_uiHead = 0;
	m_data.m_uiPelvis = 0;
	m_data.m_uiRoot = 0;
	if (skeleton != nullptr) {
		uint32 nB = skeleton->m_pSkeletonHeader->nBones;
		if (nB != 0) {
			uint32 i = 0;
			int nFound = 0;
			char lcBoneName[44];
			memset(lcBoneName, 0, sizeof(lcBoneName)); // PS2: stack buffer, byte 43 left as is
			do {
				strncpy(lcBoneName, skeleton->m_pBones[i].boneName, 0x2b);
				cch_strlwr(lcBoneName);
				bool found = true;
				if (strstr(lcBoneName, "skeleton") != nullptr) {
					m_data.m_uiRoot = i;
				} else if (strstr(lcBoneName, "pelvis") != nullptr) {
					m_data.m_uiPelvis = i;
				} else if (strstr(lcBoneName, "head") != nullptr) {
					m_data.m_uiHead = i;
				} else if (strstr(lcBoneName, "left_foot") != nullptr) {
					m_data.m_uiLeftFoot = i;
				} else {
					found = false;
				}
				if (found) {
					nFound++;
				}
				i++;
			} while (i < nB && nFound != 4);
		}
		m_data.m_uiRoot = nB; // as in the original: overwrites the "skeleton" bone index
	}
	if (skeleton != nullptr) {
		MAm4 inverse = skeleton->m_pBones[m_data.m_uiHead].inverseTransform;
		MAq q = MAq::construct(inverse);
		m_data.m_qlookbindInv = q;
		const float *qf = AP_F4(q.m_Quaternion);
		AP_SET4(m_data.m_qlookidle.m_Quaternion, 0.0f - qf[0], 0.0f - qf[1], 0.0f - qf[2], 1.0f * qf[3]);
	}
	m_data.m_bAnimateRootInterp = (eRole == eCharacterRole_Player);
	m_data.m_animLinearRotationY = 0.0f;
	m_data.m_fRootTimer = 0.0f;
	m_data.m_health = 1.0f;
	AP_SET4(m_data.m_animatedAttachOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_prevAnimatedAttachOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_qAnimatedRoot.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(m_data.m_qPrevAnimatedRoot.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(m_data.m_qStartRoot.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(m_data.m_qEndRoot.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(m_data.m_animLinearVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_additionalVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	m_data.m_bAnimateRootInWorld = true;
	m_data.m_fRootDuration = kRootDurationInit;
	m_data.m_bAnimLinearIsWorld = true;
	this->InitData();
	m_data.m_fRenderAlpha = 1.0f;
	m_data.m_fLastStepTime = 0.0f;
	AP_SET4(m_data.m_v4ShootPositionOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_v4TargettablePositionOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_v4ShootPositionOffsetLast_Smoothed.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(m_data.m_v4TargettablePositionOffsetLast_Smoothed.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	if (this->IsSkinLoaded()) {
		m_data.m_eSkinState = ESkinState_Loaded;
	} else {
		m_data.m_eSkinState = (eSkinState)2;
	}
	m_data.m_lod = g_PedLods.eLow;
	bool bDrawShadow = true;
	this->SetDrawShadowFlag(bDrawShadow);
	m_data.m_groundMaterial = -1;
	m_data.m_fullBodyAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	m_data.m_fullBodyAnimType = (eAnimType)-2;
	m_data.m_overlayAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	m_data.m_overlayAnimType = (eAnimType)-2;
	m_data.m_additiveAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	m_data.m_additiveAnimType = (eAnimType)-2;
	m_data.m_breatheAdditiveAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	m_data.m_breatheAdditiveAnimType = (eAnimType)-2;
	m_data.m_turnAdditiveAnim.__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	m_data.m_turnAdditiveAnimType = (eAnimType)-2;
	m_data.m_p_target = ((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->CreateTarget();
}

// 0x22bc38 CCharacter::GetAttachedMatrix
struct MAm4 CCharacter::GetAttachedMatrix(MAreal sf) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	MAm4 m4Matrix;
	if (this->GetVehicle__c().m_pPointer == nullptr) {
		m4Matrix = m_data.m_piAttachMatrix.m_pPointer->GetMatrix();
	} else {
		CAutoPtr_IHandling_int_ handling = ((IVehicle *)this->GetVehicle__c().m_pPointer)->GetHandling();
		m4Matrix = handling.m_pPointer->GetMatrix(sf);
	}
	MAm4 result;
	const float *offset = AP_F4(m_data.m_v4AttachOffset.m_Vector);
	for (int c = 0; c < 3; c++) {
		AP_COPY4(result.m_Matrix.col[c], m4Matrix.m_Matrix.col[c]);
	}
	for (int i = 0; i < 4; i++) {
		AP_F4(result.m_Matrix.col[3])[i] = AP_F4(m4Matrix.m_Matrix.col[0])[i] * offset[0] +
		                                   AP_F4(m4Matrix.m_Matrix.col[1])[i] * offset[1] +
		                                   AP_F4(m4Matrix.m_Matrix.col[2])[i] * offset[2] +
		                                   AP_F4(m4Matrix.m_Matrix.col[3])[i] * offset[3];
	}
	return result;
}

// 0x22bd58 CCharacter::GetMatrixByUpWithHeading
struct MAm4 CCharacter::GetMatrixByUpWithHeading(MAm4ref m, MAv4ref vUp) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float afVar2 [4];
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  MAm4 m4Matrix;
  
  fVar3 = AP_F4((m.m_Matrix).col[2])[0];
  fVar8 = AP_F4((m.m_Matrix).col[2])[1];
  fVar4 = AP_F4((m.m_Matrix).col[2])[2];
  fVar6 = AP_F4(vUp.m_Vector)[1];
  fVar7 = AP_F4(vUp.m_Vector)[2];
  fVar5 = AP_F4(vUp.m_Vector)[0];
  fVar1 = fVar6 * fVar4 - fVar8 * fVar7;
  fVar4 = fVar7 * fVar3 - fVar4 * fVar5;
  fVar3 = fVar5 * fVar8 - fVar3 * fVar6;
  if (fVar1 * fVar1 + fVar4 * fVar4 + fVar3 * fVar3 + 0.0f < 0.0001f) {
    AP_F4(m4Matrix.m_Matrix.col[0])[0] = 1.0f;
    AP_F4(m4Matrix.m_Matrix.col[0])[1] = 0.0f;
    AP_F4(m4Matrix.m_Matrix.col[0])[2] = 0.0f;
    AP_F4(m4Matrix.m_Matrix.col[0])[3] = 0.0f;
  }
  else {
    fVar8 = vu0_rsqrt(1.0f, fVar1 * fVar1 + fVar4 * fVar4 + fVar3 * fVar3 + 0.0f);
    AP_F4(m4Matrix.m_Matrix.col[0])[0] = fVar1 * fVar8;
    AP_F4(m4Matrix.m_Matrix.col[0])[1] = fVar4 * fVar8;
    AP_F4(m4Matrix.m_Matrix.col[0])[2] = fVar3 * fVar8;
    AP_F4(m4Matrix.m_Matrix.col[0])[3] = fVar8 * 0.0f;
  }
  AP_F4(m4Matrix.m_Matrix.col[1])[3] = AP_F4(vUp.m_Vector)[3];
  afVar2[1] = AP_F4(m4Matrix.m_Matrix.col[0])[2] * fVar5 - fVar7 * AP_F4(m4Matrix.m_Matrix.col[0])[0];
  afVar2[0] = AP_F4(m4Matrix.m_Matrix.col[0])[1] * fVar7 - fVar6 * AP_F4(m4Matrix.m_Matrix.col[0])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(m4Matrix.m_Matrix.col[0])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(m4Matrix.m_Matrix.col[0])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(m4Matrix.m_Matrix.col[0])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(m4Matrix.m_Matrix.col[0])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = fVar5;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = fVar6;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = fVar7;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = AP_F4(m4Matrix.m_Matrix.col[1])[3];
  afVar2[2] = AP_F4(m4Matrix.m_Matrix.col[0])[0] * fVar6 - fVar5 * AP_F4(m4Matrix.m_Matrix.col[0])[1];
  afVar2[3] = 0.0f;
  memcpy(&(__return_storage_ptr__->m_Matrix).col[2], afVar2, 16);
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = 0.0f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = 0.0f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = 0.0f;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = 1.0f;
  return __ret;
}

// 0x22be78 CCharacter::GetAnimatedAttachedMatrix
struct MAm4 CCharacter::GetAnimatedAttachedMatrix(MAreal sf, MAreal tsf) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	// MAreal t;
	// MAint dummy;
	// struct MAq qAnimatedRootOffset;
	// MAreal dummy;
	// MAreal result;
	// struct MAm4 result;
	// struct MAm3 m3a;
	// struct MAm3 m3b;
	// struct MAm3 result;
	// MAreal s;
	MAm4 m4Matrix = this->CalculateAnimatedCharacterMatrix_Attached(tsf);
	float offset[4];
	for (int i = 0; i < 4; i++) {
		float prev = AP_F4(m_data.m_prevAnimatedAttachOffset.m_Vector)[i];
		offset[i] = (prev * 1.0f - prev * sf) + AP_F4(m_data.m_animatedAttachOffset.m_Vector)[i] * sf;
	}
	for (int i = 0; i < 4; i++) {
		float rotated = AP_F4(m4Matrix.m_Matrix.col[0])[i] * offset[0] + AP_F4(m4Matrix.m_Matrix.col[1])[i] * offset[1] +
		                AP_F4(m4Matrix.m_Matrix.col[2])[i] * offset[2] + AP_F4(m4Matrix.m_Matrix.col[3])[i] * offset[3];
		AP_F4(m4Matrix.m_Matrix.col[3])[i] = AP_F4(m4Matrix.m_Matrix.col[3])[i] + rotated;
	}
	if (1.1920929e-07f < m_data.m_fRootDuration) {
		float q[4];
		for (int i = 0; i < 4; i++) {
			float prev = AP_F4(m_data.m_qPrevAnimatedRoot.m_Quaternion)[i];
			q[i] = (AP_F4(m_data.m_qAnimatedRoot.m_Quaternion)[i] * sf - prev * sf) + prev * 1.0f;
		}
		float lenSq = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
		float invLen = 1.0f / sqrtf(lenSq);
		MAq qAnimatedRootOffset;
		AP_SET4(qAnimatedRootOffset.m_Quaternion, q[0] * invLen, q[1] * invLen, q[2] * invLen, q[3] * invLen);
		if (m_data.m_bAnimateRootInWorld == true) {
			MAv3 v;
			// vadd vf0+ (asm 0x22bf64)
			AP_SET4(v.m_Vector, vu0_add(0.0f, AP_F4(m4Matrix.m_Matrix.col[3])[0]), vu0_add(0.0f, AP_F4(m4Matrix.m_Matrix.col[3])[1]), vu0_add(0.0f, AP_F4(m4Matrix.m_Matrix.col[3])[2]), 0.0f);
			MAm4 result;
			memset(&result, 0, sizeof(result));
			result.initFromQandV3(qAnimatedRootOffset, v);
			m4Matrix = result;
		} else {
			MAm3 m3a = MAm3::construct(m4Matrix);
			MAm3 result;
			memset(&result, 0, sizeof(result));
			result = qAnimatedRootOffset;
			MAm3 m3b = result;
			m3a *= m3b;
			MAv4 translation;
			AP_COPY4(translation.m_Vector, m4Matrix.m_Matrix.col[3]);
			m4Matrix = MAm4::construct(m3a, translation);
		}
	}
	MAm4 out;
	for (int c = 0; c < 3; c++) {
		AP_COPY4(out.m_Matrix.col[c], m4Matrix.m_Matrix.col[c]);
	}
	for (int i = 0; i < 4; i++) {
		float vel = AP_F4(m_data.m_additionalVelocity.m_Vector)[i] * sf;
		AP_F4(out.m_Matrix.col[3])[i] = AP_F4(m4Matrix.m_Matrix.col[3])[i] + vel * 0.033333335f;
	}
	return out;
}

// 0x22c0e0 CCharacter::CalculateAnimatedCharacterMatrix_Attached
struct MAm4 CCharacter::CalculateAnimatedCharacterMatrix_Attached(MAreal tsf) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Matrix;
	// struct MAv4 v4Centre;
	// struct MAv4 v4AttachOffset;
	// struct CAutoPtr_const_IVehicle_int_ v;
	// struct IGetMatrix *p;
	// struct IVehicle *result;
	// MAreal result;
	// struct MAq ori;
	// struct MAm4 orientM;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 result;
	MAm4 m4Matrix;
	memset(&m4Matrix, 0, sizeof(m4Matrix)); // PS2: left uninitialised on the requestedOffset-only path
	bool haveOrient = true;
	MAm4 orientM;
	memset(&orientM, 0, sizeof(orientM));
	if (this->IsStandingOnMissionTruck()) {
		IVehicle *v = cch_VehicleFromAttach(m_data.m_piAttachMatrix.m_pPointer);
		CAutoPtr_IHandling_int_ handling = v->GetHandling();
		orientM = handling.m_pPointer->GetMatrix(tsf);
	} else if (this->GetVehicle__c().m_pPointer != nullptr) {
		CAutoPtr_IHandling_int_ handling = ((IVehicle *)this->GetVehicle__c().m_pPointer)->GetHandling();
		orientM = handling.m_pPointer->GetMatrix(tsf);
	} else if (this->GetEnteringVehicle__c().m_pPointer != nullptr) {
		EDriverEmbarkationState state = m_data.m_embarkationState;
		if (state == EDriverEmbarkationState_GettingIn || state == EDriverEmbarkationState_GettingOut) {
			CAutoPtr_IHandling_int_ handling = ((IVehicle *)this->GetEnteringVehicle__c().m_pPointer)->GetHandling();
			orientM = handling.m_pPointer->GetMatrix(tsf);
		} else {
			haveOrient = false;
		}
	} else {
		orientM = m_data.m_piAttachMatrix.m_pPointer->GetMatrix();
	}
	if (haveOrient) {
		m4Matrix = orientM;
	}
	float v4AttachOffset[4];
	if (1e-05f < cch_dot4(AP_F4(m_data.m_requestedOffset.m_Vector), AP_F4(m_data.m_requestedOffset.m_Vector))) {
		AP_COPY4(v4AttachOffset, m_data.m_requestedOffset.m_Vector);
	} else {
		AP_COPY4(v4AttachOffset, m_data.m_v4AttachOffset.m_Vector);
	}
	v4AttachOffset[3] = 1.0f;
	float v4Centre[4];
	if (1e-05f < cch_dot4(AP_F4(m_data.m_requestedCentre.m_Vector), AP_F4(m_data.m_requestedCentre.m_Vector))) {
		AP_COPY4(v4Centre, m_data.m_requestedCentre.m_Vector);
	} else {
		AP_COPY4(v4Centre, m4Matrix.m_Matrix.col[3]);
	}
	if (1.0f - cch_dot4(AP_F4(m_data.m_requestedUp.m_Vector), AP_F4(m_data.m_requestedUp.m_Vector)) < 1e-05f) {
		if (1.0f - cch_dot4(AP_F4(m_data.m_requestedHeading.m_Vector), AP_F4(m_data.m_requestedHeading.m_Vector)) < 1e-05f) {
			AP_COPY4(m4Matrix.m_Matrix.col[2], m_data.m_requestedHeading.m_Vector);
		}
		MAm4 byUp = this->GetMatrixByUpWithHeading(m4Matrix, m_data.m_requestedUp);
		for (int i = 0; i < 4; i++) {
			AP_F4(m4Matrix.m_Matrix.col[3])[i] = AP_F4(byUp.m_Matrix.col[0])[i] * v4AttachOffset[0] + AP_F4(byUp.m_Matrix.col[1])[i] * v4AttachOffset[1] +
			                                     AP_F4(byUp.m_Matrix.col[2])[i] * v4AttachOffset[2] + v4Centre[i] * v4AttachOffset[3];
		}
		for (int c = 0; c < 3; c++) {
			AP_COPY4(m4Matrix.m_Matrix.col[c], byUp.m_Matrix.col[c]);
		}
	} else {
		for (int i = 0; i < 4; i++) {
			AP_F4(m4Matrix.m_Matrix.col[3])[i] = AP_F4(m4Matrix.m_Matrix.col[0])[i] * v4AttachOffset[0] + AP_F4(m4Matrix.m_Matrix.col[1])[i] * v4AttachOffset[1] +
			                                     AP_F4(m4Matrix.m_Matrix.col[2])[i] * v4AttachOffset[2] + AP_F4(m4Matrix.m_Matrix.col[3])[i] * v4AttachOffset[3];
		}
	}
	if (1e-05f < cch_dot4(AP_F4(m_data.m_qAttachOffset.m_Quaternion), AP_F4(m_data.m_qAttachOffset.m_Quaternion))) {
		MAq ori = m_data.m_qAttachOffset;
		MAv3 zero;
		AP_SET4(zero.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		MAm4 result;
		memset(&result, 0, sizeof(result));
		result.initFromQandV3(ori, zero);
		orientM = result;
		m4Matrix = m4Matrix * orientM;
	}
	if (!((uint32)(m_data.m_embarkationState - EDriverEmbarkationState_Driving) < 2)) {
		if (AP_F4(m4Matrix.m_Matrix.col[3])[1] < m_data.m_onFootStateMachine.GetGroundHeight()) {
			AP_F4(m4Matrix.m_Matrix.col[3])[1] = m_data.m_onFootStateMachine.GetGroundHeight();
		}
	}
	return m4Matrix;
}

// 0x22c560 CCharacter::CalculateCharacterMatrix_Attached
void CCharacter::CalculateCharacterMatrix_Attached(MAreal dt) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matty;
	// struct MAv4 localAnimVel;
	// struct MAm4 worldToLocal;
	// MAreal dummy;
	// MAreal s;
	// MAreal t;
	// struct MAm4 result;
	// struct MAm3 m3a;
	// struct MAm3 m3b;
	// struct MAm3 result;
	// struct CAutoPtr_const_IVehicle_int_ v;
	// struct IGetMatrix *p;
	// struct IVehicle *result;
	MAm4 matty = m_data.m_m4Matrix;
	m_data.m_m4Matrix = this->CalculateAnimatedCharacterMatrix_Attached(1.0f);
	float localAnimVel[4];
	if (m_data.m_bAnimLinearIsWorld == true) {
		// worldToLocal: the transposed rotation, translation column kept.
		const float *c0 = AP_F4(m_data.m_m4Matrix.m_Matrix.col[0]);
		const float *c1 = AP_F4(m_data.m_m4Matrix.m_Matrix.col[1]);
		const float *c2 = AP_F4(m_data.m_m4Matrix.m_Matrix.col[2]);
		const float *c3 = AP_F4(m_data.m_m4Matrix.m_Matrix.col[3]);
		float t0[4] = {c0[0], c1[0], c2[0], c0[3]};
		float t1[4] = {c0[1], c1[1], c2[1], c1[3]};
		float t2[4] = {c0[2], c1[2], c2[2], c2[3]};
		float v[4];
		for (int i = 0; i < 4; i++) {
			v[i] = (AP_F4(m_data.m_animLinearVelocity.m_Vector)[i] * 30.0f) * dt;
		}
		for (int i = 0; i < 4; i++) {
			localAnimVel[i] = t0[i] * v[0] + t1[i] * v[1] + t2[i] * v[2] + c3[i] * v[3];
		}
	} else {
		for (int i = 0; i < 4; i++) {
			localAnimVel[i] = (AP_F4(m_data.m_animLinearVelocity.m_Vector)[i] * 30.0f) * dt;
		}
	}
	MAv4 oldAttachOffset = m_data.m_animatedAttachOffset;
	float a[4];
	for (int i = 0; i < 4; i++) {
		a[i] = AP_F4(oldAttachOffset.m_Vector)[i] + localAnimVel[i];
	}
	AP_COPY4(m_data.m_animatedAttachOffset.m_Vector, a);
	float newPos[4];
	for (int i = 0; i < 4; i++) {
		float moved = AP_F4(m_data.m_m4Matrix.m_Matrix.col[0])[i] * a[0] + AP_F4(m_data.m_m4Matrix.m_Matrix.col[1])[i] * a[1] +
		              AP_F4(m_data.m_m4Matrix.m_Matrix.col[2])[i] * a[2] + AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i] * a[3];
		moved = moved + AP_F4(m_data.m_additionalVelocity.m_Vector)[i] * dt;
		newPos[i] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i] + moved;
	}
	m_data.m_prevAnimatedAttachOffset = oldAttachOffset;
	AP_COPY4(m_data.m_m4Matrix.m_Matrix.col[3], newPos);
	if (1.1920929e-07f < m_data.m_fRootDuration) {
		float duration = m_data.m_fRootDuration;
		m_data.m_fRootTimer = m_data.m_fRootTimer + dt;
		if (duration <= m_data.m_fRootTimer) {
			m_data.m_fRootTimer = duration;
		}
		if (m_data.m_fRootTimer <= m_data.m_fRootDuration) {
			float t = m_data.m_fRootTimer / m_data.m_fRootDuration;
			if (1.0f < t) {
				t = 1.0f;
			} else if (t < -1.0f) {
				t = -1.0f;
			}
			m_data.m_qPrevAnimatedRoot = m_data.m_qAnimatedRoot;
			if (m_data.m_bAnimateRootInterp == true) {
				m_data.m_qAnimatedRoot = m_data.m_qStartRoot.slerp(m_data.m_qEndRoot, t);
			} else {
				for (int i = 0; i < 4; i++) {
					float start = AP_F4(m_data.m_qStartRoot.m_Quaternion)[i];
					AP_F4(m_data.m_qAnimatedRoot.m_Quaternion)[i] = (AP_F4(m_data.m_qEndRoot.m_Quaternion)[i] * t - start * t) + start * 1.0f;
				}
			}
			MAv4 translation;
			AP_COPY4(translation.m_Vector, m_data.m_m4Matrix.m_Matrix.col[3]);
			if (m_data.m_bAnimateRootInWorld == true) {
				MAv3 v;
				AP_SET4(v.m_Vector, AP_F4(translation.m_Vector)[0], AP_F4(translation.m_Vector)[1], AP_F4(translation.m_Vector)[2], 0.0f);
				MAm4 result;
				memset(&result, 0, sizeof(result));
				result.initFromQandV3(m_data.m_qAnimatedRoot, v);
				m_data.m_m4Matrix = result;
			} else {
				MAm3 m3a = MAm3::construct(m_data.m_m4Matrix);
				MAm3 result;
				memset(&result, 0, sizeof(result));
				result = m_data.m_qAnimatedRoot;
				MAm3 m3b = result;
				m3a *= m3b;
				m_data.m_m4Matrix = MAm4::construct(m3a, translation);
			}
			if (m_data.m_fRootTimer == m_data.m_fRootDuration) {
				m_data.m_fRootTimer = 0.0f;
				m_data.m_fRootDuration = kRootDurationReset;
			}
		}
	}
	if (!((uint32)(m_data.m_embarkationState - EDriverEmbarkationState_Driving) < 2)) {
		if (AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[1] < m_data.m_onFootStateMachine.GetGroundHeight()) {
			AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[1] = m_data.m_onFootStateMachine.GetGroundHeight();
		}
	}
	if (this->IsStandingOnMissionTruck() || m_data.m_onFootStateMachine.IsExitingMissionVehicle()) {
		if (m_data.m_eRoleInLife == eCharacterRole_Player) {
			// keep the new translation, restore the rotation
			MAv4 position;
			AP_COPY4(position.m_Vector, m_data.m_m4Matrix.m_Matrix.col[3]);
			m_data.m_m4Matrix = matty;
			AP_COPY4(m_data.m_m4Matrix.m_Matrix.col[3], position.m_Vector);
		} else {
			IVehicle *v = cch_VehicleFromAttach(m_data.m_piAttachMatrix.m_pPointer);
			CAutoPtr_IHandling_int_ handling = v->GetHandling();
			m_data.m_m4Matrix = handling.m_pPointer->GetMatrix();
			const float *offset = AP_F4(m_data.m_v4AttachOffset.m_Vector);
			float pos[4];
			for (int i = 0; i < 4; i++) {
				pos[i] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[0])[i] * offset[0] + AP_F4(m_data.m_m4Matrix.m_Matrix.col[1])[i] * offset[1] +
				         AP_F4(m_data.m_m4Matrix.m_Matrix.col[2])[i] * offset[2] + AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i] * offset[3];
			}
			AP_COPY4(m_data.m_m4Matrix.m_Matrix.col[3], pos);
			for (int i = 0; i < 4; i++) {
				AP_F4(m_data.m_m4Matrix.m_Matrix.col[0])[i] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[0])[i] * -1.0f;
				AP_F4(m_data.m_m4Matrix.m_Matrix.col[2])[i] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[2])[i] * -1.0f;
			}
		}
	}
	m_data.m_m4PreviousMatrix = m_data.m_m4Matrix;
}

// 0x22cab8 CCharacter::CalculateCharacterMatrix
void CCharacter::CalculateCharacterMatrix(MAreal dt) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v4Displacement;
	// MAreal dummy;
	// MAreal s;
  float fVar1;
  float m4Matrix_z;
  float m4Matrix_w;
  MAv4 v4Displacement;
  
  fVar1 = dt * 30.0f;
  AP_F4(v4Displacement.m_Vector)[0] =
       AP_F4((this->m_data).m_animLinearVelocity.m_Vector)[0] * fVar1 +
       AP_F4((this->m_data).m_additionalVelocity.m_Vector)[0] * dt;
  AP_F4(v4Displacement.m_Vector)[1] =
       AP_F4((this->m_data).m_animLinearVelocity.m_Vector)[1] * fVar1 +
       AP_F4((this->m_data).m_additionalVelocity.m_Vector)[1] * dt;
  AP_F4(v4Displacement.m_Vector)[2] =
       AP_F4((this->m_data).m_animLinearVelocity.m_Vector)[2] * fVar1 +
       AP_F4((this->m_data).m_additionalVelocity.m_Vector)[2] * dt;
  AP_F4(v4Displacement.m_Vector)[3] =
       AP_F4((this->m_data).m_animLinearVelocity.m_Vector)[3] * fVar1 +
       AP_F4((this->m_data).m_additionalVelocity.m_Vector)[3] * dt;
  if ((this->m_data).m_eRoleInLife == eCharacterRole_Player) {
    this->PlayerToCharacterCollision(&v4Displacement);
  }
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1];
  m4Matrix_z = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2];
  m4Matrix_w = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3];
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0] =
       AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0] + AP_F4(v4Displacement.m_Vector)[0];
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1] = fVar1 + AP_F4(v4Displacement.m_Vector)[1];
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2] = m4Matrix_z + AP_F4(v4Displacement.m_Vector)[2];
  AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3] = m4Matrix_w + AP_F4(v4Displacement.m_Vector)[3];
  return;
}

// 0x22cb38 CCharacter::GetCharacterByCollision
struct CAutoPtr_ICharacter_int_ CCharacter::GetCharacterByCollision(MAv4ref position, MAreal eps) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICharacter_int_ piCollisionCharacter;
	// ECharacterRoles characterRole;
	// struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters;
	// struct CAutoPtr_ICharacter_int_ *c;
	// size_t index;
	// struct CCharacter *p;
	// struct MAv4 relativePosition;
	// MAreal x;
	// MAreal floorLenSq;
	// MAreal minDistSq;
	// unsigned int y;
	CAutoPtr_ICharacter_int_ piCollisionCharacter;
	piCollisionCharacter.m_pPointer = nullptr;
	const float maxHeightDelta = BITCAST(float, 0x3fd99999u); // just below 1.7f
	int characterRole = 0;
	do {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters =
			((CCharacterManager *)_7hamster_g_aSingletons[0x71])->GetCharacters((ECharacterRoles)characterRole);
		CAutoPtr_ICharacter_int_ *c = &vp_iCharacters.m_array[0];
		while (c != &vp_iCharacters.m_array[0] + vp_iCharacters.m_size && piCollisionCharacter.m_pPointer == nullptr) {
			ICharacter *p = c->m_pPointer;
			c++;
			if ((void *)p == (void *)this) {
				continue;
			}
			if (p->IsDead()) {
				continue;
			}
			if (p->GetEmbarkationState() != EDriverEmbarkationState_OutOfVehicle && !p->IsOnFloor()) {
				continue;
			}
			MAv4 characterPosition = p->GetPosition();
			float relativePosition[4];
			for (int i = 0; i < 4; i++) {
				relativePosition[i] = AP_F4(characterPosition.m_Vector)[i] - AP_F4(position.m_Vector)[i];
			}
			if (fabsf(relativePosition[1]) < maxHeightDelta) {
				float floorLenSq = relativePosition[0] * relativePosition[0] + relativePosition[2] * relativePosition[2];
				if (floorLenSq - 0.52f < eps) {
					piCollisionCharacter.m_pPointer = p;
				}
			}
		}
		characterRole++;
	} while (characterRole < 6 && piCollisionCharacter.m_pPointer == nullptr);
	return piCollisionCharacter;
}

// 0x22cd30 CCharacter::PlayerToCharacterCollision
void CCharacter::PlayerToCharacterCollision(struct MAv4 *displacement) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &rhs;
	// MAreal result;
	// ECharacterRoles characterRole;
	// struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters;
	// struct CAutoPtr_ICharacter_int_ *c;
	// size_t index;
	// struct CCharacter *p;
	// struct MAv4 distVec;
	// MAreal x;
	// struct MAv4 vel;
	// MAreal dummy;
	const float *d = AP_F4(displacement->m_Vector);
	if (!(1e-05f < d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3])) {
		return;
	}
	const float maxHeightDelta = BITCAST(float, 0x3fd99999u); // just below 1.7f
	for (int characterRole = 0; characterRole < 6; characterRole++) {
		fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &vp_iCharacters =
			((CCharacterManager *)_7hamster_g_aSingletons[0x71])->GetCharacters((ECharacterRoles)characterRole);
		for (CAutoPtr_ICharacter_int_ *c = &vp_iCharacters.m_array[0]; c != &vp_iCharacters.m_array[0] + vp_iCharacters.m_size; c++) {
			ICharacter *p = c->m_pPointer;
			if ((void *)p == (void *)this) {
				continue;
			}
			if (p->IsDead()) {
				continue;
			}
			if (p->GetEmbarkationState() != EDriverEmbarkationState_OutOfVehicle) {
				continue;
			}
			MAv4 otherPosition = p->GetPosition();
			float distVec[4];
			for (int i = 0; i < 4; i++) {
				distVec[i] = AP_F4(otherPosition.m_Vector)[i] - AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i];
			}
			if (!(fabsf(distVec[1]) < maxHeightDelta)) {
				continue;
			}
			distVec[1] = 0.0f;
			float distSq = distVec[0] * distVec[0] + distVec[1] * distVec[1] + distVec[2] * distVec[2] + distVec[3] * distVec[3];
			if (!(distSq < 1.0f)) {
				continue;
			}
			if (!(1e-05f < distSq)) {
				continue;
			}
			float vel[4];
			AP_COPY4(vel, displacement->m_Vector);
			vel[1] = 0.0f;
			float speed = sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2] + vel[3] * vel[3]);
			float invDist = 1.0f / sqrtf(distSq);
			float invSpeed = 1.0f / speed;
			float dir[4];
			float velDir[4];
			for (int i = 0; i < 4; i++) {
				dir[i] = distVec[i] * invDist;
				velDir[i] = vel[i] * invSpeed;
			}
			float cosAngle = dir[0] * velDir[0] + dir[1] * velDir[1] + dir[2] * velDir[2] + dir[3] * velDir[3];
			if (!(0.0f < cosAngle)) {
				continue;
			}
			float result[4];
			for (int i = 0; i < 4; i++) {
				result[i] = vel[i] - (dir[i] * cosAngle) * speed;
			}
			AP_F4(displacement->m_Vector)[2] = result[2];
			AP_F4(displacement->m_Vector)[0] = result[0];
		}
	}
}

// 0x22d010 CCharacter::PlayerToPhysicsCollisions
void CCharacter::PlayerToPhysicsCollisions() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bIsOnFloor;
	// struct SCharacterCollisionResult characterWorldCollisionResult;
	// struct SCharacterCollisionParams params;
	// int MaxCollisionIterations;
	// int i;
	// struct MAv4 character_position;
	// PHobject *pExclude;
	// bool characterGroundCollided;
	// bool bResolved;
	// int nCollisionIterations;
	// struct MAv4 characterVelocity;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAv4 result;
	// MAreal dummy;
	// struct MAv4 characterCollisionPosition;
	// MAreal x;
	// struct MAv3 dummy;
	// struct MAv3 resultVel;
	// MAreal fCharSpeed;
	// MAreal nY;
	OnFootStateMachine *onFoot = &m_data.m_onFootStateMachine;
	if (onFoot->IsExitingMissionVehicle()) {
		return;
	}
	if (onFoot->IsSliding()) {
		return;
	}
	bool bEnteringVehicle = false;
	if (m_data.m_embarkationState == EDriverEmbarkationState_AttemptingToGetIn) {
		bEnteringVehicle = this->GetEnteringVehicle().m_pPointer != nullptr;
	}
	bool bCollide;
	if (m_data.m_embarkationState == EDriverEmbarkationState_OutOfVehicle || bEnteringVehicle) {
		bCollide = true;
	} else {
		bCollide = this->GetEnteringVehicle().m_pPointer != nullptr && this->IsOnFloor();
	}
	bool bIsOnFloor = false;
	if (bCollide) {
		bIsOnFloor = !onFoot->IsBailing();
	}
	int MaxCollisionIterations = bIsOnFloor ? 2 : 5;
	SCharacterCollisionResult characterWorldCollisionResult;
	memset(&characterWorldCollisionResult, 0, sizeof(characterWorldCollisionResult)); // PS2: stack garbage
	SCharacterCollisionParams params;
	memset(&params, 0, sizeof(params)); // PS2: stack garbage in the lanes never written
	params.m_collision_params.m_object_types = ePHOTAll;
	params.m_collision_params.m_collision_quality = eCheapCollision;
	params.m_collision_params.m_exclude = nullptr;
	params.m_collision_params.m_iMaxResults = 0;

	if (bIsOnFloor) {
		for (int i = 0; i < MaxCollisionIterations;) {
			AP_SET4(characterWorldCollisionResult.m_resultantVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			MAv4 character_position;
			AP_COPY4(character_position.m_Vector, m_data.m_m4Matrix.m_Matrix.col[3]);
			PHobject *pExclude = nullptr;
			if (this->GetEnteringVehicle().m_pPointer != nullptr) {
				CAutoPtr_IHandling_int_ handling = this->GetEnteringVehicle().m_pPointer->GetHandling();
				pExclude = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject(); // vtable[60]
			}
			const float *cp = AP_F4(character_position.m_Vector);
			params.m_collision_type = ccmOBJECT_AND_LINE_COLLISION;
			AP_F4(params.m_collision_params.m_position.m_Vector)[0] = cp[0];
			params.m_ballistic_collision = false;
			params.m_fBallistic_collision_elasticity = kPlayerBallisticElasticity;
			params.m_collision_params.m_collision_quality = eExpensiveCollision;
			params.m_collision_params.m_object_types = ePHOTAll;
			AP_F4(params.m_collision_params.m_position.m_Vector)[1] = cp[1] + 1.05f;
			AP_F4(params.m_collision_params.m_position.m_Vector)[2] = cp[2];
			// vadd vf0+ (asm 0x22d264)
			AP_SET4(params.m_collision_params.m_in.point.m_Vector, vu0_add(0.0f, cp[0]), vu0_add(0.0f, cp[1]), vu0_add(0.0f, cp[2]), 0.0f);
			params.m_collision_params.m_in.exclude = pExclude;
			params.m_collision_params.m_height = 1.3f;
			params.m_collision_params.m_exclude = pExclude;
			params.m_collision_params.m_radius = 0.4f;
			params.m_collision_params.m_in.length = 100.0f;
			AP_F4(params.m_collision_params.m_in.point.m_Vector)[1] = AP_F4(params.m_collision_params.m_in.point.m_Vector)[1] + 0.3f;
			AP_SET3(params.m_collision_params.m_in.direction.m_Vector, 0.0f, -1.0f, 0.0f);
			params.m_collision_params.m_in.lineCheck = bEnteringVehicle ? 0x20 : 0x1ff;
			AP_SET4(params.m_position.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(params.m_velocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			bool bWasFlying = onFoot->IsFlying();
			if (!this->DoCollisions(params, characterWorldCollisionResult.m_result, i == 0) /* vtable[76] */) {
				return;
			}
			if (m_data.m_standingOnVehicle) {
				return;
			}
			bool bLanded = false;
			if (bWasFlying) {
				bLanded = !onFoot->IsFlying();
			}
			i++;
			if (bLanded) {
				return;
			}
		}
		AP_COPY4(m_data.m_m4Matrix.m_Matrix.col[3], m_data.m_m4PreviousMatrix.m_Matrix.col[3]);
		if (onFoot->GetFullBodyMode() == eOnFootFullBodyMode_VerticalFallWaitLandMode) {
			AP_F4(m_data.m_additionalVelocity.m_Vector)[0] = 0.0f;
			AP_F4(m_data.m_additionalVelocity.m_Vector)[2] = 0.0f;
		}
		if (!this->InsideVehicle(characterWorldCollisionResult.m_result.m_wcResult->collisionObject, nullptr, 0.0f, false)) {
			return;
		}
		if (!this->ExactlyOneObjectOnly(&characterWorldCollisionResult.m_result)) {
			return;
		}
		AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[1] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[1] + 0.3f;
		return;
	}

	// ballistic
	if (!this->IsBallistic()) {
		return;
	}
	if (!onFoot->IsBailing() && !onFoot->IsTumbling() && !onFoot->IsFalling() && !onFoot->IsHitByCar()) {
		return;
	}
	AP_SET4(characterWorldCollisionResult.m_resultantVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	bool bResolved = false;
	float prevPos[4];
	AP_COPY4(prevPos, m_data.m_m4PreviousMatrix.m_Matrix.col[3]);
	PHobject *pExclude = nullptr;
	if (this->GetEnteringVehicle().m_pPointer != nullptr) {
		CAutoPtr_IHandling_int_ handling = this->GetEnteringVehicle().m_pPointer->GetHandling();
		pExclude = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject(); // vtable[60]
	}
	(void)onFoot->IsBailing(); // result unused
	bool characterGroundCollided = false;
	int nCollisionIterations = MaxCollisionIterations;
	params.m_collision_type = ccmOBJECT_AND_LINE_COLLISION;
	params.m_ballistic_collision = true;
	(void)onFoot->IsTumbling(); // result unused
	const float *cur = AP_F4(m_data.m_m4Matrix.m_Matrix.col[3]);
	float characterVelocity[4];
	for (int k = 0; k < 4; k++) {
		characterVelocity[k] = cur[k] - prevPos[k];
	}
	float d2 = cch_dot4(characterVelocity, characterVelocity);
	params.m_collision_params.m_collision_quality = eExpensiveCollision;
	params.m_collision_params.m_object_types = ePHOTAll;
	params.m_collision_params.m_height = BITCAST(float, 0x3f799999u);
	params.m_collision_params.m_in.length = BITCAST(float, 0x3f828f5cu);
	AP_SET4(params.m_collision_params.m_in.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
	params.m_collision_params.m_exclude = pExclude;
	params.m_collision_params.m_in.lineCheck = 0x1ff;
	params.m_fBallistic_collision_elasticity = 0.0f;
	params.m_collision_params.m_in.exclude = pExclude;
	params.m_collision_params.m_radius = 0.4f;
	if (BITCAST(float, 0x2edbe6feu) < d2) {
		float r = fmodf(sqrtf(d2), 0.4f);
		nCollisionIterations = (int)(r + 0.5f); // cvt.w.s truncates
		if (nCollisionIterations < MaxCollisionIterations) {
			nCollisionIterations = MaxCollisionIterations;
		}
	}
	float inv = 1.0f / (float)nCollisionIterations;
	float step[4];
	for (int k = 0; k < 4; k++) {
		step[k] = characterVelocity[k] * inv;
	}
	for (int i = 0; i < nCollisionIterations;) {
		float fi = (float)i;
		characterWorldCollisionResult.m_result.m_collision_result = 0;
		characterWorldCollisionResult.m_result.m_out.result = 0;
		characterWorldCollisionResult.m_result.m_iValidResults = 0;
		characterWorldCollisionResult.m_result.m_wcResult = nullptr;
		float ccp[4];
		for (int k = 0; k < 4; k++) {
			ccp[k] = prevPos[k] + step[k] * fi;
		}
		AP_F4(params.m_collision_params.m_position.m_Vector)[0] = ccp[0];
		AP_F4(params.m_collision_params.m_position.m_Vector)[1] = ccp[1] + 1.05f;
		AP_F4(params.m_collision_params.m_position.m_Vector)[2] = ccp[2];
		// vadd vf0+ (asm 0x22d668 ccp, 0x22d628 step)
		AP_SET4(params.m_position.m_Vector, vu0_add(0.0f, ccp[0]), vu0_add(0.0f, ccp[1]), vu0_add(0.0f, ccp[2]), 0.0f);
		AP_SET4(params.m_velocity.m_Vector, vu0_add(0.0f, step[0]), vu0_add(0.0f, step[1]), vu0_add(0.0f, step[2]), 0.0f);
		AP_SET4(params.m_collision_params.m_in.point.m_Vector, vu0_add(0.0f, ccp[0]), vu0_add(0.0f, ccp[1]), vu0_add(0.0f, ccp[2]), 0.0f);
		characterGroundCollided = this->DoCollisions(params, characterWorldCollisionResult, i == 0); // vtable[77]
		if (!bResolved) {
			if (params.m_collision_type == ccmOBJECT_COLLISION_ONLY) {
				bResolved = characterWorldCollisionResult.m_result.m_collision_result == 2;
			} else if (characterGroundCollided) {
				bool b = false;
				if (characterWorldCollisionResult.m_result.m_collision_result == 2 &&
					0.1f < fabsf(AP_F4(characterWorldCollisionResult.m_result.m_out.normal.m_Vector)[1])) {
					b = true;
				}
				bResolved = b;
			}
		}
		i++;
		if (!(i < nCollisionIterations)) {
			break;
		}
		if (characterGroundCollided) {
			break;
		}
	}
	if (!onFoot->IsTumbling() && !onFoot->IsBailing()) {
		return;
	}
	if (!characterGroundCollided) {
		return;
	}
	const float *rp = AP_F4(characterWorldCollisionResult.m_resultantPosition.m_Vector);
	const float *av = AP_F4(m_data.m_additionalVelocity.m_Vector);
	const float *alv = AP_F4(m_data.m_animLinearVelocity.m_Vector);
	float charVel[4];
	for (int k = 0; k < 4; k++) {
		charVel[k] = alv[k] + av[k] * BITCAST(float, 0x3d088889u);
	}
	AP_SET4(m_data.m_m4Matrix.m_Matrix.col[3], rp[0], rp[1], rp[2], 1.0f);
	const float *rv = AP_F4(characterWorldCollisionResult.m_resultantVelocity.m_Vector);
	if (!bResolved) {
		if (this->GetEnteringVehicle().m_pPointer != nullptr) {
			bool bBailing = onFoot->IsBailing();
			if (this->RunningStateMachine() == eStateMachine_OnFoot) {
				if (this->GetEnteringVehicle().m_pPointer != nullptr &&
					m_data.m_embarkationState == EDriverEmbarkationState_GettingOut) {
					onFoot->ExitVehicleDetach(bBailing, EDetails_OutOfVehicle_FinishedGettingOut);
				}
			}
		}
		float resultVel[4] = {rv[0], rv[1], rv[2], 0.0f};
		float dv = (charVel[0] * resultVel[0] + charVel[1] * resultVel[1]) + charVel[2] * resultVel[2];
		if (!(dv < 1e-05f)) {
			return;
		}
		float rv2 = (rv[0] * rv[0] + rv[1] * rv[1]) + rv[2] * rv[2];
		if (rv2 < BITCAST(float, 0x2edbe6feu)) {
			return;
		}
		AP_SET4(m_data.m_animLinearVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		if (characterWorldCollisionResult.m_result.m_iValidResults <= 0) {
			AP_COPY4(m_data.m_additionalVelocity.m_Vector, resultVel);
			return;
		}
		if (!(fabsf(rv[1]) < 0.1f)) {
			return;
		}
		float cv[4] = {charVel[0], charVel[1], charVel[2], 0.0f};
		float fCharSpeed = sqrtf(cch_dot4(cv, cv)) * 30.0f;
		if (!(1e-05f < fCharSpeed)) {
			AP_COPY4(m_data.m_additionalVelocity.m_Vector, resultVel);
			return;
		}
		float m = sqrtf((rv[0] * rv[0] + rv[1] * rv[1]) + rv[2] * rv[2]);
		if (!(m < fCharSpeed)) {
			AP_COPY4(m_data.m_additionalVelocity.m_Vector, resultVel);
			return;
		}
		float x = fCharSpeed / m;
		AP_SET4(m_data.m_additionalVelocity.m_Vector, rv[0] * x, rv[1] * x, rv[2] * x, 0.0f);
		return;
	}
	if (onFoot->IsBailing()) {
		if (this->GetEnteringVehicle().m_pPointer != nullptr) {
			bool bBailing = onFoot->IsBailing();
			if (this->RunningStateMachine() == eStateMachine_OnFoot) {
				if (this->GetEnteringVehicle().m_pPointer != nullptr &&
					m_data.m_embarkationState == EDriverEmbarkationState_GettingOut) {
					onFoot->ExitVehicleDetach(bBailing, EDetails_OutOfVehicle_FinishedGettingOut);
				}
			}
		}
		AP_SET4(m_data.m_additionalVelocity.m_Vector, rv[0], rv[1], rv[2], 0.0f);
		AP_SET4(m_data.m_animLinearVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		m_data.m_animLinearRotationY = 0.0f;
		return;
	}
	if (!onFoot->IsTumbling()) {
		return;
	}
	if (characterWorldCollisionResult.m_result.m_iValidResults == 1) {
		float nY = AP_F4(characterWorldCollisionResult.m_result.m_out.normal.m_Vector)[1];
		if (!(0.1f < fabsf(1.0f - nY))) {
			return;
		}
	}
	float rv2 = (rv[0] * rv[0] + rv[1] * rv[1]) + rv[2] * rv[2];
	if (rv2 < BITCAST(float, 0x2edbe6feu)) {
		return;
	}
	AP_SET4(m_data.m_additionalVelocity.m_Vector, rv[0], rv[1], rv[2], 0.0f);
	AP_SET4(m_data.m_animLinearVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
}

// 0x22db70 CCharacter::PlebsToPhysicsCollisions
void CCharacter::PlebsToPhysicsCollisions() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterCollisionResult characterWorldCollisionResult;
	// struct SCharacterCollisionParams params;
	// int i;
	// struct MAv4 character_position;
	// PHobject *pExclude;
	if (m_data.m_onFootStateMachine.IsExitingMissionVehicle()) {
		return;
	}
	bool bCollide = false;
	if (m_data.m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
		bCollide = true;
	} else if (this->GetEnteringVehicle().m_pPointer != nullptr && this->IsOnFloor()) {
		bCollide = true;
	}
	if (!bCollide && !this->IsBallistic()) {
		return;
	}
	SCharacterCollisionResult characterWorldCollisionResult;
	memset(&characterWorldCollisionResult, 0, sizeof(characterWorldCollisionResult));
	SCharacterCollisionParams params;
	memset(&params, 0, sizeof(params));
	params.m_collision_params.m_object_types = ePHOTAll;
	params.m_collision_params.m_collision_quality = eCheapCollision;
	params.m_collision_params.m_exclude = nullptr;
	params.m_collision_params.m_iMaxResults = 0;
	for (int i = 0;;) {
		MAv4 character_position;
		AP_COPY4(character_position.m_Vector, m_data.m_m4Matrix.m_Matrix.col[3]);
		PHobject *pExclude = nullptr;
		bool useEnteringVehicle;
		if (this->IsBallistic()) {
			useEnteringVehicle = m_data.m_onFootStateMachine.IsTumbling();
		} else {
			useEnteringVehicle = true;
		}
		if (useEnteringVehicle && this->GetEnteringVehicle().m_pPointer != nullptr) {
			CAutoPtr_IHandling_int_ handling = this->GetEnteringVehicle().m_pPointer->GetHandling();
			pExclude = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject(); // vtable[60]
		}
		const float *cp = AP_F4(character_position.m_Vector);
		params.m_collision_params.m_object_types = ePHOTAll;
		params.m_collision_params.m_in.exclude = pExclude;
		params.m_collision_type = ccmOBJECT_AND_LINE_COLLISION;
		AP_F4(params.m_collision_params.m_position.m_Vector)[0] = cp[0];
		params.m_ballistic_collision = false;
		params.m_fBallistic_collision_elasticity = kPlebBallisticElasticity;
		params.m_collision_params.m_collision_quality = eCheapCollision;
		AP_F4(params.m_collision_params.m_position.m_Vector)[1] = cp[1] + 1.05f;
		// vadd vf0+ (asm 0x22dd7c)
		AP_SET4(params.m_collision_params.m_in.point.m_Vector, vu0_add(0.0f, cp[0]), vu0_add(0.0f, cp[1]), vu0_add(0.0f, cp[2]), 0.0f);
		AP_F4(params.m_collision_params.m_position.m_Vector)[2] = cp[2];
		params.m_collision_params.m_height = 1.3f;
		params.m_collision_params.m_radius = 0.4f;
		AP_F4(params.m_collision_params.m_in.point.m_Vector)[1] = AP_F4(params.m_collision_params.m_in.point.m_Vector)[1] + 0.3f;
		params.m_collision_params.m_in.length = 0.6f;
		AP_SET3(params.m_collision_params.m_in.direction.m_Vector, 0.0f, -1.0f, 0.0f);
		params.m_collision_params.m_in.lineCheck = 0x1ff;
		bool bWasFlying = m_data.m_onFootStateMachine.IsFlying();
		if (!this->DoCollisions(params, characterWorldCollisionResult.m_result, i == 0) /* vtable[76]: the PHCharacterWorldCollisionResult overload (ICharacter order) */) {
			return;
		}
		if (m_data.m_standingOnVehicle) {
			return;
		}
		bool bLanded = false;
		if (bWasFlying) {
			bLanded = !m_data.m_onFootStateMachine.IsFlying();
		}
		i++;
		if (bLanded) {
			return;
		}
		if (i >= 2) {
			break;
		}
	}
	AP_COPY4(m_data.m_m4Matrix.m_Matrix.col[3], m_data.m_m4PreviousMatrix.m_Matrix.col[3]);
	if (this->InsideVehicle(characterWorldCollisionResult.m_result.m_wcResult->collisionObject, nullptr, 0.0f, false)) {
		AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[1] = AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[1] + 0.3f;
	}
}

// 0x22dee8 CCharacter::InsideVehicle
bool CCharacter::InsideVehicle(PHobject *obj, struct MAv4 *pPos, MAreal eps, bool bSideOnly) {
	// locals in the PS2 build (incl. inlined callees):
	// MAint ud;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct MAm4 worldToVehicleLocal;
	// struct MAv4 characterInVehicleSpace;
	// float cx;
	// float cz;
	// struct MAv3 bounds;
	// struct MAv4 characterPelvisInVehicleSpace;
	// MAreal dummy;
	// MAreal fEpsilon;
	// uint128_t t1;
	// uint128_t t2;
	if (obj == nullptr) {
		return false;
	}
	IPostCollisionCallbackHandle *ud = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)obj);
	if (ud == nullptr) {
		return false;
	}
	CAutoPtr_IVehicle_int_ piVehicle = ud->postCollisionCallbackHandleVehicleAutoPtr(); // vtable[4]
	if (piVehicle.m_pPointer == nullptr) {
		return false;
	}
	MAm4 vehicleMatrix = piVehicle.m_pPointer->GetMatrix();
	MAm4 worldToVehicleLocal;
	memset(&worldToVehicleLocal, 0, sizeof(worldToVehicleLocal));
	worldToVehicleLocal.invertRotateTranslate(vehicleMatrix);
	auto transform = [&worldToVehicleLocal](const float *v, float *out) {
		for (int i = 0; i < 4; i++) {
			out[i] = AP_F4(worldToVehicleLocal.m_Matrix.col[0])[i] * v[0] + AP_F4(worldToVehicleLocal.m_Matrix.col[1])[i] * v[1] +
			         AP_F4(worldToVehicleLocal.m_Matrix.col[2])[i] * v[2] + AP_F4(worldToVehicleLocal.m_Matrix.col[3])[i] * v[3];
		}
	};
	const float *position = (pPos != nullptr) ? AP_F4(pPos->m_Vector) : AP_F4(m_data.m_m4Matrix.m_Matrix.col[3]);
	float characterInVehicleSpace[4];
	transform(position, characterInVehicleSpace);
	float cx = characterInVehicleSpace[0];
	float cz = characterInVehicleSpace[2];
	MAv3 vehicleSize = piVehicle.m_pPointer->GetVehicleSize(); // vtable[61]
	float bx = AP_F4(vehicleSize.m_Vector)[0] * 0.5f;
	float bz = AP_F4(vehicleSize.m_Vector)[2] * 0.5f;
	const float fEpsilonMin = 1e-05f;
	if (eps <= 0.0f) {
		if (-bx < cx && cx < bx && -bz < cz && cz < bz) {
			return true;
		}
	} else {
		float fEpsilon = (eps < fEpsilonMin) ? fEpsilonMin : eps; // max.s
		if (bSideOnly) {
			if (-bx < cx + fEpsilon && cx - fEpsilon < bx) {
				return true;
			}
		} else {
			if (-bx < cx + fEpsilon && cx - fEpsilon < bx && -bz < cz + fEpsilon && -bz < cz - fEpsilon) {
				return true;
			}
		}
	}
	// Second test: the pelvis, 0.65 up the character's own up axis.
	float pelvis[4];
	for (int i = 0; i < 4; i++) {
		pelvis[i] = ((AP_F4(m_data.m_m4Matrix.m_Matrix.col[0])[i] * 0.0f + AP_F4(m_data.m_m4Matrix.m_Matrix.col[1])[i] * 0.65f) +
		             AP_F4(m_data.m_m4Matrix.m_Matrix.col[2])[i] * 0.0f) + AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[i] * 0.0f;
	}
	const float *position2 = (pPos != nullptr) ? AP_F4(pPos->m_Vector) : AP_F4(m_data.m_m4Matrix.m_Matrix.col[3]);
	for (int i = 0; i < 4; i++) {
		pelvis[i] = pelvis[i] + position2[i];
	}
	float characterPelvisInVehicleSpace[4];
	transform(pelvis, characterPelvisInVehicleSpace);
	cx = characterPelvisInVehicleSpace[0];
	cz = characterPelvisInVehicleSpace[2];
	if (eps <= 0.0f) {
		return -bx < cx && cx < bx && -bz < cz && cz < bz;
	}
	float fEpsilon = (eps < fEpsilonMin) ? fEpsilonMin : eps; // max.s
	if (bSideOnly) {
		return -bx < cx + fEpsilon && cx - fEpsilon < bx;
	}
	return -bx < cx + fEpsilon && cx - fEpsilon < bx && -bz < cz + fEpsilon && -bz < cz - fEpsilon;
}

// 0x22e2b8 CCharacter::GetCharacterAtDoor
struct CAutoPtr_ICharacter_int_ CCharacter::GetCharacterAtDoor(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor door) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICharacter_int_ piCharacter;
  CAutoPtr_ICharacter_int_ piCharacter;
  EVehicleDoor EVar2;
  
  piCharacter.m_pPointer = (ICharacter *)0x0;
  if ((piVehicle.m_pPointer != (IVehicle *)0x0) && (piCharacter.m_pPointer = (ICharacter *)0x0, EVehicleDoor_None < door)) {
    if (door == EVehicleDoor_FrontLeft) {
      piCharacter = ((piVehicle.m_pPointer))->GetDriver();
    }
    else {
      piCharacter = ((piVehicle.m_pPointer))->GetPassenger(door);
    }
    if ((piCharacter.m_pPointer != (ICharacter *)0x0) && (EVar2 = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::FindEnterExitCharacterInVehicle(piVehicle, piCharacter), EVehicleDoor_None < EVar2)) {
      piCharacter.m_pPointer = (ICharacter *)0x0;
    }
  }
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piCharacter.m_pPointer)};
}

// 0x22e358 CCharacter::RemoveCharacterFromVehicle
void CCharacter::RemoveCharacterFromVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
	// struct CAutoPtr_ICharacter_int_ pPassengers[6];
	// struct CAutoPtr_ICharacter_int_ *pPassengerPtr;
	// struct CAutoPtr_ICharacter_int_ &r;
  bool bVar1;
  void *pvVar2;
  CAutoPtr_IVehicle_int_ CVar3;
  CAutoPtr_ICharacter_int_ CVar4;
  int iVar5;
  uint uVar6;
  CAutoPtr_ICharacter_int_ *pCVar7;
  CAutoPtr_ICharacter_int_ *pCVar8;
  CAutoPtr_ICharacter_int_ pPassengers [6];
  
  pCVar8 = pPassengers;
  pCVar7 = pPassengers;
  CVar3 = (this)->GetEnteringVehicle();
  pvVar2 = _7hamster_g_aSingletons[0x71];
  if (CVar3.m_pPointer != (IVehicle *)0x0) {
    CVar3 = (this)->GetEnteringVehicle();
    ((CCharacterManager *)(pvVar2))->CCharacterManager::RemoveEnterExitCharacterFromVehicle(CVar3, CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)});
  }
  CVar3 = (this)->GetVehicle();
  pvVar2 = _7hamster_g_aSingletons[0x73];
  if (CVar3.m_pPointer != (IVehicle *)0x0) {
    CVar3 = (this)->GetVehicle();
    ((CCharacterTargetManager *)(pvVar2))->CCharacterTargetManager::CharacterHasLeftVehicle(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)}, CVar3);
    CVar3 = (this)->GetVehicle();
    CVar4 = ((CVar3.m_pPointer))->GetDriver();
    if ((CCharacter *)CVar4.m_pPointer == this) {
      CVar3 = (this)->GetVehicle();
      ((CVar3.m_pPointer))->SetDriver(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(0x0)}, false);
    }
    else {
      iVar5 = 4;
      do {
        bVar1 = iVar5 != -1;
        iVar5 = iVar5 + -1;
      } while (bVar1);
      CVar3 = (this)->GetVehicle();
      uVar6 = ((CVar3.m_pPointer))->GetPassengers(pPassengers, 6);
      if (pPassengers < pPassengers + uVar6) {
        do {
          if (*(CCharacter **)pCVar7 == this) {
            CVar3 = (this)->GetVehicle();
            ((CVar3.m_pPointer))->RemovePassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)});
          }
          pCVar8 = pCVar8 + 1;
          pCVar7 = pCVar7 + 1;
        } while (pCVar8 < pPassengers + uVar6);
      }
    }
  }
  return;
}

// 0x22e538 CCharacter::CopyWeapon
void CCharacter::CopyWeapon(struct CAutoPtr_IWeapon_int_ weapon) {
  bool infiniteClips;
  WeaponData *weaponDataPtr;
  uint32 uVar1;
  int32 fireCounter;
  CWeapon *this_00;
  
  if (weapon.m_pPointer == nullptr) {
    this->InvalidateWeapon();
  }
  else {
    this_00 = &(this->m_data).m_realWeapon;
    weaponDataPtr =
         ((weapon.m_pPointer))->GetWeaponData();
    uVar1 = ((weapon.m_pPointer))->totalAmmo();
    infiniteClips =
         ((weapon.m_pPointer))->HasInfinteAmmo();
    fireCounter = ((weapon.m_pPointer))->fireCounter();
    this_00->CWeapon::Initialise(weaponDataPtr, uVar1, infiniteClips, fireCounter);
    uVar1 = ((weapon.m_pPointer))->GetAmmo();
    this_00->CWeapon::SetAmmo(uVar1);
  }
  return;
}

// 0x22e628 Pint
void Pint(char *s, ...) {
	// Debug print helper: formats the varargs into a local 0x800-byte buffer and discards it.
	char buffer[0x800];
	buffer[0] = '\0';
	va_list args;
	va_start(args, s);
	vsprintf(buffer, s, args);
	va_end(args);
}

// 0x22e680 CCharacter::GetShootPositionInterp
struct MAv4 CCharacter::GetShootPositionInterp() {
	float tsf = 1.0f;
	float last[3];
	float offset[3];
	for (int lane = 0; lane < 3; lane++) {
		last[lane] = AP_F4(m_data.m_v4ShootPositionOffsetLast_Smoothed.m_Vector)[lane];
	}
	float sf = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
	if (!(sf < 1.0f)) {
		sf = 1.0f;
	}
	if (!(0.0f < sf)) {
		sf = 0.0f;
	}
	for (int lane = 0; lane < 3; lane++) {
		offset[lane] = (last[lane] * 1.0f - last[lane] * sf) + AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[lane] * sf;
	}
	MAm4 interp;
	if (this->IsStandingOnMissionTruck()) {
		interp = this->GetAttachedMatrix(tsf);
	} else {
		CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
		if (vehicle.m_pPointer == nullptr) {
			CAutoPtr_IVehicle_int_ enteringVehicle = this->GetEnteringVehicle();
			bool onFoot = enteringVehicle.m_pPointer == nullptr ||
			              m_data.m_embarkationState == EDriverEmbarkationState_AttemptingToGetIn ||
			              m_data.m_embarkationState == EDriverEmbarkationState_OutOfVehicle;
			if (onFoot) {
				MAq prev = MAq::construct(m_data.m_m4PreviousMatrix);
				MAq curr = MAq::construct(m_data.m_m4Matrix);
				MAq q = prev.slerp(curr, sf);
				MAv4 v;
				for (int lane = 0; lane < 3; lane++) {
					AP_F4(v.m_Vector)[lane] = 0.0f + (AP_F4(m_data.m_m4PreviousMatrix.m_Matrix.col[3])[lane] * 1.0f - AP_F4(m_data.m_m4PreviousMatrix.m_Matrix.col[3])[lane] * sf) +
					                          AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[lane] * sf;
				}
				AP_F4(v.m_Vector)[3] = 0.0f;
				MAm4 result;
				result.initFromQandV3(q, *(MAv3 *)&v);
				MAv4 shootPosition;
				for (int lane = 0; lane < 4; lane++) {
					AP_F4(shootPosition.m_Vector)[lane] =
						AP_F4(result.m_Matrix.col[0])[lane] * offset[0] + AP_F4(result.m_Matrix.col[1])[lane] * offset[1] +
						AP_F4(result.m_Matrix.col[2])[lane] * offset[2] + AP_F4(result.m_Matrix.col[3])[lane] * 1.0f;
				}
				return shootPosition;
			}
			interp = this->GetAnimatedAttachedMatrix(sf, 1.0f);
		} else if (this->IsDriving()) {
			interp = this->GetAttachedMatrix(tsf);
		} else {
			interp = this->GetAnimatedAttachedMatrix(sf, tsf);
		}
	}
	MAv4 shootPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(shootPosition.m_Vector)[lane] =
			AP_F4(interp.m_Matrix.col[0])[lane] * offset[0] + AP_F4(interp.m_Matrix.col[1])[lane] * offset[1] +
			AP_F4(interp.m_Matrix.col[2])[lane] * offset[2] + AP_F4(interp.m_Matrix.col[3])[lane] * 1.0f;
	}
	return shootPosition;
}

// 0x22e918 CCharacter::GetTargettablePositionInterp
struct MAv4 CCharacter::GetTargettablePositionInterp() {
	float tsf = 1.0f;
	float last[3];
	float offset[3];
	for (int lane = 0; lane < 3; lane++) {
		last[lane] = AP_F4(m_data.m_v4TargettablePositionOffsetLast_Smoothed.m_Vector)[lane];
	}
	float sf = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
	if (!(sf < 1.0f)) {
		sf = 1.0f;
	}
	if (!(0.0f < sf)) {
		sf = 0.0f;
	}
	for (int lane = 0; lane < 3; lane++) {
		offset[lane] = (last[lane] * 1.0f - last[lane] * sf) + AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[lane] * sf;
	}
	MAm4 matrix;
	if (this->GetAttached().m_pPointer == nullptr) {
		matrix = LinearInterpolate(m_data.m_m4PreviousMatrix, m_data.m_m4Matrix, sf, 1, 2);
	} else if (!this->IsDriving()) {
		matrix = this->GetAnimatedAttachedMatrix(tsf, tsf);
	} else {
		matrix = this->GetAttachedMatrix(tsf);
	}
	MAv4 targetPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(targetPosition.m_Vector)[lane] =
			AP_F4(matrix.m_Matrix.col[0])[lane] * offset[0] + AP_F4(matrix.m_Matrix.col[1])[lane] * offset[1] +
			AP_F4(matrix.m_Matrix.col[2])[lane] * offset[2] + AP_F4(matrix.m_Matrix.col[3])[lane] * 1.0f;
	}
	return targetPosition;
}

// 0x22ea60 CCharacter::GetHeadingInterp
MAreal CCharacter::GetHeadingInterp() {
	if (m_data.m_vehicle.m_pPointer != nullptr) {
		return m_data.m_vehicle.m_pPointer->GetHeading();
	}
	float stepFraction = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
	if (!(stepFraction < 1.0f)) {
		stepFraction = 1.0f;
	}
	MAm4 *from = &m_data.m_m4PreviousMatrix;
	MAm4 *to = &m_data.m_m4Matrix;
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
		CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour = player->GetDriverBehaviour();
		if (driverBehaviour.m_pPointer->IsFreeAiming()) {
			from = &_10CCharacter_Static_matPlayerPrevious;
			to = &_10CCharacter_Static_matPlayerCurrent;
		}
	}
	if (!(0.0f < stepFraction)) {
		stepFraction = 0.0f;
	}
	MAm4 matrix = LinearInterpolate(*from, *to, stepFraction, 1, 2);
	return maATan2(AP_F4(matrix.m_Matrix.col[2])[0], AP_F4(matrix.m_Matrix.col[2])[2]);
}

// 0x22eba8 CCharacter::GetLineOfSightInterp
struct MAv4 CCharacter::GetLineOfSightInterp() {
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
		CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour = player->GetDriverBehaviour();
		if (driverBehaviour.m_pPointer->IsFreeAiming()) {
			float sf = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
			const float *current = AP_F4(_10CCharacter_Static_vecPlayerLOSCurrent.m_Vector);
			const float *previous = AP_F4(_10CCharacter_Static_vecPlayerLOSPrevious.m_Vector);
			if (0.0f <= current[0] * previous[0] + current[1] * previous[1] + current[2] * previous[2]) {
				MAv4 lineOfSight;
				for (int lane = 0; lane < 4; lane++) {
					AP_F4(lineOfSight.m_Vector)[lane] = (previous[lane] * 1.0f - previous[lane] * sf) + current[lane] * sf;
				}
				return lineOfSight;
			}
			return _10CCharacter_Static_vecPlayerLOSCurrent;
		}
	}
	return m_data.m_cLineOfSight.GetLineOfSightInterp();
}

// 0x22ef40 CharacterData::DoorToVehicleAnimationPosition
eCharPositionType CharacterData::DoorToVehicleAnimationPosition(EVehicleDoor door) {
	// locals in the PS2 build (incl. inlined callees):
	// eCharPositionType type;
  eCharPositionType eVar1;
  
  eVar1 = eCharPositionType_GenericPosition;
  switch(door) {
  case EVehicleDoor_FrontLeft:
    eVar1 = eCharPositionType_Driver;
    break;
  case EVehicleDoor_FrontRight:
    eVar1 = eCharPositionType_FrontRight;
    break;
  case EVehicleDoor_MiddleLeft:
    eVar1 = eCharPositionType_RearLeft;
    break;
  case EVehicleDoor_MiddleRight:
    eVar1 = eCharPositionType_RearRight;
    break;
  case EVehicleDoor_BackLeft:
    eVar1 = eCharPositionType_BackLeft;
    break;
  case EVehicleDoor_BackRight:
    eVar1 = eCharPositionType_BackRight;
  }
  return eVar1;
}

// 0x22efa0 CharacterData::VehicleAnimationPositionToDoor
EVehicleDoor CharacterData::VehicleAnimationPositionToDoor(eCharPositionType type) {
	// locals in the PS2 build (incl. inlined callees):
	// EVehicleDoor door;
  EVehicleDoor EVar1;
  
  EVar1 = EVehicleDoor_None;
  switch(type) {
  case eCharPositionType_Driver:
    EVar1 = EVehicleDoor_FrontLeft;
    break;
  case eCharPositionType_FrontRight:
    EVar1 = EVehicleDoor_FrontRight;
    break;
  case eCharPositionType_RearLeft:
    EVar1 = EVehicleDoor_MiddleLeft;
    break;
  case eCharPositionType_RearRight:
    EVar1 = EVehicleDoor_MiddleRight;
    break;
  case eCharPositionType_BackLeft:
    EVar1 = EVehicleDoor_BackLeft;
    break;
  case eCharPositionType_BackRight:
    EVar1 = EVehicleDoor_BackRight;
  }
  return EVar1;
}

// 0x22f000 CCharacter::Reset
void CCharacter::Reset(struct MAv4 &v4Position, MAreal fHeading, ECharacterType characterType, EnumAnimCondition eCondition, ECharacterRoles eRole, struct MAv4 *velocity, bool strafe, struct CAutoPtr_IWeapon_int_ weapon, struct MAv4 *targetPosition, struct CAutoPtr_ICharacter_int_ targetCharacter, bool crouched, float health, bool justOutOfWater) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 *targetPosition;
	// bool crouched;
	// bool justOutOfWater;
	// MAint i;
	// struct CAutoPtr_const_IVehicle_int_ aciv;
	// struct IGetMatrix *p;
	// struct IVehicle *result;
	auto *v4Position__p = &v4Position;
  IGetMatrix *p;
  bool bVar2;
  CAutoPtr_IVehicle_int_ piVehicle;
  int level;
  
  level = 0;
  (this->m_BPStaticOverlaps).m_LastResetRegisterCounter = g_ResetRegisterCounter;
  do {
    ((BPStaticOverlaps *)(&this->m_BPStaticOverlaps))->BPStaticOverlaps::ResetLevel(level);
    level = level + 1;
  } while (level < 0x10);
  (this->m_BPStaticOverlaps).m_HighestActiveLevel = -1;
  bVar2 = (this)->IsStandingOnMissionTruck();
  if (bVar2) {
    p = (this->m_data).m_piAttachMatrix.m_pPointer;
    piVehicle.m_pPointer = (IVehicle *)(p + -1);
    if (p == (IGetMatrix *)0x0) {
      piVehicle.m_pPointer = (IVehicle *)0x0;
    }
    this->SetEnteringVehicle(piVehicle, (this->m_data).m_door);
    (this)->NotifyObservers(ENotification_StartedAttemptingToGetOut, (this->m_data).m_door, EDetails_None);
    (this)->NotifyObservers(ENotification_StartedGettingOut, (this->m_data).m_door, EDetails_None);
    (this)->NotifyObservers(ENotification_OutOfVehicle, (this->m_data).m_door, EDetails_None);
    this->ReleaseEnteringVehicle(true);
  }
  else {
    (this)->ExitVehicleImmediate();
  }
  (this)->Release(false);
  (this)->Initialise(*v4Position__p, fHeading, characterType, eCondition, eRole, velocity, strafe, weapon, targetPosition, targetCharacter, crouched, health, false, justOutOfWater);
  return;
}

// 0x22f218 CCharacter::CalculateFade
float CCharacter::CalculateFade() {
	float fade = 1.0f;
	float startDecomposeTime = m_data.m_startDecomposeTime;
	if (-1.0f < startDecomposeTime) {
		float elapsed = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - startDecomposeTime;
		fade = 1.0f - (elapsed + elapsed);
		if (fade < 1e-05f) {
			fade = 0.0f;
		}
		if (0.99999f < fade) {
			fade = 1.0f;
		}
	}
	return fade;
}

// 0x22f2b8 CCharacter::StepAnim
void CCharacter::StepAnim() {
  ((HAnimControl *)((this->m_data).m_piAnimControl.m_pPointer))->Step();
  return;
}

// 0x22f2d8 CCharacter::UpdateLineOfSight
void CCharacter::UpdateLineOfSight(float fHeading) {
  ((CCharacterLineOfSight *)(&(this->m_data).m_cLineOfSight))->Update(fHeading);
  return;
}

// 0x22f2f8 CCharacter::ForceIdleMode
void CCharacter::ForceIdleMode() {
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  if (runningStateMachine == eStateMachine_OnFoot) {
    ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->ForceIdleMode();
  }
  return;
}

// 0x22f330 CCharacter::StepPositionAndOrientation
void CCharacter::StepPositionAndOrientation(MAreal dt, bool bStore) {
  float m4Matrix_y;
  float m4Matrix_z;
  float m4Matrix_w;
  float m4Matrix_x;
  float m4Matrix_y2;
  float m4Matrix_z2;
  float m4Matrix_w2;
  float m4Matrix_x2;
  float m4Matrix_y3;
  float m4Matrix_z3;
  float m4Matrix_w3;
  float m4Matrix_x3;
  float m4Matrix_y4;
  float m4Matrix_z4;
  float m4Matrix_w4;
  
  if (bStore) {
    m4Matrix_y = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[1];
    m4Matrix_z = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[2];
    m4Matrix_w = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[3];
    m4Matrix_x = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[0];
    m4Matrix_y2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[1];
    m4Matrix_z2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[2];
    m4Matrix_w2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[3];
    m4Matrix_x2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[0];
    m4Matrix_y3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[1];
    m4Matrix_z3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[2];
    m4Matrix_w3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[3];
    m4Matrix_x3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0];
    m4Matrix_y4 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1];
    m4Matrix_z4 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2];
    m4Matrix_w4 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3];
    AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[0] =
         AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[0];
    AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[1] = m4Matrix_y;
    AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[2] = m4Matrix_z;
    AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[3] = m4Matrix_w;
    AP_SET4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[1], m4Matrix_x, m4Matrix_y2, m4Matrix_z2, m4Matrix_w2);
    AP_SET4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[2], m4Matrix_x2, m4Matrix_y3, m4Matrix_z3, m4Matrix_w3);
    AP_SET4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3], m4Matrix_x3, m4Matrix_y4, m4Matrix_z4, m4Matrix_w4);
  }
  this->StepCharacterMatrix(dt);
  return;
}

// 0x22f378 CCharacter::SetMatrix
void CCharacter::SetMatrix(struct MAm4 &matrix) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((matrix.m_Matrix).col[0])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[0])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[0])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[0], AP_F4((matrix.m_Matrix).col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((matrix.m_Matrix).col[1])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[1])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[1])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[1], AP_F4((matrix.m_Matrix).col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((matrix.m_Matrix).col[2])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[2])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[2])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[2], AP_F4((matrix.m_Matrix).col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((matrix.m_Matrix).col[3])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[3])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[3])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[3], AP_F4((matrix.m_Matrix).col[3])[0], fVar1, fVar2, fVar3);
  return;
}

// 0x22f3a0 CCharacter::SetMatrixAndPrevious
void CCharacter::SetMatrixAndPrevious(struct MAm4 &matrix) {
  float fVar1;
  float fVar2;
  float fVar3;
  float m4Matrix_x;
  float m4Matrix_y;
  float m4Matrix_z;
  float m4Matrix_w;
  float m4Matrix_x2;
  float m4Matrix_y2;
  float m4Matrix_z2;
  float m4Matrix_w2;
  float m4Matrix_x3;
  float m4Matrix_y3;
  float m4Matrix_z3;
  float m4Matrix_w3;
  
  fVar1 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[3];
  m4Matrix_x = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[0];
  m4Matrix_y = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[1];
  m4Matrix_z = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[2];
  m4Matrix_w = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[1])[3];
  m4Matrix_x2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[0];
  m4Matrix_y2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[1];
  m4Matrix_z2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[2];
  m4Matrix_w2 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[2])[3];
  m4Matrix_x3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0];
  m4Matrix_y3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1];
  m4Matrix_z3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2];
  m4Matrix_w3 = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3];
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[0] =
       AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[0])[0];
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[0])[3] = fVar3;
  AP_SET4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[1], m4Matrix_x, m4Matrix_y, m4Matrix_z, m4Matrix_w);
  AP_SET4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[2], m4Matrix_x2, m4Matrix_y2, m4Matrix_z2, m4Matrix_w2);
  AP_SET4((this->m_data).m_m4PreviousMatrix.m_Matrix.col[3], m4Matrix_x3, m4Matrix_y3, m4Matrix_z3, m4Matrix_w3);
  fVar1 = AP_F4((matrix.m_Matrix).col[0])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[0])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[0])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[0], AP_F4((matrix.m_Matrix).col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((matrix.m_Matrix).col[1])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[1])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[1])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[1], AP_F4((matrix.m_Matrix).col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((matrix.m_Matrix).col[2])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[2])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[2])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[2], AP_F4((matrix.m_Matrix).col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((matrix.m_Matrix).col[3])[1];
  fVar2 = AP_F4((matrix.m_Matrix).col[3])[2];
  fVar3 = AP_F4((matrix.m_Matrix).col[3])[3];
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[3], AP_F4((matrix.m_Matrix).col[3])[0], fVar1, fVar2, fVar3);
  return;
}

// 0x22f3e8 CCharacter::RegisterObserver
void CCharacter::RegisterObserver(struct CAutoPtr_ICharacterObserver_int_ piObserver) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ObserverNode *newNode;
	// struct ObserverNode *node;
  ObserverNode *pOVar1;
  
  if (piObserver.m_pPointer != nullptr) {
    if (TheObserverSystem.m_freeList == nullptr) {
      pOVar1 = nullptr;
    }
    else {
      pOVar1 = TheObserverSystem.m_freeList;
      TheObserverSystem.m_freeList = (TheObserverSystem.m_freeList)->m_next;
    }
    if (pOVar1 != nullptr) {
      (pOVar1->m_observer).m_pPointer = piObserver.m_pPointer;
      pOVar1->m_next = (this->m_data).m_observers;
      (this->m_data).m_observers = pOVar1;
    }
  }
  return;
}

// 0x22f428 CCharacter::UnregisterAllObservers
void CCharacter::UnregisterAllObservers() {
	// locals in the PS2 build (incl. inlined callees):
	// struct ObserverNode *node;
	// struct ObserverNode *nextNode;
  ObserverNode *pOVar1;
  ObserverNode *pOVar2;
  
  pOVar1 = (this->m_data).m_observers;
  while (pOVar2 = pOVar1, pOVar2 != nullptr) {
    pOVar1 = pOVar2->m_next;
    if (pOVar2 != nullptr) {
      (pOVar2->m_observer).m_pPointer = nullptr;
      pOVar2->m_next = TheObserverSystem.m_freeList;
      TheObserverSystem.m_freeList = pOVar2;
    }
  }
  (this->m_data).m_observers = nullptr;
  return;
}

// 0x22f468 CCharacter::UnregisterObserver
void CCharacter::UnregisterObserver(struct CAutoPtr_ICharacterObserver_int_ piObserver) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ObserverNode *node;
	// struct ObserverNode *prevNode;
	// struct CAutoPtr_ICharacterObserver_int_ &lhs;
  ObserverNode *pOVar1;
  ICharacterObserver *pIVar2;
  ObserverNode *pOVar3;
  ObserverNode *pOVar4;
  
  pOVar1 = (this->m_data).m_observers;
  if (pOVar1 != nullptr) {
    pIVar2 = (pOVar1->m_observer).m_pPointer;
    pOVar4 = nullptr;
    while (pOVar3 = pOVar1, pIVar2 != piObserver.m_pPointer) {
      pOVar1 = pOVar3->m_next;
      if (pOVar1 == nullptr) {
        return;
      }
      pIVar2 = (pOVar1->m_observer).m_pPointer;
      pOVar4 = pOVar3;
    }
    if (pOVar4 == nullptr) {
      (this->m_data).m_observers = pOVar3->m_next;
    }
    else {
      pOVar4->m_next = pOVar3->m_next;
    }
    if (pOVar3 != nullptr) {
      (pOVar3->m_observer).m_pPointer = nullptr;
      pOVar3->m_next = TheObserverSystem.m_freeList;
      TheObserverSystem.m_freeList = pOVar3;
      return;
    }
  }
  return;
}

// 0x22f4d0 CCharacter::GetMovingObject
struct CAutoPtr_const_IMovingObject_int_ CCharacter::GetMovingObject() {
  return CAutoPtr_const_IMovingObject_int_{(decltype(CAutoPtr_const_IMovingObject_int_::m_pPointer))((IMovingObject *)this)};
}

// 0x22f4d8 CCharacter::NotifyObservers
void CCharacter::NotifyObservers(ENotification eNotification, EVehicleDoor eDoor, EDetails eDetails) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ObserverNode *node;
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
  ICharacterObserver *pIVar1;
  ObserverNode *node;
  
  node = (this->m_data).m_observers;
  if (node != (ObserverNode *)0x0) {
    pIVar1 = (node->m_observer).m_pPointer;
    while( true ) {
      (pIVar1)->Notify(eNotification, eDetails, CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)}, eDoor);
      node = node->m_next;
      if (node == (ObserverNode *)0x0) break;
      pIVar1 = (node->m_observer).m_pPointer;
    }
  }
  return;
}

// 0x22f560 CCharacter::MessageMelee
void CCharacter::MessageMelee(struct CCharacter *from) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
  (this->m_data).m_requestedHitByMeleeFromCharacter = from;
  ((AIPedestrianManager *)(_7hamster_g_aSingletons[0x26]))->AIPedestrianManager::RegisterBeingMeleed((ICharacter *)this, CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(from)});
  return;
}

// 0x22f590 CCharacter::Crouch
void CCharacter::Crouch(bool crouch, bool cower) {
  (this->m_data).m_crouchCowerRequested = cower;
  (this->m_data).m_crouchRequested = crouch;
  return;
}

// 0x22f5a0 CCharacter::SetLookTarget
void CCharacter::SetLookTarget(struct MAv4 unused0, unsigned int unused1, bool unused2) {
  return;
}

// 0x22f5a8 CCharacter::ClearLookTarget
void CCharacter::ClearLookTarget() {
  return;
}

// 0x22f5b0 CCharacter::GetOutOfTheWay
void CCharacter::GetOutOfTheWay(bool left) {
  if (left) {
    (this->m_data).m_requestedGetOutOfTheWayLeft = true;
    return;
  }
  (this->m_data).m_requestedGetOutOfTheWayRight = true;
  return;
}

// 0x22f5c8 CCharacter::Melee
void CCharacter::Melee(struct CCharacter *target) {
  (this->m_data).m_requestedMeleeTarget = target;
  (this->m_data).m_requestedMelee = true;
  return;
}

// 0x22f5d8 CCharacter::IsMissionAnimationPlaying
eMissionAnimationPlayingState CCharacter::IsMissionAnimationPlaying(uint32 hashCode, int slot) {
	// locals in the PS2 build (incl. inlined callees):
	// int buffer;
  uint32 *puVar1;
  sMissionAnimation *psVar2;
  int buffer;
  
  if ((uint)slot < 2) {
    buffer = 0;
    psVar2 = (this->m_data).m_missionAnimations[slot];
    puVar1 = &(this->m_data).m_missionAnimations[slot][0].m_requestedHashCode;
    do {
      buffer = buffer + 1;
      if (*puVar1 == hashCode) {
        return ((sMissionAnimation *)&psVar2->m_state)->m_state;
      }
      psVar2 = psVar2 + 1;
      puVar1 = puVar1 + 3;
    } while (buffer < 2);
  }
  return eMissionAnimationPlayingState_failed;
}

// 0x22f630 CCharacter::KillMissionAnimations
void CCharacter::KillMissionAnimations() {
	// locals in the PS2 build (incl. inlined callees):
	// int slot;
	// int buffer;
  HAnimControl *this_00;
  sMissionAnimation *psVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  do {
    iVar4 = iVar3 + 1;
    iVar2 = 1;
    psVar1 = (this->m_data).m_missionAnimations[iVar3];
    do {
      if (((sMissionAnimation *)&psVar1->m_state)->m_state == eMissionAnimationPlayingState_playing)
      {
        this_00 = (this->m_data).m_piAnimControl.m_pPointer;
        if (iVar3 == 0) {
          ((HAnimControl *)(this_00))->HAnimControl::StopAnimation((this->m_data).m_fullBodyAnim);
          (this->m_data).m_fullBodyAnimType = eAnimType_None;
        }
        else {
          ((HAnimControl *)(this_00))->HAnimControl::RemoveAnimation((this->m_data).m_overlayAnim, 0.2f);
          (this->m_data).m_overlayAnimType = eAnimType_None;
        }
        ((sMissionAnimation *)&psVar1->m_state)->m_state = eMissionAnimationPlayingState_failed;
      }
      else {
        ((sMissionAnimation *)&psVar1->m_state)->m_state = eMissionAnimationPlayingState_failed;
      }
      iVar2 = iVar2 + -1;
      psVar1 = psVar1 + 1;
    } while (-1 < iVar2);
    iVar3 = iVar4;
  } while (iVar4 < 2);
  return;
}

// 0x22f718 CCharacter::ShouldPlayNewMissionAnimations
bool CCharacter::ShouldPlayNewMissionAnimations() {
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			if (m_data.m_missionAnimations[i][j].m_state == 0) {
				return true;
			}
		}
	}
	return false;
}

// 0x22f768 CCharacter::IsHolstering
bool CCharacter::IsHolstering() {
  bool bVar1;
  eStateMachine eVar2;
  
  eVar2 = this->RunningStateMachine();
  if (eVar2 == eStateMachine_OnFoot) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsHolstering();
  }
  else {
    eVar2 = this->RunningStateMachine();
    bVar1 = false;
    if (eVar2 == eStateMachine_InCar) {
      bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsHolstering();
    }
  }
  return bVar1;
}

// 0x22f7c0 CCharacter::IsMeleeing
bool CCharacter::IsMeleeing() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  bVar1 = false;
  if (runningStateMachine == eStateMachine_OnFoot) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsMeleeing();
  }
  return bVar1;
}

// 0x22f7f8 CCharacter::NeedToStepCharacter
bool CCharacter::NeedToStepCharacter() {
	// locals in the PS2 build (incl. inlined callees):
	// eStateMachine eRunningStateMachine;
  bool bVar1;
  eStateMachine eRunningStateMachine;
  
  bVar1 = true;
  if (-30.0f <= AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1]) {
    eRunningStateMachine = this->RunningStateMachine();
    if (eRunningStateMachine == eStateMachine_OnFoot) {
      bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->NeedToStepCharacter();
    }
    else {
      bVar1 = true;
      if (eRunningStateMachine == eStateMachine_OnBike) {
        bVar1 = ((OnBikeStateMachine *)(&(this->m_data).m_onBikeStateMachine))->NeedToStepCharacter();
      }
      else if (eRunningStateMachine == eStateMachine_InCar) {
        bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->NeedToStepCharacter();
      }
    }
  }
  return bVar1;
}

// 0x22f888 CCharacter::StandingOnVehicle
struct CAutoPtr_IVehicle_int_ CCharacter::StandingOnVehicle() {
  eStateMachine eVar1;
  CAutoPtr_IVehicle_int_ CVar2;
  
  eVar1 = this->RunningStateMachine();
  CVar2.m_pPointer = (IVehicle *)0x0;
  if (eVar1 == eStateMachine_OnFoot) {
    CVar2 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->OnFootStateMachine::StandingOnVehicle();
  }
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(CVar2.m_pPointer)};
}

// 0x22f8c0 CCharacter::IsLyingDown
bool CCharacter::IsLyingDown() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  bVar1 = false;
  if (runningStateMachine == eStateMachine_OnFoot) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsLyingDown();
  }
  return bVar1;
}

// 0x22f8f8 CCharacter::CanMelee
bool CCharacter::CanMelee() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  bVar1 = false;
  if (runningStateMachine == eStateMachine_OnFoot) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->CanMelee();
  }
  return bVar1;
}

// 0x22f930 CCharacter::StepDidCollisions
bool CCharacter::StepDidCollisions() {
  bool bVar1;
  
  bVar1 = false;
  if (((this->m_data).m_deadLyingOnGround != false) || ((this->m_data).m_stepDidCollisionCount != '\0')) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x22f958 CCharacter::GetVehicleDoor
EVehicleDoor CCharacter::GetVehicleDoor() {
	CAutoPtr_const_IVehicle_int_ vehicle = this->GetVehicle__c();
	EVehicleDoor door = EVehicleDoor_Undef;
	if (vehicle.m_pPointer != nullptr) {
		door = m_data.m_door;
	}
	return door;
}

// 0x22f998 CCharacter::GetAnimationCondition
eAnimCondition CCharacter::GetAnimationCondition() {
  return (this->m_data).m_animState.m_condition;
}

// 0x22f9a0 CCharacter::GetAnimationState
eAnimState CCharacter::GetAnimationState() {
  return (this->m_data).m_animState.m_state;
}

// 0x22f9a8 CCharacter::ReleaseVehicle
void CCharacter::ReleaseVehicle(bool bCancelInform) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
  CAutoPtr_const_IVehicle_int_ piSubject;
  CAutoPtr_IInformOnDeletion_int_ piInformee;
  
  piSubject.m_pPointer = (this->m_data).m_vehicle.m_pPointer;
  if (piSubject.m_pPointer != nullptr) {
    if (bCancelInform) {
      piInformee.m_pPointer = (IInformOnDeletion *)this;
      if (this == nullptr) {
        piInformee.m_pPointer = nullptr;
      }
      ((CIVehicleManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleManager]))->CancelInformOfDeletion(piInformee, piSubject, 0);
      (this->m_data).m_vehicle.m_pPointer = nullptr;
    }
    else {
      (this->m_data).m_vehicle.m_pPointer = nullptr;
    }
  }
  return;
}

// 0x22f9f8 CCharacter::IsValidEnterVehicleByPosition
bool CCharacter::IsValidEnterVehicleByPosition(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor door) {
  bool bVar1;
  
  bVar1 = false;
  if ((piVehicle.m_pPointer != nullptr) && (bVar1 = false, EVehicleDoor_None < door)) {
    bVar1 = (this)->IsOnFloor();
    if (bVar1) {
      bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsEnterVehiclePositionAvailable(piVehicle, door);
    }
    else {
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x22fa80 CCharacter::GetEmbarkationState
EDriverEmbarkationState CCharacter::GetEmbarkationState() {
  return (this->m_data).m_embarkationState;
}

// 0x22fa88 CCharacter::GetEnterExitReason
EEnterExitVehicleReason CCharacter::GetEnterExitReason() {
  return (this->m_data).m_enterExitReason;
}

// 0x22fa90 CCharacter::GetRequestedEnterExitReason
EEnterExitVehicleReason CCharacter::GetRequestedEnterExitReason() {
  return (this->m_data).m_requestedEnterExitReason;
}

// 0x22fa98 CCharacter::GetWillDrive
bool CCharacter::GetWillDrive() {
  return (this->m_data).m_willEnter.m_drive;
}

// 0x22faa8 CCharacter::GetWillSit
bool CCharacter::GetWillSit() {
	return m_data.m_willEnter.m_sit;
}

// 0x22fac0 CCharacter::SetTarget
void CCharacter::SetTarget(struct CAutoPtr_CTarget_int_ p_target) {
  CTarget *this_00;
  
  this_00 = (this->m_data).m_p_target.m_pPointer;
  if (this_00 != nullptr) {
    this_00->AssignTarget(p_target);
  }
  return;
}

// 0x22fae8 CCharacter::SetTarget
void CCharacter::SetTarget(MAv4ref target) {
  ((CTarget *)((this->m_data).m_p_target.m_pPointer))->SetAsPosition(target);
  return;
}

// 0x22fb08 CCharacter::GetActualTarget
struct CAutoPtr_CTarget_int_ CCharacter::GetActualTarget() {
  return CAutoPtr_CTarget_int_{(decltype(CAutoPtr_CTarget_int_::m_pPointer))((this->m_data).m_p_target.m_pPointer)};
}

// 0x22fb10 CCharacter::InvalidateLookAt
void CCharacter::InvalidateLookAt(bool bFull) {
  ((CLookAt *)(&(this->m_data).m_lookat))->Reset(bFull);
  return;
}

// 0x22fb30 CCharacter::CheckLookAtStillValid
bool CCharacter::CheckLookAtStillValid() {
  bool isValid;
  
  isValid = ((CLookAt *)(&(this->m_data).m_lookat))->IsValid(true);
  return isValid;
}

// 0x22fb50 CCharacter::GetLookAtIsValid
bool CCharacter::GetLookAtIsValid() {
  bool isValid;
  
  isValid = ((CLookAt *)(&(this->m_data).m_lookat))->IsValid(true);
  return isValid;
}

// 0x22fb70 CCharacter::GetLookAtTarget
struct CAutoPtr_const_CTarget_int_ CCharacter::GetLookAtTarget() {
  return CAutoPtr_const_CTarget_int_{(decltype(CAutoPtr_const_CTarget_int_::m_pPointer))((this->m_data).m_lookat.m_pTarget.m_pPointer)};
}

// 0x22fb78 CCharacter::CanLookAt
bool CCharacter::CanLookAt(struct CAutoPtr_ICharacter_int_ lookat) {
  return true;
}

// 0x22fb80 CCharacter::CanLookAt
bool CCharacter::CanLookAt(MAv4ref lookat) {
  return true;
}

// 0x22fb88 CCharacter::TakeImpactDamageWhileInVehicle
void CCharacter::TakeImpactDamageWhileInVehicle(float damage, struct CAutoPtr_IVehicle_int_ vehicle) {
  CAutoPtr_IHandling_int_ handling;
  long bikeGetState;
  
  if ((this->m_data).m_health <= 1e-05f) {
    (this->m_data).m_health = 0.0f;
  }
  else {
    handling = ((vehicle.m_pPointer))->GetHandling();
    bikeGetState = ((handling.m_pPointer))->BikeGetState();
    if (bikeGetState != 8) {
      damage = damage * 1.5f;
    }
    if (0.0f < damage) {
      this->SubtractDamage(damage, true);
    }
  }
  return;
}

// 0x22fc40 CCharacter::SetMaximumPitch
void CCharacter::SetMaximumPitch(MAreal fMaxPitch) {
  ((CCharacterLineOfSight *)(&(this->m_data).m_cLineOfSight))->Initialise(fMaxPitch);
  return;
}

// 0x22fc60 CCharacter::SetPitch
void CCharacter::SetPitch(MAreal fPitch) {
  ((CCharacterLineOfSight *)(&(this->m_data).m_cLineOfSight))->SetDesiredPitch(fPitch);
  return;
}

// 0x22fc80 CCharacter::GetLineOfSight
struct MAv4 CCharacter::GetLineOfSight() {
  MAv4 *pMVar1;
  
  MAv4 &__rv18075c = (((CCharacterLineOfSight *)(&(this->m_data).m_cLineOfSight))->CCharacterLineOfSight::GetLineOfSight());
  pMVar1 = &__rv18075c;
  return AP_VEC<MAv4>(*&pMVar1->m_Vector);
}

// 0x22fca0 CCharacter::GetLineOfSight
struct MAv4 CCharacter::GetLineOfSight(float fStepFraction) {
  MAv4 MVar1;
  
  MVar1 = ((CCharacterLineOfSight *)(&(this->m_data).m_cLineOfSight))->CCharacterLineOfSight::GetLineOfSight(fStepFraction);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x22fcc0 CCharacter::GetDesiredPitch
MAreal CCharacter::GetDesiredPitch() {
  return (this->m_data).m_cLineOfSight.m_desiredPitch;
}

// 0x22fcc8 CCharacter::GetPitch
MAreal CCharacter::GetPitch() {
  return (this->m_data).m_cLineOfSight.m_fCurrentLOSPitch;
}

// 0x22fcd0 CCharacter::GetMaximumPitch
MAreal CCharacter::GetMaximumPitch() {
  return (this->m_data).m_cLineOfSight.m_fMaxLOSPitch;
}

// 0x22fcd8 CCharacter::SetLodHint
void CCharacter::SetLodHint(ELodHint eLodHint) {
  (this->m_data).m_eLodHint = eLodHint;
  return;
}

// 0x22fce0 CCharacter::GetLodHint
ELodHint CCharacter::GetLodHint() {
  return (this->m_data).m_eLodHint;
}

// 0x22fce8 CCharacter::IsDead
bool CCharacter::IsDead() {
  return (this->m_data).m_health == 0.0f;
}

// 0x22fd10 CCharacter::IsCharacterDriving
bool CCharacter::IsCharacterDriving() {
  return (this->m_data).m_embarkationState == EDriverEmbarkationState_Driving;
}

// 0x22fd20 CCharacter::IsOnABike
bool CCharacter::IsOnABike() {
  Type__6_7852 TVar1;
  bool bVar2;
  
  bVar2 = false;
  if (((this->m_data).m_embarkationState == EDriverEmbarkationState_Driving) && ((((TVar1 = (this->m_data).m_animDriveType, TVar1 == SportsBike || (TVar1 == Motocross)) || (TVar1 == Chopper)) || (((TVar1 == Cruiser || (TVar1 == Scooter)) || (TVar1 == StreetBike)))) )) {
    bVar2 = true;
  }
  return bVar2;
}

// 0x22fd78 CCharacter::IsStandingOnMissionTruck
bool CCharacter::IsStandingOnMissionTruck() {
  return (this->m_data).m_onMissionTruck;
}

// 0x22fd80 CCharacter::IsExitingMissionTruck
bool CCharacter::IsExitingMissionTruck() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  bVar1 = false;
  if (runningStateMachine == eStateMachine_OnFoot) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsExitingMissionVehicle();
  }
  return bVar1;
}

// 0x22fdb8 CCharacter::IsCharacterHoldingWeapon
bool CCharacter::IsCharacterHoldingWeapon() {
  bool validWeapon;
  
  validWeapon = this->ValidWeapon();
  return validWeapon;
}

// 0x22fdd8 CCharacter::SetShootPositionOffset
struct MAv4 &CCharacter::SetShootPositionOffset(struct MAv4 &offset) {
	auto *offset__p = &offset;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4(offset__p->m_Vector)[1];
  fVar2 = AP_F4(offset__p->m_Vector)[2];
  fVar3 = AP_F4(offset__p->m_Vector)[3];
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[0] = AP_F4(offset__p->m_Vector)[0];
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4ShootPositionOffset.m_Vector)[3] = fVar3;
  return (this->m_data).m_v4ShootPositionOffset;
}

// 0x22fde8 CCharacter::GetShootPositionOffset
struct MAv4 &CCharacter::GetShootPositionOffset() {
  return (this->m_data).m_v4ShootPositionOffset;
}

// 0x22fdf0 CCharacter::SetTargettablePositionOffset
struct MAv4 &CCharacter::SetTargettablePositionOffset(struct MAv4 &offset) {
	auto *offset__p = &offset;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4(offset__p->m_Vector)[1];
  fVar2 = AP_F4(offset__p->m_Vector)[2];
  fVar3 = AP_F4(offset__p->m_Vector)[3];
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[0] = AP_F4(offset__p->m_Vector)[0];
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[1] = fVar1;
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[2] = fVar2;
  AP_F4((this->m_data).m_v4TargettablePositionOffset.m_Vector)[3] = fVar3;
  return (this->m_data).m_v4TargettablePositionOffset;
}

// 0x22fe00 CCharacter::CanTarget
bool CCharacter::CanTarget(MAv4ref target) {
	if (this->RunningStateMachine() != eStateMachine_InCar) {
		return true;
	}
	MAm4 matrix = this->GetMatrix();
	MAv4 &shootOffset = this->GetShootPositionOffset();
	return m_data.m_inCarStateMachine.CanTargetPosition(matrix, target, shootOffset, false);
}

// 0x22feb0 CCharacter::Explode
void CCharacter::Explode(struct MAv4 direction, float strength) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  bool bVar1;
  EDriverEmbarkationState embarkationState;
  CAutoPtr_IVehicle_int_ enteringVehicle;
  MAv4ref relativeVel;
  MAv4 MStack_40;
  
  AP_COPY4(MStack_40.m_Vector, direction.m_Vector);
  embarkationState = (this)->GetEmbarkationState();
  if (embarkationState == EDriverEmbarkationState_OutOfVehicle) {
    bVar1 = true;
  }
  else {
    enteringVehicle = (this)->GetEnteringVehicle();
    if (enteringVehicle.m_pPointer == nullptr) {
      bVar1 = false;
    }
    else {
      bVar1 = (this)->IsOnFloor();
    }
  }
  if (bVar1) {
    this->SubtractDamage(strength, true);
    AP_SCALE4(relativeVel.m_Vector, MStack_40.m_Vector, 10.0f);
    ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->HitBySomething(relativeVel, &MStack_40, (PHobject *)0x0, true);
  }
  return;
}

// 0x22ff90 CCharacter::DrawWeapon
void CCharacter::DrawWeapon(struct CAutoPtr_IWeapon_int_ weapon) {
  if ((weapon.m_pPointer != nullptr) && ((this->m_data).m_allowShooting != false)) {
    (this->m_data).m_requestedDrawWeapon.m_pPointer = weapon.m_pPointer;
  }
  return;
}

// 0x22ffb0 CCharacter::AimWeapon
void CCharacter::AimWeapon() {
  bool validWeapon;
  
  validWeapon = this->ValidWeapon();
  if (validWeapon) {
    (this->m_data).m_requestedAimWeapon = true;
  }
  return;
}

// 0x22ffe0 CCharacter::HolsterWeapon
void CCharacter::HolsterWeapon() {
  bool validWeapon;
  
  validWeapon = this->ValidWeapon();
  if (validWeapon) {
    (this->m_data).m_requestedHolsterWeapon = true;
  }
  return;
}

// 0x230010 CCharacter::GetWeaponType
EWeapons CCharacter::GetWeaponType() {
  bool validWeapon;
  EWeapons EVar2;
  WeaponData *weaponData;
  
  validWeapon = this->ValidWeapon();
  EVar2 = eWeapon_Invalid;
  if (validWeapon) {
    weaponData = ((CWeapon *)(&(this->m_data).m_realWeapon))->CWeapon::GetWeaponData();
    EVar2 = weaponData->m_eWeapon;
  }
  return EVar2;
}

// 0x230048 CCharacter::GetWeaponGadget
type__6_11361 CCharacter::GetWeaponGadget() {
  bool validWeapon;
  type__6_11361 tVar2;
  WeaponData *weaponData;
  
  validWeapon = this->ValidWeapon();
  tVar2 = REVOLVER;
  if (validWeapon) {
    weaponData = ((CWeapon *)(&(this->m_data).m_realWeapon))->CWeapon::GetWeaponData();
    tVar2 = weaponData->m_gadget;
  }
  return tVar2;
}

// 0x230080 CCharacter::IsDecomposing
bool CCharacter::IsDecomposing() {
  return -1.0f < (this->m_data).m_startDecomposeTime;
}

// 0x2300b0 CCharacter::IsBallistic
bool CCharacter::IsBallistic() {
  bool isBallistic;
  
  isBallistic = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsBallistic();
  return isBallistic;
}

// 0x2300d0 CCharacter::IsRecovering
bool CCharacter::IsRecovering() {
  bool isRecovering;
  
  isRecovering = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsRecovering();
  return isRecovering;
}

// 0x2300f0 CCharacter::IsMeleed
bool CCharacter::IsMeleed() {
  bool isMeleed;
  
  isMeleed = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsMeleed();
  return isMeleed;
}

// 0x230110 CCharacter::ShootWeapon
void CCharacter::ShootWeapon(bool hitTarget, bool checkTarget, float angularInaccuracy) {
  bool validWeapon;
  
  validWeapon = this->ValidWeapon();
  if ((validWeapon) && ((this->m_data).m_allowShooting != false)) {
    (this->m_data).m_requestedCheckTarget = checkTarget;
    (this->m_data).m_requestedAngularInaccuracy = angularInaccuracy;
    (this->m_data).m_requestedShootWeapon = true;
    (this->m_data).m_requestedHitTarget = hitTarget;
  }
  return;
}

// 0x230180 CCharacter::ReloadWeapon
void CCharacter::ReloadWeapon() {
  bool validWeapon;
  
  validWeapon = this->ValidWeapon();
  if ((validWeapon) && ((this->m_data).m_allowShooting != false)) {
    (this->m_data).m_requestedReloadWeapon = true;
  }
  return;
}

// 0x2301c0 CCharacter::GetHealth
MAreal CCharacter::GetHealth() {
  return (this->m_data).m_health;
}

// 0x2301c8 CCharacter::SetHealth
void CCharacter::SetHealth(MAreal amount) {
  bool bVar1;
  
  bVar1 = (this)->IsDead();
  if (!bVar1) {
    if (amount < 0.0f) {
      amount = 0.0f;
    }
    if (1.5f < amount) {
      amount = 1.5f;
    }
    if (1e-05f < amount) {
      (this->m_data).m_health = amount;
    }
    else {
      (this->m_data).m_health = 0.0f;
    }
    if ((((this->m_data).m_health <= 0.0f) && (bVar1 = (this)->IsCharacterDriving(), !bVar1)) && ((this->m_data).m_piAttachMatrix.m_pPointer != nullptr)) {
      this->DetachCharacter();
    }
  }
  return;
}

// 0x2302b8 CCharacter::IsShootingAllowed
bool CCharacter::IsShootingAllowed() {
  return (this->m_data).m_allowShooting;
}

// 0x2302c0 CCharacter::IsVehicleExitAllowed
bool CCharacter::IsVehicleExitAllowed() {
  return (this->m_data).m_allowVehicleExit;
}

// 0x2302c8 CCharacter::IsOnFloor
bool CCharacter::IsOnFloor() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  bVar1 = false;
  if (runningStateMachine == eStateMachine_OnFoot) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsOnFloor();
  }
  return bVar1;
}

// 0x230308 CCharacter::IsStrafing
bool CCharacter::IsStrafing() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  if (runningStateMachine == eStateMachine_InCar) {
    bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsStrafing();
  }
  else if ((int)runningStateMachine < 2) {
    bVar1 = false;
    if (runningStateMachine == eStateMachine_OnFoot) {
      bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsStrafing();
    }
  }
  else {
    bVar1 = false;
    if (runningStateMachine == eStateMachine_OnBike) {
      bVar1 = ((OnBikeStateMachine *)(&(this->m_data).m_onBikeStateMachine))->IsStrafing();
    }
  }
  return bVar1;
}

// 0x230390 CCharacter::IsAiming
bool CCharacter::IsAiming() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  if (runningStateMachine == eStateMachine_InCar) {
    bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsAiming();
  }
  else if ((int)runningStateMachine < 2) {
    bVar1 = false;
    if (runningStateMachine == eStateMachine_OnFoot) {
      bVar1 = this->ValidWeapon();
    }
  }
  else {
    bVar1 = false;
    if (runningStateMachine == eStateMachine_OnBike) {
      bVar1 = ((OnBikeStateMachine *)(&(this->m_data).m_onBikeStateMachine))->IsAiming();
    }
  }
  return bVar1;
}

// 0x230418 CCharacter::IsShooting
bool CCharacter::IsShooting() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  if (runningStateMachine == eStateMachine_InCar) {
    bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsShooting();
  }
  else if ((int)runningStateMachine < 2) {
    bVar1 = false;
    if (runningStateMachine == eStateMachine_OnFoot) {
      bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsShooting();
    }
  }
  else {
    bVar1 = false;
    if (runningStateMachine == eStateMachine_OnBike) {
      bVar1 = ((OnBikeStateMachine *)(&(this->m_data).m_onBikeStateMachine))->IsShooting();
    }
  }
  return bVar1;
}

// 0x2304a0 CCharacter::IsWeaponDrawn
bool CCharacter::IsWeaponDrawn() {
  bool isWeaponRequested;
  bool bVar2;
  eStateMachine runningStateMachine;
  
  isWeaponRequested = (this)->IsWeaponRequested();
  bVar2 = true;
  if (!isWeaponRequested) {
    runningStateMachine = this->RunningStateMachine();
    if (runningStateMachine == eStateMachine_InCar) {
      bVar2 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsWeaponDrawn(false);
    }
    else {
      if ((int)runningStateMachine < 2) {
        if (runningStateMachine != eStateMachine_OnFoot) {
          return false;
        }
      }
      else if (runningStateMachine != eStateMachine_OnBike) {
        return false;
      }
      bVar2 = this->ValidWeapon();
    }
  }
  return bVar2;
}

// 0x230540 CCharacter::IsWeaponRequested
bool CCharacter::IsWeaponRequested() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  if (runningStateMachine == eStateMachine_InCar) {
    bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsWeaponRequested();
  }
  else if (((int)runningStateMachine < 2) && (runningStateMachine == eStateMachine_OnFoot)) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsWeaponRequested();
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x2305a8 CCharacter::IsReloading
bool CCharacter::IsReloading() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  if (runningStateMachine == eStateMachine_InCar) {
    bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsReloading();
  }
  else if (((int)runningStateMachine < 2) && (runningStateMachine == eStateMachine_OnFoot)) {
    bVar1 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->IsReloading();
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x230610 CCharacter::GetCrouchState
eCrouchState CCharacter::GetCrouchState() {
  eStateMachine runningStateMachine;
  eCrouchState eVar2;
  
  runningStateMachine = this->RunningStateMachine();
  eVar2 = eCrouchState_notCrouched;
  if (runningStateMachine == eStateMachine_OnFoot) {
    eVar2 = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->GetCrouchState();
  }
  return eVar2;
}

// 0x230648 CCharacter::GetWalkSpeed
float CCharacter::GetWalkSpeed() {
  float walkSpeed;
  
  walkSpeed = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->GetWalkSpeed();
  return walkSpeed;
}

// 0x230668 CCharacter::GetRunSpeed
float CCharacter::GetRunSpeed() {
  float runSpeed;
  
  runSpeed = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->GetRunSpeed();
  return runSpeed;
}

// 0x230688 CCharacter::GetDashSpeed
float CCharacter::GetDashSpeed() {
  float dashSpeed;
  
  dashSpeed = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->GetDashSpeed();
  return dashSpeed;
}

// 0x2306a8 CCharacter::GetStrafeSpeed
float CCharacter::GetStrafeSpeed() {
  float strafeSpeed;
  
  strafeSpeed = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->GetStrafeSpeed();
  return strafeSpeed;
}

// 0x2306c8 CCharacter::GetDesiredWalkVelocity
struct MAv4 CCharacter::GetDesiredWalkVelocity() {
	MAv4 velocity;
	if (this->RunningStateMachine() == eStateMachine_OnFoot) {
		velocity = m_data.m_onFootStateMachine.GetDesiredWalkVelocity();
	} else {
		AP_SET4(velocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	return velocity;
}

// 0x230710 CCharacter::GetMaximumExitVehicleToIdleSpeed
MAreal CCharacter::GetMaximumExitVehicleToIdleSpeed() {
  return _13CharacterData_s_fMaxExitVehicleToIdleSpeed;
}

// 0x230720 CCharacter::GetMinimumExitVehicleToBailSpeed
MAreal CCharacter::GetMinimumExitVehicleToBailSpeed() {
  return _13CharacterData_s_fMinExitVehicleToBailSpeed;
}

// 0x230730 CCharacter::GetMaximumExitVehicleBrakeSpeed
MAreal CCharacter::GetMaximumExitVehicleBrakeSpeed() {
  return _13CharacterData_s_fMaxExitVehicleBrakeSpeed;
}

// 0x230740 CCharacter::IsReloadRequested
bool CCharacter::IsReloadRequested() {
  bool bVar1;
  eStateMachine runningStateMachine;
  
  runningStateMachine = this->RunningStateMachine();
  if (runningStateMachine == eStateMachine_InCar) {
    bVar1 = ((InCarStateMachine *)(&(this->m_data).m_inCarStateMachine))->IsReloadRequested();
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x230798 CCharacter::DetachCharacter
void CCharacter::DetachCharacter() {
  float m4Matrix_x;
  float m4Matrix_y;
  float m4Matrix_z;
  float m4Matrix_w;
  MAreal theta;
  
  theta = (this)->GetHeading();
  m4Matrix_x = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[0];
  m4Matrix_y = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[1];
  m4Matrix_z = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[2];
  m4Matrix_w = AP_F4((this->m_data).m_m4Matrix.m_Matrix.col[3])[3];
  ((MAm4 *)(&(this->m_data).m_m4Matrix))->setYRotation(theta);
  AP_SET4((this->m_data).m_m4Matrix.m_Matrix.col[3], m4Matrix_x, m4Matrix_y, m4Matrix_z, m4Matrix_w);
  (this->m_data).m_piAttachMatrix.m_pPointer = nullptr;
  return;
}

// 0x2307f0 CCharacter::GetAnimationRootMatrix
struct MAm4 CCharacter::GetAnimationRootMatrix(struct HAnimClip clip, MAreal t) {
	// the PS2 code copies the clip twice more before reading the joint matrix
	HAnimClip clipCopy2 = clip;
	HAnimClip clipCopy1 = clip;
	return clipCopy1.GetJointMatrix(m_data.m_uiRoot, t);
}

// 0x230870 CCharacter::InsidePhysicsObject
bool CCharacter::InsidePhysicsObject(void *pPhysObj, MAv4ref pos, bool bFirst) {
  return false;
}

// 0x230878 CCharacter::SetGroundInfo
void CCharacter::SetGroundInfo(struct GroundInfo &ground_info) {
	auto *ground_info__p = &ground_info;
  ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->OnFootStateMachine::SetGroundInfo(*(ground_info__p));
  return;
}

// 0x230898 CCharacter::HitBySomething
bool CCharacter::HitBySomething(MAv4ref relative_velocity, struct MAv4 *relative_position, PHobject *car) {
  bool hitBySomething;
  
  hitBySomething = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->HitBySomething(relative_velocity, relative_position, car, false);
  return hitBySomething;
}

// 0x2308b8 CCharacter::HasBeenNormalised
void CCharacter::HasBeenNormalised(struct MAv4 displacement) {
  ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->HasBeenNormalised(displacement);
  return;
}

// 0x2308d8 CCharacter::Annotate
void CCharacter::Annotate() {
  return;
}

// 0x2308e0 SetUpDebugOptions
void SetUpDebugOptions(struct CharacterData &m_data) {
  return;
}

// 0x2308e8 StepDebugOptions
void StepDebugOptions(struct CharacterData &m_data) {
  return;
}

// 0x2308f0 CCharacter::DoCollisions
bool CCharacter::DoCollisions(struct SCharacterCollisionParams params, struct PHCharacterWorldCollisionResult &result, bool setGroundInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bIsBailing;
	// bool bIsTumbling;
	// bool bIsFalling;
	bool bIsBailing = m_data.m_onFootStateMachine.IsBailing();
	bool bIsTumbling = m_data.m_onFootStateMachine.IsTumbling();
	bool bIsFalling = m_data.m_onFootStateMachine.IsFalling();
	if (m_data.m_embarkationState == EDriverEmbarkationState_OutOfVehicle && !bIsTumbling && !bIsBailing) {
		return CCharacterCollisionManager::Get().DoCollision(this, params, result, setGroundInfo);
	}
	bool bEnteringOnFloor = false;
	if (this->GetEnteringVehicle().m_pPointer != nullptr) {
		bEnteringOnFloor = this->IsOnFloor();
	}
	if (bEnteringOnFloor || bIsBailing || bIsTumbling || bIsFalling) {
		return CCharacterCollisionManager::Get().DoCollision(this, params, result, setGroundInfo);
	}
	return false;
}

// 0x230a68 CCharacter::DoCollisions
bool CCharacter::DoCollisions(struct SCharacterCollisionParams params, struct SCharacterCollisionResult &result, bool setGroundInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bIsBailing;
	// bool bIsTumbling;
	// bool bIsFalling;
	bool bIsBailing = m_data.m_onFootStateMachine.IsBailing();
	bool bIsTumbling = m_data.m_onFootStateMachine.IsTumbling();
	bool bIsFalling = m_data.m_onFootStateMachine.IsFalling();
	if (m_data.m_embarkationState == EDriverEmbarkationState_OutOfVehicle && !bIsTumbling && !bIsBailing) {
		return CCharacterCollisionManager::Get().DoCollision(this, params, result, setGroundInfo);
	}
	bool bEnteringOnFloor = false;
	if (this->GetEnteringVehicle().m_pPointer != nullptr) {
		bEnteringOnFloor = this->IsOnFloor();
	}
	if (bEnteringOnFloor || bIsBailing || bIsTumbling || bIsFalling) {
		return CCharacterCollisionManager::Get().DoCollision(this, params, result, setGroundInfo);
	}
	return false;
}

// 0x230be0 CCharacter::ExactlyOneObjectOnly
bool CCharacter::ExactlyOneObjectOnly(struct PHCharacterWorldCollisionResult *result) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *car;
	// int i;
	PHobject *car = nullptr;
	for (int i = 0; i < result->m_iValidResults; i++) {
		PHobject *obj = result->m_wcResult[i].collisionObject;
		if (obj == nullptr) {
			return false;
		}
		if (car == nullptr) {
			car = obj;
			if (phObjectGetMultiBase(obj) != nullptr) {
				car = phObjectGetMultiBase(car);
			}
		} else if (obj != car) {
			if (phObjectGetMultiBase(obj) != car) {
				return false;
			}
		}
	}
	return car != nullptr;
}

// 0x230c98 CCharacter::RunningStateMachine
eStateMachine CCharacter::RunningStateMachine() {
	switch (m_data.m_embarkationState) {
	case EDriverEmbarkationState_Driving:
	case EDriverEmbarkationState_Passenger:
	case EDriverEmbarkationState_AttemptingToGetOut: {
		CAutoPtr_const_IVehicle_int_ vehicle = this->GetVehicle__c();
		CAutoPtr_const_IVehicleSpecification_int_ specification = vehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)specification.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling) {
			return eStateMachine_OnBike;
		}
		return eStateMachine_InCar;
	}
	default:
		return eStateMachine_OnFoot;
	}
}

// 0x230d20 CCharacter::GetRequestedVehicleDoor
EVehicleDoor CCharacter::GetRequestedVehicleDoor() {
  EVehicleDoor requestedVehicleDoor;
  
  requestedVehicleDoor = ((OnFootStateMachine *)(&(this->m_data).m_onFootStateMachine))->GetRequestedVehicleDoor();
  return requestedVehicleDoor;
}

// 0x230d40 CCharacter::InvalidateWeapon
void CCharacter::InvalidateWeapon() {
  ((CWeapon *)(&(this->m_data).m_realWeapon))->CWeapon::Initialise(&g_InvalidWeaponData, 0, false, 0);
  return;
}

// 0x230d70 CCharacter::ValidWeapon
bool CCharacter::ValidWeapon() {
  EWeapons weaponType;
  
  weaponType = ((CWeapon *)(&(this->m_data).m_realWeapon))->CWeapon::GetWeaponType();
  return weaponType != eWeapon_Invalid;
}

// 0x230d98 CCharacter::IsSkinLoaded
bool CCharacter::IsSkinLoaded() {
  bool isCharacterLoaded;
  
  isCharacterLoaded = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->IsCharacterLoaded((this->m_data).m_characterType);
  return isCharacterLoaded;
}

// 0x230dc0 CCharacter::GetSkinState
eSkinState CCharacter::GetSkinState() {
  return (this->m_data).m_eSkinState;
}

// 0x230dc8 CCharacter::SwapSkin
void CCharacter::SwapSkin(ECharacterType eCharType, int iSubstance) {
	// locals in the PS2 build (incl. inlined callees):
	// int materialSubstance;
  eCharAnimType eVar1;
  
  ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->InstanceDestroyed((this->m_data).m_characterType);
  ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->InstanceCreated(eCharType);
  (this->m_data).m_materialSubstance = iSubstance;
  (this->m_data).m_characterType = eCharType;
  (this->m_data).m_CharacterRendering.m_eCharacterType = eCharType;
  eVar1 = ((CCharacterManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterManager]))->GetCharacterAnimationType(eCharType);
  (this->m_data).m_characterAnimationType = eVar1;
  eVar1 = ((CCharacterManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterManager]))->GetSkinGenericAnimationType(eCharType);
  (this->m_data).m_skinGenericAnimType = eVar1;
  return;
}

// 0x3b4228 CCharacter::SetEnteringVehicle
bool CCharacter::SetEnteringVehicle(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor enteringDoor) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSuccess;
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
  CAutoPtr_IVehicle_int_ piVehicle_00;
  bool bSuccess;
  CAutoPtr_IInformOnDeletion_int_ CVar2;
  
  bSuccess = false;
  if (piVehicle.m_pPointer == (IVehicle *)0x0) {
    piVehicle_00.m_pPointer = (this->m_data).m_requestedVehicle.m_pPointer;
    if (piVehicle_00.m_pPointer != (IVehicle *)0x0) {
      ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::RemoveEnterExitCharacterFromVehicle(piVehicle_00, CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)});
      CVar2.m_pPointer = (IInformOnDeletion *)this;
      if (this == (CCharacter *)0x0) {
        CVar2.m_pPointer = (IInformOnDeletion *)0x0;
      }
      ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::CancelInformOfDeletion(CVar2, CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))((this->m_data).m_requestedVehicle.m_pPointer)}, 1);
      bSuccess = true;
    }
  }
  else {
    CVar2.m_pPointer = (IInformOnDeletion *)this;
    if (this == (CCharacter *)0x0) {
      CVar2.m_pPointer = (IInformOnDeletion *)0x0;
    }
    bSuccess = ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::InformOfDeletion(CVar2, CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(piVehicle.m_pPointer)}, 1);
    if (!bSuccess) {
      (this->m_data).m_requestedVehicle.m_pPointer = piVehicle.m_pPointer;
      return bSuccess;
    }
    bSuccess = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::AddEnterExitCharacterToVehicle(piVehicle, CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)}, enteringDoor);
  }
  (this->m_data).m_requestedVehicle.m_pPointer = piVehicle.m_pPointer;
  return bSuccess;
}

// 0x3b4300 CCharacter::ReleaseEnteringVehicle
void CCharacter::ReleaseEnteringVehicle(bool bCancelInform) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CCharacter *pToCopy;
	// struct CCharacter *from;
	// struct CCharacter *p;
	// struct ICharacter *from;
  CAutoPtr_IVehicle_int_ piVehicle;
  CAutoPtr_IInformOnDeletion_int_ piInformee;
  
  piVehicle.m_pPointer = (this->m_data).m_requestedVehicle.m_pPointer;
  if (piVehicle.m_pPointer != (IVehicle *)0x0) {
    ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::RemoveEnterExitCharacterFromVehicle(piVehicle, CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(this)});
    if (bCancelInform) {
      piInformee.m_pPointer = (IInformOnDeletion *)this;
      if (this == (CCharacter *)0x0) {
        piInformee.m_pPointer = (IInformOnDeletion *)0x0;
      }
      ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::CancelInformOfDeletion(piInformee, CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))((this->m_data).m_requestedVehicle.m_pPointer)}, 1);
      (this->m_data).m_requestedVehicle.m_pPointer = (IVehicle *)0x0;
    }
    else {
      (this->m_data).m_requestedVehicle.m_pPointer = (IVehicle *)0x0;
    }
  }
  return;
}

