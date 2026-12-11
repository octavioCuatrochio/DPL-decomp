// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTER_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTER_H

// warning: multiple differing types with the same name (size not equal)
union _m_Matrix {
	long long int col[3];
	float f[3][4];
};

struct MAm3 {
private:
	_m_Matrix m_Matrix;
	
public:
	MAm3& operator=(MAq &q);
	MAm3();
	static MAm3 construct(/* parameters unknown */);
	static MAm3 construct(/* parameters unknown */);
	static MAm3 construct(/* parameters unknown */);
	static MAm3 construct(/* parameters unknown */);
	MAm3();
	MAm3();
	MAm3();
	MAm3();
	void setId();
	void setYRotation();
	MAv3& operator[]();
	MAv3 operator[]();
	void setZero();
	void setColumns();
	bool isOrthonormal();
	bool isOrthonormal();
	bool approxEqual();
	MAv3 multiplyRowV3();
	void cross();
	void getTranspose();
	MAreal determinant();
	void getInverse(MAm3 &rhs);
	void multiplyColumns();
	MAm3 operator*();
	MAm3& operator*=(MAm3 &rhs);
	MAm3 operator+();
	MAm3& operator+=(MAm3 &rhs);
	MAm3 operator-();
	MAm3& operator-=();
	MAm3 operator*();
	MAm3& operator*=();
	MAv3 operator*();
	MAm3& operator=();
};

enum EEnterExitVehicleReason {
	eChangeVehicle_Undef = -2,
	eChangeVehicle_None = -1,
	eChangeVehicle_OnOwnAccord = 0,
	eChangeVehicle_ForcedExit = 1,
	eChangeVehicle_Purloining = 2,
	eChangeVehicle_Purloin_DeadMansVehicle = 3,
	eChangeVehicle_Crashed = 4,
	eChangeVehicle_Bail = 5,
	eChangeVehicle_DieOffBike = 6,
	eChangeVehicle_Teleport = 7
};

struct SafeArea {
	float m_MaxX;
	float m_MaxZ;
	float m_MinX;
	float m_MinZ;
	
	SafeArea& operator=();
	SafeArea();
	SafeArea();
	void Reset();
	void Set();
	void ClipTo();
	bool Change();
};

struct BPObjectPair {
	PHbaseObj *m_objA;
	union {
		PHbaseObj *m_objB;
		PHstaticObject *m_objB_static;
	};
	BPRegion *m_region;
	PHushort m_pairFlags;
	PHushort m_collision_delay;
	
	BPObjectPair& operator=();
	BPObjectPair();
	BPObjectPair();
	void SetObjectA();
	void SetObjectB_PH();
	void SetObjectB_GEO();
	void SetObjectB_STATIC();
	bool ObjectBIsStatic();
	bool ObjectBIsSmashable();
};

struct BPPairListElement {
	BPObjectPair m_Pairs[32];
};

struct BPPairList {
	BPPairListElement *m_Elements[16];
	
	BPPairList& operator=();
	BPPairList();
	BPPairList();
	void ResetFrom();
	BPObjectPair* pair();
};

// warning: multiple differing types with the same name (type name not equal)
struct BPOverlapNode {
private:
	BPRegion *m_Region;
	MAint m_Index;
	
public:
	BPOverlapNode& operator=();
	BPOverlapNode();
	BPOverlapNode();
	BPOverlapNode();
	BPRegion* Region();
	MAint Index();
};

// warning: multiple differing types with the same name (type name not equal)
typedef struct {
private:
	MAint m_HighestActiveLevel;
	int m_LowestParentAtThisLevel[16];
	BPOverlapNode m_NodeArray[192];
	int m_FirstFreeNodeAtLevel[16];
	BPPairList m_OverlapArray;
	int m_FirstFreeOverlapAtLevel[16];
	SafeArea SafeAreaAtLevel[17];
	MAint m_LastResetRegisterCounter;
	
public:
	BPStaticOverlaps& operator=();
	BPStaticOverlaps();
	BPStaticOverlaps();
	BPStaticOverlaps(BPStaticOverlaps*, int, void);
	void Reset();
	void ResetLevel();
	MAint HighestActiveLevel();
	BPRegion* RegionForNode();
	MAint NodeIndexForNode();
	void AddSafeArea();
	void AddNode();
	void SetParentLevel();
	void AddPair();
	MAint FirstNodeAtLevel();
	bool ChangeAtLevel();
	MAint GetOverlapLimit();
	BPObjectPair GetOverlapPair();
	MAint PreviousActiveLevel();
	MAint LowestLevelThatContributedTo();
	bool GetPair();
	MAint GetResetCounter();
	bool IsUpToDate();
} BPStaticOverlaps;

