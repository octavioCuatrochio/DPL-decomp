// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_ONFOOTSTATEMACHINE_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_ONFOOTSTATEMACHINE_H

enum eAnimType {
	eAnimType_Mission = -4,
	eAnimType_Bad = -3,
	eAnimType_Undef = -2,
	eAnimType_None = -1,
	eAnimType_Bind = 0,
	eAnimType_BindOverlay = 1,
	eAnimType_Breathing = 2,
	eAnimType_Arrested = 3,
	eAnimType_IdleOne = 4,
	eAnimType_IdleTwo = 5,
	eAnimType_Idle1Overlay = 6,
	eAnimType_Idle2Overlay = 7,
	eAnimType_Idle3Overlay = 8,
	eAnimType_Idle4Overlay = 9,
	eAnimType_Idle5Overlay = 10,
	eAnimType_Idle6Overlay = 11,
	eAnimType_Idle7Overlay = 12,
	eAnimType_Idle8Overlay = 13,
	eAnimType_Idle9Overlay = 14,
	eAnimType_AudioIdleOverlay1 = 15,
	eAnimType_AudioIdleOverlay2 = 16,
	eAnimType_AudioIdleOverlay3 = 17,
	eAnimType_AudioIdleOverlay4 = 18,
	eAnimType_AudioIdleOverlay5 = 19,
	eAnimType_AudioIdleOverlay6 = 20,
	eAnimType_DieOneStart = 21,
	eAnimType_DieTwoStart = 22,
	eAnimType_DieThreeStart = 23,
	eAnimType_DieFourStart = 24,
	eAnimType_DieFiveStart = 25,
	eAnimType_DieSixStart = 26,
	eAnimType_DieOneEnd = 27,
	eAnimType_DieTwoEnd = 28,
	eAnimType_DieThreeEnd = 29,
	eAnimType_DieFourEnd = 30,
	eAnimType_DieFiveEnd = 31,
	eAnimType_DieSixEnd = 32,
	eAnimType_DieSpecificStart = 33,
	eAnimType_DieSpecificEnd = 34,
	eAnimType_HitCentre = 35,
	eAnimType_HitLeft = 36,
	eAnimType_HitRight = 37,
	eAnimType_TurnOnTheSpot = 38,
	eAnimType_Walk = 39,
	eAnimType_Run = 40,
	eAnimType_Dash = 41,
	eAnimType_WalkOverlay = 42,
	eAnimType_RunOverlay = 43,
	eAnimType_DashOverlay = 44,
	eAnimType_TapTurn = 45,
	eAnimType_HardTurn = 46,
	eAnimType_Slide = 47,
	eAnimType_SlideTurn = 48,
	eAnimType_OutOfTheWayLeft = 49,
	eAnimType_OutOfTheWayRight = 50,
	eAnimType_OutOfTheWayLeft2 = 51,
	eAnimType_OutOfTheWayRight2 = 52,
	eAnimType_LeftTurnAdditive = 53,
	eAnimType_RightTurnAdditive = 54,
	eAnimType_DashScaredOverlay1 = 55,
	eAnimType_DashScaredOverlay2 = 56,
	eAnimType_DashScaredOverlay3 = 57,
	eAnimType_Crouch = 58,
	eAnimType_Stand = 59,
	eAnimType_CrouchBreathing = 60,
	eAnimType_CrouchBreathingOverlay = 61,
	eAnimType_CrouchWalk = 62,
	eAnimType_CrouchWalkOverlay = 63,
	eAnimType_CrouchTurn = 64,
	eAnimType_CrouchAimDownOverlay = 65,
	eAnimType_CrouchAimUpOverlay = 66,
	eAnimType_CrouchHoldGun = 67,
	eAnimType_CrouchReload = 68,
	eAnimType_CrouchWalkAimDownOverlay = 69,
	eAnimType_CrouchWalkAimUpOverlay = 70,
	eAnimType_CrouchReloadShotgun = 71,
	eAnimType_CrouchCockShotgun = 72,
	eAnimType_Cower = 73,
	eAnimType_ChangeOfStanceDrawGun = 74,
	eAnimType_ChangeOfStanceHolsterGun = 75,
	eAnimType_ChangeOfStanceHolsterMinigun = 76,
	eAnimType_GunOutBreathing = 77,
	eAnimType_GunOutBreathingUpOverlay = 78,
	eAnimType_GunOutBreathingDownOverlay = 79,
	eAnimType_ReloadPistol = 80,
	eAnimType_ReloadRevolver = 81,
	eAnimType_ReloadRifle = 82,
	eAnimType_ReloadShotgun = 83,
	eAnimType_ReloadGrenadeLauncher = 84,
	eAnimType_ReloadMinigun = 85,
	eAnimType_ReloadUzi = 86,
	eAnimType_CockShotgun = 87,
	eAnimType_HolsterGun = 88,
	eAnimType_ShootRapid = 89,
	eAnimType_ShootSingleShot = 90,
	eAnimType_HoldGun = 91,
	eAnimType_AimGun = 92,
	eAnimType_DrawMinigun = 93,
	eAnimType_HolsterMinigun = 94,
	eAnimType_HoldMinigun = 95,
	eAnimType_AimOneStart = 96,
	eAnimType_AimOneEnd = 97,
	eAnimType_AimTwoStart = 98,
	eAnimType_AimTwoEnd = 99,
	eAnimType_AimThreeStart = 100,
	eAnimType_AimThreeEnd = 101,
	eAnimType_AimFourStart = 102,
	eAnimType_AimFourEnd = 103,
	eAnimType_AimOneStartUpOverlay = 104,
	eAnimType_AimOneEndUpOverlay = 105,
	eAnimType_AimTwoStartUpOverlay = 106,
	eAnimType_AimTwoEndUpOverlay = 107,
	eAnimType_AimThreeStartUpOverlay = 108,
	eAnimType_AimThreeEndUpOverlay = 109,
	eAnimType_AimFourStartUpOverlay = 110,
	eAnimType_AimFourEndUpOverlay = 111,
	eAnimType_AimOneStartDownOverlay = 112,
	eAnimType_AimOneEndDownOverlay = 113,
	eAnimType_AimTwoStartDownOverlay = 114,
	eAnimType_AimTwoEndDownOverlay = 115,
	eAnimType_AimThreeStartDownOverlay = 116,
	eAnimType_AimThreeEndDownOverlay = 117,
	eAnimType_AimFourStartDownOverlay = 118,
	eAnimType_AimFourEndDownOverlay = 119,
	eAnimType_MeleeAttack = 120,
	eAnimType_ReceiveMeleeAttack = 121,
	eAnimType_PushAway = 122,
	eAnimType_PushedAway = 123,
	eAnimType_HitByCarStart1 = 124,
	eAnimType_HitByCarStart2 = 125,
	eAnimType_HitByCarStart3 = 126,
	eAnimType_HitByCarEnd = 127,
	eAnimType_GetUp = 128,
	eAnimType_LandHigh = 129,
	eAnimType_LandLow = 130,
	eAnimType_DryOff = 131,
	eAnimType_Shuffle = 132,
	eAnimType_OpenDoor = 133,
	eAnimType_CloseDoor = 134,
	eAnimType_Enter = 135,
	eAnimType_Hijack = 136,
	eAnimType_MountLeft = 137,
	eAnimType_MountRight = 138,
	eAnimType_BikeLeftPickup = 139,
	eAnimType_BikeLeftPreMount = 140,
	eAnimType_BikeLeftPushup = 141,
	eAnimType_BikeLeftPullup = 142,
	eAnimType_BikeRightPickup = 143,
	eAnimType_BikeRightPreMount = 144,
	eAnimType_BikeRightPushup = 145,
	eAnimType_BikeRightPullup = 146,
	eAnimType_Exit = 147,
	eAnimType_ExitCloseDoor = 148,
	eAnimType_ExitNoDoor = 149,
	eAnimType_Escape = 150,
	eAnimType_ShovedDeadBegin = 151,
	eAnimType_ShovedDead = 152,
	eAnimType_ShovedStartBegin = 153,
	eAnimType_ShovedStart = 154,
	eAnimType_ShovedPulled = 155,
	eAnimType_ShovedPushed = 156,
	eAnimType_DisMountLeft = 157,
	eAnimType_DisMountRight = 158,
	eAnimType_Bail = 159,
	eAnimType_BailLoop = 160,
	eAnimType_BikeBail = 161,
	eAnimType_BikeBailLeft = 162,
	eAnimType_BikeBailRight = 163,
	eAnimType_BikeOffCrash = 164,
	eAnimType_AirBail = 165,
	eAnimType_Tumble = 166,
	eAnimType_TumbleRight = 167,
	eAnimType_BikeTumble = 168,
	eAnimType_BikeDie = 169,
	eAnimType_GetUpBack = 170,
	eAnimType_BikeTumbleRight = 171,
	eAnimType_BikeHijack = 172,
	eAnimType_BikeHijackLeft = 173,
	eAnimType_BikeHijackRight = 174,
	eAnimType_BikeShovedLeft = 175,
	eAnimType_BikeShovedRight = 176,
	eAnimType_DisEmbark = 177,
	eAnimType_FootDownLeft = 178,
	eAnimType_FootDownRight = 179,
	eAnimType_FootDownLeftPose = 180,
	eAnimType_FootDownRightPose = 181,
	eAnimType_SteerSlowReverse = 182,
	eAnimType_SteerSlowReverseSteer = 183,
	eAnimType_Reload = 184,
	eAnimType_FlappingHair = 185,
	eAnimType_SteerSlow = 186,
	eAnimType_SteerFast = 187,
	eAnimType_LeanBackwardSteerLeft = 188,
	eAnimType_LeanBackwardSteerFast = 189,
	eAnimType_LeanBackwardSteerRight = 190,
	eAnimType_LeanForwardSteerLeft = 191,
	eAnimType_LeanForwardSteerFast = 192,
	eAnimType_LeanForwardSteerRight = 193,
	eAnimType_Seated = 194,
	eAnimType_SeatedBreathing = 195,
	eAnimType_Steer = 196,
	eAnimType_SteerBreathing = 197,
	eAnimType_SteerForwards = 198,
	eAnimType_SteerReverse = 199,
	eAnimType_SteerForwardsReverse = 200,
	eAnimType_SteerDrawGun = 201,
	eAnimType_SteerHoldGun = 202,
	eAnimType_SteerHolsterGun = 203,
	eAnimType_SteerAimGun = 204,
	eAnimType_SteerFireRecoil = 205,
	eAnimType_SteerFireLeftRightForwards = 206,
	eAnimType_SteerFireUpDownForwards = 207,
	eAnimType_SteerFireLeftRightBackwards = 208,
	eAnimType_SteerFireUpDownBackwards = 209,
	eAnimType_Slump = 210,
	eAnimType_Shunt = 211,
	eAnimType_ShuntRear = 212,
	eAnimType_DieSlump = 213,
	eAnimType_DieFlop = 214,
	eAnimType_DrawGun = 215,
	eAnimType_AimHigh = 216,
	eAnimType_AimMed = 217,
	eAnimType_AimLow = 218,
	eAnimType_ChangeWeaponLeft = 219,
	eAnimType_ChangeWeaponRight = 220,
	eAnimType_ShootRecoil = 221,
	eAnimType_ShootRecoilRapid = 222,
	eAnimType_AimShunt = 223,
	eAnimType_AimShuntRear = 224,
	eAnimType_ShootLeftRecoil = 225,
	eAnimType_ShootLeftRecoilRapid = 226,
	eAnimType_ShootRightRecoil = 227,
	eAnimType_ShootRightRecoilRapid = 228,
	eAnimType_PassengerReloadLeft = 229,
	eAnimType_PassengerReloadRight = 230,
	eAnimType_DriverReloadLeft = 231,
	eAnimType_DriverReloadRight = 232,
	eAnimType_StandardPose = 233,
	eAnimType_DrawnGunPose = 234,
	eAnimType_Idle = 235,
	eAnimType_End = 236
};

