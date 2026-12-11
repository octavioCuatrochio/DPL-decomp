// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_INCARSTATEMACHINE_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_INCARSTATEMACHINE_H

typedef int MAint;

struct IQueryHandling : IInterface {
	IQueryHandling& operator=();
	IQueryHandling();
	IQueryHandling();
	/* vtable[1] */ virtual IQueryHandling(IQueryHandling*, int, void);
	/* vtable[2] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual MAm4 GetMatrix();
	/* vtable[4] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAq GetOrientation();
	/* vtable[6] */ virtual MAreal GetHeading();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[9] */ virtual bool GetHandbrakeState();
	/* vtable[10] */ virtual MAreal GetRPM();
	/* vtable[11] */ virtual MAreal GetEngineLoad();
	/* vtable[12] */ virtual MAreal IsSkidding();
	/* vtable[13] */ virtual bool IsLeftDoorOpen();
	/* vtable[14] */ virtual bool IsRightDoorOpen();
	/* vtable[15] */ virtual bool IsBraking();
	/* vtable[16] */ virtual bool IsEngineRunning();
	/* vtable[17] */ virtual bool IsReversing();
	/* vtable[18] */ virtual int32 GetSurfaceUnderWheel();
	/* vtable[19] */ virtual bool IsSunk();
	/* vtable[20] */ virtual bool IsStopped();
	/* vtable[21] */ virtual eBikeState BikeGetState();
	/* vtable[22] */ virtual bool GetBikeRiderData();
	/* vtable[23] */ virtual eBikeMovementState BikeGetMovementState();
	/* vtable[24] */ virtual MAreal GetRearWheelSpeed();
	/* vtable[25] */ virtual MAreal GetFrontWheelSpeed();
	/* vtable[26] */ virtual void GetWheelDrawOffsets();
	/* vtable[27] */ virtual MAreal GetWheelDrawAngle();
	/* vtable[28] */ virtual MAreal GetWheelAngle();
	/* vtable[29] */ virtual void GetWheelSuspensionCompressions();
	/* vtable[30] */ virtual bool GetWheelContactFrame();
	/* vtable[31] */ virtual void GetAllWheelContactFrames();
	/* vtable[32] */ virtual void DonateWheelSuspensionCompressions();
	/* vtable[33] */ virtual void ActivateDirectPositioningWithSuspensionMode();
	/* vtable[34] */ virtual float GetUpdateFraction();
	/* vtable[35] */ virtual float GetUpdateRate();
	/* vtable[36] */ virtual bool IsOverWater();
};

typedef unsigned int MAuint;

enum eCharacterOrientation {
	eCharacterOrientation_Bad = -2,
	eCharacterOrientation_Undef = -1,
	eCharacterOrientation_None = 0,
	eCharacterOrientation_Upright = 1,
	eCharacterOrientation_Inverted = 2,
	eCharacterOrientation_OnSide = 3,
	eCharacterOrientation_Tilted = 4
};

enum eMode {
	eMode_None = 0,
	eMode_Idle = 1,
	eMode_Drive = 2,
	eMode_Mission = 3,
	eMode_DrawWeapon = 4,
	eMode_HolsterWeapon = 5,
	eMode_ReloadWeapon = 6,
	eMode_Death = 7,
	eMode_Dead = 8,
	eMode_End = 9
};

enum eOverlayMode {
	eOverlayMode_None = 0,
	eOverlayMode_Idle = 1,
	eOverlayMode_Mission = 2,
	eOverlayMode_CloseDoor = 3,
	eOverlayMode_Shunt = 4,
	eOverlayMode_AimWeapon = 5,
	eOverlayMode_TargetWeapon = 6,
	eOverlayMode_ShootWeapon = 7,
	eOverlayMode_SwapWeapon = 8,
	eOverlayMode_ReloadWeapon = 9,
	eOverlayMode_End = 10
};

enum eAdditiveMode {
	eAdditiveMode_None = 0,
	eAdditiveMode_Breathe = 1,
	eAdditiveMode_Recoil = 2,
	eAdditiveMode_End = 3
};