enum eCrouchState {
	eCrouchState_notCrouched = 0,
	eCrouchState_crouching = 1,
	eCrouchState_uncrouching = 2,
	eCrouchState_crouched = 3
};

enum EnumAnimCondition {
	eACond_Undef = -2,
	eACond_Invalid = -1,
	eACond_None = 0,
	eACond_Floor = 1,
	eACond_Crouch = 2,
	eACond_Jumping = 3,
	eACond_Sitting = 4,
	eACond_Frozen = 5,
	eACond_End = 6,
	eACond_Bad = -1,
	eACond_Default = 1
};

typedef EnumAnimCondition eAnimCondition;

enum eAnimState {
	eAState_Undef = -2,
	eAState_Invalid = -1,
	eAState_None = 0,
	eAState_Idle = 1,
	eAState_Drive = 2,
	eAState_Dead = 3,
	eAState_End = 4,
	eAState_Bad = -1,
	eAState_Default = 1
};

enum ECharacterRoles {
	eCharacterRole_Player = 0,
	eCharacterRole_Cop = 1,
	eCharacterRole_Goon = 2,
	eCharacterRole_Civilian = 3,
	eCharacterRole_MissionBased = 4,
	eCharacterRole_Network = 5,
	eCharacterRole_End = 6
};

struct CAutoPtr<IWeapon,int> {
	IWeapon *m_pPointer;
	
	CAutoPtr<IWeapon,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IWeapon,int>& operator=();
	IWeapon* operator->();
	IWeapon* operator IWeapon *();
	bool operator<();
};

struct CAutoPtr<const IGetMatrix,int> {
	IGetMatrix *m_pPointer;
	
	CAutoPtr<const IGetMatrix,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IGetMatrix,int>& operator=();
	IGetMatrix* operator->();
	IGetMatrix* operator IGetMatrix *();
	bool operator<();
};

struct ICharacterObserver : IInterface {
	ICharacterObserver& operator=();
	ICharacterObserver();
	ICharacterObserver();
	/* vtable[1] */ virtual ICharacterObserver(ICharacterObserver*, int, void);
	/* vtable[2] */ virtual void Notify();
};

enum eCharPositionType {
	eCharPositionType_Bad = -2,
	eCharPositionType_Undef = -1,
	eCharPositionType_None = 0,
	eCharPositionType_FrontLeft = 1,
	eCharPositionType_FrontRight = 2,
	eCharPositionType_RearLeft = 3,
	eCharPositionType_RearRight = 4,
	eCharPositionType_BackLeft = 5,
	eCharPositionType_BackRight = 6,
	eCharPositionType_End = 7,
	eCharPositionType_GenericPosition = 0,
	eCharPositionType_Driver = 1,
	eCharPositionType_Passenger = 2,
	eCharPositionType_Invalid = -2
};

struct CAutoPtr<const CTarget,int> {
	CTarget *m_pPointer;
	
	CAutoPtr<const CTarget,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CTarget,int>& operator=();
	CTarget* operator->();
	CTarget* operator CTarget *();
	bool operator<();
};

struct CharacterInterfaces : ICharacter {
};

struct CAutoPtr<ICharacterObserver,int> {
	ICharacterObserver *m_pPointer;
	
	CAutoPtr<ICharacterObserver,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICharacterObserver,int>& operator=();
	ICharacterObserver* operator->();
	ICharacterObserver* operator ICharacterObserver *();
	bool operator<();
};

struct ObserverNode {
	CAutoPtr<ICharacterObserver,int> m_observer;
	ObserverNode *m_next;
};

struct CharacterAnimationState {
	eAnimCondition m_condition;
	eAnimState m_state;
};

enum eStateMachine {
	eStateMachine_OnFoot = 0,
	eStateMachine_InCar = 1,
	eStateMachine_OnBike = 2
};

enum eSkinState {
	ESkinState_Loaded = 0,
	ESkinState_Unloading = 1,
	ESkinState_Unloaded = 2
};

struct sMissionAnimation {
	eMissionAnimationPlayingState m_state;
	uint32 m_requestedHashCode;
	bool m_requestedStartImmediately;
};

struct CharacterEntry {
	uint32 m_drive : 1;
	uint32 m_sit : 1;
};