enum eOnFootFullBodyMode {
	eOnFootFullBodyMode_NULLMode = 0,
	eOnFootFullBodyMode_IdleMode = 1,
	eOnFootFullBodyMode_DeadStartMode = 2,
	eOnFootFullBodyMode_DeadEndMode = 3,
	eOnFootFullBodyMode_DeadFinnishedMode = 4,
	eOnFootFullBodyMode_WalkMode = 5,
	eOnFootFullBodyMode_CrouchMode = 6,
	eOnFootFullBodyMode_CrouchBreathingMode = 7,
	eOnFootFullBodyMode_CrouchStandMode = 8,
	eOnFootFullBodyMode_CrouchWalkMode = 9,
	eOnFootFullBodyMode_CrouchTurnMode = 10,
	eOnFootFullBodyMode_StrafeStandMode = 11,
	eOnFootFullBodyMode_StrafeMode = 12,
	eOnFootFullBodyMode_EnterVehicleMode = 13,
	eOnFootFullBodyMode_EnterWalkMode = 14,
	eOnFootFullBodyMode_DrawWeaponMode = 15,
	eOnFootFullBodyMode_HolsterWeaponMode = 16,
	eOnFootFullBodyMode_ExitVehicleMode = 17,
	eOnFootFullBodyMode_BikeCrashWaitLandMode = 18,
	eOnFootFullBodyMode_BikeDieMode = 19,
	eOnFootFullBodyMode_BikeHijackMode = 20,
	eOnFootFullBodyMode_BikeHijackWaitLandMode = 21,
	eOnFootFullBodyMode_BailMode = 22,
	eOnFootFullBodyMode_BailFallMode = 23,
	eOnFootFullBodyMode_BailWaitLandMode = 24,
	eOnFootFullBodyMode_BailWaitTumbleMode = 25,
	eOnFootFullBodyMode_BailWaitGetUpMode = 26,
	eOnFootFullBodyMode_VerticalFallWaitLandMode = 27,
	eOnFootFullBodyMode_VerticalFallGetUpMode = 28,
	eOnFootFullBodyMode_SlideMode = 29,
	eOnFootFullBodyMode_HitByCarMode = 30,
	eOnFootFullBodyMode_HitByCar2Mode = 31,
	eOnFootFullBodyMode_HitByCarGetUpMode = 32,
	eOnFootFullBodyMode_MeleeMode = 33,
	eOnFootFullBodyMode_ReceiveMeleeMode = 34,
	eOnFootFullBodyMode_ReceiveMeleeStayDownMode = 35,
	eOnFootFullBodyMode_ReceiveMeleeGetUpMode = 36,
	eOnFootFullBodyMode_GetOutWayMode = 37,
	eOnFootFullBodyMode_ArrestedMode = 38,
	eOnFootFullBodyMode_PlayMissionAnimationMode = 39,
	eOnFootFullBodyMode_ExitMissionTruckMode = 40,
	eOnFootFullBodyMode_ExitMissionTruck2Mode = 41,
	eOnFootFullBodyMode_ExitMissionTruckWalkMode = 42,
	eOnFootFullBodyMode_DryOffMode = 43,
	eOnFootFullBodyMode_MAX = 44
};

