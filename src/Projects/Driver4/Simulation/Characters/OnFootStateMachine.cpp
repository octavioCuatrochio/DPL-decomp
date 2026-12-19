// STATUS: PORTED note: 0x25a830 SetupAnimatedGetOutShuffle differs in ~1% of trials by VU0 round-toward-zero amplified by cancellation (end-(start+offset) with large random seat offsets); ops match asm
// note (retest 2026-12-14, classified): EnterExitVehicleAbort 0x24e810 = mocked GetMaximumExitVehicleToIdleSpeed returns NaN/Inf bit patterns (plain big numbers on the PS2); SetHitByCarMode 0x260d60 crash in HAnimControl::RemoveAnimation = HAnimControl memory typed as CAnimation[] (tester gap)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/OnFootStateMachine.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/OnFootStateMachine.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x24d910 OnFootStateMachine::Initialise
void OnFootStateMachine::Initialise(struct CCharacter *character, struct CharacterData *data) {
	bool bVar3;
	EWeapons EVar4;
	eWeaponAnimType eVar5;
	uint32 uVar6;
	CharacterData *pCVar7;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;

	fVar9 = -3.40282347e+38f;
	this->m_character = character;
	this->m_flying = false;
	(this->m_copyOfRequestedDrawWeapon).m_pPointer = (IWeapon *)nullptr;
	this->m_overlayIsBusyTimer = 0;
	this->m_isShootingTimer = 0;
	this->m_isReloadingTimer = 0;
	this->m_isBailingTumblingTimer = -2;
	this->m_data = data;
	this->m_groundHeight = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_Walk);
	this->m_walkSpeed = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_Run);
	this->m_runSpeed = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_Dash);
	this->m_dashSpeed = fVar9;
	fVar9 = this->GetAnimSpeed(eAnimType_AimOneStart);
	this->m_strafeSpeed = fVar9;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	this->m_additiveTimer = 0;
	this->m_lastHitAnimIndexPlayed = -1;
	this->m_data->m_standingOnVehicle = false;
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_walkSpeedMultiplier = 1.0f;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animEnterExitArrayIndex = -1;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_eReason = eChangeVehicle_Undef;
	this->m_filteredAmountOfLean = 0.0f;
	this->m_animArrayIndex = 0;
	this->m_groundFound = false;
	this->m_bEnterExitIsBike = false;
	if (this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
		bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
		if (bVar3) {
			EVar4 = (this->m_character)->GetWeaponType();
			eVar5 = ((CWeaponsStore *)(_7hamster_g_aSingletons[0x6a]))->GetAnimType(EVar4);
			this->m_data->m_weaponAnimType = eVar5;
			if (this->m_data->m_weaponAnimType == eWeaponAnimType_None) {
				Pint("ERROR Initialise weapon type none");
			}
			uVar6 = _13CharacterData_s_idPropRightHand.m_hashedName;
			this->m_data->m_weaponPropLocator = uVar6;
		}
		pCVar7 = this->m_data;
		if (pCVar7->m_onMissionTruck == false) {
			if (pCVar7->m_fullBodyAnimType != eAnimType_DryOff) {
				if (pCVar7->m_crouchRequested == false) {
					fVar9 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[0];
					fVar10 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[1];
					fVar11 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[2];
					fVar12 = AP_F4((pCVar7->m_requestedWalkVelocity).m_Vector)[3];
					fVar9 = SQRT(fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12);
					if (0.3f < fVar9) {
						if ((pCVar7->m_useStrafing == false) ||
							(bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon(), !bVar3)) {
							this->SetWalkMode(fVar9, false);
							pCVar7 = this->m_data;
						}
						else {
							this->SetStrafeMode(false);
							pCVar7 = this->m_data;
						}
					}
					else {
						this->SetIdleMode(false);
						pCVar7 = this->m_data;
					}
				}
				else {
					this->PlayFullBodyAnim(eAnimType_CrouchBreathing, true);
					this->SetMode(eOnFootFullBodyMode_CrouchBreathingMode);
					pCVar7 = this->m_data;
				}
				((CCharacterRendering *)(&pCVar7->m_CharacterRendering))->CCharacterRendering::Initialise(pCVar7->m_characterType, pCVar7->m_piAnimControl);
				this->SetIdleOverlayMode();
				return;
			}
			this->SetDryOffMode();
			pCVar7 = this->m_data;
		}
		else {
			this->InitialiseToBackOfTruck();
			this->SetIdleMode(false);
			this->SetIdleOverlayMode();
			pCVar7 = this->m_data;
		}
		((CCharacterRendering *)(&pCVar7->m_CharacterRendering))->CCharacterRendering::Initialise(pCVar7->m_characterType, pCVar7->m_piAnimControl);
	}
	else {
		this->m_overlayMode = eOnFootOverlayMode_NULLMode;
		this->m_fullBodyMode = eOnFootFullBodyMode_NULLMode;
	}
	return;
}

// 0x24dbe0 OnFootStateMachine::InitialiseToBackOfTruck
void OnFootStateMachine::InitialiseToBackOfTruck() {
	MAv4 offset;
	CAutoPtr_IVehicle_int_ vehicle = this->m_character->GetVehicle();
	GetSeatedOffset(CAutoPtr_const_IVehicle_int_{vehicle.m_pPointer}, this->m_data->m_door, offset);
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		AP_F4(offset.m_Vector)[2] = AP_F4(offset.m_Vector)[2] + 1.0f;
	}
	vehicle = this->m_character->GetVehicle();
	(this->m_data->m_piAttachMatrix).m_pPointer = vehicle.m_pPointer;
	CharacterData *data = this->m_data;
	AP_F4((data->m_v4AttachOffset).m_Vector)[0] = AP_F4(offset.m_Vector)[0];
	AP_F4((data->m_v4AttachOffset).m_Vector)[1] = AP_F4(offset.m_Vector)[1];
	AP_F4((data->m_v4AttachOffset).m_Vector)[2] = AP_F4(offset.m_Vector)[2];
	AP_F4((data->m_v4AttachOffset).m_Vector)[3] = AP_F4(offset.m_Vector)[3];
	data = this->m_data;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[0] = 0.0f;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[1] = 0.0f;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[2] = 0.0f;
	AP_F4((data->m_qAttachOffset).m_Quaternion)[3] = 0.0f;
	this->m_data->m_onMissionTruck = false;
	this->m_character->CalculateCharacterMatrix_Attached(0.033333335f);
	this->m_data->m_onMissionTruck = true;
	data = this->m_data;
	data->m_m4PreviousMatrix = data->m_m4Matrix;
}

// 0x24dd18 OnFootStateMachine::GetAnimSpeed
float OnFootStateMachine::GetAnimSpeed(eAnimType anim) {
	uint32 hash_code = GetBestHashCode(this->m_data->m_characterAnimationType,
	                                   this->m_data->m_skinGenericAnimType, None, eWeaponAnimType_1Handed,
	                                   eCharPositionType_GenericPosition, anim, false);
	AnimLib__Id id(hash_code);
	HAnimClip clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(id);
	MAv4 rootTranslation = clip.GetRootTranslation();
	float invDuration = 1.0f / clip.GetDuration();
	float x = AP_F4(rootTranslation.m_Vector)[0] * invDuration;
	float y = AP_F4(rootTranslation.m_Vector)[1] * invDuration;
	float z = AP_F4(rootTranslation.m_Vector)[2] * invDuration;
	float w = AP_F4(rootTranslation.m_Vector)[3] * invDuration;
	return SQRT(x * x + y * y + z * z + w * w);
}

// 0x24de08 OnFootStateMachine::Step
void OnFootStateMachine::Step(struct CCharacter *character, struct CharacterData *data) {
	eOnFootFullBodyMode eVar1;
	CCharacter *pCVar3;
	bool bVar4;
	CharacterData *pCVar5;
	CAutoPtr_IVehicle_int_ CVar6;
	eOnFootOverlayRequests eVar7;
	byte bVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;

	if (this->m_data == (CharacterData *)nullptr) {
		return;
	}
	if (this->m_character == (CCharacter *)nullptr) {
		return;
	}
	eVar1 = this->m_fullBodyMode;
	if ((eVar1 != eOnFootFullBodyMode_NULLMode) ||
		(bVar4 = false, this->m_overlayMode != eOnFootOverlayMode_NULLMode)) {
		bVar4 = true;
	}
	if (!bVar4) {
		return;
	}
	pCVar5 = this->m_data;
	bVar8 = 0;
	if (((pCVar5->m_animState).m_state != eAState_Dead) && (pCVar5->m_health == 0.0f)) {
		bVar8 = (g_ModeFlagTable[eVar1] ^ 1) & 1;
	}
	if (bVar8 == 0) {
		if (pCVar5->m_requestedHitByMeleeFromCharacter == (CCharacter *)nullptr) {
			pCVar5 = this->m_data;
		}
		else if (pCVar5->m_health == 0.0f) {
			pCVar5 = this->m_data;
		}
		else {
			if ((g_ModeFlagTable[eVar1] & 4U) == 0) {
				(this->m_character)->KillMissionAnimations();
				this->SetReceiveMeleeMode();
				eVar7 = this->m_overlayRequests;
				goto LAB_0024df90;
			}
			pCVar5 = this->m_data;
		}
		if (pCVar5->m_requestedArrested != false) {
			if ((g_ModeFlagTable[eVar1] & 0x10U) != 0) {
				eVar7 = this->m_overlayRequests;
				goto LAB_0024df90;
			}
			(this->m_character)->KillMissionAnimations();
			this->SetArrestedMode();
		}
		eVar7 = this->m_overlayRequests;
	}
	else {
		(this->m_character)->KillMissionAnimations();
		this->SetDeadMode();
		eVar7 = this->m_overlayRequests;
	}
	LAB_0024df90:
	if (eVar7 == eOnFootOverlayRequests_Aim) {
		this->m_overlayRequests = eOnFootOverlayRequests_None;
	}
	this->m_autoOverlaySlotBlendToOne = true;
	this->StepLeanIntoTurn();
	this->StepFullBodyMode();
	this->StepOverlayMode();
	this->StepAdditiveAnim();
	this->StepAutoOverlaySlotBlendToOne();
	this->HandleEvents();
	if (0 < this->m_isShootingTimer) {
		this->m_isShootingTimer = this->m_isShootingTimer + -1;
	}
	if (0 < this->m_isReloadingTimer) {
		this->m_isReloadingTimer = this->m_isReloadingTimer + -1;
	}
	if (0 < this->m_isBailingTumblingTimer) {
		this->m_isBailingTumblingTimer = this->m_isBailingTumblingTimer + -1;
	}
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		if (g_PlayerFallTimer < 10) {
			g_PlayerFallTimer = g_PlayerFallTimer + 1;
		}
		if (g_PlayerMeleedTimer < 0x14) {
			g_PlayerMeleedTimer = g_PlayerMeleedTimer + 1;
		}
		pCVar3 = this->m_character;
	}
	else {
		pCVar3 = this->m_character;
	}
	CVar6 = pCVar3->GetEnteringVehicle();
	if (((CVar6.m_pPointer != (IVehicle *)nullptr) && (bVar4 = this->IsVehicleEntranceOrExit(), !bVar4)) &&
		((this->m_fullBodyMode != eOnFootFullBodyMode_IdleMode ||
			((0.3f <= this->m_desiredCurrentWalkSpeed ||
			(pCVar5 = this->m_data, fVar9 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0],
			fVar10 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1],
			fVar11 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2],
			fVar12 = AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3],
			9.9999994e-11f <= fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12)))))) {
		this->CancelVehicleEntranceOrExit();
	}
	return;
}

// 0x24e110 OnFootStateMachine::ExitedVehicle
void OnFootStateMachine::ExitedVehicle(struct MAm4 *pExitM) {
	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = _13CharacterData_s_idPropNone.m_hashedName;
	this->m_data->m_p_target.m_pPointer->Invalidate();
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_eReason = eChangeVehicle_Undef;
	this->m_animEnterExitArrayIndex = -1;
	this->m_groundHeight = -3.40282347e+38f;
	this->m_ignoreDoor = true;
	this->m_bEnterExitIsBike = false;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_character->SetShootPositionOffset(CharacterData::VehicleToShootOffset(None, eCharPositionType_GenericPosition));
	this->m_character->RemoveCharacterFromVehicle();
	this->m_character->ReleaseVehicle(true);
	this->m_character->ReleaseEnteringVehicle(true);
	this->m_data->m_cLineOfSight.Initialise(_21CCharacterLineOfSight_MaxLOSAngle);
	this->m_data->m_eLodHint = (this->m_data->m_eRoleInLife == eCharacterRole_Player) ? ELodHint_AlwaysHigh : ELodHint_Whatever;
	this->m_data->m_willEnter.m_drive = 0;
	this->m_data->m_willEnter.m_sit = 1;
	if (pExitM == nullptr) {
		this->ForceMatrixUpright();
	}
	else {
		this->m_data->m_m4Matrix = *pExitM;
	}
	CharacterData *data = this->m_data;
	data->m_m4PreviousMatrix = data->m_m4Matrix;
	this->SetIdleMode(true);
	this->SetIdleOverlayMode();
}

// 0x24e2a0 OnFootStateMachine::ExitVehicleDetach
void OnFootStateMachine::ExitVehicleDetach(bool bKeepAnimationTypes, EDetails_OutOfVehicle exitDetails) {
	eCharPositionType positionType = eCharPositionType_GenericPosition;
	Type__6_7852 driveType = None;
	if (bKeepAnimationTypes) {
		driveType = this->m_data->m_animDriveType;
		positionType = this->m_data->m_animPositionType;
	}
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, exitDetails);
	this->m_data->m_animPositionType = positionType;
	this->m_data->m_animDriveType = driveType;
	CharacterData *data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4((data->m_animatedAttachOffset).m_Vector)[i] = 0.0f;
	}
	data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4((data->m_prevAnimatedAttachOffset).m_Vector)[i] = 0.0f;
	}
	this->m_requestedDoor = this->m_data->m_door;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	if (-3.40282347e+38f < this->m_groundHeight) {
		this->m_flying = !(AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] <= this->m_groundHeight);
	}
	else {
		this->m_flying = true;
	}
}

// 0x24e3a0 OnFootStateMachine::ExitVehicleDetach
void OnFootStateMachine::ExitVehicleDetach(struct CharacterData *m_data, struct CCharacter *m_character, EDetails_OutOfVehicle exitDetails) {
	CharacterData *data = m_data;
	m_character->NotifyObservers(ENotification_OutOfVehicle, data->m_door, (EDetails)exitDetails);
	m_character->SetShootPositionOffset(CharacterData::VehicleToShootOffset(None, eCharPositionType_GenericPosition));
	data->m_previousDriver.m_pPointer = nullptr;
	AP_F4(data->m_qAttachOffset.m_Quaternion)[0] = 0.0f;
	AP_F4(data->m_qAttachOffset.m_Quaternion)[1] = 0.0f;
	AP_F4(data->m_qAttachOffset.m_Quaternion)[2] = 0.0f;
	data->m_bAnimateRootInWorld = true;
	ECharacterRoles role = data->m_eRoleInLife;
	ELodHint lodHint = ELodHint_Whatever;
	data->m_willEnter.m_drive = 0;
	data->m_willEnter.m_sit = 1;
	data->m_enterExitReason = eChangeVehicle_Undef;
	data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_v4AttachOffset.m_Vector)[i] = 0.0f;
		AP_F4(data->m_qAttachOffset.m_Quaternion)[i] = 0.0f;
	}
	data->m_fRootDuration = -3.40282347e+38f;
	const float identity[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_qPrevAnimatedRoot.m_Quaternion)[i] = identity[i];
		AP_F4(data->m_qEndRoot.m_Quaternion)[i] = identity[i];
	}
	data->m_animDriveType = None;
	data->m_animPositionType = eCharPositionType_GenericPosition;
	data->m_piAttachMatrix.m_pPointer = nullptr;
	data->m_fRootTimer = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[i] = identity[i];
		AP_F4(data->m_qStartRoot.m_Quaternion)[i] = identity[i];
	}
	if (role != eCharacterRole_MissionBased) {
		lodHint = data->m_eLodHint;
	}
	data->m_eLodHint = lodHint;
	m_character->RemoveCharacterFromVehicle();
	m_character->ReleaseVehicle(true);
	m_character->ReleaseEnteringVehicle(true);
	data->m_requestedTargetOrientation = eCharacterOrientation_Undef;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedOffset.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedCentre.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedTargetFacing.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedUp.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedHeading.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedTargetUp.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedTargetHeading.m_Vector)[i] = 0.0f;
	}
}

// 0x24e538 OnFootStateMachine::ExitVehicleDone
void OnFootStateMachine::ExitVehicleDone(struct CharacterData *m_data, struct CCharacter *m_character, EDetails_OutOfVehicle exitDetails) {
	ECharacterRoles EVar1;
	MAreal MVar2;
	ELodHint EVar3;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;

	fVar9 = 1.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	fVar6 = 0.0f;
	(m_character)->NotifyObservers(ENotification_OutOfVehicle, m_data->m_door, (EDetails)exitDetails);
	m_character->SetShootPositionOffset(CharacterData::VehicleToShootOffset(None, eCharPositionType_GenericPosition));
	(m_data->m_previousDriver).m_pPointer = (ICharacter *)nullptr;
	MVar2 = -3.40282347e+38f;
	fVar5 = AP_F4((m_data->m_qAttachOffset).m_Quaternion)[3];
	m_data->m_willEnter.m_drive = 0;
	m_data->m_willEnter.m_sit = 1;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[0] = fVar6 + 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[1] = fVar7 + 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[2] = fVar8 + 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[3] = fVar5;
	EVar1 = m_data->m_eRoleInLife;
	m_data->m_bAnimLinearIsWorld = true;
	EVar3 = ELodHint_Whatever;
	m_data->m_enterExitReason = eChangeVehicle_Undef;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[3] = fVar9 - fVar9;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[0] = fVar6 + 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[1] = fVar7 + 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[2] = fVar8 + 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[3] = fVar9 * 0.0f;
	m_data->m_fRootDuration = MVar2;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[0] = fVar6 * fVar6;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar7 * fVar7;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar8 * fVar8;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar9 * fVar9;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[0] = fVar6 * fVar6;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[1] = fVar7 * fVar7;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[2] = fVar8 * fVar8;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[3] = fVar9 * fVar9;
	m_data->m_bAnimateRootInWorld = true;
	m_data->m_animDriveType = None;
	m_data->m_animPositionType = eCharPositionType_GenericPosition;
	m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	m_data->m_door = EVehicleDoor_None;
	(m_data->m_piAttachMatrix).m_pPointer = (IGetMatrix *)nullptr;
	m_data->m_fRootTimer = 0.0f;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[0] = fVar6 * fVar6;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[1] = fVar7 * fVar7;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[2] = fVar8 * fVar8;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[3] = fVar9 * fVar9;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[0] = fVar6 * fVar6;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[1] = fVar7 * fVar7;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[2] = fVar8 * fVar8;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[3] = fVar9 * fVar9;
	if (EVar1 != eCharacterRole_MissionBased) {
		EVar3 = m_data->m_eLodHint;
	}
	m_data->m_eLodHint = EVar3;
	((CCharacter *)(m_character))->CCharacter::RemoveCharacterFromVehicle();
	((CCharacter *)(m_character))->CCharacter::ReleaseVehicle(true);
	((CCharacter *)(m_character))->CCharacter::ReleaseEnteringVehicle(true);
	(m_data->m_animState).m_state = eAState_Default;
	m_data->m_requestedTargetOrientation = eCharacterOrientation_Undef;
	m_data->m_animLinearRotationY = 0.0f;
	(m_data->m_animState).m_condition = eACond_Default;
	AP_F4((m_data->m_requestedOffset).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((m_data->m_requestedOffset).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((m_data->m_requestedOffset).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((m_data->m_requestedOffset).m_Vector)[3] = fVar9 - fVar9;
	AP_F4((m_data->m_requestedCentre).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((m_data->m_requestedCentre).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((m_data->m_requestedCentre).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((m_data->m_requestedCentre).m_Vector)[3] = fVar9 - fVar9;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedTargetCentre).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((m_data->m_requestedTargetCentre).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((m_data->m_requestedTargetCentre).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((m_data->m_requestedTargetCentre).m_Vector)[3] = fVar9 - fVar9;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[3] = fVar9 - fVar9;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[3] = fVar9 - fVar9;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar9 - fVar9;
	AP_F4((m_data->m_requestedUp).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedUp).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedUp).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedUp).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[3] = 0.0f;
	return;
}

// 0x24e728 OnFootStateMachine::ExitAnimationDetach
void OnFootStateMachine::ExitAnimationDetach(struct CharacterData *m_data, struct CCharacter *m_character) {
	MAreal MVar1;
	float fVar2;

	MVar1 = -3.40282347e+38f;
	fVar2 = AP_F4((m_data->m_qAttachOffset).m_Quaternion)[3];
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[0] = 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[1] = 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[2] = 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[3] = fVar2;
	m_data->m_bAnimLinearIsWorld = true;
	m_data->m_requestedTargetOrientation = eCharacterOrientation_Undef;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_v4AttachOffset).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[0] = 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[1] = 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[2] = 0.0f;
	AP_F4((m_data->m_qAttachOffset).m_Quaternion)[3] = 0.0f;
	m_data->m_fRootDuration = MVar1;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[0] = 0.0f;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[1] = 0.0f;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[2] = 0.0f;
	AP_F4((m_data->m_qPrevAnimatedRoot).m_Quaternion)[3] = 1.0f;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[0] = 0.0f;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[1] = 0.0f;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[2] = 0.0f;
	AP_F4((m_data->m_qEndRoot).m_Quaternion)[3] = 1.0f;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_animLinearVelocity).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_animatedAttachOffset).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_prevAnimatedAttachOffset).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedOffset).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedOffset).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedOffset).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedOffset).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedCentre).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedCentre).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedCentre).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedCentre).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedTargetFacing).m_Vector)[3] = 0.0f;
	m_data->m_bAnimateRootInWorld = true;
	m_data->m_fRootTimer = 0.0f;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[0] = 0.0f;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[1] = 0.0f;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[2] = 0.0f;
	AP_F4((m_data->m_qAnimatedRoot).m_Quaternion)[3] = 1.0f;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[0] = 0.0f;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[1] = 0.0f;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[2] = 0.0f;
	AP_F4((m_data->m_qStartRoot).m_Quaternion)[3] = 1.0f;
	m_data->m_animLinearRotationY = 0.0f;
	AP_F4((m_data->m_requestedUp).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedUp).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedUp).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedUp).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedHeading).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedTargetUp).m_Vector)[3] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[0] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[1] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[2] = 0.0f;
	AP_F4((m_data->m_requestedTargetHeading).m_Vector)[3] = 0.0f;
	return;
}

// 0x24e810 OnFootStateMachine::EnterExitVehicleAbort
bool OnFootStateMachine::EnterExitVehicleAbort(struct MAv4 abortVelocity, bool bState) {
	EDriverEmbarkationState EVar1;
	bool bVar3;
	CharacterData *pCVar4;
	bool bVar5;
	MAreal MVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;

	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	bVar5 = false;
	bVar3 = this->IsOnFloor();
	if (bVar3) {
		pCVar4 = this->m_data;
		EVar1 = pCVar4->m_embarkationState;
		if ((EVar1 == EDriverEmbarkationState_AttemptingToGetIn) ||
			(EVar1 == EDriverEmbarkationState_GettingIn)) {
			MVar6 = (this->m_character)->GetMaximumExitVehicleToIdleSpeed();
			if (AP_F4(abortVelocity.m_Vector)[0] * AP_F4(abortVelocity.m_Vector)[0] +
					AP_F4(abortVelocity.m_Vector)[1] * AP_F4(abortVelocity.m_Vector)[1] +
					AP_F4(abortVelocity.m_Vector)[2] * AP_F4(abortVelocity.m_Vector)[2] +
					AP_F4(abortVelocity.m_Vector)[3] * AP_F4(abortVelocity.m_Vector)[3] <= MVar6 * MVar6) {
				return false;
			}
			if (EVar1 == EDriverEmbarkationState_GettingIn) {
				pCVar4 = this->m_data;
			}
			else if (EVar1 == EDriverEmbarkationState_AttemptingToGetIn) {
				this->m_data->m_enterExitReason = this->m_data->m_requestedEnterExitReason;
				this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
				this->m_data->m_embarkationState = EDriverEmbarkationState_GettingIn;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			bVar5 = true;
			this->EnterExitCloseDoor(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((pCVar4->m_requestedVehicle).m_pPointer)}, this->m_doorPart);
			ExitVehicleDone(this->m_data,this->m_character,EDetails_OutOfVehicle_AbortedGettingIn);
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_ignoreDoor = true;
			this->m_doorPart = PST_NONE;
			this->m_doorPosition = 0.0f;
		}
		else if (EVar1 - EDriverEmbarkationState_GettingOut < 2) {
			if (EVar1 == EDriverEmbarkationState_AttemptingToGetOut) {
				if (pCVar4->m_enterExitReason == eChangeVehicle_None) {
					pCVar4->m_enterExitReason = pCVar4->m_requestedEnterExitReason;
					this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
					(this->m_character)->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
					pCVar4 = this->m_data;
				}
				else {
					pCVar4 = this->m_data;
				}
				pCVar4->m_embarkationState = EDriverEmbarkationState_GettingOut;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			bVar5 = true;
			this->EnterExitCloseDoor(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((pCVar4->m_requestedVehicle).m_pPointer)}, this->m_doorPart);
			OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
			this->m_data->m_animLinearRotationY = 0.0f;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_ignoreDoor = true;
			this->m_doorPart = PST_NONE;
			this->m_doorPosition = 0.0f;
			(this->m_data->m_animState).m_condition = eACond_Default;
			(this->m_data->m_animState).m_state = eAState_Default;
		}
	}
	if ((bVar5 == true) && (bState)) {
		this->SetIdleMode(true);
		this->SetIdleOverlayMode();
	}
	return bVar5;
}

// 0x24eaa0 OnFootStateMachine::IsEnterExitVehicleStationary
bool OnFootStateMachine::IsEnterExitVehicleStationary(struct CAutoPtr_IVehicle_int_ piVehicle) {
	MAreal MVar2;
	bool bVar3;
	MAv4 MVar4;
	MAreal MVar5;
	MAreal MVar6;
	float fVar7;

	if (piVehicle.m_pPointer == (IVehicle *)nullptr) {
		bVar3 = true;
	}
	else {
		MVar2 = 0.5f;
		MVar4 = ((piVehicle.m_pPointer))->GetVelocity();
		if (g_fVehicleIsStationarySpeedWeight != -3.40282347e+38f) {
			MVar2 = g_fVehicleIsStationarySpeedWeight;
		}
		MVar5 = (this->m_character)->GetMaximumExitVehicleToIdleSpeed();
		MVar6 = (this->m_character)->GetMinimumExitVehicleToBailSpeed();
		fVar7 = MVar2 * MVar5 + (1.0f - MVar2) * MVar6;
		bVar3 = true;
		if (fVar7 * fVar7 <
				AP_F4(MVar4.m_Vector)[0] * AP_F4(MVar4.m_Vector)[0] + AP_F4(MVar4.m_Vector)[1] * AP_F4(MVar4.m_Vector)[1] +
				AP_F4(MVar4.m_Vector)[2] * AP_F4(MVar4.m_Vector)[2] + AP_F4(MVar4.m_Vector)[3] * AP_F4(MVar4.m_Vector)[3]) {
			bVar3 = false;
		}
	}
	return bVar3;
}

// 0x24eba0 OnFootStateMachine::IsEnterVehiclePositionAvailable
bool OnFootStateMachine::IsEnterVehiclePositionAvailable(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor door) {
	if (piVehicle.m_pPointer != nullptr) {
		bool doorOutOfRange = (door < EVehicleDoor_FrontLeft) || (EVehicleDoor_SideBackRight < door);
		if (!doorOutOfRange) {
			MAreal doorPosition;
			ePartSubType doorPart;
			MAv4 enterPosition;
			CAutoPtr_const_IVehicle_int_ vehicle{piVehicle.m_pPointer};
			bool ignoreDoor = IgnoreDoorOpen(vehicle, door, doorPosition, doorPart, 0.5f);
			GetDoorAnimStartPosition(vehicle, door, !ignoreDoor, enterPosition);
			CAutoPtr_ICharacter_int_ other = this->m_character->GetCharacterByCollision(enterPosition, 1e-05f);
			return other.m_pPointer == nullptr;
		}
	}
	return true;
}

// 0x24ec80 OnFootStateMachine::EnterExitCloseDoor
void OnFootStateMachine::EnterExitCloseDoor(struct CAutoPtr_IVehicle_int_ piVehicle, ePartSubType doorPart) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 doorPartID;
	// eState doorDamageState;
	// bool dummy;
	// struct sDoorAnimationState doorAnimState;
	// MAreal doorAngle;
	// struct sOpenCarDoorInstruction openDoorToFull;
	// MAreal fCloseDuration;
	// ePartSubType ipid;
	// MAreal istart;
	// struct sOpenCarDoorInstruction closeOnBail;
	// MAreal itime;
	// struct sOpenCarDoorInstruction closeSlowly0;
	// struct sOpenCarDoorInstruction closeSlowly1;
	// struct sOpenCarDoorInstruction closeSlowly2;
	// struct sOpenCarDoorInstruction closeSlowly3;
  MAreal MVar1;
  MAreal MVar2;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  int32 index;
  IVehicleDamagePart *pIVar3;
  eState doorDamageState;
  float fVar5;
  sDoorAnimationState doorAnimState;
  bool dummy;
  sOpenCarDoorInstruction openDoorToFull;
  sOpenCarDoorInstruction closeOnBail;
  sOpenCarDoorInstruction closeSlowly1;
  sOpenCarDoorInstruction closeSlowly2;
  sOpenCarDoorInstruction closeSlowly3;
  
  if ((piVehicle.m_pPointer != (IVehicle *)0x0) && (doorPart != PST_NONE)) {
    this_00 = ((piVehicle.m_pPointer))->GetSpecification();
    index = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, doorPart);
    if (index != -1) {
      doorDamageState = eNormal;
      pIVar3 = ((piVehicle.m_pPointer))->GetDamagePart(index);
      if (pIVar3 != (IVehicleDamagePart *)0x0) {
        doorDamageState = (pIVar3)->GetState();
      }
      if (doorDamageState == eNormal) {
        fVar5 = ((piVehicle.m_pPointer))->GetDoorOpenPosition(index, doorPart, dummy, &doorAnimState);
        openDoorToFull.data.startangle = ABS(fVar5);
        if ((openDoorToFull.data.startangle == 0.0f) && (doorAnimState.duration == 0.0f)) {
          openDoorToFull.data.startangle = 0.6f;
        }
        else if (openDoorToFull.data.startangle < 0.3f) {
          openDoorToFull.data.startangle = 0.3f;
        }
        if (((0.0f < doorAnimState.endangle) || (doorAnimState.duration == 0.0f)) || (7.5f < doorAnimState.timeleft)) {
          MVar1 = 0.8f;
          openDoorToFull.data.time = 11.25f;
          openDoorToFull.data.isslidingdoor = 0;
          openDoorToFull.data.fForceNonPhysical = 0;
          openDoorToFull.data.fForcePhysical = 0;
          openDoorToFull.data.fBlendToPhysics = 0;
          openDoorToFull.data.fBlendFromPhysics = 0;
          openDoorToFull.msgid = eMsgOpenCarDoor;
          openDoorToFull.data.delay = 0.0f;
          openDoorToFull.data.endangle = 0.8f;
          openDoorToFull.data.partID = doorPart;
          ((piVehicle.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&openDoorToFull));
          closeOnBail.data.time = 30.0f;
          if (this->m_data->m_enterExitReason == eChangeVehicle_Bail) {
            closeOnBail.data.time = 7.5f;
          }
          closeOnBail.data.partID = doorPart;
          closeOnBail.data.startangle = MVar1;
          if (closeOnBail.data.time == 30.0f) {
            closeOnBail.data.time = 1.875f;
            closeOnBail.data.delay = 1.125f;
            closeOnBail.msgid = eMsgOpenCarDoor;
            closeOnBail.data.isslidingdoor = 0;
            closeOnBail.data.fForceNonPhysical = 0;
            closeOnBail.data.fForcePhysical = 0;
            closeOnBail.data.fBlendToPhysics = 0;
            closeOnBail.data.fBlendFromPhysics = 0;
            closeOnBail.data.endangle = 0.7f;
            MVar2 = 1.5f;
            ((piVehicle.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&closeOnBail));
            closeSlowly1.data.delay = 3.0f;
            closeSlowly1.msgid = eMsgOpenCarDoor;
            closeSlowly1.data.isslidingdoor = 0;
            closeSlowly1.data.fForceNonPhysical = 0;
            closeSlowly1.data.fForcePhysical = 0;
            closeSlowly1.data.fBlendToPhysics = 0;
            closeSlowly1.data.fBlendFromPhysics = 0;
            closeSlowly1.data.endangle = 0.7f;
            closeSlowly1.data.partID = doorPart;
            closeSlowly1.data.time = MVar2;
            closeSlowly1.data.startangle = MVar1;
            ((piVehicle.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&closeSlowly1));
            closeSlowly2.data.startangle = 0.7f;
            closeSlowly2.data.delay = 4.5f;
            closeSlowly2.msgid = eMsgOpenCarDoor;
            closeSlowly2.data.isslidingdoor = 0;
            closeSlowly2.data.fForceNonPhysical = 0;
            closeSlowly2.data.fForcePhysical = 0;
            closeSlowly2.data.fBlendToPhysics = 0;
            closeSlowly2.data.fBlendFromPhysics = 0;
            closeSlowly2.data.endangle = 0.45f;
            closeSlowly2.data.partID = doorPart;
            closeSlowly2.data.time = MVar2;
            ((piVehicle.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&closeSlowly2));
            closeSlowly3.msgid = eMsgOpenCarDoor;
            closeSlowly3.data.delay = 6.0f;
            closeSlowly3.data.startangle = 0.45f;
            closeSlowly3.data.isslidingdoor = 0;
            closeSlowly3.data.fForceNonPhysical = 0;
            closeSlowly3.data.fForcePhysical = 0;
            closeSlowly3.data.fBlendToPhysics = 0;
            closeSlowly3.data.fBlendFromPhysics = 0;
            closeSlowly3.data.endangle = 0.0f;
            closeSlowly3.data.partID = doorPart;
            closeSlowly3.data.time = MVar2;
            ((piVehicle.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&closeSlowly3));
          }
          else {
            closeOnBail.msgid = eMsgOpenCarDoor;
            closeOnBail.data.delay = 1.125f;
            closeOnBail.data.isslidingdoor = 0;
            closeOnBail.data.fForceNonPhysical = 0;
            closeOnBail.data.fForcePhysical = 0;
            closeOnBail.data.fBlendToPhysics = 0;
            closeOnBail.data.fBlendFromPhysics = 0;
            closeOnBail.data.endangle = 0.0f;
            ((piVehicle.m_pPointer))->SendVehicleMessage(*((IVehicleMessage *)&closeOnBail));
          }
        }
      }
    }
  }
  return;
}

// 0x24f0e0 OnFootStateMachine::SetupGetInBike
void OnFootStateMachine::SetupGetInBike(struct MAv4 &v4AnimationOffset, bool bIsUpsideDownBike) {
	IVehicle *pIVar1;
	ICharacter *pIVar4;
	bool bVar5;
	bool bVar6;
	CAutoPtr_IHandling_int_ CVar7;
	EEnterExitVehicleReason EVar8;
	eAnimType *peVar9;
	long lVar10;
	eAnimType eVar11;
	int anims;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	float fStack_8c;

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	anims = 0;
	pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
	MAm4 vehicleMatrix = pIVar1->GetMatrix();
	fStack_8c = AP_F4(vehicleMatrix.m_Matrix.col[0])[1];
	bVar5 = fStack_8c < 0.0f;
	pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
	CVar7 = (pIVar1)->GetHandling();
	lVar10 = ((CVar7.m_pPointer))->BikeGetState();
	bVar6 = false;
	if (lVar10 == 2) {
		if (vu0_sin(vu0_from_bits(0x3eb2b8c3)) < ABS(fStack_8c) || bIsUpsideDownBike) {
			bVar6 = true;
		}
	}
	if (bVar6) {
		if (this->m_data->m_door == EVehicleDoor_FrontLeft) {
			if ((bIsUpsideDownBike) || (!bVar5)) {
				eVar11 = eAnimType_BikeLeftPullup;
			}
			else {
				eVar11 = eAnimType_BikeLeftPushup;
			}
			this->m_animsArray[0] = eVar11;
			this->m_animEnterExitArrayIndex = 1;
			eVar11 = eAnimType_MountLeft;
		}
		else {
			if ((bIsUpsideDownBike) || (bVar5)) {
				eVar11 = eAnimType_BikeRightPullup;
			}
			else {
				eVar11 = eAnimType_BikeRightPushup;
			}
			this->m_animsArray[0] = eVar11;
			this->m_animEnterExitArrayIndex = 1;
			eVar11 = eAnimType_MountRight;
		}
		this->m_animsArray[1] = eVar11;
		anims = 2;
	}
	else {
		pIVar4 = (this->m_data->m_previousDriver).m_pPointer;
		if (pIVar4 != (ICharacter *)nullptr) {
			bVar6 = (pIVar4)->IsDead();
			EVar8 = eChangeVehicle_Purloin_DeadMansVehicle;
			if (!bVar6) {
				EVar8 = eChangeVehicle_Purloining;
			}
			this->m_eReason = EVar8;
			anims = 1;
			eVar11 = eAnimType_BikeHijackRight;
			if (this->m_data->m_door == EVehicleDoor_FrontLeft) {
				eVar11 = eAnimType_BikeHijackLeft;
			}
			this->m_animsArray[0] = eVar11;
		}
		if (this->m_data->m_door == EVehicleDoor_FrontLeft) {
			if (!bVar5) {
				peVar9 = this->m_animsArray + anims;
				anims = anims + 1;
				*peVar9 = eAnimType_BikeLeftPreMount;
			}
			this->m_animEnterExitArrayIndex = anims;
			eVar11 = eAnimType_MountLeft;
		}
		else {
			if (bVar5) {
				peVar9 = this->m_animsArray + anims;
				anims = anims + 1;
				*peVar9 = eAnimType_BikeRightPreMount;
			}
			this->m_animEnterExitArrayIndex = anims;
			eVar11 = eAnimType_MountRight;
		}
		this->m_animsArray[anims] = eVar11;
		anims = anims + 1;
	}
	this->m_animsArray[anims] = eAnimType_End;
	this->m_data->m_animPositionType = eCharPositionType_Driver;
	AP_F4(v4AnimationOffset.m_Vector)[0] = fVar14 - fVar14;
	AP_F4(v4AnimationOffset.m_Vector)[1] = fVar15 - fVar15;
	AP_F4(v4AnimationOffset.m_Vector)[2] = fVar16 - fVar16;
	AP_F4(v4AnimationOffset.m_Vector)[3] = fVar17 - fVar17;
	if ((uint)(this->m_animsArray[0] + ~eAnimType_Hijack) < 2) {
		this->SetupGetInUprightBike(v4AnimationOffset, this->m_animsArray[0]);
	}
	return;
}

// 0x24f3c0 OnFootStateMachine::SetupGetInUprightBike
void OnFootStateMachine::SetupGetInUprightBike(struct MAv4 &v4AnimationOffset, eAnimType animType) {
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	if ((animType < eAnimType_Bind) || (eAnimType_Idle < animType)) {
		return;
	}
	MAm4 startM = this->m_character->GetMatrix();
	CharacterData *data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedCentre.m_Vector)[i] = 0.0f;
	}
	data->m_bAnimLinearIsWorld = false;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
	}
	MAm4 vehicleM = data->m_requestedVehicle.m_pPointer->GetMatrix();
	MAm4 vehicleInvM;
	vehicleInvM.invertRotateTranslate(vehicleM);
	startM = vehicleInvM * startM;
	MAv4 seatedOffset;
	GetSeatedOffset(CAutoPtr_const_IVehicle_int_{data->m_requestedVehicle.m_pPointer}, EVehicleDoor_FrontLeft, seatedOffset);
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedOffset.m_Vector)[i] = AP_F4(seatedOffset.m_Vector)[i];
	}
	MAv4 rootTranslation = CharacterData::GetAnimationRootTranslation(data, animType, EVehicleDoor_Undef);
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] =
			(AP_F4(seatedOffset.m_Vector)[i] - AP_F4(rootTranslation.m_Vector)[i]) - AP_F4(startM.m_Matrix.col[3])[i];
	}
	AP_F4(v4AnimationOffset.m_Vector)[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_animatedAttachOffset.m_Vector)[i] = AP_F4(startM.m_Matrix.col[3])[i] - AP_F4(seatedOffset.m_Vector)[i];
	}
	AP_F4(data->m_animatedAttachOffset.m_Vector)[3] = 0.0f;
	data->m_prevAnimatedAttachOffset = data->m_animatedAttachOffset;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedUp.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedHeading.m_Vector)[i] = 0.0f;
	}
	data->m_bAnimateRootInWorld = false;
	data->m_animLinearRotationY = 0.0f;
	data->m_qStartRoot = MAq::construct(startM);
	MAv4 vUp;
	AP_F4(vUp.m_Vector)[0] = 0.0f;
	AP_F4(vUp.m_Vector)[1] = 1.0f;
	AP_F4(vUp.m_Vector)[2] = 0.0f;
	AP_F4(vUp.m_Vector)[3] = 0.0f;
	MAm4 endM;
	AP_F4(endM.m_Matrix.col[2])[0] = 0.0f;
	AP_F4(endM.m_Matrix.col[2])[1] = 0.0f;
	AP_F4(endM.m_Matrix.col[2])[2] = 1.0f;
	AP_F4(endM.m_Matrix.col[2])[3] = 0.0f;
	endM = this->m_character->GetMatrixByUpWithHeading(endM, vUp);
	data->m_qEndRoot = MAq::construct(endM);
	data->m_qAnimatedRoot = data->m_qStartRoot;
	data->m_qPrevAnimatedRoot = data->m_qStartRoot;
	data->m_fRootTimer = 0.0f;
	data->m_fRootDuration = CharacterData::GetAnimationDuration(data, animType, EVehicleDoor_Undef);
	if (data->m_fRootDuration < 0.0f) {
		data->m_fRootDuration = 0.033333335f;
	}
}

// 0x24f678 OnFootStateMachine::SetupGetInCar
void OnFootStateMachine::SetupGetInCar() {
	ICharacter *pIVar1;
	bool bVar3;
	EEnterExitVehicleReason EVar4;
	EVehicleDoor EVar5;
	eAnimType *peVar6;
	ulong uVar7;
	CharacterData *pCVar8;
	uint uVar9;
	int iVar10;
	eAnimType *peVar11;

	bVar3 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, this->m_data->m_door, this->m_doorPosition, this->m_doorPart, 0.5f);
	pCVar8 = this->m_data;
	this->m_ignoreDoor = bVar3;
	EVar5 = pCVar8->m_door;
	if (EVar5 == EVehicleDoor_FrontRight) {
		pCVar8->m_animPositionType = eCharPositionType_FrontRight;
		goto LAB_0024f720;
	}
	if (EVar5 < EVehicleDoor_MiddleLeft) {
		if (EVar5 == EVehicleDoor_FrontLeft) {
			pCVar8->m_animPositionType = eCharPositionType_Driver;
			goto LAB_0024f720;
		}
		pCVar8 = this->m_data;
	}
	else {
		if (EVar5 == EVehicleDoor_BackLeft) {
			pCVar8->m_animPositionType = eCharPositionType_BackLeft;
			goto LAB_0024f720;
		}
		if (EVar5 == EVehicleDoor_BackRight) {
			pCVar8->m_animPositionType = eCharPositionType_BackRight;
			goto LAB_0024f720;
		}
		pCVar8 = this->m_data;
	}
	pCVar8->m_animPositionType = eCharPositionType_Driver;
	LAB_0024f720:
	pIVar1 = (this->m_data->m_previousDriver).m_pPointer;
	if (pIVar1 == (ICharacter *)nullptr) {
		this->m_eReason = eChangeVehicle_OnOwnAccord;
		if (this->m_ignoreDoor == false) {
			this->m_animsArray[0] = eAnimType_OpenDoor;
			this->m_animEnterExitArrayIndex = 1;
			this->m_animsArray[1] = eAnimType_Enter;
			iVar10 = 3;
			this->m_animsArray[2] = eAnimType_End;
		}
		else {
			this->m_animEnterExitArrayIndex = 0;
			this->m_animsArray[0] = eAnimType_Enter;
			this->m_animsArray[1] = eAnimType_End;
			iVar10 = 2;
		}
	}
	else {
		bVar3 = (pIVar1)->IsDead();
		EVar4 = eChangeVehicle_Purloin_DeadMansVehicle;
		if (!bVar3) {
			EVar4 = eChangeVehicle_Purloining;
		}
		this->m_eReason = EVar4;
		bVar3 = this->m_ignoreDoor == false;
		peVar11 = this->m_animsArray;
		if (bVar3) {
			*peVar11 = eAnimType_OpenDoor;
		}
		uVar9 = (uint)bVar3;
		pCVar8 = this->m_data;
		pIVar1 = (pCVar8->m_previousDriver).m_pPointer;
		EVar5 = (pIVar1)->GetVehicleDoor();
		if (pCVar8->m_door == EVar5) {
			peVar6 = peVar11 + uVar9;
			uVar9 = uVar9 + 1;
			*peVar6 = eAnimType_Hijack;
			this->m_animEnterExitArrayIndex = uVar9;
		}
		else {
			this->m_animEnterExitArrayIndex = uVar9;
		}
		peVar11[uVar9] = eAnimType_Enter;
		iVar10 = uVar9 + 2;
		peVar11[uVar9 + 1] = eAnimType_End;
	}
	pCVar8 = this->m_data;
	if ((pCVar8->m_animPositionType == eCharPositionType_FrontRight) &&
		(pCVar8->m_willEnter.m_drive != 0))
	{
		this->m_animsArray[iVar10 - 1] = eAnimType_Shuffle;
		this->m_animsArray[iVar10] = eAnimType_End;
	}
	return;
}

// 0x24f8b0 OnFootStateMachine::SetupGetInUprightCar
void OnFootStateMachine::SetupGetInUprightCar(struct MAv4 &v4AnimationOffset, EVehicleDoor door, eAnimType animType, eAnimType followAnimType) {
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	if ((animType < eAnimType_Bind) || (eAnimType_Idle < animType)) {
		return;
	}
	MAm4 startM = this->m_character->GetMatrix();
	MAm4 vehicleM = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	CharacterData *data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedCentre.m_Vector)[i] = 0.0f;
	}
	data->m_bAnimLinearIsWorld = false;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
	}
	MAm4 vehicleInvM;
	vehicleInvM.invertRotateTranslate(vehicleM);
	startM = vehicleInvM * startM;
	MAv4 seatedOffset;
	GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, door, seatedOffset);
	data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedOffset.m_Vector)[i] = AP_F4(seatedOffset.m_Vector)[i];
	}
	MAv4 rootTranslation = CharacterData::GetAnimationRootTranslation(data, animType, EVehicleDoor_Undef);
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] =
			(AP_F4(seatedOffset.m_Vector)[i] - AP_F4(rootTranslation.m_Vector)[i]) - AP_F4(startM.m_Matrix.col[3])[i];
	}
	AP_F4(v4AnimationOffset.m_Vector)[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_animatedAttachOffset.m_Vector)[i] = AP_F4(startM.m_Matrix.col[3])[i] - AP_F4(seatedOffset.m_Vector)[i];
	}
	AP_F4(data->m_animatedAttachOffset.m_Vector)[3] = 0.0f;
	data->m_prevAnimatedAttachOffset = data->m_animatedAttachOffset;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_requestedUp.m_Vector)[i] = 0.0f;
		AP_F4(data->m_requestedHeading.m_Vector)[i] = 0.0f;
	}
	data->m_bAnimateRootInWorld = false;
	data->m_animLinearRotationY = 0.0f;
	data->m_qStartRoot = MAq::construct(startM);
	MAm4 endM;
	MAm4 vehicleM2 = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	endM.m_Matrix.col[2] = vehicleM2.m_Matrix.col[2];
	MAm4 vehicleM3 = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	MAv4 vUp;
	vUp.m_Vector = vehicleM3.m_Matrix.col[1];
	endM = this->m_character->GetMatrixByUpWithHeading(endM, vUp);
	endM = vehicleInvM * endM;
	data->m_qEndRoot = MAq::construct(endM);
	data->m_qAnimatedRoot = data->m_qStartRoot;
	data->m_qPrevAnimatedRoot = data->m_qStartRoot;
	data->m_fRootTimer = 0.0f;
	data->m_fRootDuration = CharacterData::GetAnimationDuration(data, animType, EVehicleDoor_Undef);
	if (data->m_fRootDuration < 0.0f) {
		data->m_fRootDuration = 0.033333335f;
	}
}

// 0x24fbd8 OnFootStateMachine::CloseDoor
void OnFootStateMachine::CloseDoor(struct CAutoPtr_IVehicle_int_ piVehicle, ePartSubType doorPart, bool bHintClosed) {
	bool bCloseDoor;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	int32 index;
	IVehicleDamagePart *pIVar2;
	eState doorDamageState;
	float fVar4;
	bool dummy;
	sOpenCarDoorInstruction close;

	if ((piVehicle.m_pPointer != (IVehicle *)nullptr) && (doorPart != PST_NONE)) {
		fVar4 = 0.8f;
		this_00 = ((piVehicle.m_pPointer))->GetSpecification();
		index = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, doorPart);
		if (index != -1) {
			bCloseDoor = true;
			pIVar2 = ((piVehicle.m_pPointer))->GetDamagePart(index);
			if (pIVar2 != (IVehicleDamagePart *)nullptr) {
				doorDamageState = (pIVar2)->GetState();
				if ((doorDamageState == eNormal) || (doorDamageState == eLoose)) {
					fVar4 = ((piVehicle.m_pPointer))->GetDoorOpenPosition(index, doorPart, dummy, (sDoorAnimationState *)nullptr);
					fVar4 = ABS(fVar4);
					if ((fVar4 == 0.0f) && (fVar4 = 0.8f, bHintClosed)) {
						fVar4 = 0.0f;
					}
				}
				else {
					bCloseDoor = false;
				}
			}
			if (bCloseDoor) {
				close.data.isslidingdoor = 0;
				close.data.fForceNonPhysical = 0;
				close.data.fForcePhysical = 0;
				close.data.fBlendToPhysics = 0;
				close.data.fBlendFromPhysics = 0;
				close.msgid = eMsgOpenCarDoor;
				close.data.delay = -3.40282347e+38f;
				close.data.time = 0.38f;
				close.data.endangle = 0.0f;
				close.data.partID = doorPart;
				close.data.startangle = fVar4;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&close);
			}
		}
	}
	return;
}

// 0x24fda0 OnFootStateMachine::OpenDoor
void OnFootStateMachine::OpenDoor(struct CAutoPtr_IVehicle_int_ piVehicle, ePartSubType doorPart, bool bHintClosed) {
	MAreal MVar1;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	int32 partID;
	EEnterExitVehicleReason EVar2;
	float fVar3;
	bool dummy;
	sOpenCarDoorInstruction holdOpen;

	if ((piVehicle.m_pPointer != (IVehicle *)nullptr) && (doorPart != PST_NONE)) {
		this_00 = ((piVehicle.m_pPointer))->GetSpecification();
		partID = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, doorPart);
		if (partID != -1) {
			fVar3 = ((piVehicle.m_pPointer))->GetDoorOpenPosition(partID, doorPart, dummy, (sDoorAnimationState *)nullptr);
			if ((fVar3 == 0.0f) && (fVar3 = 0.8f, bHintClosed)) {
				fVar3 = 0.0f;
			}
			MVar1 = 0.8f;
			if (fVar3 == 0.8f) {
				EVar2 = this->m_eReason;
			}
			else {
				((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::OpenDoor(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(piVehicle.m_pPointer)});
				holdOpen.data.time = 0.15f;
				if (this->m_data->m_enterExitReason != eChangeVehicle_Bail) {
					holdOpen.data.time = 0.3f;
				}
				holdOpen.data.isslidingdoor = 0;
				holdOpen.data.fForceNonPhysical = 0;
				holdOpen.data.fForcePhysical = 0;
				holdOpen.data.fBlendToPhysics = 0;
				holdOpen.data.fBlendFromPhysics = 0;
				holdOpen.msgid = eMsgOpenCarDoor;
				holdOpen.data.delay = -3.40282347e+38f;
				holdOpen.data.partID = doorPart;
				holdOpen.data.startangle = fVar3;
				holdOpen.data.endangle = MVar1;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
				EVar2 = this->m_eReason;
			}
			if ((uint)(EVar2 + eChangeVehicle_Undef) < 2) {
				holdOpen.data.isslidingdoor = 0;
				holdOpen.data.fForceNonPhysical = 0;
				holdOpen.data.fForcePhysical = 0;
				holdOpen.data.fBlendToPhysics = 1;
				holdOpen.data.fBlendFromPhysics = 0;
				holdOpen.msgid = eMsgOpenCarDoor;
				holdOpen.data.delay = 0.3f;
				holdOpen.data.time = 1.5f;
				holdOpen.data.endangle = 0.8f;
				holdOpen.data.startangle = 0.8f;
				holdOpen.data.partID = doorPart;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
			}
			else if (this->m_data->m_enterExitReason == eChangeVehicle_Bail) {
				holdOpen.data.delay = BITCAST(MAreal,BITCAST(uint,holdOpen.data.delay) & 0xffffff00);
				holdOpen.msgid = eMsgPanelNoLoose;
				holdOpen.data.partID = doorPart;
				((piVehicle.m_pPointer))->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
			}
		}
	}
	return;
}

// 0x250018 OnFootStateMachine::HandleVehicleEvents
void OnFootStateMachine::HandleVehicleEvents(uint32 events) {
	ICharacter *pIVar2;
	Type__6_7852 TVar3;
	bool bVar4;
	CAutoPtr_IVehicle_int_ CVar5;
	CharacterData *pCVar6;
	EVehicleDoor EVar7;
	CAutoPtr_ICharacter_int_ CVar8;
	bool bVar9;

	if ((events & 0x1fffe00) == 0) {
		return;
	}
	if ((((((events & 0x1fe00) != 0) && ((events & 0x200) != 0)) &&
			(bVar4 = this->m_character->CCharacter::ValidWeapon(), bVar4)) &&
			((this->m_fullBodyMode == eOnFootFullBodyMode_EnterVehicleMode &&
			(CVar5 = this->m_character->GetEnteringVehicle(),
			CVar5.m_pPointer != (IVehicle *)nullptr)))) && (this->m_overlayIsBusyTimer < 1)) {
		this->m_data->m_requestedHolsterWeapon = true;
		this->CheckForOverlayDrawReloadHolster(this->m_overlayMode, true);
	}
	if ((events & 0x1fe0000) == 0) {
		return;
	}
	if ((events & 0xaa0000) == 0) goto LAB_00250298;
	pCVar6 = this->m_data;
	bVar9 = true;
	bVar4 = true;
	if ((pCVar6->m_previousDriver).m_pPointer == (ICharacter *)nullptr) {
		if (pCVar6->m_fullBodyAnimType == eAnimType_Shuffle) {
			CVar5 = this->m_character->GetEnteringVehicle();
			EVar7 = this->m_character->GetRequestedVehicleDoor();
			CVar8 = this->m_character->GetCharacterAtDoor(CVar5, EVar7);
			(pCVar6->m_previousDriver).m_pPointer = CVar8.m_pPointer;
			if (this->m_doorPart == PST_NONE) {
				CVar5 = this->m_character->GetEnteringVehicle();
				EVar7 = this->m_character->GetRequestedVehicleDoor();
				bVar4 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{CVar5.m_pPointer},EVar7,
															this->m_doorPosition, this->m_doorPart,0.5f);
				this->m_ignoreDoor = bVar4;
				goto LAB_002501bc;
			}
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
	}
	else {
	LAB_002501bc:
		bVar9 = bVar4;
		pCVar6 = this->m_data;
	}
	pIVar2 = (pCVar6->m_previousDriver).m_pPointer;
	if (((pIVar2 != (ICharacter *)nullptr) &&
			(bVar4 = pIVar2->IsDead(),
			!bVar4)) &&
		((((events & 0x20000) != 0 &&
			((((TVar3 = this->m_data->m_animDriveType, TVar3 == Generic || (TVar3 == Chopper)) ||
				(TVar3 == Motocross)) || (TVar3 == SportsBike)))) ||
			(((((events & 0x80000) != 0 && (this->m_data->m_animDriveType == SportsCar)) ||
				(((events & 0x200000) != 0 && (this->m_data->m_animDriveType == FWD)))) ||
			(((events & 0x800000) != 0 && (this->m_data->m_animDriveType == Truck)))))))) {
		this->KickOutPreviousDriver((bool)(bVar9 ^ 1));
		return;
	}
	LAB_00250298:
	if ((events & 0x1540000) != 0) {
		pCVar6 = this->m_data;
		if ((pCVar6->m_previousDriver).m_pPointer == (ICharacter *)nullptr) {
			if (pCVar6->m_fullBodyAnimType == eAnimType_Shuffle) {
				CVar5 = this->m_character->GetEnteringVehicle();
				EVar7 = this->m_character->GetRequestedVehicleDoor();
				CVar8 = this->m_character->GetCharacterAtDoor(CVar5, EVar7);
				(pCVar6->m_previousDriver).m_pPointer = CVar8.m_pPointer;
				if (this->m_doorPart == PST_NONE) {
					CVar5 = this->m_character->GetEnteringVehicle();
					EVar7 = this->m_character->GetRequestedVehicleDoor();
					bVar4 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{CVar5.m_pPointer},EVar7,
																this->m_doorPosition, this->m_doorPart,0.5f);
					this->m_ignoreDoor = bVar4;
					pCVar6 = this->m_data;
				}
				else {
					pCVar6 = this->m_data;
				}
			}
			else {
				pCVar6 = this->m_data;
			}
		}
		else {
			pCVar6 = this->m_data;
		}
		pIVar2 = (pCVar6->m_previousDriver).m_pPointer;
		if ((pIVar2 != (ICharacter *)nullptr) &&
			(bVar4 = pIVar2->IsDead(),
			bVar4)) {
			if ((((events & 0x40000) == 0) || (this->m_data->m_animDriveType != Generic)) &&
				((((events & 0x100000) == 0 || (this->m_data->m_animDriveType != SportsCar)) &&
					(((events & 0x400000) == 0 || (this->m_data->m_animDriveType != FWD)))))) {
				if (((events & 0x1000000) != 0) && (this->m_data->m_animDriveType == Truck)) {
					this->KickOutPreviousDriver(false);
				}
			}
			else {
				this->KickOutPreviousDriver(false);
			}
		}
	}
	return;
}

// 0x250460 OnFootStateMachine::HandleBikeCloseDoorEvent
void OnFootStateMachine::HandleBikeCloseDoorEvent() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal duration;
	// MAreal speed;
	// MAreal time;
  CharacterData *pCVar1;
  eAnimType fullBodyAnimType;
  IVehicle *pIVar3;
  CAutoPtr_IHandling_int_ CVar5;
  float fVar6;
  MAreal MVar7;
  MAreal MVar8;
  HAnimClip HStack_40;
  HAnimClip HStack_3c;
  HAnimClip aHStack_38 [2];
  
  HStack_40 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
  ((HAnimClip *)(&HStack_40))->GetRootTranslation();
  ((HAnimClip *)(&HStack_40))->~HAnimClip();
  pCVar1 = this->m_data;
  fullBodyAnimType = pCVar1->m_fullBodyAnimType;
  if (fullBodyAnimType == eAnimType_MountRight) {
    aHStack_38[0] = ((HAnimInstance *)(&pCVar1->m_fullBodyAnim))->GetClip(0);
    fVar6 = ((HAnimClip *)(aHStack_38))->GetDuration();
    MVar7 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClipTime(0);
    ((HAnimClip *)(aHStack_38))->~HAnimClip();
    MVar8 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
    if (0.0f < MVar8) {
      fVar6 = (fVar6 * (1.0f - MVar7)) / MVar8;
      pIVar3 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    else {
      fVar6 = 0.033333335f;
      pIVar3 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    CVar5 = (pIVar3)->GetHandling();
    ((CVar5.m_pPointer))->MsgBikeGetOn(false, fVar6);
  }
  else if ((fullBodyAnimType < eAnimType_BikeLeftPickup) && (fullBodyAnimType == eAnimType_MountLeft)) {
    HStack_3c = ((HAnimInstance *)(&pCVar1->m_fullBodyAnim))->GetClip(0);
    fVar6 = ((HAnimClip *)(&HStack_3c))->GetDuration();
    ((HAnimClip *)(&HStack_3c))->~HAnimClip();
    MVar7 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
    MVar8 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClipTime(0);
    if (0.0f < MVar7) {
      fVar6 = (fVar6 / MVar7) * (1.0f - MVar8);
    }
    else {
      fVar6 = 0.033333335f;
    }
    pIVar3 = (this->m_data->m_requestedVehicle).m_pPointer;
    CVar5 = (pIVar3)->GetHandling();
    ((CVar5.m_pPointer))->MsgBikeGetOn(true, fVar6);
  }
  return;
}

// 0x250688 OnFootStateMachine::HandleBikeOpenDoorEvent
void OnFootStateMachine::HandleBikeOpenDoorEvent() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal duration;
	// MAreal speed;
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar2;
  float fVar3;
  MAreal MVar4;
  MAreal MVar5;
  HAnimClip HStack_40;
  HAnimClip HStack_3c;
  HAnimClip HStack_38;
  HAnimClip HStack_34;
  
  HStack_40 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
  ((HAnimClip *)(&HStack_40))->GetRootTranslation();
  ((HAnimClip *)(&HStack_40))->~HAnimClip();
  switch(this->m_data->m_fullBodyAnimType) {
  case eAnimType_BikeLeftPreMount:
  case eAnimType_BikeRightPreMount:
    HStack_3c = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
    fVar3 = ((HAnimClip *)(&HStack_3c))->GetDuration();
    MVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClipTime(0);
    ((HAnimClip *)(&HStack_3c))->~HAnimClip();
    MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
    if (0.0f < MVar5) {
      fVar3 = (fVar3 * (1.0f - MVar4)) / MVar5;
      pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    else {
      fVar3 = 0.033333335f;
      pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    CVar2 = (pIVar1)->GetHandling();
    ((CVar2.m_pPointer))->MsgBikeSetLeanSide(this->m_data->m_fullBodyAnimType == eAnimType_BikeLeftPreMount, fVar3);
    break;
  case eAnimType_BikeLeftPushup:
  case eAnimType_BikeLeftPullup:
    HStack_38 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
    fVar3 = ((HAnimClip *)(&HStack_38))->GetDuration();
    MVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClipTime(0);
    ((HAnimClip *)(&HStack_38))->~HAnimClip();
    MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
    if (0.0f < MVar5) {
      fVar3 = (fVar3 * (1.0f - MVar4)) / MVar5;
      pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    else {
      fVar3 = 0.033333335f;
      pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    CVar2 = (pIVar1)->GetHandling();
    ((CVar2.m_pPointer))->MsgBikePickUp(true, fVar3);
    break;
  case eAnimType_BikeRightPushup:
  case eAnimType_BikeRightPullup:
    HStack_34 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
    fVar3 = ((HAnimClip *)(&HStack_34))->GetDuration();
    MVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClipTime(0);
    ((HAnimClip *)(&HStack_34))->~HAnimClip();
    MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
    if (0.0f < MVar5) {
      fVar3 = (fVar3 * (1.0f - MVar4)) / MVar5;
      pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    else {
      fVar3 = 0.033333335f;
      pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
    }
    CVar2 = (pIVar1)->GetHandling();
    ((CVar2.m_pPointer))->MsgBikePickUp(false, fVar3);
  default:
  }
  return;
}

// 0x250990 OnFootStateMachine::HandleEvents
void OnFootStateMachine::HandleEvents() {
	CAutoPtr_IWeapon_int_ weapon;
	IVehicle *pIVar1;
	bool bVar2;
	uint32 events;
	WeaponData *pWVar3;
	uint32 uVar4;
	CAutoPtr_IHandling_int_ CVar5;
	long lVar6;
	eOnFootFullBodyMode eVar7;

	events = ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::GetAnimationEvents();
	if (events == 0) {
		return;
	}
	if (((events & 2) != 0) &&
		(weapon.m_pPointer = (this->m_copyOfRequestedDrawWeapon).m_pPointer,
		weapon.m_pPointer != (IWeapon *)nullptr)) {
		this->m_character->CCharacter::CopyWeapon(weapon);
		pWVar3 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::GetWeaponData();
		this->m_data->m_weaponAnimType = pWVar3->m_eWeaponAnimType;
		uVar4 = _13CharacterData_s_idPropRightHand.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar4;
		this->m_currentSector = eVerticalAimType_None;
		(this->m_copyOfRequestedDrawWeapon).m_pPointer = (IWeapon *)nullptr;
	}
	if (((events & 8) != 0) && (bVar2 = this->IsHolstering(), bVar2)) {
		this->m_character->CCharacter::InvalidateWeapon();
		this->m_data->m_weaponAnimType = eWeaponAnimType_None;
		uVar4 = _13CharacterData_s_idPropNone.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar4;
		((CTarget *)((this->m_data->m_p_target).m_pPointer))->CTarget::Invalidate();
	}
	if (((events & 1) != 0) &&
		(pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer, pIVar1 != (IVehicle *)nullptr)) {
		CVar5 = (pIVar1)->GetHandling();
		lVar6 = ((CVar5.m_pPointer))->BikeGetState();
		if (lVar6 == 8) {
			this->CloseDoor(CAutoPtr_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, this->m_doorPart, false);
		}
		else {
			this->HandleBikeCloseDoorEvent();
		}
	}
	if (((events & 0x40) != 0) &&
		(pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer, pIVar1 != (IVehicle *)nullptr)) {
		CVar5 = (pIVar1)->GetHandling();
		lVar6 = ((CVar5.m_pPointer))->BikeGetState();
		if (lVar6 == 8) {
			this->OpenDoor(CAutoPtr_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, this->m_doorPart, true);
		}
		else {
			this->HandleBikeOpenDoorEvent();
		}
	}
	if ((events & 0x10) != 0) {
		bVar2 = this->IsOnFloor();
		if (bVar2) {
			eVar7 = this->m_fullBodyMode;
			if (eVar7 == eOnFootFullBodyMode_EnterVehicleMode) {
				this->m_animEnterExitArrayIndex = -1;
				eVar7 = this->m_fullBodyMode;
			}
	LAB_00250b84:
			if (eVar7 != eOnFootFullBodyMode_ExitVehicleMode) goto LAB_00250b9c;
		}
		else {
			eVar7 = this->m_fullBodyMode;
			if (eVar7 != eOnFootFullBodyMode_EnterVehicleMode) goto LAB_00250b84;
		}
		this->m_animEnterExitArrayIndex = -1;
	}
	LAB_00250b9c:
	if ((events & 0x80) == 0) goto LAB_00250bf0;
	bVar2 = this->IsOnFloor();
	if (bVar2) {
		eVar7 = this->m_fullBodyMode;
		if (eVar7 == eOnFootFullBodyMode_EnterVehicleMode) {
			this->m_animEnterExitArrayIndex = -1;
			eVar7 = this->m_fullBodyMode;
		}
	LAB_00250bd8:
		if (eVar7 != eOnFootFullBodyMode_ExitVehicleMode) goto LAB_00250bf0;
	}
	else {
		eVar7 = this->m_fullBodyMode;
		if (eVar7 != eOnFootFullBodyMode_EnterVehicleMode) goto LAB_00250bd8;
	}
	this->m_animEnterExitArrayIndex = -1;
	LAB_00250bf0:
	this->HandleVehicleEvents(events);
	return;
}

// 0x250c10 OnFootStateMachine::CancelVehicleEntranceOrExit
bool OnFootStateMachine::CancelVehicleEntranceOrExit() {
	CharacterData *pCVar2;
	bool bVar3;
	CAutoPtr_IVehicle_int_ CVar4;
	ulong uVar5;
	ulong uVar6;
	CVar4 = (this->m_character)->GetVehicle();
	bVar3 = false;
	if (CVar4.m_pPointer == (IVehicle *)nullptr) {
		CVar4 = (this->m_character)->GetEnteringVehicle();
		if (CVar4.m_pPointer == (IVehicle *)nullptr) {
			bVar3 = false;
		}
		else {
			pCVar2 = this->m_data;
			pCVar2->m_willEnter.m_drive = 0;
			pCVar2 = this->m_data;
			pCVar2->m_willEnter.m_sit = 1;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_eReason = eChangeVehicle_Undef;
			this->m_requestedDoor = EVehicleDoor_Undef;
			((CCharacter *)(this->m_character))->CCharacter::SetEnteringVehicle(CAutoPtr_IVehicle_int_{}, EVehicleDoor_Undef);
			bVar3 = true;
		}
	}
	return bVar3;
}

// 0x250cc8 OnFootStateMachine::KickOutPreviousDriver
void OnFootStateMachine::KickOutPreviousDriver(bool bDoorOpen) {
  ICharacter *pIVar1;
  bool bVar3;
  EVehicleDoor door;
  
  pIVar1 = (this->m_data->m_previousDriver).m_pPointer;
  if ((pIVar1 != (ICharacter *)0x0) && (bVar3 = (pIVar1)->IsDriving(), bVar3)) {
    pIVar1 = (this->m_data->m_previousDriver).m_pPointer;
    (pIVar1)->ExitVehicle(eChangeVehicle_ForcedExit);
    ((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::PlayCharacterSound(CAutoPtr_const_CCharacter_int_{(decltype(CAutoPtr_const_CCharacter_int_::m_pPointer))(this->m_character)}, 5);
    if (bDoorOpen) {
      pIVar1 = (this->m_data->m_previousDriver).m_pPointer;
      door = (pIVar1)->GetVehicleDoor();
      this->OpenDoor(door);
    }
  }
  return;
}

// 0x250d88 OnFootStateMachine::OpenDoor
void OnFootStateMachine::OpenDoor(EVehicleDoor door) {
	IVehicle *pIVar1;
	MAreal MVar3;
	bool bVar4;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	int32 iVar5;
	sOpenCarDoorInstruction holdOpen;
	float doorPosition;
	ePartSubType doorPart;

	doorPart = PST_NONE;
	bVar4 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer}, door, doorPosition, doorPart, 0.5f);
	if ((!bVar4) &&
		(pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer, pIVar1 != (IVehicle *)nullptr)) {
		this_00 = (pIVar1)->GetSpecification();
		iVar5 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, doorPart);
		if (iVar5 != -1) {
			MVar3 = 0.8f;
			if (doorPosition != 0.8f) {
				((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::OpenDoor(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer});
				holdOpen.msgid = eMsgOpenCarDoor;
				holdOpen.data.isslidingdoor = 0;
				holdOpen.data.fForceNonPhysical = 0;
				holdOpen.data.fForcePhysical = 0;
				holdOpen.data.fBlendToPhysics = 1;
				holdOpen.data.fBlendFromPhysics = 0;
				holdOpen.data.partID = doorPart;
				holdOpen.data.delay = -3.40282347e+38f;
				holdOpen.data.time = 0.3f;
				holdOpen.data.startangle = doorPosition;
				pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
				holdOpen.data.endangle = MVar3;
				(pIVar1)->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
			}
			holdOpen.data.isslidingdoor = 0;
			holdOpen.data.fForceNonPhysical = 0;
			holdOpen.data.fForcePhysical = 0;
			holdOpen.data.fBlendToPhysics = 1;
			holdOpen.data.fBlendFromPhysics = 0;
			holdOpen.data.partID = doorPart;
			holdOpen.data.delay = 0.3f;
			holdOpen.data.time = 1.5f;
			holdOpen.msgid = eMsgOpenCarDoor;
			pIVar1 = (this->m_data->m_requestedVehicle).m_pPointer;
			holdOpen.data.startangle = MVar3;
			holdOpen.data.endangle = MVar3;
			(pIVar1)->SendVehicleMessage(*(IVehicleMessage *)&holdOpen);
		}
	}
	return;
}

// 0x250f58 OnFootStateMachine::EnterVehicleImmediate
void OnFootStateMachine::EnterVehicleImmediate() {
	IVehicle *pIVar2;
	float fVar5;
	MAreal MVar6;
	bool bVar7;
	CAutoPtr_IVehicle_int_ CVar8;
	Type__6_7852 TVar9;
	MAv4 *offset_00;
	eCharPositionType eVar10;
	ELodHint EVar11;
	CAutoPtr_const_IVehicleSpecification_int_ CVar12;
	EFactoryType EVar13;
	CharacterData *pCVar14;
	CCharacter *pCVar16;
	uint8_t uVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	float fVar22;
	float fVar23;
	MAv4 offset;
	sSimpleInstruction_eMsgDriverEnterVehicle_ msg;

	fVar23 = 1.0f;
	fVar22 = 0.0f;
	fVar21 = 0.0f;
	fVar20 = 0.0f;
	if ((this->m_data != (CharacterData *)nullptr) &&
		(pCVar16 = this->m_character, pCVar16 != (CCharacter *)nullptr)) {
		CVar8 = (pCVar16)->GetVehicle();
		pCVar16 = this->m_character;
		if (CVar8.m_pPointer != (IVehicle *)nullptr) {
			CVar8 = (pCVar16)->GetEnteringVehicle();
			if (CVar8.m_pPointer == (IVehicle *)nullptr) {
				pCVar16 = this->m_character;
			}
			else {
				if (this->m_data->m_embarkationState == EDriverEmbarkationState_Driving) {
					this->m_character->CCharacter::ReleaseEnteringVehicle(true);
					return;
				}
				pCVar16 = this->m_character;
			}
		}
		CVar8 = (pCVar16)->GetEnteringVehicle();
		if (CVar8.m_pPointer != (IVehicle *)nullptr) {
			pCVar14 = this->m_data;
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_AttemptingToGetIn) {
				if (this->m_data->m_requestedEnterExitReason != eChangeVehicle_Undef) {
					this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
					this->m_data->m_animDriveType = None;
				}
				pCVar14 = this->m_data;
			}
			pCVar14->m_requestedEnterExitReason = eChangeVehicle_Teleport;
			pCVar14 = this->m_data;
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
				if (pCVar14->m_enterExitReason == eChangeVehicle_Undef) {
					(this->m_character)->NotifyObservers(ENotification_StartedAttemptingToGetIn, pCVar14->m_door, EDetails_None);
					pCVar14 = this->m_data;
				}
				else {
					pCVar14->m_enterExitReason = eChangeVehicle_Undef;
					pCVar14 = this->m_data;
				}
				pCVar14->m_embarkationState = EDriverEmbarkationState_AttemptingToGetIn;
				CVar8 = (this->m_character)->GetEnteringVehicle();
				CVar12 = ((CVar8.m_pPointer))->GetSpecification();
				TVar9 = VerifyVehicleDriveType(CVar12);
				this->m_data->m_animDriveType = TVar9;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_AttemptingToGetIn) {
				pCVar14->m_enterExitReason = pCVar14->m_requestedEnterExitReason;
				this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
				(this->m_character)->NotifyObservers(ENotification_StartedGettingIn, this->m_data->m_door, EDetails_None);
				this->m_data->m_embarkationState = EDriverEmbarkationState_GettingIn;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			pCVar14->m_requestedEnterExitReason = eChangeVehicle_Undef;
			this->m_data->m_enterExitReason = eChangeVehicle_None;
			pCVar14 = this->m_data;
			pCVar14->m_bAnimLinearIsWorld = true;
			pCVar14->m_bAnimateRootInWorld = true;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[0] = fVar20 - fVar20;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[1] = fVar21 - fVar21;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[2] = fVar22 - fVar22;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[3] = fVar23 - fVar23;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[0] = fVar20 - fVar20;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[1] = fVar21 - fVar21;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[2] = fVar22 - fVar22;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[3] = fVar23 - fVar23;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar20 - fVar20;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar21 - fVar21;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar22 - fVar22;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar23 - fVar23;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_eReason = eChangeVehicle_Undef;
			CVar8 = (this->m_character)->GetEnteringVehicle();
			GetSeatedOffset(CAutoPtr_const_IVehicle_int_{CVar8.m_pPointer},this->m_data->m_door, offset);
			CVar8 = (this->m_character)->GetEnteringVehicle();
			{
				// upcast (PS2: +4 to the IGetMatrix base, null stays null)
				IGetMatrix *attach = CVar8.m_pPointer;
				(this->m_data->m_piAttachMatrix).m_pPointer = attach;
			}
			pCVar14 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar14->m_v4AttachOffset).m_Vector)[i] = AP_F4(offset.m_Vector)[i];
			}
			MVar6 = -3.40282347e+38f;
			pCVar14 = this->m_data;
			fVar19 = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[3];
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[0] = fVar20 + 0.0f;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[1] = fVar21 + 0.0f;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[2] = fVar22 + 0.0f;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[3] = fVar19;
			pCVar14 = this->m_data;
			fVar19 = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[1];
			fVar18 = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[2];
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[0] = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[0];
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[1] = fVar19;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[2] = fVar18;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[3] = fVar23 * 0.0f;
			this->m_data->m_fRootTimer = 0.0f;
			this->m_data->m_fRootDuration = MVar6;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[0] = fVar20 * fVar20;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[1] = fVar21 * fVar21;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[2] = fVar22 * fVar22;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[3] = fVar23 * fVar23;
			pCVar14 = this->m_data;
			fVar19 = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[1];
			fVar18 = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[2];
			fVar5 = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[3];
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[0];
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar19;
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar18;
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar5;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[0] = fVar20 * fVar20;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[1] = fVar21 * fVar21;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[2] = fVar22 * fVar22;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[3] = fVar23 * fVar23;
			pCVar14 = this->m_data;
			fVar20 = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[1];
			fVar21 = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[2];
			fVar22 = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[3];
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[0];
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[1] = fVar20;
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[2] = fVar21;
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[3] = fVar22;
			if (this->m_data->m_embarkationState == EDriverEmbarkationState_GettingIn) {
				CVar8 = (this->m_character)->GetEnteringVehicle();
				this->m_character->CCharacter::SetVehicle(CVar8);
				this->m_character->CCharacter::ReleaseEnteringVehicle(true);
				pCVar14 = this->m_data;
			}
			else {
				this->m_character->CCharacter::RemoveCharacterFromVehicle();
				this->m_character->CCharacter::ReleaseVehicle(true);
				CVar8 = (this->m_character)->GetEnteringVehicle();
				this->m_character->CCharacter::SetVehicle(CVar8);
				this->m_character->CCharacter::ReleaseEnteringVehicle(true);
				pCVar14 = this->m_data;
			}
			((CCharacterLineOfSight *)(&pCVar14->m_cLineOfSight))->CCharacterLineOfSight::Initialise(0.40142575f);
			offset_00 = &CharacterData::VehicleToShootOffset(this->m_data->m_animDriveType,this->m_data->m_animPositionType);
			this->m_character->CCharacter::SetShootPositionOffset(*offset_00);
			(this->m_data->m_previousDriver).m_pPointer = (ICharacter *)nullptr;
			eVar10 = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
			this->m_data->m_animPositionType = eVar10;
			pIVar2 = (this->m_data->m_vehicle).m_pPointer;
			if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
				(pIVar2)->SetDriver(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
				msg.msgid = eMsgDriverEnterVehicle;
				pIVar2 = (this->m_data->m_vehicle).m_pPointer;
				(pIVar2)->SendVehicleMessage(*(IVehicleMessage *)&msg);
				pCVar14 = this->m_data;
			}
			else {
				(pIVar2)->AddPassenger(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
				pCVar14 = this->m_data;
			}
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_GettingIn) {
				uVar17 = pCVar14->m_animPositionType != eCharPositionType_Driver;
			}
			else {
				uVar17 = 3;
				if (pCVar14->m_animPositionType == eCharPositionType_Driver) {
					uVar17 = 2;
				}
			}
			this->m_data->m_embarkationState = EDriverEmbarkationState_Driving;
			(this->m_character)->NotifyObservers(ENotification_InVehicle, this->m_data->m_door, (EDetails)uVar17);
			pCVar14 = this->m_data;
			if (pCVar14->m_eRoleInLife == eCharacterRole_Player) {
				pCVar14->m_eLodHint = ELodHint_AlwaysHigh;
			}
			else {
				pIVar2 = (pCVar14->m_vehicle).m_pPointer;
				EVar11 = (pIVar2)->GetLodHint();
				pCVar14->m_eLodHint = EVar11;
			}
			bVar7 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_overlayAnim);
				this->m_data->m_overlayAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_additiveAnim);
				this->m_data->m_additiveAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_breatheAdditiveAnim);
				this->m_data->m_breatheAdditiveAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_turnAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_turnAdditiveAnim);
				this->m_data->m_turnAdditiveAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			((HAnimControl *)((pCVar14->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(0, 1.0f);
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, 1.0f);
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(3, 1.0f);
			bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{(this->m_data->m_vehicle).m_pPointer},this->m_data->m_door,
														this->m_doorPosition, this->m_doorPart,1.0f);
			this->m_ignoreDoor = bVar7;
			if (!bVar7) {
				this->CloseDoor(this->m_data->m_vehicle, this->m_doorPart, false);
			}
			this->m_doorPart = PST_NONE;
			this->m_ignoreDoor = true;
			this->m_doorPosition = 0.0f;
			pIVar2 = (this->m_data->m_vehicle).m_pPointer;
			CVar12 = (pIVar2)->GetSpecification();
			EVar13 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar12.m_pPointer))->CVehicleSpecification::GetHandlingType();
			if (EVar13 == EFactoryType_Bike_Handling) {
				((OnBikeStateMachine *)(&this->m_data->m_onBikeStateMachine))->OnBikeStateMachine::EnteredVehicle(true);
			}
			else {
				((InCarStateMachine *)(&this->m_data->m_inCarStateMachine))->InCarStateMachine::EnteredVehicle(false, true);
			}
			this->SetMode(eOnFootFullBodyMode_NULLMode);
			this->SetOverlayMode(eOnFootOverlayMode_NULLMode);
		}
	}
	return;
}

// 0x2516b0 OnFootStateMachine::StepFullBodyMode
void OnFootStateMachine::StepFullBodyMode() {
	switch(this->m_fullBodyMode) {
	case eOnFootFullBodyMode_IdleMode:
		this->IdleMode();
		break;
	case eOnFootFullBodyMode_DeadStartMode:
		this->DeadStartMode();
		break;
	case eOnFootFullBodyMode_DeadEndMode:
		this->DeadEndMode();
		break;
	case eOnFootFullBodyMode_DeadFinnishedMode:
		this->DeadFinnishedMode();
		break;
	case eOnFootFullBodyMode_WalkMode:
		this->WalkMode();
		break;
	case eOnFootFullBodyMode_CrouchMode:
		this->CrouchMode();
		break;
	case eOnFootFullBodyMode_CrouchBreathingMode:
		this->CrouchBreathingMode();
		break;
	case eOnFootFullBodyMode_CrouchStandMode:
		this->CrouchStandMode();
		break;
	case eOnFootFullBodyMode_CrouchWalkMode:
		this->CrouchWalkMode();
		break;
	case eOnFootFullBodyMode_CrouchTurnMode:
		this->CrouchTurnMode();
		break;
	case eOnFootFullBodyMode_StrafeStandMode:
		this->StrafeStandMode();
		break;
	case eOnFootFullBodyMode_StrafeMode:
		this->StrafeMode();
		break;
	case eOnFootFullBodyMode_EnterVehicleMode:
		this->EnterVehicleMode();
		break;
	case eOnFootFullBodyMode_EnterWalkMode:
		this->EnterWalkMode();
		break;
	case eOnFootFullBodyMode_DrawWeaponMode:
		this->DrawWeaponMode();
		break;
	case eOnFootFullBodyMode_HolsterWeaponMode:
		this->HolsterWeaponMode();
		break;
	case eOnFootFullBodyMode_ExitVehicleMode:
		this->ExitVehicleMode();
		break;
	case eOnFootFullBodyMode_BikeCrashWaitLandMode:
		this->BikeCrashWaitLandMode();
		break;
	case eOnFootFullBodyMode_BikeDieMode:
		this->BikeDieMode();
		break;
	case eOnFootFullBodyMode_BikeHijackMode:
		this->BikeHijackMode();
		break;
	case eOnFootFullBodyMode_BikeHijackWaitLandMode:
		this->BikeHijackWaitLandMode();
		break;
	case eOnFootFullBodyMode_BailMode:
		this->BailMode();
		break;
	case eOnFootFullBodyMode_BailFallMode:
		this->BailFallMode();
		break;
	case eOnFootFullBodyMode_BailWaitLandMode:
		this->BailWaitLandMode();
		break;
	case eOnFootFullBodyMode_BailWaitTumbleMode:
		this->BailWaitTumbleMode();
		break;
	case eOnFootFullBodyMode_BailWaitGetUpMode:
		this->BailWaitGetUpMode();
		break;
	case eOnFootFullBodyMode_VerticalFallWaitLandMode:
		this->VerticalFallWaitLandMode();
		break;
	case eOnFootFullBodyMode_VerticalFallGetUpMode:
		this->VerticalFallGetUpMode();
		break;
	case eOnFootFullBodyMode_SlideMode:
		this->SlideMode();
		break;
	case eOnFootFullBodyMode_HitByCarMode:
		this->HitByCarMode();
		break;
	case eOnFootFullBodyMode_HitByCar2Mode:
		this->HitByCar2Mode();
		break;
	case eOnFootFullBodyMode_HitByCarGetUpMode:
		this->HitByCarGetUpMode();
		break;
	case eOnFootFullBodyMode_MeleeMode:
		this->MeleeMode();
		break;
	case eOnFootFullBodyMode_ReceiveMeleeMode:
		this->ReceiveMeleeMode();
		break;
	case eOnFootFullBodyMode_ReceiveMeleeStayDownMode:
		this->ReceiveMeleeStayDownMode();
		break;
	case eOnFootFullBodyMode_ReceiveMeleeGetUpMode:
		this->ReceiveMeleeGetUpMode();
		break;
	case eOnFootFullBodyMode_GetOutWayMode:
		this->GetOutWayMode();
		break;
	case eOnFootFullBodyMode_ArrestedMode:
		this->ArrestedMode();
		break;
	case eOnFootFullBodyMode_PlayMissionAnimationMode:
		this->PlayMissionAnimationMode();
		break;
	case eOnFootFullBodyMode_ExitMissionTruckMode:
		this->ExitMissionTruckMode();
		break;
	case eOnFootFullBodyMode_ExitMissionTruck2Mode:
		this->ExitMissionTruck2Mode();
		break;
	case eOnFootFullBodyMode_ExitMissionTruckWalkMode:
		this->ExitMissionTruckWalkMode();
		break;
	case eOnFootFullBodyMode_DryOffMode:
		this->DryOffMode();
		break;
	default:
		Pint("Unknown full body mode %d");
	case eOnFootFullBodyMode_NULLMode:
	}
	return;
}

// 0x2519b0 OnFootStateMachine::StepAdditiveAnim
void OnFootStateMachine::StepAdditiveAnim() {
	void *this_00;
	unsigned __int128 auVar2;
	MAv4 MVar3;
	int i;
	float r;

	auVar2 = (unsigned __int128)0x0;
	if (this->m_data->m_health != 0.0f) {
		if (0 < this->m_additiveTimer) {
			this->m_additiveTimer = this->m_additiveTimer + -1;
		}
		if (this->m_data->m_requestedBeenShot != false) {
			r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
			i = (int)(r * 2.5f);
			if (i == this->m_lastHitAnimIndexPlayed) {
				i = (i + 1) % 2;
			}
			this->m_lastHitAnimIndexPlayed = i;
			r = this->PlayAdditiveAnim(HitAnims[i]);
			this->m_additiveTimer = (int)(r * 30.0f);
			this_00 = _7hamster_g_aSingletons[0x60];
			MVar3 = (this->m_character)->GetPosition();
			((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Shot(MVar3);
		}
	}
	return;
}

// 0x251ab8 OnFootStateMachine::PlayOverlayAnim
float OnFootStateMachine::PlayOverlayAnim(eAnimType anim, bool terminal, bool useBlendInTime) {
	HAnimControl *id;
	void *this_00;
	bool bVar1;
	uint32 hash_code;
	CharacterData *pCVar2;
	float fVar3;
	HAnimClip clip;
	uint8_t auStack_70 [16];
	AnimLib__Id IStack_60;
	HAnimClip HStack_5c;
	AnimLib__Id aIStack_58 [2];

	fVar3 = -1.0f;
	if (!useBlendInTime) {
		fVar3 = 0.0f;
	}
	pCVar2 = this->m_data;
	hash_code = GetBestHashCode(pCVar2->m_characterAnimationType,pCVar2->m_skinGenericAnimType,
															pCVar2->m_animDriveType,pCVar2->m_weaponAnimType,
															eCharPositionType_GenericPosition,anim,true);
	bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_overlayAnim);
	}
	this_00 = _7hamster_g_aSingletons[0x1a];
	if (terminal) {
		new ((void *)(&IStack_60)) AnimLib__Id(hash_code);
		clip = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_60);
		((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
		fVar3 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
		HStack_5c.m_piClipIndex = clip.m_piClipIndex;
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::PlayTerminalAnimation(clip, 1, 1.0f, 0.0f);
		((HAnimClip *)(&HStack_5c))->~HAnimClip();
		(&this->m_data->m_overlayAnim)->__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		((HAnimClip *)(&clip))->~HAnimClip();
		pCVar2 = this->m_data;
	}
	else {
		pCVar2 = this->m_data;
		id = (pCVar2->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_58)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_58), 1, fVar3);
			(pCVar2->m_overlayAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_58))->~AnimLib__Id();
		clip = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::GetClip(0);
		fVar3 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
		((HAnimClip *)(&clip))->~HAnimClip();
		pCVar2 = this->m_data;
	}
	pCVar2->m_overlayAnimType = anim;
	return fVar3;
}

// 0x251ca0 OnFootStateMachine::SetVelocityFromAnim
void OnFootStateMachine::SetVelocityFromAnim(bool bWorld, bool bForward) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  MAv4 rootTranslation;
  CharacterData *pCVar2;
  float fVar3;
  MAreal playbackSpeed;
  float fVar5;
  float fVar6;
  float animLinearVelocity_y;
  float animLinearVelocity_z;
  float fVar9;
  float animLinearVelocity_w;
  float m4Matrix_y;
  float m4Matrix_z;
  float m4Matrix_w;
  float m4Matrix_y2;
  float m4Matrix_z2;
  float m4Matrix_w2;
  float m4Matrix_y3;
  float m4Matrix_z3;
  float m4Matrix_w3;
  HAnimClip HStack_50;
  HAnimClip aHStack_4c [3];
  
  pCVar2 = this->m_data;
  HStack_50 = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->GetClip(0);
  rootTranslation = ((HAnimClip *)(&HStack_50))->GetRootTranslation();
  AP_COPY4((pCVar2->m_animLinearVelocity).m_Vector, rootTranslation.m_Vector);
  ((HAnimClip *)(&HStack_50))->~HAnimClip();
  if (bForward) {
    pCVar2 = this->m_data;
  }
  else {
    pCVar2 = this->m_data;
    fVar3 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
    fVar5 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
    fVar6 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
    AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] * -1.0f, fVar3 * -1.0f, fVar5 * -1.0f, fVar6 * -1.0f);
    pCVar2 = this->m_data;
  }
  aHStack_4c[0] = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->GetClip(0);
  fVar3 = ((HAnimClip *)(aHStack_4c))->GetDuration();
  playbackSpeed = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
  pCVar2 = this->m_data;
  fVar5 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
  fVar6 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
  fVar9 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
  fVar3 = 1.0f / ((fVar3 / playbackSpeed) * 30.0f);
  AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] * fVar3, fVar5 * fVar3, fVar6 * fVar3, fVar9 * fVar3);
  ((HAnimClip *)(aHStack_4c))->~HAnimClip();
  this->m_data->m_bAnimLinearIsWorld = bWorld;
  if (bWorld) {
    pCVar2 = this->m_data;
    fVar9 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0];
    animLinearVelocity_y = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
    animLinearVelocity_z = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
    animLinearVelocity_w = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
    m4Matrix_y3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[1];
    m4Matrix_z3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[2];
    m4Matrix_w3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[3];
    m4Matrix_y2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[1];
    m4Matrix_z2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[2];
    m4Matrix_w2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[3];
    m4Matrix_y = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[1];
    m4Matrix_z = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[2];
    m4Matrix_w = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[3];
    fVar3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[1];
    fVar5 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[2];
    fVar6 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[3];
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] =
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[0] * fVar9 +
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[0] * animLinearVelocity_y +
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[0] * animLinearVelocity_z +
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[0] * animLinearVelocity_w;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1] =
         m4Matrix_y3 * fVar9 + m4Matrix_y2 * animLinearVelocity_y + m4Matrix_y * animLinearVelocity_z + fVar3 * animLinearVelocity_w;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2] =
         m4Matrix_z3 * fVar9 + m4Matrix_z2 * animLinearVelocity_y + m4Matrix_z * animLinearVelocity_z + fVar5 * animLinearVelocity_w;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3] =
         m4Matrix_w3 * fVar9 + m4Matrix_w2 * animLinearVelocity_y + m4Matrix_w * animLinearVelocity_z + fVar6 * animLinearVelocity_w;
  }
  return;
}

// 0x251df0 OnFootStateMachine::SetRotationFromAnim
void OnFootStateMachine::SetRotationFromAnim() {
	MAq MVar1;
	MAreal MVar2;
	float angle;
	MAreal MVar4;
	MAm3 result;
	HAnimClip aHStack_60 [4];
	MAq MStack_50;
	HAnimClip aHStack_40 [4];

	aHStack_60[0] = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
	MVar1 = ((HAnimClip *)(aHStack_60))->HAnimClip::GetRootRotation();
	for (int i = 0; i < 4; i++) {
		AP_F4(MStack_50.m_Quaternion)[i] = AP_F4(MVar1.m_Quaternion)[i];
	}
	result = MStack_50;
	((HAnimClip *)(aHStack_60))->~HAnimClip();
	MVar2 = maATan2(AP_F4(result.m_Matrix.col[2])[0],AP_F4(result.m_Matrix.col[2])[2]);
	aHStack_40[0] = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
	angle = ((HAnimClip *)(aHStack_40))->HAnimClip::GetDuration();
	MVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetPlaybackSpeed();
	((HAnimClip *)(aHStack_40))->~HAnimClip();
	this->m_data->m_animLinearRotationY = MVar2 / (angle / MVar4);
	return;
}

// 0x251ee8 OnFootStateMachine::SetVelocityFromAnimWithOffset
void OnFootStateMachine::SetVelocityFromAnimWithOffset(MAv4ref v4Offset, bool bWorld, bool bForward) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fDuration;
	// MAreal dummy;
	// MAreal s;
  MAv4 rootTranslation;
  CharacterData *pCVar2;
  float fVar3;
  MAreal playbackSpeed;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float animLinearVelocity_z;
  float animLinearVelocity_w;
  float m4Matrix_y;
  float m4Matrix_z;
  float m4Matrix_w;
  float m4Matrix_y2;
  float m4Matrix_z2;
  float m4Matrix_w2;
  float m4Matrix_y3;
  float m4Matrix_z3;
  float m4Matrix_w3;
  HAnimClip HStack_60;
  HAnimClip aHStack_5c [3];
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  
  fStack_50 = AP_F4(v4Offset.m_Vector)[0];
  fStack_4c = AP_F4(v4Offset.m_Vector)[1];
  fStack_48 = AP_F4(v4Offset.m_Vector)[2];
  fStack_44 = AP_F4(v4Offset.m_Vector)[3];
  fVar5 = 0.0f;
  HStack_60 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
  fVar3 = ((HAnimClip *)(&HStack_60))->GetDuration();
  playbackSpeed = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
  ((HAnimClip *)(&HStack_60))->~HAnimClip();
  pCVar2 = this->m_data;
  aHStack_5c[0] = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->GetClip(0);
  rootTranslation = ((HAnimClip *)(aHStack_5c))->GetRootTranslation();
  AP_COPY4((pCVar2->m_animLinearVelocity).m_Vector, rootTranslation.m_Vector);
  ((HAnimClip *)(aHStack_5c))->~HAnimClip();
  pCVar2 = this->m_data;
  if (!bForward) {
    fVar6 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
    fVar7 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
    fVar8 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
    AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] * -1.0f, fVar6 * -1.0f, fVar7 * -1.0f, fVar8 * -1.0f);
    pCVar2 = this->m_data;
  }
  fVar6 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
  fVar7 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
  fVar8 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] =
       AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] + fStack_50;
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1] = fVar6 + fStack_4c;
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2] = fVar7 + fStack_48;
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3] = fVar8 + fStack_44;
  fVar3 = 1.0f / ((fVar3 / playbackSpeed) * 30.0f);
  pCVar2 = this->m_data;
  fVar6 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
  fVar7 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
  fVar8 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
  AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] * fVar3, fVar6 * fVar3, fVar7 * fVar3, fVar8 * fVar3);
  pCVar2 = this->m_data;
  fVar3 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
  fVar6 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
  AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0], fVar3, fVar6, fVar5 - fVar5);
  this->m_data->m_bAnimLinearIsWorld = bWorld;
  if (bWorld) {
    pCVar2 = this->m_data;
    fVar7 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0];
    fVar8 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
    animLinearVelocity_z = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
    animLinearVelocity_w = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
    m4Matrix_y3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[1];
    m4Matrix_z3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[2];
    m4Matrix_w3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[3];
    m4Matrix_y2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[1];
    m4Matrix_z2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[2];
    m4Matrix_w2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[3];
    m4Matrix_y = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[1];
    m4Matrix_z = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[2];
    m4Matrix_w = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[3];
    fVar3 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[1];
    fVar5 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[2];
    fVar6 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[3];
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] =
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[0] * fVar7 +
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[0] * fVar8 +
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[0] * animLinearVelocity_z +
         AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[0] * animLinearVelocity_w;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1] =
         m4Matrix_y3 * fVar7 + m4Matrix_y2 * fVar8 + m4Matrix_y * animLinearVelocity_z + fVar3 * animLinearVelocity_w;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2] =
         m4Matrix_z3 * fVar7 + m4Matrix_z2 * fVar8 + m4Matrix_z * animLinearVelocity_z + fVar5 * animLinearVelocity_w;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3] =
         m4Matrix_w3 * fVar7 + m4Matrix_w2 * fVar8 + m4Matrix_w * animLinearVelocity_z + fVar6 * animLinearVelocity_w;
  }
  return;
}

// 0x252060 OnFootStateMachine::PlayAdditiveAnim
float OnFootStateMachine::PlayAdditiveAnim(eAnimType anim) {
	// locals in the PS2 build (incl. inlined callees):
	// float duration;
	// uint32 hash;
	// struct HAnimClip clip;
  CharacterData *pCVar1;
  void *this_00;
  bool bVar2;
  uint32 hash_code;
  float duration;
  HAnimClip clip;
  HAnimClip clip__s8;
  AnimLib__Id IStack_4c;
  AnimLib__CAnimClipIndex *pCStack_48;
  
  duration = 1.0f;
  pCVar1 = this->m_data;
  hash_code = GetBestHashCode(pCVar1->m_characterAnimationType,pCVar1->m_skinGenericAnimType, pCVar1->m_animDriveType,pCVar1->m_weaponAnimType, pCVar1->m_animPositionType,anim,true);
  bVar2 = (&this->m_data->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar2) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_additiveAnim);
    this->m_data->m_additiveAnimType = eAnimType_None;
  }
  this_00 = _7hamster_g_aSingletons[0x1a];
  new ((void *)(&IStack_4c)) AnimLib__Id(hash_code);
  clip = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_4c);
  ((AnimLib__Id *)(&IStack_4c))->~AnimLib__Id();
  bVar2 = (&clip)->__ne__9HAnimClipPOQ29HAnimClip8NullType_i();
  if (bVar2) {
    duration = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
    (&this->m_data->m_additiveAnim)->__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    this->m_data->m_additiveAnimType = anim;
    pCStack_48 = clip.m_piClipIndex;
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::PlayTerminalAnimation(clip, 2, 1.0f, 0.0f);
    ((HAnimClip *)(&clip__s8))->~HAnimClip();
  }
  ((HAnimClip *)(&clip))->~HAnimClip();
  return duration;
}

// 0x2521c0 OnFootStateMachine::PlayTurnAdditiveAnim
float OnFootStateMachine::PlayTurnAdditiveAnim(eAnimType anim) {
	CharacterData *pCVar1;
	HAnimControl *id;
	void *this_00;
	bool bVar2;
	uint32 hash_code;
	float duration;
	HAnimClip clip;
	uint8_t auStack_70 [16];
	AnimLib__Id IStack_60;
	AnimLib__Id aIStack_5c [3];

	duration = 1.0f;
	pCVar1 = this->m_data;
	hash_code = GetBestHashCode(pCVar1->m_characterAnimationType,pCVar1->m_skinGenericAnimType,
															pCVar1->m_animDriveType,pCVar1->m_weaponAnimType,
															pCVar1->m_animPositionType,anim,true);
	bVar2 = (&this->m_data->m_turnAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_turnAdditiveAnim);
		this->m_data->m_turnAdditiveAnimType = eAnimType_None;
	}
	this_00 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_60)) AnimLib__Id(hash_code);
	clip = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_60);
	((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
	bVar2 = (&clip)->__ne__9HAnimClipPOQ29HAnimClip8NullType_i();
	if (bVar2) {
		duration = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
		pCVar1 = this->m_data;
		id = (pCVar1->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_5c)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_5c), 3, -1.0f);
			(pCVar1->m_turnAdditiveAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_5c))->~AnimLib__Id();
		this->m_data->m_turnAdditiveAnimType = anim;
	}
	((HAnimClip *)(&clip))->~HAnimClip();
	return duration;
}

// 0x252348 OnFootStateMachine::SetIdleMode
void OnFootStateMachine::SetIdleMode(bool bReset) {
	HAnimControl *pHVar1;
	bool bVar2;
	uint32 hash;
	eAnimType eVar4;
	CharacterData *pCVar5;
	float fVar6;
	AnimLib__Id IStack_50;
	AnimLib__Id aIStack_4c [3];

	this->ForceUpright();
	pCVar5 = this->m_data;
	if (((pCVar5->m_weaponAnimType == eWeaponAnimType_None) ||
			(pCVar5->m_overlayAnimType == eAnimType_HolsterGun)) ||
		(pCVar5->m_overlayAnimType == eAnimType_HolsterMinigun)) {
		fVar6 = 0.0f;
		pCVar5 = this->m_data;
		if (!bReset) {
			fVar6 = -1.0f;
		}
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_Breathing,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_50)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, fVar6);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_50))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_Breathing;
		}
	}
	else {
		fVar6 = 0.0f;
		if (!bReset) {
			fVar6 = -1.0f;
		}
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_GunOutBreathing,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_4c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_4c), 0, fVar6);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_4c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_GunOutBreathing;
		}
	}
	pCVar5->m_fullBodyAnimType = eVar4;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	this->m_idleWeaponAnimType = this->m_data->m_weaponAnimType;
	fVar6 = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	this->m_timer0 = (int)(fVar6 * 150.0f) + 0x1c2;
	if (this->m_data->m_weaponAnimType != eWeaponAnimType_None) {
		this->m_timer0 = (int)(fVar6 * 150.0f) + 0x2ee;
	}
	this->m_fullBodyMode = eOnFootFullBodyMode_IdleMode;
	return;
}

// 0x2525e0 OnFootStateMachine::IdleMode
void OnFootStateMachine::IdleMode() {
	char cVar1;
	short sVar2;
	IWeapon *pIVar3;
	eOnFootOverlayMode eVar5;
	CCharacter *pCVar6;
	unsigned __int128 auVar9;
	uint64_t uVar10;
	void *pvVar11;
	unsigned __int128 auVar12;
	bool bodySnatchersCheatEnabled;
	CharacterData *pCVar14;
	WeaponData *pWVar15;
	int iVar16;
	ICharacter *pIVar17;
	ECharacterType EVar18;
	ECharacterType EVar19;
	eAnimCondition eCondition;
	ECharacterRoles eRole;
	CAutoPtr_IWeapon_int_ weapon;
	uint32_t uVar20;
	float r;
	MAreal fHeading;
	MAreal health;
	__vtbl_ptr_type *ap_Stack_100 [4];
	CAutoPtr_IModelContainer_int_ CStack_f0;
	link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *plStack_ec;
	link_CParticleEffectInstance_ri__chain__impl__DefaultGroupId_ *plStack_e8;
	a4 aStack_e4;
	a4 aStack_e0;
	a4 aaStack_dc [3];
	uint8_t auStack_d0 [64];
	MAv4 MStack_90;
	MAv4 characterVelocity;

	auVar12 = (unsigned __int128)0x0;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	bodySnatchersCheatEnabled = this->m_character->CCharacter::ShouldPlayNewMissionAnimations();
	if (bodySnatchersCheatEnabled) {
		this->SetIdleOverlayMode();
		this->m_data->m_animLinearRotationY = 0.0f;
		this->m_fullBodyMode = eOnFootFullBodyMode_PlayMissionAnimationMode;
		this->PlayMissionAnimationMode();
		return;
	}
	pCVar14 = this->m_data;
	if (pCVar14->m_requestedExitVehicle == false) {
		cVar1 = pCVar14->m_useStrafing;
	}
	else {
		if (pCVar14->m_onMissionTruck != false) {
			this->SetExitMissionTruckMode();
			return;
		}
		cVar1 = pCVar14->m_useStrafing;
	}
	if (cVar1 == '\0') {
		pCVar14 = this->m_data;
	}
	else {
		bodySnatchersCheatEnabled = this->m_character->CCharacter::ValidWeapon();
		if (bodySnatchersCheatEnabled) {
			this->SetStrafeStandMode();
			return;
		}
		pCVar14 = this->m_data;
	}
	if ((((pCVar14->m_requestedDrawWeapon).m_pPointer != (IWeapon *)nullptr) &&
			(this->m_overlayIsBusyTimer == 0)) &&
		((bodySnatchersCheatEnabled = this->m_character->CCharacter::ValidWeapon(), !bodySnatchersCheatEnabled ||
			(pIVar3 = (this->m_data->m_requestedDrawWeapon).m_pPointer, pWVar15 = pIVar3->GetWeaponData(),
			pWVar15->m_eWeaponAnimType != this->m_data->m_weaponAnimType)))) {
		this->SetDrawWeaponMode();
		return;
	}
	bodySnatchersCheatEnabled = this->m_character->CCharacter::ValidWeapon();
	pCVar14 = this->m_data;
	if (bodySnatchersCheatEnabled) {
		if (pCVar14->m_requestedHolsterWeapon != false) {
			iVar16 = this->m_overlayIsBusyTimer;
	LAB_0025273c:
			if (iVar16 == 0) {
				this->SetHolsterWeaponMode();
				return;
			}
			pCVar14 = this->m_data;
			goto LAB_00252754;
		}
		if (pCVar14->m_allowShooting == false) {
			iVar16 = this->m_overlayIsBusyTimer;
			goto LAB_0025273c;
		}
		cVar1 = pCVar14->m_requestedEnterVehicle;
	}
	else {
	LAB_00252754:
		cVar1 = pCVar14->m_requestedEnterVehicle;
	}
	if (cVar1 != '\0') {
		this->SetEnterVehicleMode();
		return;
	}
	if (pCVar14->m_crouchRequested != false) {
		this->SetCrouchMode();
		return;
	}
	if ((pCVar14->m_requestedGetOutOfTheWayLeft != false) ||
		(pCVar14->m_requestedGetOutOfTheWayRight != false)) {
		this->SetGetOutWayMode();
		return;
	}
	bodySnatchersCheatEnabled = this->CheckToDoMeleeAttack();
	if (bodySnatchersCheatEnabled) {
		eVar5 = this->m_overlayMode;
	LAB_002527d4:
		if (eVar5 == eOnFootOverlayMode_IdleAnimationMode) {
			this->SetIdleOverlayMode();
		}
		this->SetMeleeMode();
		return;
	}
	bodySnatchersCheatEnabled = this->CheckMeleeRequested(true);
	if (bodySnatchersCheatEnabled) {
		eVar5 = this->m_overlayMode;
		goto LAB_002527d4;
	}
	this->CheckShootWeapon();
	bodySnatchersCheatEnabled = this->CheckForMovement();
	if (bodySnatchersCheatEnabled) {
		return;
	}
	if (this->m_idleWeaponAnimType != this->m_data->m_weaponAnimType) {
		this->SetIdleMode(false);
		return;
	}
	if (0 < this->m_timer0) {
		this->m_timer0 = this->m_timer0 + -1;
	}
	if (this->m_timer0 == 0) {
		r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
		this->m_timer0 = (int)(r * 150.0f) + 0x1c2;
		if (this->m_data->m_weaponAnimType != eWeaponAnimType_None) {
			this->m_timer0 = (int)(r * 150.0f) + 0x2ee;
		}
		if ((((this->m_additiveTimer == 0) && (this->m_overlayIsBusyTimer == 0)) &&
				(this->m_data->m_requestedShootWeapon == false)) &&
			((bodySnatchersCheatEnabled = (&this->m_data->m_overlayAnim)->__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i(),
				bodySnatchersCheatEnabled || (bodySnatchersCheatEnabled = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::IsFinished(), bodySnatchersCheatEnabled)))) {
			this->m_overlayRequests = eOnFootOverlayRequests_IdleAnimation;
		}
	}
	// the function-local static lives in the game's globals (0x479128, guard 0x479130), initialised on first use
	// right after the cheat query (asm 0x2528f0)
	const bool bodySnatchersActive = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->IsCheatActive(eCheat_BodySnatchers);
	PARTICLE_EFFECT_HANDLE &bodySnatchersParticleEffect = OnFootStateMachine__IdleMode__bodySnatchersParticleEffect;
	if (OnFootStateMachine__IdleMode__bodySnatchersParticleEffect__guard == 0) {
		OnFootStateMachine__IdleMode__bodySnatchersParticleEffect__guard = 1;
		bodySnatchersParticleEffect.m_pEffect = nullptr;
		bodySnatchersParticleEffect.m_uiEffectIssueNum = 0;
	}
	if (!bodySnatchersActive) {
		return;
	}
	r = this->m_bodySnatchersCheatCounter;
	if (r == 30.0f) {
		ICharacter *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayerCharacter();
		CCharacter *target = (this->m_characterToTakeOver).m_pPointer;
		bool takeOver = true;
		if (player->GetCharacterType() == target->GetCharacterType() &&
			this->m_data->m_materialSubstance == (this->m_characterToTakeOver.m_pPointer->m_data).m_materialSubstance) {
			takeOver = false;
		}
		if (takeOver) {
			ECharacterType oldCharacterType = player->GetCharacterType();
			MAv4 characterVelocity = player->GetVelocity();
			((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->InstanceCreated(this->m_characterToTakeOver.m_pPointer->GetCharacterType());
			MAv4 position = player->GetPosition();
			MAreal heading = player->GetHeading();
			ECharacterType newType = this->m_characterToTakeOver.m_pPointer->GetCharacterType();
			eAnimCondition condition = player->GetAnimationCondition();
			ECharacterRoles role = player->GetRole();
			bool strafe = player->IsStrafing();
			CAutoPtr_IWeapon_int_ weapon = player->GetWeapon__c();
			float health = player->GetHealth();
			player->Reset(position, heading, newType, (EnumAnimCondition)condition, role, &characterVelocity, strafe, weapon,
						  (MAv4 *)nullptr, CAutoPtr_ICharacter_int_{}, false, health, false);
			(static_cast<CCharacter *>(player)->m_data).m_materialSubstance =
				(this->m_characterToTakeOver.m_pPointer->m_data).m_materialSubstance;
			((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->InstanceDestroyed(oldCharacterType);
			{
				wipe__fade_from_colour wipe;
				AP_SET4(wipe.m_colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
				wipe.m_duration = 0.2f;
				wipe.m_bAdditive = true;
				((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(wipe, EAddWipe_Replace, true);
			}
			MAm4 playerMatrix = player->GetMatrix();
			bodySnatchersParticleEffect =
				((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->AddOneShotParticleEffect((Type)0x168d0aa6, playerMatrix);
			((CGunSoundManager *)(_7hamster_g_aSingletons[99]))->Gunshot(player->GetPosition(), eWeapon70_Grenade);
		}
		r = this->m_bodySnatchersCheatCounter;
		(this->m_characterToTakeOver).m_pPointer = (CCharacter *)nullptr;
		this->m_bodySnatchersCheatCounter = r - 1.0f;
		return;
	}
	if (r == 1.0f) {
		bool alive = false;
		if (bodySnatchersParticleEffect.m_pEffect != (CParticleEffectInstance *)nullptr) {
			alive = bodySnatchersParticleEffect.m_pEffect->GetIssueNum() == bodySnatchersParticleEffect.m_uiEffectIssueNum;
		}
		if (alive) {
			((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->EndParticleEffect(bodySnatchersParticleEffect);
		}
		this->m_bodySnatchersCheatCounter = 0.0f;
		return;
	}
	if (1.0f < r) {
		this->m_bodySnatchersCheatCounter = r - 1.0f;
	}
}

// 0x252cf0 OnFootStateMachine::ForceUpright
void OnFootStateMachine::ForceUpright() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 flatZ;
	// uint128_t t1;
	// uint128_t t2;
  CharacterData *pCVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float m4Matrix_y;
  float m4Matrix_z;
  float fVar7;
  
  pCVar1 = this->m_data;
  if (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1] < 0.9f) {
    fVar2 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0];
    fVar3 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2];
    fVar4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[3];
    fVar7 = vu0_rsqrt(1.0f, fVar2 * fVar2 + 0.0f + fVar3 * fVar3 + fVar4 * fVar4);
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[2], fVar2 * fVar7, fVar7 * 0.0f, fVar3 * fVar7, fVar4 * fVar7);
    pCVar1 = this->m_data;
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
    pCVar1 = this->m_data;
    fVar2 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[0];
    fVar3 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[1];
    fVar4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[2];
    fVar7 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0];
    m4Matrix_y = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1];
    m4Matrix_z = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2];
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[0], fVar3 * m4Matrix_z - m4Matrix_y * fVar4, fVar4 * fVar7 - m4Matrix_z * fVar2, fVar2 * m4Matrix_y - fVar7 * fVar3, 0.0f);
  }
  else {
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
    pCVar1 = this->m_data;
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
    pCVar1 = this->m_data;
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  }
  return;
}

// 0x252de0 OnFootStateMachine::CheckForMovement
bool OnFootStateMachine::CheckForMovement() {
	// locals in the PS2 build (incl. inlined callees):
	// float speed;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
  CharacterData *pCVar1;
  bool bVar2;
  float fVar3;
  float requestedWalkVelocity_y;
  float requestedWalkVelocity_z;
  float requestedWalkVelocity_w;
  MAv4ref normalisedDestinationVector;
  
  pCVar1 = this->m_data;
  bVar2 = false;
  if (pCVar1->m_onMissionTruck == false) {
    fVar3 = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[0];
    requestedWalkVelocity_y = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[1];
    requestedWalkVelocity_z = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[2];
    requestedWalkVelocity_w = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[3];
    fVar3 = SQRT(fVar3 * fVar3 + requestedWalkVelocity_y * requestedWalkVelocity_y + requestedWalkVelocity_z * requestedWalkVelocity_z + requestedWalkVelocity_w * requestedWalkVelocity_w);
    bVar2 = false;
    if (0.3f < fVar3) {
      if ((pCVar1->m_useStrafing == false) || (bVar2 = ((CCharacter *)(this->m_character))->ValidWeapon(), !bVar2)) {
        pCVar1 = this->m_data;
        fVar3 = 1.0f / fVar3;
        AP_F4(normalisedDestinationVector.m_Vector)[1] =
             AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[1] * fVar3;
        AP_F4(normalisedDestinationVector.m_Vector)[0] =
             AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[0] * fVar3;
        AP_F4(normalisedDestinationVector.m_Vector)[2] =
             AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[2] * fVar3;
        AP_F4(normalisedDestinationVector.m_Vector)[3] =
             AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[3] * fVar3;
        this->TurnTowardsVector(normalisedDestinationVector, 0.38397244f);
        this->SetWalkMode(0.3f, false);
        bVar2 = true;
      }
      else {
        this->SetStrafeMode(false);
        bVar2 = true;
      }
    }
  }
  return bVar2;
}

// 0x252ed8 OnFootStateMachine::SetDeadMode
void OnFootStateMachine::SetDeadMode() {
	HAnimControl *id;
	void *this_00;
	bool bVar1;
	uint32 uVar2;
	eAnimType anim;
	CharacterData *pCVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	HAnimClip aHStack_70 [4];
	HAnimClip clip;
	uint8_t auStack_50 [16];
	AnimLib__Id IStack_40;
	HAnimClip HStack_3c;
	AnimLib__Id aIStack_38 [2];

	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	this->SetDeadOverlayMode();
	uVar2 = GetSpecificHashCode(this->m_data->m_skinGenericAnimType,eAnimType_DieSpecificStart);
	this_00 = _7hamster_g_aSingletons[0x1a];
	if (uVar2 == 0) {
		pCVar4 = this->m_data;
		anim = DeathStartAnims[pCVar4->m_deathAnim + -1];
		uVar2 = GetBestHashCode(pCVar4->m_characterAnimationType,pCVar4->m_skinGenericAnimType,
														pCVar4->m_animDriveType,pCVar4->m_weaponAnimType,
														pCVar4->m_animPositionType,anim,false);
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar4 = this->m_data;
		}
		else {
			pCVar4 = this->m_data;
		}
		id = (pCVar4->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_38)) AnimLib__Id(uVar2);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_38), 0, -1.0f);
			(pCVar4->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_38))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar1) {
			this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			this->m_data->m_fullBodyAnimType = anim;
		}
	}
	else {
		new ((void *)(&IStack_40)) AnimLib__Id(uVar2);
		aHStack_70[0] = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_40);
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		clip.m_piClipIndex = aHStack_70[0].m_piClipIndex;
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar4 = this->m_data;
		}
		else {
			pCVar4 = this->m_data;
		}
		HStack_3c.m_piClipIndex = clip.m_piClipIndex;
		{
			HAnimInstance playedAnim = (pCVar4->m_piAnimControl).m_pPointer->PlayAnimation(*(AnimLib__Id *)(clip.m_piClipIndex), None, -1.0f);
			(pCVar4->m_fullBodyAnim).operator=(playedAnim);
		}
		((HAnimClip *)(&HStack_3c))->~HAnimClip();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		anim = eAnimType_Undef;
		if (bVar1) {
			pCVar4 = this->m_data;
		}
		else {
			pCVar4 = this->m_data;
			anim = eAnimType_DieSpecificStart;
		}
		pCVar4->m_fullBodyAnimType = anim;
		((HAnimClip *)(&clip))->~HAnimClip();
		((HAnimClip *)(aHStack_70))->~HAnimClip();
	}
	this->SetVelocityFromAnim(true, true);
	pCVar4 = this->m_data;
	AP_F4((pCVar4->m_additionalVelocity).m_Vector)[0] = fVar5 - fVar5;
	AP_F4((pCVar4->m_additionalVelocity).m_Vector)[1] = fVar6 - fVar6;
	AP_F4((pCVar4->m_additionalVelocity).m_Vector)[2] = fVar7 - fVar7;
	AP_F4((pCVar4->m_additionalVelocity).m_Vector)[3] = fVar8 - fVar8;
	this->m_fullBodyMode = eOnFootFullBodyMode_DeadStartMode;
	return;
}

// 0x253160 OnFootStateMachine::DeadStartMode
void OnFootStateMachine::DeadStartMode() {
	HAnimControl *id;
	void *this_00;
	bool bVar1;
	uint32 uVar2;
	eAnimType anim;
	CharacterData *pCVar4;
	HAnimClip aHStack_70 [4];
	HAnimClip clip;
	uint8_t auStack_50 [16];
	AnimLib__Id IStack_40;
	HAnimClip HStack_3c;
	AnimLib__Id aIStack_38 [2];

	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		uVar2 = GetSpecificHashCode(this->m_data->m_skinGenericAnimType,eAnimType_DieSpecificEnd);
		this_00 = _7hamster_g_aSingletons[0x1a];
		if (uVar2 == 0) {
			pCVar4 = this->m_data;
			anim = DeathEndAnims[pCVar4->m_deathAnim + -1];
			uVar2 = GetBestHashCode(pCVar4->m_characterAnimationType,pCVar4->m_skinGenericAnimType,
															pCVar4->m_animDriveType,pCVar4->m_weaponAnimType,
															pCVar4->m_animPositionType,anim,false);
			bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar1) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			id = (pCVar4->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_38)) AnimLib__Id(uVar2);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_38), 0, -1.0f);
				(pCVar4->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_38))->~AnimLib__Id();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			if (bVar1) {
				this->m_data->m_fullBodyAnimType = eAnimType_Undef;
			}
			else {
				this->m_data->m_fullBodyAnimType = anim;
			}
		}
		else {
			new ((void *)(&IStack_40)) AnimLib__Id(uVar2);
			aHStack_70[0] = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_40);
			((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
			clip.m_piClipIndex = aHStack_70[0].m_piClipIndex;
			bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar1) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			HStack_3c.m_piClipIndex = clip.m_piClipIndex;
			{
				HAnimInstance playedAnim = (pCVar4->m_piAnimControl).m_pPointer->PlayAnimation(*(AnimLib__Id *)(clip.m_piClipIndex), None, -1.0f);
				(pCVar4->m_fullBodyAnim).operator=(playedAnim);
			}
			((HAnimClip *)(&HStack_3c))->~HAnimClip();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			anim = eAnimType_Undef;
			if (bVar1) {
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
				anim = eAnimType_DieSpecificEnd;
			}
			pCVar4->m_fullBodyAnimType = anim;
			((HAnimClip *)(&clip))->~HAnimClip();
			((HAnimClip *)(aHStack_70))->~HAnimClip();
		}
		this->SetVelocityFromAnim(true, true);
		this->m_fullBodyMode = eOnFootFullBodyMode_DeadEndMode;
	}
	return;
}

// 0x2533e8 OnFootStateMachine::DeadFinnishedMode
void OnFootStateMachine::DeadFinnishedMode() {
	CharacterData *data = this->m_data;
	bool turned = false;
	if ((&data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i() &&
		!(&this->m_data->m_fullBodyAnim)->IsFinished()) {
		data = this->m_data;
		float rotationY = data->m_animLinearRotationY;
		turned = true;
		if (rotationY != 0.0f) {
			MAm4 m4TurnMatrix;
			m4TurnMatrix.setYRotation(rotationY * 0.033333335f);
			data = this->m_data;
			MAm4 turnedMatrix = data->m_m4Matrix * m4TurnMatrix;
			data->m_m4Matrix = turnedMatrix;
		}
	}
	if (!turned) {
		this->m_data->m_animLinearRotationY = 0.0f;
	}
	// PS2: VU0 dot product of all four lanes, ((x*x + y*y) + z*z) + w*w
	data = this->m_data;
	float *vel = AP_F4(data->m_additionalVelocity.m_Vector);
	float speedSq = ((vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2]) + vel[3] * vel[3];
	if (0.001f <= speedSq) {
		this->ApplyFrictionAndGravityToVel(1.0f);
	}
	float groundHeight = this->m_groundHeight;
	if (-3.40282347e+38f < groundHeight) {
		data = this->m_data;
		if (!(groundHeight + 0.01f < AP_F4(data->m_m4Matrix.m_Matrix.col[3])[1])) {
			AP_F4(data->m_additionalVelocity.m_Vector)[1] = 0.0f;
			this->m_flying = false;
		}
	}
	groundHeight = this->m_groundHeight;
	if (-3.40282347e+38f < groundHeight) {
		data = this->m_data;
		if (AP_F4(data->m_m4Matrix.m_Matrix.col[3])[1] < groundHeight) {
			AP_F4(data->m_m4Matrix.m_Matrix.col[3])[1] = groundHeight;
			AP_F4(this->m_data->m_additionalVelocity.m_Vector)[1] = 0.0f;
		}
	}
}

// 0x2535a0 OnFootStateMachine::SetCrouchMode
void OnFootStateMachine::SetCrouchMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	AnimLib__Id aIStack_40 [4];

	pCVar3 = this->m_data;
	hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															pCVar3->m_animPositionType,eAnimType_Crouch,false);
	bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	id = (pCVar3->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar3->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar2 = eAnimType_Undef;
	if (bVar1) {
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
		eVar2 = eAnimType_Crouch;
	}
	pCVar3->m_fullBodyAnimType = eVar2;
	this->SetVelocityFromAnim(true, true);
	this->m_fullBodyMode = eOnFootFullBodyMode_CrouchMode;
	this->m_crouchBlend = 1.0f;
	return;
}

// 0x2536e0 OnFootStateMachine::CrouchMode
void OnFootStateMachine::CrouchMode() {
	HAnimControl *pHVar1;
	bool bVar2;
	uint32 hash;
	eAnimType eVar4;
	CharacterData *pCVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar2) {
		return;
	}
	pCVar5 = this->m_data;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3] = fVar9 - fVar9;
	pCVar5 = this->m_data;
	if (pCVar5->m_crouchCowerRequested != false) {
		bVar2 = this->m_character->CCharacter::ValidWeapon();
		pCVar5 = this->m_data;
		if (!bVar2) {
			hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_Cower,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
			}
			pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_40)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
				(pCVar5->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar2) {
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
				eVar4 = eAnimType_Cower;
			}
			goto LAB_002538f4;
		}
	}
	hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													pCVar5->m_animPositionType,eAnimType_CrouchBreathing,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_3c)) AnimLib__Id(hash);
	{
		HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar4 = eAnimType_Undef;
	if (bVar2) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar4 = eAnimType_CrouchBreathing;
	}
	LAB_002538f4:
	pCVar5->m_fullBodyAnimType = eVar4;
	this->m_fullBodyMode = eOnFootFullBodyMode_CrouchBreathingMode;
	this->m_overlayRequests = eOnFootOverlayRequests_CrouchHold;
	return;
}

// 0x253928 OnFootStateMachine::CrouchBreathingMode
void OnFootStateMachine::CrouchBreathingMode() {
	float CStack_74_f, CStack_78_f, uStack_80_x, uStack_80_y;
	HAnimControl *pHVar1;
	eWeaponAnimType weaponAnimType;
	bool bVar2;
	uint32 hash;
	eAnimType eVar4;
	eOnFootFullBodyMode eVar5;
	CharacterData *pCVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	uint64_t uStack_80;
	CAutoPtr_SubAnimation_int_ CStack_78;
	CAutoPtr_SubAnimation_int_ CStack_74;
	AnimLib__Id IStack_70;
	AnimLib__Id IStack_6c;
	AnimLib__Id aIStack_68 [2];
	MAv4 flatZ;
	AnimLib__Id aIStack_50 [4];

	fVar13 = 1.0f;
	pCVar6 = this->m_data;
	if (pCVar6->m_crouchRequested == false) {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
														pCVar6->m_animPositionType,eAnimType_Stand,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_70)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_70), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_70))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar2) {
			eVar4 = eAnimType_Undef;
		}
		else {
			eVar4 = eAnimType_Stand;
		}
		this->m_data->m_fullBodyAnimType = eVar4;
		this->SetVelocityFromAnim(true, true);
		eVar5 = eOnFootFullBodyMode_CrouchStandMode;
		goto LAB_00253eac;
	}
	bVar2 = this->CheckToDoMeleeAttack();
	if ((bVar2) || (bVar2 = this->CheckMeleeRequested(true), bVar2)) {
		this->SetMeleeMode();
		return;
	}
	this->m_overlayRequests = eOnFootOverlayRequests_CrouchHold;
	this->CheckAimWeapon();
	pCVar6 = this->m_data;
	weaponAnimType = pCVar6->m_weaponAnimType;
	bVar2 = false;
	if (weaponAnimType != eWeaponAnimType_None) {
		bVar2 = pCVar6->m_fullBodyAnimType == eAnimType_Cower;
	}
	if (bVar2) {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,weaponAnimType,pCVar6->m_animPositionType,
														eAnimType_CrouchBreathing,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_6c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_6c), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_6c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
			eVar4 = eAnimType_CrouchBreathing;
		}
	LAB_00253c7c:
		pCVar6->m_fullBodyAnimType = eVar4;
		pCVar6 = this->m_data;
	}
	else if (pCVar6->m_crouchCowerRequested == false) {
		pCVar6 = this->m_data;
	}
	else if (weaponAnimType == eWeaponAnimType_None) {
		if (pCVar6->m_fullBodyAnimType == eAnimType_CrouchBreathing) {
			hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,eWeaponAnimType_None,
															pCVar6->m_animPositionType,eAnimType_Cower,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_68)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_68), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_68))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar2) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar4 = eAnimType_Cower;
			}
			goto LAB_00253c7c;
		}
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	fVar8 = 0.0f;
	if (pCVar6->m_useStrafing == false) {
		fVar8 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0];
		fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1];
		fVar10 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2];
		fVar11 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3];
	LAB_00253cf8:
		fVar8 = SQRT(fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11);
	}
	else {
		if (pCVar6->m_weaponAnimType == eWeaponAnimType_None) {
			fVar8 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0];
			fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1];
			fVar10 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2];
			fVar11 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3];
			goto LAB_00253cf8;
		}
		this->FaceTarget();
		pCVar6 = this->m_data;
		fVar10 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[0];
		fVar11 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[1];
		fVar7 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[2];
		fVar12 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[3];
		fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0] * fVar10 +
						AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1] * fVar11 +
						AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2] * fVar7 +
						AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3] * fVar12;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0] = fVar10 * fVar9;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1] = fVar11 * fVar9;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2] = fVar7 * fVar9;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3] = fVar12 * fVar9;
		if (0.0f < fVar9) {
			pCVar6 = this->m_data;
			fVar8 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0];
			fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1];
			fVar10 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2];
			fVar11 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3];
			goto LAB_00253cf8;
		}
	}
	if (fVar8 <= 0.3f) {
		return;
	}
	pCVar6 = this->m_data;
	fVar9 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[0];
	fVar10 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[2];
	fVar11 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[3];
	fVar7 = 1.0f / fVar8;
	fVar13 = fVar13 / SQRT(fVar9 * fVar9 + 0.0f + fVar10 * fVar10 + fVar11 * fVar11);
	uStack_80_x = fVar9 * fVar13;
	uStack_80_y = fVar13 * 0.0f;
	CStack_78_f = fVar10 * fVar13;
	CStack_74_f = fVar11 * fVar13;
	AP_F4(flatZ.m_Vector)[0] = uStack_80_x;
	AP_F4(flatZ.m_Vector)[1] = uStack_80_y;
	AP_F4(flatZ.m_Vector)[2] = CStack_78_f;
	AP_F4(flatZ.m_Vector)[3] = CStack_74_f;
	if (-0.7f <= uStack_80_x * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0] * fVar7 +
							uStack_80_y * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1] * fVar7 +
							CStack_78_f * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2] * fVar7 +
							CStack_74_f * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3] * fVar7) {
		if (fVar8 <= 0.3f) {
			return;
		}
		if (this->m_data->m_onMissionTruck == false) {
			this->SetupForWalk(this->m_walkSpeed);
			this->ConvertWalkSpeedToBlendsCoefsAndSetVel(1.0f);
			this->m_fullBodyMode = eOnFootFullBodyMode_CrouchWalkMode;
			return;
		}
		return;
	}
	hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
													pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
													pCVar6->m_animPositionType,eAnimType_CrouchTurn,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_50)) AnimLib__Id(hash);
	{
		HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
		(pCVar6->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar4 = eAnimType_Undef;
	if (bVar2) {
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
		eVar4 = eAnimType_CrouchTurn;
	}
	pCVar6->m_fullBodyAnimType = eVar4;
	this->SetRotationFromAnim();
	eVar5 = eOnFootFullBodyMode_CrouchTurnMode;
	LAB_00253eac:
	this->m_fullBodyMode = eVar5;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	return;
}

// 0x253f30 OnFootStateMachine::CrouchWalkMode
void OnFootStateMachine::CrouchWalkMode() {
	HAnimControl *pHVar1;
	bool bVar2;
	CharacterData *pCVar3;
	eOnFootOverlayRequests eVar4;
	uint32 hash;
	eAnimType eVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	MAv4ref normalisedDestinationVector;
	float fVar15;
	float fVar16;
	AnimLib__Id IStack_50;
	AnimLib__Id aIStack_4c [3];

	fVar7 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	fVar11 = 0.0f;
	bVar2 = this->CheckToDoMeleeAttack();
	if (bVar2) {
		pCVar3 = this->m_data;
	LAB_00253f74:
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
		this->SetMeleeMode();
		return;
	}
	bVar2 = this->CheckMeleeRequested(true);
	if (bVar2) {
		pCVar3 = this->m_data;
		goto LAB_00253f74;
	}
	if (this->m_overlayRequests == eOnFootOverlayRequests_Aim ||
			this->m_overlayRequests == eOnFootOverlayRequests_CockShotgunAfterShoot) {
		pCVar3 = this->m_data;
	}
	else {
		eVar4 = eOnFootOverlayRequests_CrouchHold;
		if (this->m_crouchBlend != 1.0f) {
			eVar4 = eOnFootOverlayRequests_WalkHold;
		}
		this->m_overlayRequests = eVar4;
		pCVar3 = this->m_data;
	}
	fVar8 = 0.0f;
	if (pCVar3->m_useStrafing == false) {
		pCVar3 = this->m_data;
	LAB_00254048:
		fVar8 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0];
		fVar12 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1];
		fVar13 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2];
		fVar14 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3];
		fVar8 = SQRT(fVar8 * fVar8 + fVar12 * fVar12 + fVar13 * fVar13 + fVar14 * fVar14);
	}
	else {
		if (pCVar3->m_weaponAnimType == eWeaponAnimType_None) {
			pCVar3 = this->m_data;
			goto LAB_00254048;
		}
		this->FaceTarget();
		pCVar3 = this->m_data;
		fVar13 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[0];
		fVar14 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[1];
		fVar15 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[2];
		fVar16 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[3];
		fVar12 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0] * fVar13 +
						AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1] * fVar14 +
						AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2] * fVar15 +
						AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3] * fVar16;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0] = fVar13 * fVar12;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1] = fVar14 * fVar12;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2] = fVar15 * fVar12;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3] = fVar16 * fVar12;
		if (0.0f < fVar12) {
			pCVar3 = this->m_data;
			goto LAB_00254048;
		}
	}
	pCVar3 = this->m_data;
	if (pCVar3->m_crouchRequested == false) {
		if (fVar8 < 0.3f) {
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
			this->SetIdleMode(false);
			return;
		}
		fVar7 = this->m_crouchBlend - 0.1f;
	}
	else {
		if (fVar8 < 0.3f) {
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
			pCVar3 = this->m_data;
			if (pCVar3->m_crouchCowerRequested != false) {
				bVar2 = this->m_character->CCharacter::ValidWeapon();
				pCVar3 = this->m_data;
				if (!bVar2) {
					hash = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																	pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																	pCVar3->m_animPositionType,eAnimType_Cower,false);
					bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
					if (bVar2) {
						((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
						this->m_data->m_fullBodyAnimType = eAnimType_None;
						pCVar3 = this->m_data;
					}
					else {
						pCVar3 = this->m_data;
					}
					pHVar1 = (pCVar3->m_piAnimControl).m_pPointer;
					new ((void *)(&IStack_50)) AnimLib__Id(hash);
					{
						HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, -1.0f);
						(pCVar3->m_fullBodyAnim).operator=(playedAnim);
					}
					((AnimLib__Id *)(&IStack_50))->~AnimLib__Id();
					bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
					eVar6 = eAnimType_Undef;
					if (bVar2) {
						pCVar3 = this->m_data;
					}
					else {
						pCVar3 = this->m_data;
						eVar6 = eAnimType_Cower;
					}
					goto LAB_0025427c;
				}
			}
			hash = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															pCVar3->m_animPositionType,eAnimType_CrouchBreathing,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
			}
			pHVar1 = (pCVar3->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_4c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_4c), 0, -1.0f);
				(pCVar3->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_4c))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar2) {
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
				eVar6 = eAnimType_CrouchBreathing;
			}
	LAB_0025427c:
			pCVar3->m_fullBodyAnimType = eVar6;
			this->m_fullBodyMode = eOnFootFullBodyMode_CrouchBreathingMode;
			return;
		}
		fVar7 = this->m_crouchBlend + 0.1f;
	}
	this->m_crouchBlend = fVar7;
	if (this->m_crouchBlend <= 1.0f) {
		if (0.0f <= this->m_crouchBlend) {
			fVar7 = this->m_crouchBlend;
			goto LAB_00254338;
		}
		this->m_crouchBlend = 0.0f;
	}
	else {
		this->m_crouchBlend = 1.0f;
	}
	fVar7 = this->m_crouchBlend;
	LAB_00254338:
	if (fVar7 == 0.0f) {
		this->m_fullBodyMode = eOnFootFullBodyMode_WalkMode;
		this->m_overlayRequests = eOnFootOverlayRequests_WalkHold;
		return;
	}
	pCVar3 = this->m_data;
	fVar8 = 1.0f / fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[1] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1] * fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[0] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0] * fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[2] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2] * fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[3] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3] * fVar8;
	this->TurnTowardsVector(normalisedDestinationVector, 0.20400001f);
	this->ConvertWalkSpeedToBlendsCoefsAndSetVel(this->m_crouchBlend);
	this->CheckAimWeapon();
	return;
}

// 0x2543d0 OnFootStateMachine::CrouchTurnMode
void OnFootStateMachine::CrouchTurnMode() {
	HAnimControl *pHVar1;
	bool bVar2;
	uint32 hash;
	eAnimType eVar4;
	CharacterData *pCVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	MAm4 m4TurnMatrix;
	MAm4 MStack_80;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar5 = this->m_data;
	MStack_80 = pCVar5->m_m4Matrix * m4TurnMatrix;
	(pCVar5->m_m4Matrix) = MStack_80;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar2) {
		return;
	}
	this->m_data->m_animLinearRotationY = 0.0f;
	pCVar5 = this->m_data;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3] = fVar9 - fVar9;
	this->m_overlayRequests = eOnFootOverlayRequests_CrouchHold;
	pCVar5 = this->m_data;
	if (pCVar5->m_crouchCowerRequested != false) {
		bVar2 = this->m_character->CCharacter::ValidWeapon();
		pCVar5 = this->m_data;
		if (!bVar2) {
			hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_Cower,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
			}
			pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_40)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
				(pCVar5->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar2) {
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
				eVar4 = eAnimType_Cower;
			}
			goto LAB_00254644;
		}
	}
	hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													pCVar5->m_animPositionType,eAnimType_CrouchBreathing,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_3c)) AnimLib__Id(hash);
	{
		HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar4 = eAnimType_Undef;
	if (bVar2) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar4 = eAnimType_CrouchBreathing;
	}
	LAB_00254644:
	pCVar5->m_fullBodyAnimType = eVar4;
	this->m_fullBodyMode = eOnFootFullBodyMode_CrouchBreathingMode;
	return;
}

// 0x254670 OnFootStateMachine::FaceTarget
void OnFootStateMachine::FaceTarget() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 flatZ;
	// uint128_t t1;
	// uint128_t t2;
  CharacterData *pCVar1;
  bool isValid;
  MAv4 position;
  float fVar4;
  float fVar5;
  float fVar6;
  float m4Matrix_y;
  float m4Matrix_z;
  float fVar9;
  float fVar10;
  
  fVar10 = 1.0f;
  isValid = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->IsValid();
  if (isValid) {
    position = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->GetPosition();
    pCVar1 = this->m_data;
    fVar4 = AP_F4(position.m_Vector)[0] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
    fVar5 = AP_F4(position.m_Vector)[2] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
    fVar6 = AP_F4(position.m_Vector)[3] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
    fVar9 = fVar10 / SQRT(fVar4 * fVar4 + 0.0f + fVar5 * fVar5 + fVar6 * fVar6);
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[2], fVar4 * fVar9, fVar9 * 0.0f, fVar5 * fVar9, fVar6 * fVar9);
    pCVar1 = this->m_data;
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
    pCVar1 = this->m_data;
    fVar4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[0];
    fVar5 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[1];
    fVar6 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[2];
    fVar9 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0];
    m4Matrix_y = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1];
    m4Matrix_z = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2];
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[0], fVar5 * m4Matrix_z - m4Matrix_y * fVar6, fVar6 * fVar9 - m4Matrix_z * fVar4, fVar4 * m4Matrix_y - fVar9 * fVar5, fVar10 - fVar10);
  }
  return;
}

// 0x254738 OnFootStateMachine::SetStrafeStandMode
void OnFootStateMachine::SetStrafeStandMode() {
	HAnimControl *id;
	eWeaponAnimType eVar1;
	bool bVar2;
	uint32 hash_code;
	eAnimType eVar3;
	CharacterData *pCVar4;
	AnimLib__Id aIStack_40 [4];

	pCVar4 = this->m_data;
	hash_code = GetBestHashCode(pCVar4->m_characterAnimationType,pCVar4->m_skinGenericAnimType,
															pCVar4->m_animDriveType,pCVar4->m_weaponAnimType,
															pCVar4->m_animPositionType,eAnimType_GunOutBreathing,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar4 = this->m_data;
	}
	else {
		pCVar4 = this->m_data;
	}
	id = (pCVar4->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar4->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar3 = eAnimType_Undef;
	if (bVar2) {
		pCVar4 = this->m_data;
	}
	else {
		pCVar4 = this->m_data;
		eVar3 = eAnimType_GunOutBreathing;
	}
	pCVar4->m_fullBodyAnimType = eVar3;
	this->m_overlayRequests = eOnFootOverlayRequests_StationaryVerticalAim;
	eVar1 = this->m_data->m_weaponAnimType;
	this->m_fullBodyMode = eOnFootFullBodyMode_StrafeStandMode;
	this->m_idleWeaponAnimType = eVar1;
	return;
}

// 0x254870 OnFootStateMachine::StrafeStandMode
void OnFootStateMachine::StrafeStandMode() {
	int hash;
	HAnimControl *id;
	bool bVar2;
	CharacterData *pCVar3;
	eWeaponAnimType eVar4;
	uint32 hash_code;
	eAnimType eVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	AnimLib__Id aIStack_40 [4];

	if (this->m_data->m_requestedExitVehicle == false) {
		pCVar3 = this->m_data;
	}
	else {
		if (this->m_data->m_onMissionTruck != false) {
			this->SetExitMissionTruckMode();
			return;
		}
		pCVar3 = this->m_data;
	}
	if (pCVar3->m_useStrafing == false) {
		this->SetIdleMode(false);
		return;
	}
	bVar2 = this->m_character->CCharacter::ValidWeapon();
	if (bVar2) {
		if (this->m_data->m_requestedHolsterWeapon == false) {
			if (this->m_data->m_allowShooting != false) goto LAB_0025490c;
			hash = this->m_overlayIsBusyTimer;
		}
		else {
			hash = this->m_overlayIsBusyTimer;
		}
		if (hash != 0) goto LAB_0025490c;
	LAB_0025492c:
		this->SetHolsterWeaponMode();
	}
	else {
	LAB_0025490c:
		bVar2 = this->IsHolstering();
		if (bVar2) {
			bVar2 = this->m_character->CCharacter::ValidWeapon();
			if (bVar2) goto LAB_0025492c;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		if (pCVar3->m_requestedEnterVehicle == false) {
			if (pCVar3->m_crouchRequested == false) {
				bVar2 = this->CheckToDoMeleeAttack();
				if ((bVar2) || (bVar2 = this->CheckMeleeRequested(true), bVar2)) {
					this->SetMeleeMode();
				}
				else {
					this->CheckShootWeapon();
					pCVar3 = this->m_data;
					fVar6 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0];
					fVar7 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1];
					fVar8 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2];
					fVar9 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3];
					if (0.3f < SQRT(fVar6 * fVar6 + fVar7 * fVar7 + fVar8 * fVar8 + fVar9 * fVar9)) {
						if (pCVar3->m_onMissionTruck == false) {
							if (pCVar3->m_useStrafing == false) {
								eVar4 = this->m_idleWeaponAnimType;
							}
							else {
								bVar2 = this->m_character->CCharacter::ValidWeapon();
								if (bVar2) {
									this->SetStrafeMode(true);
									return;
								}
								pCVar3 = this->m_data;
								eVar4 = this->m_idleWeaponAnimType;
							}
						}
						else {
							eVar4 = this->m_idleWeaponAnimType;
						}
					}
					else {
						eVar4 = this->m_idleWeaponAnimType;
					}
					if (eVar4 != pCVar3->m_weaponAnimType) {
						hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,
																				pCVar3->m_skinGenericAnimType,pCVar3->m_animDriveType,
																				pCVar3->m_weaponAnimType,pCVar3->m_animPositionType,
																				eAnimType_GunOutBreathing,false);
						bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
						;
						if (bVar2) {
							((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
							this->m_data->m_fullBodyAnimType = eAnimType_None;
							pCVar3 = this->m_data;
						}
						else {
							pCVar3 = this->m_data;
						}
						id = (pCVar3->m_piAnimControl).m_pPointer;
						new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
						{
							HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
							(pCVar3->m_fullBodyAnim).operator=(playedAnim);
						}
						((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
						bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
						eVar5 = eAnimType_Undef;
						if (bVar2) {
							pCVar3 = this->m_data;
						}
						else {
							pCVar3 = this->m_data;
							eVar5 = eAnimType_GunOutBreathing;
						}
						pCVar3->m_fullBodyAnimType = eVar5;
						this->m_idleWeaponAnimType = this->m_data->m_weaponAnimType;
					}
					this->FaceTarget();
					this->SetPitchToTarget();
					this->m_overlayRequests = eOnFootOverlayRequests_StationaryVerticalAim;
				}
			}
			else {
				this->SetCrouchMode();
			}
		}
		else {
			this->SetEnterVehicleMode();
		}
	}
	return;
}

// 0x254b50 OnFootStateMachine::StrafeMode
void OnFootStateMachine::StrafeMode() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  bool bVar1;
  CharacterData *pCVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float requestedWalkVelocity_x;
  float requestedWalkVelocity_y;
  float requestedWalkVelocity_z;
  float requestedWalkVelocity_w;
  
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  this->m_overlayRequests = eOnFootOverlayRequests_StrafeVerticalAim;
  pCVar2 = this->m_data;
  requestedWalkVelocity_x = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[0];
  requestedWalkVelocity_y = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[1];
  requestedWalkVelocity_z = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[2];
  requestedWalkVelocity_w = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[3];
  if (SQRT(requestedWalkVelocity_x * requestedWalkVelocity_x + requestedWalkVelocity_y * requestedWalkVelocity_y + requestedWalkVelocity_z * requestedWalkVelocity_z + requestedWalkVelocity_w * requestedWalkVelocity_w) < 0.3f) {
    AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    if (this->m_data->m_useStrafing == false) {
      this->SetIdleMode(false);
    }
    else {
      this->SetStrafeStandMode();
    }
  }
  else if ((pCVar2->m_useStrafing == false) || ((pCVar2->m_weaponAnimType == eWeaponAnimType_None && (this->m_overlayIsBusyTimer == 0))))
  {
    this->SetWalkMode(this->m_dashSpeed, true);
  }
  else {
    bVar1 = this->CheckToDoMeleeAttack();
    if (bVar1) {
      pCVar2 = this->m_data;
    }
    else {
      bVar1 = this->CheckMeleeRequested(true);
      pCVar2 = this->m_data;
      if (!bVar1) {
        if (pCVar2->m_crouchRequested == false) {
          this->DoStrafe();
          this->CheckShootWeapon();
          this->FaceTarget();
          this->SetPitchToTarget();
          return;
        }
        this->SetCrouchMode();
        return;
      }
    }
    AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, fVar3 - fVar3, fVar4 - fVar4, fVar5 - fVar5, fVar6 - fVar6);
    this->SetMeleeMode();
  }
  return;
}

// 0x254ca8 OnFootStateMachine::SetPitchToTarget
void OnFootStateMachine::SetPitchToTarget() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 tpos;
	// struct MAv4 delta;
	// struct MAv4 &rhs;
	// MAreal result;
	// struct MAm4 worldToLocal;
	// float pitch;
	// MAreal dummy;
	// struct MAm4 &rhs;
	// MAreal x;
	// MAreal y;
  CharacterData *data;
  float targettablePosition_x;
  float targettablePosition_y;
  float targettablePosition_z;
  float targettablePosition_w;
  bool bVar7;
  MAv4 position;
  MAv4 targettablePosition;
  CCharacter *pCVar10;
  MAreal MVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  
  fVar12 = 0.0f;
  fVar14 = 0.0f;
  bVar7 = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->IsValid();
  if (bVar7) {
    if (this->m_data->m_useStrafing != false) {
      position = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->GetPosition();
      targettablePosition = (this->m_character)->GetTargettablePosition();
      targettablePosition_x = AP_F4(position.m_Vector)[0] - AP_F4(targettablePosition.m_Vector)[0];
      targettablePosition_y = AP_F4(position.m_Vector)[1] - AP_F4(targettablePosition.m_Vector)[1];
      targettablePosition_z = AP_F4(position.m_Vector)[2] - AP_F4(targettablePosition.m_Vector)[2];
      targettablePosition_w = AP_F4(position.m_Vector)[3] - AP_F4(targettablePosition.m_Vector)[3];
      fVar13 = SQRT(targettablePosition_x * targettablePosition_x + targettablePosition_y * targettablePosition_y + targettablePosition_z * targettablePosition_z + targettablePosition_w * targettablePosition_w);
      if (fVar13 <= 1e-05f) {
        return;
      }
      data = this->m_data;
      fVar13 = 1.0f / fVar13;
      MVar11 = maATan2((fVar12 + AP_F4((data->m_m4Matrix).m_Matrix.col[1])[0]) * targettablePosition_x * fVar13 + AP_F4((data->m_m4Matrix).m_Matrix.col[1])[1] * targettablePosition_y * fVar13 + (fVar12 + AP_F4((data->m_m4Matrix).m_Matrix.col[1])[2]) * targettablePosition_z * fVar13 + AP_F4((data->m_m4Matrix).m_Matrix.col[3])[1] * targettablePosition_w * fVar13, (fVar14 + AP_F4((data->m_m4Matrix).m_Matrix.col[2])[0]) * targettablePosition_x * fVar13 + (fVar14 + fVar12 + AP_F4((data->m_m4Matrix).m_Matrix.col[2])[1]) * targettablePosition_y * fVar13 + AP_F4((data->m_m4Matrix).m_Matrix.col[2])[2] * targettablePosition_z * fVar13 + AP_F4((data->m_m4Matrix).m_Matrix.col[3])[2] * targettablePosition_w * fVar13);
      fVar12 = BITCAST(float,BITCAST(int,MVar11) * (uint)(MVar11 < 0.75f) | (uint)(MVar11 >= 0.75f) * 0x3f400000);
      (this->m_character)->SetPitch(-BITCAST(float,BITCAST(int,fVar12) * (uint)(-0.75f < fVar12) | (uint)(-0.75f >= fVar12) * -0x40c00000));
      return;
    }
    pCVar10 = this->m_character;
  }
  else {
    pCVar10 = this->m_character;
  }
  bVar7 = (pCVar10)->IsStandingOnMissionTruck();
  if (bVar7) {
    (this->m_character)->SetPitch(g_truckCharacterPitch);
  }
  return;
}

// 0x254e80 OnFootStateMachine::DoStrafe
void OnFootStateMachine::DoStrafe() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 worldToLocal;
	// struct MAv4 localWalkVelocity;
	// float angle;
	// eVerticalAimType newSector;
	// float blend;
	// bool useBlat;
	// float speed;
	// struct MAm4 &rhs;
	// eVerticalAimType *sectors;
	// int i;
	// MAreal result;
	// MAreal dummy;
	// MAreal s;
  bool splat;
  CharacterData *pCVar1;
  eVerticalAimType sector;
  MAv4 MVar2;
  int i;
  eVerticalAimType *sectors;
  MAreal MVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float blend;
  HAnimClip HStack_6c;
  HAnimClip HStack_68;
  HAnimClip HStack_64;
  
  sector = eVerticalAimType_None;
  pCVar1 = this->m_data;
  fVar10 = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[0];
  fVar8 = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[1];
  fVar6 = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[2];
  fVar7 = AP_F4((pCVar1->m_requestedWalkVelocity).m_Vector)[3];
  fVar11 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[0] * fVar10 +
           (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[1] + 0.0f + 0.0f) * fVar8 +
           (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[2] + 0.0f + 0.0f) * fVar6 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] * fVar7;
  fVar12 = (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[0] + 0.0f) * fVar10 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[1] * fVar8 +
           (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[2] + 0.0f) * fVar6 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] * fVar7;
  fVar13 = (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0] + 0.0f) * fVar10 +
           (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1] + 0.0f + 0.0f) * fVar8 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2] * fVar6 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] * fVar7;
  fVar10 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[3] * fVar10 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[3] * fVar8 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[3] * fVar6 +
           AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3] * fVar7;
  MVar5 = maATan2(-fVar11,fVar13);
  blend = 0.0f;
  if (this->m_currentSector != eVerticalAimType_None) {
    sector = this->TrySector(this->m_currentSector, MVar5, blend);
  }
  if (sector == eVerticalAimType_None) {
    if (this->m_data->m_weaponAnimType == eWeaponAnimType_2Handed) {
      sectors = TwoHandedSectorPriority;
    }
    else {
      sectors = OneHandedSectorPriority;
    }
    i = 0;
    do {
      if (3 < i) break;
      sector = this->TrySector(sectors[i], MVar5, blend);
      i = i + 1;
    } while (sector == eVerticalAimType_None);
  }
  splat = sector != this->m_currentSector;
  if (splat) {
    this->PlaySectorAnims(sector);
  }
  fVar8 = 1.0f;
  this->m_currentSector = sector;
  g_VerticalBlends[0] = 1.0f - blend;
  g_VerticalBlends[1] = blend;
  ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetNormalisedClipBlends(g_VerticalBlends, 2, true, splat);
  HStack_6c = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
  MVar2 = ((HAnimClip *)(&HStack_6c))->HAnimClip::GetRootTranslation();
  fVar9 = SQRT(AP_F4(MVar2.m_Vector)[0] * AP_F4(MVar2.m_Vector)[0] + AP_F4(MVar2.m_Vector)[1] * AP_F4(MVar2.m_Vector)[1] + AP_F4(MVar2.m_Vector)[2] * AP_F4(MVar2.m_Vector)[2] + AP_F4(MVar2.m_Vector)[3] * AP_F4(MVar2.m_Vector)[3]) *
          g_VerticalBlends[0];
  ((HAnimClip *)(&HStack_6c))->~HAnimClip();
  HStack_68 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(1);
  MVar2 = ((HAnimClip *)(&HStack_68))->HAnimClip::GetRootTranslation();
  fVar6 = SQRT(AP_F4(MVar2.m_Vector)[0] * AP_F4(MVar2.m_Vector)[0] + AP_F4(MVar2.m_Vector)[1] * AP_F4(MVar2.m_Vector)[1] + AP_F4(MVar2.m_Vector)[2] * AP_F4(MVar2.m_Vector)[2] + AP_F4(MVar2.m_Vector)[3] * AP_F4(MVar2.m_Vector)[3]) *
          g_VerticalBlends[1];
  ((HAnimClip *)(&HStack_68))->~HAnimClip();
  MVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetPlaybackSpeed();
  HStack_64 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
  fVar7 = ((HAnimClip *)(&HStack_64))->HAnimClip::GetDuration();
  fVar6 = ((fVar9 + fVar6) * MVar5) / (fVar7 * 30.0f);
  ((HAnimClip *)(&HStack_64))->~HAnimClip();
  pCVar1 = this->m_data;
  fVar8 = fVar8 / SQRT(fVar11 * fVar11 + fVar12 * fVar12 + fVar13 * fVar13 + fVar10 * fVar10);
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar11 * fVar8;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar12 * fVar8;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar13 * fVar8;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar10 * fVar8;
  pCVar1 = this->m_data;
  fVar11 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1];
  fVar12 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2];
  fVar13 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3];
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] * fVar6;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar11 * fVar6;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar12 * fVar6;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar13 * fVar6;
  pCVar1 = this->m_data;
  fVar10 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0];
  fVar8 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1];
  fVar6 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2];
  fVar7 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3];
  fVar19 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[1];
  fVar20 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[2];
  fVar21 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[3];
  fVar16 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[1];
  fVar17 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[2];
  fVar18 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[3];
  fVar9 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1];
  fVar14 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2];
  fVar15 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[3];
  fVar11 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
  fVar12 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
  fVar13 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] =
       AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[0])[0] * fVar10 +
       AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[0] * fVar8 +
       AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0] * fVar6 +
       AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] * fVar7;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] =
       fVar19 * fVar10 + fVar16 * fVar8 + fVar9 * fVar6 + fVar11 * fVar7;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] =
       fVar20 * fVar10 + fVar17 * fVar8 + fVar14 * fVar6 + fVar12 * fVar7;
  AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] =
       fVar21 * fVar10 + fVar18 * fVar8 + fVar15 * fVar6 + fVar13 * fVar7;
  return;
}

// 0x2551f8 OnFootStateMachine::TrySector
eVerticalAimType OnFootStateMachine::TrySector(eVerticalAimType sector, float angle, float &blend) {
  eVerticalAimType eVar1;
  float fVar2;
  
  if (sector == eVerticalAimType_StrafingQ2) {
    eVar1 = eVerticalAimType_StrafingQ2;
    if (-1.3962635f <= angle) {
      if (angle <= 2.9670599f) {
        return eVerticalAimType_None;
      }
      fVar2 = 3.1415927f;
LAB_00255314:
      blend = 1.0f - ((angle - fVar2) + 0.17453294f) * 0.5208707f;
      return eVar1;
    }
    fVar2 = (-angle - 1.5707964f) + 0.17453294f;
  }
  else if ((int)sector < 2) {
    if (sector != eVerticalAimType_StrafingQ1) {
      return eVerticalAimType_None;
    }
    if (0.17453294f <= angle) {
      return eVerticalAimType_None;
    }
    eVar1 = eVerticalAimType_StrafingQ1;
    if (angle <= -1.7453293f) {
      return eVerticalAimType_None;
    }
    fVar2 = 0.17453294f - angle;
  }
  else if (sector == eVerticalAimType_StrafingQ3) {
    eVar1 = eVerticalAimType_StrafingQ3;
    if (-2.9670599f <= angle) {
      if (angle <= 1.3962635f) {
        return eVerticalAimType_None;
      }
      fVar2 = 1.5707964f;
      goto LAB_00255314;
    }
    fVar2 = (-angle - 3.1415927f) + 0.17453294f;
  }
  else {
    if (sector != eVerticalAimType_StrafingQ4) {
      return eVerticalAimType_None;
    }
    if (1.7453293f <= angle) {
      return eVerticalAimType_None;
    }
    eVar1 = eVerticalAimType_StrafingQ4;
    if (angle <= -0.17453294f) {
      return eVerticalAimType_None;
    }
    fVar2 = 1.7453293f - angle;
  }
  blend = fVar2 * 0.5208707f;
  return eVar1;
}

// 0x255428 OnFootStateMachine::PlaySectorAnims
void OnFootStateMachine::PlaySectorAnims(int sector) {
	HAnimControl *pHVar1;
	void *this_00;
	bool bVar2;
	uint32 uVar3;
	eAnimType eVar4;
	CharacterData *pCVar5;
	MAreal newAlpha;
	HAnimClip additionalClip;
	AnimLib__Id IStack_5c;
	AnimLib__Id IStack_58;
	AnimLib__Id IStack_54;
	AnimLib__Id IStack_50;
	AnimLib__Id IStack_4c;
	HAnimClip aHStack_48 [2];

	newAlpha = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
	uVar3 = 0;
	if (sector == 1) {
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimTwoStart,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_58)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_58), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_58))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_AimTwoStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimTwoEnd;
	}
	else if (sector < 2) {
		if (sector != 0) goto LAB_00255880;
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimOneStart,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_5c)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_5c), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_AimOneStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimOneEnd;
	}
	else if (sector == 2) {
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimThreeStart,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_54)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_54), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_54))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_AimThreeStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimThreeEnd;
	}
	else {
		if (sector != 3) goto LAB_00255880;
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimFourStart,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_50)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_50))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_AimFourStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimFourEnd;
	}
	uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													eCharPositionType_GenericPosition,eVar4,false);
	LAB_00255880:
	this_00 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_4c)) AnimLib__Id(uVar3);
	additionalClip = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_4c);
	((AnimLib__Id *)(&IStack_4c))->~AnimLib__Id();
	aHStack_48[0].m_piClipIndex = additionalClip.m_piClipIndex;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(additionalClip);
	((HAnimClip *)(aHStack_48))->~HAnimClip();
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetClipTime(newAlpha);
	((HAnimClip *)(&additionalClip))->~HAnimClip();
	return;
}

// 0x255908 OnFootStateMachine::SetEnterVehicleMode
void OnFootStateMachine::SetEnterVehicleMode() {
	this->m_overlayMode = eOnFootOverlayMode_NULLMode;
	if ((&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
		this->m_data->m_overlayAnimType = eAnimType_None;
	}
	CharacterData *data = this->m_data;
	this->m_ignoreDoor = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{data->m_requestedVehicle.m_pPointer}, data->m_door,
										this->m_doorPosition, this->m_doorPart, 0.5f);
	CAutoPtr_const_IVehicleSpecification_int_ spec = (this->m_data->m_requestedVehicle).m_pPointer->GetSpecification();
	Type__6_7852 driveType = VerifyVehicleDriveType(spec);
	data = this->m_data;
	MAv4 worldPosition;
	GetDoorAnimStartPosition(CAutoPtr_const_IVehicle_int_{data->m_requestedVehicle.m_pPointer}, data->m_door,
							 (bool)(this->m_ignoreDoor ^ 1), worldPosition);
	data = this->m_data;
	float delta[4];
	for (int i = 0; i < 4; i++) {
		delta[i] = AP_F4(worldPosition.m_Vector)[i] - AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i];
	}
	float vertical = ABS(delta[1]);
	bool bikeTilted = false;
	spec = data->m_requestedVehicle.m_pPointer->GetSpecification();
	if (((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling) {
		float cosLimit = vu0_cos(vu0_from_bits(0x4016cbe4));
		MAm4 bikeM = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
		if (AP_F4(bikeM.m_Matrix.col[1])[1] < cosLimit) {
			vertical = 0.0f;
			bikeTilted = true;
		}
	}
	delta[1] = 0.0f;
	data = this->m_data;
	if (data->m_eRoleInLife == eCharacterRole_Player) {
		// PS2: VU0 four-lane dot product, ((x + y) + z) + w
		float distSq = ((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]) + delta[3] * delta[3];
		if (0.09f < distSq || 0.325f < vertical) {
			for (int i = 0; i < 4; i++) {
				AP_F4(data->m_requestedCentre.m_Vector)[i] = 0.0f;
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_requestedUp.m_Vector)[i] = 0.0f;
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_requestedHeading.m_Vector)[i] = 0.0f;
			}
			data = this->m_data;
			this->m_requestedDoor = data->m_door;
			data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetIn;
			this->SetupForWalk(this->m_dashSpeed);
			this->m_fullBodyMode = eOnFootFullBodyMode_EnterWalkMode;
			return;
		}
	}
	this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	this->m_character->NotifyObservers(ENotification_StartedAttemptingToGetIn, this->m_data->m_door, EDetails_None);
	this->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetIn;
	this->m_data->m_animDriveType = driveType;
	MAv4 v4AnimationOffset;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	this->m_requestedDoor = this->m_data->m_door;
	MAv4 vUp;
	AP_F4(vUp.m_Vector)[0] = 0.0f;
	AP_F4(vUp.m_Vector)[1] = 1.0f;
	AP_F4(vUp.m_Vector)[2] = 0.0f;
	AP_F4(vUp.m_Vector)[3] = 0.0f;
	spec = (this->m_data->m_requestedVehicle).m_pPointer->GetSpecification();
	bool bike = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling;
	// PS2 only fills the heading column of the matrix it passes; the vehicle matrix carries the same heading
	MAm4 vehicleM = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	if (bike && bikeTilted) {
		AP_F4(worldPosition.m_Vector)[1] = AP_F4(this->m_data->m_m4Matrix.m_Matrix.col[3])[1];
	}
	MAm4 matchM = this->m_character->GetMatrixByUpWithHeading(vehicleM, vUp);
	data = this->m_data;
	data->m_m4Matrix = matchM;
	this->m_data->m_m4Matrix.m_Matrix.col[3] = worldPosition.m_Vector;
	data = this->m_data;
	data->m_requestedCentre.m_Vector = data->m_m4Matrix.m_Matrix.col[3];
	data = this->m_data;
	data->m_requestedUp.m_Vector = data->m_m4Matrix.m_Matrix.col[1];
	data = this->m_data;
	data->m_requestedHeading.m_Vector = data->m_m4Matrix.m_Matrix.col[2];
	if (bike) {
		this->SetupGetInBike(v4AnimationOffset, bikeTilted);
		this->m_bEnterExitIsBike = true;
	}
	else {
		this->SetupGetInCar();
		if (this->m_ignoreDoor && !((uint)((int)this->m_eReason - 2) < 2)) {
			this->SetupGetInUprightCar(v4AnimationOffset, this->m_requestedDoor, this->m_animsArray[0], eAnimType_Undef);
		}
		this->m_bEnterExitIsBike = false;
	}
	this->m_animArrayIndex = 0;
	data = this->m_data;
	eAnimType animType = this->m_animsArray[0];
	uint32 hash_code = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
									   data->m_animDriveType, data->m_weaponAnimType,
									   data->m_animPositionType, animType, false);
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	data = this->m_data;
	HAnimControl *control = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id aIStack_80 [8];
	new ((void *)(aIStack_80)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = control->PlayAnimation(*(AnimLib__Id *)(aIStack_80), 0, -1.0f);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_80))->~AnimLib__Id();
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = animType;
	}
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.SetPlaybackSpeed(1.0f);
	}
	this->SetVelocityFromAnimWithOffset(v4AnimationOffset, this->m_data->m_bAnimLinearIsWorld, true);
	this->SetRotationFromAnim();
	data = this->m_data;
	data->m_enterExitReason = data->m_requestedEnterExitReason;
	this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	bool hijack = false;
	if ((uint)((int)this->m_eReason - 2) < 2 || this->m_data->m_previousDriver.m_pPointer != (ICharacter *)nullptr) {
		hijack = true;
	}
	else if (this->m_data->m_willEnter.m_drive != 0 && this->m_requestedDoor == EVehicleDoor_FrontRight) {
		CAutoPtr_ICharacter_int_ driver = this->m_data->m_requestedVehicle.m_pPointer->GetDriver();
		hijack = driver.m_pPointer != (ICharacter *)nullptr;
	}
	this->m_character->NotifyObservers(ENotification_StartedGettingIn, this->m_data->m_door, (EDetails)hijack);
	this->m_data->m_embarkationState = EDriverEmbarkationState_GettingIn;
	this->m_fullBodyMode = eOnFootFullBodyMode_EnterVehicleMode;
}

// 0x255fd8 OnFootStateMachine::EnterVehicleMode
void OnFootStateMachine::EnterVehicleMode() {
	ICharacter *pIVar1;
	HAnimControl *pHVar2;
	IVehicle *pIVar4;
	eAnimType animType;
	bool bVar6;
	MAv4ref v4Offset;
	bool bVar7;
	bool bVar8;
	int hash;
	eCharPositionType eVar10;
	CAutoPtr_IVehicle_int_ CVar11;
	CAutoPtr_IVehicle_int_ CVar12;
	CAutoPtr_ICharacter_int_ CVar13;
	EEnterExitVehicleReason EVar14;
	MAv4 *pMVar15;
	CAutoPtr_const_IVehicleSpecification_int_ CVar16;
	EFactoryType EVar17;
	uint32 hash_code;
	ulong uVar19;
	MAv4 abortVelocity;
	CCharacter *pCVar24;
	EVehicleDoor door;
	float fVar25;
	float fVar26;
	float fVar27;
	float fVar28;
	float fVar29;
	float fVar30;
	float fVar31;
	float fVar32;
	float fVar33;
	float fVar34;
	float fVar35;
	CharacterData *pCVar37;
	bool bNoWeapon;
	MAreal MVar38;
	float fVar39;
	float fVar40;
	float fVar41;
	float fVar42;
	MAm4 vehicleMat;
	MAv4 offset;
	sSimpleInstruction_eMsgDriverEnterVehicle_ msg;
	MAv4 v4AnimationOffset;
	AnimLib__Id aIStack_60 [4];

	fVar42 = 1.0f;
	fVar41 = 0.0f;
	fVar40 = 0.0f;
	fVar39 = 0.0f;
	bVar7 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar7) {
		bVar7 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::IsFinished();
		if (bVar7) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
			this->m_data->m_overlayAnimType = eAnimType_None;
			pCVar24 = this->m_character;
		}
		else {
			pCVar24 = this->m_character;
		}
	}
	else {
		pCVar24 = this->m_character;
	}
	bVar7 = (pCVar24)->IsDead();
	if ((bVar7) && (bVar7 = this->IsOnFloor(), bVar7)) {
		OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_AbortedGettingIn);
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_animEnterExitArrayIndex = -1;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_doorPart = PST_NONE;
		this->m_doorPosition = 0.0f;
		this->m_ignoreDoor = true;
		this->SetDeadMode();
		return;
	}
	bVar7 = this->IsOnFloor();
	if (bVar7) {
		CVar11.m_pPointer = (this->m_data->m_requestedVehicle).m_pPointer;
		bVar7 = this->IsEnterExitVehicleStationary(CVar11);
		if (bVar7) {
			pCVar37 = this->m_data;
		}
		else {
			abortVelocity =
					((CVar11.m_pPointer))->GetVelocity();
			bVar7 = this->EnterExitVehicleAbort(abortVelocity, false);
			if (bVar7) {
				this->ForceMatrixUpright();
				pCVar37 = this->m_data;
				bVar7 = true;
				fVar25 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[1];
				fVar26 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[2];
				fVar27 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[3];
				fVar28 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[0];
				fVar29 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[1];
				fVar30 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[2];
				fVar31 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[3];
				fVar32 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[0];
				fVar33 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[1];
				fVar34 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[2];
				fVar35 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[3];
				fVar39 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[0];
				fVar40 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[1];
				fVar41 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[2];
				fVar42 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[3];
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[0] = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[0];
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[1] = fVar25;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[2] = fVar26;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[3] = fVar27;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[0] = fVar39;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[1] = fVar40;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[2] = fVar41;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[3] = fVar42;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[0] = fVar28;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[1] = fVar29;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[2] = fVar30;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[3] = fVar31;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[0] = fVar32;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[1] = fVar33;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[2] = fVar34;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[3] = fVar35;
				goto LAB_00256b38;
			}
			pCVar37 = this->m_data;
		}
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar7 = ((HAnimInstance *)(&pCVar37->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar7) {
		return;
	}
	hash = this->m_animArrayIndex + 1;
	this->m_animArrayIndex = hash;
	if (this->m_animEnterExitArrayIndex == hash) {
		MVar38 = CharacterData::GetAnimationEventTime(this->m_data,this->m_animsArray[this->m_animEnterExitArrayIndex],0x90);
		if ((MVar38 < 0.0f) || (0.5f < MVar38)) {
			this->m_animEnterExitArrayIndex = -1;
			goto LAB_002561e0;
		}
		hash = this->m_animArrayIndex;
	}
	else {
	LAB_002561e0:
		hash = this->m_animArrayIndex;
	}
	if (this->m_animsArray[hash] == eAnimType_Shuffle) {
		pCVar37 = this->m_data;
		if ((pCVar37->m_previousDriver).m_pPointer == (ICharacter *)nullptr) {
			if ((pCVar37->m_willEnter.m_drive != 0) && (this->m_requestedDoor == EVehicleDoor_FrontRight)) {
				pIVar4 = (pCVar37->m_requestedVehicle).m_pPointer;
				CVar13 = (pIVar4)->GetDriver()
				;
				(this->m_data->m_previousDriver).m_pPointer = CVar13.m_pPointer;
			}
		}
		else {
			pIVar4 = (pCVar37->m_requestedVehicle).m_pPointer;
			CVar13 = (pIVar4)->GetDriver();
			if (CVar13.m_pPointer != (this->m_data->m_previousDriver).m_pPointer) {
				(this->m_data->m_previousDriver).m_pPointer = CVar13.m_pPointer;
			}
		}
		this->KickOutPreviousDriver(true);
		if (this->m_data->m_health == 0.0f) {
			hash = this->m_animArrayIndex;
			if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
				this->m_animsArray[hash] = eAnimType_End;
				pCVar37 = this->m_data;
				pCVar37->m_willEnter.m_drive = 0;
				hash = this->m_animArrayIndex;
			}
		}
		else {
			hash = this->m_animArrayIndex;
		}
	}
	else {
		hash = this->m_animArrayIndex;
	}
	if (this->m_animsArray[hash] != eAnimType_End) {
		AP_F4(v4AnimationOffset.m_Vector)[0] = fVar39 - fVar39;
		AP_F4(v4AnimationOffset.m_Vector)[1] = fVar40 - fVar40;
		AP_F4(v4AnimationOffset.m_Vector)[2] = fVar41 - fVar41;
		AP_F4(v4AnimationOffset.m_Vector)[3] = fVar42 - fVar42;
		pIVar4 = (this->m_data->m_requestedVehicle).m_pPointer;
		CVar16 = (pIVar4)->GetSpecification();
		EVar17 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar16.m_pPointer))->CVehicleSpecification::GetHandlingType();
		if (EVar17 == EFactoryType_Bike_Handling) {
			if ((uint)(this->m_animsArray[this->m_animArrayIndex] + ~eAnimType_Hijack) < 2) {
				this->SetupGetInUprightBike(v4AnimationOffset, this->m_animsArray[this->m_animArrayIndex]);
			}
			hash = this->m_animArrayIndex;
		}
		else {
			hash = this->m_animArrayIndex;
			if ((this->m_animsArray[hash + 1] == eAnimType_End) ||
				(this->m_animsArray[hash + 1] == eAnimType_Shuffle)) {
				door = EVehicleDoor_FrontLeft;
				if (this->m_animsArray[hash] != eAnimType_Shuffle) {
					door = this->m_requestedDoor;
				}
				this->SetupGetInUprightCar(v4AnimationOffset, door, this->m_animsArray[hash], eAnimType_Undef)
				;
				hash = this->m_animArrayIndex;
			}
			else {
				hash = this->m_animArrayIndex;
			}
		}
		pCVar37 = this->m_data;
		animType = this->m_animsArray[hash];
		hash_code = GetBestHashCode(pCVar37->m_characterAnimationType,pCVar37->m_skinGenericAnimType,
																pCVar37->m_animDriveType,pCVar37->m_weaponAnimType,
																pCVar37->m_animPositionType,animType,false);
		bVar7 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar7) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar37 = this->m_data;
		}
		else {
			pCVar37 = this->m_data;
		}
		pHVar2 = (pCVar37->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_60)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, -1.0f);
			(pCVar37->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
		bVar7 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar7) {
			this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			this->m_data->m_fullBodyAnimType = animType;
		}
		bVar7 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar7) {
			((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetPlaybackSpeed(1.0f);
			pCVar37 = this->m_data;
		}
		else {
			pCVar37 = this->m_data;
		}
		AP_F4(v4Offset.m_Vector)[1] = AP_F4(v4AnimationOffset.m_Vector)[1];
		AP_F4(v4Offset.m_Vector)[0] = AP_F4(v4AnimationOffset.m_Vector)[0];
		AP_F4(v4Offset.m_Vector)[2] = AP_F4(v4AnimationOffset.m_Vector)[2];
		AP_F4(v4Offset.m_Vector)[3] = AP_F4(v4AnimationOffset.m_Vector)[3];
		this->SetVelocityFromAnimWithOffset(v4Offset, pCVar37->m_bAnimLinearIsWorld, true);
		this->SetRotationFromAnim();
		return;
	}
	pCVar37 = this->m_data;
	pIVar1 = (pCVar37->m_previousDriver).m_pPointer;
	bVar7 = false;
	if (pIVar1 != (ICharacter *)nullptr) {
		bVar7 = (pIVar1)->IsDead();
		pCVar37 = this->m_data;
	}
	bVar6 = false;
	(pCVar37->m_previousDriver).m_pPointer = (ICharacter *)nullptr;
	bNoWeapon = true;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_animEnterExitArrayIndex = -1;
	this->m_animArrayIndex = -1;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[3] = fVar42 - fVar42;
	this->m_eReason = eChangeVehicle_None;
	this->m_bEnterExitIsBike = false;
	pCVar37 = this->m_data;
	if ((pCVar37->m_willEnter.m_drive != 0) && (this->m_requestedDoor == EVehicleDoor_FrontRight)) {
		pCVar37->m_door = EVehicleDoor_FrontLeft;
		bVar6 = true;
		eVar10 = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
		this->m_data->m_animPositionType = eVar10;
		pCVar37 = this->m_data;
	}
	this->m_requestedDoor = EVehicleDoor_Undef;
	pHVar2 = (pCVar37->m_piAnimControl).m_pPointer;
	bVar8 = (&pCVar37->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
	;
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar8) {
		bNoWeapon = this->m_data->m_overlayAnimType != eAnimType_HolsterGun;
		if (bNoWeapon) {
			((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
			this->m_data->m_overlayAnimType = eAnimType_None;
		}
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
	;
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_additiveAnim, 0.2f);
		this->m_data->m_additiveAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_breatheAdditiveAnim, 0.2f);
		this->m_data->m_breatheAdditiveAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_turnAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_turnAdditiveAnim, 0.2f);
		this->m_data->m_turnAdditiveAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	((HAnimControl *)((pCVar37->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(0, 1.0f);
	((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, 1.0f);
	((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
	CVar11 = (this->m_character)->GetEnteringVehicle();
	pCVar37 = this->m_data;
	if (pCVar37->m_willEnter.m_sit == 0) {
		OnFootStateMachine::ExitVehicleDetach(pCVar37, this->m_character, EDetails_OutOfVehicle_AbortedGettingIn);
		pCVar37 = this->m_data;
	}
	else {
		pCVar37->m_bAnimLinearIsWorld = true;
		pCVar37->m_bAnimateRootInWorld = true;
		CVar12 = (this->m_character)->GetEnteringVehicle();
		GetSeatedOffset(CAutoPtr_const_IVehicle_int_{CVar12.m_pPointer},this->m_data->m_door, offset);
		CVar12 = (this->m_character)->GetEnteringVehicle();
		{
			// upcast (PS2: +4 to the IGetMatrix base, null stays null)
			IGetMatrix *attach = CVar12.m_pPointer;
			(this->m_data->m_piAttachMatrix).m_pPointer = attach;
		}
		pCVar37 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar37->m_v4AttachOffset).m_Vector)[i] = AP_F4(offset.m_Vector)[i];
		}
		MVar38 = -3.40282347e+38f;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[3];
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[0] = fVar39 + 0.0f;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[1] = fVar40 + 0.0f;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[2] = fVar41 + 0.0f;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[3] = fVar25;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[1];
		fVar26 = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[2];
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[0] = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[0];
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[1] = fVar25;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[2] = fVar26;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[3] = fVar42 * 0.0f;
		this->m_data->m_fRootTimer = 0.0f;
		this->m_data->m_fRootDuration = MVar38;
		pCVar37 = this->m_data;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[0] = fVar39 * fVar39;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[1] = fVar40 * fVar40;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[2] = fVar41 * fVar41;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[3] = fVar42 * fVar42;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[1];
		fVar26 = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[2];
		fVar27 = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[3];
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[0];
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar25;
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar26;
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar27;
		pCVar37 = this->m_data;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[0] = fVar39 * fVar39;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[1] = fVar40 * fVar40;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[2] = fVar41 * fVar41;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[3] = fVar42 * fVar42;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[1];
		fVar26 = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[2];
		fVar27 = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[3];
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[0];
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[1] = fVar25;
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[2] = fVar26;
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[3] = fVar27;
		this->m_data->m_embarkationState = EDriverEmbarkationState_Driving;
		this->m_data->m_enterExitReason = eChangeVehicle_None;
		this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
		CVar12 = (this->m_character)->GetEnteringVehicle();
		this->m_character->CCharacter::SetVehicle(CVar12);
		this->m_character->CCharacter::ReleaseEnteringVehicle(true);
		(this->m_character)->NotifyObservers(ENotification_InVehicle, this->m_data->m_door, (EDetails)(this->m_data->m_animPositionType != eCharPositionType_Driver));
		pCVar37 = this->m_data;
	}
	if (pCVar37->m_willEnter.m_sit != 0) {
		pIVar4 = (pCVar37->m_vehicle).m_pPointer;
		if (pCVar37->m_animPositionType == eCharPositionType_Driver) {
			(pIVar4)->SetDriver(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
			msg.msgid = eMsgDriverEnterVehicle;
			pIVar4 = (this->m_data->m_vehicle).m_pPointer;
			(pIVar4)->SendVehicleMessage(*(IVehicleMessage *)&msg);
		}
		else {
			(pIVar4)->AddPassenger(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
		}
		pCVar37 = this->m_data;
		if (bVar6) {
			CVar13 = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::FindEnterExitCharacterInVehicle(pCVar37->m_vehicle, pCVar37->m_door);
			if (CVar13.m_pPointer == (ICharacter *)nullptr) {
				pCVar37 = this->m_data;
			}
			else {
				EVar14 = ((CVar13.m_pPointer))->GetEnterExitReason();
				if (EVar14 < eChangeVehicle_OnOwnAccord) {
					EVar14 = ((CVar13.m_pPointer))->GetRequestedEnterExitReason();
				}
				bVar7 = EVar14 == eChangeVehicle_ForcedExit;
				pCVar37 = this->m_data;
			}
		}
		if (pCVar37->m_willEnter.m_sit != 0) {
			((CCharacterLineOfSight *)(&pCVar37->m_cLineOfSight))->CCharacterLineOfSight::Initialise(0.40142575f);
			pMVar15 = &CharacterData::VehicleToShootOffset(this->m_data->m_animDriveType,this->m_data->m_animPositionType);
			this->m_character->CCharacter::SetShootPositionOffset(*pMVar15);
			pIVar4 = (this->m_data->m_vehicle).m_pPointer;
			CVar16 = (pIVar4)->GetSpecification();
			EVar17 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar16.m_pPointer))->CVehicleSpecification::GetHandlingType();
			if (EVar17 == EFactoryType_Bike_Handling) {
				((OnBikeStateMachine *)(&this->m_data->m_onBikeStateMachine))->OnBikeStateMachine::EnteredVehicle(bNoWeapon);
				this->m_fullBodyMode = eOnFootFullBodyMode_NULLMode;
			}
			else {
				bVar8 = false;
				if (bVar7 != false) {
					bVar8 = bVar6;
				}
				((InCarStateMachine *)(&this->m_data->m_inCarStateMachine))->InCarStateMachine::EnteredVehicle(bVar8, bNoWeapon);
				this->m_fullBodyMode = eOnFootFullBodyMode_NULLMode;
			}
			this->m_overlayMode = eOnFootOverlayMode_NULLMode;
			return;
		}
	}
	pCVar37->m_onMissionTruck = true;
	(this->m_character)->NotifyObservers(ENotification_StartedAttemptingToGetOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_OutOfVehicle, this->m_data->m_door, EDetails_None);
	this->m_character->CCharacter::ReleaseEnteringVehicle(true);
	((CCharacterLineOfSight *)(&this->m_data->m_cLineOfSight))->CCharacterLineOfSight::Initialise(_21CCharacterLineOfSight_MaxLOSAngle);
	pMVar15 = &CharacterData::VehicleToShootOffset(None,eCharPositionType_GenericPosition);
	this->m_character->CCharacter::SetShootPositionOffset(*pMVar15);
	this->m_data->m_animDriveType = None;
	this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
	(this->m_data->m_animState).m_condition = eACond_Default;
	(this->m_data->m_animState).m_state = eAState_Default;
	{
		MAm4 vehicleM = CVar11.m_pPointer->GetMatrix();
		// attach offset = transpose(rotation of vehicleM) * (position - vehicleM.col3)
		const float *c0 = AP_F4(vehicleM.m_Matrix.col[0]);
		const float *c1 = AP_F4(vehicleM.m_Matrix.col[1]);
		const float *c2 = AP_F4(vehicleM.m_Matrix.col[2]);
		const float *c3 = AP_F4(vehicleM.m_Matrix.col[3]);
		// transpose off-diagonal is vadd vf0+ (asm 0x256a0c-0x256a5c)
		float t0[4] = {c0[0], vu0_add(0.0f, c1[0]), vu0_add(0.0f, c2[0]), c0[3]};
		float t1[4] = {vu0_add(0.0f, c0[1]), c1[1], vu0_add(0.0f, c2[1]), c1[3]};
		float t2[4] = {vu0_add(0.0f, c0[2]), vu0_add(0.0f, c1[2]), c2[2], c2[3]};
		CharacterData *data = this->m_data;
		float d[4];
		for (int i = 0; i < 4; i++) {
			d[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] - c3[i];
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(data->m_v4AttachOffset.m_Vector)[i] = ((t0[i] * d[0] + t1[i] * d[1]) + t2[i] * d[2]) + c3[i] * d[3];
		}
		AP_F4(this->m_data->m_v4AttachOffset.m_Vector)[3] = 1.0f;
		{
			// upcast (PS2: +4 to the IGetMatrix base, null stays null)
			IGetMatrix *attach = CVar11.m_pPointer;
			(this->m_data->m_piAttachMatrix).m_pPointer = attach;
		}
		// PS2: xyz = 0 + 0, w = 1 * 0
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_qAttachOffset.m_Quaternion)[i] = 0.0f;
		}
		this->m_data->m_fRootTimer = 0.0f;
		this->m_data->m_fRootDuration = -3.40282347e+38f;
		data = this->m_data;
		AP_F4(data->m_qStartRoot.m_Quaternion)[0] = 0.0f;
		AP_F4(data->m_qStartRoot.m_Quaternion)[1] = 0.0f;
		AP_F4(data->m_qStartRoot.m_Quaternion)[2] = 0.0f;
		AP_F4(data->m_qStartRoot.m_Quaternion)[3] = 1.0f;
		data = this->m_data;
		data->m_qEndRoot = data->m_qStartRoot;
		data = this->m_data;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[0] = 0.0f;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[1] = 0.0f;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[2] = 0.0f;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[3] = 1.0f;
		data = this->m_data;
		data->m_qPrevAnimatedRoot = data->m_qAnimatedRoot;
	}
	bVar7 = false;
	LAB_00256b38:
	this->SetIdleMode(bVar7);
	this->SetIdleOverlayMode();
	return;
}

// 0x256d78 OnFootStateMachine::EnterWalkMode
void OnFootStateMachine::EnterWalkMode() {
	CharacterData *data = this->m_data;
	MAv4 worldPosition;
	GetDoorAnimStartPosition(CAutoPtr_const_IVehicle_int_{data->m_requestedVehicle.m_pPointer}, data->m_door,
						(bool)(this->m_ignoreDoor ^ 1), worldPosition);
	data = this->m_data;
	float delta[4];
	for (int i = 0; i < 4; i++) {
		delta[i] = AP_F4(worldPosition.m_Vector)[i] - AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i];
	}
	float vertical = ABS(delta[1]);
	CAutoPtr_const_IVehicleSpecification_int_ spec = (data->m_requestedVehicle.m_pPointer)->GetSpecification();
	EFactoryType handling = ((CVehicleSpecification *)spec.m_pPointer)->CVehicleSpecification::GetHandlingType();
	if (handling == EFactoryType_Bike_Handling) {
		float cosLimit = vu0_cos(vu0_from_bits(0x4016cbe4));
		MAm4 bikeMatrix = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
		if (AP_F4(bikeMatrix.m_Matrix.col[1])[1] < cosLimit) {
			vertical = 0.0f;
		}
	}
	data = this->m_data;
	float *walk = AP_F4(data->m_requestedWalkVelocity.m_Vector);
	bool blocked;
	// PS2: VU0 four-lane dot products, ((x + y) + z) + w
	if (1e-05f < sqrtf(((walk[0] * walk[0] + walk[1] * walk[1]) + walk[2] * walk[2]) + walk[3] * walk[3])) {
		blocked = true;
	}
	else {
		MAv4 position;
		for (int i = 0; i < 4; i++) {
			AP_F4(position.m_Vector)[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] + walk[i] * 0.033333335f;
		}
		CAutoPtr_ICharacter_int_ other = this->m_character->CCharacter::GetCharacterByCollision(position, 1e-05f);
		blocked = other.m_pPointer != (ICharacter *)nullptr;
	}
	delta[1] = 0.0f;
	float distSq = ((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]) + delta[3] * delta[3];
	if (distSq < 0.010000001f && vertical <= 0.325f) {
		this->SetEnterVehicleMode();
		return;
	}
	if (100.0f < distSq || 0.325f < vertical || blocked) {
		this->m_bEnterExitIsBike = false;
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_eReason = eChangeVehicle_Undef;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_character->ReleaseEnteringVehicle(true);
		this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
		this->m_data->m_enterExitReason = eChangeVehicle_Undef;
		this->m_data->m_willEnter.m_drive = 0;
		this->m_data->m_willEnter.m_sit = 1;
		this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_requestedWalkVelocity.m_Vector)[i] = 0.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
		}
		this->m_data->m_animLinearRotationY = 0.0f;
		this->SetIdleMode(true);
		this->SetIdleOverlayMode();
		return;
	}
	data = this->m_data;
	walk = AP_F4(data->m_requestedWalkVelocity.m_Vector);
	for (int i = 0; i < 4; i++) {
		walk[i] = delta[i] * 30.0f;
	}
	float scale = sqrtf(((walk[0] * walk[0] + walk[1] * walk[1]) + walk[2] * walk[2]) + walk[3] * walk[3]);
	if (this->m_dashSpeed < scale) {
		float inv = 1.0f / scale;
		for (int i = 0; i < 4; i++) {
			walk[i] = walk[i] * inv;
		}
		float dash = this->m_dashSpeed;
		for (int i = 0; i < 4; i++) {
			walk[i] = walk[i] * dash;
		}
		scale = this->m_dashSpeed;
	}
	float current = this->m_desiredCurrentWalkSpeed;
	float speed = sqrtf(((walk[0] * walk[0] + walk[1] * walk[1]) + walk[2] * walk[2]) + walk[3] * walk[3]);
	float next;
	bool overshoot;
	if (current < speed) {
		next = current + this->m_dashSpeed * 0.06666667f;
		overshoot = speed < next;
	}
	else {
		next = current - this->m_dashSpeed;
		overshoot = next < speed;
	}
	this->m_desiredCurrentWalkSpeed = next;
	if (overshoot) {
		this->m_desiredCurrentWalkSpeed = speed;
	}
	data = this->m_data;
	float inv = 1.0f / scale;
	float dir[4];
	for (int i = 0; i < 4; i++) {
		dir[i] = AP_F4(data->m_requestedWalkVelocity.m_Vector)[i] * inv;
	}
	dir[1] = 0.0f;
	// PS2: vrsqrt Q = 1 / sqrt(dot), then vmulq
	float q = 1.0f / sqrtf(((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]) + dir[3] * dir[3]);
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] = dir[i] * q;
	}
	data = this->m_data;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[1] = 1.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[2] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[3] = 0.0f;
	data = this->m_data;
	// side = up x forward (VU0 outer product), w = 0
	const float *up = AP_F4(data->m_m4Matrix.m_Matrix.col[1]);
	const float *fw = AP_F4(data->m_m4Matrix.m_Matrix.col[2]);
	float side[4];
	side[0] = up[1] * fw[2] - fw[1] * up[2];
	side[1] = up[2] * fw[0] - fw[2] * up[0];
	side[2] = up[0] * fw[1] - fw[0] * up[1];
	side[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] = side[i];
	}
	this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
}

// 0x257210 OnFootStateMachine::ForceMatrixUpright
void OnFootStateMachine::ForceMatrixUpright() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 flatZ;
	// MAreal result;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
  CharacterData *pCVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float m4Matrix_y;
  float m4Matrix_z;
  
  pCVar1 = this->m_data;
  fVar3 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0];
  fVar4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2];
  fVar5 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[3];
  fVar2 = SQRT(fVar3 * fVar3 + 0.0f + fVar4 * fVar4 + fVar5 * fVar5);
  if (0.01f < fVar2) {
    fVar2 = 1.0f / fVar2;
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[2], fVar3 * fVar2, fVar2 * 0.0f, fVar4 * fVar2, fVar5 * fVar2);
  }
  else {
    AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  }
  pCVar1 = this->m_data;
  AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  pCVar1 = this->m_data;
  fVar3 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[0];
  fVar4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[1];
  fVar5 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[1])[2];
  fVar2 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0];
  m4Matrix_y = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1];
  m4Matrix_z = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2];
  AP_SET4((pCVar1->m_m4Matrix).m_Matrix.col[0], fVar4 * m4Matrix_z - m4Matrix_y * fVar5, fVar5 * fVar2 - m4Matrix_z * fVar3, fVar3 * m4Matrix_y - fVar2 * fVar4, 0.0f);
  return;
}

// 0x257300 OnFootStateMachine::SetupForWalk
void OnFootStateMachine::SetupForWalk(float startSpeed) {
	HAnimControl *id;
	void *pvVar1;
	bool bVar2;
	uint32 uVar3;
	uint32 hash_code;
	uint32 hash_code_00;
	HAnimClip clip;
	HAnimClip clip_00;
	eAnimType eVar4;
	CharacterData *pCVar5;
	HAnimClip runClip;
	HAnimClip runClip__s4;
	HAnimClip runClip__s8;
	AnimLib__Id IStack_60;
	AnimLib__Id IStack_5c;
	AnimLib__Id IStack_58;
	AnimLib__Id IStack_54;
	HAnimClip HStack_50;
	HAnimClip HStack_4c;
	HAnimClip aHStack_48 [2];

	this->m_walkSpeedMultiplier = 1.0f;
	this->m_actualCurrentWalkSpeed = startSpeed;
	this->m_desiredCurrentWalkSpeed = startSpeed;
	this->m_walkToRunBlending = false;
	this->m_runToWalkBlending = false;
	pCVar5 = this->m_data;
	uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													eCharPositionType_GenericPosition,eAnimType_Run,false);
	pCVar5 = this->m_data;
	hash_code = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															eCharPositionType_GenericPosition,eAnimType_Dash,false);
	pCVar5 = this->m_data;
	hash_code_00 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
																pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
																eCharPositionType_GenericPosition,eAnimType_CrouchWalk,false);
	pvVar1 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_60)) AnimLib__Id(uVar3);
	runClip = ((HAnimSystem *)(pvVar1))->HAnimSystem::GetClip(IStack_60);
	((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
	pvVar1 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_5c)) AnimLib__Id(hash_code);
	clip = ((HAnimSystem *)(pvVar1))->HAnimSystem::GetClip(IStack_5c);
	((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
	pvVar1 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_58)) AnimLib__Id(hash_code_00);
	clip_00 = ((HAnimSystem *)(pvVar1))->HAnimSystem::GetClip(IStack_58);
	((AnimLib__Id *)(&IStack_58))->~AnimLib__Id();
	pCVar5 = this->m_data;
	uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													pCVar5->m_animPositionType,eAnimType_Walk,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	id = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(&IStack_54)) AnimLib__Id(uVar3);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(&IStack_54), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(&IStack_54))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar4 = eAnimType_Undef;
	if (bVar2) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar4 = eAnimType_Walk;
	}
	pCVar5->m_fullBodyAnimType = eVar4;
	HStack_50.m_piClipIndex = runClip.m_piClipIndex;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(runClip);
	((HAnimClip *)(&HStack_50))->~HAnimClip();
	HStack_4c = clip;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(clip);
	((HAnimClip *)(&HStack_4c))->~HAnimClip();
	aHStack_48[0] = clip_00;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(clip_00);
	((HAnimClip *)(aHStack_48))->~HAnimClip();
	((HAnimClip *)(&runClip__s8))->~HAnimClip();
	((HAnimClip *)(&runClip__s4))->~HAnimClip();
	((HAnimClip *)(&runClip))->~HAnimClip();
	return;
}

// 0x2575f0 OnFootStateMachine::WalkMode
void OnFootStateMachine::WalkMode() {
	// locals in the PS2 build (incl. inlined callees):
	// float desiredSpeed;
	// MAreal result;
	// float time;
	// MAreal dummy;
  bool bVar1;
  CharacterData *dummy2;
  float fVar3;
  MAreal newAlpha;
  float fVar4;
  float result2;
  float fVar6;
  float fVar7;
  float fVar8;
  float requestedWalkVelocity_y;
  float requestedWalkVelocity_z;
  float requestedWalkVelocity_w;
  MAv4ref normalisedDestinationVector;
  
  fVar3 = 0.0f;
  fVar6 = 0.0f;
  fVar7 = 0.0f;
  fVar8 = 0.0f;
  this->m_overlayRequests = eOnFootOverlayRequests_WalkHold;
  dummy2 = this->m_data;
  if (dummy2->m_crouchRequested == false) {
    if ((dummy2->m_requestedGetOutOfTheWayLeft == false) && (dummy2->m_requestedGetOutOfTheWayRight == false)) {
      fVar4 = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[0];
      requestedWalkVelocity_y = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[1];
      requestedWalkVelocity_z = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[2];
      requestedWalkVelocity_w = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[3];
      result2 = this->m_desiredCurrentWalkSpeed;
      fVar4 = SQRT(fVar4 * fVar4 + requestedWalkVelocity_y * requestedWalkVelocity_y + requestedWalkVelocity_z * requestedWalkVelocity_z + requestedWalkVelocity_w * requestedWalkVelocity_w);
      if (result2 < fVar4) {
        result2 = result2 + this->m_dashSpeed * 0.06666667f;
        bVar1 = fVar4 < result2;
        this->m_desiredCurrentWalkSpeed = result2;
      }
      else {
        result2 = result2 - this->m_dashSpeed;
        bVar1 = result2 < fVar4;
        this->m_desiredCurrentWalkSpeed = result2;
      }
      if (bVar1) {
        this->m_desiredCurrentWalkSpeed = fVar4;
      }
      dummy2 = this->m_data;
      if (this->m_desiredCurrentWalkSpeed < 0.3f) {
        AP_SET4((dummy2->m_animLinearVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
        if ((this->m_data->m_requestedVehicle).m_pPointer == nullptr) {
          this->SetIdleMode(false);
        }
        else {
          this->SetEnterVehicleMode();
        }
      }
      else {
        bVar1 = false;
        if (((dummy2->m_useStrafing != false) && (bVar1 = false, dummy2->m_weaponAnimType != eWeaponAnimType_None)) && (bVar1 = false, 0.3f <= fVar4)) {
          bVar1 = true;
        }
        if (bVar1) {
          newAlpha = ((HAnimInstance *)(&dummy2->m_fullBodyAnim))->GetClipTime(0);
          this->m_overlayRequests = eOnFootOverlayRequests_StrafeVerticalAim;
          this->m_currentSector = eVerticalAimType_None;
          this->DoStrafe();
          ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->SetClipTime(newAlpha);
          ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->PlayForwards();
          this->m_fullBodyMode = eOnFootFullBodyMode_StrafeMode;
        }
        else {
          bVar1 = this->CheckToDoMeleeAttack();
          if (bVar1) {
            dummy2 = this->m_data;
          }
          else {
            bVar1 = this->CheckMeleeRequested(true);
            dummy2 = this->m_data;
            if (!bVar1) {
              fVar6 = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[0];
              fVar7 = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[1];
              fVar8 = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[2];
              result2 = AP_F4((dummy2->m_requestedWalkVelocity).m_Vector)[3];
              fVar3 = SQRT(fVar6 * fVar6 + fVar7 * fVar7 + fVar8 * fVar8 + result2 * result2);
              if (0.0f < fVar3) {
                fVar3 = 1.0f / fVar3;
                AP_SET4(normalisedDestinationVector.m_Vector, fVar6 * fVar3, fVar7 * fVar3, fVar8 * fVar3, result2 * fVar3);
                this->TurnTowardsVector(normalisedDestinationVector, 0.38397244f);
              }
              this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
              this->CheckAimWeapon();
              return;
            }
          }
          AP_SET4((dummy2->m_animLinearVelocity).m_Vector, fVar3 - fVar3, fVar6 - fVar6, fVar7 - fVar7, fVar8 - fVar8);
          this->SetMeleeMode();
        }
      }
    }
    else {
      this->SetGetOutWayMode();
    }
  }
  else {
    this->m_fullBodyMode = eOnFootFullBodyMode_CrouchWalkMode;
    this->m_overlayRequests = eOnFootOverlayRequests_CrouchHold;
    this->m_crouchBlend = 0.0f;
  }
  return;
}

// 0x257870 OnFootStateMachine::StepLeanIntoTurn
void OnFootStateMachine::StepLeanIntoTurn() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 normalisedDestinationVector;
	// float speed;
	// float dot;
	// float turnAngle;
	// float amountOfLean;
	// struct MAv4 cross;
	// MAreal result;
	// MAreal s;
	// MAreal dummy;
	// MAreal cosine;
	// MAreal fResult;
	// MAreal x;
  float fVar2;
  bool bVar3;
  CAutoPtr_IVehicle_int_ CVar4;
  CharacterData *pCVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  
  if (eCharacterRole_Cop < this->m_data->m_eRoleInLife) {
    return;
  }
  CVar4 = (this->m_character)->GetEnteringVehicle();
  if (CVar4.m_pPointer == (IVehicle *)0x0) {
    CVar4 = (this->m_character)->GetVehicle();
    bVar3 = false;
    if (CVar4.m_pPointer != (IVehicle *)0x0) goto LAB_002578fc;
  }
  else {
LAB_002578fc:
    bVar3 = true;
  }
  if (bVar3) {
    pCVar5 = this->m_data;
    goto LAB_00257c2c;
  }
  bVar3 = false;
  if (((g_ModeFlagTable[this->m_fullBodyMode] & 0x20U) != 0) && (this->m_overlayMode != eOnFootOverlayMode_WalkAimMode)) {
    bVar3 = this->m_overlayMode != eOnFootOverlayMode_CrouchWalkAimMode;
  }
  pCVar5 = this->m_data;
  if (bVar3) {
    fVar8 = AP_F4((pCVar5->m_requestedWalkVelocity).m_Vector)[0];
    fVar9 = AP_F4((pCVar5->m_requestedWalkVelocity).m_Vector)[1];
    fVar2 = AP_F4((pCVar5->m_requestedWalkVelocity).m_Vector)[2];
    fVar7 = AP_F4((pCVar5->m_requestedWalkVelocity).m_Vector)[3];
    fVar10 = SQRT(fVar8 * fVar8 + fVar9 * fVar9 + fVar2 * fVar2 + fVar7 * fVar7);
    if (fVar10 <= 1e-05f) {
      fVar8 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[0];
      fVar9 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[1];
      fVar2 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[2];
      fVar7 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[3];
      goto LAB_002579c8;
    }
    fVar6 = 1.0f / fVar10;
    fVar8 = fVar8 * fVar6;
    fVar9 = fVar9 * fVar6;
    fVar2 = fVar2 * fVar6;
    fVar7 = fVar7 * fVar6;
    pCVar5 = this->m_data;
  }
  else {
    fVar8 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[0];
    fVar9 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[1];
    fVar2 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[2];
    fVar7 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[3];
LAB_002579c8:
    fVar10 = 0.0f;
    pCVar5 = this->m_data;
  }
  fVar9 = AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[0] * fVar8 +
          AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[1] * fVar9 +
          AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[2] * fVar2 +
          AP_F4((pCVar5->m_m4Matrix).m_Matrix.col[2])[3] * fVar7;
  if (fVar9 <= 1.0f) {
    if (fVar9 < -1.0f) {
      fVar9 = -1.0f;
    }
  }
  else {
    fVar9 = 1.0f;
  }
  if (fVar9 < 0.0f) {
    fVar9 = -fVar9;
    fVar9 = 3.1415927f -
            (((fVar9 * -0.0187293f + 0.074261f) * fVar9 - 0.2121144f) * fVar9 + 1.5707288f) *
            SQRT(1.0f - fVar9);
  }
  else {
    fVar9 = (((fVar9 * -0.0187293f + 0.074261f) * fVar9 - 0.2121144f) * fVar9 + 1.5707288f) *
            SQRT(1.0f - fVar9);
  }
  fVar7 = this->GetDashSpeed();
  fVar9 = fVar9 * 7.1619716f * (fVar10 / fVar7);
  if (0.0f < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[2])[2] * fVar8 - fVar2 * AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[2])[0]) {
    fVar9 = -fVar9;
  }
  if (fVar9 <= 1.0f) {
    if (fVar9 < -1.0f) {
      fVar9 = -1.0f;
      goto LAB_00257ba8;
    }
    fVar8 = this->m_filteredAmountOfLean;
  }
  else {
    fVar9 = 1.0f;
LAB_00257ba8:
    fVar8 = this->m_filteredAmountOfLean;
  }
  if (ABS(fVar9) < ABS(fVar8)) {
    fVar2 = 0.25f;
    fVar8 = fVar8 * 0.75f;
  }
  else {
    fVar2 = 0.1f;
    fVar8 = fVar8 * 0.9f;
  }
  this->m_filteredAmountOfLean = fVar8 + fVar9 * fVar2;
  if (1e-05f <= ABS(this->m_filteredAmountOfLean)) {
    if (0.0f <= this->m_filteredAmountOfLean) {
      if (this->m_data->m_turnAdditiveAnimType == eAnimType_RightTurnAdditive) {
        pCVar5 = this->m_data;
      }
      else {
        this->PlayTurnAdditiveAnim(eAnimType_RightTurnAdditive);
        ((HAnimInstance *)(&this->m_data->m_turnAdditiveAnim))->HAnimInstance::DisableTimerUpdates();
        pCVar5 = this->m_data;
      }
      ((HAnimInstance *)(&pCVar5->m_turnAdditiveAnim))->HAnimInstance::SetInputDrivenClipTime(this->m_filteredAmountOfLean, 0, false);
      return;
    }
    if (this->m_data->m_turnAdditiveAnimType == eAnimType_LeftTurnAdditive) {
      fVar8 = this->m_filteredAmountOfLean;
    }
    else {
      this->PlayTurnAdditiveAnim(eAnimType_LeftTurnAdditive);
      ((HAnimInstance *)(&this->m_data->m_turnAdditiveAnim))->HAnimInstance::DisableTimerUpdates();
      fVar8 = this->m_filteredAmountOfLean;
    }
    ((HAnimInstance *)(&this->m_data->m_turnAdditiveAnim))->HAnimInstance::SetInputDrivenClipTime(-fVar8, 0, false);
    return;
  }
  pCVar5 = this->m_data;
LAB_00257c2c:
  bVar3 = (&pCVar5->m_turnAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar3) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_turnAdditiveAnim, 0.2f);
    this->m_data->m_turnAdditiveAnimType = eAnimType_None;
  }
  return;
}

// 0x257d30 OnFootStateMachine::TurnTowardsVector
bool OnFootStateMachine::TurnTowardsVector(MAv4ref normalisedDestinationVector, float turnRate) {
	CharacterData *data = this->m_data;
	float *fwd = AP_F4(data->m_m4Matrix.m_Matrix.col[2]);
	const float *dest = AP_F4(normalisedDestinationVector.m_Vector);
	// PS2: VU0 four-lane dot product, ((x + y) + z) + w
	float dot = ((fwd[0] * dest[0] + fwd[1] * dest[1]) + fwd[2] * dest[2]) + fwd[3] * dest[3];
	float cosTurn = vu0_cos(turnRate);
	bool reached;
	if (cosTurn <= dot) {
		for (int i = 0; i < 4; i++) {
			fwd[i] = dest[i];
		}
		reached = true;
	}
	else {
		// fwd x dest: only its y decides which way to turn
		float crossY = fwd[2] * dest[0] - dest[2] * fwd[0];
		MAm4 rot;
		rot.setYRotation(0.0f < crossY ? turnRate : -turnRate);
		data = this->m_data;
		float f[4];
		for (int i = 0; i < 4; i++) {
			f[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i];
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] =
				((AP_F4(rot.m_Matrix.col[0])[i] * f[0] + AP_F4(rot.m_Matrix.col[1])[i] * f[1]) +
				 AP_F4(rot.m_Matrix.col[2])[i] * f[2]) + AP_F4(rot.m_Matrix.col[3])[i] * f[3];
		}
		reached = false;
	}
	data = this->m_data;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[1] = 1.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[2] = 0.0f;
	AP_F4(data->m_m4Matrix.m_Matrix.col[1])[3] = 0.0f;
	data = this->m_data;
	// side = up x forward (VU0 outer product), w = 0
	const float *up = AP_F4(data->m_m4Matrix.m_Matrix.col[1]);
	const float *fw = AP_F4(data->m_m4Matrix.m_Matrix.col[2]);
	float side[4];
	side[0] = up[1] * fw[2] - fw[1] * up[2];
	side[1] = up[2] * fw[0] - fw[2] * up[0];
	side[2] = up[0] * fw[1] - fw[0] * up[1];
	side[3] = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] = side[i];
	}
	return reached;
}

// 0x257e98 OnFootStateMachine::SetDrawWeaponMode
void OnFootStateMachine::SetDrawWeaponMode() {
	IWeapon *pIVar1;
	HAnimControl *id;
	bool bVar3;
	WeaponData *pWVar4;
	CharacterData *pCVar5;
	uint32 hash_code;
	eAnimType eVar6;
	AnimLib__Id aIStack_40 [4];

	(this->m_copyOfRequestedDrawWeapon).m_pPointer = (this->m_data->m_requestedDrawWeapon).m_pPointer;
	pIVar1 = (this->m_data->m_requestedDrawWeapon).m_pPointer;
	pWVar4 = (pIVar1)->GetWeaponData();
	this->m_data->m_weaponAnimType = pWVar4->m_eWeaponAnimType;
	if (this->m_data->m_weaponAnimType == eWeaponAnimType_None) {
		Pint("ERROR SetDrawWeaponMode weapon type none");
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	hash_code = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_ChangeOfStanceDrawGun,false);
	bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar3) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	id = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar6 = eAnimType_Undef;
	if (bVar3) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar6 = eAnimType_ChangeOfStanceDrawGun;
	}
	pCVar5->m_fullBodyAnimType = eVar6;
	this->SetVelocityFromAnim(true, true);
	this->m_fullBodyMode = eOnFootFullBodyMode_DrawWeaponMode;
	return;
}

// 0x258018 OnFootStateMachine::SetHolsterWeaponMode
void OnFootStateMachine::SetHolsterWeaponMode() {
	HAnimControl *pHVar1;
	bool bVar2;
	EWeapons EVar3;
	uint32 hash;
	eAnimType eVar5;
	CharacterData *pCVar6;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	bVar2 = this->m_character->CCharacter::ValidWeapon();
	if (bVar2) {
		pCVar6 = this->m_data;
	}
	else {
		Pint("ERROR SetHolsterWeaponMode invalid weapon");
		if (this->m_data->m_fullBodyAnimType == eAnimType_GunOutBreathing) {
			Pint("ERROR was doing gun out breathing");
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		Pint("ERROR m_fullBodyAnimType %d");  // Pint only vsprintf()s into a discarded buffer, varargs dropped
		pCVar6 = this->m_data;
	}
	EVar3 = ((CWeapon *)(&pCVar6->m_realWeapon))->CWeapon::GetWeaponType();
	pCVar6 = this->m_data;
	if (EVar3 == eWeapon00_MiniGun) {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
														pCVar6->m_animPositionType,eAnimType_ChangeOfStanceHolsterMinigun,false)
		;
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar2) {
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
			eVar5 = eAnimType_ChangeOfStanceHolsterMinigun;
		}
	}
	else {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
														pCVar6->m_animPositionType,eAnimType_ChangeOfStanceHolsterGun,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar2) {
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
			eVar5 = eAnimType_ChangeOfStanceHolsterGun;
		}
	}
	pCVar6->m_fullBodyAnimType = eVar5;
	this->SetVelocityFromAnim(true, true);
	this->m_fullBodyMode = eOnFootFullBodyMode_HolsterWeaponMode;
	return;
}

// 0x258288 OnFootStateMachine::CheckShootWeapon
void OnFootStateMachine::CheckShootWeapon() {
	if (this->m_data->m_requestedShootWeapon == false) {
		return;
	}
	if (!this->m_character->ValidWeapon()) {
		return;
	}
	if (!this->m_data->m_realWeapon.CanShoot()) {
		return;
	}
	if (this->m_overlayIsBusyTimer != 0) {
		return;
	}
	MAv4 basePosition;
	MAv4 direction;
	if (((CTarget *)(this->m_data->m_p_target).m_pPointer)->IsValid()) {
		basePosition = this->m_character->GetShootPosition();
		AP_F4(basePosition.m_Vector)[3] = 1.0f;
		MAv4 targetPosition = ((CTarget *)(this->m_data->m_p_target).m_pPointer)->GetPosition();
		float *d = AP_F4(direction.m_Vector);
		for (int i = 0; i < 4; i++) {
			d[i] = AP_F4(targetPosition.m_Vector)[i] - AP_F4(basePosition.m_Vector)[i];
		}
		d[3] = 0.0f;
		// PS2: VU0 four-lane dot product, ((x + y) + z) + w
		float length = sqrtf(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]);
		if (1e-05f < length) {
			float inv = 1.0f / length;
			for (int i = 0; i < 4; i++) {
				d[i] = d[i] * inv;
			}
		}
		else {
			// PS2 packs (1, 0, 0, 1) here
			d[0] = 1.0f;
			d[1] = 0.0f;
			d[2] = 0.0f;
			d[3] = 1.0f;
		}
	}
	else {
		eOnFootFullBodyMode mode = this->m_fullBodyMode;
		if (mode == eOnFootFullBodyMode_StrafeStandMode || mode == eOnFootFullBodyMode_StrafeMode ||
			mode == eOnFootFullBodyMode_CrouchBreathingMode || mode == eOnFootFullBodyMode_CrouchWalkMode) {
			direction = this->m_character->GetLineOfSight();
			AP_F4(direction.m_Vector)[3] = 0.0f;
		}
		else {
			// facing = m4Matrix * (0, 0, 1, 0)
			CharacterData *data = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4(direction.m_Vector)[i] =
					((AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] * 0.0f + AP_F4(data->m_m4Matrix.m_Matrix.col[1])[i] * 0.0f) +
					 AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] * 1.0f) + AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] * 0.0f;
			}
		}
		basePosition = this->m_character->GetShootPosition();
		AP_F4(basePosition.m_Vector)[3] = 1.0f;
	}
	Ckillkillkill *killer = (Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]);
	if (this->m_data->m_requestedCheckTarget == false) {
		CAutoPtr_const_ICharacter_int_ ignore;
		ignore.m_pPointer = (ICharacter *)this->m_character;
		killer->FakeShoot(basePosition, direction, this->m_character->GetWeaponType(), ignore);
	}
	else {
		float inaccuracy = this->m_data->m_requestedAngularInaccuracy;
		if (inaccuracy == -1.0f) {
			inaccuracy = (this->m_character->GetSpeed() / this->m_dashSpeed) * 0.2f;
		}
		CAutoPtr_IWeapon_int_ weapon;
		weapon.m_pPointer = (IWeapon *)&this->m_data->m_realWeapon;
		CAutoPtr_ICharacter_int_ shooter;
		shooter.m_pPointer = (ICharacter *)this->m_character;
		CAutoPtr_const_BallisticsInfo_int_ ballistics;
		ballistics.m_pPointer = nullptr;
		killer->Shoot(basePosition, direction, weapon, shooter, inaccuracy, ballistics);
		this->m_data->m_realWeapon.Shoot();
	}
	CCharacterRendering *rendering = &this->m_data->m_CharacterRendering;
	MAv4 lineOfSight = this->m_character->GetLineOfSight();
	EWeapons weaponType = this->m_character->GetWeaponType();
	type__6_11361 gunType = this->m_character->GetWeaponGadget();
	ELodHint lod = this->m_data->m_lastDrawLod;
	bool firstPerson = (lod == ELodHint_DontDraw) || (lod == ELodHint_DrawShadowOnly);
	rendering->FireWeapon(this->m_data->m_m4Matrix, lineOfSight, EPropLocatorType_RightHand_1, weaponType, gunType,
						  firstPerson);
	float animLength = this->PlayAdditiveAnim(ShootAnimArray[this->m_character->GetWeaponType()]);
	this->m_isShootingTimer = (int)(animLength * 30.0f);
	eOnFootOverlayRequests request;
	if (this->m_data->m_realWeapon.GetAmmo() != 0 &&
		this->m_data->m_realWeapon.GetWeaponType() == eWeapon70_Shotgun) {
		request = eOnFootOverlayRequests_CockShotgunAfterShoot;
	}
	else if (this->m_data->m_realWeapon.GetWeaponType() == eWeapon00_Bullpup) {
		request = eOnFootOverlayRequests_CockShotgunAfterShoot;
	}
	else {
		request = eOnFootOverlayRequests_Aim;
	}
	this->m_overlayRequests = request;
}

// 0x2586f0 OnFootStateMachine::CheckToDoMeleeAttack
bool OnFootStateMachine::CheckToDoMeleeAttack() {
	float fVar2;
	float fVar3;
	float fVar4;
	bool bVar5;
	IPlayer *piPlayer;
	CAutoPtr_IPlayerDriverBehaviour_int_ CVar7;
	CAutoPtr_CCharacter_int_ CVar8;
	CharacterData *pCVar9;
	fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ *pfVar10;
	MAv4 MVar11;
	fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ *pfVar12;
	fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ *pfVar13;
	ECharacterRoles eRole;
	bVar5 = (this->m_character)->IsStandingOnMissionTruck();
	if ((((!bVar5) && (this->m_data->m_requestedShootWeapon != false)) &&
			(bVar5 = this->m_character->CCharacter::ValidWeapon(), bVar5)) &&
		(this->m_overlayIsBusyTimer == 0)) {
		bVar5 = ((CTarget *)((this->m_data->m_p_target).m_pPointer))->CTarget::IsValid();
		if (bVar5) {
			pCVar9 = this->m_data;
			if (((pCVar9->m_p_target).m_pPointer)->m_eType == ETarget_Position) {
				piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
				CVar7 = (piPlayer)->GetDriverBehaviour();
				CVar8.m_pPointer = static_cast<CCharacter *>(CVar7.m_pPointer->GetCharacter().m_pPointer);
				bVar5 = this->CharacterShouldReceiveMelee(CVar8.m_pPointer);
				if (bVar5) {
					((CCharacter *)(CVar8.m_pPointer))->CCharacter::MessageMelee(this->m_character);
					g_MeleeAttackedCharacter.m_pPointer = CVar8.m_pPointer;
					return true;
				}
				pCVar9 = this->m_data;
			}
			MVar11 = ((CTarget *)((pCVar9->m_p_target).m_pPointer))->CTarget::GetPosition();
			pCVar9 = this->m_data;
			fVar2 = AP_F4(MVar11.m_Vector)[0] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0];
			fVar3 = AP_F4(MVar11.m_Vector)[2] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2];
			fVar4 = AP_F4(MVar11.m_Vector)[3] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3];
			if (1.1f < SQRT(fVar2 * fVar2 + 0.0f + fVar3 * fVar3 + fVar4 * fVar4)) {
				return false;
			}
		}
		for (eRole = eCharacterRole_Player; (int)eRole < 6; eRole = (ECharacterRoles)(eRole + eCharacterRole_Cop)) {
			fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &characters =
				((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetCharacters(eRole);
			for (size_t i = 0; i < characters.m_size; i++) {
				CVar8.m_pPointer = static_cast<CCharacter *>(characters.m_array[i].m_pPointer);
				if ((CVar8.m_pPointer != this->m_character) &&
					this->CharacterShouldReceiveMelee(CVar8.m_pPointer)) {
					CVar8.m_pPointer->CCharacter::MessageMelee(this->m_character);
					g_MeleeAttackedCharacter.m_pPointer = CVar8.m_pPointer;
					if (((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_BodySnatchers)) {
						this->m_bodySnatchersCheatCounter = 33.0f;
						(this->m_characterToTakeOver).m_pPointer = g_MeleeAttackedCharacter.m_pPointer;
					}
					return true;
				}
			}
		}
	}
	return false;
}

// 0x258960 OnFootStateMachine::CheckMeleeRequested
bool OnFootStateMachine::CheckMeleeRequested(bool doMeleeMessage) {
	if (this->m_overlayIsBusyTimer != 0) {
		return false;
	}
	CharacterData *data = this->m_data;
	if (data->m_requestedMelee == false && doMeleeMessage) {
		return false;
	}
	CCharacter *target = data->m_requestedMeleeTarget;
	if (target == nullptr) {
		for (ECharacterRoles eRole = eCharacterRole_Player; (int)eRole <= 5; eRole = (ECharacterRoles)(eRole + eCharacterRole_Cop)) {
			fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &characters =
				((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->GetCharacters(eRole);
			for (size_t i = 0; i < characters.m_size; i++) {
				CCharacter *other = static_cast<CCharacter *>(characters.m_array[i].m_pPointer);
				if (other == this->m_character || !this->CharacterShouldReceiveMelee(other)) {
					continue;
				}
				if (doMeleeMessage) {
					other->CCharacter::MessageMelee(this->m_character);
					g_MeleeAttackedCharacter.m_pPointer = other;
					if (((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_BodySnatchers)) {
						this->m_bodySnatchersCheatCounter = 33.0f;
						(this->m_characterToTakeOver).m_pPointer = g_MeleeAttackedCharacter.m_pPointer;
					}
				}
				return true;
			}
		}
		return false;
	}
	if (!this->CharacterShouldReceiveMelee(target)) {
		return false;
	}
	if (doMeleeMessage) {
		this->m_data->m_requestedMeleeTarget->CCharacter::MessageMelee(this->m_character);
		g_MeleeAttackedCharacter.m_pPointer = this->m_data->m_requestedMeleeTarget;
	}
	return true;
}

// 0x258b10 OnFootStateMachine::ConvertWalkSpeedToBlendsCoefsAndSetVel
void OnFootStateMachine::ConvertWalkSpeedToBlendsCoefsAndSetVel(float crouchBlend) {
	// locals in the PS2 build (incl. inlined callees):
	// float desiredSpeed;
	// MAreal result;
	// float blend;
	// int i;
	// MAreal dummy;
  MAv4 rootTranslation;
  CharacterData *pCVar2;
  int iClip;
  HAnimInstance *this_00;
  float *p_fBlends;
  float fVar3;
  float fVar4;
  MAreal MVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float m4Matrix_y;
  float m4Matrix_z;
  float m4Matrix_w;
  float m4Matrix_y2;
  float m4Matrix_z2;
  float m4Matrix_w2;
  HAnimClip HStack_40;
  HAnimClip aHStack_3c [3];
  
  fVar8 = 0.0f;
  fVar9 = 0.0f;
  fVar10 = 0.0f;
  fVar11 = 0.0f;
  fVar7 = this->m_desiredCurrentWalkSpeed;
  pCVar2 = this->m_data;
  this->m_actualCurrentWalkSpeed = fVar7;
  fVar3 = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[0];
  fVar4 = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[1];
  fVar12 = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[2];
  fVar13 = AP_F4((pCVar2->m_requestedWalkVelocity).m_Vector)[3];
  if (0.0f < crouchBlend) {
    this->m_blends[2] = 0.0f;
    this->m_blends[3] = crouchBlend;
    this->m_blends[1] = 0.0f;
    this->m_blends[0] = 1.0f - crouchBlend;
    goto LAB_00258d68;
  }
  fVar6 = this->m_runSpeed;
  if (SQRT(fVar3 * fVar3 + fVar4 * fVar4 + fVar12 * fVar12 + fVar13 * fVar13) < fVar6) {
    fVar3 = fVar6 * 0.9f;
    this->m_blends[3] = 0.0f;
    if (fVar7 < fVar3) {
      this->m_blends[2] = 0.0f;
      this->m_blends[0] = 1.0f;
      this->m_blends[1] = 0.0f;
      goto LAB_00258d68;
    }
    if (fVar7 < fVar6) {
      fVar3 = (fVar7 - fVar3) / (fVar6 - fVar3);
      goto joined_r0x00258c0c;
    }
    fVar3 = 1.0f;
    if (this->m_dashSpeed != fVar6) {
      fVar3 = (fVar7 - fVar6) / (this->m_dashSpeed - fVar6);
    }
    if (fVar3 <= 1.0f) goto LAB_00258d40;
    fVar3 = 1.0f;
  }
  else {
    this->m_blends[3] = 0.0f;
    if (fVar7 < fVar6) {
      fVar4 = this->m_walkSpeed;
      fVar3 = 1.0f;
      if (fVar6 != fVar4) {
        fVar3 = (fVar7 - fVar4) / (fVar6 - fVar4);
      }
joined_r0x00258c0c:
      if (1.0f < fVar3) {
        fVar3 = 1.0f;
      }
      else if (fVar3 < 0.0f) {
        fVar3 = 0.0f;
      }
      this->m_blends[1] = fVar3;
      this->m_blends[2] = 0.0f;
      this->m_blends[0] = 1.0f - fVar3;
      goto LAB_00258d68;
    }
    fVar3 = 1.0f;
    if (this->m_dashSpeed != fVar6) {
      fVar3 = (fVar7 - fVar6) / (this->m_dashSpeed - fVar6);
    }
    if (1.0f < fVar3) {
      fVar3 = 1.0f;
    }
    else {
LAB_00258d40:
      if (fVar3 < 0.0f) {
        fVar3 = 0.0f;
      }
    }
  }
  this->m_blends[2] = fVar3;
  this->m_blends[0] = 0.0f;
  this->m_blends[1] = 1.0f - fVar3;
LAB_00258d68:
  p_fBlends = this->m_blends;
  ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->SetNormalisedClipBlends(p_fBlends, 4, true, false);
  pCVar2 = this->m_data;
  AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, fVar8 - fVar8, fVar9 - fVar9, fVar10 - fVar10, fVar11 - fVar11);
  pCVar2 = this->m_data;
  iClip = 0;
  while( true ) {
    HStack_40 = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->GetClip(iClip);
    rootTranslation = ((HAnimClip *)(&HStack_40))->GetRootTranslation();
    fVar7 = *p_fBlends;
    pCVar2 = this->m_data;
    fVar8 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
    fVar9 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
    fVar10 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
    p_fBlends = p_fBlends + 1;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] =
         AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] + AP_F4(rootTranslation.m_Vector)[0] * fVar7;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1] = fVar8 + AP_F4(rootTranslation.m_Vector)[1] * fVar7;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2] = fVar9 + AP_F4(rootTranslation.m_Vector)[2] * fVar7;
    AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3] = fVar10 + AP_F4(rootTranslation.m_Vector)[3] * fVar7;
    ((HAnimClip *)(&HStack_40))->~HAnimClip();
    if (3 < iClip + 1) break;
    pCVar2 = this->m_data;
    iClip = iClip + 1;
  }
  if (this->m_walkSpeedMultiplier == 1.0f) {
    pCVar2 = this->m_data;
  }
  else {
    this_00 = &this->m_data->m_fullBodyAnim;
    if ((this->m_data->m_eRoleInLife == eCharacterRole_Civilian) || (this->m_blends[0] == 1.0f)) {
      MVar5 = this_00->GetPlaybackSpeed();
      this_00->SetPlaybackSpeed(MVar5 * this->m_walkSpeedMultiplier);
      pCVar2 = this->m_data;
    }
    else {
      pCVar2 = this->m_data;
    }
  }
  MVar5 = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->GetPlaybackSpeed();
  pCVar2 = this->m_data;
  fVar7 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
  fVar8 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
  fVar9 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
  AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] * MVar5, fVar7 * MVar5, fVar8 * MVar5, fVar9 * MVar5);
  aHStack_3c[0] = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
  fVar7 = ((HAnimClip *)(aHStack_3c))->GetDuration();
  pCVar2 = this->m_data;
  fVar8 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
  fVar9 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
  fVar10 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
  fVar7 = 1.0f / (fVar7 * 30.0f);
  AP_SET4((pCVar2->m_animLinearVelocity).m_Vector, AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] * fVar7, fVar8 * fVar7, fVar9 * fVar7, fVar10 * fVar7);
  ((HAnimClip *)(aHStack_3c))->~HAnimClip();
  pCVar2 = this->m_data;
  fVar10 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0];
  fVar11 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1];
  fVar3 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2];
  fVar4 = AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3];
  m4Matrix_y2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[1];
  m4Matrix_z2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[2];
  m4Matrix_w2 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[3];
  m4Matrix_y = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[1];
  m4Matrix_z = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[2];
  m4Matrix_w = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[3];
  fVar12 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[1];
  fVar13 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[2];
  fVar6 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[3];
  fVar7 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[1];
  fVar8 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[2];
  fVar9 = AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[3];
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[0] =
       AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[0])[0] * fVar10 +
       AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[1])[0] * fVar11 +
       AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[2])[0] * fVar3 +
       AP_F4((pCVar2->m_m4Matrix).m_Matrix.col[3])[0] * fVar4;
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[1] =
       m4Matrix_y2 * fVar10 + m4Matrix_y * fVar11 + fVar12 * fVar3 + fVar7 * fVar4;
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[2] =
       m4Matrix_z2 * fVar10 + m4Matrix_z * fVar11 + fVar13 * fVar3 + fVar8 * fVar4;
  AP_F4((pCVar2->m_animLinearVelocity).m_Vector)[3] =
       m4Matrix_w2 * fVar10 + m4Matrix_w * fVar11 + fVar6 * fVar3 + fVar9 * fVar4;
  return;
}

// 0x258f28 OnFootStateMachine::SetExitVehicleMode
void OnFootStateMachine::SetExitVehicleMode() {
	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = ((uint32)(_13CharacterData_s_idPropNone));
	((CTarget *)(this->m_data->m_p_target).m_pPointer)->Invalidate();
	this->m_groundHeight = -3.40282347e+38f;
	this->m_data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	CAutoPtr_const_IVehicleSpecification_int_ spec = (this->m_data->m_vehicle).m_pPointer->GetSpecification();
	bool bike = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling;
	bool detached = false;
	if (bike) {
		this->SetupGetOutBike();
		this->m_bEnterExitIsBike = true;
		EEnterExitVehicleReason reason = this->m_data->m_enterExitReason;
		if (reason == eChangeVehicle_Crashed) {
			this->SetBikeCrashedMode();
			return;
		}
		if (reason == eChangeVehicle_DieOffBike) {
			this->SetBikeDieMode();
			return;
		}
		if (reason == eChangeVehicle_ForcedExit) {
			this->SetBikeHijackMode();
			return;
		}
	}
	else {
		eAnimType getoutSetupAnimType = eAnimType_Undef;
		MAm4 m4Matrix;
		detached = this->SetupGetOutCar(m4Matrix, getoutSetupAnimType);
		this->m_bEnterExitIsBike = false;
		if (detached) {
			CharacterData *data = this->m_data;
			data->m_m4Matrix = m4Matrix;
			data = this->m_data;
			data->m_m4PreviousMatrix = data->m_m4Matrix;
			if (getoutSetupAnimType < 0) {
				this->m_animEnterExitArrayIndex = -1;
				OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
				this->m_requestedDoor = EVehicleDoor_Undef;
				this->m_data->m_door = EVehicleDoor_None;
				this->m_ignoreDoor = detached;
				this->m_doorPart = PST_NONE;
				this->m_doorPosition = 0.0f;
				this->SetIdleOverlayMode();
				this->SetIdleMode(true);
				return;
			}
			ExitAnimationDetach(this->m_data, this->m_character);
			data = this->m_data;
			data->m_requestedCentre.m_Vector = data->m_m4Matrix.m_Matrix.col[3];
			data = this->m_data;
			data->m_requestedUp.m_Vector = data->m_m4Matrix.m_Matrix.col[1];
			data = this->m_data;
			data->m_requestedHeading.m_Vector = data->m_m4Matrix.m_Matrix.col[2];
		}
	}
	CharacterData *data = this->m_data;
	if (data->m_enterExitReason == eChangeVehicle_Bail) {
		if (bike) {
			AP_F4(data->m_requestedUp.m_Vector)[0] = 0.0f;
			AP_F4(data->m_requestedUp.m_Vector)[1] = 1.0f;
			AP_F4(data->m_requestedUp.m_Vector)[2] = 0.0f;
			AP_F4(data->m_requestedUp.m_Vector)[3] = 0.0f;
		}
		this->SetBailMode();
		return;
	}
	if (data->m_requestedTargetOrientation <= eCharacterOrientation_None) {
		data->m_animLinearRotationY = 0.0f;
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_animatedAttachOffset.m_Vector)[i] = 0.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_prevAnimatedAttachOffset.m_Vector)[i] = 0.0f;
		}
	}
	MAv4 v4AnimationOffset;
	MAv4 zero;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
		AP_F4(zero.m_Vector)[i] = 0.0f;
	}
	if (!bike) {
		data = this->m_data;
		EVehicleDoor door = data->m_door;
		if (door == this->m_requestedDoor) {
			if (data->m_enterExitReason == eChangeVehicle_OnOwnAccord) {
				eCharacterOrientation orientation = data->m_requestedTargetOrientation;
				if (orientation == eCharacterOrientation_Upright || orientation == eCharacterOrientation_Tilted) {
					if (data->m_animDriveType == Truck) {
						this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, zero, door, this->m_animsArray[0], this->m_animsArray[1], true);
					}
					else {
						this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, data->m_requestedTargetCentre, door, this->m_animsArray[0], this->m_animsArray[1], true);
					}
				}
			}
			else if (data->m_enterExitReason == eChangeVehicle_ForcedExit) {
				this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, data->m_requestedTargetCentre, door, this->m_animsArray[0], eAnimType_None, true);
			}
		}
		else if (this->m_animsArray[0] == eAnimType_Shuffle) {
			this->SetupAnimatedGetOutShuffle(v4AnimationOffset, zero, door, this->m_requestedDoor, eAnimType_Shuffle, true);
		}
	}
	else {
		data = this->m_data;
		if ((uint)((int)data->m_fullBodyAnimType - 0x9d) < 2) {
			MAm4 m = this->m_character->GetMatrixByUpWithHeading(data->m_m4Matrix, data->m_requestedUp);
			data = this->m_data;
			// attach offset (w = 0) into world space, then back through the transpose of m
			float a[4];
			for (int i = 0; i < 4; i++) {
				a[i] = AP_F4(data->m_v4AttachOffset.m_Vector)[i];
			}
			a[3] = 0.0f;
			float w[4];
			for (int i = 0; i < 4; i++) {
				w[i] = ((AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] * a[0] + AP_F4(data->m_m4Matrix.m_Matrix.col[1])[i] * a[1]) +
						AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] * a[2]) + AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] * a[3];
			}
			const float *c0 = AP_F4(m.m_Matrix.col[0]);
			const float *c1 = AP_F4(m.m_Matrix.col[1]);
			const float *c2 = AP_F4(m.m_Matrix.col[2]);
			const float *c3 = AP_F4(m.m_Matrix.col[3]);
			// transpose off-diagonal is vadd vf0+ (asm 0x2592a4-0x25933c)
			float t0[4] = {c0[0], vu0_add(0.0f, c1[0]), vu0_add(0.0f, c2[0]), c0[3]};
			float t1[4] = {vu0_add(0.0f, c0[1]), c1[1], vu0_add(0.0f, c2[1]), c1[3]};
			float t2[4] = {vu0_add(0.0f, c0[2]), vu0_add(0.0f, c1[2]), c2[2], c2[3]};
			for (int i = 0; i < 4; i++) {
				AP_F4(data->m_requestedOffset.m_Vector)[i] = ((t0[i] * w[0] + t1[i] * w[1]) + t2[i] * w[2]) + c3[i] * w[3];
			}
		}
	}
	eAnimType anim = this->m_animsArray[0];
	this->m_animArrayIndex = 0;
	if (anim == eAnimType_End) {
		if ((&this->m_data->m_fullBodyAnim)->__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->SetIdleOverlayMode();
			this->SetIdleMode(true);
			return;
		}
		this->m_fullBodyMode = eOnFootFullBodyMode_ExitVehicleMode;
		return;
	}
	float startTime = detached ? 0.0f : -1.0f;
	data = this->m_data;
	uint32 hash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
								  data->m_animDriveType, data->m_weaponAnimType,
								  data->m_animPositionType, anim, false);
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	data = this->m_data;
	HAnimControl *control = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id aIStack_60 [4];
	new ((void *)(aIStack_60)) AnimLib__Id(hash);
	{
		HAnimInstance playedAnim = control->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, startTime);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = anim;
	}
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.SetPlaybackSpeed(1.0f);
	}
	data = this->m_data;
	if (data->m_door == this->m_requestedDoor) {
		this->SetVelocityFromAnimWithOffset(v4AnimationOffset, data->m_bAnimLinearIsWorld, true);
	}
	else if (data->m_fullBodyAnimType == eAnimType_Shuffle) {
		data->m_fullBodyAnim.PlayBackwards();
		this->SetVelocityFromAnimWithOffset(v4AnimationOffset, this->m_data->m_bAnimLinearIsWorld, false);
	}
	this->m_fullBodyMode = eOnFootFullBodyMode_ExitVehicleMode;
}

// 0x259578 OnFootStateMachine::ExitVehicleMode
void OnFootStateMachine::ExitVehicleMode() {
	CharacterData *data = this->m_data;
	EEnterExitVehicleReason reason = data->m_enterExitReason;
	if (reason != eChangeVehicle_ForcedExit && reason != eChangeVehicle_DieOffBike &&
		this->m_character->IsDead() && this->IsOnFloor()) {
		data = this->m_data;
		CAutoPtr_IVehicle_int_ *vehicle = &data->m_vehicle;
		if (data->m_requestedVehicle.m_pPointer != (IVehicle *)nullptr) {
			vehicle = &data->m_requestedVehicle;
		}
		PHobject *obj = (PHobject *)nullptr;
		if (vehicle->m_pPointer != (IVehicle *)nullptr) {
			obj = (PHobject *)((IHandlingInternal *)vehicle->m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
		}
		if (!this->m_character->InsideVehicle(obj, (MAv4 *)nullptr, 0.0f, false) &&
			!this->m_character->InsidePhysicsObject(obj, AP_VEC<MAv4>(this->m_data->m_m4Matrix.m_Matrix.col[3]), true)) {
			OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_bEnterExitIsBike = false;
			this->m_animEnterExitArrayIndex = -1;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_doorPosition = 0.0f;
			this->m_doorPart = PST_NONE;
			this->m_ignoreDoor = true;
			this->SetDeadMode();
			return;
		}
	}
	reason = this->m_data->m_enterExitReason;
	if (reason != eChangeVehicle_ForcedExit && reason != eChangeVehicle_DieOffBike && this->IsOnFloor()) {
		CAutoPtr_IVehicle_int_ vehicle;
		vehicle.m_pPointer = this->m_data->m_requestedVehicle.m_pPointer;
		if (!this->m_ignoreDoor && !this->IsEnterExitVehicleStationary(vehicle)) {
			MAv4 velocity = vehicle.m_pPointer->GetVelocity();
			if (this->EnterExitVehicleAbort(velocity, false)) {
				this->m_bEnterExitIsBike = false;
				this->ForceMatrixUpright();
				data = this->m_data;
				data->m_m4PreviousMatrix = data->m_m4Matrix;
				this->SetIdleMode(true);
				this->SetIdleOverlayMode();
				return;
			}
		}
	}
	if (!this->m_data->m_fullBodyAnim.IsFinished()) {
		return;
	}
	MAv4 v4AnimationOffset;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	data = this->m_data;
	bool checkDetach = false;
	if (data->m_enterExitReason == eChangeVehicle_OnOwnAccord) {
		if (this->m_animsArray[this->m_animArrayIndex] == eAnimType_Shuffle) {
			if (data->m_door != this->m_requestedDoor) {
				if (data->m_previousDriver.m_pPointer == (ICharacter *)nullptr) {
					CAutoPtr_ICharacter_int_ atDoor =
						this->m_character->GetCharacterAtDoor(data->m_requestedVehicle, this->m_requestedDoor);
					data->m_previousDriver.m_pPointer = atDoor.m_pPointer;
					if (this->m_doorPart == PST_NONE) {
						this->m_ignoreDoor = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},
															this->m_requestedDoor, this->m_doorPosition, this->m_doorPart, 0.4f);
					}
					if (this->m_data->m_previousDriver.m_pPointer != (ICharacter *)nullptr) {
						this->KickOutPreviousDriver((bool)(this->m_ignoreDoor ^ 1));
						this->m_ignoreDoor = true;
					}
				}
				this->m_data->m_door = this->m_requestedDoor;
				this->m_data->m_animPositionType = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
				if (this->m_character->IsDead()) {
					this->EnterVehicleImmediate();
				}
				else {
					MAv4 centre;
					if (this->m_data->m_animDriveType == Truck) {
						for (int i = 0; i < 4; i++) {
							AP_F4(centre.m_Vector)[i] = 0.0f;
						}
					}
					else {
						centre = this->m_data->m_requestedTargetCentre;
					}
					int index = this->m_animArrayIndex;
					this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, centre, this->m_requestedDoor,
														this->m_animsArray[index + 1], this->m_animsArray[index + 2], true);
				}
			}
		}
		else {
			CAutoPtr_const_IVehicleSpecification_int_ spec = data->m_requestedVehicle.m_pPointer->GetSpecification();
			if (((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
				data = this->m_data;
				if (data->m_animDriveType == Truck) {
					int index = this->m_animArrayIndex;
					this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, data->m_requestedTargetCentre, this->m_requestedDoor,
														this->m_animsArray[index + 1], this->m_animsArray[index], false);
				}
				else {
					checkDetach = true;
				}
			}
		}
	}
	else if (data->m_enterExitReason == eChangeVehicle_ForcedExit) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = data->m_requestedVehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
			checkDetach = true;
		}
	}
	if (checkDetach) {
		data = this->m_data;
		const float *c = AP_F4(data->m_requestedTargetCentre.m_Vector);
		// PS2: VU0 four-lane dot product, ((x + y) + z) + w
		float lengthSq = ((c[0] * c[0] + c[1] * c[1]) + c[2] * c[2]) + c[3] * c[3];
		if (1.0f - lengthSq < 1e-05f) {
			ExitAnimationDetach(data, this->m_character);
			MAm4 m = this->m_character->GetMatrix();
			this->m_data->m_requestedCentre.m_Vector = m.m_Matrix.col[3];
			m = this->m_character->GetMatrix();
			this->m_data->m_requestedUp.m_Vector = m.m_Matrix.col[1];
			m = this->m_character->GetMatrix();
			this->m_data->m_requestedHeading.m_Vector = m.m_Matrix.col[2];
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_requestedTargetCentre.m_Vector)[i] = 0.0f;
			}
		}
	}
	if (this->m_animArrayIndex == this->m_animEnterExitArrayIndex) {
		this->m_animEnterExitArrayIndex = -1;
	}
	this->m_animArrayIndex = this->m_animArrayIndex + 1;
	eAnimType next = this->m_animsArray[this->m_animArrayIndex];
	if (next == eAnimType_End) {
		reason = this->m_data->m_enterExitReason;
		CAutoPtr_IVehicle_int_ inVehicle = this->m_character->GetVehicle();
		if (inVehicle.m_pPointer == (IVehicle *)nullptr) {
			this->ForceMatrixUpright();
		}
		else {
			bool notOnSide = this->m_data->m_requestedTargetOrientation != eCharacterOrientation_OnSide;
			ExitVehicleDone(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
			this->m_animEnterExitArrayIndex = -1;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_ignoreDoor = true;
			this->m_bEnterExitIsBike = false;
			this->m_doorPart = PST_NONE;
			this->m_doorPosition = 0.0f;
			if (notOnSide) {
				this->ForceMatrixUpright();
			}
		}
		if (!this->m_character->IsDead()) {
			this->SetIdleMode(false);
			this->SetIdleOverlayMode();
			return;
		}
		if (reason == eChangeVehicle_ForcedExit) {
			this->SetDeadOverlayMode();
			this->m_data->m_animState.m_state = eAState_Dead;
			this->m_data->m_animState.m_condition = eACond_Frozen;
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
			}
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
			return;
		}
		this->SetDeadMode();
		return;
	}
	if (next == eAnimType_GetUp) {
		ExitVehicleDone(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
		this->m_bEnterExitIsBike = false;
		this->m_doorPart = PST_NONE;
		this->m_doorPosition = 0.0f;
		this->m_animEnterExitArrayIndex = -1;
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_ignoreDoor = true;
		this->ForceMatrixUpright();
		this->m_data->m_animDriveType = None;
	}
	data = this->m_data;
	eAnimType anim = this->m_animsArray[this->m_animArrayIndex];
	uint32 hash_code = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
									   data->m_animDriveType, data->m_weaponAnimType,
									   data->m_animPositionType, anim, false);
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	data = this->m_data;
	HAnimControl *control = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id aIStack_50 [4];
	new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = control->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = anim;
	}
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.SetPlaybackSpeed(1.0f);
	}
	this->SetVelocityFromAnimWithOffset(v4AnimationOffset, this->m_data->m_bAnimLinearIsWorld, true);
}

// 0x259e40 OnFootStateMachine::SetupGetOutCar
bool OnFootStateMachine::SetupGetOutCar(struct MAm4 &m, eAnimType &setupAnimType) {
	eCharacterOrientation orientation = this->m_data->m_requestedTargetOrientation;
	if (orientation == eCharacterOrientation_Inverted) {
		setupAnimType = this->SetupGetOutInvertedCar(m);
		return true;
	}
	m = this->m_character->GetMatrix();
	setupAnimType = eAnimType_None;
	if (orientation == eCharacterOrientation_OnSide) {
		this->SetupGetOutOnSideCar();
	}
	else {
		this->SetupGetOutUprightCar();
	}
	return false;
}

// 0x259f60 OnFootStateMachine::SetupGetOutUprightCar
void OnFootStateMachine::SetupGetOutUprightCar() {
	bool bVar1;
	IVehicle *pIVar2;
	CharacterData *pCVar4;
	EEnterExitVehicleReason EVar5;
	bool bVar7;
	eCharPositionType eVar8;
	EVehicleDoor EVar9;
	eAnimType eVar10;
	eAnimType *peVar11;
	uint uVar12;
	int iVar13;
	MAreal MVar14;
	float doorPosition;
	ePartSubType doorPosition__s4;

	pIVar2 = (this->m_data->m_vehicle).m_pPointer;
	MVar14 = (pIVar2)->GetSpeed();
	if (_13CharacterData_s_fMinExitVehicleToBailSpeed <= ABS(MVar14)) {
		this->m_data->m_enterExitReason = eChangeVehicle_Bail;
		EVar9 = CharacterData::VehicleAnimationPositionToDoor(this->m_data->m_animPositionType);
		this->m_data->m_door = EVar9;
		this->m_requestedDoor = EVar9;
		bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},this->m_data->m_door,
													this->m_doorPosition, this->m_doorPart,0.4f);
		this->m_ignoreDoor = bVar7;
		this->m_animsArray[0] = eAnimType_End;
		return;
	}
	this->m_requestedDoor = this->m_data->m_door;
	eVar8 = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
	pCVar4 = this->m_data;
	if (pCVar4->m_animPositionType == eVar8) {
		bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{pCVar4->m_requestedVehicle.m_pPointer},pCVar4->m_door,
													this->m_doorPosition, this->m_doorPart,0.4f);
		this->m_ignoreDoor = bVar7;
	}
	else {
		EVar9 = CharacterData::VehicleAnimationPositionToDoor(pCVar4->m_animPositionType);
		this->m_data->m_door = EVar9;
		this->m_ignoreDoor = true;
		bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},this->m_requestedDoor, doorPosition, doorPosition__s4,0.4f);
	}
	EVar5 = this->m_data->m_enterExitReason;
	if (EVar5 == eChangeVehicle_OnOwnAccord) {
		bVar1 = this->m_requestedDoor != this->m_data->m_door;
		peVar11 = this->m_animsArray;
		if (bVar1) {
			*peVar11 = eAnimType_Shuffle;
		}
		uVar12 = (uint)bVar1;
		if (this->m_data->m_animDriveType != Truck) {
			this->m_animEnterExitArrayIndex = uVar12;
		}
		peVar11[uVar12] = eAnimType_Exit;
		if (this->m_data->m_animDriveType == Truck) {
			this->m_animEnterExitArrayIndex = uVar12 + 1;
		}
		if (bVar7 == false) {
			eVar10 = eAnimType_ExitCloseDoor;
		}
		else {
			eVar10 = eAnimType_ExitNoDoor;
		}
		iVar13 = uVar12 + 2;
		peVar11[uVar12 + 1] = eVar10;
	}
	else {
		if (EVar5 != eChangeVehicle_ForcedExit) {
			iVar13 = 0;
			goto LAB_0025a1b8;
		}
		bVar7 = (this->m_character)->IsDead();
		if (bVar7) {
			this->m_animEnterExitArrayIndex = 0;
			this->m_animsArray[0] = eAnimType_ShovedDead;
			iVar13 = 1;
		}
		else {
			this->m_animsArray[0] = eAnimType_ShovedStart;
			this->m_animEnterExitArrayIndex = 2;
			this->m_animsArray[3] = eAnimType_GetUp;
			this->m_animsArray[1] = eAnimType_ShovedPulled;
			iVar13 = 4;
			this->m_animsArray[2] = eAnimType_ShovedPushed;
		}
	}
	LAB_0025a1b8:
	this->m_animsArray[iVar13] = eAnimType_End;
	return;
}

// 0x25a1d8 OnFootStateMachine::SetupAnimatedGetOutUprightCar
void OnFootStateMachine::SetupAnimatedGetOutUprightCar(struct MAv4 &v4AnimationOffset, MAv4ref endPos, EVehicleDoor door, eAnimType animType, eAnimType offsetAnimType, bool bFollow) {
	CharacterData *pCVar1;
	IVehicle *pIVar2;
	bool bVar4;
	ulong uVar5;
	MAq MVar6;
	MAv4 MVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4ref vUp;
	MAreal MVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	MAv4ref MVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	MAm4 startM;
	MAm4 endM;
	MAm4 vehicleInvM;
	MAm4 MStack_c0;
	MAv4 seatedOffset;
	MAv4 followAnimationOffset;

	fVar21 = 1.0f;
	fVar20 = 0.0f;
	fVar19 = 0.0f;
	fVar18 = 0.0f;
	fVar8 = AP_F4(endPos.m_Vector)[0];
	fVar9 = AP_F4(endPos.m_Vector)[1];
	fVar10 = AP_F4(endPos.m_Vector)[2];
	fVar11 = AP_F4(endPos.m_Vector)[3];
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	if ((animType < eAnimType_Bind) || (bVar4 = false, eAnimType_Idle < animType)) {
		bVar4 = true;
	}
	if (!bVar4) {
		pCVar1 = this->m_data;
		fVar13 = AP_F4((pCVar1->m_requestedUp).m_Vector)[0];
		fVar14 = AP_F4((pCVar1->m_requestedUp).m_Vector)[1];
		fVar15 = AP_F4((pCVar1->m_requestedUp).m_Vector)[2];
		fVar16 = AP_F4((pCVar1->m_requestedUp).m_Vector)[3];
		if (1.0f - (fVar13 * fVar13 + fVar14 * fVar14 + fVar15 * fVar15 + fVar16 * fVar16) < 1e-05f) {
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_requestedHeading).m_Vector)[i];
			}
			if (1e-05f <= 1.0f - (AP_F4(startM.m_Matrix.col[2])[0] * AP_F4(startM.m_Matrix.col[2])[0] +
													AP_F4(startM.m_Matrix.col[2])[1] * AP_F4(startM.m_Matrix.col[2])[1] +
													AP_F4(startM.m_Matrix.col[2])[2] * AP_F4(startM.m_Matrix.col[2])[2] +
												AP_F4(startM.m_Matrix.col[2])[3] * AP_F4(startM.m_Matrix.col[2])[3])) {
				for (int i = 0; i < 4; i++) {
					AP_F4(startM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[i];
				}
			}
			vehicleInvM = this->m_character->GetMatrixByUpWithHeading(startM, AP_VEC<MAv4ref>(*&(this->m_data->m_requestedUp).m_Vector));
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[1])[i] = AP_F4(vehicleInvM.m_Matrix.col[1])[i];
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[2])[i] = AP_F4(vehicleInvM.m_Matrix.col[2])[i];
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[0])[i] = AP_F4(vehicleInvM.m_Matrix.col[0])[i];
			}
			pCVar1 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4(startM.m_Matrix.col[3])[i] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[i];
			}
		}
		else {
			startM = (pCVar1->m_m4Matrix);
		}
		pCVar1 = this->m_data;
		MVar17.m_Vector = *&(pCVar1->m_requestedTargetUp).m_Vector;
		uVar5 = SUB168(ZEXT416(0x3f800000),0) << 0x20;
		AP_F4(vUp.m_Vector)[2] = 0.0f;
		AP_F4(vUp.m_Vector)[3] = 0.0f;
		AP_F4(vUp.m_Vector)[0] = BITCAST(float,(int)uVar5);
		AP_F4(vUp.m_Vector)[1] = BITCAST(float,(int)(uVar5 >> 0x20));
		if (1e-05f < AP_F4(MVar17.m_Vector)[0] * AP_F4(MVar17.m_Vector)[0] + AP_F4(MVar17.m_Vector)[1] * AP_F4(MVar17.m_Vector)[1] +
								AP_F4(MVar17.m_Vector)[2] * AP_F4(MVar17.m_Vector)[2] + AP_F4(MVar17.m_Vector)[3] * AP_F4(MVar17.m_Vector)[3]) {
			vUp.m_Vector = MVar17.m_Vector;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(endM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[i];
		}
		if (1e-05f <= 1.0f - (AP_F4(endM.m_Matrix.col[2])[0] * AP_F4(endM.m_Matrix.col[2])[0] +
												AP_F4(endM.m_Matrix.col[2])[1] * AP_F4(endM.m_Matrix.col[2])[1] +
												AP_F4(endM.m_Matrix.col[2])[2] * AP_F4(endM.m_Matrix.col[2])[2] +
											AP_F4(endM.m_Matrix.col[2])[3] * AP_F4(endM.m_Matrix.col[2])[3])) {
			for (int i = 0; i < 4; i++) {
				AP_F4(endM.m_Matrix.col[2])[i] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[i];
			}
		}
		vehicleInvM = this->m_character->GetMatrixByUpWithHeading(endM, vUp);
		endM = vehicleInvM;
		pIVar2 = (this->m_data->m_requestedVehicle).m_pPointer;
		MStack_c0 = pIVar2->GetMatrix();
		((MAm4 *)(&vehicleInvM))->MAm4::invertRotateTranslate(MStack_c0);
		MStack_c0 = vehicleInvM * startM;
		startM = MStack_c0;
		if (1e-05f < fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11) {
			AP_F4(endM.m_Matrix.col[3])[0] = fVar8;
			AP_F4(endM.m_Matrix.col[3])[1] = fVar9;
			AP_F4(endM.m_Matrix.col[3])[2] = fVar10;
			AP_F4(endM.m_Matrix.col[3])[3] = fVar11;
			MStack_c0 = vehicleInvM * endM;
			endM = MStack_c0;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[3] = fVar21 - fVar21;
			this->m_data->m_bAnimLinearIsWorld = false;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar21 - fVar21;
			if (bFollow) {
				AP_F4(followAnimationOffset.m_Vector)[1] = fVar19 - fVar19;
				AP_F4(followAnimationOffset.m_Vector)[0] = fVar18 - fVar18;
				AP_F4(followAnimationOffset.m_Vector)[2] = fVar20 - fVar20;
				AP_F4(followAnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				if ((uint)offsetAnimType < 0xec) {
					MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,offsetAnimType,EVehicleDoor_Undef);
					AP_LNSET<0,12>(followAnimationOffset.m_Vector, AP_LN<0,12>(MVar7.m_Vector));
					AP_F4(followAnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				}
				for (int i = 0; i < 4; i++) {
					AP_F4(endM.m_Matrix.col[3])[i] = AP_F4(endM.m_Matrix.col[3])[i] - AP_F4(followAnimationOffset.m_Vector)[i];
				}
				pCVar1 = this->m_data;
				for (int i = 0; i < 4; i++) {
					AP_F4((pCVar1->m_requestedOffset).m_Vector)[i] = AP_F4(endM.m_Matrix.col[3])[i];
				}
				GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},door, seatedOffset);
				MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,animType,EVehicleDoor_Undef)
				;
				fVar8 = AP_F4(endM.m_Matrix.col[3])[0] - (AP_F4(seatedOffset.m_Vector)[0] + AP_F4(MVar7.m_Vector)[0]);
				fVar9 = AP_F4(endM.m_Matrix.col[3])[1] - (AP_F4(seatedOffset.m_Vector)[1] + AP_F4(MVar7.m_Vector)[1]);
				fVar10 = AP_F4(endM.m_Matrix.col[3])[2] - (AP_F4(seatedOffset.m_Vector)[2] + AP_F4(MVar7.m_Vector)[2]);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar8;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[3] =
						AP_F4(endM.m_Matrix.col[3])[3] - (AP_F4(seatedOffset.m_Vector)[3] + AP_F4(MVar7.m_Vector)[3]);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar8;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				pCVar1 = this->m_data;
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] =
						AP_F4(seatedOffset.m_Vector)[0] - AP_F4(endM.m_Matrix.col[3])[0];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] =
						AP_F4(seatedOffset.m_Vector)[1] - AP_F4(endM.m_Matrix.col[3])[1];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] =
						AP_F4(seatedOffset.m_Vector)[2] - AP_F4(endM.m_Matrix.col[3])[2];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] =
						AP_F4(seatedOffset.m_Vector)[3] - AP_F4(endM.m_Matrix.col[3])[3];
			}
			else {
				pCVar1 = this->m_data;
				for (int i = 0; i < 4; i++) {
					AP_F4((pCVar1->m_requestedOffset).m_Vector)[i] = AP_F4(MStack_c0.m_Matrix.col[3])[i];
				}
				MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,animType,EVehicleDoor_Undef)
				;
				fVar8 = fVar21 * fVar21;
				fVar13 = AP_F4(MVar7.m_Vector)[0];
				fVar14 = AP_F4(MVar7.m_Vector)[1];
				fVar15 = AP_F4(MVar7.m_Vector)[2];
				fVar9 = AP_F4(endM.m_Matrix.col[3])[0] -
								(AP_F4(startM.m_Matrix.col[0])[0] * fVar13 + AP_F4(startM.m_Matrix.col[1])[0] * fVar14 +
								AP_F4(startM.m_Matrix.col[2])[0] * fVar15 + AP_F4(startM.m_Matrix.col[3])[0] * fVar8);
				fVar10 = AP_F4(endM.m_Matrix.col[3])[1] -
								(AP_F4(startM.m_Matrix.col[0])[1] * fVar13 + AP_F4(startM.m_Matrix.col[1])[1] * fVar14 +
									AP_F4(startM.m_Matrix.col[2])[1] * fVar15 + AP_F4(startM.m_Matrix.col[3])[1] * fVar8);
				fVar11 = AP_F4(endM.m_Matrix.col[3])[2] -
								(AP_F4(startM.m_Matrix.col[0])[2] * fVar13 + AP_F4(startM.m_Matrix.col[1])[2] * fVar14 +
									AP_F4(startM.m_Matrix.col[2])[2] * fVar15 + AP_F4(startM.m_Matrix.col[3])[2] * fVar8);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar11;
				AP_F4(v4AnimationOffset.m_Vector)[3] =
						AP_F4(endM.m_Matrix.col[3])[3] -
						(AP_F4(startM.m_Matrix.col[0])[3] * fVar13 + AP_F4(startM.m_Matrix.col[1])[3] * fVar14 +
							AP_F4(startM.m_Matrix.col[2])[3] * fVar15 + AP_F4(startM.m_Matrix.col[3])[3] * fVar8);
				AP_F4(v4AnimationOffset.m_Vector)[0] = fVar9;
				AP_F4(v4AnimationOffset.m_Vector)[1] = fVar10;
				AP_F4(v4AnimationOffset.m_Vector)[2] = fVar11;
				AP_F4(v4AnimationOffset.m_Vector)[3] = fVar21 - fVar21;
				pCVar1 = this->m_data;
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] =
						AP_F4(startM.m_Matrix.col[3])[0] - AP_F4(endM.m_Matrix.col[3])[0];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] =
						AP_F4(startM.m_Matrix.col[3])[1] - AP_F4(endM.m_Matrix.col[3])[1];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] =
						AP_F4(startM.m_Matrix.col[3])[2] - AP_F4(endM.m_Matrix.col[3])[2];
				AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] =
						AP_F4(startM.m_Matrix.col[3])[3] - AP_F4(endM.m_Matrix.col[3])[3];
			}
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			fVar10 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] =
					AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedUp).m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedHeading).m_Vector)[3] = fVar21 - fVar21;
			this->m_data->m_bAnimateRootInWorld = false;
			this->m_data->m_animLinearRotationY = 0.0f;
			pCVar1 = this->m_data;
			MVar6 = MAq::construct(startM);
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[i] = AP_F4(MVar6.m_Quaternion)[i];
			}
			pCVar1 = this->m_data;
			MVar6 = MAq::construct(endM);
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[i] = AP_F4(MVar6.m_Quaternion)[i];
			}
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3] = fVar10;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar10;
			this->m_data->m_fRootTimer = 0.0f;
			MVar12 = CharacterData::GetAnimationDuration(this->m_data,animType,EVehicleDoor_Undef);
			this->m_data->m_fRootDuration = MVar12;
			if (this->m_data->m_fRootDuration < 0.0f) {
				this->m_data->m_fRootDuration = 0.033333335f;
			}
		}
		else {
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[3] = fVar21 - fVar21;
			this->m_data->m_bAnimLinearIsWorld = false;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar18 - fVar18;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar19 - fVar19;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar20 - fVar20;
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar21 - fVar21;
			MVar7 = CharacterData::GetAnimationRootTranslation(this->m_data,animType,EVehicleDoor_Undef);
			MVar12 = -3.40282347e+38f;
			pCVar1 = this->m_data;
			fVar8 = AP_F4(startM.m_Matrix.col[3])[0] + AP_F4(MVar7.m_Vector)[0];
			fVar9 = AP_F4(startM.m_Matrix.col[3])[1] + AP_F4(MVar7.m_Vector)[1];
			fVar10 = AP_F4(startM.m_Matrix.col[3])[2] + AP_F4(MVar7.m_Vector)[2];
			fVar11 = AP_F4(startM.m_Matrix.col[3])[3] + AP_F4(MVar7.m_Vector)[3];
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[0] = fVar8;
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[1] = fVar9;
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[2] = fVar10;
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[3] = fVar11;
			AP_F4(v4AnimationOffset.m_Vector)[0] = fVar18 - fVar18;
			AP_F4(v4AnimationOffset.m_Vector)[1] = fVar19 - fVar19;
			AP_F4(v4AnimationOffset.m_Vector)[2] = fVar20 - fVar20;
			AP_F4(v4AnimationOffset.m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4(startM.m_Matrix.col[3])[0] - fVar8;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = AP_F4(startM.m_Matrix.col[3])[1] - fVar9;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = AP_F4(startM.m_Matrix.col[3])[2] - fVar10;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = AP_F4(startM.m_Matrix.col[3])[3] - fVar11;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar21 - fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
			fVar9 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
			fVar10 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] =
					AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9;
			AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10;
			this->m_data->m_bAnimateRootInWorld = false;
			this->m_data->m_animLinearRotationY = 0.0f;
			this->m_data->m_fRootTimer = 0.0f;
			this->m_data->m_fRootDuration = MVar12;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0] = fVar18 * fVar18;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1] = fVar19 * fVar19;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2] = fVar20 * fVar20;
			AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3] = fVar21 * fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar10;
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0] = fVar18 * fVar18;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1] = fVar19 * fVar19;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2] = fVar20 * fVar20;
			AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3] = fVar21 * fVar21;
			pCVar1 = this->m_data;
			fVar8 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1];
			fVar9 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2];
			fVar10 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3];
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0];
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[1] = fVar8;
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[2] = fVar9;
			AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[3] = fVar10;
		}
	}
	return;
}

// 0x25a830 OnFootStateMachine::SetupAnimatedGetOutShuffle
void OnFootStateMachine::SetupAnimatedGetOutShuffle(struct MAv4 &v4AnimationOffset, MAv4ref endPos, EVehicleDoor startDoor, EVehicleDoor endDoor, eAnimType shuffleAnimType, bool bShuffleIsRightToLeft) {
	CharacterData *pCVar1;
	float fVar2;
	bool bReverse;
	MAreal MVar4;
	MAv4 MVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4 startSeat;
	MAv4 endSeat;
	MAv4 shuffleOffset;

	fVar11 = 1.0f;
	fVar10 = 0.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	if ((shuffleAnimType < eAnimType_Bind) || (bReverse = false, eAnimType_Idle < shuffleAnimType)) {
		bReverse = true;
	}
	if (!bReverse) {
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4(shuffleOffset.m_Vector)[i] = 0.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_requestedCentre).m_Vector)[i] = 0.0f;
		}
		this->m_data->m_bAnimLinearIsWorld = false;
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[i] = 0.0f;
		}
		GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},startDoor, startSeat);
		GetSeatedOffset(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},endDoor, endSeat);
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_requestedOffset).m_Vector)[i] = AP_F4(endSeat.m_Vector)[i];
		}
		if ((uint)shuffleAnimType < 0xec) {
			MVar5 = CharacterData::GetAnimationRootTranslation(this->m_data,shuffleAnimType,EVehicleDoor_Undef);
			AP_LNSET<0,12>(shuffleOffset.m_Vector, AP_LN<0,12>(MVar5.m_Vector));
			AP_F4(shuffleOffset.m_Vector)[3] = fVar11 - fVar11;
			if (!bShuffleIsRightToLeft) {
				AP_F4(shuffleOffset.m_Vector)[1] = AP_F4(MVar5.m_Vector)[1] * -1.0f;
				AP_F4(shuffleOffset.m_Vector)[0] = AP_F4(MVar5.m_Vector)[0] * -1.0f;
				AP_F4(shuffleOffset.m_Vector)[2] = AP_F4(MVar5.m_Vector)[2] * -1.0f;
				AP_F4(shuffleOffset.m_Vector)[3] = (fVar11 - fVar11) * -1.0f;
			}
		}
		MVar4 = -3.40282347e+38f;
		if (startDoor != EVehicleDoor_FrontRight || endDoor != EVehicleDoor_FrontLeft) {
			AP_F4(shuffleOffset.m_Vector)[1] = AP_F4(shuffleOffset.m_Vector)[1] * -1.0f;
			AP_F4(shuffleOffset.m_Vector)[0] = AP_F4(shuffleOffset.m_Vector)[0] * -1.0f;
			AP_F4(shuffleOffset.m_Vector)[2] = AP_F4(shuffleOffset.m_Vector)[2] * -1.0f;
			AP_F4(shuffleOffset.m_Vector)[3] = AP_F4(shuffleOffset.m_Vector)[3] * -1.0f;
		}
		fVar6 = AP_F4(endSeat.m_Vector)[0] - (AP_F4(startSeat.m_Vector)[0] + AP_F4(shuffleOffset.m_Vector)[0]);
		fVar7 = AP_F4(endSeat.m_Vector)[1] - (AP_F4(startSeat.m_Vector)[1] + AP_F4(shuffleOffset.m_Vector)[1]);
		fVar2 = AP_F4(endSeat.m_Vector)[2] - (AP_F4(startSeat.m_Vector)[2] + AP_F4(shuffleOffset.m_Vector)[2]);
		AP_F4(v4AnimationOffset.m_Vector)[0] = fVar6;
		AP_F4(v4AnimationOffset.m_Vector)[1] = fVar7;
		AP_F4(v4AnimationOffset.m_Vector)[2] = fVar2;
		AP_F4(v4AnimationOffset.m_Vector)[3] =
				AP_F4(endSeat.m_Vector)[3] - (AP_F4(startSeat.m_Vector)[3] + AP_F4(shuffleOffset.m_Vector)[3]);
		AP_F4(v4AnimationOffset.m_Vector)[0] = fVar6;
		AP_F4(v4AnimationOffset.m_Vector)[1] = fVar7;
		AP_F4(v4AnimationOffset.m_Vector)[2] = fVar2;
		AP_F4(v4AnimationOffset.m_Vector)[3] = fVar11 - fVar11;
		pCVar1 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[i] = AP_F4(startSeat.m_Vector)[i] - AP_F4(endSeat.m_Vector)[i];
		}
		pCVar1 = this->m_data;
		fVar6 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
		fVar7 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar6;
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar7;
		AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		pCVar1 = this->m_data;
		fVar6 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1];
		fVar7 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2];
		fVar2 = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3];
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] = AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0];
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar6;
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar7;
		AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar2;
		this->m_data->m_bAnimateRootInWorld = false;
		this->m_data->m_animLinearRotationY = 0.0f;
		this->m_data->m_fRootTimer = 0.0f;
		this->m_data->m_fRootDuration = MVar4;
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0] = fVar8 * fVar8;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1] = fVar9 * fVar9;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2] = fVar10 * fVar10;
		AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3] = fVar11 * fVar11;
		pCVar1 = this->m_data;
		fVar6 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[1];
		fVar7 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[2];
		fVar2 = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[3];
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qAnimatedRoot).m_Quaternion)[0];
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar6;
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar7;
		AP_F4((pCVar1->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar2;
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0] = fVar8 * fVar8;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1] = fVar9 * fVar9;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2] = fVar10 * fVar10;
		AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3] = fVar11 * fVar11;
		pCVar1 = this->m_data;
		fVar8 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[1];
		fVar9 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[2];
		fVar10 = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[3];
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar1->m_qStartRoot).m_Quaternion)[0];
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[1] = fVar8;
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[2] = fVar9;
		AP_F4((pCVar1->m_qEndRoot).m_Quaternion)[3] = fVar10;
	}
	return;
}

// 0x25aa70 OnFootStateMachine::SetupGetOutOnSideCar
void OnFootStateMachine::SetupGetOutOnSideCar() {
	eCharPositionType type;
	eCharPositionType positionTypeByRequestedDoor;
	EVehicleDoor EVar2;
	MAq MVar3;
	CharacterData *pCVar4;
	uint8_t auVar5 [12];
	uint64_t uVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	MAm4 m4AttachOrientation;
	MAm4 m4DefaultOrientation;
	MAm4 MStack_60;

	fVar10 = 1.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	this->m_animsArray[1] = eAnimType_End;
	this->m_animsArray[0] = eAnimType_Escape;
	this->m_animEnterExitArrayIndex = 0;
	this->m_requestedDoor = this->m_data->m_door;
	positionTypeByRequestedDoor = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
	type = this->m_data->m_animPositionType;
	if (positionTypeByRequestedDoor == type) {
		pCVar4 = this->m_data;
	}
	else {
		EVar2 = CharacterData::VehicleAnimationPositionToDoor(type);
		this->m_data->m_door = EVar2;
		this->m_data->m_animPositionType = positionTypeByRequestedDoor;
		pCVar4 = this->m_data;
	}
	this->m_ignoreDoor = true;
	pCVar4->m_animLinearRotationY = 0.0f;
	pCVar4 = this->m_data;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	pCVar4 = this->m_data;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	pCVar4 = this->m_data;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[0] = fVar7 - fVar7;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[1] = fVar8 - fVar8;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[2] = fVar9 - fVar9;
	AP_F4(m4AttachOrientation.m_Matrix.col[3])[3] = fVar10 * fVar10;
	for (int i = 0; i < 4; i++) {
		AP_F4(m4AttachOrientation.m_Matrix.col[2])[i] = AP_F4((pCVar4->m_requestedTargetHeading).m_Vector)[i];
	}
	m4DefaultOrientation = this->m_character->GetMatrixByUpWithHeading(m4AttachOrientation, AP_VEC<MAv4ref>(*&(pCVar4->m_requestedTargetUp).m_Vector));
	m4AttachOrientation = m4DefaultOrientation;
	if (1.1920929e-07f < ABS(g_fOnSideCarRotYDegrees)) {
		((MAm4 *)(&m4DefaultOrientation))->MAm4::setYRotation(g_fOnSideCarRotYDegrees * 0.017453294f);
	}
	else {
		AP_LNSET<4,4>(auVar5, fVar9);
		AP_LNSET<0,4>(auVar5, fVar8);
		AP_LNSET<8,4>(auVar5, fVar10);
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[3] = fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[0] = fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[1] = fVar9;
		AP_F4(m4DefaultOrientation.m_Matrix.col[2])[2] = fVar10;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[0] = fVar7 * fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[1] = fVar8 * fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[2] = fVar9 * fVar9;
		AP_F4(m4DefaultOrientation.m_Matrix.col[3])[3] = fVar10 * fVar10;
		uVar6 = AP_LN<4,8>(auVar5);
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[3] = fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[0] = fVar9;
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[1] = BITCAST(float,(int)((ulong)uVar6 >> 0x20));
		AP_F4(m4DefaultOrientation.m_Matrix.col[1])[2] = fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[2] = fVar8;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[0] = fVar10;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[1] = fVar7;
		AP_F4(m4DefaultOrientation.m_Matrix.col[0])[3] = fVar9;
		AP_F4(MStack_60.m_Matrix.col[3])[2] = fVar8;
		AP_F4(MStack_60.m_Matrix.col[3])[0] = fVar10;
		AP_F4(MStack_60.m_Matrix.col[3])[1] = fVar7;
		AP_F4(MStack_60.m_Matrix.col[3])[3] = fVar9;
		for (int i = 0; i < 4; i++) {
			AP_F4(MStack_60.m_Matrix.col[0])[i] = AP_F4(m4DefaultOrientation.m_Matrix.col[3])[i];
		}
		MStack_60.m_Matrix.col[1] = m4DefaultOrientation.m_Matrix.col[2];
		MStack_60.m_Matrix.col[2] = m4DefaultOrientation.m_Matrix.col[1];
	}
	MStack_60 = m4AttachOrientation * m4DefaultOrientation;
	m4AttachOrientation = MStack_60;
	pCVar4 = this->m_data;
	fVar7 = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[1];
	fVar8 = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[2];
	fVar9 = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[3];
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[0] = AP_F4((pCVar4->m_requestedTargetCentre).m_Vector)[0];
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[1] = fVar7;
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[2] = fVar8;
	AP_F4((pCVar4->m_v4AttachOffset).m_Vector)[3] = fVar9;
	pCVar4 = this->m_data;
	MVar3 = MAq::construct(m4AttachOrientation);
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar4->m_qAttachOffset).m_Quaternion)[i] = AP_F4(MVar3.m_Quaternion)[i];
	}
	return;
}

// 0x25ac30 OnFootStateMachine::SetupGetOutInvertedCar
eAnimType OnFootStateMachine::SetupGetOutInvertedCar(struct MAm4 &m) {
	CharacterData *pCVar1;
	eCharPositionType type;
	float fVar2;
	float fVar3;
	float fVar4;
	eCharPositionType positionTypeByRequestedDoor;
	EVehicleDoor EVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	MAm4 MStack_60;

	fVar10 = 1.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	AP_F4((m.m_Matrix).col[2])[0] = 0.0f;
	AP_F4((m.m_Matrix).col[2])[1] = 0.0f;
	AP_F4((m.m_Matrix).col[2])[2] = 1.0f;
	AP_F4((m.m_Matrix).col[2])[3] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[0] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[1] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[2] = 0.0f;
	AP_F4((m.m_Matrix).col[3])[3] = 1.0f;
	AP_F4((m.m_Matrix).col[0])[0] = 1.0f;
	AP_F4((m.m_Matrix).col[0])[1] = 0.0f;
	AP_F4((m.m_Matrix).col[0])[2] = 0.0f;
	AP_F4((m.m_Matrix).col[0])[3] = 0.0f;
	AP_F4((m.m_Matrix).col[1])[0] = 0.0f;
	AP_F4((m.m_Matrix).col[1])[1] = 1.0f;
	AP_F4((m.m_Matrix).col[1])[2] = 0.0f;
	AP_F4((m.m_Matrix).col[1])[3] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[0] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[1] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[2] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[0])[3] = 1.0f;
	pCVar1 = this->m_data;
	AP_F4(MStack_60.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[1])[1] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[1])[2] = 1.0f;
	AP_F4(MStack_60.m_Matrix.col[1])[3] = 0.0f;
	fVar2 = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[1];
	fVar3 = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[2];
	fVar4 = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[3];
	AP_F4(MStack_60.m_Matrix.col[2])[0] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[2])[1] = 1.0f;
	AP_F4(MStack_60.m_Matrix.col[2])[2] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[2])[3] = 0.0f;
	AP_F4((m.m_Matrix).col[2])[0] = AP_F4((pCVar1->m_requestedTargetHeading).m_Vector)[0];
	AP_F4((m.m_Matrix).col[2])[1] = fVar2;
	AP_F4((m.m_Matrix).col[2])[2] = fVar3;
	AP_F4((m.m_Matrix).col[2])[3] = fVar4;
	AP_F4(MStack_60.m_Matrix.col[3])[0] = 1.0f;
	AP_F4(MStack_60.m_Matrix.col[3])[1] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[3])[2] = 0.0f;
	AP_F4(MStack_60.m_Matrix.col[3])[3] = 0.0f;
	MStack_60 = this->m_character->GetMatrixByUpWithHeading(m, AP_VEC<MAv4ref>(*&(this->m_data->m_requestedTargetUp).m_Vector));
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[3])[i] = AP_F4(MStack_60.m_Matrix.col[3])[i];
	}
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[0])[i] = AP_F4(MStack_60.m_Matrix.col[0])[i];
	}
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[1])[i] = AP_F4(MStack_60.m_Matrix.col[1])[i];
	}
	for (int i = 0; i < 4; i++) {
		AP_F4((m.m_Matrix).col[2])[i] = AP_F4(MStack_60.m_Matrix.col[2])[i];
	}
	pCVar1 = this->m_data;
	fVar2 = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[1];
	fVar3 = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[2];
	fVar4 = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[3];
	AP_F4((m.m_Matrix).col[3])[0] = AP_F4((pCVar1->m_requestedTargetCentre).m_Vector)[0];
	AP_F4((m.m_Matrix).col[3])[1] = fVar2;
	AP_F4((m.m_Matrix).col[3])[2] = fVar3;
	AP_F4((m.m_Matrix).col[3])[3] = fVar4;
	this->m_data->m_animLinearRotationY = 0.0f;
	pCVar1 = this->m_data;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar1->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	pCVar1 = this->m_data;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
	AP_F4((pCVar1->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
	this->m_animEnterExitArrayIndex = -1;
	this->m_animsArray[0] = eAnimType_GetUpBack;
	this->m_animsArray[1] = eAnimType_End;
	this->m_requestedDoor = this->m_data->m_door;
	positionTypeByRequestedDoor = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
	type = this->m_data->m_animPositionType;
	if (positionTypeByRequestedDoor == type) {
		this->m_ignoreDoor = false;
	}
	else {
		EVar6 = CharacterData::VehicleAnimationPositionToDoor(type);
		this->m_data->m_door = EVar6;
		this->m_data->m_animPositionType = positionTypeByRequestedDoor;
		this->m_ignoreDoor = false;
	}
	return eAnimType_GetUpBack;
}

// 0x25ad68 OnFootStateMachine::SetupGetOutBike
void OnFootStateMachine::SetupGetOutBike() {
	// locals in the PS2 build (incl. inlined callees):
	// int anims;
	// bool bLeftSide;
  CharacterData *data;
  EEnterExitVehicleReason enterExitReason;
  EVehicleDoor door;
  CAutoPtr_IHandling_int_ handling;
  IVehicle *pIVar6;
  eAnimType eVar7;
  MAreal speed;
  
  this->m_animEnterExitArrayIndex = -1;
  data = this->m_data;
  enterExitReason = data->m_enterExitReason;
  if (enterExitReason != eChangeVehicle_ForcedExit) {
    if (enterExitReason < eChangeVehicle_Purloining) {
      pIVar6 = (data->m_vehicle).m_pPointer;
    }
    else {
      if ((enterExitReason == eChangeVehicle_Crashed) || (enterExitReason == eChangeVehicle_DieOffBike))
      goto LAB_0025adf8;
      pIVar6 = (data->m_vehicle).m_pPointer;
    }
    speed = (pIVar6)->GetSpeed();
    if (_13CharacterData_s_fMinExitVehicleToBailSpeed <= ABS(speed)) {
      this->m_data->m_enterExitReason = eChangeVehicle_Bail;
    }
  }
LAB_0025adf8:
  this->m_ignoreDoor = true;
  door = this->m_data->m_door;
  this->m_requestedDoor = door;
  pIVar6 = (this->m_data->m_vehicle).m_pPointer;
  handling = (pIVar6)->GetHandling();
  ((handling.m_pPointer))->MsgBikeGetOff(door != EVehicleDoor_FrontRight, 0.24242425f);
  eVar7 = eAnimType_DisMountRight;
  if (door != EVehicleDoor_FrontRight) {
    eVar7 = eAnimType_DisMountLeft;
  }
  this->m_animEnterExitArrayIndex = 0;
  this->m_animsArray[0] = eVar7;
  this->m_animsArray[1] = eAnimType_End;
  this->m_data->m_requestedTargetOrientation = eCharacterOrientation_None;
  return;
}

// 0x25ae90 OnFootStateMachine::SetBikeCrashedMode
void OnFootStateMachine::SetBikeCrashedMode() {
	Type__6_7852 TVar2;
	eAnimType animType;
	HAnimControl *id;
	IVehicle *pIVar3;
	bool bVar5;
	uint32 hash_code;
	float fVar7;
	MAv4 MVar6;
	float fVar8;
	CharacterData *pCVar9;
	float fVar10;
	float fVar11;
	MAreal MVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	uint64_t uStack_70;
	CAutoPtr_SubAnimation_int_ CStack_68;
	CAutoPtr_SubAnimation_int_ CStack_64;
	AnimLib__Id aIStack_60 [4];
	MAv4 velocity;

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	MVar12 = 0.0f;
	pCVar9 = this->m_data;
	MVar6 = (this->m_character)->GetVelocity();
	fVar10 = GetHitByDamage(pCVar9->m_eRoleInLife,
													SQRT(AP_F4(MVar6.m_Vector)[0] * AP_F4(MVar6.m_Vector)[0] +
															AP_F4(MVar6.m_Vector)[1] * AP_F4(MVar6.m_Vector)[1] +
															AP_F4(MVar6.m_Vector)[2] * AP_F4(MVar6.m_Vector)[2] +
															(fVar17 - fVar17) * (fVar17 - fVar17)),1.0f);
	this->m_bailDamage = fVar10;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animEnterExitArrayIndex = -1;
	TVar2 = this->m_data->m_animDriveType;
	this->m_data->m_animDriveType = None;
	if (TVar2 == SportsBike) {
		MVar12 = 0.225f;
	}
	fVar10 = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	pCVar9 = this->m_data;
	animType = HitByCarAnims[(int)(fVar10 * 1.5f)];
	hash_code = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
															pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
															pCVar9->m_animPositionType,animType,false);
	bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar5) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar9 = this->m_data;
	}
	else {
		pCVar9 = this->m_data;
	}
	id = (pCVar9->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_60)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, -1.0f);
		(pCVar9->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
	bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	if (bVar5) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = animType;
	}
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetClipTime(MVar12);
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	MVar6 = (this->m_character)->GetHeadingVector();
	fVar10 = AP_F4(MVar6.m_Vector)[0];
	fVar7 = AP_F4(MVar6.m_Vector)[2];
	fVar8 = AP_F4(MVar6.m_Vector)[3];
	pCVar9 = this->m_data;
	fVar11 = AP_F4(MVar6.m_Vector)[1] * 0.1f;
	fVar13 = fVar17 / SQRT(fVar10 * fVar10 + fVar11 * fVar11 + fVar7 * fVar7 + fVar8 * fVar8);
	float uStack_70_x = fVar10 * fVar13;
	float uStack_70_y = fVar11 * fVar13;
	float CStack_68_f = fVar7 * fVar13;
	float CStack_64_f = fVar8 * fVar13;
	pIVar3 = (pCVar9->m_vehicle).m_pPointer;
	AP_F4(velocity.m_Vector)[0] = uStack_70_x;
	AP_F4(velocity.m_Vector)[1] = uStack_70_y;
	AP_F4(velocity.m_Vector)[2] = CStack_68_f;
	AP_F4(velocity.m_Vector)[3] = CStack_64_f;
	MVar12 = (pIVar3)->GetSpeed();
	fVar10 = ABS(MVar12) * 0.75f;
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar9->m_additionalVelocity).m_Vector)[i] = AP_F4(velocity.m_Vector)[i] * fVar10;
	}
	if (AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] < 0.0f) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	if (3.0f < AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1]) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 3.0f;
	}
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[3] = fVar17 - fVar17;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[3] = fVar17 - fVar17;
	this->m_flying = true;
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->ForceMatrixUpright();
	this->m_fullBodyMode = eOnFootFullBodyMode_BikeCrashWaitLandMode;
	return;
}

// 0x25b210 OnFootStateMachine::BikeCrashWaitLandMode
void OnFootStateMachine::BikeCrashWaitLandMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	float fVar4;
	MAm4 m4TurnMatrix;
	MAm4 MStack_80;
	AnimLib__Id aIStack_40 [4];

	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar1) {
		((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
		pCVar3 = this->m_data;
		MStack_80 = pCVar3->m_m4Matrix * m4TurnMatrix;
		(pCVar3->m_m4Matrix) = MStack_80;
	}
	this->ApplyFrictionAndGravityToVel(1.0f);
	fVar4 = this->m_groundHeight;
	if (-3.40282347e+38f < fVar4) {
		if (fVar4 < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) {
			this->m_flying = true;
		}
		else {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar4;
			AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
		}
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	bVar1 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_HitByCarEnd,false);
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		id = (pCVar3->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_HitByCarEnd;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->SetVelocityFromAnim(true, true);
		this->SetRotationFromAnim();
		this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitTumbleMode;
	}
	return;
}

// 0x25b428 OnFootStateMachine::SetBikeDieMode
void OnFootStateMachine::SetBikeDieMode() {
	IVehicle *pIVar1;
	HAnimControl *id;
	bool bVar5;
	CAutoPtr_IHandling_int_ CVar6;
	uint32 hash_code;
	eAnimType eVar7;
	MAv4 MVar8;
	CharacterData *pCVar9;
	MAreal MVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	AnimLib__Id aIStack_60 [4];
	MAv4 velocity;

	fVar12 = 0.0f;
	fVar13 = 0.0f;
	fVar14 = 0.0f;
	fVar15 = 0.0f;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animEnterExitArrayIndex = -1;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	CVar6 = (pIVar1)->GetHandling();
	((CVar6.m_pPointer))->MsgBikeRiderBailed();
	pCVar9 = this->m_data;
	hash_code = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
															pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
															pCVar9->m_animPositionType,eAnimType_BikeDie,false);
	bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar5) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar9 = this->m_data;
	}
	else {
		pCVar9 = this->m_data;
	}
	id = (pCVar9->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_60)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, -1.0f);
		(pCVar9->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
	bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar7 = eAnimType_Undef;
	if (bVar5) {
		pCVar9 = this->m_data;
	}
	else {
		pCVar9 = this->m_data;
		eVar7 = eAnimType_BikeDie;
	}
	pCVar9->m_fullBodyAnimType = eVar7;
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	MVar8 = (this->m_character)->GetHeadingVector();
	pCVar9 = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(velocity.m_Vector)[i] = AP_F4(MVar8.m_Vector)[i];
	}
	pIVar1 = (pCVar9->m_vehicle).m_pPointer;
	MVar10 = (pIVar1)->GetSpeed();
	fVar11 = ABS(MVar10);
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar9->m_additionalVelocity).m_Vector)[i] = AP_F4(velocity.m_Vector)[i] * fVar11 * 0.55f;
	}
	if (AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] < 0.0f) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[3] = fVar15 - fVar15;
	this->m_flying = true;
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->ForceMatrixUpright();
	this->m_data->m_enterExitReason = eChangeVehicle_DieOffBike;
	this->m_fullBodyMode = eOnFootFullBodyMode_BikeDieMode;
	return;
}

// 0x25b6a8 OnFootStateMachine::BikeDieMode
void OnFootStateMachine::BikeDieMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	MAm4 m4TurnMatrix;
	MAm4 MStack_90;
	AnimLib__Id aIStack_50 [4];

	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar1) {
		((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
		pCVar3 = this->m_data;
		MStack_90 = pCVar3->m_m4Matrix * m4TurnMatrix;
		(pCVar3->m_m4Matrix) = MStack_90;
	}
	this->ApplyFrictionAndGravityToVel(1.0f);
	fVar4 = this->m_groundHeight;
	fVar5 = AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1];
	if (-3.40282347e+38f < fVar4) {
		if (fVar5 <= fVar4) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar4;
			AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
		}
		else {
			this->m_flying = true;
		}
	}
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		fVar4 = this->m_groundHeight;
	}
	else {
		pCVar3 = this->m_data;
		fVar4 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0];
		fVar10 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1];
		fVar11 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2];
		fVar12 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3];
		if (0.001f < fVar4 * fVar4 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12) {
			return;
		}
		fVar4 = this->m_groundHeight;
	}
	if (fVar5 <= fVar4 + 0.51f) {
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar4;
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_HitByCarEnd,false);
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		id = (pCVar3->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_HitByCarEnd;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->SetVelocityFromAnim(true, true);
		this->SetRotationFromAnim();
		this->SetDeadOverlayMode();
		(this->m_data->m_animState).m_state = eAState_Dead;
		(this->m_data->m_animState).m_condition = eACond_Frozen;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar6 - fVar6;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar7 - fVar7;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar8 - fVar8;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar9 - fVar9;
		this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
	}
	return;
}

// 0x25b950 OnFootStateMachine::SetBikeHijackMode
void OnFootStateMachine::SetBikeHijackMode() {
	HAnimControl *id;
	IVehicle *pIVar3;
	bool bVar6;
	uint32 hash_code;
	eAnimType eVar7;
	CAutoPtr_IVehicle_int_ CVar8;
	CAutoPtr_const_IVehicleSpecification_int_ CVar9;
	HAnimClip clip;
	long lVar11;
	MAv4 MVar12;
	CharacterData *pCVar13;
	MAreal MVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	uint8_t auStack_c0 [16];
	AnimLib__Id hijackId;
	HAnimClip hijackClip;
	MAm4 m4Root;
	AnimLib__Id IStack_60;
	HAnimClip HStack_5c;
	HAnimClip aHStack_58 [2];
	MAv4 velocity;

	fVar15 = 0.0f;
	fVar16 = 0.0f;
	fVar17 = 0.0f;
	fVar18 = 0.0f;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animArrayIndex = 0;
	this->m_animEnterExitArrayIndex = -1;
	pCVar13 = this->m_data;
	hash_code = GetBestHashCode(pCVar13->m_characterAnimationType,pCVar13->m_skinGenericAnimType,
															pCVar13->m_animDriveType,pCVar13->m_weaponAnimType,
															pCVar13->m_animPositionType,eAnimType_BikeDie,false);
	bVar6 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar6) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar13 = this->m_data;
	}
	else {
		pCVar13 = this->m_data;
	}
	id = (pCVar13->m_piAnimControl).m_pPointer;
	new ((void *)(&IStack_60)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(&IStack_60), 0, -1.0f);
		(pCVar13->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
	bVar6 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar7 = eAnimType_Undef;
	if (bVar6) {
		pCVar13 = this->m_data;
	}
	else {
		pCVar13 = this->m_data;
		eVar7 = eAnimType_BikeDie;
	}
	pCVar13->m_fullBodyAnimType = eVar7;
	((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::Kicked(AP_VEC<MAv4>((this->m_data->m_m4Matrix).m_Matrix.col[3]));
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetPlaybackSpeed(1.0f);
	this->SetVelocityFromAnim(true, true);
	pCVar13 = this->m_data;
	fVar19 = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[1];
	fVar20 = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[2];
	fVar21 = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[3];
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[0] = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[0] * 1.5f;
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[1] = fVar19 * 1.5f;
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[2] = fVar20 * 1.5f;
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[3] = fVar21 * 1.5f;
	pCVar13 = this->m_data;
	if (pCVar13->m_eRoleInLife == eCharacterRole_Player) {
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
		pCVar13 = this->m_data;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
	}
	else {
		CVar8 = (this->m_character)->GetVehicle();
		CVar9 = ((CVar8.m_pPointer))->GetSpecification();
		lVar11 = (long)(CVar9.m_pPointer)->GetDriveType();
		if (lVar11 == 0xd) {
			bVar6 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar6) {
				HStack_5c = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
				hijackId.m_hashedName = ((HAnimClip *)(&HStack_5c))->HAnimClip::GetId().m_hashedName;
				((HAnimClip *)(&HStack_5c))->~HAnimClip();
				clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->HAnimSystem::GetClip(hijackId);
				hijackClip.m_piClipIndex = clip.m_piClipIndex;
				aHStack_58[0] = clip;
				MVar14 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
				m4Root = this->m_character->GetAnimationRootMatrix(clip, MVar14);
				((HAnimClip *)(aHStack_58))->~HAnimClip();
				pCVar13 = this->m_data;
				for (int i = 0; i < 4; i++) {
					AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[i] = AP_F4(m4Root.m_Matrix.col[3])[i];
				}
				pCVar13 = this->m_data;
				fVar19 = AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1];
				fVar20 = AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2];
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0] =
						AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0];
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1] = fVar19;
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2] = fVar20;
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
				pCVar13 = this->m_data;
				pCVar13->m_prevAnimatedAttachOffset = pCVar13->m_animatedAttachOffset;
				((HAnimClip *)(&hijackClip))->~HAnimClip();
				((AnimLib__Id *)(&hijackId))->~AnimLib__Id();
				pCVar13 = this->m_data;
				goto LAB_0025bc3c;
			}
			pCVar13 = this->m_data;
		}
		else {
			pCVar13 = this->m_data;
		}
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
		pCVar13 = this->m_data;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
	}
	pCVar13 = this->m_data;
	LAB_0025bc3c:
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[0] = fVar15 - fVar15;
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[1] = fVar16 - fVar16;
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[2] = fVar17 - fVar17;
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[3] = fVar18 - fVar18;
	MVar12 = (this->m_character)->GetHeadingVector();
	pCVar13 = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(velocity.m_Vector)[i] = AP_F4(MVar12.m_Vector)[i];
	}
	pIVar3 = (pCVar13->m_vehicle).m_pPointer;
	MVar14 = (pIVar3)->GetSpeed();
	fVar15 = ABS(MVar14);
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar13->m_additionalVelocity).m_Vector)[i] = AP_F4(velocity.m_Vector)[i] * fVar15 * 0.55f;
	}
	if (AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] < 0.0f) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	this->m_flying = true;
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->ForceMatrixUpright();
	this->m_data->m_enterExitReason = eChangeVehicle_ForcedExit;
	this->m_fullBodyMode = eOnFootFullBodyMode_BikeHijackMode;
	return;
}

// 0x25bd48 OnFootStateMachine::BikeHijackMode
void OnFootStateMachine::BikeHijackMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	float characterHeight;
	AnimLib__Id aIStack_50 [4];

	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		this->ApplyFrictionAndGravityToVel(1.0f);
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	characterHeight = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1];
	bVar1 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if ((bVar1) && (characterHeight <= this->m_groundHeight + 0.51f)) {
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = this->m_groundHeight;
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_HitByCarEnd,false);
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		id = (pCVar3->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_HitByCarEnd;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->SetVelocityFromAnim(true, true);
		this->m_fullBodyMode = eOnFootFullBodyMode_BikeHijackWaitLandMode;
	}
	return;
}

// 0x25bee8 OnFootStateMachine::BikeHijackWaitLandMode
void OnFootStateMachine::BikeHijackWaitLandMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	AnimLib__Id aIStack_40 [4];

	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		this->ApplyFrictionAndGravityToVel(1.0f);
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	bVar1 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if ((bVar1) &&
		(pCVar3 = this->m_data, fVar8 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0],
		fVar9 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1],
		fVar10 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2],
		fVar11 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3],
		fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 <= 0.001f)) {
		this->m_flying = false;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] = fVar4 - fVar4;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] = fVar5 - fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] = fVar6 - fVar6;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] = fVar7 - fVar7;
		pCVar3 = this->m_data;
		if (pCVar3->m_health == 0.0f) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar3 = this->m_data;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar4 - fVar4;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar5 - fVar5;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar6 - fVar6;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar7 - fVar7;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
		}
		else {
			hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																	pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																	pCVar3->m_animPositionType,eAnimType_GetUp,false);
			bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar1) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
			}
			id = (pCVar3->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
				(pCVar3->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar2 = eAnimType_Undef;
			if (bVar1) {
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
				eVar2 = eAnimType_GetUp;
			}
			pCVar3->m_fullBodyAnimType = eVar2;
			this->SetVelocityFromAnim(true, true);
			this->SetRotationFromAnim();
			this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitGetUpMode;
		}
	}
	return;
}

// 0x25c0f8 OnFootStateMachine::IsBailFrozen
bool OnFootStateMachine::IsBailFrozen(int &bailtimer) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal duration;
	// MAreal result;
  CharacterData *pCVar1;
  float vector0_w;
  bool bVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  MAreal playbackSpeed;
  HAnimClip aHStack_40 [4];
  
  if (bailtimer < 0) {
    aHStack_40[0] = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClip(0);
    fVar6 = ((HAnimClip *)(aHStack_40))->GetDuration();
    ((HAnimClip *)(aHStack_40))->~HAnimClip();
    playbackSpeed = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetPlaybackSpeed();
    if (1e-05f < ABS(playbackSpeed)) {
      fVar6 = fVar6 / ABS(playbackSpeed);
    }
    else {
      fVar6 = 0.033333335f;
    }
    if (0.0f < fVar6) {
      bailtimer = (int)((fVar6 + fVar6) * 30.0f);
    }
    else {
      bailtimer = 1;
    }
    bVar3 = false;
    pCVar1 = this->m_data;
    fVar6 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
    fVar4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
    fVar5 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
    AP_SET4((this->m_vector0).m_Vector, AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0], fVar6, fVar4, fVar5);
  }
  else {
    bVar3 = true;
    if (bailtimer != 0) {
      pCVar1 = this->m_data;
      fVar6 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] - AP_F4((this->m_vector0).m_Vector)[0];
      fVar4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] - AP_F4((this->m_vector0).m_Vector)[1];
      fVar5 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] - AP_F4((this->m_vector0).m_Vector)[2];
      vector0_w = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3] - AP_F4((this->m_vector0).m_Vector)[3];
      if (0.0375f < fVar6 * fVar6 + fVar4 * fVar4 + fVar5 * fVar5 + vector0_w * vector0_w) {
        bailtimer = -1;
        AP_SET4((this->m_vector0).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
      }
      bVar3 = false;
    }
  }
  return bVar3;
}

// 0x25c268 OnFootStateMachine::SetBailMode
void OnFootStateMachine::SetBailMode() {
	IVehicle *pIVar1;
	HAnimControl *pHVar4;
	bool bVar5;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	EFactoryType EVar6;
	eAnimType eVar7;
	eCharPositionType eVar8;
	CAutoPtr_IHandling_int_ CVar9;
	uint32 hash;
	CharacterData *pCVar11;
	float fVar12;
	MAreal MVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	AnimLib__Id IStack_40;
	AnimLib__Id IStack_3c;
	AnimLib__Id aIStack_38 [2];

	fVar14 = 0.0f;
	fVar15 = 0.0f;
	fVar16 = 0.0f;
	fVar17 = 0.0f;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	MVar13 = (pIVar1)->GetSpeed();
	fVar12 = ABS(MVar13);
	if (fVar12 < 5.81152f) {
		this->m_bailDamage = 0.0f;
	}
	else if (8.940801f <= fVar12) {
		if (17.881601f <= fVar12) {
			if (fVar12 < 26.822401f) {
				this->m_bailDamage = 0.1f;
			}
			else {
				this->m_bailDamage = 0.25f;
			}
		}
		else {
			this->m_bailDamage = 0.05f;
		}
	}
	else {
		this->m_bailDamage = 0.025f;
	}
	this->m_animsArray[0] = eAnimType_End;
	this->m_isBailingTumblingTimer = -2;
	this->m_animArrayIndex = 0;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	this_00 = (pIVar1)->GetSpecification();
	EVar6 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
	if (EVar6 != EFactoryType_Bike_Handling) {
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_Bail,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar4 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_38)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar4->PlayAnimation(*(AnimLib__Id *)(aIStack_38), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_38))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar5) {
			this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			this->m_data->m_fullBodyAnimType = eAnimType_Bail;
		}
		goto LAB_0025c69c;
	}
	if (this->m_requestedDoor == EVehicleDoor_FrontLeft) {
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BikeBailLeft,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar4 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar4->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar5) {
			pCVar11 = this->m_data;
	LAB_0025c558:
			pCVar11->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			pCVar11 = this->m_data;
			eVar7 = eAnimType_BikeBailLeft;
	LAB_0025c564:
			pCVar11->m_fullBodyAnimType = eVar7;
		}
	}
	else if (this->m_requestedDoor == EVehicleDoor_FrontRight) {
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BikeBailRight,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar4 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar4->PlayAnimation(*(AnimLib__Id *)(&IStack_3c), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_3c))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (!bVar5) {
			pCVar11 = this->m_data;
			eVar7 = eAnimType_BikeBailRight;
			goto LAB_0025c564;
		}
		pCVar11 = this->m_data;
		goto LAB_0025c558;
	}
	eVar8 = CharacterData::DoorToVehicleAnimationPosition(this->m_requestedDoor);
	this->m_data->m_animPositionType = eVar8;
	this->m_data->m_door = this->m_requestedDoor;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	CVar9 = (pIVar1)->GetHandling();
	((CVar9.m_pPointer))->MsgBikeRiderBailed();
	LAB_0025c69c:
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	CharacterData::GetAnimationEventTime(this->m_data,this->m_data->m_fullBodyAnimType,0x90);
	this->m_animEnterExitArrayIndex = -1;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[3] = fVar17 - fVar17;
	this->m_fullBodyMode = eOnFootFullBodyMode_BailMode;
	return;
}

// 0x25c730 OnFootStateMachine::BailMode
void OnFootStateMachine::BailMode() {
	HAnimControl *pHVar1;
	IVehicle *pIVar2;
	CAutoPtr_IVehicle_int_ piVehicle;
	bool bVar5;
	uint32 hash;
	eAnimType eVar7;
	eCharPositionType eVar8;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	EFactoryType EVar9;
	MAv4 MVar10;
	CharacterData *pCVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	MAm4 m4TurnMatrix;
	MAm4 MStack_90;
	AnimLib__Id IStack_50;
	AnimLib__Id aIStack_4c [3];

	fVar12 = 0.0f;
	fVar13 = 0.0f;
	fVar14 = 0.0f;
	fVar15 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar11 = this->m_data;
	MStack_90 = pCVar11->m_m4Matrix * m4TurnMatrix;
	(pCVar11->m_m4Matrix) = MStack_90;
	bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar5) {
		return;
	}
	pCVar11 = this->m_data;
	if (this->m_requestedDoor == pCVar11->m_door) {
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BailLoop,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar1 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_50)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_50))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar7 = eAnimType_Undef;
		if (bVar5) {
			pCVar11 = this->m_data;
		}
		else {
	LAB_0025c988:
			pCVar11 = this->m_data;
			eVar7 = eAnimType_BailLoop;
		}
	}
	else {
		eVar8 = CharacterData::DoorToVehicleAnimationPosition(this->m_requestedDoor);
		this->m_data->m_animPositionType = eVar8;
		this->m_data->m_door = this->m_requestedDoor;
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BailLoop,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar1 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_4c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_4c), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_4c))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar7 = eAnimType_Undef;
		if (!bVar5) goto LAB_0025c988;
		pCVar11 = this->m_data;
	}
	pCVar11->m_fullBodyAnimType = eVar7;
	pCVar11 = this->m_data;
	if ((pCVar11->m_requestedVehicle).m_pPointer == (IVehicle *)nullptr) {
		pCVar11->m_animDriveType = None;
		goto LAB_0025cb5c;
	}
	pCVar11->m_animDriveType = None;
	pCVar11 = this->m_data;
	fVar16 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[0];
	fVar17 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[1];
	fVar18 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[2];
	fVar19 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[3];
	if (9.9999994e-11f <= fVar16 * fVar16 + fVar17 * fVar17 + fVar18 * fVar18 + fVar19 * fVar19) {
		pIVar2 = (pCVar11->m_requestedVehicle).m_pPointer;
		MVar10 = (pIVar2)->GetVelocity();
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar11->m_additionalVelocity).m_Vector)[i] = AP_F4(MVar10.m_Vector)[i] * 0.85f;
		}
		pCVar11 = this->m_data;
		if (0.0f <= AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1]) {
			pIVar2 = (pCVar11->m_vehicle).m_pPointer;
			this_00 = (pIVar2)->GetSpecification();
			EVar9 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
			pCVar11 = this->m_data;
			if (EVar9 == EFactoryType_Bike_Handling) {
				AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025ca78;
			}
		}
		else {
			AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1] = 0.0f;
	LAB_0025ca78:
			pCVar11 = this->m_data;
		}
		fVar19 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[1];
		fVar20 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[2];
		fVar21 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[3];
		fVar16 = AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1];
		fVar17 = AP_F4((pCVar11->m_additionalVelocity).m_Vector)[2];
		fVar18 = AP_F4((pCVar11->m_additionalVelocity).m_Vector)[3];
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[0] =
				AP_F4((pCVar11->m_additionalVelocity).m_Vector)[0] +
				AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[0] * 30.0f;
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1] = fVar16 + fVar19 * 30.0f;
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[2] = fVar17 + fVar20 * 30.0f;
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[3] = fVar18 + fVar21 * 30.0f;
		pCVar11 = this->m_data;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[0] = fVar12 - fVar12;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[1] = fVar13 - fVar13;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[2] = fVar14 - fVar14;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[3] = fVar15 - fVar15;
		this->m_data->m_animLinearRotationY = 0.0f;
	}
	else {
		pCVar11->m_animLinearRotationY = 0.0f;
	}
	this->m_flying = true;
	piVehicle.m_pPointer = (this->m_data->m_requestedVehicle).m_pPointer;
	if (piVehicle.m_pPointer == (IVehicle *)nullptr) {
	LAB_0025caf8:
		pCVar11 = this->m_data;
	}
	else if (this->m_data->m_enterExitReason == eChangeVehicle_Bail) {
		if (this->m_ignoreDoor == false) {
			this->EnterExitCloseDoor(piVehicle, this->m_doorPart);
			goto LAB_0025caf8;
		}
		pCVar11 = this->m_data;
	}
	else {
		pCVar11 = this->m_data;
	}
	OnFootStateMachine::ExitVehicleDetach(pCVar11, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->ForceMatrixUpright();
	LAB_0025cb5c:
	this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitLandMode;
	return;
}

// 0x25cb80 OnFootStateMachine::SetBailFallMode
void OnFootStateMachine::SetBailFallMode() {
	IVehicle *pIVar1;
	eCharPositionType positionType;
	Type__6_7852 TVar4;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	EFactoryType EVar5;
	CharacterData *pCVar6;
	MAv4 MVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;

	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	fVar11 = 0.0f;
	if ((uint)(this->m_fullBodyMode - eOnFootFullBodyMode_BailFallMode) < 3) {
		return;
	}
	pCVar6 = this->m_data;
	pIVar1 = (pCVar6->m_requestedVehicle).m_pPointer;
	if (pIVar1 == (IVehicle *)nullptr) goto LAB_0025cd78;
	fVar12 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0];
	fVar13 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1];
	fVar14 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2];
	fVar15 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3];
	if (9.9999994e-11f <= fVar12 * fVar12 + fVar13 * fVar13 + fVar14 * fVar14 + fVar15 * fVar15) {
		MVar7 = (pIVar1)->GetVelocity();
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar6->m_additionalVelocity).m_Vector)[i] = AP_F4(MVar7.m_Vector)[i] * 1.0f;
		}
		pCVar6 = this->m_data;
		if (0.0f <= AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1]) {
			pIVar1 = (pCVar6->m_vehicle).m_pPointer;
			this_00 = (pIVar1)->GetSpecification();
			EVar5 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
			pCVar6 = this->m_data;
			if (EVar5 == EFactoryType_Bike_Handling) {
				AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025cc84;
			}
		}
		else {
			AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = 0.0f;
	LAB_0025cc84:
			pCVar6 = this->m_data;
		}
		fVar15 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1];
		fVar16 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2];
		fVar17 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3];
		fVar12 = AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1];
		fVar13 = AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2];
		fVar14 = AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3];
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] =
				AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] +
				AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] * 30.0f;
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = fVar12 + fVar15 * 30.0f;
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2] = fVar13 + fVar16 * 30.0f;
		AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3] = fVar14 + fVar17 * 30.0f;
		pCVar6 = this->m_data;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
		this->m_data->m_animLinearRotationY = 0.0f;
	}
	else {
		pCVar6->m_animLinearRotationY = 0.0f;
	}
	this->m_flying = true;
	if (this->m_data->m_enterExitReason == eChangeVehicle_Bail) {
		if (this->m_ignoreDoor == false) {
			this->EnterExitCloseDoor(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_data->m_requestedVehicle).m_pPointer)}, this->m_doorPart);
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
	}
	else {
		pCVar6 = this->m_data;
	}
	positionType = pCVar6->m_animPositionType;
	TVar4 = pCVar6->m_animDriveType;
	OnFootStateMachine::ExitVehicleDetach(pCVar6, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_data->m_animPositionType = positionType;
	this->m_data->m_animDriveType = TVar4;
	pCVar6 = this->m_data;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar6->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
	pCVar6 = this->m_data;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar6->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
	this->m_requestedDoor = this->m_data->m_door;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->ForceMatrixUpright();
	LAB_0025cd78:
	this->m_fullBodyMode = eOnFootFullBodyMode_BailFallMode;
	return;
}

// 0x25cda0 OnFootStateMachine::BailFallMode
void OnFootStateMachine::BailFallMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	AnimLib__Id aIStack_40 [4];

	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_BailLoop,false);
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		id = (pCVar3->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_BailLoop;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->m_data->m_animDriveType = None;
		this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
		this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitLandMode;
	}
	this->BailWaitLandMode();
	return;
}

// 0x25cee8 OnFootStateMachine::SetBailVerticalMode
void OnFootStateMachine::SetBailVerticalMode(MAv4ref vel, bool bBounce) {
	CAutoPtr_IVehicle_int_ piVehicle;
	eCharPositionType positionType;
	Type__6_7852 TVar2;
	CharacterData *pCVar3;
	CCharacter *pCVar4;
	float fVar5;
	MAreal MVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4 animVel;

	fVar11 = 1.0f;
	fVar10 = 0.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	pCVar3 = this->m_data;
	AP_F4(animVel.m_Vector)[1] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] * 30.0f;
	AP_F4(animVel.m_Vector)[0] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] * 30.0f;
	AP_F4(animVel.m_Vector)[2] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] * 30.0f;
	AP_F4(animVel.m_Vector)[3] =
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] +
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] * 30.0f;
	if (9.9999994e-11f <=
			AP_F4(vel.m_Vector)[0] * AP_F4(vel.m_Vector)[0] + AP_F4(vel.m_Vector)[1] * AP_F4(vel.m_Vector)[1] +
			AP_F4(vel.m_Vector)[2] * AP_F4(vel.m_Vector)[2] + AP_F4(vel.m_Vector)[3] * AP_F4(vel.m_Vector)[3]) {
		animVel.m_Vector = vel.m_Vector;
	}
	if (!bBounce) {
		pCVar4 = this->m_character;
		goto LAB_0025d084;
	}
	if (9.9999994e-11f <=
			AP_F4(animVel.m_Vector)[0] * AP_F4(animVel.m_Vector)[0] + AP_F4(animVel.m_Vector)[1] * AP_F4(animVel.m_Vector)[1] +
			AP_F4(animVel.m_Vector)[2] * AP_F4(animVel.m_Vector)[2] + AP_F4(animVel.m_Vector)[3] * AP_F4(animVel.m_Vector)[3]) {
		pCVar3 = this->m_data;
		fVar5 = AP_F4(animVel.m_Vector)[0] * AP_F4((pCVar3->m_groundNormal).m_Vector)[0] +
						AP_F4(animVel.m_Vector)[1] * AP_F4((pCVar3->m_groundNormal).m_Vector)[1] +
						AP_F4(animVel.m_Vector)[2] * AP_F4((pCVar3->m_groundNormal).m_Vector)[2] +
						AP_F4(animVel.m_Vector)[3] * AP_F4((pCVar3->m_groundNormal).m_Vector)[3];
	}
	else {
		fVar5 = -12.0f;
	}
	if (fVar5 < 1e-05f) {
		if (-12.0f < fVar5) {
			fVar5 = -12.0f;
		}
		pCVar3 = this->m_data;
		fVar5 = fVar5 + fVar5;
		AP_F4(animVel.m_Vector)[1] = AP_F4(animVel.m_Vector)[1] - AP_F4((pCVar3->m_groundNormal).m_Vector)[1] * fVar5;
		AP_F4(animVel.m_Vector)[0] = AP_F4(animVel.m_Vector)[0] - AP_F4((pCVar3->m_groundNormal).m_Vector)[0] * fVar5;
		AP_F4(animVel.m_Vector)[2] = AP_F4(animVel.m_Vector)[2] - AP_F4((pCVar3->m_groundNormal).m_Vector)[2] * fVar5;
		AP_F4(animVel.m_Vector)[3] = AP_F4(animVel.m_Vector)[3] - AP_F4((pCVar3->m_groundNormal).m_Vector)[3] * fVar5;
	}
	else {
		if (1e-05f < fVar5) {
			if (12.0f <= fVar5) goto LAB_0025d080;
			fVar5 = 12.0f / fVar5;
		}
		else {
			pCVar3 = this->m_data;
			fVar5 = 12.0f;
			for (int i = 0; i < 4; i++) {
				AP_F4(animVel.m_Vector)[i] = AP_F4((pCVar3->m_groundNormal).m_Vector)[i];
			}
		}
		AP_F4(animVel.m_Vector)[1] = AP_F4(animVel.m_Vector)[1] * fVar5;
		AP_F4(animVel.m_Vector)[0] = AP_F4(animVel.m_Vector)[0] * fVar5;
		AP_F4(animVel.m_Vector)[2] = AP_F4(animVel.m_Vector)[2] * fVar5;
		AP_F4(animVel.m_Vector)[3] = AP_F4(animVel.m_Vector)[3] * fVar5;
	}
	LAB_0025d080:
	pCVar4 = this->m_character;
	LAB_0025d084:
	MVar6 = (pCVar4)->GetMinimumExitVehicleToBailSpeed();
	if (MVar6 * MVar6 <
			AP_F4(animVel.m_Vector)[0] * AP_F4(animVel.m_Vector)[0] + AP_F4(animVel.m_Vector)[1] * AP_F4(animVel.m_Vector)[1] +
			AP_F4(animVel.m_Vector)[2] * AP_F4(animVel.m_Vector)[2] + AP_F4(animVel.m_Vector)[3] * AP_F4(animVel.m_Vector)[3]) {
		fVar7 = fVar11 / SQRT(AP_F4(animVel.m_Vector)[0] * AP_F4(animVel.m_Vector)[0] +
													AP_F4(animVel.m_Vector)[1] * AP_F4(animVel.m_Vector)[1] +
													AP_F4(animVel.m_Vector)[2] * AP_F4(animVel.m_Vector)[2] +
													AP_F4(animVel.m_Vector)[3] * AP_F4(animVel.m_Vector)[3]);
		fVar5 = AP_F4(animVel.m_Vector)[1] * fVar7 * MVar6;
		AP_F4(animVel.m_Vector)[1] = fVar5;
		AP_F4(animVel.m_Vector)[0] = AP_F4(animVel.m_Vector)[0] * fVar7 * MVar6;
		AP_F4(animVel.m_Vector)[2] = AP_F4(animVel.m_Vector)[2] * fVar7 * MVar6;
		AP_F4(animVel.m_Vector)[3] = AP_F4(animVel.m_Vector)[3] * fVar7 * MVar6;
	}
	else {
		fVar5 = AP_F4(animVel.m_Vector)[1];
	}
	if (fVar5 < -14.535f) {
		AP_F4(animVel.m_Vector)[1] = -14.535f;
	}
	pCVar3 = this->m_data;
	piVehicle.m_pPointer = (pCVar3->m_requestedVehicle).m_pPointer;
	if (piVehicle.m_pPointer == (IVehicle *)nullptr) {
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_requestedDoor = EVehicleDoor_Undef;
		pCVar3 = this->m_data;
	}
	else {
		if (pCVar3->m_enterExitReason == eChangeVehicle_Bail) {
			if (this->m_ignoreDoor == false) {
				this->EnterExitCloseDoor(piVehicle, this->m_doorPart);
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
			}
		}
		else {
			pCVar3 = this->m_data;
		}
		positionType = pCVar3->m_animPositionType;
		TVar2 = pCVar3->m_animDriveType;
		OnFootStateMachine::ExitVehicleDetach(pCVar3, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
		this->m_data->m_animPositionType = positionType;
		this->m_data->m_animDriveType = TVar2;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_animatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar8 - fVar8;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar11 - fVar11;
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_doorPart = PST_NONE;
		this->m_doorPosition = 0.0f;
		this->m_ignoreDoor = true;
		this->ForceMatrixUpright();
		pCVar3 = this->m_data;
	}
	fVar5 = -3.40282347e+38f;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
	pCVar3 = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[i] = AP_F4(animVel.m_Vector)[i];
	}
	this->m_data->m_animLinearRotationY = 0.0f;
	this->m_flying = true;
	this->m_groundHeight = fVar5;
	this->SetBailFallMode();
	return;
}

// 0x25d268 OnFootStateMachine::BailWaitLandMode
void OnFootStateMachine::BailWaitLandMode() {
	HAnimControl *pHVar2;
	void *this_00;
	bool bVar3;
	eAnimType eVar4;
	uint32 hash;
	MAv4 pos;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4ref vel;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	MAm4 m4TurnMatrix;
	MAm4 MStack_c0;
	AnimLib__Id IStack_80;
	AnimLib__Id IStack_7c;
	AnimLib__Id aIStack_78 [2];
	MAv4 v4Vel;
	AnimLib__Id aIStack_60 [4];
	MAv4 v4VelDir;

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar7 = this->m_data;
	MStack_c0 = pCVar7->m_m4Matrix * m4TurnMatrix;
	(pCVar7->m_m4Matrix) = MStack_c0;
	this->ApplyFrictionAndGravityToVel(1.0f);
	fVar8 = -3.40282347e+38f;
	fVar9 = this->m_groundHeight;
	if (-3.40282347e+38f < fVar9) {
		pCVar7 = this->m_data;
		fVar9 = AP_F4((pCVar7->m_groundNormal).m_Vector)[0];
		fVar10 = AP_F4((pCVar7->m_groundNormal).m_Vector)[1];
		fVar13 = AP_F4((pCVar7->m_groundNormal).m_Vector)[2];
		fVar11 = AP_F4((pCVar7->m_groundNormal).m_Vector)[3];
		if (9.9999994e-11f <= fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13 + fVar11 * fVar11) {
			if (pCVar7->m_floorObject == (PHobject *)nullptr) {
				if (ABS(AP_F4((pCVar7->m_groundNormal).m_Vector)[1]) <= vu0_cos(vu0_from_bits(0x3fbde44f))) {
					AP_F4(vel.m_Vector)[1] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] * 30.0f;
					AP_F4(vel.m_Vector)[0] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] * 30.0f;
					AP_F4(vel.m_Vector)[2] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] * 30.0f;
					AP_F4(vel.m_Vector)[3] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] * 30.0f;
					this->SetBailVerticalMode(vel, true);
					this->m_groundHeight = fVar8;
					this->m_flying = true;
				}
				fVar9 = this->m_groundHeight;
			}
			else {
				fVar9 = this->m_groundHeight;
			}
		}
		else {
			fVar9 = this->m_groundHeight;
		}
	}
	this_00 = _7hamster_g_aSingletons[0x60];
	if ((fVar9 <= -3.40282347e+38f) || (fVar9 + 0.51f <= AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1])) {
		bVar3 = this->IsBailFrozen(this->m_isBailingTumblingTimer);
		if (!bVar3) {
			return;
		}
		this->m_character->CCharacter::SubtractDamage(this->m_bailDamage, false);
		fVar8 = this->m_groundHeight;
		if (fVar8 <= -3.40282347e+38f) {
			this->SetVerticalFallMode(true, true);
			return;
		}
		if (fVar8 <= AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) {
			this->SetVerticalFallMode(false, true);
			return;
		}
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
		pCVar7 = this->m_data;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
		bVar3 = (this->m_character)->IsDead();
		if (bVar3) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar7 = this->m_data;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] = fVar17 - fVar17;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
			return;
		}
		pCVar7 = this->m_data;
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_GetUpBack,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_60)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
			eVar4 = eAnimType_GetUpBack;
		}
		pCVar7->m_fullBodyAnimType = eVar4;
		this->SetVelocityFromAnim(true, true);
		this->SetRotationFromAnim();
		this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitGetUpMode;
		return;
	}
	pos = (this->m_character)->GetPosition();
	((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Fell(pos);
	this->m_character->CCharacter::SubtractDamage(this->m_bailDamage, false);
	AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = this->m_groundHeight;
	this->m_data->m_animDriveType = None;
	this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
	if (this->m_requestedDoor == EVehicleDoor_FrontLeft) {
		pCVar7 = this->m_data;
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_Tumble,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_80)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_80), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_80))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
			goto LAB_0025d72c;
		}
	}
	else {
		pCVar7 = this->m_data;
		if (this->m_requestedDoor == EVehicleDoor_FrontRight) {
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_TumbleRight,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_7c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_7c), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_7c))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
				eVar4 = eAnimType_TumbleRight;
			}
			goto LAB_0025d72c;
		}
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_Tumble,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_78)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_78), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_78))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
			goto LAB_0025d72c;
		}
	}
	pCVar7 = this->m_data;
	eVar4 = eAnimType_Tumble;
	LAB_0025d72c:
	pCVar7->m_fullBodyAnimType = eVar4;
	pCVar7 = this->m_data;
	this->m_requestedDoor = EVehicleDoor_Undef;
	fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
	fVar9 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
	fVar10 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
	fVar13 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3];
	if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13) {
		this->SetVelocityFromAnim(true, true);
	}
	else {
		this->SetVelocityFromAnim(true, true);
		if (this->m_bEnterExitIsBike == true) {
			pCVar7 = this->m_data;
			fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
			fVar9 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
			fVar10 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
			fVar13 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3];
			if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13) {
				fVar8 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0];
				fVar9 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1];
				fVar10 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2];
				fVar13 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3];
				if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13) {
					fVar9 = SQRT(fVar8 * fVar8 + 0.0f + fVar10 * fVar10 + (fVar17 - fVar17) * (fVar17 - fVar17)
											);
					if (1e-05f < fVar9) {
						fVar9 = 1.0f / fVar9;
						AP_F4(v4VelDir.m_Vector)[0] = fVar8 * fVar9;
						AP_F4(v4VelDir.m_Vector)[1] = fVar9 * 0.0f;
						AP_F4(v4VelDir.m_Vector)[2] = fVar10 * fVar9;
						AP_F4(v4VelDir.m_Vector)[3] = fVar13 * fVar9;
					}
					else {
						fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
						fVar9 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
						fVar10 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
						fVar13 = fVar17 / SQRT(fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10);
						AP_F4(v4VelDir.m_Vector)[0] = fVar8 * fVar13;
						AP_F4(v4VelDir.m_Vector)[1] = fVar9 * fVar13;
						AP_F4(v4VelDir.m_Vector)[2] = fVar10 * fVar13;
						AP_F4(v4VelDir.m_Vector)[3] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] * fVar13;
					}
					pCVar7 = this->m_data;
					AP_F4(v4Vel.m_Vector)[0] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
					AP_F4(v4Vel.m_Vector)[2] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
					AP_F4(v4Vel.m_Vector)[3] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3];
					AP_F4(v4Vel.m_Vector)[1] = 0.0f;
					fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
					fVar9 = SQRT(AP_F4(v4Vel.m_Vector)[0] * AP_F4(v4Vel.m_Vector)[0] + 0.0f +
											AP_F4(v4Vel.m_Vector)[2] * AP_F4(v4Vel.m_Vector)[2] + (fVar17 - fVar17) * (fVar17 - fVar17)
											);
					for (int i = 0; i < 4; i++) {
						AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[i] = AP_F4(v4VelDir.m_Vector)[i] * fVar9;
					}
					AP_F4((this->m_data->m_animLinearVelocity).m_Vector)[1] = fVar8;
					pCVar7 = this->m_data;
				}
				else {
					pCVar7 = this->m_data;
				}
			}
			else {
				pCVar7 = this->m_data;
			}
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
		}
	}
	this->m_isBailingTumblingTimer = -2;
	this->SetRotationFromAnim();
	this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitTumbleMode;
	return;
}

// 0x25db70 OnFootStateMachine::BailWaitTumbleMode
void OnFootStateMachine::BailWaitTumbleMode() {
	HAnimControl *pHVar1;
	bool bVar3;
	bool bVar4;
	uint32 hash;
	eAnimType eVar6;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	MAv4ref vel;
	unsigned __int128 auVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	MAm4 m4TurnMatrix;
	MAm4 MStack_a0;
	AnimLib__Id IStack_60;
	AnimLib__Id IStack_5c;
	AnimLib__Id IStack_58;
	AnimLib__Id IStack_54;
	AnimLib__Id aIStack_50 [4];

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar3) {
		((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
		pCVar7 = this->m_data;
		MStack_a0 = pCVar7->m_m4Matrix * m4TurnMatrix;
		(pCVar7->m_m4Matrix) = MStack_a0;
	}
	this->ApplyFrictionAndGravityToVel(1.0f);
	fVar8 = -3.40282347e+38f;
	if (-3.40282347e+38f < this->m_groundHeight) {
		pCVar7 = this->m_data;
		fVar9 = AP_F4((pCVar7->m_groundNormal).m_Vector)[0];
		fVar10 = AP_F4((pCVar7->m_groundNormal).m_Vector)[1];
		fVar11 = AP_F4((pCVar7->m_groundNormal).m_Vector)[2];
		fVar12 = AP_F4((pCVar7->m_groundNormal).m_Vector)[3];
		if (9.9999994e-11f <= fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12) {
			if (pCVar7->m_floorObject == (PHobject *)nullptr) {
				if (ABS(AP_F4((pCVar7->m_groundNormal).m_Vector)[1]) <= vu0_cos(vu0_from_bits(0x3fbde44f))) {
					AP_F4(vel.m_Vector)[1] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] * 30.0f;
					AP_F4(vel.m_Vector)[0] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] * 30.0f;
					AP_F4(vel.m_Vector)[2] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] * 30.0f;
					AP_F4(vel.m_Vector)[3] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] * 30.0f;
					this->SetBailVerticalMode(vel, true);
					this->m_groundHeight = fVar8;
					this->m_flying = true;
				}
				goto LAB_0025dcf8;
			}
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
	}
	else {
	LAB_0025dcf8:
		pCVar7 = this->m_data;
	}
	fVar8 = this->m_groundHeight;
	bVar3 = pCVar7->m_fullBodyAnimType == eAnimType_HitByCarEnd;
	if (-3.40282347e+38f < fVar8) {
		if (bVar3) {
			if (AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] <= fVar8) {
				AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
				AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025dd94;
			}
			pCVar7 = this->m_data;
		}
		else {
			if (AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] <= fVar8) {
				AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
				AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
				AP_F4((this->m_data->m_animLinearVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025dd94;
			}
			pCVar7 = this->m_data;
		}
	}
	else {
	LAB_0025dd94:
		pCVar7 = this->m_data;
	}
	if (pCVar7->m_fullBodyAnimType == eAnimType_BailLoop) {
		if (this->m_groundHeight < AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1]) {
			bVar3 = this->IsBailFrozen(this->m_isBailingTumblingTimer);
			if (!bVar3) {
				this->m_flying = true;
				return;
			}
			fVar8 = this->m_groundHeight;
			if (fVar8 <= -3.40282347e+38f) {
				bVar3 = true;
	LAB_0025e494:
				this->SetVerticalFallMode(bVar3, true);
				return;
			}
			if (fVar8 < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) {
				bVar3 = false;
				goto LAB_0025e494;
			}
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
			pCVar7 = this->m_data;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
			bVar3 = (this->m_character)->IsDead();
			if (bVar3) goto LAB_0025e34c;
			pCVar7 = this->m_data;
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_GetUpBack,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_50)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
				goto LAB_0025e45c;
			}
		}
		else {
			if ((pCVar7->m_requestedVehicle).m_pPointer != (IVehicle *)nullptr) {
				OnFootStateMachine::ExitVehicleDetach(pCVar7, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
				pCVar7 = this->m_data;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
				pCVar7 = this->m_data;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
				this->m_data->m_door = EVehicleDoor_None;
				this->m_ignoreDoor = true;
				this->m_doorPart = PST_NONE;
				this->m_doorPosition = 0.0f;
			}
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = this->m_groundHeight;
			this->m_flying = false;
			pCVar7 = this->m_data;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
			pCVar7 = this->m_data;
			if (pCVar7->m_health == 0.0f) {
	LAB_0025e34c:
				this->SetDeadOverlayMode();
				(this->m_data->m_animState).m_state = eAState_Dead;
				(this->m_data->m_animState).m_condition = eACond_Frozen;
				pCVar7 = this->m_data;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] = fVar14 - fVar14;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] = fVar15 - fVar15;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] = fVar16 - fVar16;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] = fVar17 - fVar17;
				this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
				return;
			}
			if (bVar3) {
				hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
																pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
																pCVar7->m_animPositionType,eAnimType_GetUp,false);
				bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
				if (bVar3) {
					((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
					this->m_data->m_fullBodyAnimType = eAnimType_None;
					pCVar7 = this->m_data;
				}
				else {
					pCVar7 = this->m_data;
				}
				pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
				new ((void *)(&IStack_54)) AnimLib__Id(hash);
				{
					HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_54), 0, -1.0f);
					(pCVar7->m_fullBodyAnim).operator=(playedAnim);
				}
				((AnimLib__Id *)(&IStack_54))->~AnimLib__Id();
				bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
				eVar6 = eAnimType_Undef;
				if (bVar3) {
					pCVar7 = this->m_data;
				}
				else {
					pCVar7 = this->m_data;
					eVar6 = eAnimType_GetUp;
				}
				goto LAB_0025e45c;
			}
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_GetUpBack,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_58)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_58), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_58))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
				goto LAB_0025e45c;
			}
		}
	}
	else {
		bVar4 = ((HAnimInstance *)(&pCVar7->m_fullBodyAnim))->HAnimInstance::IsFinished();
		if (!bVar4) {
			return;
		}
		fVar8 = this->m_groundHeight;
		if (fVar8 < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) {
			if (fVar8 <= -3.40282347e+38f) {
				return;
			}
			this->m_flying = true;
			return;
		}
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
		pCVar7 = this->m_data;
		fVar8 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0];
		fVar9 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1];
		fVar10 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2];
		fVar11 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3];
		if (0.001f < fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11) {
			return;
		}
		this->m_flying = false;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
		pCVar7 = this->m_data;
		if (pCVar7->m_health == 0.0f) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar7 = this->m_data;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] = fVar17 - fVar17;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
			return;
		}
		if (bVar3) {
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_GetUp,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_5c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_5c), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
				eVar6 = eAnimType_GetUp;
			}
			goto LAB_0025e45c;
		}
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_GetUpBack,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_60)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_60), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar6 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
			goto LAB_0025e45c;
		}
	}
	pCVar7 = this->m_data;
	eVar6 = eAnimType_GetUpBack;
	LAB_0025e45c:
	pCVar7->m_fullBodyAnimType = eVar6;
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitGetUpMode;
	return;
}

// 0x25e4d0 OnFootStateMachine::HasBeenNormalised
void OnFootStateMachine::HasBeenNormalised(struct MAv4 displacement) {
	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	CharacterData *pCVar1;
	bool bVar2;
	PHLineCollisionParameters params;
	PHLineCollisionResult lineResult;

	if (((this->m_data->m_eRoleInLife != eCharacterRole_Player) &&
			(this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle)) &&
		(bVar2 = this->IsBallistic(), !bVar2)) {
		pCVar1 = this->m_data;
		AP_F4(params.point.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		AP_F4(params.point.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		AP_F4(params.point.m_Vector)[1] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + 0.3f;
		AP_F4(params.direction.m_Vector)[0] = 0.0f;
		AP_F4(params.direction.m_Vector)[1] = -1.0f;
		params.length = 0.6f;
		params.lineCheck = 0x1ff;
		params.exclude = (PHobject *)nullptr;
		AP_F4(params.direction.m_Vector)[2] = 0.0f;
		phLineCollision(g_physics_engine,&params,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
										(BPStaticOverlaps *)nullptr,4);
		if (lineResult.result == 2) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] - (lineResult.intercept - 0.3f);
		}
	}
	return;
}

// 0x25e5e8 OnFootStateMachine::HitBySomething
bool OnFootStateMachine::HitBySomething(MAv4ref relativeVel, struct MAv4 *relativePos, PHobject *car, bool explosion) {
	// Rewritten from the asm (0x25e5e8). The PS2 code reads the post-collision
	// callback data as an IPostCollisionCallbackHandle (slot 0x20 =
	// postCollisionCallbackHandleVehicleAutoPtr), see StandingOnVehicle.
	CharacterData *data = this->m_data;
	if (car == nullptr) {
		return false;
	}
	if (data->m_health == 0.0f && !explosion) {
		return false;
	}
	auto dot4 = [](float *a, float *b) -> float {
		return ((a[0] * b[0] + a[1] * b[1]) + a[2] * b[2]) + a[3] * b[3];
	};
	auto hitVehicle = [car]() -> IVehicle * {
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)car);
		if (handle == nullptr) {
			return nullptr;
		}
		return handle->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer;
	};
	const float k30 = 0.033333335f;
	float *rv = AP_F4(relativeVel.m_Vector);
	MAv4 relScaled;
	float *rs = AP_F4(relScaled.m_Vector);
	for (int i = 0; i < 4; i++) {
		rs[i] = rv[i] * k30;
	}
	float relSpeed = sqrtf(dot4(rs, rs));
	if (relSpeed < 0.2f) {
		return false;
	}
	if (data->m_onMissionTruck) {
		return false;
	}
	MAv4 charVel;
	float *cv = AP_F4(charVel.m_Vector);
	for (int i = 0; i < 4; i++) {
		cv[i] = AP_F4(data->m_animLinearVelocity.m_Vector)[i] + AP_F4(data->m_additionalVelocity.m_Vector)[i] * k30;
	}
	float charSpeed = sqrtf(dot4(cv, cv));
	float perpSq;
	if (0.0f < charSpeed && 1e-05f < relSpeed) {
		float invRel = 1.0f / relSpeed;
		float invChar = 1.0f / charSpeed;
		float relN[4], neg[4], charN[4], perp[4];
		for (int i = 0; i < 4; i++) {
			relN[i] = rs[i] * invRel;
			neg[i] = 0.0f - relN[i];
			charN[i] = cv[i] * invChar;
		}
		neg[3] = (1.0f - relN[3]) - 1.0f;
		float d = dot4(charN, neg);
		for (int i = 0; i < 4; i++) {
			perp[i] = rs[i] - (relN[i] * d) * charSpeed;
		}
		perp[1] = 0.0f;
		perp[3] = 0.0f;
		perpSq = dot4(perp, perp);
	}
	else {
		float tmp[4] = {rs[0], 0.0f, rs[2], rs[3]};
		perpSq = dot4(tmp, tmp);
	}
	float perpSpeed = sqrtf(perpSq);

	// Player running into a car pushes the car.
	if (data->m_eRoleInLife == eCharacterRole_Player && 0.0f < perpSpeed && relativePos != nullptr &&
			this->m_fullBodyMode == eOnFootFullBodyMode_WalkMode &&
			this->m_dashSpeed * 0.95f <= sqrtf(dot4(AP_F4(data->m_requestedWalkVelocity.m_Vector), AP_F4(data->m_requestedWalkVelocity.m_Vector))) &&
			!data->m_standingOnVehicle) {
		float *rp = AP_F4(relativePos->m_Vector);
		MAv4 dirV;
		float *dir = AP_F4(dirV.m_Vector);
		for (int i = 0; i < 3; i++) {
			dir[i] = 0.0f - (rp[i] + 0.0f);
		}
		dir[3] = 0.0f;
		float inv = 1.0f / sqrtf((dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2]);
		for (int i = 0; i < 4; i++) {
			dir[i] = dir[i] * inv;
		}
		phObjectWakeUp((PHbaseObj *)car);
		IVehicle *vehicle = hitVehicle();
		if (vehicle != nullptr) {
			MAm4 m = vehicle->GetMatrix();
			float n[4] = {dir[0], dir[1], dir[2], 0.0f};
			float len = sqrtf(dot4(n, n));
			if (1e-05f < len) {
				float il = 1.0f / len;
				for (int i = 0; i < 4; i++) {
					n[i] = n[i] * il;
				}
			}
			if (0.75f < fabsf(dot4(n, AP_F4(m.m_Matrix.col[0])))) {
				for (int i = 0; i < 3; i++) {
					dir[i] = dir[i] * 3.0f;
				}
			}
			float upY = AP_F4(m.m_Matrix.col[1])[1];
			float scale = 1.0f;
			bool doScale = false;
			if ((int)vehicle->GetHandling().m_pPointer->BikeGetState() != 8) {
				for (int i = 0; i < 3; i++) {
					dir[i] = dir[i] * 10.0f;
				}
				if (upY < 0.3f) {
					scale = 0.3f;
					doScale = true;
				}
			}
			else if (upY < 0.3f) {
				scale = 5.5f;
				doScale = true;
			}
			else if (vehicle->IsImmobilised() || vehicle->IsDead()) {
				scale = 3.5f;
				doScale = true;
			}
			if (doScale) {
				for (int i = 0; i < 3; i++) {
					dir[i] = dir[i] * scale;
				}
			}
			if (8u < (uint)vehicle->GetPhysicsPriority()) {
				vehicle->SetPhysicsPriority((eVehiclePriority)8);
			}
		}
		float mass = phObjectMass(car);
		float s;
		if (mass < 100.0f) {
			s = mass + mass;
		}
		else if (mass == 800.0f) {
			s = mass * 0.5f;
		}
		else {
			s = mass * 0.05f;
		}
		for (int i = 0; i < 3; i++) {
			dir[i] = dir[i] * s;
		}
		dir[1] = 0.0f;
		MAv4 where;
		for (int i = 0; i < 4; i++) {
			AP_F4(where.m_Vector)[i] = 0.0f;
		}
		phObjectApplyImpulse(car, (MAv3 *)&dirV, (MAv3 *)&where);
	}
	if (phObjectMass(car) <= 100.0f) {
		return false;
	}
	if (!(0.2f < perpSpeed)) {
		return false;
	}
	eOnFootFullBodyMode mode = this->m_fullBodyMode;
	if (mode == eOnFootFullBodyMode_HitByCarMode || mode == eOnFootFullBodyMode_HitByCar2Mode ||
			mode == eOnFootFullBodyMode_HitByCarGetUpMode || mode == eOnFootFullBodyMode_BailWaitLandMode) {
		return false;
	}
	MAv4 outVel = relativeVel;
	float *ov = AP_F4(outVel.m_Vector);
	if (relativePos != nullptr) {
		float *rp = AP_F4(relativePos->m_Vector);
		float mass = phObjectMass(car);
		if (1000.0f < mass) {
			mass = 1000.0f;
		}
		IVehicle *vehicle = hitVehicle();
		if (vehicle != nullptr) {
			MAv4 v = vehicle->GetVelocity();
			if (1e-05f < sqrtf(dot4(AP_F4(v.m_Vector), AP_F4(v.m_Vector)))) {
				MAv4 v2 = vehicle->GetVelocity();
				float *pv = AP_F4(v2.m_Vector);
				float k = mass * 0.26666668f;
				float imp[4];
				for (int i = 0; i < 3; i++) {
					imp[i] = (0.0f - pv[i]) * k;
				}
				imp[3] = ((1.0f - pv[3]) - 1.0f) * k;
				MAv4 impulse;
				MAv4 where;
				float *ip = AP_F4(impulse.m_Vector);
				ip[0] = imp[0];
				ip[1] = 0.0f;
				ip[2] = imp[2];
				ip[3] = 0.0f;
				for (int i = 0; i < 4; i++) {
					AP_F4(where.m_Vector)[i] = 0.0f;
				}
				phObjectApplyImpulse(car, (MAv3 *)&impulse, (MAv3 *)&where);
			}
		}
		else {
			MAv4 impulse;
			float *ip = AP_F4(impulse.m_Vector);
			for (int i = 0; i < 3; i++) {
				ip[i] = 0.0f - (rp[i] + 0.0f);
			}
			ip[3] = 0.0f;
			float inv = 1.0f / sqrtf((ip[0] * ip[0] + ip[1] * ip[1]) + ip[2] * ip[2]);
			for (int i = 0; i < 4; i++) {
				ip[i] = ip[i] * inv;
			}
			float k = perpSpeed * (mass * 10.0f);
			for (int i = 0; i < 3; i++) {
				ip[i] = ip[i] * k;
			}
			ip[1] = 0.0f;
			MAv4 where;
			for (int i = 0; i < 4; i++) {
				AP_F4(where.m_Vector)[i] = 0.0f;
			}
			phObjectApplyImpulse(car, (MAv3 *)&impulse, (MAv3 *)&where);
		}
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
		IVehicle *playerVehicle = player->GetDriverBehaviour().m_pPointer->GetCharacter().m_pPointer->GetVehicle().m_pPointer;
		if (playerVehicle != nullptr) {
			PHbaseObj *list[1];
			playerVehicle->GetPhysicsObjects(list, 1);
			if ((void *)list[0] == (void *)car) {
				((CRumble *)(_7hamster_g_aSingletons[0x70]))->CRumble::SetImpact(EPlayer1, 7000.0f);
			}
		}
		MAv4 hitV = *relativePos;
		float *hv = AP_F4(hitV.m_Vector);
		hv[1] = (0.0f < hv[1]) ? hv[1] * 1.0125f : 0.0f;
		if (1e-05f < dot4(hv, hv)) {
			float inv = 1.0f / sqrtf((hv[0] * hv[0] + hv[1] * hv[1]) + hv[2] * hv[2]);
			for (int i = 0; i < 4; i++) {
				hv[i] = hv[i] * inv;
			}
			float s = 1.0f;
			if (1.0f < perpSpeed) {
				s = ((10.0f / (mass * 3.0f)) * perpSpeed) * 26.0f;
			}
			for (int i = 0; i < 4; i++) {
				hv[i] = hv[i] * s;
			}
		}
		else {
			for (int i = 0; i < 4; i++) {
				hv[i] = 0.0f;
			}
		}
		for (int i = 0; i < 4; i++) {
			ov[i] = rv[i] + hv[i] * k30;
		}
		float lenSq = dot4(ov, ov);
		if (0.48888895f <= lenSq) {
			float inv = 1.0f / sqrtf(lenSq);
			for (int i = 0; i < 4; i++) {
				ov[i] = (ov[i] * inv) * 0.73333335f;
			}
		}
	}
	mode = this->m_fullBodyMode;
	if (mode == eOnFootFullBodyMode_BikeCrashWaitLandMode || mode == eOnFootFullBodyMode_BailWaitLandMode ||
			mode == eOnFootFullBodyMode_BailWaitTumbleMode) {
		for (int i = 0; i < 4; i++) {
			AP_F4(data->m_additionalVelocity.m_Vector)[i] = AP_F4(data->m_additionalVelocity.m_Vector)[i] + ov[i];
		}
		return true;
	}
	float damage = 0.0f;
	if (data->m_eRoleInLife == eCharacterRole_Player) {
		if (0.16666667f < perpSpeed) {
			damage = 1.0f;
			if (perpSpeed < 0.6666667f) {
				damage = (perpSpeed - 0.16666667f) + (perpSpeed - 0.16666667f);
			}
		}
	}
	else if (0.06666667f < perpSpeed) {
		damage = 1.0f;
		if (perpSpeed < 0.40000004f) {
			damage = (perpSpeed - 0.06666667f) * 2.9999998f;
		}
	}
	damage = damage * 1.0f;
	if (1.0f < damage) {
		damage = 1.0f;
	}
	else if (damage < -1.0f) {
		damage = -1.0f;
	}
	if (mode != eOnFootFullBodyMode_HitByCarMode && mode != eOnFootFullBodyMode_HitByCar2Mode) {
		if (relativePos != nullptr) {
			IVehicle *vehicle = hitVehicle();
			if (vehicle != nullptr) {
				MAv4 pos = this->m_character->GetPosition();
				((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::Thwack(pos);
				((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->VehiclePedestrianCollisionCallback(CAutoPtr_IVehicle_int_{vehicle}, CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character});
			}
		}
		if (!explosion) {
			this->m_character->CCharacter::SubtractDamage(damage, true);
		}
		this->SetHitByCarMode(outVel, relativePos, car);
	}
	if (relativePos == nullptr) {
		return true;
	}
	IVehicle *vehicle = hitVehicle();
	if (vehicle != nullptr) {
		((AIPedestrianManager *)(_7hamster_g_aSingletons[0x26]))->AIPedestrianManager::RegisterHitByCar((ICharacter *)this->m_character, relativePos, CAutoPtr_IVehicle_int_{vehicle});
	}
	return true;
}

// 0x25f330 OnFootStateMachine::ApplyFrictionAndGravityToVel
void OnFootStateMachine::ApplyFrictionAndGravityToVel(float scaleFriction) {
	// locals in the PS2 build (incl. inlined callees):
	// float speed;
	// MAreal result;
	// float friction;
	// MAreal s;
	// MAreal dummy;
  CharacterData *data;
  float fVar2;
  float fVar3;
  float fVar4;
  char cVar5;
  float fVar6;
  float fVar7;
  float additionalVelocity_x;
  float additionalVelocity_y;
  float additionalVelocity_z;
  float additionalVelocity_w;
  
  data = this->m_data;
  additionalVelocity_x = AP_F4((data->m_additionalVelocity).m_Vector)[0];
  additionalVelocity_y = AP_F4((data->m_additionalVelocity).m_Vector)[1];
  additionalVelocity_z = AP_F4((data->m_additionalVelocity).m_Vector)[2];
  additionalVelocity_w = AP_F4((data->m_additionalVelocity).m_Vector)[3];
  fVar7 = SQRT(additionalVelocity_x * additionalVelocity_x + additionalVelocity_y * additionalVelocity_y + additionalVelocity_z * additionalVelocity_z + additionalVelocity_w * additionalVelocity_w);
  cVar5 = this->m_flying;
  if (0.0f < fVar7) {
    fVar6 = 15.5f;
    if ((bool)cVar5 != false) {
      fVar6 = scaleFriction * 4.0f;
    }
    fVar7 = 1.0f / fVar7;
    fVar2 = additionalVelocity_x - additionalVelocity_x * fVar7 * fVar6 * 0.033333335f;
    fVar3 = additionalVelocity_y - additionalVelocity_y * fVar7 * fVar6 * 0.033333335f;
    fVar4 = additionalVelocity_z - additionalVelocity_z * fVar7 * fVar6 * 0.033333335f;
    fVar7 = additionalVelocity_w - additionalVelocity_w * fVar7 * fVar6 * 0.033333335f;
    if (fVar2 * additionalVelocity_x + fVar3 * additionalVelocity_y + fVar4 * additionalVelocity_z + fVar7 * additionalVelocity_w < 0.0f) {
      AP_SET4((data->m_additionalVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    else {
      AP_SET4((data->m_additionalVelocity).m_Vector, fVar2, fVar3, fVar4, fVar7);
    }
    cVar5 = this->m_flying;
  }
  if (cVar5 != '\0') {
    AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] =
         AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] - 0.6666667f;
  }
  return;
}

// 0x25f438 OnFootStateMachine::SetGroundInfo
void OnFootStateMachine::SetGroundInfo(struct GroundInfo &ground_info) {
	eOnFootFullBodyMode eVar1;
	bool bVar3;
	char cVar4;
	bool bVar5;
	bool bVar6;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar11;
	CCharacter *pCVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	MAm4 m4TurnMatrix;
	MAm4 MStack_70;

	this->m_data->m_groundMaterial = ground_info.m_material;
	this->m_data->m_standingOnVehicle = false;
	this->m_data->m_floorObject = (PHobject *)nullptr;
	pCVar7 = this->m_data;
	if (ground_info.m_ground_found == false) {
		fVar13 = 0.0f;
		fVar8 = 1.0f;
		fVar9 = 0.0f;
		fVar11 = 0.0f;
	}
	else {
		fVar13 = AP_F4((ground_info.m_floor_normal).m_Vector)[0];
		fVar8 = AP_F4((ground_info.m_floor_normal).m_Vector)[1];
		fVar9 = AP_F4((ground_info.m_floor_normal).m_Vector)[2];
		fVar11 = AP_F4((ground_info.m_floor_normal).m_Vector)[3];
	}
	AP_F4((pCVar7->m_groundNormal).m_Vector)[0] = fVar13;
	AP_F4((pCVar7->m_groundNormal).m_Vector)[1] = fVar8;
	AP_F4((pCVar7->m_groundNormal).m_Vector)[2] = fVar9;
	AP_F4((pCVar7->m_groundNormal).m_Vector)[3] = fVar11;
	bVar3 = this->IsBailing();
	if (bVar3) {
		cVar4 = ground_info.m_ground_found;
	LAB_0025f4d0:
		if (cVar4 == '\x01') {
			if (vu0_cos(vu0_from_bits(0x3fbde44f)) < ABS(AP_F4((this->m_data->m_groundNormal).m_Vector)[1])) {
				cVar4 = ground_info.m_ground_found;
			}
			else if (ground_info.m_floor_object == (PHobject *)nullptr) {
				eVar1 = this->m_fullBodyMode;
				bVar3 = false;
				if ((eVar1 != eOnFootFullBodyMode_BailWaitLandMode) &&
					(eVar1 != eOnFootFullBodyMode_BailFallMode)) {
					bVar3 = eVar1 != eOnFootFullBodyMode_BailWaitTumbleMode;
				}
				if (bVar3) {
					this->SetBailVerticalMode(ground_info.m_relative_velocity, true);
					return;
				}
				cVar4 = ground_info.m_ground_found;
			}
			else {
				cVar4 = ground_info.m_ground_found;
			}
		}
		else {
			cVar4 = ground_info.m_ground_found;
		}
	}
	else {
		bVar3 = this->IsTumbling();
		if (bVar3) {
			cVar4 = ground_info.m_ground_found;
			goto LAB_0025f4d0;
		}
		cVar4 = ground_info.m_ground_found;
	}
	bVar3 = false;
	if (cVar4 != '\0') {
		bVar3 = ground_info.m_floor_position < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] - 0.7f;
	}
	bVar6 = ground_info.m_ground_found;
	bVar5 = this->IsBailing();
	if ((bVar5) && (this->m_data->m_eRoleInLife == eCharacterRole_Player)) {
		this->m_groundFound = bVar6;
	}
	else {
		bVar6 = this->PlayerDontWalkOffEdgeOfWorld(ground_info);
		if (bVar6) {
			return;
		}
		bVar6 = ground_info.m_ground_found;
		this->PlayerFallingCheckGround(ground_info);
		this->m_groundFound = bVar6;
	}
	if (ground_info.m_ground_found == false) {
		if (this->m_flying == false) {
			bVar6 = this->ReallyWantToFall(ground_info);
			if (!bVar6) {
				this->PushPlayerOffLedge();
				return;
			}
			if ((uint)(this->m_fullBodyMode - eOnFootFullBodyMode_HitByCarMode) < 2) {
				this->m_flying = true;
			}
			if ((g_ModeFlagTable[this->m_fullBodyMode] & 8U) == 0) {
				bVar6 = (this->m_character)->IsStandingOnMissionTruck();
				if (bVar6) {
					return;
				}
				if ((this->m_data->m_eRoleInLife != eCharacterRole_Player) ||
					(bVar6 = false, 9 < g_PlayerFallTimer)) {
					bVar6 = true;
				}
				if (bVar6) {
					this->SetVerticalFallMode(bVar3, true);
					return;
				}
				return;
			}
			bVar3 = this->IsTumbling();
			if ((!bVar3) && (bVar3 = this->IsBailing(), !bVar3)) {
				return;
			}
			fVar13 = -3.40282347e+38f;
			this->m_flying = true;
		}
		else {
			bVar3 = this->IsTumbling();
			if (!bVar3) {
				return;
			}
			fVar13 = -3.40282347e+38f;
		}
		this->m_groundHeight = fVar13;
		return;
	}
	this->m_groundHeight = ground_info.m_floor_position;
	if (this->m_flying == false) {
		this->m_data->m_floorObject = ground_info.m_floor_object;
		((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->JumpOnCarCallBack(CAutoPtr_const_ICharacter_int_{(ICharacter *)this->m_character}, ground_info.m_floor_object);
		fVar13 = AP_F4((ground_info.m_floor_velocity).m_Vector)[0];
		fVar8 = AP_F4((ground_info.m_floor_velocity).m_Vector)[1];
		fVar9 = AP_F4((ground_info.m_floor_velocity).m_Vector)[2];
		fVar11 = AP_F4((ground_info.m_floor_velocity).m_Vector)[3];
		if (9.9999994e-11f <= fVar13 * fVar13 + fVar8 * fVar8 + fVar9 * fVar9 + fVar11 * fVar11) {
			pCVar7 = this->m_data;
			fVar15 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1];
			fVar14 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2];
			fVar16 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3];
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] + fVar13 * 0.033333335f * 0.7f;
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar15 + fVar8 * 0.033333335f * 0.7f;
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2] = fVar14 + fVar9 * 0.033333335f * 0.7f;
			AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3] = fVar16 + fVar11 * 0.033333335f * 0.7f;
			bVar3 = this->IsTumbling();
			this->m_data->m_standingOnVehicle = !bVar3;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		if (AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] == ground_info.m_floor_position) {
			pCVar12 = this->m_character;
		}
		else {
			bVar3 = this->OkayToSnapToGround(ground_info);
			if (bVar3) {
				AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = ground_info.m_floor_position;
				pCVar12 = this->m_character;
			}
			else {
				pCVar12 = this->m_character;
			}
		}
		bVar3 = pCVar12->IsDead();
		if (bVar3) {
			if (this->m_data->m_floorObject == (PHobject *)nullptr) {
				if ((this->m_fullBodyMode == eOnFootFullBodyMode_DeadFinnishedMode) ||
					(this->m_fullBodyMode == eOnFootFullBodyMode_HitByCar2Mode)) {
					this->m_data->m_deadLyingOnGround = true;
					fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
				}
				else {
					fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
				}
			}
			else {
				fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
			}
		}
		else {
			fVar13 = AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1];
		}
		if ((1e-05f < fVar13) || (fVar13 < -1e-05f)) {
			bVar3 = this->IsTumbling();
			this->m_data->m_standingOnVehicle = !bVar3;
			((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(AP_F4((ground_info.m_floor_ang_velocity).m_Vector)[1] * 0.033333335f);
			pCVar7 = this->m_data;
			MStack_70 = pCVar7->m_m4Matrix * m4TurnMatrix;
			(pCVar7->m_m4Matrix) = MStack_70;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		if (pCVar7->m_eRoleInLife != eCharacterRole_Player) {
			return;
		}
		if (pCVar7->m_floorObject != (PHobject *)nullptr) {
			return;
		}
		if (0.712f <= AP_F4((pCVar7->m_groundNormal).m_Vector)[1]) {
			return;
		}
		if ((g_ModeFlagTable[this->m_fullBodyMode] & 8U) != 0) {
			return;
		}
		bVar3 = false;
		if (this->m_fullBodyMode != eOnFootFullBodyMode_SlideMode) {
			bVar3 = this->IsBigSlope(ground_info.m_floor_normal);
		}
		if (bVar3 == false) {
			return;
		}
		this->SetSlideMode();
		return;
	}
	pCVar7 = this->m_data;
	fVar13 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1];
	if (ground_info.m_floor_position < AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] + fVar13 * 0.033333335f
		) {
		return;
	}
	if (((fVar13 < -15.0f) && (pCVar7->m_eRoleInLife == eCharacterRole_Player)) &&
		(ground_info.m_water_intercept < ground_info.m_floor_position)) {
		this->m_character->CCharacter::SubtractDamage((-fVar13 - 15.0f) * 0.2f, true);
	}
	bVar3 = this->IsBailing();
	if (bVar3) {
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = ground_info.m_floor_position;
		fVar13 = -3.40282347e+38f;
		fVar8 = AP_F4((ground_info.m_floor_velocity).m_Vector)[0];
		fVar9 = AP_F4((ground_info.m_floor_velocity).m_Vector)[1];
		fVar11 = AP_F4((ground_info.m_floor_velocity).m_Vector)[2];
		fVar15 = AP_F4((ground_info.m_floor_velocity).m_Vector)[3];
		if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar11 * fVar11 + fVar15 * fVar15) {
			this->m_data->m_floorObject = (PHobject *)nullptr;
			this->m_flying = true;
			this->m_groundHeight = fVar13;
			cVar4 = this->m_flying;
			goto LAB_0025f7a8;
		}
		this->m_data->m_floorObject = ground_info.m_floor_object;
		this->m_flying = false;
		pCVar12 = this->m_character;
	}
	else {
		this->m_data->m_floorObject = ground_info.m_floor_object;
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = ground_info.m_floor_position;
		this->IsTumbling();
		this->m_flying = false;
		pCVar12 = this->m_character;
	}
	((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->JumpOnCarCallBack(CAutoPtr_const_ICharacter_int_{(ICharacter *)pCVar12}, ground_info.m_floor_object);
	cVar4 = this->m_flying;
	LAB_0025f7a8:
	if (cVar4 == '\0') {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	return;
}

// 0x25fba0 OnFootStateMachine::PushPlayerOffLedge
void OnFootStateMachine::PushPlayerOffLedge() {
	int phCylinderCollisionWithWorld(PHengine *, MAv3 *, float, float, PHWorlCollisionResult *, ECollisionQuality, EPhysicsObjectTypes, BPStaticOverlaps *, BPStaticOverlaps *);  // TODO: not declared in dpl.h (phCylinderCollisionWithWorld)
	CharacterData *pCVar1;
	float fVar2;
	int iVar3;
	int iVar4;
	int iVar5;
	int iVar6;
	long lVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	bool steep;
	float fStack_c0;
	float fStack_bc;
	float fStack_b8;
	float fStack_b4;
	PHWorlCollisionResult collisions;
	float totalHeight;
	MAv3 pos;

	fVar12 = 0.0f;
	fVar13 = 0.0f;
	fVar14 = 0.0f;
	fVar15 = 0.0f;
	pCVar1 = this->m_data;
	if (pCVar1->m_eRoleInLife == eCharacterRole_Player) {
		fVar2 = 1.0f;
		fVar8 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		fVar9 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
		fVar10 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		fVar11 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
		totalHeight = 0.0f;
		steep = false;
		iVar3 = this->CastMiniRay(totalHeight, steep, 1.0f, 0.0f);
		iVar4 = this->CastMiniRay(totalHeight, steep, -1.0f, 0.0f);
		iVar5 = this->CastMiniRay(totalHeight, steep, 0.0f, fVar2);
		iVar6 = this->CastMiniRay(totalHeight, steep, 0.0f, -1.0f);
		fVar2 = 0.1f;
		if (steep != false) {
			fVar2 = 0.5f;
		}
		if (iVar3 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] - fVar2;
		}
		if (iVar4 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[0] + fVar2;
		}
		if (iVar5 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] - fVar2;
		}
		if (iVar6 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] =
					AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[2] + fVar2;
		}
		iVar6 = iVar3 + iVar4 + iVar5 + iVar6;
		if (iVar6 != 0) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = totalHeight / (float)iVar6;
		}
		pCVar1 = this->m_data;
		fStack_b4 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
		fStack_c0 = fVar12 + AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		fStack_bc = fVar13 + AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
		fStack_b8 = fVar14 + AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		AP_F4(pos.m_Vector)[3] = fVar15 - fVar15;
		AP_F4(pos.m_Vector)[1] = fStack_bc + 1.05f;
		AP_F4(pos.m_Vector)[0] = fStack_c0;
		AP_F4(pos.m_Vector)[2] = fStack_b8;
		lVar7 = phCylinderCollisionWithWorld(g_physics_engine,&pos,1.3f,0.4f,&collisions,eCheapCollision,ePHOTAll,
											(BPStaticOverlaps *)&this->m_character->m_BPStaticOverlaps,
											(BPStaticOverlaps *)nullptr);
		if (lVar7 != 0) {
			pCVar1 = this->m_data;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] = fVar8;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] = fVar9;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] = fVar10;
			AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3] = fVar11;
		}
	}
	return;
}

// 0x25fde0 OnFootStateMachine::CastMiniRay
int OnFootStateMachine::CastMiniRay(float &totalHeight, bool &steep, float xOffset, float zOffset) {
	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	CharacterData *pCVar1;
	int iVar2;
	float fVar3;
	PHLineCollisionParameters params;
	PHLineCollisionResult lineResult;

	pCVar1 = this->m_data;
	AP_F4(params.point.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + xOffset * 0.4f;
	fVar3 = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + 0.14f;
	AP_F4(params.point.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + zOffset * 0.4f;
	AP_F4(params.direction.m_Vector)[0] = 0.0f;
	params.lineCheck = 0x1ff;
	AP_F4(params.direction.m_Vector)[1] = -1.0f;
	params.length = 0.3f;
	params.exclude = (PHobject *)nullptr;
	AP_F4(params.direction.m_Vector)[2] = 0.0f;
	AP_F4(params.point.m_Vector)[1] = fVar3;
	phLineCollision(g_physics_engine,&params,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
									(BPStaticOverlaps *)nullptr,4);
	iVar2 = 0;
	if (lineResult.result == 2) {
		if (AP_F4(lineResult.normal.m_Vector)[1] < 0.712f) {
			steep = true;
		}
		iVar2 = 1;
		totalHeight = totalHeight + (fVar3 - lineResult.intercept);
	}
	return iVar2;
}

// 0x25ff30 OnFootStateMachine::ReallyWantToFall
bool OnFootStateMachine::ReallyWantToFall(struct GroundInfo &ground_info) {
	int phCylinderCollisionWithWorld(PHengine *, MAv3 *, float, float, PHWorlCollisionResult *, ECollisionQuality, EPhysicsObjectTypes, BPStaticOverlaps *, BPStaticOverlaps *);  // TODO: not declared in dpl.h (phCylinderCollisionWithWorld)
	CharacterData *pCVar1;
	bool bVar2;
	long lVar3;
	PHWorlCollisionResult collisions;
	MAv3 pos;

	pCVar1 = this->m_data;
	AP_F4(pos.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + 0.0f;
	AP_F4(pos.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + 0.0f;
	AP_F4(pos.m_Vector)[3] = 0.0f;
	AP_F4(pos.m_Vector)[1] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + 0.0f + 0.14f;
	lVar3 = phCylinderCollisionWithWorld(g_physics_engine,&pos,0.3f,0.4f,&collisions,eCheapCollision,ePHOTAll,
										(BPStaticOverlaps *)&this->m_character->m_BPStaticOverlaps,
										(BPStaticOverlaps *)nullptr);
	bVar2 = this->IsBailing();
	if (!bVar2) {
		bVar2 = this->IsTumbling();
		if (!bVar2) {
			return lVar3 == 0;
		}
	}
	return lVar3 == 0 || collisions.collisionStatic == (static_inst__Instance *)nullptr;
}

// 0x260008 OnFootStateMachine::OkayToSnapToGround
bool OnFootStateMachine::OkayToSnapToGround(struct GroundInfo &ground_info) {
	int phCylinderCollisionWithWorld(PHengine *, MAv3 *, float, float, PHWorlCollisionResult *, ECollisionQuality, EPhysicsObjectTypes, BPStaticOverlaps *, BPStaticOverlaps *);  // TODO: not declared in dpl.h (phCylinderCollisionWithWorld)
	CharacterData *pCVar1;
	bool bVar2;
	long lVar3;
	PHWorlCollisionResult collisions;
	MAv3 pos;

	pCVar1 = this->m_data;
	if (pCVar1->m_eRoleInLife == eCharacterRole_Player) {
		AP_F4(pos.m_Vector)[0] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + 0.0f;
		AP_F4(pos.m_Vector)[2] = AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + 0.0f;
		AP_F4(pos.m_Vector)[1] = ground_info.m_floor_position + 1.05f;
		AP_F4(pos.m_Vector)[3] = 0.0f;
		lVar3 = phCylinderCollisionWithWorld(g_physics_engine,&pos,1.3f,0.4f,&collisions,eCheapCollision,ePHOTAll,
											(BPStaticOverlaps *)&this->m_character->m_BPStaticOverlaps,
											(BPStaticOverlaps *)nullptr);
		bVar2 = lVar3 == 0;
	}
	else {
		bVar2 = true;
	}
	return bVar2;
}

// 0x2600a0 OnFootStateMachine::PlayerFallingCheckGround
void OnFootStateMachine::PlayerFallingCheckGround(struct GroundInfo &ground_info) {
	// locals in the PS2 build (incl. inlined callees):
	// float amount;
	auto *ground_info__p = &ground_info;
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  if ((((this->m_data->m_eRoleInLife == eCharacterRole_Player) && (this->m_flying != false)) && ((ground_info__p->m_ground_found == false || (ground_info__p->m_floor_position < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1])))) && (bVar1 = this->ReallyWantToFall(*(ground_info__p)), !bVar1)) {
    fVar2 = AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1];
    if ((fVar2 < -15.0f) && (ground_info__p->m_water_intercept < ground_info__p->m_floor_position)) {
      ((CCharacter *)(this->m_character))->CCharacter::SubtractDamage((-fVar2 - 15.0f) * 0.2f, true);
    }
    ground_info__p->m_ground_found = true;
    fVar2 = AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1];
    AP_F4((ground_info__p->m_floor_ang_velocity).m_Vector)[0] = fVar3 - fVar3;
    AP_F4((ground_info__p->m_floor_ang_velocity).m_Vector)[1] = fVar4 - fVar4;
    AP_F4((ground_info__p->m_floor_ang_velocity).m_Vector)[2] = fVar5 - fVar5;
    AP_F4((ground_info__p->m_floor_ang_velocity).m_Vector)[3] = fVar6 - fVar6;
    AP_F4((ground_info__p->m_floor_velocity).m_Vector)[0] = fVar3 - fVar3;
    AP_F4((ground_info__p->m_floor_velocity).m_Vector)[1] = fVar4 - fVar4;
    AP_F4((ground_info__p->m_floor_velocity).m_Vector)[2] = fVar5 - fVar5;
    AP_F4((ground_info__p->m_floor_velocity).m_Vector)[3] = fVar6 - fVar6;
    ground_info__p->m_floor_position = fVar2;
    this->m_flying = false;
    AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
  }
  return;
}

// 0x2601c0 OnFootStateMachine::PlayerDontWalkOffEdgeOfWorld
bool OnFootStateMachine::PlayerDontWalkOffEdgeOfWorld(struct GroundInfo &ground_info) {
	// locals in the PS2 build (incl. inlined callees):
	// struct STerrainInformation *terrainInformationPtr;
	// float length;
	// float pos;
	auto *ground_info__p = &ground_info;
  CharacterData *pCVar1;
  bool bVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  STerrainInformation *terrainInformationPtr;
  
  if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
    if (ground_info__p->m_ground_found == false) {
      if (ground_info__p->m_water_intercept != -1.0f) {
        return false;
      }
      ((CTerrainSearch *)(_7hamster_g_aSingletons[0x5b]))->CTerrainSearch::GetTerrainInformation(AP_VEC<MAv4ref>((this->m_data->m_m4Matrix).m_Matrix.col[3]), terrainInformationPtr);
      if (terrainInformationPtr->fWaterHeight != -500.0f) {
        return false;
      }
      pCVar1 = this->m_data;
      fVar3 = AP_F4((pCVar1->m_m4PreviousMatrix).m_Matrix.col[3])[1];
      fVar4 = AP_F4((pCVar1->m_m4PreviousMatrix).m_Matrix.col[3])[2];
      fVar5 = AP_F4((pCVar1->m_m4PreviousMatrix).m_Matrix.col[3])[3];
      AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] = AP_F4((pCVar1->m_m4PreviousMatrix).m_Matrix.col[3])[0];
      AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] = fVar3;
      AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] = fVar4;
      AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3] = fVar5;
      if (this->m_flying == false) {
        return true;
      }
      this->m_flying = false;
      AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
      return true;
    }
    bVar2 = this->IsTumbling();
    fVar3 = 0.3f;
    if (bVar2) {
      fVar3 = 20.0f;
    }
    if (ground_info__p->m_floor_position < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] - fVar3) {
      ground_info__p->m_ground_found = false;
    }
  }
  return false;
}

// 0x2602c8 OnFootStateMachine::IsBigSlope
bool OnFootStateMachine::IsBigSlope(MAv4ref floorNormal) {
	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	CharacterData *pCVar1;
	float fVar2;
	bool bVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;

	fVar4 = AP_F4(floorNormal.m_Vector)[0];
	fVar5 = AP_F4(floorNormal.m_Vector)[2];
	fVar6 = SQRT(fVar4 * fVar4 + 0.0f + fVar5 * fVar5 +
							AP_F4(floorNormal.m_Vector)[3] * AP_F4(floorNormal.m_Vector)[3]);
	bVar3 = false;
	if (1e-05f <= fVar6) {
		fVar6 = 1.0f / fVar6;
		fVar2 = 10.0f;
		lineParams.length = 100.0f;
		pCVar1 = this->m_data;
		AP_F4(lineParams.direction.m_Vector)[0] = 0.0f;
		AP_F4(lineParams.point.m_Vector)[0] =
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0] + fVar4 * fVar6 * 10.0f + 0.0f;
		AP_F4(lineParams.point.m_Vector)[1] =
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1] + fVar6 * 0.0f * 10.0f + 0.0f;
		AP_F4(lineParams.point.m_Vector)[2] =
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2] + fVar5 * fVar6 * 10.0f + 0.0f;
		lineParams.lineCheck = 0x1ff;
		AP_F4(lineParams.point.m_Vector)[3] = 0.0f;
		AP_F4(lineParams.direction.m_Vector)[1] = -1.0f;
		AP_F4(lineParams.direction.m_Vector)[2] = 0.0f;
		lineParams.exclude = (PHobject *)nullptr;
		phLineCollision(g_physics_engine,&lineParams,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
										(BPStaticOverlaps *)nullptr,4);
		if (lineResult.result == 2) {
			if (fVar2 < lineResult.intercept) {
				bVar3 = true;
				if (0.712f <= AP_F4(lineResult.normal.m_Vector)[1]) {
					bVar3 = false;
				}
			}
			else {
				bVar3 = true;
				if (lineResult.water_intercept == -1.0f) {
					bVar3 = false;
				}
			}
		}
		else {
			bVar3 = false;
		}
	}
	return bVar3;
}

// 0x260440 OnFootStateMachine::SetVerticalFallMode
void OnFootStateMachine::SetVerticalFallMode(bool landHigh, bool novelocity) {
	HAnimControl *pHVar2;
	bool bVar3;
	uint32 hash;
	eAnimType eVar5;
	CharacterData *pCVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	pCVar6 = this->m_data;
	fVar11 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1];
	fVar12 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2];
	fVar13 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3];
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] * 30.0f;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = fVar11 * 30.0f;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2] = fVar12 * 30.0f;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3] = fVar13 * 30.0f;
	bVar3 = (this->m_character)->IsDead();
	if (bVar3 == false) {
		if (landHigh) {
			pCVar6 = this->m_data;
			hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
															pCVar6->m_animPositionType,eAnimType_LandHigh,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			pHVar2 = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_40)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar5 = eAnimType_Undef;
			if (bVar3) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar5 = eAnimType_LandHigh;
			}
		}
		else {
			pCVar6 = this->m_data;
			hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
															pCVar6->m_animPositionType,eAnimType_LandLow,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			pHVar2 = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_3c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar5 = eAnimType_Undef;
			if (bVar3) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar5 = eAnimType_LandLow;
			}
		}
		pCVar6->m_fullBodyAnimType = eVar5;
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	((HAnimInstance *)(&pCVar6->m_fullBodyAnim))->HAnimInstance::DisableTimerUpdates();
	this->m_flying = true;
	if (novelocity) {
		pCVar6 = this->m_data;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
	}
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_VerticalFallWaitLandMode;
	return;
}

// 0x2606c8 OnFootStateMachine::VerticalFallWaitLandMode
void OnFootStateMachine::VerticalFallWaitLandMode() {
	eAnimType eVar2;
	void *this_00;
	unsigned __int128 auVar3;
	bool bVar4;
	CharacterData *pCVar5;
	MAv4 MVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;

	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	auVar3 = (unsigned __int128)0x0;
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		g_PlayerFallTimer = 0;
	}
	this->ApplyFrictionAndGravityToVel(1.0f);
	if (this->m_flying == false) {
		((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::EnableTimerUpdates();
		pCVar5 = this->m_data;
		if ((this->m_groundFound == false) || (AP_F4((pCVar5->m_groundNormal).m_Vector)[1] <= 0.8f)) {
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
			pCVar5 = this->m_data;
		}
		else {
			this->SetVelocityFromAnim(true, true);
			pCVar5 = this->m_data;
		}
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[0] = fVar7 - fVar7;
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[1] = fVar8 - fVar8;
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[2] = fVar9 - fVar9;
		AP_F4((pCVar5->m_additionalVelocity).m_Vector)[3] = fVar10 - fVar10;
		bVar4 = (this->m_character)->IsDead();
		if (bVar4) {
			eVar2 = this->m_data->m_fullBodyAnimType;
			if ((uint)(eVar2 + ~eAnimType_GetUp) < 2) {
				this->SetDeadMode();
			}
			else if ((((eVar2 == DeathEndAnims[0]) || (eVar2 == DeathEndAnims[1])) ||
							(eVar2 == DeathEndAnims[2])) ||
							(((eVar2 == DeathEndAnims[3] || (eVar2 == DeathEndAnims[4])) ||
							(eVar2 == DeathEndAnims[5])))) {
				this->SetDeadOverlayMode();
				(this->m_data->m_animState).m_state = eAState_Dead;
				(this->m_data->m_animState).m_condition = eACond_Frozen;
				pCVar5 = this->m_data;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
				AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
				this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
			}
			else {
				this->SetDeadMode();
			}
		}
		else {
			this->m_fullBodyMode = eOnFootFullBodyMode_VerticalFallGetUpMode;
			this_00 = _7hamster_g_aSingletons[0x60];
			MVar6 = (this->m_character)->GetPosition();
			((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Fell(MVar6);
		}
	}
	return;
}

// 0x260890 OnFootStateMachine::VerticalFallGetUpMode
void OnFootStateMachine::VerticalFallGetUpMode() {
	// locals in the PS2 build (incl. inlined callees):
	// float r;
  CharacterData *data;
  bool isFinished;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
    g_PlayerFallTimer = 0;
  }
  isFinished = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (isFinished) {
    data = this->m_data;
    if (data->m_fullBodyAnimType == eAnimType_LandLow) {
      this->SetupForWalk(this->m_dashSpeed);
      if (this->m_data->m_eRoleInLife != eCharacterRole_Player) {
        fVar3 = ((CCharacterManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterManager]))->GetRandomFloat01();
        this->m_walkSpeedMultiplier = ((fVar3 * 0.1f + fVar3 * 0.1f) - 0.1f) + 1.0f;
      }
      this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
      this->m_fullBodyMode = eOnFootFullBodyMode_WalkMode;
      this->m_overlayRequests = eOnFootOverlayRequests_WalkHold;
    }
    else {
      AP_SET4((data->m_animLinearVelocity).m_Vector, fVar3 - fVar3, fVar4 - fVar4, fVar5 - fVar5, fVar6 - fVar6);
      this->SetIdleMode(false);
    }
  }
  return;
}

// 0x260968 OnFootStateMachine::SetSlideMode
void OnFootStateMachine::SetSlideMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	CharacterData *pCVar6;
	float fVar7;
	AnimLib__Id aIStack_40 [4];

	fVar3 = 0.0f;
	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar7 = 0.0f;
	pCVar6 = this->m_data;
	g_AverageSlideVel = 3.0f;
	g_PrevHeight = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[3])[1];
	g_SlideTimer = 0;
	hash_code = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
															pCVar6->m_animPositionType,eAnimType_LandHigh,false);
	bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	id = (pCVar6->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar6->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar2 = eAnimType_Undef;
	if (bVar1) {
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
		eVar2 = eAnimType_LandHigh;
	}
	pCVar6->m_fullBodyAnimType = eVar2;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::DisableTimerUpdates();
	pCVar6 = this->m_data;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] = fVar3 - fVar3;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1] = fVar4 - fVar4;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2] = fVar5 - fVar5;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3] = fVar7 - fVar7;
	pCVar6 = this->m_data;
	fVar3 = AP_F4((pCVar6->m_groundNormal).m_Vector)[1];
	fVar4 = AP_F4((pCVar6->m_groundNormal).m_Vector)[2];
	fVar5 = AP_F4((pCVar6->m_groundNormal).m_Vector)[3];
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] = AP_F4((pCVar6->m_groundNormal).m_Vector)[0];
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = fVar3;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2] = fVar4;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3] = fVar5;
	AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] =
			-AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1];
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_SlideMode;
	return;
}

// 0x260af0 OnFootStateMachine::SlideMode
void OnFootStateMachine::SlideMode() {
	void phLineCollision(PHengine *, PHLineCollisionParameters *, PHLineCollisionResult *, int, float, BPStaticOverlaps *, BPStaticOverlaps *, unsigned int);  // TODO: not declared in dpl.h (phLineCollision)
	IPlayer *pIVar1;
	CAutoPtr_IPlayerDriverBehaviour_int_ CVar2;
	CharacterData *pCVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	PHLineCollisionParameters lineParams;
	PHLineCollisionResult lineResult;

	fVar8 = 1.0f;
	fVar7 = 0.0f;
	fVar4 = 0.0f;
	fVar5 = 0.0f;
	g_SlideTimer = g_SlideTimer + 1;
	g_AverageSlideVel =
			g_AverageSlideVel * 0.5f +
			(g_PrevHeight - AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) * 0.5f;
	if ((g_AverageSlideVel < 0.0f) || (0xf0 < g_SlideTimer)) {
		pIVar1 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
		CVar2 = (pIVar1)->GetDriverBehaviour();
		((CVar2.m_pPointer))->PlayerIsStuck();
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	g_PrevHeight = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1];
	lineParams.length = 40.0f;
	AP_F4(lineParams.point.m_Vector)[0] = fVar5 + AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[0];
	AP_F4(lineParams.point.m_Vector)[2] = fVar7 + AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[2];
	AP_F4(lineParams.direction.m_Vector)[0] = 0.0f;
	AP_F4(lineParams.point.m_Vector)[3] = fVar8 - fVar8;
	fVar5 = 0.0f;
	AP_F4(lineParams.point.m_Vector)[1] = fVar4 + AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1] + 20.0f;
	lineParams.lineCheck = 0x1ff;
	AP_F4(lineParams.direction.m_Vector)[1] = -1.0f;
	AP_F4(lineParams.direction.m_Vector)[2] = 0.0f;
	lineParams.exclude = (PHobject *)nullptr;
	phLineCollision(g_physics_engine,&lineParams,&lineResult,1,0.0f,(BPStaticOverlaps *)nullptr,
									(BPStaticOverlaps *)nullptr,4);
	if (lineResult.result == 2) {
		fVar4 = lineResult.intercept - 20.0f;
		if (lineResult.intercept - 20.0f < -1.0f) {
			fVar4 = fVar5;
		}
		if (1.0f < fVar4) {
			fVar4 = 1.0f;
		}
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] =
				AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] - fVar4;
		pCVar3 = this->m_data;
		fVar5 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0];
		fVar4 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1];
		fVar7 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2];
		fVar6 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3];
		fVar5 = SQRT(fVar5 * fVar5 + fVar4 * fVar4 + fVar7 * fVar7 + fVar6 * fVar6) * 1.02f;
		if (10.0f < fVar5) {
			fVar5 = 10.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[i] = AP_F4(lineResult.normal.m_Vector)[i] * fVar8;
		}
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] = AP_F4(lineResult.normal.m_Vector)[0] * fVar8;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] = AP_F4(lineResult.normal.m_Vector)[1] * fVar8;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] = AP_F4(lineResult.normal.m_Vector)[2] * fVar8;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] = fVar8 - fVar8;
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] =
				-AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1];
		pCVar3 = this->m_data;
		fVar4 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1];
		fVar7 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2];
		fVar8 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3];
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] * fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] = fVar4 * fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] = fVar7 * fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] = fVar8 * fVar5;
	}
	else {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] =
				AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] - 0.32666668f;
	}
	return;
}

// 0x260d60 OnFootStateMachine::SetHitByCarMode
void OnFootStateMachine::SetHitByCarMode(MAv4ref relativeVel, struct MAv4 *relativePos, PHobject *car) {
	bool bVar4;
	uint32 hash_code;
	HAnimControl *id;
	AnimLib__Id aIStack_50 [8];

	switch(this->m_fullBodyMode) {
	case eOnFootFullBodyMode_EnterVehicleMode:
	case eOnFootFullBodyMode_EnterWalkMode:
	case eOnFootFullBodyMode_ExitVehicleMode:
	case eOnFootFullBodyMode_BikeCrashWaitLandMode:
	case eOnFootFullBodyMode_BikeDieMode:
	case eOnFootFullBodyMode_BikeHijackMode:
	case eOnFootFullBodyMode_BikeHijackWaitLandMode:
	case eOnFootFullBodyMode_BailMode:
	case eOnFootFullBodyMode_BailWaitLandMode:
	case eOnFootFullBodyMode_BailWaitTumbleMode:
	case eOnFootFullBodyMode_BailWaitGetUpMode:
		bVar4 = true;
		break;
	default:
		bVar4 = false;
	}
	if (bVar4) {
		bVar4 = this->EnterExitVehicleAbort(AP_VEC<MAv4>(relativeVel.m_Vector), false);
		if (!bVar4) {
			return;
		}
	}
	else {
		this->m_data->m_animDriveType = None;
	}
	const float *t = (const float *)phObjectTransform((PHbaseObj *)car);
	// local = transpose(rotation of t) * (position - t.col3), with w = 0
	CharacterData *data = this->m_data;
	float d[4];
	for (int i = 0; i < 4; i++) {
		d[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] - t[12 + i];
	}
	d[3] = 0.0f;
	float localX = ((t[0] * d[0] + t[1] * d[1]) + t[2] * d[2]) + t[12] * d[3];
	float localZ = ((t[8] * d[0] + t[9] * d[1]) + t[10] * d[2]) + t[14] * d[3];
	float theta = 0.7853982f;
	if ((0.0f <= localX) != (0.0f < localZ)) {
		theta = -0.7853982f;
	}
	float v[4];
	for (int i = 0; i < 4; i++) {
		v[i] = AP_F4(relativeVel.m_Vector)[i];
	}
	v[1] = 0.0f;
	// PS2: vrsqrt Q = 1 / sqrt(dot), vmulq, then * 10
	float q = 1.0f / sqrtf(((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3]);
	for (int i = 0; i < 4; i++) {
		v[i] = (v[i] * q) * 10.0f;
	}
	MAm4 m4TurnMatrix;
	m4TurnMatrix.setYRotation(theta);
	data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(data->m_additionalVelocity.m_Vector)[i] =
			((AP_F4(m4TurnMatrix.m_Matrix.col[0])[i] * v[0] + AP_F4(m4TurnMatrix.m_Matrix.col[1])[i] * v[1]) +
			 AP_F4(m4TurnMatrix.m_Matrix.col[2])[i] * v[2]) + AP_F4(m4TurnMatrix.m_Matrix.col[3])[i] * v[3];
	}
	(this->m_character)->KillMissionAnimations();
	float r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	data = this->m_data;
	eAnimType animType = HitByCarAnims[(int)(r * 1.5f)];
	hash_code = GetBestHashCode(data->m_characterAnimationType,data->m_skinGenericAnimType,
															data->m_animDriveType,data->m_weaponAnimType,
															data->m_animPositionType,animType,false);
	bVar4 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar4) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		data = this->m_data;
	}
	else {
		data = this->m_data;
	}
	id = (data->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	bVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	if (bVar4) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = animType;
	}
	for (int i = 0; i < 4; i++) {
		AP_F4(this->m_data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
	}
	this->SetRotationFromAnim();
	this->m_flying = true;
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_HitByCarMode;
	return;
}

// 0x261100 OnFootStateMachine::HitByCarMode
void OnFootStateMachine::HitByCarMode() {
	HAnimControl *id;
	void *this_00;
	unsigned __int128 auVar2;
	bool bVar3;
	uint32 hash_code;
	eAnimType eVar4;
	MAv4 MVar5;
	CharacterData *pCVar6;
	MAm4 m4TurnMatrix;
	MAm4 MStack_80;
	AnimLib__Id aIStack_40 [4];

	auVar2 = (unsigned __int128)0x0;
	this->ApplyFrictionAndGravityToVel(0.5f);
	bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	this_00 = _7hamster_g_aSingletons[0x60];
	if (bVar3) {
		if (this->m_flying == false) {
			MVar5 = (this->m_character)->GetPosition();
			((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Fell(MVar5);
			pCVar6 = this->m_data;
			hash_code = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
																	pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
																	pCVar6->m_animPositionType,eAnimType_HitByCarEnd,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			id = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar3) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar4 = eAnimType_HitByCarEnd;
			}
			pCVar6->m_fullBodyAnimType = eVar4;
			this->SetVelocityFromAnim(true, true);
			this->m_fullBodyMode = eOnFootFullBodyMode_HitByCar2Mode;
		}
	}
	else {
		((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
		pCVar6 = this->m_data;
		MStack_80 = pCVar6->m_m4Matrix * m4TurnMatrix;
		(pCVar6->m_m4Matrix) = MStack_80;
	}
	return;
}

// 0x2612e0 OnFootStateMachine::HitByCar2Mode
void OnFootStateMachine::HitByCar2Mode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	AnimLib__Id aIStack_40 [4];

	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	this->ApplyFrictionAndGravityToVel(0.5f);
	if ((this->m_flying == false) &&
		(bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished(), bVar1)) {
		pCVar3 = this->m_data;
		if (pCVar3->m_health == 0.0f) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar3 = this->m_data;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar4 - fVar4;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar5 - fVar5;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar6 - fVar6;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar7 - fVar7;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
		}
		else {
			hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																	pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																	pCVar3->m_animPositionType,eAnimType_GetUp,false);
			bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar1) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
			}
			id = (pCVar3->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
				(pCVar3->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar2 = eAnimType_Undef;
			if (bVar1) {
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
				eVar2 = eAnimType_GetUp;
			}
			pCVar3->m_fullBodyAnimType = eVar2;
			pCVar3 = this->m_data;
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] = fVar4 - fVar4;
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] = fVar5 - fVar5;
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] = fVar6 - fVar6;
			AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] = fVar7 - fVar7;
			this->SetVelocityFromAnim(true, true);
			this->SetRotationFromAnim();
			this->m_fullBodyMode = eOnFootFullBodyMode_HitByCarGetUpMode;
		}
	}
	return;
}

// 0x2614a8 OnFootStateMachine::HitByCarGetUpMode
void OnFootStateMachine::HitByCarGetUpMode() {
	CharacterData *pCVar1;
	bool bVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	MAm4 m4TurnMatrix;
	MAm4 MStack_60;

	fVar3 = 0.0f;
	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar1 = this->m_data;
	MStack_60 = pCVar1->m_m4Matrix * m4TurnMatrix;
	(pCVar1->m_m4Matrix) = MStack_60;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar2) {
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar3 - fVar3;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar4 - fVar4;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar5 - fVar5;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar6 - fVar6;
		this->m_data->m_animLinearRotationY = 0.0f;
		(this->m_data->m_animState).m_condition = eACond_Default;
		(this->m_data->m_animState).m_state = eAState_Default;
		((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::PlayCharacterSound(CAutoPtr_const_CCharacter_int_{this->m_character}, 3);
		this->SetIdleMode(false);
		this->SetIdleOverlayMode();
	}
	return;
}

// 0x261588 OnFootStateMachine::IsOnFloor
bool OnFootStateMachine::IsOnFloor() {
  eOnFootFullBodyMode eVar1;
  bool bVar2;
  int iVar3;
  bool bVar4;
  
  switch(this->m_data->m_embarkationState) {
  case EDriverEmbarkationState_AttemptingToGetIn:
    if (this->m_flying == false) {
      eVar1 = this->m_fullBodyMode;
      if ((((((eVar1 == eOnFootFullBodyMode_BailFallMode) || (eVar1 == eOnFootFullBodyMode_BikeCrashWaitLandMode)) || (eVar1 == eOnFootFullBodyMode_BailMode)) || ((eVar1 == eOnFootFullBodyMode_BailWaitLandMode || (eVar1 == eOnFootFullBodyMode_BailWaitTumbleMode)))) || (((eVar1 == eOnFootFullBodyMode_BikeHijackMode || ((eVar1 == eOnFootFullBodyMode_BikeHijackWaitLandMode || (eVar1 == eOnFootFullBodyMode_HitByCarMode)))) || (eVar1 == eOnFootFullBodyMode_HitByCar2Mode)))) || ((eVar1 == eOnFootFullBodyMode_VerticalFallWaitLandMode || (bVar4 = false, eVar1 == eOnFootFullBodyMode_SlideMode)))) {
        bVar4 = true;
      }
      if (!bVar4) {
        iVar3 = this->m_animEnterExitArrayIndex;
LAB_002616c8:
        return iVar3 != -1;
      }
    }
    break;
  case EDriverEmbarkationState_OutOfVehicle:
    bVar4 = false;
    if (this->m_flying == false) {
      eVar1 = this->m_fullBodyMode;
      if (((((eVar1 == eOnFootFullBodyMode_BailFallMode) || (eVar1 == eOnFootFullBodyMode_BikeCrashWaitLandMode)) || (eVar1 == eOnFootFullBodyMode_BailMode)) || (((eVar1 == eOnFootFullBodyMode_BailWaitLandMode || (eVar1 == eOnFootFullBodyMode_BailWaitTumbleMode)) || ((eVar1 == eOnFootFullBodyMode_BikeHijackMode || ((eVar1 == eOnFootFullBodyMode_BikeHijackWaitLandMode || (eVar1 == eOnFootFullBodyMode_HitByCarMode)))))))) || ((eVar1 == eOnFootFullBodyMode_HitByCar2Mode || ((eVar1 == eOnFootFullBodyMode_VerticalFallWaitLandMode || (bVar2 = false, eVar1 == eOnFootFullBodyMode_SlideMode)))))) {
        bVar2 = true;
      }
      if (!bVar2) {
        bVar4 = true;
      }
    }
    return bVar4;
  default:
    return true;
  case EDriverEmbarkationState_GettingIn:
    if (this->m_flying == false) {
      eVar1 = this->m_fullBodyMode;
      if (((((eVar1 == eOnFootFullBodyMode_BailFallMode) || (eVar1 == eOnFootFullBodyMode_BikeCrashWaitLandMode)) || (eVar1 == eOnFootFullBodyMode_BailMode)) || (((eVar1 == eOnFootFullBodyMode_BailWaitLandMode || (eVar1 == eOnFootFullBodyMode_BailWaitTumbleMode)) || ((eVar1 == eOnFootFullBodyMode_BikeHijackMode || ((eVar1 == eOnFootFullBodyMode_BikeHijackWaitLandMode || (eVar1 == eOnFootFullBodyMode_HitByCarMode)))))))) || ((eVar1 == eOnFootFullBodyMode_HitByCar2Mode || ((eVar1 == eOnFootFullBodyMode_VerticalFallWaitLandMode || (bVar4 = false, eVar1 == eOnFootFullBodyMode_SlideMode)))))) {
        bVar4 = true;
      }
      if (!bVar4) {
        iVar3 = this->m_animEnterExitArrayIndex;
        goto LAB_002616c8;
      }
    }
    break;
  case EDriverEmbarkationState_Driving:
  case EDriverEmbarkationState_Passenger:
    break;
  case EDriverEmbarkationState_GettingOut:
  case EDriverEmbarkationState_AttemptingToGetOut:
    if (this->m_flying == false) {
      eVar1 = this->m_fullBodyMode;
      if (((((((eVar1 == eOnFootFullBodyMode_BailFallMode) || (eVar1 == eOnFootFullBodyMode_BikeCrashWaitLandMode)) || (eVar1 == eOnFootFullBodyMode_BailMode)) || ((eVar1 == eOnFootFullBodyMode_BailWaitLandMode || (eVar1 == eOnFootFullBodyMode_BailWaitTumbleMode)))) || ((eVar1 == eOnFootFullBodyMode_BikeHijackMode || ((eVar1 == eOnFootFullBodyMode_BikeHijackWaitLandMode || (eVar1 == eOnFootFullBodyMode_HitByCarMode)))))) || (eVar1 == eOnFootFullBodyMode_HitByCar2Mode)) || ((eVar1 == eOnFootFullBodyMode_VerticalFallWaitLandMode || (bVar4 = false, eVar1 == eOnFootFullBodyMode_SlideMode)))) {
        bVar4 = true;
      }
      if (!bVar4) {
        return this->m_animEnterExitArrayIndex == -1;
      }
    }
  }
  return false;
}

// 0x2617f8 OnFootStateMachine::SetMeleeMode
void OnFootStateMachine::SetMeleeMode() {
	HAnimControl *pHVar1;
	CCharacter *pCVar2;
	void *this_00;
	bool bVar3;
	uint32 hash;
	eAnimType eVar5;
	MAv4 pos;
	float fVar6;
	float fVar7;
	float fVar8;
	CharacterData *pCVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	uint64_t uStack_60;
	CAutoPtr_SubAnimation_int_ CStack_58;
	CAutoPtr_SubAnimation_int_ CStack_54;
	MAv4 flatZ;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	if (g_MeleeAttackedCharacter.m_pPointer != (CCharacter *)nullptr) {
		pCVar9 = this->m_data;
		fVar6 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[0] -
						AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0];
		fVar7 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[2] -
						AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2];
		fVar8 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[3] -
						AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3];
		fVar12 = vu0_rsqrt(1.0f, fVar6 * fVar6 + 0.0f + fVar7 * fVar7 + fVar8 * fVar8);
		AP_F4(flatZ.m_Vector)[0] = fVar6 * fVar12;
		AP_F4(flatZ.m_Vector)[1] = fVar12 * 0.0f;
		AP_F4(flatZ.m_Vector)[2] = fVar7 * fVar12;
		AP_F4(flatZ.m_Vector)[3] = fVar8 * fVar12;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[i] = AP_F4(flatZ.m_Vector)[i];
		}
		pCVar9 = this->m_data;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[0] = 0.0f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[1] = 1.0f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[2] = 0.0f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[3] = 0.0f;
		pCVar9 = this->m_data;
		fVar6 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[0];
		fVar7 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[1];
		fVar8 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[2];
		float CStack_54_f = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[3];
		fVar12 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[0];
		fVar10 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[1];
		fVar11 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[2];
		float uStack_60_x = fVar7 * fVar11 - fVar10 * fVar8;
		float uStack_60_y = fVar8 * fVar12 - fVar11 * fVar6;
		float CStack_58_f = fVar6 * fVar10 - fVar12 * fVar7;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[0] = uStack_60_x;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[1] = uStack_60_y;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[2] = CStack_58_f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[3] = 0.0f;
	}
	pCVar9 = this->m_data;
	if (pCVar9->m_eRoleInLife == eCharacterRole_Player) {
		hash = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
														pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
														pCVar9->m_animPositionType,eAnimType_MeleeAttack,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
		}
		pHVar1 = (pCVar9->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar9->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar3) {
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
			eVar5 = eAnimType_MeleeAttack;
		}
		pCVar9->m_fullBodyAnimType = eVar5;
		if (g_MeleeAttackedCharacter.m_pPointer == (CCharacter *)nullptr) {
			pCVar2 = this->m_character;
		}
		else {
			fVar6 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[1];
			fVar7 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[2];
			fVar8 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[3];
			pCVar9 = this->m_data;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[0];
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[1] = fVar6;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2] = fVar7;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3] = fVar8;
			pCVar9 = this->m_data;
			fVar12 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[1];
			fVar10 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[2];
			fVar11 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[3];
			fVar6 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[1];
			fVar7 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2];
			fVar8 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3];
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[0] * 1.01f;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[1] = fVar6 - fVar12 * 1.01f;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2] = fVar7 - fVar10 * 1.01f;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3] = fVar8 - fVar11 * 1.01f;
			pCVar2 = this->m_character;
		}
		this_00 = _7hamster_g_aSingletons[0x60];
		pos = (pCVar2)->GetPosition();
		((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Melee(pos);
	}
	else {
		hash = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
														pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
														pCVar9->m_animPositionType,eAnimType_PushAway,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
		}
		pHVar1 = (pCVar9->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
			(pCVar9->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar3) {
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
			eVar5 = eAnimType_PushAway;
		}
		pCVar9->m_fullBodyAnimType = eVar5;
	}
	if ((g_MeleeAttackedCharacter.m_pPointer != (CCharacter *)nullptr) &&
		(this->m_character != (CCharacter *)nullptr)) {
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->MeleePedCallback(CAutoPtr_const_ICharacter_int_{this->m_character}, CAutoPtr_const_ICharacter_int_{g_MeleeAttackedCharacter.m_pPointer});
	}
	g_MeleeAttackedCharacter.m_pPointer = (CCharacter *)nullptr;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	this->m_fullBodyMode = eOnFootFullBodyMode_MeleeMode;
	return;
}

// 0x261b50 OnFootStateMachine::NeedToStepCharacter
bool OnFootStateMachine::NeedToStepCharacter() {
	eOnFootFullBodyMode eVar2;
	bool bVar3;
	CAutoPtr_const_IWeapon_int_ CVar4;

	if (this->m_data->m_embarkationState != EDriverEmbarkationState_OutOfVehicle) {
		return true;
	}
	bVar3 = (this->m_character)->IsDead();
	if (((!bVar3) &&
			(CVar4 = (this->m_character)->GetWeapon(), CVar4.m_pPointer == (IWeapon *)nullptr))
		&& (this->m_data->m_floorObject == (PHobject *)nullptr)) {
		eVar2 = this->m_fullBodyMode;
		if (((((eVar2 == eOnFootFullBodyMode_BailFallMode) ||
					(eVar2 == eOnFootFullBodyMode_BikeCrashWaitLandMode)) ||
				((eVar2 == eOnFootFullBodyMode_BailMode ||
					((eVar2 == eOnFootFullBodyMode_BailWaitLandMode ||
					(eVar2 == eOnFootFullBodyMode_BailWaitTumbleMode)))))) ||
				(eVar2 == eOnFootFullBodyMode_BikeHijackMode)) ||
			((((eVar2 == eOnFootFullBodyMode_BikeHijackWaitLandMode ||
					(eVar2 == eOnFootFullBodyMode_HitByCarMode)) ||
				(eVar2 == eOnFootFullBodyMode_HitByCar2Mode)) ||
				((eVar2 == eOnFootFullBodyMode_VerticalFallWaitLandMode ||
				(bVar3 = false, eVar2 == eOnFootFullBodyMode_SlideMode)))))) {
			bVar3 = true;
		}
		if ((!bVar3) && (bVar3 = false, this->m_data->m_stepDidCollisionCount == '\0'))
		goto LAB_00261c54;
	}
	bVar3 = true;
	LAB_00261c54:
	if (bVar3) {
		bVar3 = true;
	}
	else {
		bVar3 = (bool)(((byte)(g_ModeFlagTable[this->m_fullBodyMode] >> 6) ^ 1) & 1);
	}
	return bVar3;
}

// 0x261c98 OnFootStateMachine::StandingOnVehicle
struct CAutoPtr_IVehicle_int_ OnFootStateMachine::StandingOnVehicle() {
	// dpl.h declares phObjectPostCollisionCallBackData as returning int (a pointer on PS2); should return IPostCollisionCallbackHandle *
	PHobject *floorObject = this->m_data->m_floorObject;
	if (floorObject != nullptr) {
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)floorObject);
		if (handle != nullptr) {
			return handle->postCollisionCallbackHandleVehicleAutoPtr();
		}
	}
	IVehicle *vehicle = nullptr;
	if (this->m_character->IsStandingOnMissionTruck()) {
		vehicle = static_cast<IVehicle *>(this->m_data->m_piAttachMatrix.m_pPointer);
	}
	return CAutoPtr_IVehicle_int_{vehicle};
}

// 0x261d30 OnFootStateMachine::CharacterShouldReceiveMelee
bool OnFootStateMachine::CharacterShouldReceiveMelee(struct CCharacter *other) {
	CharacterData *pCVar1;
	float fVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	EDriverEmbarkationState EVar6;
	MAv4 MVar7;

	if ((g_ModeFlagTable[(other->m_data).m_onFootStateMachine.m_fullBodyMode] & 4U) == 0) {
		if ((other->m_data).m_health <= 0.0f) {
			return false;
		}
		EVar6 = (other)->GetEmbarkationState();
		if (EVar6 != EDriverEmbarkationState_OutOfVehicle) {
			return false;
		}
		MVar7 = (other)->GetPosition();
		pCVar1 = this->m_data;
		fVar2 = AP_F4(MVar7.m_Vector)[0] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[0];
		fVar3 = AP_F4(MVar7.m_Vector)[1] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[1];
		fVar4 = AP_F4(MVar7.m_Vector)[2] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[2];
		fVar5 = AP_F4(MVar7.m_Vector)[3] - AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[3])[3];
		if (AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[0] * fVar2 +
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[1] * fVar3 +
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[2] * fVar4 +
				AP_F4((pCVar1->m_m4Matrix).m_Matrix.col[2])[3] * fVar5 < 0.0f) {
			return false;
		}
		if (SQRT(fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5) <= 1.1f) {
			if ((other->m_data).m_eRoleInLife != eCharacterRole_Player) {
				return true;
			}
			if (g_PlayerMeleedTimer < 0x14) {
				return false;
			}
			return true;
		}
	}
	return false;
}

// 0x261e78 OnFootStateMachine::SetReceiveMeleeMode
void OnFootStateMachine::SetReceiveMeleeMode() {
	CCharacter *pCVar1;
	HAnimControl *pHVar2;
	void *this_00;
	bool bVar4;
	uint32 hash;
	eAnimType eVar6;
	MAv4 pos;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	uint64_t uStack_60;
	CAutoPtr_SubAnimation_int_ CStack_58;
	CAutoPtr_SubAnimation_int_ CStack_54;
	MAv4 flatZ;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::StopCharacterSound(CAutoPtr_const_IMovingObject_int_{(decltype(CAutoPtr_const_IMovingObject_int_::m_pPointer))((IMovingObject *)this->m_character)});
	if ((this->m_data->m_requestedHitByMeleeFromCharacter->m_data).m_eRoleInLife ==
			eCharacterRole_Player) {
		this->m_character->CCharacter::SubtractDamage(0.25f, true);
		pCVar7 = this->m_data;
	}
	else {
		this->m_character->CCharacter::SubtractDamage(0.05f, true);
		pCVar7 = this->m_data;
	}
	pCVar1 = pCVar7->m_requestedHitByMeleeFromCharacter;
	fVar8 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[0] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0];
	fVar9 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[2] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2];
	fVar10 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[3] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3];
	fVar13 = fVar17 / SQRT(fVar8 * fVar8 + 0.0f + fVar9 * fVar9 + fVar10 * fVar10);
	AP_F4(flatZ.m_Vector)[0] = fVar8 * fVar13;
	AP_F4(flatZ.m_Vector)[1] = fVar13 * 0.0f;
	AP_F4(flatZ.m_Vector)[2] = fVar9 * fVar13;
	AP_F4(flatZ.m_Vector)[3] = fVar10 * fVar13;
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[i] = AP_F4(flatZ.m_Vector)[i];
	}
	pCVar7 = this->m_data;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[0] = 0.0f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[1] = 1.0f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[2] = 0.0f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[3] = 0.0f;
	pCVar7 = this->m_data;
	fVar8 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[0];
	fVar9 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[1];
	fVar10 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[2];
	float CStack_54_f = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[3];
	fVar13 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[0];
	fVar11 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[1];
	fVar12 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[2];
	float uStack_60_x = fVar9 * fVar12 - fVar11 * fVar10;
	float uStack_60_y = fVar10 * fVar13 - fVar12 * fVar8;
	float CStack_58_f = fVar8 * fVar11 - fVar13 * fVar9;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[0] = uStack_60_x;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[1] = uStack_60_y;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[2] = CStack_58_f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[3] = fVar17 - fVar17;
	pCVar7 = this->m_data;
	if ((pCVar7->m_requestedHitByMeleeFromCharacter->m_data).m_fullBodyAnimType ==
			eAnimType_MeleeAttack) {
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_ReceiveMeleeAttack,false);
		bVar4 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar4) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar4) {
			this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			this->m_data->m_fullBodyAnimType = eAnimType_ReceiveMeleeAttack;
		}
	}
	else {
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_PushedAway,false);
		bVar4 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar4) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
		bVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar6 = eAnimType_Undef;
		if (bVar4) {
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
			eVar6 = eAnimType_PushedAway;
		}
		pCVar7->m_fullBodyAnimType = eVar6;
		pCVar7 = this->m_data;
		pCVar1 = pCVar7->m_requestedHitByMeleeFromCharacter;
		fVar8 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[1];
		fVar9 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[2];
		fVar10 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[3];
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[0];
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2] = fVar9;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3] = fVar10;
		pCVar7 = this->m_data;
		fVar13 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[1];
		fVar11 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[2];
		fVar12 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[3];
		fVar8 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1];
		fVar9 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2];
		fVar10 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3];
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] =
				AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[0] * 1.01f;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8 - fVar13 * 1.01f;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2] = fVar9 - fVar11 * 1.01f;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3] = fVar10 - fVar12 * 1.01f;
		this_00 = _7hamster_g_aSingletons[0x60];
		pos = (this->m_character)->GetPosition();
		((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Kicked(pos);
	}
	this->SetRotationFromAnim();
	this->SetVelocityFromAnim(true, true);
	pCVar7 = this->m_data;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_ReceiveMeleeMode;
	return;
}

// 0x262210 OnFootStateMachine::ReceiveMeleeStayDownMode
void OnFootStateMachine::ReceiveMeleeStayDownMode() {
	HAnimControl *id;
	bool bVar1;
	int hash;
	uint32 hash_code;
	eAnimType eVar3;
	CharacterData *pCVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	AnimLib__Id aIStack_40 [4];

	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	pCVar4 = this->m_data;
	if (pCVar4->m_eRoleInLife == eCharacterRole_Player) {
		g_PlayerMeleedTimer = 0;
		hash = this->m_timer0;
	}
	else {
		hash = this->m_timer0;
	}
	this->m_timer0 = hash + -1;
	if (hash + -1 == 0) {
		if (pCVar4->m_eRoleInLife == eCharacterRole_Player) {
			this->SetIdleMode(false);
		}
		else if (pCVar4->m_health == 0.0f) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[0] = fVar5 - fVar5;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[1] = fVar6 - fVar6;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[2] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[3] = fVar8 - fVar8;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
		}
		else {
			hash_code = GetBestHashCode(pCVar4->m_characterAnimationType,pCVar4->m_skinGenericAnimType,
																	pCVar4->m_animDriveType,pCVar4->m_weaponAnimType,
																	pCVar4->m_animPositionType,eAnimType_GetUpBack,false);
			bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar1) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			id = (pCVar4->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
				(pCVar4->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar3 = eAnimType_Undef;
			if (bVar1) {
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
				eVar3 = eAnimType_GetUpBack;
			}
			pCVar4->m_fullBodyAnimType = eVar3;
			this->m_fullBodyMode = eOnFootFullBodyMode_ReceiveMeleeGetUpMode;
		}
	}
	return;
}

// 0x2623c8 OnFootStateMachine::SetGetOutWayMode
void OnFootStateMachine::SetGetOutWayMode() {
	HAnimControl *pHVar1;
	bool bVar2;
	eAnimType eVar3;
	uint32 hash;
	CharacterData *pCVar5;
	float r;
	AnimLib__Id IStack_40;
	AnimLib__Id IStack_3c;
	AnimLib__Id IStack_38;
	AnimLib__Id IStack_34;

	r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	pCVar5 = this->m_data;
	if (pCVar5->m_requestedGetOutOfTheWayLeft == false) {
		if (r < 0.5f) {
			hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_OutOfTheWayRight,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
			}
			pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_38)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_38), 0, -1.0f);
				(pCVar5->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_38))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar3 = eAnimType_Undef;
			if (bVar2) {
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
				eVar3 = eAnimType_OutOfTheWayRight;
			}
		}
		else {
			hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_OutOfTheWayRight2,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
			}
			pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_34)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_34), 0, -1.0f);
				(pCVar5->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_34))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar3 = eAnimType_Undef;
			if (bVar2) {
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
				eVar3 = eAnimType_OutOfTheWayRight2;
			}
		}
	}
	else if (r < 0.5f) {
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_OutOfTheWayLeft,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar3 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar3 = eAnimType_OutOfTheWayLeft;
		}
	}
	else {
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_OutOfTheWayLeft2,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_3c), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_3c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar3 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar3 = eAnimType_OutOfTheWayLeft2;
		}
	}
	pCVar5->m_fullBodyAnimType = eVar3;
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	this->m_fullBodyMode = eOnFootFullBodyMode_GetOutWayMode;
	return;
}

// 0x2627e0 OnFootStateMachine::GetOutWayMode
void OnFootStateMachine::GetOutWayMode() {
	CharacterData *this_00;
	bool bVar1;
	float r;
	MAm4 m4TurnMatrix;
	MAm4 MStack_60;

	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	this_00 = this->m_data;
	MStack_60 = this_00->m_m4Matrix * m4TurnMatrix;
	(this_00->m_m4Matrix) = MStack_60;
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		this->SetupForWalk(this->m_dashSpeed);
		if (this->m_data->m_eRoleInLife != eCharacterRole_Player) {
			r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
			this->m_walkSpeedMultiplier = ((r * 0.1f + r * 0.1f) - 0.1f) + 1.0f;
		}
		this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
		this->m_fullBodyMode = eOnFootFullBodyMode_WalkMode;
		this->m_overlayRequests = eOnFootOverlayRequests_WalkHold;
	}
	return;
}

// 0x2628d8 OnFootStateMachine::SetArrestedMode
void OnFootStateMachine::SetArrestedMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	AnimLib__Id aIStack_40 [4];

	pCVar3 = this->m_data;
	hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															pCVar3->m_animPositionType,eAnimType_Arrested,false);
	bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	id = (pCVar3->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar3->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar2 = eAnimType_Undef;
	if (bVar1) {
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
		eVar2 = eAnimType_Arrested;
	}
	pCVar3->m_fullBodyAnimType = eVar2;
	this->SetVelocityFromAnim(true, true);
	this->m_data->m_isArrested = true;
	this->m_fullBodyMode = eOnFootFullBodyMode_ArrestedMode;
	return;
}

// 0x262a18 OnFootStateMachine::SetExitMissionTruckMode
void OnFootStateMachine::SetExitMissionTruckMode() {
	IGetMatrix *p;
	CharacterData *pCVar3;
	bool bVar4;
	uint32 uVar5;
	CAutoPtr_IVehicle_int_ piVehicle;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAm4 mat;
	MAv4 pos;

	fVar11 = 1.0f;
	fVar10 = 0.0f;
	fVar9 = 0.0f;
	fVar8 = 0.0f;
	p = (this->m_data->m_piAttachMatrix).m_pPointer;
	piVehicle.m_pPointer = (IVehicle *)(p + -1);
	if (p == (IGetMatrix *)nullptr) {
		piVehicle.m_pPointer = (IVehicle *)nullptr;
	}
	this->m_character->CCharacter::SetEnteringVehicle(piVehicle, this->m_data->m_door);
	this->m_character->CCharacter::SetVehicle(piVehicle);
	(this->m_character)->NotifyObservers(ENotification_StartedAttemptingToGetOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_OutOfVehicle, this->m_data->m_door, EDetails_None);
	this->m_character->CCharacter::ReleaseVehicle(true);
	this->m_character->CCharacter::ReleaseEnteringVehicle(true);
	this->m_data->m_onMissionTruck = false;
	mat = this->m_data->m_piAttachMatrix.m_pPointer->GetMatrix();
	pCVar3 = this->m_data;
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[0] = fVar8 - AP_F4(mat.m_Matrix.col[2])[0];
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[1] = fVar9 - AP_F4(mat.m_Matrix.col[2])[1];
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[2] = fVar10 - AP_F4(mat.m_Matrix.col[2])[2];
	AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[3] = (fVar11 - AP_F4(mat.m_Matrix.col[2])[3]) - fVar11;
	this->ForceMatrixUpright();
	(this->m_data->m_piAttachMatrix).m_pPointer = (IGetMatrix *)nullptr;
	pCVar3 = this->m_data;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar3->m_v4AttachOffset).m_Vector)[3] = fVar11 - fVar11;
	pCVar3 = this->m_data;
	fVar7 = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[3];
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[0] = fVar8 + 0.0f;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[1] = fVar9 + 0.0f;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[2] = fVar10 + 0.0f;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[3] = fVar7;
	pCVar3 = this->m_data;
	fVar7 = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[1];
	fVar6 = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[2];
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[0] = AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[0];
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[1] = fVar7;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[2] = fVar6;
	AP_F4((pCVar3->m_qAttachOffset).m_Quaternion)[3] = fVar11 * 0.0f;
	pCVar3 = this->m_data;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar8 - fVar8;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
	AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
	this->m_data->m_animLinearRotationY = 0.0f;
	if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
		this->m_character->CCharacter::InvalidateWeapon();
		this->m_data->m_weaponAnimType = eWeaponAnimType_None;
		uVar5 = _13CharacterData_s_idPropNone.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar5;
		((CTarget *)((this->m_data->m_p_target).m_pPointer))->CTarget::Invalidate();
		this->SetIdleOverlayMode();
		pCVar3 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4(pos.m_Vector)[i] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[i];
		}
		bVar4 = FindSafeTeleportPosition(pos);
		if (bVar4) {
			pCVar3 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[i] = AP_F4(pos.m_Vector)[i];
			}
			this->SetIdleMode(false);
		}
		pCVar3 = this->m_data;
		AP_F4(pos.m_Vector)[0] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[0];
		AP_F4(pos.m_Vector)[2] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[2];
		AP_F4(pos.m_Vector)[3] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[3];
		AP_F4(pos.m_Vector)[1] = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1] + 3.0f;
		bVar4 = FindSafeTeleportPosition(pos);
		if (bVar4) {
			pCVar3 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[i] = AP_F4(pos.m_Vector)[i];
			}
			this->SetIdleMode(false);
		}
	}
	else {
		this->SetupForWalk(this->m_runSpeed);
		this->m_timer0 = 0xf;
		this->m_fullBodyMode = eOnFootFullBodyMode_ExitMissionTruckWalkMode;
		this->m_desiredCurrentWalkSpeed = this->m_runSpeed;
	}
	return;
}

// 0x262ca0 OnFootStateMachine::ExitMissionTruckMode
void OnFootStateMachine::ExitMissionTruckMode() {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	AnimLib__Id aIStack_40 [4];

	if (this->m_overlayIsBusyTimer == 0) {
		this->m_data->m_animDriveType = Truck;
		this->m_data->m_animPositionType = eCharPositionType_BackLeft;
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_DisEmbark,false);
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		id = (pCVar3->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_DisEmbark;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->SetVelocityFromAnim(true, true);
		this->m_data->m_animDriveType = None;
		this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
		this->m_fullBodyMode = eOnFootFullBodyMode_ExitMissionTruck2Mode;
	}
	return;
}

// 0x262e08 OnFootStateMachine::ExitMissionTruck2Mode
void OnFootStateMachine::ExitMissionTruck2Mode() {
	CharacterData *pCVar1;
	bool bVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fStack_20;
	float fStack_1c;
	float fStack_18;
	float fStack_14;

	fVar9 = 1.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	fVar6 = 0.0f;
	pCVar1 = this->m_data;
		fStack_20 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0];
	fStack_1c = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1];
	fStack_18 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2];
	fStack_14 = AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3];
	pCVar1->m_piAttachMatrix.m_pPointer->GetMatrix();
	pCVar1 = this->m_data;
	fVar3 = AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[1];
	fVar4 = AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[2];
	fVar5 = AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[3];
	AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[0] =
			AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[0] + fStack_20 * fStack_20;
	AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[1] = fVar3 + fStack_1c * fStack_1c;
	AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[2] = fVar4 + fStack_18 * fStack_18;
	AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[3] = fVar5 + fStack_14 * fStack_14;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar2) {
		(this->m_data->m_piAttachMatrix).m_pPointer = (IGetMatrix *)nullptr;
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[0] = fVar6 - fVar6;
		AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[1] = fVar7 - fVar7;
		AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[2] = fVar8 - fVar8;
		AP_F4((pCVar1->m_v4AttachOffset).m_Vector)[3] = fVar9 - fVar9;
		pCVar1 = this->m_data;
		fVar3 = AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[3];
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[0] = fVar6 + 0.0f;
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[1] = fVar7 + 0.0f;
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[2] = fVar8 + 0.0f;
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[3] = fVar3;
		pCVar1 = this->m_data;
		fVar3 = AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[1];
		fVar4 = AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[2];
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[0] = AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[0];
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[1] = fVar3;
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[2] = fVar4;
		AP_F4((pCVar1->m_qAttachOffset).m_Quaternion)[3] = fVar9 * 0.0f;
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar6 - fVar6;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar7 - fVar7;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar8 - fVar8;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar9 - fVar9;
		this->m_data->m_animLinearRotationY = 0.0f;
		this->ForceMatrixUpright();
		this->SetIdleMode(false);
	}
	return;
}

// 0x262f60 OnFootStateMachine::SetDryOffMode
void OnFootStateMachine::SetDryOffMode() {
	HAnimControl *id;
	bool bVar2;
	uint32 hash_code;
	eAnimType eVar3;
	MAv4 MVar4;
	CharacterData *pCVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	uint8_t auStack_d0 [16];
	MAm4 mat;
	AnimLib__Id aIStack_40 [4];

	fVar9 = 1.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	fVar6 = 0.0f;
	pCVar5 = this->m_data;
	hash_code = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_DryOff,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	id = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar3 = eAnimType_Undef;
	if (bVar2) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar3 = eAnimType_DryOff;
	}
	pCVar5->m_fullBodyAnimType = eVar3;
	this->SetIdleOverlayMode();
	((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::PlayCharacterSound(CAutoPtr_const_CCharacter_int_{this->m_character}, 6);
	this->m_fullBodyMode = eOnFootFullBodyMode_DryOffMode;
	AP_F4(mat.m_Matrix.col[3])[0] = fVar6 * fVar6;
	AP_F4(mat.m_Matrix.col[3])[1] = fVar7 * fVar7;
	AP_F4(mat.m_Matrix.col[3])[2] = fVar8 * fVar8;
	AP_F4(mat.m_Matrix.col[3])[3] = fVar9 * fVar9;
	AP_F4(mat.m_Matrix.col[0])[0] = fVar9;
	AP_F4(mat.m_Matrix.col[0])[1] = fVar6;
	AP_F4(mat.m_Matrix.col[0])[2] = fVar7;
	AP_F4(mat.m_Matrix.col[0])[3] = fVar8;
	AP_F4(mat.m_Matrix.col[1])[0] = fVar8;
	AP_F4(mat.m_Matrix.col[1])[1] = fVar9;
	AP_F4(mat.m_Matrix.col[1])[2] = fVar6;
	AP_F4(mat.m_Matrix.col[1])[3] = fVar7;
	AP_F4(mat.m_Matrix.col[2])[0] = fVar7;
	AP_F4(mat.m_Matrix.col[2])[1] = fVar8;
	AP_F4(mat.m_Matrix.col[2])[2] = fVar9;
	AP_F4(mat.m_Matrix.col[2])[3] = fVar6;
	MVar4 = (this->m_character)->GetPosition();
	AP_F4(mat.m_Matrix.col[3])[0] = AP_F4(MVar4.m_Vector)[0];
	AP_F4(mat.m_Matrix.col[3])[2] = AP_F4(MVar4.m_Vector)[2];
	AP_F4(mat.m_Matrix.col[3])[3] = AP_F4(MVar4.m_Vector)[3];
	AP_F4(mat.m_Matrix.col[3])[1] = AP_F4(MVar4.m_Vector)[1] + 1.0f;
	((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->AddOneShotParticleEffect((Type)0x168d0a9f, mat);
	return;
}

// 0x263120 OnFootStateMachine::CheckForOverlayDrawReloadHolster
bool OnFootStateMachine::CheckForOverlayDrawReloadHolster(eOnFootOverlayMode returnMode, bool longReloadBlendOut) {
	IWeapon *pIVar1;
	eOnFootFullBodyMode eVar3;
	CCharacter *pCVar4;
	bool bVar5;
	WeaponData *pWVar6;
	CharacterData *pCVar7;
	EWeapons EVar8;
	eAnimType eVar9;
	int iVar10;
	float duration;

	if ((g_ModeFlagTable[this->m_fullBodyMode] & 2U) != 0) {
		return false;
	}
	if ((this->m_data->m_requestedDrawWeapon).m_pPointer == (IWeapon *)nullptr) {
		pCVar7 = this->m_data;
	}
	else {
		if (this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
			this->m_character->CCharacter::InvalidateWeapon();
			pIVar1 = (this->m_data->m_requestedDrawWeapon).m_pPointer;
			(this->m_copyOfRequestedDrawWeapon).m_pPointer = pIVar1;
			pWVar6 = (pIVar1)->GetWeaponData()
			;
			this->m_data->m_weaponAnimType = pWVar6->m_eWeaponAnimType;
			if (this->m_data->m_weaponAnimType == eWeaponAnimType_None) {
				Pint("ERROR CheckForOverlayDrawReloadHolster weapon type none");
				pIVar1 = (this->m_copyOfRequestedDrawWeapon).m_pPointer;
			}
			else {
				pIVar1 = (this->m_copyOfRequestedDrawWeapon).m_pPointer;
			}
			EVar8 = (pIVar1)->GetWeaponType();
			if (EVar8 == eWeapon00_MiniGun) {
				eVar9 = eAnimType_DrawMinigun;
			}
			else {
				eVar9 = eAnimType_DrawGun;
			}
			goto LAB_002633e0;
		}
		pCVar7 = this->m_data;
	}
	if (pCVar7->m_requestedReloadWeapon == false) {
		pCVar7 = this->m_data;
	}
	else {
		bVar5 = this->m_character->CCharacter::ValidWeapon();
		if (bVar5) {
			bVar5 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::CanReload();
			if (bVar5) {
				if (this->m_data->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
					EVar8 = (this->m_character)->GetWeaponType();
					if ((EVar8 == eWeapon70_Shotgun) ||
						(EVar8 = (this->m_character)->GetWeaponType(), EVar8 == eWeapon00_Bullpup))
					{
						this->SetReloadShotGunOverlayMode(returnMode);
						return true;
					}
					eVar3 = this->m_fullBodyMode;
					iVar10 = 0;
					if (eVar3 == eOnFootFullBodyMode_CrouchMode) {
						iVar10 = 1;
					}
					else if (eVar3 == eOnFootFullBodyMode_CrouchStandMode) {
						iVar10 = 2;
					}
					else if (((eVar3 == eOnFootFullBodyMode_CrouchBreathingMode) ||
									(eVar3 == eOnFootFullBodyMode_CrouchWalkMode)) ||
									(eVar3 == eOnFootFullBodyMode_CrouchTurnMode)) {
						iVar10 = 3;
					}
					if (iVar10 == 0) {
						EVar8 = (this->m_character)->GetWeaponType();
						eVar9 = ReloadAnimArray[EVar8];
					}
					else {
						eVar9 = eAnimType_CrouchReload;
					}
					duration = this->PlayOverlayAnim(eVar9, true, true);
					iVar10 = (int)(duration * 30.0f);
					this->m_overlayIsBusyTimer = iVar10;
					if (longReloadBlendOut) {
						iVar10 = iVar10 + 3;
					}
					else {
						iVar10 = iVar10 + -3;
					}
					this->m_overlayIsBusyTimer = iVar10;
					((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::Reload();
					this->m_isReloadingTimer = this->m_overlayIsBusyTimer;
					return true;
				}
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
		}
		else {
			pCVar7 = this->m_data;
		}
	}
	if (pCVar7->m_requestedHolsterWeapon == false) {
		if (pCVar7->m_allowShooting != false) {
			return false;
		}
		bVar5 = this->m_character->CCharacter::ValidWeapon();
		if (!bVar5) {
			return false;
		}
		pCVar4 = this->m_character;
	}
	else {
		pCVar4 = this->m_character;
	}
	EVar8 = (pCVar4)->GetWeaponType();
	if (EVar8 == eWeapon00_MiniGun) {
		eVar9 = eAnimType_HolsterMinigun;
	}
	else {
		eVar9 = eAnimType_HolsterGun;
	}
	LAB_002633e0:
	duration = this->PlayOverlayAnim(eVar9, true, true);
	this->m_overlayIsBusyTimer = (int)(duration * 30.0f);
	return true;
}

// 0x263430 OnFootStateMachine::CrouchHoldOverlayMode
void OnFootStateMachine::CrouchHoldOverlayMode() {
  eOnFootOverlayRequests eVar1;
  CharacterData *pCVar2;
  bool bVar3;
  int iVar4;
  MAreal newAlpha;
  
  iVar4 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar4;
  if (iVar4 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if ((this->m_overlayIsBusyTimer < 1) && (bVar3 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_CrouchHoldMode, true), !bVar3) ) {
    eVar1 = this->m_overlayRequests;
    if (eVar1 == eOnFootOverlayRequests_Idle) {
      bVar3 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
      if (bVar3) {
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
        this->m_data->m_overlayAnimType = eAnimType_None;
        this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      }
      else {
        this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      }
    }
    else if (eVar1 == eOnFootOverlayRequests_WalkHold) {
      this->SetWalkHoldOverlayMode();
    }
    else if (eVar1 == eOnFootOverlayRequests_Aim) {
      if (this->m_fullBodyMode == eOnFootFullBodyMode_CrouchBreathingMode) {
        this->SetCrouchAimOverlayMode();
      }
      else {
        this->SetCrouchWalkAimOverlayMode();
      }
    }
    else {
      bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
      if ((bVar3) && (this->m_data->m_overlayAnimType != eAnimType_CrouchHoldGun)) {
        this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
        pCVar2 = this->m_data;
        newAlpha = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
        ((HAnimInstance *)(&pCVar2->m_overlayAnim))->HAnimInstance::SetClipTime(newAlpha);
      }
    }
  }
  return;
}

// 0x263598 OnFootStateMachine::CrouchAimOverlayMode
void OnFootStateMachine::CrouchAimOverlayMode() {
  bool bVar1;
  int iVar2;
  CharacterData *pCVar3;
  MAreal MVar4;
  
  iVar2 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar2;
  if (iVar2 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if ((this->m_overlayIsBusyTimer < 1) && (bVar1 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_CrouchAimMode, false), !bVar1) ) {
    if (this->m_overlayRequests == eOnFootOverlayRequests_Idle) {
      bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
      if (bVar1) {
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
        this->m_data->m_overlayAnimType = eAnimType_None;
        this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      }
      else {
        this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      }
    }
    else {
      iVar2 = this->m_overlayTimer + -1;
      this->m_overlayTimer = iVar2;
      if ((iVar2 == 0) || (bVar1 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon(), !bVar1)) {
        bVar1 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
        if (bVar1) {
          this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
          pCVar3 = this->m_data;
          MVar4 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
          ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(MVar4);
        }
        this->m_overlayMode = eOnFootOverlayMode_CrouchHoldMode;
      }
      else if (this->m_overlayRequests == eOnFootOverlayRequests_StationaryVerticalAim) {
        this->SetStationaryVerticalAimOverlayMode();
      }
      else if (this->m_fullBodyMode == eOnFootFullBodyMode_CrouchBreathingMode) {
        if (this->m_overlayRequests == eOnFootOverlayRequests_CockShotgunAfterShoot) {
          this->SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode_CrouchAimMode);
        }
        else {
          if (this->m_data->m_overlayAnimType != eAnimType_CrouchBreathingOverlay) {
            this->PlayOverlayAnim(eAnimType_CrouchBreathingOverlay, false, true);
            pCVar3 = this->m_data;
            MVar4 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
            ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(MVar4);
          }
          if (this->m_overlayRequests == eOnFootOverlayRequests_Aim) {
            this->m_overlayTimer = 0x3c;
            pCVar3 = this->m_data;
          }
          else {
            pCVar3 = this->m_data;
          }
          MVar4 = ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::GetClipBlend(0);
          if (MVar4 == 1.0f) {
            if (this->m_rememberToShoot != false) {
              this->m_rememberToShoot = false;
              this->m_data->m_requestedShootWeapon = true;
              this->m_data->m_requestedCheckTarget = this->m_rememberCheckTarget;
            }
            this->CheckShootWeapon();
          }
        }
      }
      else {
        this->m_overlayTimer = -this->m_overlayTimer;
        this->SetCrouchWalkAimOverlayMode();
      }
    }
  }
  return;
}

// 0x2637e0 OnFootStateMachine::CrouchWalkAimOverlayMode
void OnFootStateMachine::CrouchWalkAimOverlayMode() {
  bool bVar1;
  int iVar2;
  CharacterData *pCVar3;
  MAreal MVar4;
  
  iVar2 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar2;
  if (iVar2 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if ((this->m_overlayIsBusyTimer < 1) && (bVar1 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_CrouchWalkAimMode, true), !bVar1)) {
    if (this->m_overlayRequests == eOnFootOverlayRequests_Idle) {
      bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
      if (bVar1) {
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
        this->m_data->m_overlayAnimType = eAnimType_None;
        this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      }
      else {
        this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      }
    }
    else if (this->m_overlayRequests == eOnFootOverlayRequests_StrafeVerticalAim) {
      this->SetStrafeVerticalAimOverlayMode();
    }
    else {
      iVar2 = this->m_overlayTimer + -1;
      this->m_overlayTimer = iVar2;
      if ((iVar2 == 0) || (bVar1 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon(), !bVar1)) {
        bVar1 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
        if (bVar1) {
          this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
          pCVar3 = this->m_data;
          MVar4 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
          ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(MVar4);
        }
        this->m_overlayMode = eOnFootOverlayMode_CrouchHoldMode;
      }
      else if (this->m_overlayRequests == eOnFootOverlayRequests_WalkHold) {
        this->SetWalkHoldOverlayMode();
      }
      else if (this->m_fullBodyMode == eOnFootFullBodyMode_CrouchBreathingMode) {
        this->m_overlayTimer = -this->m_overlayTimer;
        this->PlayOverlayAnim(eAnimType_CrouchBreathingOverlay, false, true);
        pCVar3 = this->m_data;
        MVar4 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
        ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(MVar4);
        if (this->m_overlayTimer < 0) {
          iVar2 = -this->m_overlayTimer;
        }
        else {
          iVar2 = 0x3c;
        }
        this->m_overlayTimer = iVar2;
        this->m_rememberToShoot = this->m_data->m_requestedShootWeapon;
        bVar1 = this->m_data->m_requestedCheckTarget;
        this->m_overlayMode = eOnFootOverlayMode_CrouchAimMode;
        this->m_rememberCheckTarget = bVar1;
      }
      else if (this->m_overlayRequests == eOnFootOverlayRequests_CockShotgunAfterShoot) {
        this->SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode_CrouchWalkAimMode);
      }
      else {
        if (this->m_data->m_overlayAnimType != eAnimType_CrouchWalkOverlay) {
          this->PlayOverlayAnim(eAnimType_CrouchWalkOverlay, false, true);
          pCVar3 = this->m_data;
          MVar4 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
          ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(MVar4);
        }
        if (this->m_overlayRequests == eOnFootOverlayRequests_Aim) {
          this->m_overlayTimer = 0x3c;
          pCVar3 = this->m_data;
        }
        else {
          pCVar3 = this->m_data;
        }
        MVar4 = ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::GetClipBlend(0);
        if (MVar4 == 1.0f) {
          if (this->m_rememberToShoot != false) {
            this->m_rememberToShoot = false;
            this->m_data->m_requestedShootWeapon = true;
            this->m_data->m_requestedCheckTarget = this->m_rememberCheckTarget;
          }
          this->CheckShootWeapon();
        }
      }
    }
  }
  return;
}

// 0x263a98 OnFootStateMachine::WalkHoldOverlayMode
void OnFootStateMachine::WalkHoldOverlayMode() {
	// locals in the PS2 build (incl. inlined callees):
	// bool playingScaredAnim;
	// bool killScaredAnim;
	// int i;
	// float r;
  eOnFootOverlayRequests eVar1;
  CharacterData *pCVar2;
  eAnimType eVar3;
  bool bVar5;
  bool bVar6;
  bool bVar7;
  int i;
  EWeapons EVar9;
  eAnimType *peVar10;
  MAreal newAlpha;
  float r;
  
  i = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = i;
  if (i < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if (0 < this->m_overlayIsBusyTimer) {
    return;
  }
  bVar6 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_WalkHoldMode, true);
  if (bVar6) {
    return;
  }
  eVar1 = this->m_overlayRequests;
  if (eVar1 == eOnFootOverlayRequests_Idle) {
    this->KillScaredAnims();
    bVar6 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (!bVar6) {
      this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      return;
    }
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
    this->m_data->m_overlayAnimType = eAnimType_None;
  }
  else {
    if (eVar1 == eOnFootOverlayRequests_Aim) {
      this->KillScaredAnims();
      this->SetWalkAimOverlayMode();
      return;
    }
    if (eVar1 != eOnFootOverlayRequests_CrouchHold) {
      if (eVar1 == eOnFootOverlayRequests_StationaryVerticalAim) {
        this->KillScaredAnims();
        this->SetStationaryVerticalAimOverlayMode();
        return;
      }
      if (eVar1 == eOnFootOverlayRequests_StrafeVerticalAim) {
        this->KillScaredAnims();
        this->SetStrafeVerticalAimOverlayMode();
        return;
      }
      bVar7 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
      bVar6 = false;
      if (bVar7) {
        eVar3 = this->m_data->m_overlayAnimType;
        bVar6 = eVar3 != eAnimType_HoldGun && eVar3 != eAnimType_HoldMinigun;
      }
      if (bVar6) {
        EVar9 = (this->m_character)->GetWeaponType();
        if (EVar9 == eWeapon00_MiniGun) {
          this->PlayOverlayAnim(eAnimType_HoldMinigun, false, true);
        }
        else {
          this->PlayOverlayAnim(eAnimType_HoldGun, false, true);
        }
      }
      pCVar2 = this->m_data;
      bVar6 = false;
      if (pCVar2->m_overlayAnimType != ScaredAnims[0]) {
        i = 1;
        do {
          if (2 < i) goto LAB_00263ce0;
          peVar10 = ScaredAnims + i;
          i = i + 1;
        } while (pCVar2->m_overlayAnimType != *peVar10);
      }
      bVar6 = true;
LAB_00263ce0:
      bVar7 = true;
      if (pCVar2->m_requestedScared != false) {
        bVar5 = false;
        if (((this->m_fullBodyMode == eOnFootFullBodyMode_WalkMode) && (bVar5 = false, 0.5f < this->m_blends[2])) && (bVar5 = false, pCVar2->m_overlayAnimType != eAnimType_HoldGun)) {
          bVar5 = pCVar2->m_overlayAnimType != eAnimType_HoldMinigun;
        }
        if ((bVar5) && (bVar7 = false, !bVar6)) {
          r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
          this->PlayOverlayAnim(ScaredAnims[(int)(r * 2.5f)], false, true);
          bVar7 = false;
        }
      }
      if (!bVar6) {
        return;
      }
      if (bVar7) {
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
        this->m_data->m_overlayAnimType = eAnimType_None;
        return;
      }
      return;
    }
    this->KillScaredAnims();
    bVar6 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar6) {
      this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
      pCVar2 = this->m_data;
      newAlpha = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
      ((HAnimInstance *)(&pCVar2->m_overlayAnim))->HAnimInstance::SetClipTime(newAlpha);
    }
  }
  this->m_overlayMode = (eOnFootOverlayMode)(eVar1);
  return;
}

// 0x263de0 OnFootStateMachine::WalkAimOverlayMode
void OnFootStateMachine::WalkAimOverlayMode() {
  eOnFootOverlayRequests eVar1;
  bool bVar3;
  int iVar4;
  EWeapons EVar5;
  CharacterData *pCVar6;
  MAreal MVar7;
  
  iVar4 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar4;
  if (iVar4 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if (0 < this->m_overlayIsBusyTimer) {
    return;
  }
  bVar3 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_WalkAimMode, false);
  if (bVar3) {
    return;
  }
  eVar1 = this->m_overlayRequests;
  if (eVar1 == eOnFootOverlayRequests_Idle) {
    bVar3 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar3) {
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
      this->m_data->m_overlayAnimType = eAnimType_None;
      this->m_overlayMode = eOnFootOverlayMode_IdleMode;
      return;
    }
    this->m_overlayMode = eOnFootOverlayMode_IdleMode;
    return;
  }
  if (eVar1 == eOnFootOverlayRequests_CrouchHold) {
    bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (bVar3) {
      this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
      pCVar6 = this->m_data;
      MVar7 = ((HAnimInstance *)(&pCVar6->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
      ((HAnimInstance *)(&pCVar6->m_overlayAnim))->HAnimInstance::SetClipTime(MVar7);
    }
    this->m_overlayMode = eOnFootOverlayMode_CrouchHoldMode;
    return;
  }
  if (eVar1 == eOnFootOverlayRequests_StationaryVerticalAim) {
    this->SetStationaryVerticalAimOverlayMode();
    return;
  }
  bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
  if (bVar3) {
    if (this->m_overlayRequests == eOnFootOverlayRequests_StrafeVerticalAim) {
      this->SetStrafeVerticalAimOverlayMode();
      return;
    }
    if (this->m_overlayRequests == eOnFootOverlayRequests_CockShotgunAfterShoot) {
      this->SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode_WalkAimMode);
      return;
    }
    iVar4 = this->m_overlayTimer + -1;
    this->m_overlayTimer = iVar4;
    if (0 < iVar4) {
      if (this->m_data->m_overlayAnimType == eAnimType_WalkOverlay) {
        pCVar6 = this->m_data;
      }
      else {
        this->PlayWalkAimAnims();
        pCVar6 = this->m_data;
      }
      ((HAnimInstance *)(&pCVar6->m_overlayAnim))->HAnimInstance::SetNormalisedClipBlends(this->m_blends, 4, true, false);
      if (this->m_overlayRequests == eOnFootOverlayRequests_Aim) {
        this->m_overlayTimer = 0x3c;
        pCVar6 = this->m_data;
      }
      else {
        pCVar6 = this->m_data;
      }
      MVar7 = ((HAnimInstance *)(&pCVar6->m_overlayAnim))->HAnimInstance::GetClipBlend(0);
      if (MVar7 != 1.0f) {
        return;
      }
      if (this->m_rememberToShoot != false) {
        this->m_rememberToShoot = false;
        this->m_data->m_requestedShootWeapon = true;
        this->m_data->m_requestedCheckTarget = this->m_rememberCheckTarget;
      }
      this->CheckShootWeapon();
      return;
    }
    bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (!bVar3) goto LAB_00263ff4;
    EVar5 = (this->m_character)->GetWeaponType();
  }
  else {
    bVar3 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
    if (!bVar3) goto LAB_00263ff4;
    EVar5 = (this->m_character)->GetWeaponType();
  }
  if (EVar5 == eWeapon00_MiniGun) {
    this->PlayOverlayAnim(eAnimType_HoldMinigun, false, true);
  }
  else {
    this->PlayOverlayAnim(eAnimType_HoldGun, false, true);
  }
LAB_00263ff4:
  this->m_overlayMode = eOnFootOverlayMode_WalkHoldMode;
  return;
}

// 0x2640c0 OnFootStateMachine::PlayWalkAimAnims
void OnFootStateMachine::PlayWalkAimAnims() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 runOverlayHash;
	// uint32 dashOverlayHash;
	// uint32 crouchOverlayHash;
	// struct HAnimClip runOverlayClip;
	// struct HAnimClip dashOverlayClip;
	// struct HAnimClip crouchOverlayClip;
  CharacterData *pCVar1;
  void *pvVar2;
  uint32 hash_code;
  uint32 hash_code_00;
  uint32 hash_code_01;
  HAnimClip clip;
  HAnimClip clip_00;
  MAreal newAlpha;
  HAnimClip runOverlayClip;
  HAnimClip runOverlayClip__s4;
  HAnimClip runOverlayClip__s8;
  AnimLib__Id IStack_64;
  AnimLib__Id IStack_60;
  AnimLib__Id IStack_5c;
  HAnimClip HStack_58;
  HAnimClip HStack_54;
  HAnimClip aHStack_50 [4];
  
  pCVar1 = this->m_data;
  hash_code = GetBestHashCode(pCVar1->m_characterAnimationType,pCVar1->m_skinGenericAnimType, pCVar1->m_animDriveType,pCVar1->m_weaponAnimType, eCharPositionType_GenericPosition,eAnimType_RunOverlay,true);
  pCVar1 = this->m_data;
  hash_code_00 = GetBestHashCode(pCVar1->m_characterAnimationType,pCVar1->m_skinGenericAnimType, pCVar1->m_animDriveType,pCVar1->m_weaponAnimType, eCharPositionType_GenericPosition,eAnimType_DashOverlay,true);
  pCVar1 = this->m_data;
  hash_code_01 = GetBestHashCode(pCVar1->m_characterAnimationType,pCVar1->m_skinGenericAnimType, pCVar1->m_animDriveType,pCVar1->m_weaponAnimType, eCharPositionType_GenericPosition,eAnimType_CrouchHoldGun,true);
  pvVar2 = _7hamster_g_aSingletons[0x1a];
  new ((void *)(&IStack_64)) AnimLib__Id(hash_code);
  runOverlayClip = ((HAnimSystem *)(pvVar2))->HAnimSystem::GetClip(IStack_64);
  ((AnimLib__Id *)(&IStack_64))->~AnimLib__Id();
  pvVar2 = _7hamster_g_aSingletons[0x1a];
  new ((void *)(&IStack_60)) AnimLib__Id(hash_code_00);
  clip = ((HAnimSystem *)(pvVar2))->HAnimSystem::GetClip(IStack_60);
  ((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
  pvVar2 = _7hamster_g_aSingletons[0x1a];
  new ((void *)(&IStack_5c)) AnimLib__Id(hash_code_01);
  clip_00 = ((HAnimSystem *)(pvVar2))->HAnimSystem::GetClip(IStack_5c);
  ((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
  this->PlayOverlayAnim(eAnimType_WalkOverlay, false, true);
  HStack_58.m_piClipIndex = runOverlayClip.m_piClipIndex;
  ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::AddClip(runOverlayClip);
  ((HAnimClip *)(&HStack_58))->~HAnimClip();
  HStack_54 = clip;
  ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::AddClip(clip);
  ((HAnimClip *)(&HStack_54))->~HAnimClip();
  aHStack_50[0] = clip_00;
  ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::AddClip(clip_00);
  ((HAnimClip *)(aHStack_50))->~HAnimClip();
  pCVar1 = this->m_data;
  newAlpha = ((HAnimInstance *)(&pCVar1->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
  ((HAnimInstance *)(&pCVar1->m_overlayAnim))->HAnimInstance::SetClipTime(newAlpha);
  ((HAnimClip *)(&runOverlayClip__s8))->~HAnimClip();
  ((HAnimClip *)(&runOverlayClip__s4))->~HAnimClip();
  ((HAnimClip *)(&runOverlayClip))->~HAnimClip();
  return;
}

// 0x2642e8 OnFootStateMachine::StationaryVerticalAimOverlayMode
void OnFootStateMachine::StationaryVerticalAimOverlayMode() {
  eOnFootOverlayRequests eVar1;
  CharacterData *pCVar3;
  bool bVar4;
  int iVar5;
  EWeapons EVar6;
  MAreal newAlpha;
  
  iVar5 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar5;
  if (iVar5 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if (this->m_overlayIsBusyTimer < 1) {
    bVar4 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_StationaryVerticalAimMode, true)
    ;
    if (bVar4) {
      this->m_verticalAimType = eVerticalAimType_None;
    }
    else {
      eVar1 = this->m_overlayRequests;
      if (eVar1 == eOnFootOverlayRequests_Idle) {
        bVar4 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
        if (!bVar4) {
          this->m_overlayMode = eOnFootOverlayMode_IdleMode;
          return;
        }
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
        this->m_data->m_overlayAnimType = eAnimType_None;
      }
      else {
        if (eVar1 == eOnFootOverlayRequests_WalkHold) {
          bVar4 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
          if (bVar4) {
            EVar6 = (this->m_character)->GetWeaponType();
            if (EVar6 == eWeapon00_MiniGun) {
              this->PlayOverlayAnim(eAnimType_HoldMinigun, false, true);
            }
            else {
              this->PlayOverlayAnim(eAnimType_HoldGun, false, true);
            }
          }
          this->m_overlayMode = eOnFootOverlayMode_WalkHoldMode;
          return;
        }
        if (eVar1 != eOnFootOverlayRequests_CrouchHold) {
          if (eVar1 == eOnFootOverlayRequests_StrafeVerticalAim) {
            this->SetStrafeVerticalAimOverlayMode();
            return;
          }
          if (eVar1 == eOnFootOverlayRequests_CockShotgunAfterShoot) {
            this->m_verticalAimType = eVerticalAimType_None;
            this->SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode_StationaryVerticalAimMode);
            return;
          }
          this->PlayStationaryVerticalAimAnimsAndBlend(false);
          return;
        }
        bVar4 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
        if (bVar4) {
          this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
          pCVar3 = this->m_data;
          newAlpha = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
          ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(newAlpha);
        }
      }
      this->m_overlayMode = (eOnFootOverlayMode)(eVar1);
    }
  }
  return;
}

// 0x2644b8 OnFootStateMachine::PlayStationaryVerticalAimAnimsAndBlend
void OnFootStateMachine::PlayStationaryVerticalAimAnimsAndBlend(bool useBlendInTime) {
	// locals in the PS2 build (incl. inlined callees):
	// float blend;
  bool bVar1;
  bool bVar2;
  MAreal MVar3;
  float value;
  
  bVar2 = true;
  if (this->m_verticalAimType != eVerticalAimType_None) {
    bVar2 = useBlendInTime;
  }
  bVar1 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
  if (bVar1) {
    value = (this->m_character->m_data).m_cLineOfSight.m_fCurrentLOSPitch /
            _21CCharacterLineOfSight_MaxLOSAngle;
    if (0.0f < value) {
      if (this->m_verticalAimType != eVerticalAimType_StationaryDown) {
        this->PlayOverlayAnim(eAnimType_GunOutBreathingDownOverlay, false, bVar2);
        this->m_verticalAimType = eVerticalAimType_StationaryDown;
        MVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
        ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetClipTime(MVar3);
      }
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, value);
      this->m_autoOverlaySlotBlendToOne = false;
    }
    else {
      if (this->m_verticalAimType != eVerticalAimType_StationaryUp) {
        this->PlayOverlayAnim(eAnimType_GunOutBreathingUpOverlay, false, bVar2);
        this->m_verticalAimType = eVerticalAimType_StationaryUp;
        MVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
        ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetClipTime(MVar3);
      }
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, -value);
      this->m_autoOverlaySlotBlendToOne = false;
    }
  }
  else {
    bVar2 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
    if (bVar2) {
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
      this->m_data->m_overlayAnimType = eAnimType_None;
    }
  }
  return;
}

// 0x264638 OnFootStateMachine::SetStrafeVerticalAimOverlayMode
void OnFootStateMachine::SetStrafeVerticalAimOverlayMode() {
  eAnimType eVar1;
  bool bVar2;
  bool bVar3;
  
  this->m_verticalAimType = eVerticalAimType_None;
  bVar3 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  bVar2 = false;
  if (bVar3) {
    eVar1 = this->m_data->m_overlayAnimType;
    bVar2 = eVar1 != eAnimType_GunOutBreathingUpOverlay &&
            eVar1 != eAnimType_GunOutBreathingDownOverlay;
  }
  if (bVar2) {
    this->m_overlayIsBusyTimer = 9;
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
    this->m_data->m_overlayAnimType = eAnimType_None;
  }
  else {
    this->PlayStrafeVerticalAimAnimsAndBlend(true);
  }
  this->m_overlayMode = eOnFootOverlayMode_StrafeVerticalAimMode;
  return;
}

// 0x2646f0 OnFootStateMachine::StrafeVerticalAimOverlayMode
void OnFootStateMachine::StrafeVerticalAimOverlayMode() {
  eOnFootOverlayRequests eVar1;
  CharacterData *pCVar3;
  bool bVar4;
  int iVar5;
  EWeapons EVar6;
  MAreal newAlpha;
  
  iVar5 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar5;
  if (iVar5 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if (this->m_overlayIsBusyTimer < 1) {
    bVar4 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_StrafeVerticalAimMode, true);
    if (bVar4) {
      this->m_verticalAimType = eVerticalAimType_None;
    }
    else {
      eVar1 = this->m_overlayRequests;
      if (eVar1 == eOnFootOverlayRequests_Idle) {
        bVar4 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
        if (!bVar4) {
          this->m_overlayMode = eOnFootOverlayMode_IdleMode;
          return;
        }
        ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
        this->m_data->m_overlayAnimType = eAnimType_None;
      }
      else {
        if (eVar1 == eOnFootOverlayRequests_WalkHold) {
          bVar4 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
          if (bVar4) {
            EVar6 = (this->m_character)->GetWeaponType();
            if (EVar6 == eWeapon00_MiniGun) {
              this->PlayOverlayAnim(eAnimType_HoldMinigun, false, true);
            }
            else {
              this->PlayOverlayAnim(eAnimType_HoldGun, false, true);
            }
          }
          this->m_overlayMode = eOnFootOverlayMode_WalkHoldMode;
          return;
        }
        if (eVar1 != eOnFootOverlayRequests_CrouchHold) {
          if (eVar1 == eOnFootOverlayRequests_StationaryVerticalAim) {
            this->m_verticalAimType = eVerticalAimType_None;
            this->PlayStationaryVerticalAimAnimsAndBlend(true);
            this->m_overlayMode = eOnFootOverlayMode_StationaryVerticalAimMode;
            return;
          }
          if (eVar1 == eOnFootOverlayRequests_CockShotgunAfterShoot) {
            this->m_verticalAimType = eVerticalAimType_None;
            this->SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode_StrafeVerticalAimMode);
            return;
          }
          this->PlayStrafeVerticalAimAnimsAndBlend(false);
          return;
        }
        bVar4 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
        if (bVar4) {
          this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
          pCVar3 = this->m_data;
          newAlpha = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
          ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(newAlpha);
        }
      }
      this->m_overlayMode = (eOnFootOverlayMode)(eVar1);
    }
  }
  return;
}

// 0x2648d8 OnFootStateMachine::PlayStrafeVerticalAimAnimsAndBlend
void OnFootStateMachine::PlayStrafeVerticalAimAnimsAndBlend(bool useBlendInTime) {
	bool useBlat;
	void *pvVar2;
	CharacterData *pCVar3;
	uint32 uVar4;
	eVerticalAimType eVar5;
	bool useBlendInTime_00;
	bool splat;
	MAreal MVar6;
	float value;
	HAnimClip additionalClip;
	HAnimClip additionalClip__s8;
	AnimLib__Id IStack_5c;
	AnimLib__CAnimClipIndex *pCStack_58;
	AnimLib__Id IStack_54;
	HAnimClip aHStack_50 [4];

	splat = false;
	eVar5 = this->m_currentSector;
	value = (this->m_character->m_data).m_cLineOfSight.m_fCurrentLOSPitch /
					_21CCharacterLineOfSight_MaxLOSAngle;
	useBlat = this->m_verticalAimType != eVar5;
	useBlendInTime_00 = true;
	if (!useBlat) {
		useBlendInTime_00 = useBlendInTime;
	}
	if (this->m_verticalAimType == eVerticalAimType_None) {
		useBlendInTime_00 = true;
	}
	if (0.0f < value) {
		if ((useBlat) || (this->m_currentVerticalBlend <= 0.0f)) {
			splat = true;
			this->PlayOverlayAnim(StrafeDownOverlayAnimArray[eVar5 * 2], false, useBlendInTime_00);
			pCVar3 = this->m_data;
			uVar4 = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															eCharPositionType_GenericPosition,
															StrafeDownOverlayAnimArray[this->m_currentSector * 2 + 1],
															true);
			pvVar2 = _7hamster_g_aSingletons[0x1a];
			new ((void *)(&IStack_5c)) AnimLib__Id(uVar4);
			additionalClip = ((HAnimSystem *)(pvVar2))->HAnimSystem::GetClip(IStack_5c);
			((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
			pCStack_58 = additionalClip.m_piClipIndex;
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::AddClip(additionalClip);
			((HAnimClip *)(&additionalClip__s8))->~HAnimClip();
			MVar6 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetClipTime(MVar6);
			((HAnimClip *)(&additionalClip))->~HAnimClip();
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		((HAnimControl *)((pCVar3->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, value);
		eVar5 = this->m_currentSector;
	}
	else {
		if ((useBlat) || (0.0f < this->m_currentVerticalBlend)) {
			splat = true;
			this->PlayOverlayAnim(StrafeUpOverlayAnimArray[eVar5 * 2], false, useBlendInTime_00);
			pCVar3 = this->m_data;
			uVar4 = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															eCharPositionType_GenericPosition,
															StrafeUpOverlayAnimArray[this->m_currentSector * 2 + 1],
															true);
			pvVar2 = _7hamster_g_aSingletons[0x1a];
			new ((void *)(&IStack_54)) AnimLib__Id(uVar4);
			additionalClip = ((HAnimSystem *)(pvVar2))->HAnimSystem::GetClip(IStack_54);
			((AnimLib__Id *)(&IStack_54))->~AnimLib__Id();
			aHStack_50[0].m_piClipIndex = additionalClip.m_piClipIndex;
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::AddClip(additionalClip);
			((HAnimClip *)(aHStack_50))->~HAnimClip();
			MVar6 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
			((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetClipTime(MVar6);
			((HAnimClip *)(&additionalClip))->~HAnimClip();
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		((HAnimControl *)((pCVar3->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, -value);
		eVar5 = this->m_currentSector;
	}
	this->m_currentVerticalBlend = value;
	this->m_verticalAimType = eVar5;
	((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::SetNormalisedClipBlends(g_VerticalBlends, 2, true, splat)
	;
	this->m_autoOverlaySlotBlendToOne = false;
	return;
}

// 0x264bb8 OnFootStateMachine::ReloadShotGunOverlayMode
void OnFootStateMachine::ReloadShotGunOverlayMode() {
	// locals in the PS2 build (incl. inlined callees):
	// float duration;
  char cVar1;
  eOnFootFullBodyMode fullBodyMode;
  bool bVar3;
  CharacterData *pCVar4;
  eAnimType anim;
  float duration;
  
  this->m_overlayIsBusyTimer = 2;
  pCVar4 = this->m_data;
  this->m_isReloadingTimer = 2;
  if (pCVar4->m_requestedHolsterWeapon != false) {
    duration = this->PlayOverlayAnim(eAnimType_HolsterGun, true, true);
    this->m_overlayMode = eOnFootOverlayMode_CockShotGunMode;
    this->m_isReloadingTimer = 0;
    this->m_overlayIsBusyTimer = (int)(duration * 30.0f);
    return;
  }
  if (pCVar4->m_requestedShootWeapon == false) {
    this->m_releasedShootTrigger = true;
    if (pCVar4->m_requestedShootWeapon == false) {
      pCVar4 = this->m_data;
      goto LAB_00264c50;
    }
    cVar1 = this->m_releasedShootTrigger;
  }
  else {
    cVar1 = this->m_releasedShootTrigger;
  }
  if (cVar1 != '\0') {
    this->m_stopReloadingShotgun = true;
  }
  pCVar4 = this->m_data;
LAB_00264c50:
  bVar3 = ((HAnimInstance *)(&pCVar4->m_overlayAnim))->IsFinished();
  if (bVar3) {
    ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::ReloadSingleBullet();
    bVar3 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::CanReload();
    fullBodyMode = this->m_fullBodyMode;
    if ((bVar3) && (this->m_stopReloadingShotgun == false)) {
      if ((((uint)(fullBodyMode - eOnFootFullBodyMode_CrouchMode) < 2) || (fullBodyMode == eOnFootFullBodyMode_CrouchWalkMode)) || (bVar3 = false, fullBodyMode == eOnFootFullBodyMode_CrouchTurnMode)) {
        bVar3 = true;
      }
      if (bVar3) {
        this->PlayOverlayAnim(eAnimType_CrouchReloadShotgun, false, true);
      }
      else {
        this->PlayOverlayAnim(eAnimType_ReloadShotgun, false, true);
      }
    }
    else {
      if (((uint)(fullBodyMode - eOnFootFullBodyMode_CrouchMode) < 2) || ((fullBodyMode == eOnFootFullBodyMode_CrouchWalkMode || (bVar3 = false, fullBodyMode == eOnFootFullBodyMode_CrouchTurnMode)))) {
        bVar3 = true;
      }
      if (bVar3) {
        anim = eAnimType_CrouchCockShotgun;
      }
      else {
        anim = eAnimType_CockShotgun;
      }
      duration = this->PlayOverlayAnim(anim, true, true);
      this->m_overlayMode = eOnFootOverlayMode_CockShotGunMode;
      this->m_isReloadingTimer = (int)(duration * 30.0f);
      this->m_overlayIsBusyTimer = (int)(duration * 30.0f);
    }
  }
  return;
}

// 0x264d70 OnFootStateMachine::SetIdleAnimationOverlayMode
void OnFootStateMachine::SetIdleAnimationOverlayMode() {
	// locals in the PS2 build (incl. inlined callees):
	// int sample;
	// eAnimType anim;
	// uint16 idleFlags;
	// int animNumber;
	// float r;
  eCharAnimType eVar1;
  uint16 idleFlags;
  uint uVar3;
  ECCMEra EVar4;
  eAnimType *peVar5;
  float r;
  
  eVar1 = this->m_data->m_characterAnimationType;
  uVar3 = 0xffffffff;
  if ((((eVar1 == eCharAnimType_TheKid) || (eVar1 == eCharAnimType_TheDriver)) || (this->m_data->m_eRoleInLife == eCharacterRole_MissionBased)) && ((this->m_data->m_fullBodyAnimType == eAnimType_Breathing && (r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01(), r < 0.4f)))) {
    uVar3 = ((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::PlayCharacterSound(CAutoPtr_const_CCharacter_int_{(decltype(CAutoPtr_const_CCharacter_int_::m_pPointer))(this->m_character)}, 2);
  }
  if ((uVar3 < 6) && (this->m_data->m_eRoleInLife != eCharacterRole_MissionBased)) {
    EVar4 = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[0x72]))->CCharacterCategoryManager::GetEra();
    if (EVar4 == ECCMEra_Now) {
      peVar5 = AudioAnimsNow;
    }
    else {
      peVar5 = AudioAnimsThen;
    }
    this->PlayOverlayAnim(peVar5[uVar3], false, true);
  }
  else {
    idleFlags = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetCharacterIdleFlags(this->m_data->m_characterType);
    do {
      r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
    } while (((int)idleFlags >> ((int)(r * 8.5f) & 0x1fU) & 1U) != 0);
    this->PlayOverlayAnim(IdleAnims[(int)(r * 8.5f)], false, true);
  }
  this->m_overlayRequests = eOnFootOverlayRequests_None;
  this->m_overlayMode = eOnFootOverlayMode_IdleAnimationMode;
  return;
}

// 0x264f08 OnFootStateMachine::IdleAnimationOverlayMode
void OnFootStateMachine::IdleAnimationOverlayMode() {
  eOnFootOverlayRequests eVar1;
  CharacterData *pCVar3;
  bool bVar4;
  eOnFootOverlayMode eVar5;
  EWeapons EVar6;
  MAreal newAlpha;
  
  bVar4 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_IdleMode, true);
  eVar5 = eOnFootOverlayMode_IdleMode;
  if (!bVar4) {
    eVar1 = this->m_overlayRequests;
    if (eVar1 == eOnFootOverlayRequests_WalkHold) {
      ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
      this->m_data->m_overlayAnimType = eAnimType_None;
      bVar4 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
      eVar5 = eOnFootOverlayMode_WalkHoldMode;
      if (bVar4) {
        EVar6 = (this->m_character)->GetWeaponType();
        if (EVar6 == eWeapon00_MiniGun) {
          this->PlayOverlayAnim(eAnimType_HoldMinigun, false, true);
          eVar5 = eOnFootOverlayMode_WalkHoldMode;
        }
        else {
          this->PlayOverlayAnim(eAnimType_HoldGun, false, true);
          eVar5 = eOnFootOverlayMode_WalkHoldMode;
        }
      }
    }
    else {
      if (eVar1 == eOnFootOverlayRequests_CrouchHold) {
        bVar4 = ((CCharacter *)(this->m_character))->CCharacter::ValidWeapon();
        if (bVar4) {
          this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
          pCVar3 = this->m_data;
          newAlpha = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
          ((HAnimInstance *)(&pCVar3->m_overlayAnim))->HAnimInstance::SetClipTime(newAlpha);
        }
        this->m_overlayMode = eOnFootOverlayMode_CrouchHoldMode;
        return;
      }
      if (eVar1 == eOnFootOverlayRequests_StationaryVerticalAim) {
        this->m_verticalAimType = eVerticalAimType_None;
        this->PlayStationaryVerticalAimAnimsAndBlend(true);
        eVar5 = eOnFootOverlayMode_StationaryVerticalAimMode;
      }
      else {
        if (eVar1 == eOnFootOverlayRequests_CockShotgunAfterShoot) {
          this->m_overlayMode = eOnFootOverlayMode_CockShotGunAfterShootMode;
          this->m_overlayReturnMode = eOnFootOverlayMode_IdleMode;
          return;
        }
        if (this->m_isShootingTimer == 0) {
          bVar4 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::IsFinished();
          if (!bVar4) {
            return;
          }
          ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
          this->m_data->m_overlayAnimType = eAnimType_None;
          bVar4 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
          if (bVar4) {
            ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
            this->m_data->m_overlayAnimType = eAnimType_None;
          }
        }
        else {
          bVar4 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
          eVar5 = eOnFootOverlayMode_IdleMode;
          if (!bVar4) goto LAB_0026511c;
          ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
          this->m_data->m_overlayAnimType = eAnimType_None;
        }
        eVar5 = eOnFootOverlayMode_IdleMode;
      }
    }
  }
LAB_0026511c:
  this->m_overlayMode = eVar5;
  return;
}

// 0x265258 OnFootStateMachine::OnFootStateMachine
OnFootStateMachine::OnFootStateMachine() {
                    /* end of inlined section */
  this->m_data = nullptr;
  this->m_character = nullptr;
  this->m_bodySnatchersCheatCounter = 0.0f;
}

// 0x265270 OnFootStateMachine::~OnFootStateMachine
OnFootStateMachine::~OnFootStateMachine() {
  this->m_data = nullptr;
  this->m_character = nullptr;
  return;
}

// 0x2652a0 OnFootStateMachine::StepAutoOverlaySlotBlendToOne
void OnFootStateMachine::StepAutoOverlaySlotBlendToOne() {
	// locals in the PS2 build (incl. inlined callees):
	// float currentBlend;
  float currentBlend;
  
  if (this->m_autoOverlaySlotBlendToOne != false) {
    currentBlend = ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->GetSlotBlend(1);
    currentBlend = currentBlend + 0.1f;
    if (1.0f < currentBlend) {
      currentBlend = 1.0f;
    }
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->SetSlotBlend(1, currentBlend);
  }
  return;
}

// 0x265310 OnFootStateMachine::Release
void OnFootStateMachine::Release() {
  bool bVar1;
  CharacterData *pCVar2;
  
  bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
    this->m_data->m_fullBodyAnimType = eAnimType_Undef;
    pCVar2 = this->m_data;
  }
  else {
    pCVar2 = this->m_data;
  }
  bVar1 = (&pCVar2->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_overlayAnim);
    this->m_data->m_overlayAnimType = eAnimType_Undef;
    pCVar2 = this->m_data;
  }
  else {
    pCVar2 = this->m_data;
  }
  bVar1 = (&pCVar2->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_additiveAnim);
    this->m_data->m_additiveAnimType = eAnimType_Undef;
    this->m_data = (CharacterData *)0x0;
  }
  else {
    this->m_data = (CharacterData *)0x0;
  }
  this->m_doorPart = PST_NONE;
  this->m_character = (CCharacter *)0x0;
  return;
}

// 0x2653e0 OnFootStateMachine::ReadyToExitVehicle
void OnFootStateMachine::ReadyToExitVehicle() {
  this->SetExitVehicleMode();
  return;
}

// 0x265400 OnFootStateMachine::IsVehicleEntranceOrExit
bool OnFootStateMachine::IsVehicleEntranceOrExit() {
  switch(this->m_fullBodyMode) {
  case eOnFootFullBodyMode_EnterVehicleMode:
  case eOnFootFullBodyMode_EnterWalkMode:
  case eOnFootFullBodyMode_ExitVehicleMode:
  case eOnFootFullBodyMode_BikeCrashWaitLandMode:
  case eOnFootFullBodyMode_BikeDieMode:
  case eOnFootFullBodyMode_BikeHijackMode:
  case eOnFootFullBodyMode_BikeHijackWaitLandMode:
  case eOnFootFullBodyMode_BailMode:
  case eOnFootFullBodyMode_BailWaitLandMode:
  case eOnFootFullBodyMode_BailWaitTumbleMode:
  case eOnFootFullBodyMode_BailWaitGetUpMode:
    return true;
  default:
    return false;
  }
}

// 0x265440 OnFootStateMachine::GetFullBodyMode
eOnFootFullBodyMode OnFootStateMachine::GetFullBodyMode() {
  return this->m_fullBodyMode;
}

// 0x265448 OnFootStateMachine::StepOverlayMode
void OnFootStateMachine::StepOverlayMode() {
	switch(this->m_overlayMode) {
	case eOnFootOverlayMode_IdleMode:
		this->IdleOverlayMode();
		break;
	case eOnFootOverlayMode_CrouchHoldMode:
		this->CrouchHoldOverlayMode();
		break;
	case eOnFootOverlayMode_CrouchAimMode:
		this->CrouchAimOverlayMode();
		break;
	case eOnFootOverlayMode_CrouchWalkAimMode:
		this->CrouchWalkAimOverlayMode();
		break;
	case eOnFootOverlayMode_WalkHoldMode:
		this->WalkHoldOverlayMode();
		break;
	case eOnFootOverlayMode_WalkAimMode:
		this->WalkAimOverlayMode();
		break;
	case eOnFootOverlayMode_StationaryVerticalAimMode:
		this->StationaryVerticalAimOverlayMode();
		break;
	case eOnFootOverlayMode_StrafeVerticalAimMode:
		this->StrafeVerticalAimOverlayMode();
		break;
	case eOnFootOverlayMode_ReloadShotGunMode:
		this->ReloadShotGunOverlayMode();
		break;
	case eOnFootOverlayMode_CockShotGunMode:
		this->CockShotGunOverlayMode();
		break;
	case eOnFootOverlayMode_CockShotGunAfterShootMode:
		this->CockShotGunAfterShootOverlayMode();
		break;
	case eOnFootOverlayMode_CockShotGunAfterShoot2Mode:
		this->CockShotGunAfterShootOverlay2Mode();
		break;
	case eOnFootOverlayMode_IdleAnimationMode:
		this->IdleAnimationOverlayMode();
		break;
	case eOnFootOverlayMode_DeadMode:
		this->DeadOverlayMode();
		break;
	default:
		Pint("Unknown overlay mode %d");
	case eOnFootOverlayMode_NULLMode:
	}
	return;
}

// 0x265578 OnFootStateMachine::SetMode
void OnFootStateMachine::SetMode(eOnFootFullBodyMode m) {
  this->m_fullBodyMode = m;
  return;
}

// 0x265580 OnFootStateMachine::SetOverlayMode
void OnFootStateMachine::SetOverlayMode(eOnFootOverlayMode m) {
  this->m_overlayMode = m;
  return;
}

// 0x265598 OnFootStateMachine::PlayFullBodyAnim
void OnFootStateMachine::PlayFullBodyAnim(eAnimType anim, bool bUseBlendTime) {
	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	CharacterData *pCVar2;
	float fBlendInTime;
	AnimLib__Id aIStack_50 [4];

	fBlendInTime = 0.0f;
	if (bUseBlendTime) {
		fBlendInTime = -1.0f;
	}
	pCVar2 = this->m_data;
	hash_code = GetBestHashCode(pCVar2->m_characterAnimationType,pCVar2->m_skinGenericAnimType,
															pCVar2->m_animDriveType,pCVar2->m_weaponAnimType,
															pCVar2->m_animPositionType,anim,false);
	bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar2 = this->m_data;
	}
	else {
		pCVar2 = this->m_data;
	}
	id = (pCVar2->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, fBlendInTime);
		(pCVar2->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	if (bVar1) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = anim;
	}
	return;
}

// 0x2656d0 OnFootStateMachine::ForceIdleMode
void OnFootStateMachine::ForceIdleMode() {
  this->SetIdleMode(true);
  this->SetIdleOverlayMode();
  return;
}

// 0x265700 OnFootStateMachine::DeadEndMode
void OnFootStateMachine::DeadEndMode() {
  bool isFinished;
  
  isFinished = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (isFinished) {
    this->SetStayDeadMode();
  }
  return;
}

// 0x265740 OnFootStateMachine::SetStayDeadMode
void OnFootStateMachine::SetStayDeadMode() {
  CharacterData *data;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  
  fVar2 = 0.0f;
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  this->SetDeadOverlayMode();
  (this->m_data->m_animState).m_state = eAState_Dead;
  (this->m_data->m_animState).m_condition = eACond_Frozen;
  data = this->m_data;
  AP_SET4((data->m_animLinearVelocity).m_Vector, fVar2 - fVar2, fVar3 - fVar3, fVar4 - fVar4, fVar5 - fVar5);
  this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
  return;
}

// 0x265798 OnFootStateMachine::CrouchStandMode
void OnFootStateMachine::CrouchStandMode() {
  CharacterData *data;
  bool isFinished;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  isFinished = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (isFinished) {
    data = this->m_data;
    AP_SET4((data->m_animLinearVelocity).m_Vector, fVar3 - fVar3, fVar4 - fVar4, fVar5 - fVar5, fVar6 - fVar6);
    this->SetIdleMode(false);
  }
  return;
}

// 0x2657e8 OnFootStateMachine::IsCrouching
bool OnFootStateMachine::IsCrouching() {
  eOnFootFullBodyMode fullBodyMode;
  bool bVar2;
  
  fullBodyMode = this->m_fullBodyMode;
  bVar2 = false;
  if ((((uint)(fullBodyMode - eOnFootFullBodyMode_CrouchMode) < 2) || (fullBodyMode == eOnFootFullBodyMode_CrouchWalkMode) ) || (fullBodyMode == eOnFootFullBodyMode_CrouchTurnMode)) {
    bVar2 = true;
  }
  return bVar2;
}

// 0x265820 OnFootStateMachine::SetStrafeMode
void OnFootStateMachine::SetStrafeMode(bool sync) {
	// locals in the PS2 build (incl. inlined callees):
	// float time;
  MAreal newAlpha;
  
  newAlpha = 0.0f;
  if (sync) {
    newAlpha = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClipTime(0);
  }
  this->m_overlayRequests = eOnFootOverlayRequests_StrafeVerticalAim;
  this->m_currentSector = eVerticalAimType_None;
  this->DoStrafe();
  if (sync) {
    ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->SetClipTime(newAlpha);
    ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->PlayForwards();
  }
  this->m_fullBodyMode = eOnFootFullBodyMode_StrafeMode;
  return;
}

// 0x2658b0 OnFootStateMachine::IsStrafing
bool OnFootStateMachine::IsStrafing() {
  return (uint)(this->m_fullBodyMode - eOnFootFullBodyMode_StrafeStandMode) < 2;
}

// 0x2658c0 OnFootStateMachine::SetWalkMode
void OnFootStateMachine::SetWalkMode(float startSpeed, bool sync) {
	// locals in the PS2 build (incl. inlined callees):
	// float time;
	// float r;
  float r;
  MAreal newAlpha;
  
  newAlpha = 0.0f;
  if (sync) {
    newAlpha = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->GetClipTime(0);
  }
  this->SetupForWalk(startSpeed);
  if (this->m_data->m_eRoleInLife != eCharacterRole_Player) {
    r = ((CCharacterManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterManager]))->GetRandomFloat01();
    this->m_walkSpeedMultiplier = ((r * 0.1f + r * 0.1f) - 0.1f) + 1.0f;
  }
  this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
  if (sync) {
    ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->SetClipTime(newAlpha);
    ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->PlayForwards();
  }
  this->m_fullBodyMode = eOnFootFullBodyMode_WalkMode;
  this->m_overlayRequests = eOnFootOverlayRequests_WalkHold;
  return;
}

// 0x2659a8 OnFootStateMachine::GetDesiredWalkVelocity
struct MAv4 OnFootStateMachine::GetDesiredWalkVelocity() {
  return AP_VEC<MAv4>(*&(this->m_data->m_requestedWalkVelocity).m_Vector);
}

// 0x2659b8 OnFootStateMachine::DrawWeaponMode
void OnFootStateMachine::DrawWeaponMode() {
  CharacterData *data;
  bool bVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  bVar2 = this->CheckForMovement();
  if ((!bVar2) && (bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished(), bVar2)) {
    data = this->m_data;
    AP_SET4((data->m_animLinearVelocity).m_Vector, fVar3 - fVar3, fVar4 - fVar4, fVar5 - fVar5, fVar6 - fVar6);
    this->SetIdleMode(false);
  }
  return;
}

// 0x265a10 OnFootStateMachine::HolsterWeaponMode
void OnFootStateMachine::HolsterWeaponMode() {
  CharacterData *data;
  bool bVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar3 = 0.0f;
  fVar4 = 0.0f;
  fVar5 = 0.0f;
  fVar6 = 0.0f;
  bVar2 = this->CheckForMovement();
  if ((!bVar2) && (bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished(), bVar2)) {
    data = this->m_data;
    AP_SET4((data->m_animLinearVelocity).m_Vector, fVar3 - fVar3, fVar4 - fVar4, fVar5 - fVar5, fVar6 - fVar6);
    this->SetIdleMode(false);
  }
  return;
}

// 0x265a68 OnFootStateMachine::CheckAimWeapon
void OnFootStateMachine::CheckAimWeapon() {
  bool bVar1;
  
  if ((((this->m_data->m_requestedShootWeapon != false) && (bVar1 = ((CCharacter *)(this->m_character))->ValidWeapon(), bVar1)) && (bVar1 = ((CWeapon *)(&this->m_data->m_realWeapon))->CWeapon::CanShoot(), bVar1)) && (this->m_overlayIsBusyTimer == 0)) {
    this->m_overlayRequests = eOnFootOverlayRequests_Aim;
  }
  return;
}

// 0x265ad0 OnFootStateMachine::IsShooting
bool OnFootStateMachine::IsShooting() {
  return this->m_isShootingTimer != 0;
}

// 0x265ae0 OnFootStateMachine::IsReloading
bool OnFootStateMachine::IsReloading() {
  return this->m_isReloadingTimer != 0;
}

// 0x265af0 OnFootStateMachine::IsWeaponRequested
bool OnFootStateMachine::IsWeaponRequested() {
  IWeapon *pIVar1;
  EWeapons weaponType;
  bool bVar3;
  
  pIVar1 = (this->m_copyOfRequestedDrawWeapon).m_pPointer;
  bVar3 = false;
  if (pIVar1 != nullptr) {
    weaponType = (pIVar1)->GetWeaponType();
    if (weaponType == eWeapon_Invalid) {
      return false;
    }
    bVar3 = this->m_overlayIsBusyTimer != 0;
  }
  return bVar3;
}

// 0x265b58 OnFootStateMachine::GetCrouchState
eCrouchState OnFootStateMachine::GetCrouchState() {
	// locals in the PS2 build (incl. inlined callees):
	// eCrouchState c;
  eOnFootFullBodyMode fullBodyMode;
  eCrouchState c;
  
  fullBodyMode = this->m_fullBodyMode;
  c = eCrouchState_notCrouched;
  if (fullBodyMode == eOnFootFullBodyMode_CrouchMode) {
    c = eCrouchState_crouching;
  }
  else if (fullBodyMode == eOnFootFullBodyMode_CrouchStandMode) {
    c = eCrouchState_uncrouching;
  }
  else if (((fullBodyMode == eOnFootFullBodyMode_CrouchBreathingMode) || (fullBodyMode == eOnFootFullBodyMode_CrouchWalkMode)) || (fullBodyMode == eOnFootFullBodyMode_CrouchTurnMode)) {
    c = eCrouchState_crouched;
  }
  return c;
}

// 0x265ba8 OnFootStateMachine::GetWalkSpeed
float OnFootStateMachine::GetWalkSpeed() {
  return this->m_walkSpeed;
}

// 0x265bb0 OnFootStateMachine::GetRunSpeed
float OnFootStateMachine::GetRunSpeed() {
  return this->m_runSpeed;
}

// 0x265bb8 OnFootStateMachine::GetDashSpeed
float OnFootStateMachine::GetDashSpeed() {
  return this->m_dashSpeed;
}

// 0x265bc0 OnFootStateMachine::GetStrafeSpeed
float OnFootStateMachine::GetStrafeSpeed() {
  return this->m_runSpeed;
}

// 0x265bc8 OnFootStateMachine::GetRequestedVehicleDoor
EVehicleDoor OnFootStateMachine::GetRequestedVehicleDoor() {
  return this->m_requestedDoor;
}

// 0x265bd0 OnFootStateMachine::BailWaitGetUpMode
void OnFootStateMachine::BailWaitGetUpMode() {
	CharacterData *pCVar1;
	bool bVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	MAm4 m4TurnMatrix;
	MAm4 MStack_60;

	fVar3 = 0.0f;
	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar1 = this->m_data;
	MStack_60 = pCVar1->m_m4Matrix * m4TurnMatrix;
	(pCVar1->m_m4Matrix) = MStack_60;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar2) {
		pCVar1 = this->m_data;
		this->m_isBailingTumblingTimer = -2;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar3 - fVar3;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar4 - fVar4;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar5 - fVar5;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar6 - fVar6;
		this->m_data->m_animLinearRotationY = 0.0f;
		this->ForceMatrixUpright();
		(this->m_data->m_animState).m_condition = eACond_Default;
		(this->m_data->m_animState).m_state = eAState_Default;
		this->SetIdleMode(false);
		this->SetIdleOverlayMode();
	}
	return;
}

// 0x265cb0 OnFootStateMachine::GetGroundHeight
float OnFootStateMachine::GetGroundHeight() {
  return this->m_groundHeight;
}

// 0x265cb8 GetHitByDamage
float GetHitByDamage(ECharacterRoles role, float speed, float scal) {
	// locals in the PS2 build (incl. inlined callees):
	// float damage;
  float fVar1;
  float damage2;
  
  damage2 = ABS(scal);
  if (role == eCharacterRole_Player) {
    if (speed <= 0.16666667f) {
      damage2 = damage2 * 0.0f;
      goto LAB_00265d78;
    }
    if (speed < 0.6666667f) {
      fVar1 = (speed - 0.16666667f) + (speed - 0.16666667f);
    }
    else {
LAB_00265d68:
      fVar1 = 1.0f;
    }
  }
  else {
    if (speed <= 0.06666667f) {
      damage2 = damage2 * 0.0f;
      goto LAB_00265d78;
    }
    if (0.40000004f <= speed) goto LAB_00265d68;
    fVar1 = (speed - 0.06666667f) * 2.9999998f;
  }
  damage2 = fVar1 * damage2;
LAB_00265d78:
  if (1.0f < damage2) {
    return 1.0f;
  }
  if (damage2 < -1.0f) {
    damage2 = -1.0f;
  }
  return damage2;
}

// 0x265dc0 OnFootStateMachine::IsSliding
bool OnFootStateMachine::IsSliding() {
  return this->m_fullBodyMode == eOnFootFullBodyMode_SlideMode;
}

// 0x265dd0 OnFootStateMachine::IsBallistic
bool OnFootStateMachine::IsBallistic() {
  eOnFootFullBodyMode fullBodyMode;
  bool bVar2;
  
  fullBodyMode = this->m_fullBodyMode;
  bVar2 = false;
  if ((((((fullBodyMode == eOnFootFullBodyMode_BailFallMode) || (fullBodyMode == eOnFootFullBodyMode_BikeCrashWaitLandMode)) || (fullBodyMode == eOnFootFullBodyMode_BailMode)) || ((fullBodyMode == eOnFootFullBodyMode_BailWaitLandMode || (fullBodyMode == eOnFootFullBodyMode_BailWaitTumbleMode)))) || ((fullBodyMode == eOnFootFullBodyMode_BikeHijackMode || ((fullBodyMode == eOnFootFullBodyMode_BikeHijackWaitLandMode || (fullBodyMode == eOnFootFullBodyMode_HitByCarMode)))))) || ((fullBodyMode == eOnFootFullBodyMode_HitByCar2Mode || ((fullBodyMode == eOnFootFullBodyMode_VerticalFallWaitLandMode || (fullBodyMode == eOnFootFullBodyMode_SlideMode)))))) {
    bVar2 = true;
  }
  return bVar2;
}

// 0x265e40 OnFootStateMachine::IsRecovering
bool OnFootStateMachine::IsRecovering() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_fullBodyMode == eOnFootFullBodyMode_BailWaitGetUpMode) || (this->m_fullBodyMode == eOnFootFullBodyMode_HitByCarGetUpMode)) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x265e68 OnFootStateMachine::IsBailing
bool OnFootStateMachine::IsBailing() {
  eOnFootFullBodyMode fullBodyMode;
  bool bVar2;
  
  fullBodyMode = this->m_fullBodyMode;
  bVar2 = false;
  if ((((fullBodyMode == eOnFootFullBodyMode_BailFallMode) || (fullBodyMode == eOnFootFullBodyMode_BikeCrashWaitLandMode)) || (fullBodyMode == eOnFootFullBodyMode_BailMode)) || ((fullBodyMode == eOnFootFullBodyMode_BailWaitLandMode || (fullBodyMode == eOnFootFullBodyMode_BikeHijackMode)))) {
    bVar2 = true;
  }
  return bVar2;
}

// 0x265ea8 OnFootStateMachine::IsTumbling
bool OnFootStateMachine::IsTumbling() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_fullBodyMode == eOnFootFullBodyMode_BailWaitTumbleMode) || (this->m_fullBodyMode == eOnFootFullBodyMode_BikeHijackWaitLandMode)) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x265ed0 OnFootStateMachine::IsFalling
bool OnFootStateMachine::IsFalling() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_fullBodyMode == eOnFootFullBodyMode_VerticalFallWaitLandMode) || (this->m_fullBodyMode == eOnFootFullBodyMode_SlideMode)) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x265ef8 OnFootStateMachine::IsHitByCar
bool OnFootStateMachine::IsHitByCar() {
  return (uint)(this->m_fullBodyMode - eOnFootFullBodyMode_HitByCarMode) < 2;
}

// 0x265f08 OnFootStateMachine::IsFlying
bool OnFootStateMachine::IsFlying() {
  return this->m_flying;
}

// 0x265f10 OnFootStateMachine::IsHolstering
bool OnFootStateMachine::IsHolstering() {
  eAnimType overlayAnimType;
  bool bVar2;
  
  overlayAnimType = this->m_data->m_overlayAnimType;
  bVar2 = false;
  if ((overlayAnimType == eAnimType_HolsterGun) || (overlayAnimType == eAnimType_HolsterMinigun)) {
    bVar2 = true;
  }
  return bVar2;
}

// 0x265f40 OnFootStateMachine::MeleeMode
void OnFootStateMachine::MeleeMode() {
  bool isFinished;
  
  isFinished = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (isFinished) {
    this->SetIdleMode(false);
  }
  return;
}

// 0x265f80 OnFootStateMachine::IsMeleeing
bool OnFootStateMachine::IsMeleeing() {
  return this->m_fullBodyMode == eOnFootFullBodyMode_MeleeMode;
}

// 0x265f90 OnFootStateMachine::IsMeleed
bool OnFootStateMachine::IsMeleed() {
  return (uint)(this->m_fullBodyMode - eOnFootFullBodyMode_ReceiveMeleeMode) < 3;
}

// 0x265fa0 OnFootStateMachine::ReceiveMeleeMode
void OnFootStateMachine::ReceiveMeleeMode() {
	CharacterData *pCVar1;
	bool bVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	MAm4 m4TurnMatrix;
	MAm4 MStack_60;

	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	pCVar1 = this->m_data;
	if (pCVar1->m_eRoleInLife == eCharacterRole_Player) {
		g_PlayerMeleedTimer = 0;
		fVar3 = pCVar1->m_animLinearRotationY;
	}
	else {
		fVar3 = pCVar1->m_animLinearRotationY;
	}
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(fVar3 * 0.033333335f);
	pCVar1 = this->m_data;
	MStack_60 = pCVar1->m_m4Matrix * m4TurnMatrix;
	(pCVar1->m_m4Matrix) = MStack_60;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar2) {
		pCVar1 = this->m_data;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[0] = fVar4 - fVar4;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[1] = fVar5 - fVar5;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[2] = fVar6 - fVar6;
		AP_F4((pCVar1->m_animLinearVelocity).m_Vector)[3] = fVar7 - fVar7;
		if (this->m_data->m_fullBodyAnimType == eAnimType_PushedAway) {
			this->SetIdleMode(false);
		}
		else {
			this->m_fullBodyMode = eOnFootFullBodyMode_ReceiveMeleeStayDownMode;
			this->m_timer0 = 0x96;
		}
	}
	return;
}

// 0x266088 OnFootStateMachine::ReceiveMeleeGetUpMode
void OnFootStateMachine::ReceiveMeleeGetUpMode() {
  bool isFinished;
  
  if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
    g_PlayerMeleedTimer = 0;
  }
  isFinished = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (isFinished) {
    this->SetIdleMode(false);
  }
  return;
}

// 0x2660d8 OnFootStateMachine::IsLyingDown
bool OnFootStateMachine::IsLyingDown() {
  eOnFootFullBodyMode fullBodyMode;
  bool bVar2;
  
  fullBodyMode = this->m_fullBodyMode;
  bVar2 = false;
  if ((((((uint)(fullBodyMode - eOnFootFullBodyMode_DeadEndMode) < 2) || (fullBodyMode == eOnFootFullBodyMode_CrouchBreathingMode)) || (fullBodyMode == eOnFootFullBodyMode_CrouchWalkMode)) || ((fullBodyMode == eOnFootFullBodyMode_CrouchTurnMode || (fullBodyMode == eOnFootFullBodyMode_BailWaitTumbleMode)))) || ((fullBodyMode == eOnFootFullBodyMode_HitByCar2Mode || ((fullBodyMode == eOnFootFullBodyMode_HitByCarGetUpMode || (fullBodyMode == eOnFootFullBodyMode_ReceiveMeleeStayDownMode)))))) {
    bVar2 = true;
  }
  return bVar2;
}

// 0x266138 OnFootStateMachine::CanMelee
bool OnFootStateMachine::CanMelee() {
  bool bVar1;
  
  if ((g_ModeFlagTable[this->m_fullBodyMode] & 0x80U) == 0) {
    bVar1 = false;
  }
  else {
    bVar1 = this->CheckMeleeRequested(false);
  }
  return bVar1;
}

// 0x266188 OnFootStateMachine::ArrestedMode
void OnFootStateMachine::ArrestedMode() {
  return;
}

// 0x266190 OnFootStateMachine::PlayMissionAnimationMode
void OnFootStateMachine::PlayMissionAnimationMode() {
  bool bVar1;
  
  bVar1 = ((CCharacter *)(this->m_character))->StillPlayingMissionAnimations();
  if (!bVar1) {
    this->m_data->m_animLinearRotationY = 0.0f;
    bVar1 = ((CCharacter *)(this->m_character))->ShouldPlayNewMissionAnimations();
    if (!bVar1) {
      this->SetIdleMode(false);
    }
  }
  return;
}

// 0x2661e8 OnFootStateMachine::ExitMissionTruckWalkMode
void OnFootStateMachine::ExitMissionTruckWalkMode() {
  CharacterData *data;
  int iVar2;
  
  iVar2 = this->m_timer0 + -1;
  this->m_timer0 = iVar2;
  if (iVar2 == 0) {
    data = this->m_data;
    AP_SET4((data->m_animLinearVelocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
    this->SetVerticalFallMode(true, true);
  }
  else {
    this->ConvertWalkSpeedToBlendsCoefsAndSetVel(0.0f);
  }
  return;
}

// 0x266240 OnFootStateMachine::IsExitingMissionVehicle
bool OnFootStateMachine::IsExitingMissionVehicle() {
  return (uint)(this->m_fullBodyMode - eOnFootFullBodyMode_ExitMissionTruckMode) < 3;
}

// 0x266250 OnFootStateMachine::DryOffMode
void OnFootStateMachine::DryOffMode() {
  bool isFinished;
  
  isFinished = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->IsFinished();
  if (isFinished) {
    this->SetIdleMode(false);
  }
  return;
}

// 0x266290 OnFootStateMachine::SetIdleOverlayMode
void OnFootStateMachine::SetIdleOverlayMode() {
  bool bVar1;
  
  bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
  if (bVar1) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
    this->m_data->m_overlayAnimType = eAnimType_None;
  }
  this->m_overlayMode = eOnFootOverlayMode_IdleMode;
  return;
}

// 0x2662f8 OnFootStateMachine::IdleOverlayMode
void OnFootStateMachine::IdleOverlayMode() {
  eOnFootOverlayRequests overlayRequests;
  bool bVar2;
  
  bVar2 = this->StepOverlayIsBusy();
  if ((!bVar2) && (bVar2 = this->CheckForOverlayDrawReloadHolster(eOnFootOverlayMode_IdleMode, true), !bVar2)) {
    overlayRequests = this->m_overlayRequests;
    if (overlayRequests == eOnFootOverlayRequests_WalkHold) {
      this->SetWalkHoldOverlayMode();
    }
    else if (overlayRequests == eOnFootOverlayRequests_CrouchHold) {
      this->SetCrouchHoldOverlayMode();
    }
    else if (overlayRequests == eOnFootOverlayRequests_StationaryVerticalAim) {
      this->SetStationaryVerticalAimOverlayMode();
    }
    else if (overlayRequests == eOnFootOverlayRequests_CockShotgunAfterShoot) {
      this->SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode_IdleMode);
    }
    else if (overlayRequests == eOnFootOverlayRequests_IdleAnimation) {
      this->SetIdleAnimationOverlayMode();
    }
  }
  return;
}

// 0x2663b8 OnFootStateMachine::StepOverlayIsBusy
bool OnFootStateMachine::StepOverlayIsBusy() {
  int iVar1;
  
  iVar1 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar1;
  if (iVar1 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  return 0 < this->m_overlayIsBusyTimer;
}

// 0x2663d8 OnFootStateMachine::SetCrouchHoldOverlayMode
void OnFootStateMachine::SetCrouchHoldOverlayMode() {
  CharacterData *pCVar1;
  bool validWeapon;
  MAreal newAlpha;
  
  validWeapon = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (validWeapon) {
    this->PlayOverlayAnim(eAnimType_CrouchHoldGun, false, true);
    pCVar1 = this->m_data;
    newAlpha = ((HAnimInstance *)(&pCVar1->m_fullBodyAnim))->GetClipTime(0);
    ((HAnimInstance *)(&pCVar1->m_overlayAnim))->SetClipTime(newAlpha);
  }
  this->m_overlayMode = eOnFootOverlayMode_CrouchHoldMode;
  return;
}

// 0x266448 OnFootStateMachine::SetCrouchAimOverlayMode
void OnFootStateMachine::SetCrouchAimOverlayMode() {
  bool requestedCheckTarget;
  CharacterData *pCVar2;
  int iVar3;
  MAreal newAlpha;
  
  this->PlayOverlayAnim(eAnimType_CrouchBreathingOverlay, false, true);
  pCVar2 = this->m_data;
  newAlpha = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->GetClipTime(0);
  ((HAnimInstance *)(&pCVar2->m_overlayAnim))->SetClipTime(newAlpha);
  if (this->m_overlayTimer < 0) {
    iVar3 = -this->m_overlayTimer;
  }
  else {
    iVar3 = 0x3c;
  }
  this->m_overlayTimer = iVar3;
  this->m_rememberToShoot = this->m_data->m_requestedShootWeapon;
  requestedCheckTarget = this->m_data->m_requestedCheckTarget;
  this->m_overlayMode = eOnFootOverlayMode_CrouchAimMode;
  this->m_rememberCheckTarget = requestedCheckTarget;
  return;
}

// 0x2664d0 OnFootStateMachine::SetCrouchWalkAimOverlayMode
void OnFootStateMachine::SetCrouchWalkAimOverlayMode() {
  bool requestedCheckTarget;
  CharacterData *pCVar2;
  int iVar3;
  MAreal newAlpha;
  
  this->PlayOverlayAnim(eAnimType_CrouchWalkOverlay, false, true);
  pCVar2 = this->m_data;
  newAlpha = ((HAnimInstance *)(&pCVar2->m_fullBodyAnim))->GetClipTime(0);
  ((HAnimInstance *)(&pCVar2->m_overlayAnim))->SetClipTime(newAlpha);
  if (this->m_overlayTimer < 0) {
    iVar3 = -this->m_overlayTimer;
  }
  else {
    iVar3 = 0x3c;
  }
  this->m_overlayTimer = iVar3;
  this->m_rememberToShoot = this->m_data->m_requestedShootWeapon;
  requestedCheckTarget = this->m_data->m_requestedCheckTarget;
  this->m_overlayMode = eOnFootOverlayMode_CrouchWalkAimMode;
  this->m_rememberCheckTarget = requestedCheckTarget;
  return;
}

// 0x266558 OnFootStateMachine::SetWalkHoldOverlayMode
void OnFootStateMachine::SetWalkHoldOverlayMode() {
  bool validWeapon;
  EWeapons weaponType;
  
  validWeapon = ((CCharacter *)(this->m_character))->ValidWeapon();
  if (validWeapon) {
    weaponType = (this->m_character)->GetWeaponType();
    if (weaponType == eWeapon00_MiniGun) {
      this->PlayOverlayAnim(eAnimType_HoldMinigun, false, true);
    }
    else {
      this->PlayOverlayAnim(eAnimType_HoldGun, false, true);
    }
  }
  this->m_overlayMode = eOnFootOverlayMode_WalkHoldMode;
  return;
}

// 0x2665e0 OnFootStateMachine::KillScaredAnims
void OnFootStateMachine::KillScaredAnims() {
	// locals in the PS2 build (incl. inlined callees):
	// bool playingScaredAnim;
	// int i;
  bool playingScaredAnim;
  int i;
  
  playingScaredAnim = false;
  if (this->m_data->m_overlayAnimType == ScaredAnims[0]) {
LAB_00266640:
    playingScaredAnim = true;
  }
  else {
    for (i = 1; i < 3; i = i + 1) {
      if (this->m_data->m_overlayAnimType == ScaredAnims[i]) goto LAB_00266640;
    }
  }
  if (playingScaredAnim) {
    ((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
    this->m_data->m_overlayAnimType = eAnimType_None;
  }
  return;
}

// 0x266688 OnFootStateMachine::SetWalkAimOverlayMode
void OnFootStateMachine::SetWalkAimOverlayMode() {
  bool requestedCheckTarget;
  
  this->PlayWalkAimAnims();
  ((HAnimInstance *)(&this->m_data->m_overlayAnim))->SetNormalisedClipBlends(this->m_blends, 4, true, false);
  this->m_overlayTimer = 0x3c;
  this->m_rememberToShoot = this->m_data->m_requestedShootWeapon;
  requestedCheckTarget = this->m_data->m_requestedCheckTarget;
  this->m_overlayMode = eOnFootOverlayMode_WalkAimMode;
  this->m_rememberCheckTarget = requestedCheckTarget;
  return;
}

// 0x2666f0 OnFootStateMachine::SetStationaryVerticalAimOverlayMode
void OnFootStateMachine::SetStationaryVerticalAimOverlayMode() {
  this->m_verticalAimType = eVerticalAimType_None;
  this->PlayStationaryVerticalAimAnimsAndBlend(true);
  this->m_overlayMode = eOnFootOverlayMode_StationaryVerticalAimMode;
  return;
}

// 0x266728 OnFootStateMachine::SetReloadShotGunOverlayMode
void OnFootStateMachine::SetReloadShotGunOverlayMode(eOnFootOverlayMode returnMode) {
	// locals in the PS2 build (incl. inlined callees):
	// eOnFootOverlayMode m;
  eOnFootFullBodyMode fullBodyMode;
  bool bVar2;
  
  fullBodyMode = this->m_fullBodyMode;
  if ((((uint)(fullBodyMode - eOnFootFullBodyMode_CrouchMode) < 2) || (fullBodyMode == eOnFootFullBodyMode_CrouchWalkMode) ) || (bVar2 = false, fullBodyMode == eOnFootFullBodyMode_CrouchTurnMode)) {
    bVar2 = true;
  }
  if (bVar2) {
    this->PlayOverlayAnim(eAnimType_CrouchReloadShotgun, false, true);
  }
  else {
    this->PlayOverlayAnim(eAnimType_ReloadShotgun, false, true);
  }
  this->m_overlayReturnMode = returnMode;
  this->m_overlayMode = eOnFootOverlayMode_ReloadShotGunMode;
  this->m_overlayIsBusyTimer = 2;
  this->m_releasedShootTrigger = false;
  this->m_isReloadingTimer = 2;
  this->m_stopReloadingShotgun = false;
  return;
}

// 0x2667d8 OnFootStateMachine::CockShotGunOverlayMode
void OnFootStateMachine::CockShotGunOverlayMode() {
	// locals in the PS2 build (incl. inlined callees):
	// eOnFootOverlayMode m;
  int iVar1;
  
  iVar1 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar1;
  if (iVar1 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if (this->m_overlayIsBusyTimer < 1) {
    this->m_overlayMode = this->m_overlayReturnMode;
  }
  return;
}

// 0x266818 OnFootStateMachine::SetCockShotGunAfterShootOverlayMode
void OnFootStateMachine::SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode returnMode) {
  this->m_overlayReturnMode = returnMode;
  this->m_overlayMode = eOnFootOverlayMode_CockShotGunAfterShootMode;
  return;
}

// 0x266828 OnFootStateMachine::CockShotGunAfterShootOverlayMode
void OnFootStateMachine::CockShotGunAfterShootOverlayMode() {
	// locals in the PS2 build (incl. inlined callees):
	// float duration;
  eOnFootFullBodyMode fullBodyMode;
  bool bVar2;
  eAnimType anim;
  float duration;
  
  this->m_overlayIsBusyTimer = 2;
  if (this->m_isShootingTimer == 0) {
    fullBodyMode = this->m_fullBodyMode;
    if ((((uint)(fullBodyMode - eOnFootFullBodyMode_CrouchMode) < 2) || (fullBodyMode == eOnFootFullBodyMode_CrouchWalkMode)) || (bVar2 = false, fullBodyMode == eOnFootFullBodyMode_CrouchTurnMode)) {
      bVar2 = true;
    }
    if (bVar2) {
      anim = eAnimType_CrouchCockShotgun;
    }
    else {
      anim = eAnimType_CockShotgun;
    }
    duration = this->PlayOverlayAnim(anim, true, true);
    if (this->m_overlayReturnMode == eOnFootOverlayMode_WalkAimMode) {
      duration = duration - 0.1f;
    }
    this->m_overlayMode = eOnFootOverlayMode_CockShotGunAfterShoot2Mode;
    this->m_overlayIsBusyTimer = (int)(duration * 30.0f);
  }
  return;
}

// 0x2668f0 OnFootStateMachine::CockShotGunAfterShootOverlay2Mode
void OnFootStateMachine::CockShotGunAfterShootOverlay2Mode() {
	// locals in the PS2 build (incl. inlined callees):
	// eOnFootOverlayMode m;
  int iVar1;
  
  iVar1 = this->m_overlayIsBusyTimer + -1;
  this->m_overlayIsBusyTimer = iVar1;
  if (iVar1 < 0) {
    this->m_overlayIsBusyTimer = 0;
  }
  if (this->m_overlayIsBusyTimer < 1) {
    if (this->m_overlayRequests == eOnFootOverlayRequests_CockShotgunAfterShoot) {
      this->m_overlayRequests = eOnFootOverlayRequests_None;
    }
    this->m_overlayMode = this->m_overlayReturnMode;
  }
  return;
}

// 0x266940 OnFootStateMachine::SetDeadOverlayMode
void OnFootStateMachine::SetDeadOverlayMode() {
	bool bVar1;
	CharacterData *pCVar2;
	uint32 uVar3;

	bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
		this->m_data->m_overlayAnimType = eAnimType_None;
		pCVar2 = this->m_data;
	}
	else {
		pCVar2 = this->m_data;
	}
	if (pCVar2->m_eRoleInLife != eCharacterRole_Player) {
		this->m_character->CCharacter::InvalidateWeapon();
		this->m_data->m_weaponAnimType = eWeaponAnimType_None;
		uVar3 = _13CharacterData_s_idPropNone.m_hashedName;
		this->m_data->m_weaponPropLocator = uVar3;
	}
	this->m_overlayMode = eOnFootOverlayMode_DeadMode;
	return;
}

// 0x2669e0 OnFootStateMachine::DeadOverlayMode
void OnFootStateMachine::DeadOverlayMode() {
  return;
}