struct CharacterData {
	MAm4 m_m4Matrix;
	MAm4 m_m4PreviousMatrix;
	MAq m_qlookfrom;
	MAq m_qlookanimfrom;
	MAq m_qlookidle;
	MAq m_qlookbindInv;
	CWeapon m_realWeapon;
	InCarStateMachine m_inCarStateMachine;
	OnFootStateMachine m_onFootStateMachine;
	OnBikeStateMachine m_onBikeStateMachine;
	sMissionAnimation m_missionAnimations[2][2];
	CLookAt m_lookat;
	CBullseye m_autoTargeter;
	CCharacterLineOfSight m_cLineOfSight;
	MAv4 m_requestedUp;
	MAv4 m_requestedHeading;
	MAv4 m_requestedCentre;
	MAv4 m_requestedOffset;
	MAv4 m_requestedTargetUp;
	MAv4 m_requestedTargetHeading;
	MAv4 m_requestedTargetFacing;
	MAv4 m_requestedTargetCentre;
	MAv4 m_animLinearVelocity;
	MAv4 m_v4AttachOffset;
	MAq m_qAttachOffset;
	MAq m_qAnimatedRoot;
	MAq m_qPrevAnimatedRoot;
	MAq m_qStartRoot;
	MAq m_qEndRoot;
	MAv4 m_animatedAttachOffset;
	MAv4 m_prevAnimatedAttachOffset;
	MAv4 m_additionalVelocity;
	MAv4 m_requestedWalkVelocity;
	MAv4 m_vlookfrom;
	MAv4 m_groundNormal;
	MAv4 m_v4ShootPositionOffset;
	MAv4 m_v4TargettablePositionOffset;
	MAv4 m_v4ShootPositionOffset_Smoothed;
	MAv4 m_v4ShootPositionOffsetLast_Smoothed;
	MAv4 m_v4TargettablePositionOffset_Smoothed;
	MAv4 m_v4TargettablePositionOffsetLast_Smoothed;
	CAutoPtr<IWeapon,int> m_requestedDrawWeapon;
	CAutoPtr<IVehicle,int> m_requestedVehicle;
	eCharacterOrientation m_requestedTargetOrientation;
	EVehicleDoor m_door;
	CharacterEntry m_willEnter;
	CAutoPtr<ICharacter,int> m_previousDriver;
	float m_requestedAngularInaccuracy;
	CCharacter *m_requestedMeleeTarget;
	float m_fRenderAlpha;
	eSkinState m_eSkinState;
	EEnterExitVehicleReason m_enterExitReason;
	EEnterExitVehicleReason m_requestedEnterExitReason;
	CCharacter *m_requestedHitByMeleeFromCharacter;
	CAutoPtr<HAnimControl,int> m_piAnimControl;
	HAnimInstance m_fullBodyAnim;
	HAnimInstance m_overlayAnim;
	HAnimInstance m_additiveAnim;
	HAnimInstance m_breatheAdditiveAnim;
	HAnimInstance m_turnAdditiveAnim;
	eAnimType m_fullBodyAnimType;
	eAnimType m_overlayAnimType;
	eAnimType m_additiveAnimType;
	eAnimType m_breatheAdditiveAnimType;
	eAnimType m_turnAdditiveAnimType;
	eCharAnimType m_characterAnimationType;
	eCharAnimType m_skinGenericAnimType;
	CharacterAnimationState m_animState;
	Type m_animDriveType;
	eCharPositionType m_animPositionType;
	eWeaponAnimType m_weaponAnimType;
	float m_animLinearRotationY;
	float m_blends[4];
	MAreal m_fRootTimer;
	MAreal m_fRootDuration;
	EDriverEmbarkationState m_embarkationState;
	CAutoPtr<CTarget,int> m_p_target;
	uint32 m_weaponPropLocator;
	unsigned int m_NetworkHandle;
	ObserverNode *m_observers;
	MAreal m_health;
	CAutoPtr<IVehicle,int> m_vehicle;
	CCharacterRendering m_CharacterRendering;
	int m_deathAnim;
	float m_fLastStepTime;
	PHobject *m_floorObject;
	static MAreal s_fMaxExitVehicleToIdleSpeed;
	static MAreal s_fMinExitVehicleToBailSpeed;
	static MAreal s_fMaxExitVehicleBrakeSpeed;
	MAreal m_startDecomposeTime;
	ECharacterRoles m_eRoleInLife;
	ECharacterType m_characterType;
	int m_groundMaterial;
	CAutoPtr<const IGetShootingCoordinates,int> m_piGetShootingCoordinates;
	ELodHint m_eLodHint;
	ELodHint m_lastDrawLod;
	CAutoPtr<const IGetMatrix,int> m_piAttachMatrix;
	MAreal m_fArmour;
	uint32 m_uiRoot;
	uint32 m_uiPelvis;
	uint32 m_uiHead;
	uint32 m_uiLeftFoot;
	int m_materialSubstance;
	ELodType m_lod;
	static Id s_idPropLeftHand;
	static Id s_idPropRightHand;
	static Id s_idPropNone;
	char m_stepDidCollisionCount;
	bool m_bDrawShadow;
	bool m_bAnimLinearIsWorld;
	bool m_bAnimateRootInWorld;
	bool m_bAnimateRootInterp;
	bool m_bDoNotDistanceCull;
	bool m_requestedReloadWeapon;
	bool m_requestedGetOutOfTheWayLeft;
	bool m_requestedGetOutOfTheWayRight;
	bool m_requestedMelee;
	bool m_requestedBeenShot;
	bool m_requestedArrested;
	bool m_isArrested;
	bool m_allowShooting;
	bool m_allowVehicleExit;
	bool m_useStrafing;
	bool m_standingOnVehicle;
	bool m_onMissionTruck;
	bool m_requestedShootWeapon;
	bool m_requestedAimWeapon;
	bool m_requestedHitTarget;
	bool m_requestedCheckTarget;
	bool m_requestedHolsterWeapon;
	bool m_crouchRequested;
	bool m_crouchCowerRequested;
	bool m_requestedEnterVehicle;
	bool m_requestedExitVehicle;
	bool m_requestedScared;
	bool m_lookIdleRequested;
	bool m_deadLyingOnGround;
	