enum eOnFootOverlayRequests {
	eOnFootOverlayRequests_None = 0,
	eOnFootOverlayRequests_Idle = 1,
	eOnFootOverlayRequests_CrouchHold = 2,
	eOnFootOverlayRequests_WalkHold = 3,
	eOnFootOverlayRequests_Aim = 4,
	eOnFootOverlayRequests_StationaryVerticalAim = 5,
	eOnFootOverlayRequests_StrafeVerticalAim = 6,
	eOnFootOverlayRequests_CockShotgunAfterShoot = 7,
	eOnFootOverlayRequests_IdleAnimation = 8
};

enum eOnFootOverlayMode {
	eOnFootOverlayMode_NULLMode = 0,
	eOnFootOverlayMode_IdleMode = 1,
	eOnFootOverlayMode_CrouchHoldMode = 2,
	eOnFootOverlayMode_CrouchAimMode = 3,
	eOnFootOverlayMode_CrouchWalkAimMode = 4,
	eOnFootOverlayMode_WalkHoldMode = 5,
	eOnFootOverlayMode_WalkAimMode = 6,
	eOnFootOverlayMode_StationaryVerticalAimMode = 7,
	eOnFootOverlayMode_StrafeVerticalAimMode = 8,
	eOnFootOverlayMode_ReloadShotGunMode = 9,
	eOnFootOverlayMode_CockShotGunMode = 10,
	eOnFootOverlayMode_CockShotGunAfterShootMode = 11,
	eOnFootOverlayMode_CockShotGunAfterShoot2Mode = 12,
	eOnFootOverlayMode_IdleAnimationMode = 13,
	eOnFootOverlayMode_DeadMode = 14
};