struct InCarStateMachine {
private:
	static MAint s_fullSlot;
	static MAint s_overlaySlot;
	static MAint s_additiveSlot;
	static MAint s_breatheAdditiveSlot;
	static MAint s_nAdditiveSlots;
	static MAuint s_nAdditiveModes;
	static MAint s_nAdditiveAnims;
	eMode m_mode;
	eOverlayMode m_overlayMode;
	eAdditiveMode m_additiveMode[2];
	bool m_bOnBike;
	MAv4 m_v4Vel;
	MAv4 m_v4PrevVel;
	MAv4 m_v4Accel;
	MAreal m_doorAngle;
	ePartSubType m_doorPart;
	bool m_bWeaponTimerOn;
	bool m_bTimerOn;
	MAreal m_fTimerTarget;
	MAreal m_fTimer;
	bool m_bOverlayTimerOn;
	MAreal m_fOverlayTimerTarget;
	MAreal m_fOverlayTimer;
	bool m_bAdditiveTimerOn;
	MAreal m_fAdditiveTimerTarget;
	MAreal m_fAdditiveTimer;
	MAreal m_fSeed;
	bool m_bdoorTimerOn;
	MAreal m_fdoorTimerTarget;
	MAreal m_fdoorTimer;
	bool m_bCloseDoorOn;
	bool m_bCloseDoorRequested;
	bool m_bSmashWindow;
	bool m_bReload;
	CAutoPtr<IWeapon,int> m_nextWeapon;
	CharacterData *m_data;
	CCharacter *m_character;
	MAv2 m_vAimMinBound;
	MAv2 m_vAimMaxBound;
	
public:
	InCarStateMachine& operator=();
	InCarStateMachine();
	InCarStateMachine();
	InCarStateMachine(InCarStateMachine*, int, void);
	void Initialise(CCharacter *character, CharacterData *data);
	void Step(CCharacter *character, CharacterData *data, MAreal dt);
	void Release();
	bool NeedToStepCharacter();
	void ExitVehicleImmediate(EVehicleDoor exitDoor, eCharacterOrientation exitOrientation, MAm4 *pExitM);
	void EnteredVehicle(bool bCloseDoor, bool bNoWeapon);
	bool IsShooting();
	bool IsStrafing();
	bool IsAiming();
	bool IsWeaponDrawn(bool bWait);
	bool IsWeaponRequested();
	bool IsReloading();
	bool IsReloadRequested();
	bool IsHolstering();
	bool CanTargetPosition(MAm4 &m, MAv4ref position, MAv4ref offset, bool bState);
	bool CanTargetDirection(MAm4 &m, MAv4ref direction, bool bState);
private:
	void ExitVehicle();
	void StepWeapon();
	void PlayBindPoseAnim();
	void PlayFullBodyAnim(eAnimType anim, bool bReset);
	void PlayFullBodyAnimAtAlpha(eAnimType anim, MAreal alpha, MAreal blendDuration);
	void StopFullBodyAnim();
	void ResetFullBodyAnim();
	void PlayOverlayAnim(eAnimType anim, bool bTerminal, MAreal fBlendOut, MAreal fSpeed, MAreal fStart);
	void PlayOverlayAnimAtAlpha(eAnimType anim, MAreal alpha);
	void StopOverlayAnim();
	MAreal ResetOverlayAnim();
	MAreal PlayAdditiveAnim(eAnimType anim, bool bTerminal, MAint additiveSlot, MAreal fSpeed, MAreal fStart);
	void StopAdditiveAnim(MAint additiveSlot);
	void ResetAdditiveAnim();
	MAreal PlayBreatheAdditiveAnim(eAnimType anim, bool bTerminal, MAint additiveSlot, MAreal fSpeed, MAreal fStart);
	void StopBreatheAdditiveAnim(MAint additiveSlot);
	void ResetBreatheAdditiveAnim();
	void SetMode(eMode m);
	void SetOverlayMode(eOverlayMode m, bool bTimerReset);
	void SetAdditiveMode(eAdditiveMode m, MAint additiveMode);
	void ResetAdditiveModes();
	void StepMode(eMode m);
	void StepOverlayMode(eOverlayMode o);
	void StepAdditiveMode(eAdditiveMode a, MAint additiveMode);
	void StepAdditiveModes();
	bool CloseDoor(EVehicleDoor door);
	void SetCloseDoorMode(bool bEnforce);
	void CloseDoorMode();
	void SetIdleMode(bool bReset);
	void IdleMode();
	void SetOverlayIdleMode();
	void OverlayIdleMode();
	void SetOverlayShuntMode(MAreal fAnimSpeed, bool bAiming);
	void OverlayShuntMode();
	void SetDriveMode(bool bReset);
	void DriveMode();
	void SetBreatheMode();
	void ResetBreatheMode(bool bFull);
	void BreatheMode();
	void ShootWeapon();
	void ShootWeaponMode();
	void AimWeapon();
	void AimWeaponMode();
	void DrawWeapon();
	void DrawWeaponMode();
	void HoldWeapon();
	void HoldWeaponMode();
	void HolsterWeapon();
	void HolsterWeaponMode();
	void TargetWeapon();
	void TargetWeaponMode();
	void SwapWeapon();
	void SwapWeaponMode();
	void ReloadWeapon();
	void ReloadWeaponMode();
	void Die();
	void DeathMode();
	void DeadMode();
	void SetMissionMode();
	void MissionMode();
	void SetOverlayMissionMode();
	void OverlayMissionMode();
	Id GetIDForAnim(eAnimType animType, bool overlay);
	bool CanDrawWeapon();
	bool CanTargetWeapon();
	bool CanUseWeapon();
	void CancelDrawWeapon();
	void CancelAimWeapon();
	void CancelTargetWeapon();
	void CancelBikeLean();
	void CancelBikeReverse();
	bool IsWeaponChanging();
	void ResetTargetWeapon();
	void ResetTimer();
	void ResetOverlayTimer();
	void ResetAdditiveTimer();
	void ResetDoorTimer();
	void SetDoorTimer(MAreal fTimerTarget);
	void HandleEvents();
	void SmashWindow(bool bDoor);
	bool IsCrashAcceleration(MAreal &fCrash, CAutoPtr<const IQueryHandling,int> piQH, bool bAiming);
	void LockDoor();
	void UnlockDoor();
	void CloseAllDoors(bool bIgnoreSeatDoor, bool bIgnoreDoorState);
public:
	EVehicleDoor ExitVehicleGetDoor(MAv4 &vExitUp, MAv4 &vExitHeading, MAv4 &vExitEnd, eCharacterOrientation &orientType, MAv4 &vVehicleUp);
private:
	bool SeatVacant(EVehicleDoor door);
	bool ExitVehicleDoorGetUpRelative(CAutoPtr<const IVehicle,int> piVehicle, EVehicleDoor door, MAv4 &vVehicleUp);
	bool ExitVehicleDoorGetFloor(CAutoPtr<const IVehicle,int> piVehicle, EVehicleDoor door, MAv4ref vUp, MAv4ref vVehicleUp, MAreal fExitRelativeHeading, MAv4 *pvExitUp, MAv4 *pvExitHeading, MAv4 *pvExitEnd);
	void GetBikeLeanClipBlends();
	MAreal GetClipTimeFromDirection(MAm4 &m, MAv4ref dir);
	MAreal GetClipTimeFromTarget(MAm4 &m, MAv4ref target, MAv4ref off);
	MAreal GetClipBlendFromDirection(MAm4 &m, MAv4ref dir);
	MAreal GetClipBlendFromTarget(MAm4 &m, MAv4ref target, MAv4ref off);
	void GetSpecificClipBlendAndTime(MAreal &fBlend, MAreal &fTime);
};