	CharacterData& operator=();
	CharacterData();
	CharacterData();
	CharacterData(CharacterData*, int, void);
	static eCharPositionType DoorToVehicleAnimationPosition(/* parameters unknown */);
	static EVehicleDoor VehicleAnimationPositionToDoor(/* parameters unknown */);
	static uint32 AnimationPositionToWeaponPropLocator(/* parameters unknown */);
	static MAv4& VehicleToShootOffset(/* parameters unknown */);
	static MAreal GetAnimationDuration(/* parameters unknown */);
	static MAv4 GetAnimationRootTranslation(/* parameters unknown */);
	static MAreal GetAnimationEventTime(/* parameters unknown */);
};

struct CCharacter : CharacterInterfaces {
private:
	CharacterData m_data;
	BPStaticOverlaps m_BPStaticOverlaps;
	static MAm4 Static_matPlayerCurrent;
	static MAm4 Static_matPlayerPrevious;
	static MAv4 Static_vecPlayerLOSCurrent;
	static MAv4 Static_vecPlayerLOSPrevious;
	static bool Static_bStaticsInitialised;
	
public:
	CCharacter& operator=();
	CCharacter();
	CCharacter();
	/* vtable[1] */ virtual CCharacter(CCharacter*, int, void);
	/* vtable[14] */ virtual void Initialise(CAutoPtr<IVehicle,int> piVehicle, MAv4 &v4Offset, ECharacterType eCharacterType, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, CAutoPtr<IWeapon,int> weapon, eWeaponAnimType eHanded, float health, bool full);
	/* vtable[15] */ virtual void Initialise();
	/* vtable[16] */ virtual void Reset(MAv4 &v4Position, MAreal fHeading, ECharacterType characterType, EnumAnimCondition eCondition, ECharacterRoles eRole, MAv4 *velocity, bool strafe, CAutoPtr<IWeapon,int> weapon, MAv4 *targetPosition, CAutoPtr<ICharacter,int> targetCharacter, bool crouched, float health, bool justOutOfWater);
	/* vtable[17] */ virtual void Reset();
	/* vtable[18] */ virtual void Release(bool bFull);
	/* vtable[19] */ virtual void Step();
	/* vtable[21] */ virtual void StepPositionAndOrientation(MAreal dt, bool bStore);
	/* vtable[20] */ virtual void StepAnim();
	/* vtable[22] */ virtual void Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAreal stepFraction);
	/* vtable[23] */ virtual void SetMatrix(MAm4 &matrix);
	/* vtable[24] */ virtual void SetMatrixAndPrevious(MAm4 &matrix);
	/* vtable[25] */ virtual void Walk(MAv4ref velocity, bool strafe, bool scared);
	/* vtable[26] */ virtual void FaceDirection(MAv4ref worldVec);
	/* vtable[27] */ virtual void Crouch(bool crouch, bool cower);
	/* vtable[28] */ virtual void GetOutOfTheWay(bool left);
	void Melee(CCharacter *target);
	/* vtable[31] */ virtual void PlayMissionAnimation(uint32 hashCode, bool startImmediately);
	/* vtable[32] */ virtual eMissionAnimationPlayingState IsMissionAnimationPlaying(uint32 hashCode, int slot);
	/* vtable[33] */ virtual void KillMissionAnimations();
	/* vtable[34] */ virtual void DrawWeapon(CAutoPtr<IWeapon,int> weapon);
	/* vtable[35] */ virtual void AimWeapon();
	/* vtable[36] */ virtual void HolsterWeapon();
	/* vtable[37] */ virtual EWeapons GetWeaponType();
	/* vtable[38] */ virtual type GetWeaponGadget();
	/* vtable[39] */ virtual CAutoPtr<const IWeapon,int> GetWeapon();
	/* vtable[40] */ virtual CAutoPtr<IWeapon,int> GetWeapon();
	ELodType GetLastRenderLOD();
	bool WasRenderedLastFrame();
	/* vtable[41] */ virtual void ShootWeapon(bool hitTarget, bool checkTarget, float angularInaccuracy);
	/* vtable[42] */ virtual void ReloadWeapon();
	/* vtable[58] */ virtual void SetMaximumPitch(MAreal fMaxPitch);
	/* vtable[59] */ virtual void SetPitch(MAreal fPitch);
	/* vtable[129] */ virtual void UpdateLineOfSight(float fHeading);
	/* vtable[44] */ virtual void EnterVehicle(CAutoPtr<IVehicle,int> vehicle, EVehicleDoor door, bool willDrive, bool willSit);
	/* vtable[45] */ virtual void ExitVehicle(EEnterExitVehicleReason reason);
	/* vtable[46] */ virtual void EnterVehicleImmediate(CAutoPtr<IVehicle,int> vehicle, EVehicleDoor door, bool willSit);
	/* vtable[47] */ virtual void ExitVehicleImmediate();
	/* vtable[49] */ virtual bool InsideVehicle(PHobject *obj, MAv4 *pPos, MAreal eps, bool bSideOnly);
	/* vtable[50] */ virtual bool InsidePhysicsObject(void *pPhysObj, MAv4ref pos, bool bFirst);
	bool ExactlyOneObjectOnly(PHCharacterWorldCollisionResult *result);
	/* vtable[51] */ virtual bool IsValidEnterVehicleBySpeed(CAutoPtr<IVehicle,int> vehicle, EVehicleDoor door);
	/* vtable[52] */ virtual bool IsValidEnterVehicleByPosition(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door);
	CAutoPtr<ICharacter,int> GetKickOutCharacter();
	/* vtable[117] */ virtual EEnterExitVehicleReason GetEnterExitReason();
	/* vtable[118] */ virtual EEnterExitVehicleReason GetRequestedEnterExitReason();
	/* vtable[119] */ virtual EDriverEmbarkationState GetEmbarkationState();
	/* vtable[83] */ virtual bool IsDriving();
	/* vtable[84] */ virtual bool IsOnFloor();
	/* vtable[53] */ virtual void SetTarget(MAv4ref target);
	/* vtable[54] */ virtual void SetTarget();
	/* vtable[55] */ virtual CAutoPtr<CTarget,int> GetActualTarget();
	/* vtable[56] */ virtual void InvalidateTarget(bool bLookAt);
	/* vtable[57] */ virtual void CheckTargetStillValid(bool bCheckCamera);
	/* vtable[62] */ virtual bool CanTarget(MAv4ref target);
	/* vtable[63] */ virtual bool CanTarget();
	/* vtable[64] */ virtual void SetLookAt(MAv4ref lookat, MAreal duration);
	void SetLookAt();
	/* vtable[65] */ virtual void InvalidateLookAt(bool bFull);
	/* vtable[66] */ virtual bool CheckLookAtStillValid();
	bool GetLookAtIsValid();
	/* vtable[67] */ virtual CAutoPtr<const CTarget,int> GetLookAtTarget();
	/* vtable[68] */ virtual bool CanLookAt(MAv4ref lookat);
	/* vtable[69] */ virtual bool CanLookAt();
	MAv4 GetLookAt(MAm4ref m);
	MAm4 GetLooking(MAm4ref m);
	MAm4 GetLookFrom();
	/* vtable[70] */ virtual CAutoPtr<IVehicle,int> GetVehicle();
	/* vtable[71] */ virtual CAutoPtr<const IVehicle,int> GetVehicle();
	/* vtable[72] */ virtual CAutoPtr<IVehicle,int> GetEnteringVehicle();
	/* vtable[73] */ virtual CAutoPtr<const IVehicle,int> GetEnteringVehicle();
	/* vtable[43] */ virtual void AllowShooting(bool enable);
	/* vtable[48] */ virtual void AllowVehicleExit(bool enable);
	/* vtable[74] */ virtual CAutoPtr<const IGetMatrix,int> GetAttached();
	MAm4 GetAttachedMatrix(MAreal sf);
	/* vtable[130] */ virtual MAv4& GetShootPositionOffset();
	/* vtable[131] */ virtual MAv4 GetShootPosition();
	/* vtable[132] */ virtual MAv4 GetShootPositionInterp();
	/* vtable[133] */ virtual MAv4 GetShootPosition();
	/* vtable[134] */ virtual MAv4 GetTargettablePosition();
	/* vtable[135] */ virtual MAv4 GetTargettablePositionInterp();
	/* vtable[76] */ virtual bool DoCollisions(SCharacterCollisionParams params, SCharacterCollisionResult &result, bool setGroundInfo);
	/* vtable[77] */ virtual bool DoCollisions();
	/* vtable[79] */ virtual void HasBeenNormalised(MAv4 displacement);
	void SetGroundInfo(GroundInfo &ground_info);
	bool HitBySomething(MAv4ref relative_velocity, MAv4 *relative_position, PHobject *car);
	/* vtable[78] */ virtual BPStaticOverlaps* GetBPStaticOverlaps();
	/* vtable[80] */ virtual void RegisterObserver(CAutoPtr<ICharacterObserver,int> piObserver);
	/* vtable[81] */ virtual void UnregisterObserver(CAutoPtr<ICharacterObserver,int> piObserver);
	/* vtable[82] */ virtual void NotifyObservers(ENotification eNotification, EVehicleDoor eDoor, EDetails eDetails);
	/* vtable[75] */ virtual CAutoPtr<const IMovingObject,int> GetMovingObject();
	void MessageMelee(CCharacter *from);
	/* vtable[123] */ virtual bool GetWillDrive();
	/* vtable[124] */ virtual bool GetWillSit();
	/* vtable[125] */ virtual EVehicleDoor GetVehicleDoor();
	/* vtable[126] */ virtual EVehicleDoor GetRequestedVehicleDoor();
	eCharPositionType GetAnimationPosition();
	/* vtable[127] */ virtual eAnimCondition GetAnimationCondition();
	/* vtable[128] */ virtual eAnimState GetAnimationState();
	/* vtable[2] */ virtual void DeletionNotification(uint id);
	/* vtable[137] */ virtual void SetNetworkHandle(unsigned int handle);
	/* vtable[138] */ virtual unsigned int GetNetworkHandle();
	/* vtable[139] */ virtual MAv4 GetLineOfSight(float fStepFraction);
	/* vtable[140] */ virtual MAv4 GetLineOfSightInterp();
	MAv4 GetLineOfSight();
	/* vtable[141] */ virtual MAreal GetDesiredPitch();
	/* vtable[142] */ virtual MAreal GetPitch();
	/* vtable[143] */ virtual MAreal GetMaximumPitch();
	/* vtable[3] */ virtual void SetLodHint(ELodHint eLodHint);
	/* vtable[2] */ virtual ELodHint GetLodHint();
	/* vtable[144] */ virtual bool IsDead();
	/* vtable[145] */ virtual bool IsCharacterDriving();
	bool IsOnABike();
	/* vtable[146] */ virtual bool IsCharacterHoldingWeapon();
	/* vtable[60] */ virtual bool LockOn();
	/* vtable[61] */ virtual void GetOptionalTargets(CAutoPtr<CTarget,int> &p_targetLeftRef, CAutoPtr<CTarget,int> &p_targetRightRef);
	/* vtable[148] */ virtual void TakeDamage(float amount, MAv4 *from, EWeapons *weapon, bool headShot, CAutoPtr<ICharacter,int> fromCharacter);
	/* vtable[149] */ virtual void Explode(MAv4 direction, float strength);
	/* vtable[121] */ virtual MAreal GetHealth();
	/* vtable[122] */ virtual void SetHealth(MAreal amount);
	void SwapSkin(ECharacterType eCharType, int iSubstance);
	/* vtable[150] */ virtual ECharacterRoles GetRole();
	/* vtable[151] */ virtual ECharacterType GetCharacterType();
	int GetMaterialSubstance();
	void SetMaterialSubstance(int materialSubstance);
	/* vtable[154] */ virtual void SetArmour(MAreal armour);
	/* vtable[147] */ virtual bool IsCrouching();
	/* vtable[85] */ virtual bool IsStrafing();
	/* vtable[86] */ virtual bool IsAiming();
	/* vtable[87] */ virtual bool IsShooting();
	/* vtable[88] */ virtual bool IsShootingAllowed();
	/* vtable[89] */ virtual bool IsWeaponDrawn();
	/* vtable[90] */ virtual bool IsWeaponRequested();
	/* vtable[91] */ virtual bool IsReloading();
	/* vtable[92] */ virtual bool IsReloadRequested();
	/* vtable[93] */ virtual bool IsVehicleExitAllowed();
	/* vtable[94] */ virtual bool IsDecomposing();
	/* vtable[96] */ virtual bool IsBallistic();
	bool IsRecovering();
	/* vtable[97] */ virtual bool IsMeleed();
	bool IsSkinLoaded();
	/* vtable[109] */ virtual eCrouchState GetCrouchState();
	/* vtable[110] */ virtual float GetWalkSpeed();
	/* vtable[111] */ virtual float GetRunSpeed();
	/* vtable[112] */ virtual float GetDashSpeed();
	/* vtable[113] */ virtual float GetStrafeSpeed();
	/* vtable[120] */ virtual MAv4 GetDesiredWalkVelocity();
	eSkinState GetSkinState();
	/* vtable[114] */ virtual MAreal GetMaximumExitVehicleToIdleSpeed();
	/* vtable[115] */ virtual MAreal GetMinimumExitVehicleToBailSpeed();
	/* vtable[116] */ virtual MAreal GetMaximumExitVehicleBrakeSpeed();
	/* vtable[98] */ virtual bool IsArrested();
	/* vtable[29] */ virtual void SetArrested();
	/* vtable[30] */ virtual void ForceIdleMode();
	/* vtable[95] */ virtual bool IsFullyDecomposed();
	/* vtable[108] */ virtual PHobject* GetFloorObject();
	/* vtable[99] */ virtual bool IsHolstering();
	/* vtable[100] */ virtual bool IsMeleeing();
	/* vtable[101] */ virtual bool NeedToStepCharacter();
	/* vtable[102] */ virtual CAutoPtr<IVehicle,int> StandingOnVehicle();
	/* vtable[103] */ virtual bool IsLyingDown();
	/* vtable[104] */ virtual bool CanMelee();
	/* vtable[105] */ virtual bool StepDidCollisions();
	/* vtable[106] */ virtual bool IsStandingOnMissionTruck();
	/* vtable[107] */ virtual bool IsExitingMissionTruck();
	/* vtable[152] */ virtual int GetGroundMaterial();
	/* vtable[153] */ virtual uint32 GetAnimationEvents();
	/* vtable[155] */ virtual void SetLookTarget();
	/* vtable[156] */ virtual void ClearLookTarget();
	/* vtable[158] */ virtual void DoNotUseIdleAnims(bool bYesNo);
	/* vtable[159] */ virtual void SetDrawShadowFlag(bool &bDrawShadow);
	/* vtable[160] */ virtual bool GetDrawShadowFlag();
	/* vtable[161] */ virtual void StartDecomposing();
	void AttachCharacter(CAutoPtr<const IGetMatrix,int> piAttachMatrix, MAv4 &v4AttachOffset);
	void DetachCharacter();
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[136] */ virtual MAreal GetHeadingInterp();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[157] */ virtual void TakeImpactDamageWhileInVehicle(float damage, CAutoPtr<IVehicle,int> vehicle);
	/* vtable[4] */ virtual MAm4 GetMatrix();
	MAm4 GetPreviousMatrix();
	/* vtable[2] */ virtual MAv2 residentAreaDependantPosition();
	/* vtable[3] */ virtual float residentAreaDependantRadius();
	EVehicleDoor inCarStateMachineExitVehicleGetDoor(MAv4 &vExitUp, MAv4 &vExitHeading, MAv4 &vExitEnd, eCharacterOrientation &orientType, MAv4 &vVehicleUp);