enum eVerticalAimType {
	eVerticalAimType_StrafingQ1 = 0,
	eVerticalAimType_StrafingQ2 = 1,
	eVerticalAimType_StrafingQ3 = 2,
	eVerticalAimType_StrafingQ4 = 3,
	eVerticalAimType_StationaryUp = 4,
	eVerticalAimType_StationaryDown = 5,
	eVerticalAimType_None = 6
};

struct OnFootStateMachine {
private:
	CharacterData *m_data;
	CCharacter *m_character;
	eOnFootFullBodyMode m_fullBodyMode;
	eOnFootOverlayMode m_overlayMode;
	eOnFootOverlayMode m_overlayReturnMode;
	eOnFootOverlayRequests m_overlayRequests;
	float m_blends[4];
	eAnimType m_animsArray[5];
	int m_animArrayIndex;
	int m_animEnterExitArrayIndex;
	float m_doorPosition;
	ePartSubType m_doorPart;
	EEnterExitVehicleReason m_eReason;
	float m_desiredCurrentWalkSpeed;
	float m_actualCurrentWalkSpeed;
	eVerticalAimType m_currentSector;
	eVerticalAimType m_verticalAimType;
	CAutoPtr<IWeapon,int> m_copyOfRequestedDrawWeapon;
	CAutoPtr<CCharacter,int> m_characterToTakeOver;
	int m_overlayIsBusyTimer;
	eWeaponAnimType m_idleWeaponAnimType;
	int m_isShootingTimer;
	int m_isReloadingTimer;
	int m_isBailingTumblingTimer;
	float m_groundHeight;
	float m_bailDamage;
	float m_walkSpeed;
	float m_runSpeed;
	float m_dashSpeed;
	float m_strafeSpeed;
	float m_crouchBlend;
	float m_currentVerticalBlend;
	float m_bodySnatchersCheatCounter;
	int m_additiveTimer;
	int m_lastHitAnimIndexPlayed;
	EVehicleDoor m_requestedDoor;
	float m_walkSpeedMultiplier;
	float m_filteredAmountOfLean;
	char m_steepCounter;
	bool m_stopReloadingShotgun;
	bool m_releasedShootTrigger;
	bool m_ignoreDoor;
	bool m_walkToRunBlending;
	bool m_runToWalkBlending;
	bool m_flying;
	bool m_rememberToShoot;
	bool m_rememberCheckTarget;
	bool m_autoOverlaySlotBlendToOne;
	bool m_groundFound;
	bool m_bEnterExitIsBike;
	int m_timer0;
	MAv4 m_vector0;
	int m_overlayTimer;
	
public:
	OnFootStateMachine& operator=();
	OnFootStateMachine();
	OnFootStateMachine();
	OnFootStateMachine(OnFootStateMachine*, int, void);
	void Initialise(CCharacter *character, CharacterData *data);
	void Step(CCharacter *character, CharacterData *data);
	void Release();
	eAnimType& GetFullBodyAnimType();
	void ExitedVehicle(MAm4 *pExitM);
	void ReadyToExitVehicle();
	eOnFootFullBodyMode GetFullBodyMode();
	void EnterVehicleImmediate();
	void ExitVehicleDetach(CharacterData *m_data, CCharacter *m_character, EDetails_OutOfVehicle exitDetails);
	bool IsCrouching();
	bool IsStrafing();
	bool IsShooting();
	bool IsReloading();
	bool IsWeaponRequested();
	bool IsBallistic();
	bool IsRecovering();
	bool IsMeleed();
	bool IsLyingDown();
	bool CanMelee();
	eCrouchState GetCrouchState();
	float GetWalkSpeed();
	float GetRunSpeed();
	float GetDashSpeed();
	float GetStrafeSpeed();
	bool IsMeleeing();
	bool IsBailing();
	bool IsTumbling();
	bool IsFalling();
	bool IsHitByCar();
	bool NeedToStepCharacter();
	CAutoPtr<IVehicle,int> StandingOnVehicle();
	bool IsFlying();
	bool IsOnFloor();
	bool IsHolstering();
	bool IsExitingMissionVehicle();
	bool IsEnterExitVehicleStationary(CAutoPtr<IVehicle,int> piVehicle);
	bool IsEnterVehiclePositionAvailable(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door);
	bool EnterExitVehicleAbort(MAv4 abortVelocity, bool bState);
	void ForceIdleMode();
	MAv4 GetDesiredWalkVelocity();
	bool HitBySomething(MAv4ref relativeVel, MAv4 *relativePos, PHobject *car, bool explosion);
	void HasBeenNormalised(MAv4 displacement);
	void SetGroundInfo(GroundInfo &ground_info);
	EVehicleDoor GetRequestedVehicleDoor();
	float GetGroundHeight();
	bool IsSliding();
private:
	static void ExitVehicleDetach(/* parameters unknown */);
	static void ExitVehicleDone(/* parameters unknown */);
	static void ExitAnimationDetach(/* parameters unknown */);
	void StepFullBodyMode();
	void StepOverlayMode();
	void StepAdditiveAnim();
	void SetMode(eOnFootFullBodyMode m);
	void SetOverlayMode(eOnFootOverlayMode m);
	void SetOverlayReturnMode(eOnFootOverlayMode m);
	float PlayOverlayAnim(eAnimType anim, bool terminal, bool useBlendInTime);
	void PlayFullBodyClip(HAnimClip clip, eAnimType anim);
	void PlayFullBodyAnim(eAnimType anim, bool bUseBlendTime);
	float PlayAdditiveAnim(eAnimType anim);
	float PlayTurnAdditiveAnim(eAnimType anim);
	void SetVelocityFromAnim(bool bWorld, bool bForward);
	void SetRotationFromAnim();
	void ApplyRotationFromAnim();
	void SetVelocityFromAnimWithOffset(MAv4ref v4Offset, bool bWorld, bool bForward);
	void StepAutoOverlaySlotBlendToOne();
	void SetupGetInBike(MAv4 &v4AnimationOffset, bool bIsUpsideDownBike);
	void SetupGetInUprightBike(MAv4 &v4AnimationOffset, eAnimType animType);
	void SetupGetInCar();
	void SetupGetInUprightCar(MAv4 &v4AnimationOffset, EVehicleDoor door, eAnimType animType, eAnimType followAnimType);
	void CloseDoor(CAutoPtr<IVehicle,int> piVehicle, ePartSubType doorPart, bool bHintClosed);
	void OpenDoor(EVehicleDoor door);
	void HandleVehicleEvents(uint32 events);
	void HandleBikeCloseDoorEvent();
	void HandleBikeOpenDoorEvent();
	void HandleEvents();
	void KickOutPreviousDriver(bool bDoorOpen);
	void OpenDoor();
	void CheckAimWeapon();
	void SetRememberToShootIfRequired();
	void CheckRemeberToShootWeapon();
	void CheckShootWeapon();
	bool CheckToDoMeleeAttack();
	bool CheckMeleeRequested(bool doMeleeMessage);
	void ConvertWalkSpeedToBlendsCoefsAndSetVel(float crouchBlend);
	bool SetupGetOutCar(MAm4 &m, eAnimType &setupAnimType);
	void SetupGetOutBike();
	void SetupGetOutUprightCar();
	void SetupAnimatedGetOutUprightCar(MAv4 &v4AnimationOffset, MAv4ref endPos, EVehicleDoor door, eAnimType animType, eAnimType offsetAnimType, bool bFollow);
	void SetupAnimatedGetOutShuffle(MAv4 &v4AnimationOffset, MAv4ref endPos, EVehicleDoor startDoor, EVehicleDoor endDoor, eAnimType shuffleAnimType, bool bShuffleIsRightToLeft);
	void SetupGetOutOnSideCar();
	eAnimType SetupGetOutInvertedCar(MAm4 &m);
	void DoStrafe();
	eVerticalAimType TrySector(eVerticalAimType sector, float angle, float &blend);
	void PlaySectorAnims(int sector);
	void StepLeanIntoTurn();
	bool TurnTowardsVector(MAv4ref normalisedDestinationVector, float turnRate);
	void ApplyFrictionAndGravityToVel(float scaleFriction);
	bool CharacterShouldReceiveMelee(CCharacter *other);
	bool CheckForOverlayDrawReloadHolster(eOnFootOverlayMode returnMode, bool longReloadBlendOut);
	bool StepOverlayIsBusy();
	void SetupForWalk(float startSpeed);
	void ForceMatrixUpright();
	float GetAnimSpeed(eAnimType anim);
	bool CheckForMovement();
	void PlayWalkAimAnims();
	void PlayStationaryVerticalAimAnimsAndBlend(bool useBlendInTime);
	void PlayStrafeVerticalAimAnimsAndBlend(bool useBlendInTime);
	void FaceTarget();
	bool IsVehicleEntranceOrExit();
	bool CancelVehicleEntranceOrExit();
	void PushPlayerOffLedge();
	int CastMiniRay(float &totalHeight, bool &steep, float xOffset, float zOffset);
	bool ReallyWantToFall(GroundInfo &ground_info);
	bool OkayToSnapToGround(GroundInfo &ground_info);
	void PlayerFallingCheckGround(GroundInfo &ground_info);
	bool PlayerDontWalkOffEdgeOfWorld(GroundInfo &ground_info);
	bool IsBigSlope(MAv4ref floorNormal);
	void SetPitchToTarget();
	void InitialiseToBackOfTruck();
	void EnterExitCloseDoor(CAutoPtr<IVehicle,int> piVehicle, ePartSubType doorPart);
	void KillScaredAnims();
	void ForceUpright();
	void SetIdleMode(bool bReset);
	void IdleMode();
	void SetDeadMode();
	void DeadStartMode();
	void DeadEndMode();
	void SetStayDeadMode();
	void DeadFinnishedMode();
	void SetWalkMode(float startSpeed, bool sync);
	void WalkMode();
	void SetCrouchMode();
	void CrouchMode();
	void CrouchBreathingMode();
	void CrouchStandMode();
	void CrouchWalkMode();
	void CrouchTurnMode();
	void SetStrafeStandMode();
	void StrafeStandMode();
	void SetStrafeMode(bool sync);
	void StrafeMode();
	void SetEnterVehicleMode();
	void EnterVehicleMode();
	void EnterWalkMode();
	void SetDrawWeaponMode();
	void DrawWeaponMode();
	void SetHolsterWeaponMode();
	void HolsterWeaponMode();
	void SetExitVehicleMode();
	void ExitVehicleMode();
	void SetBikeCrashedMode();
	void BikeCrashWaitLandMode();
	void SetBikeDieMode();
	void BikeDieMode();
	void SetBikeHijackMode();
	void BikeHijackMode();
	void BikeHijackWaitLandMode();
	void SetBailMode();
	void BailMode();
	void SetBailFallMode();
	void BailFallMode();
	void SetBailVerticalMode(MAv4ref vel, bool bBounce);
	void BailWaitLandMode();
	void BailWaitTumbleMode();
	void BailWaitGetUpMode();
	bool IsBailFrozen(int &bailtimer);
	void SetVerticalFallMode(bool landHigh, bool novelocity);
	void VerticalFallWaitLandMode();
	void VerticalFallGetUpMode();
	void SetSlideMode();
	void SlideMode();
	void SetHitByCarMode(MAv4ref relativeVel, MAv4 *relativePos, PHobject *car);
	void HitByCarMode();
	void HitByCar2Mode();
	void HitByCarGetUpMode();
	void SetMeleeMode();
	void MeleeMode();
	void SetReceiveMeleeMode();
	void ReceiveMeleeMode();
	void ReceiveMeleeStayDownMode();
	void ReceiveMeleeGetUpMode();
	void SetGetOutWayMode();
	void GetOutWayMode();
	void SetArrestedMode();
	void ArrestedMode();
	void SetPlayMissionAnimationMode();
	void PlayMissionAnimationMode();
	void SetExitMissionTruckMode();
	void ExitMissionTruckMode();
	void ExitMissionTruck2Mode();
	void ExitMissionTruckWalkMode();
	void SetDryOffMode();
	void DryOffMode();
	void SetIdleOverlayMode();
	void IdleOverlayMode();
	void SetCrouchHoldOverlayMode();
	void CrouchHoldOverlayMode();
	void SetCrouchAimOverlayMode();
	void CrouchAimOverlayMode();
	void SetCrouchWalkAimOverlayMode();
	void CrouchWalkAimOverlayMode();
	void SetWalkHoldOverlayMode();
	void WalkHoldOverlayMode();
	void SetWalkAimOverlayMode();
	void WalkAimOverlayMode();
	void SetStationaryVerticalAimOverlayMode();
	void StationaryVerticalAimOverlayMode();
	void SetStrafeVerticalAimOverlayMode();
	void StrafeVerticalAimOverlayMode();
	void SetReloadShotGunOverlayMode(eOnFootOverlayMode returnMode);
	void ReloadShotGunOverlayMode();
	void CockShotGunOverlayMode();
	void SetCockShotGunAfterShootOverlayMode(eOnFootOverlayMode returnMode);
	void CockShotGunAfterShootOverlayMode();
	void CockShotGunAfterShootOverlay2Mode();
	void SetIdleAnimationOverlayMode();
	void IdleAnimationOverlayMode();
	void SetDeadOverlayMode();
	void DeadOverlayMode();
};

struct GroundInfo {
	bool m_ground_found;
	MAreal m_floor_position;
	MAv4 m_floor_normal;
	MAv4 m_floor_velocity;
	MAv4 m_floor_ang_velocity;
	PHobject *m_floor_object;
	MAreal m_water_intercept;
	MAv4 m_relative_position;
	MAv4 m_relative_velocity;
	int m_material;
};

extern MAreal g_fVehicleIsStationarySpeedWeight;
extern float g_fOnSideCarRotYDegrees;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type wipe::fade_from_colour virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern float g_AverageSlideVel;
extern float g_PrevHeight;
extern int g_SlideTimer;
extern int g_PlayerFallTimer;
extern int g_PlayerMeleedTimer;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent);
void wipe::fade_from_colour::~fade_from_colour(int __in_chrg);
void OnFootStateMachine::~OnFootStateMachine(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_OnFootStateMachine.cppiLaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_ONFOOTSTATEMACHINE_H