struct CAutoPtr<const IQueryHandling,int> {
	IQueryHandling *m_pPointer;
	
	CAutoPtr<const IQueryHandling,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IQueryHandling,int>& operator=();
	IQueryHandling* operator->();
	IQueryHandling* operator IQueryHandling *();
	bool operator<();
};

extern MAreal g_fMaxAimTime;
extern MAreal g_fMaxDrawTime;
extern MAreal g_fMaxDoorTime;
extern MAreal g_fMinAimPitchAngle;
extern MAreal g_fMaxAimPitchAngle;
extern MAreal g_fZeroAimHeadTime;
extern MAint InCarStateMachine::s_fullSlot;
extern MAint InCarStateMachine::s_overlaySlot;
extern MAint InCarStateMachine::s_additiveSlot;
extern MAint InCarStateMachine::s_breatheAdditiveSlot;
extern MAint InCarStateMachine::s_nAdditiveSlots;
extern MAuint InCarStateMachine::s_nAdditiveModes;
extern MAint InCarStateMachine::s_nAdditiveAnims;
extern MAreal g_fInCarExitAngle;
extern MAreal g_fInCarExitVehicleCollisionRadiusEpsilon;
extern MAreal g_fInCarStateMachineMaxExitAngularVelocityDegrees;
extern MAreal g_fInCarStateMachineShuntG;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void InCarStateMachine::~InCarStateMachine(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_InCarStateMachine.cppBDaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_INCARSTATEMACHINE_H