private:
	void CopyWeapon(CAutoPtr<IWeapon,int> weapon);
	void InvalidateWeapon();
	bool ValidWeapon();
	bool ShouldPlayNewMissionAnimations();
	bool StillPlayingMissionAnimations();
	void SubtractDamage(float amount, bool useArmour);
	eStateMachine RunningStateMachine();
	CAutoPtr<ICharacter,int> GetCharacterAtDoor(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door);
	void RemoveCharacterFromVehicle();
	CAutoPtr<ICharacter,int> GetCharacterByCollision(MAv4ref position, MAreal eps);
	void PlayerToCharacterCollision(MAv4 *displacement);
	void PlayerToPhysicsCollisions();
	void PlebsToPhysicsCollisions();
	void DrawCrossHair(CAutoPtr<IViewport_Draw,int> piViewport, MAreal fStepFraction);
	float CalculateFade();
	void CoreInitialise(ECharacterType eCharacterType, ECharacterRoles eRole, bool full);
	void ResetNoNotify(bool bOnFoot);
	void SetVehicle(CAutoPtr<IVehicle,int> piVehicle);
	bool SetEnteringVehicle(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor enteringDoor);
	void ReleaseVehicle(bool bCancelInform);
	void ReleaseEnteringVehicle(bool bCancelInform);
	bool EnterExitVehicleAbort(bool bEnter, EEnterExitVehicleReason requestedEnterExitReason);
	bool ExitVehicleOnCollisionResolution(bool bEnterExit, bool bKeepAnim);
	void StepCharacterMatrix(MAreal dt);
	void StepPositions();
	void StepRenderingOptions();
	MAm4 CalculateAnimatedCharacterMatrix_Attached(MAreal tsf);
	void CalculateCharacterMatrix_Attached(MAreal dt);
	void CalculateCharacterMatrix(MAreal dt);
	MAm4 GetAnimatedAttachedMatrix(MAreal sf, MAreal tsf);
	MAm4 GetMatrixByUpWithHeading(MAm4ref m, MAv4ref vUp);
	MAm4 GetAnimationRootMatrix(HAnimClip clip, MAreal t);
	MAm4 GetAnimationHeadMatrix(HAnimClip clip, MAreal t);
	MAm4 GetAnimationFeetMatrix(HAnimClip clip, MAreal t);
	MAm4 GetAnimationPelvisMatrix(HAnimClip clip, MAreal t);
	void InitData();
	void UnregisterAllObservers();
	/* vtable[162] */ virtual void Annotate();
	void PointWeapon();
	MAv4 GetShootingCoordinatesPosition();
	void GetShootBounds(STargetAngleBounds &shootBounds);
	MAv4& SetShootPositionOffset(MAv4 &offset);
	MAv4& SetTargettablePositionOffset(MAv4 &offset);
	/* vtable[163] */ virtual CCharacterRendering& GetRenderingInfo();
	float GetRandomFloat01();
};

struct SCharacterCollisionResult {
	PHCharacterWorldCollisionResult m_result;
	MAv3 m_resultantPosition;
	MAv3 m_resultantVelocity;
};

extern bool g_bDisableStateMachineStepping;
extern bool CCharacter::Static_bStaticsInitialised;
extern MAreal CharacterData::s_fMaxExitVehicleToIdleSpeed;
extern MAreal CharacterData::s_fMinExitVehicleToBailSpeed;
extern MAreal CharacterData::s_fMaxExitVehicleBrakeSpeed;
extern int FrameNum;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CCharacter::IInformOnDeletion virtual table[4];
extern __vtbl_ptr_type CCharacter::ILodHint virtual table[5];
extern __vtbl_ptr_type CCharacter::ResidentAreaDependantInterface virtual table[5];
extern __vtbl_ptr_type CCharacter virtual table[165];
extern __vtbl_ptr_type IInterface virtual table[3];
extern WeaponData g_InvalidWeaponData;
extern SPedLod g_PedLods;
extern MAm4 CCharacter::Static_matPlayerCurrent;
extern MAm4 CCharacter::Static_matPlayerPrevious;
extern MAv4 CCharacter::Static_vecPlayerLOSCurrent;
extern MAv4 CCharacter::Static_vecPlayerLOSPrevious;
extern Id CharacterData::s_idPropLeftHand;
extern Id CharacterData::s_idPropRightHand;
extern Id CharacterData::s_idPropNone;
extern CFactory<CCharacter,EFactoryType_Character,ECageType_End> factoryCharacterWrapper;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type CharacterInterfaces::IInformOnDeletion virtual table[4];
extern __vtbl_ptr_type CharacterInterfaces::ILodHint virtual table[5];
extern __vtbl_ptr_type CharacterInterfaces::ResidentAreaDependantInterface virtual table[5];
extern __vtbl_ptr_type CharacterInterfaces virtual table[165];

void CCharacter::~CCharacter(int __in_chrg);
void Pint(char *s);
void Ppint(CAutoPtr<ICharacter,int> c, char *s);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
CharacterInterfaces* CharacterInterfaces::CharacterInterfaces();
void void hamster::SHamsterDelete::operator()<HAnimControl>(HAnimControl *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CCharacter, ICharacter>::Create();
void CharacterInterfaces::~CharacterInterfaces(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacter.cppxtaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTER_H
