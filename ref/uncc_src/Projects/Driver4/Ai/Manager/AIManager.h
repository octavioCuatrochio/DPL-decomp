// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_MANAGER_AIMANAGER_H
#define PROJECTS_DRIVER4_AI_MANAGER_AIMANAGER_H

struct a4 {
};

struct fixed_list_node_pointers {
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
};

struct ICharacter : IMovingObject, ResidentAreaDependantInterface, ILodHint, IInformOnDeletion {
	ICharacter& operator=();
	ICharacter();
	ICharacter();
	/* vtable[1] */ virtual ICharacter(ICharacter*, int, void);
	/* vtable[14] */ virtual void Initialise();
	/* vtable[15] */ virtual void Initialise();
	/* vtable[16] */ virtual void Reset();
	/* vtable[17] */ virtual void Reset();
	/* vtable[18] */ virtual void Release();
	/* vtable[19] */ virtual void Step();
	/* vtable[20] */ virtual void StepAnim();
	/* vtable[21] */ virtual void StepPositionAndOrientation();
	/* vtable[22] */ virtual void Draw();
	/* vtable[23] */ virtual void SetMatrix();
	/* vtable[24] */ virtual void SetMatrixAndPrevious();
	/* vtable[25] */ virtual void Walk();
	/* vtable[26] */ virtual void FaceDirection();
	/* vtable[27] */ virtual void Crouch();
	/* vtable[28] */ virtual void GetOutOfTheWay();
	/* vtable[29] */ virtual void SetArrested();
	/* vtable[30] */ virtual void ForceIdleMode();
	/* vtable[31] */ virtual void PlayMissionAnimation();
	/* vtable[32] */ virtual eMissionAnimationPlayingState IsMissionAnimationPlaying();
	/* vtable[33] */ virtual void KillMissionAnimations();
	/* vtable[34] */ virtual void DrawWeapon();
	/* vtable[35] */ virtual void AimWeapon();
	/* vtable[36] */ virtual void HolsterWeapon();
	/* vtable[37] */ virtual EWeapons GetWeaponType();
	/* vtable[38] */ virtual type GetWeaponGadget();
	/* vtable[39] */ virtual CAutoPtr<const IWeapon,int> GetWeapon();
	/* vtable[40] */ virtual CAutoPtr<IWeapon,int> GetWeapon();
	/* vtable[41] */ virtual void ShootWeapon();
	/* vtable[42] */ virtual void ReloadWeapon();
	/* vtable[43] */ virtual void AllowShooting();
	/* vtable[44] */ virtual void EnterVehicle();
	/* vtable[45] */ virtual void ExitVehicle();
	/* vtable[46] */ virtual void EnterVehicleImmediate();
	/* vtable[47] */ virtual void ExitVehicleImmediate();
	/* vtable[48] */ virtual void AllowVehicleExit();
	/* vtable[49] */ virtual bool InsideVehicle();
	/* vtable[50] */ virtual bool InsidePhysicsObject();
	/* vtable[51] */ virtual bool IsValidEnterVehicleBySpeed();
	/* vtable[52] */ virtual bool IsValidEnterVehicleByPosition();
	/* vtable[53] */ virtual void SetTarget();
	/* vtable[54] */ virtual void SetTarget();
	/* vtable[55] */ virtual CAutoPtr<CTarget,int> GetActualTarget();
	/* vtable[56] */ virtual void InvalidateTarget();
	/* vtable[57] */ virtual void CheckTargetStillValid();
	/* vtable[58] */ virtual void SetMaximumPitch();
	/* vtable[59] */ virtual void SetPitch();
	/* vtable[60] */ virtual bool LockOn();
	/* vtable[61] */ virtual void GetOptionalTargets();
	/* vtable[62] */ virtual bool CanTarget();
	/* vtable[63] */ virtual bool CanTarget();
	/* vtable[64] */ virtual void SetLookAt();
	/* vtable[65] */ virtual void InvalidateLookAt();
	/* vtable[66] */ virtual bool CheckLookAtStillValid();
	/* vtable[67] */ virtual CAutoPtr<const CTarget,int> GetLookAtTarget();
	/* vtable[68] */ virtual bool CanLookAt();
	/* vtable[69] */ virtual bool CanLookAt();
	/* vtable[70] */ virtual CAutoPtr<IVehicle,int> GetVehicle();
	/* vtable[71] */ virtual CAutoPtr<const IVehicle,int> GetVehicle();
	/* vtable[72] */ virtual CAutoPtr<IVehicle,int> GetEnteringVehicle();
	/* vtable[73] */ virtual CAutoPtr<const IVehicle,int> GetEnteringVehicle();
	/* vtable[74] */ virtual CAutoPtr<const IGetMatrix,int> GetAttached();
	/* vtable[75] */ virtual CAutoPtr<const IMovingObject,int> GetMovingObject();
	/* vtable[76] */ virtual bool DoCollisions();
	/* vtable[77] */ virtual bool DoCollisions();
	/* vtable[78] */ virtual BPStaticOverlaps* GetBPStaticOverlaps();
	/* vtable[79] */ virtual void HasBeenNormalised();
	/* vtable[80] */ virtual void RegisterObserver();
	/* vtable[81] */ virtual void UnregisterObserver();
	/* vtable[82] */ virtual void NotifyObservers();
	/* vtable[83] */ virtual bool IsDriving();
	/* vtable[84] */ virtual bool IsOnFloor();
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
	/* vtable[95] */ virtual bool IsFullyDecomposed();
	/* vtable[96] */ virtual bool IsBallistic();
	/* vtable[97] */ virtual bool IsMeleed();
	/* vtable[98] */ virtual bool IsArrested();
	/* vtable[99] */ virtual bool IsHolstering();
	/* vtable[100] */ virtual bool IsMeleeing();
	/* vtable[101] */ virtual bool NeedToStepCharacter();
	/* vtable[102] */ virtual CAutoPtr<IVehicle,int> StandingOnVehicle();
	/* vtable[103] */ virtual bool IsLyingDown();
	/* vtable[104] */ virtual bool CanMelee();
	/* vtable[105] */ virtual bool StepDidCollisions();
	/* vtable[106] */ virtual bool IsStandingOnMissionTruck();
	/* vtable[107] */ virtual bool IsExitingMissionTruck();
	/* vtable[108] */ virtual PHobject* GetFloorObject();
	/* vtable[109] */ virtual eCrouchState GetCrouchState();
	/* vtable[110] */ virtual float GetWalkSpeed();
	/* vtable[111] */ virtual float GetRunSpeed();
	/* vtable[112] */ virtual float GetDashSpeed();
	/* vtable[113] */ virtual float GetStrafeSpeed();
	/* vtable[114] */ virtual MAreal GetMaximumExitVehicleToIdleSpeed();
	/* vtable[115] */ virtual MAreal GetMinimumExitVehicleToBailSpeed();
	/* vtable[116] */ virtual MAreal GetMaximumExitVehicleBrakeSpeed();
	/* vtable[117] */ virtual EEnterExitVehicleReason GetEnterExitReason();
	/* vtable[118] */ virtual EEnterExitVehicleReason GetRequestedEnterExitReason();
	/* vtable[119] */ virtual EDriverEmbarkationState GetEmbarkationState();
	/* vtable[120] */ virtual MAv4 GetDesiredWalkVelocity();
	/* vtable[121] */ virtual MAreal GetHealth();
	/* vtable[122] */ virtual void SetHealth();
	/* vtable[123] */ virtual bool GetWillDrive();
	/* vtable[124] */ virtual bool GetWillSit();
	/* vtable[125] */ virtual EVehicleDoor GetVehicleDoor();
	/* vtable[126] */ virtual EVehicleDoor GetRequestedVehicleDoor();
	/* vtable[127] */ virtual eAnimCondition GetAnimationCondition();
	/* vtable[128] */ virtual eAnimState GetAnimationState();
	/* vtable[129] */ virtual void UpdateLineOfSight();
	/* vtable[130] */ virtual MAv4& GetShootPositionOffset();
	/* vtable[131] */ virtual MAv4 GetShootPosition();
	/* vtable[132] */ virtual MAv4 GetShootPositionInterp();
	/* vtable[133] */ virtual MAv4 GetShootPosition();
	/* vtable[134] */ virtual MAv4 GetTargettablePosition();
	/* vtable[135] */ virtual MAv4 GetTargettablePositionInterp();
	/* vtable[136] */ virtual MAreal GetHeadingInterp();
	/* vtable[137] */ virtual void SetNetworkHandle();
	/* vtable[138] */ virtual unsigned int GetNetworkHandle();
	/* vtable[139] */ virtual MAv4 GetLineOfSight();
	/* vtable[140] */ virtual MAv4 GetLineOfSightInterp();
	/* vtable[141] */ virtual MAreal GetDesiredPitch();
	/* vtable[142] */ virtual MAreal GetPitch();
	/* vtable[143] */ virtual MAreal GetMaximumPitch();
	/* vtable[144] */ virtual bool IsDead();
	/* vtable[145] */ virtual bool IsCharacterDriving();
	/* vtable[146] */ virtual bool IsCharacterHoldingWeapon();
	/* vtable[147] */ virtual bool IsCrouching();
	/* vtable[148] */ virtual void TakeDamage();
	/* vtable[149] */ virtual void Explode();
	/* vtable[150] */ virtual ECharacterRoles GetRole();
	/* vtable[151] */ virtual ECharacterType GetCharacterType();
	/* vtable[152] */ virtual int GetGroundMaterial();
	/* vtable[153] */ virtual uint32 GetAnimationEvents();
	/* vtable[154] */ virtual void SetArmour();
	/* vtable[155] */ virtual void SetLookTarget();
	/* vtable[156] */ virtual void ClearLookTarget();
	/* vtable[157] */ virtual void TakeImpactDamageWhileInVehicle();
	/* vtable[158] */ virtual void DoNotUseIdleAnims();
	/* vtable[159] */ virtual void SetDrawShadowFlag();
	/* vtable[160] */ virtual bool GetDrawShadowFlag();
	/* vtable[161] */ virtual void StartDecomposing();
	/* vtable[162] */ virtual void Annotate();
	/* vtable[163] */ virtual CCharacterRendering& GetRenderingInfo();
};

typedef AIVehicleClass *AIVehicleAutoPtrClass;

struct AIVirtualVehicleClass : IMovingObject {
private:
	CAutoPtr<const IVehicleSpecification,int> m_piVehicleSpecification;
	int32 m_i32Tint;
	MAv3 m_v3Size;
	MAv4 m_v4Position;
	MAv4 m_v4Normal;
	MAv4 m_v4Binormal;
	MAv4 m_v4Velocity;
	uint32 m_ui32StepGameFrame;
	MAreal m_rNewJourneyParameter;
	MAreal m_rOldJourneyParameter;
	MAreal m_rLastCalculatedJourneyParameter;
	MAm4 m_mam4OldTransformationMatrix;
	MAm4 m_mam4NewTransformationMatrix;
	MAm4 m_mam4CurrentTransformationMatrix;
	bool m_bNightlightsOn;
	bool m_bBrakeLightsOn;
	bool m_bLeftIndicatorOn;
	bool m_bRightIndicatorOn;
	bool m_bDriver;
	
public:
	AIVirtualVehicleClass& operator=();
	AIVirtualVehicleClass(AIVirtualVehicleClass &_ctor_arg);
	AIVirtualVehicleClass();
	AIVirtualVehicleClass();
	/* vtable[1] */ virtual AIVirtualVehicleClass(AIVirtualVehicleClass*, int, void);
	void AIVirtualVehicleInitialise(CAutoPtr<const IVehicleSpecification,int> inVehicleSpecification, int32 inTint, MAv3ref inSize, MAv4ref inPosition, MAv4ref inTangent, MAv4ref inNormal, MAv4ref inBinormal, MAv4ref inVelocity);
	CAutoPtr<const IVehicleSpecification,int> GetVehicleSpecificationPtr();
	void SetVehicleSpecificationPtr();
	int32 GetTint();
	void SetTint(AIVirtualVehicleClass*, int, void);
	/* vtable[3] */ virtual MAv4 GetPosition();
	void SetPosition();
	/* vtable[5] */ virtual MAreal GetHeading();
	MAv3 GetSize();
	void SetSize();
	MAv4 GetTangent();
	void SetTangent();
	MAv4 GetNormal();
	void SetNormal();
	MAv4 GetBinormal();
	void SetBinormal();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	void SetVelocity();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	uint32 GetStepGameFrame();
	void SetStepGameFrame();
	MAreal GetNewJourneyParameter();
	void SetNewJourneyParameter();
	MAreal GetOldJourneyParameter();
	void SetOldJourneyParameter();
	MAreal GetLastCalculatedJourneyParameter();
	void SetLastCalculatedJourneyParameter();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	MAm4 GetOldTransformationMatrix();
	void SetOldTransformationMatrix();
	MAm4 GetNewTransformationMatrix();
	void SetNewTransformationMatrix();
	MAm4 GetCurrentTransformationMatrix();
	void SetCurrentTransformationMatrix();
	bool GetNightlightsOn();
	void SetNightlightsOn();
	bool GetBrakeLightsOn();
	void SetBrakeLightsOn();
	bool GetLeftIndicatorOn();
	void SetLeftIndicatorOn();
	bool GetRightIndicatorOn();
	void SetRightIndicatorOn();
	bool GetDriver();
	void SetDriver();
	void ClearDriver();
	void ChangeRestHeight(MAreal inRestHeightAdjustment);
};

typedef AICivilianCarClass *AICivilianCarAutoPtrClass;
typedef AIManagerClass *AIManagerAutoPtrClass;

struct vehicleSpecificationWithWeight {
	tVehicleModelUID m_vehicleModelUID;
	CAutoPtr<const IVehicleSpecification,int> m_pVehicleSpec;
	float m_rWeight;
};

typedef fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> VehicleSpecificationAutoPtrVectorClass;

struct ResidentAreaDependantEventInterface : IInterface {
	ResidentAreaDependantEventInterface& operator=();
	ResidentAreaDependantEventInterface();
	ResidentAreaDependantEventInterface();
	/* vtable[1] */ virtual ResidentAreaDependantEventInterface(ResidentAreaDependantEventInterface*, int, void);
	/* vtable[2] */ virtual void residentAreaDependantEventLeftResidentArea();
	/* vtable[3] */ virtual void residentAreaDependantEventEnteredResidentArea();
};

struct fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> {
private:
	a4 m_array[48];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	vehicleSpecificationWithWeight& at();
	vehicleSpecificationWithWeight& at();
	vehicleSpecificationWithWeight& operator[]();
	vehicleSpecificationWithWeight& operator[]();
	vehicleSpecificationWithWeight* begin();
	vehicleSpecificationWithWeight* begin();
	vehicleSpecificationWithWeight* end();
	vehicleSpecificationWithWeight* end();
	reverse_iterator<AI::Manager::vehicleSpecificationWithWeight *> rbegin();
	reverse_iterator<const AI::Manager::vehicleSpecificationWithWeight *> rbegin();
	reverse_iterator<AI::Manager::vehicleSpecificationWithWeight *> rend();
	reverse_iterator<const AI::Manager::vehicleSpecificationWithWeight *> rend();
	vehicleSpecificationWithWeight& front();
	vehicleSpecificationWithWeight& front();
	vehicleSpecificationWithWeight& back();
	vehicleSpecificationWithWeight& back();
	void push_back();
	void pop_back();
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy>& operator=();
	void assign();
	vehicleSpecificationWithWeight* erase();
	vehicleSpecificationWithWeight* erase();
	void clear();
	vehicleSpecificationWithWeight* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	vehicleSpecificationWithWeight* typed_array();
	vehicleSpecificationWithWeight* typed_array();
	vehicleSpecificationWithWeight* indexed_pointer();
	vehicleSpecificationWithWeight* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AIVehicleClass& front();
	AIVehicleClass& front();
	AIVehicleClass& back();
	AIVehicleClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_node<AIManagerCharacterClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AIManagerCharacterClass value;
};

struct fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[256];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AIManagerCharacterClass& get_node_value(/* parameters unknown */);
	static AIManagerCharacterClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AIManagerCharacterClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AIManagerCharacterClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AIManagerCharacterClass& front();
	AIManagerCharacterClass& front();
	AIManagerCharacterClass& back();
	AIManagerCharacterClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AIVehicleClass& front();
	AIVehicleClass& front();
	AIVehicleClass& back();
	AIVehicleClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct AIManagerClass : ResidentAreaDependantEventInterface, ResidentAreaChangedEventInterface, AcquirableVehicleManagerInterface, IUserCommand {
private:
	HamsterRandomClass m_hamsterRandom;
	AICivilianRoadMapAutoPtrClass m_AICivilianRoadMapAutoPtr;
	AICivilianCarManagerAutoPtrClass m_AICivilianCarManagerAutoPtr;
	unsigned int m_maximisePopulationOfAIVehiclesFilter;
	unsigned int m_virtualiseDevirtualiseAIVehiclesFilter;
	unsigned int m_characterFilter;
	unsigned int m_characterHoldingWeaponFilter;
	unsigned int m_malarkeyFilter;
	unsigned int m_deleteStrandedVehiclesFilter;
	float m_realVehiclePingInRadius;
	float m_reciprocalRealVehiclePingInRadius;
	float m_realVehiclePingOutRadius;
	float m_reciprocalRealVehiclePingOutRadius;
	float m_pedestrianPingInRadius;
	float m_reciprocalPedestrianPingInRadius;
	float m_pedestrianPingOutRadius;
	float m_reciprocalPedestrianPingOutRadius;
	unsigned int m_maximumNumberOfTypeAIVehiclesArray[9];
	float m_recprocalVehicleDensityArray[9];
	bool m_allowVehiclePingArray[9];
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> m_AIVehicleList[9];
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> m_AIManagerCharacterList;
	bool m_residentAreaChangedEvent;
	bool m_characterHoldingWeapon;
	MAv4 m_characterHoldingWeaponPosition;
	bool m_malarkey;
	MAv4 m_malarkeyPosition;
	float m_failedHijackTime;
	MAv4 m_failedHijackPosition;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> m_externalAIVehicleList;
	AIVehicleClass *m_AIManagerCharacterSetGroundInfoAIVehiclePtr;
	AIVehicleAutoPtrClass m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr;
	AIVehicleAutoPtrClass m_pTheRareVehicle;
	MAreal m_rClusterFactor;
	
public:
	AIManagerClass& operator=();
	AIManagerClass();
	AIManagerClass();
	void AIManagerInitialise(int hamsterRandomSeed, Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles, float realVehiclePingInRadius, float realVehiclePingOutRadius, float pedestrianPingInRadius, float pedestrianPingOutRadius);
	void AIManagerReinitialise(int randomSeed, Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles);
	/* vtable[1] */ virtual AIManagerClass(AIManagerClass*, int, void);
	void step(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked, Class &atlas);
	void draw(CAutoPtr<IViewport_Draw,int> viewportDrawAutoPtr);
	void maximisePopulationOfAIVehicles(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked);
	void VirtualiseDevirtualisePopulationOfAIVehicles();
	void AIManagerVehicleDelete(CAutoPtr<IVehicle,int> &vehicleAutoPtr);
	void AIManagerAIVehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr);
	void AIManagerAIVehicleDelete();
	void AIManagerAIVehicleDeleteAll(tVehicleModelUID vehicleTypeID, Enum vehicleType);
	void AIManagerAIVehicleDeleteAll();
	bool AIManagerAIVehicleHotSwapAll(tVehicleModelUID vehicleTypeID);
	bool AIManagerAIVehicleHotSwapAll();
	bool AIManagerDeleteLeastSignificantVehicle(bool considerRealsOnly);
	AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, int AIVehicleRandomSeed, bool useHorn, bool journeyUpdatesAreRequired, Class &atlas);
	AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle();
	AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle();
	void AIManagerAICivilianCarManagerRemoveVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
	void SetVehicleDensity(Enum vehicleType, MAreal vehicleDensity);
	MAreal GetVehicleDensity(Enum vehicleType);
	void SetVehiclePingAllowed(Enum vehicleType, bool pingAllowed);
	bool GetVehiclePingAllowed(Enum vehicleType);
	void AIManagerSetMaximumNumberOfAIVehicles(Enum vehicleType, unsigned int maximumNumberOfAIVehicles);
	unsigned int AIManagerMaximumNumberOfAIVehicles(Enum vehicleType);
	void AIManagerResetMaximumNumberForAllAIVehicleTypes(int maximumNumberOfAIVehiclesPerType, int maximumNumberOfAIVehicleChangePerType);
	void AIManagerResetMaximumNumberForAllAIVehiclesToDefaults();
	unsigned int AIManagerNumberOfAIVehicles();
	AIVehicleAutoPtrClass AIManagerAIVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Enum &vehicleType);
	unsigned int AIManagerNumberOfAIVehicles();
	AIVehicleAutoPtrClass AIManagerAIVehicle();
	AIVehicleAutoPtrClass AIManagerAIVehicle();
	AIVehicleAutoPtrClass AIManagerAIVehicle();
	unsigned int AIManagerAICivilianCarManagerNumberOfAICivilianCars();
	AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAICivilianCar(unsigned int index);
	AICivilianCarAutoPtrClass GetCivilianCarPointer(AIVehicleAutoPtrClass AIVehicleAutoPtr);
	unsigned int AIManagerNumberOfAIVehicles();
	tVehicleModelUID AIManagerLeastSignificantVehicleType();
	void AIManagerCharacterDelete(ICharacter *&characterAutoPtr);
	void AIManagerCharacterDelete();
	bool AIManagerDeleteLeastSignificantCharacter();
	void AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(bool includingBorrowed, bool includingHasEverBorrowed);
	unsigned int numberOfAIManagerCharacters();
	AIManagerCharacterClass AIManagerCharacter(unsigned int index);
	AIManagerCharacterClass* AIManagerCharacterPtr(unsigned int index);
	float realVehiclePingInRadius();
	void setRealVehiclePingInRadius(float realVehiclePingInRadius);
	float realVehiclePingOutRadius();
	void setRealVehiclePingOutRadius(float realVehiclePingOutRadius);
	float pedestrianPingInRadius();
	void setPedestrianPingInRadius(float pedestrianPingInRadius);
	float pedestrianPingOutRadius();
	void setPedestrianPingOutRadius(float pedestrianPingOutRadius);
	void clearClimbingCharacter();
	void characterSetGroundInfo(PHobject *physicsObjectPtr, CAutoPtr<ICharacter,int> characterAutoPtr);
	void setWeaponDischarged(MAv4ref position, MAv4ref direction);
	unsigned int AIManagerAIVehiclesInCylinder(AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize);
	unsigned int AIManagerAIVehiclesInCylinder();
	bool AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
	bool AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
	/* vtable[4] */ virtual unsigned int acquirableVehicleManagerNumberOfVehicles();
	/* vtable[5] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerVehicle(unsigned int index);
	/* vtable[2] */ virtual float acquirableVehicleManagerMaximumHeight();
	/* vtable[3] */ virtual float acquirableVehicleManagerMaximumDistance();
	/* vtable[6] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed);
	/* vtable[7] */ virtual void acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
	/* vtable[8] */ virtual void acquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr);
	/* vtable[2] */ virtual void residentAreaDependantEventLeftResidentArea(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr);
	/* vtable[3] */ virtual void residentAreaDependantEventEnteredResidentArea();
	/* vtable[2] */ virtual void residentAreaChangedEvent();
	bool AIManagerNetworkScale(unsigned int numPlayers, void *playerinfo);
	/* vtable[2] */ virtual void ProcessCommand();
	uint32 GetNearbyActiveVirtualVehicles(MAv4ref v4Position, CAutoPtr<AIVirtualVehicleClass,int> *virtualVehiclePtrList, uint32 virtualVehiclePtrListSize, MAreal maxRadiusToConsider);
	void DevirtualiseVVAtRiskOfBeingShot(MAv4ref shotFiredFromPosition, MAv4ref shotFiredDirection);
	bool MaximisePedestrianPopulation();
	void TeleportUpdate();
private:
	bool AIManagerCivilianPingInVirtual(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Class &roadNormalLane, AIExtremityEnum AIExtremity, ECharacterType characterType, bool characterGoingToGetOut, float characterTimeToGetOut, int tint, bool snapToTerrain);
	bool AIManagerParkedCivilianPingInVirtual(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Enum vehicleType, int tint, bool snapToTerrain);
	bool AIManagerCivilianPingInReal(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Class &roadNormalLane, AIExtremityEnum AIExtremity, ECharacterType characterType, bool characterGoingToGetOut, float characterTimeToGetOut, int tint, bool snapToTerrain);
public:
	bool AIManagerParkedCivilianPingInReal(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Enum vehicleType, int tint, bool snapToTerrain);
private:
	void VirtualiseAIVehicle(AIVehicleClass *AIVehicleAutoPtr);
	bool DevirtualiseAIVehicle(AIVehicleClass *AIVehicleAutoPtr);
};

enum AICivilianRoadMapLaneEnum {
	AICivilianRoadMapLaneNormal = 0,
	AICivilianRoadMapLanePavement = 1,
	AICivilianRoadMapLaneParking = 2,
	AICivilianRoadMapLaneNumberOf = 3
};

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	Civilian = 0,
	CivilianParked = 1,
	CivilianParkedAttractedCar = 2,
	CivilianParkedAttractedBus = 3,
	CivilianParkedAttractedBoat = 4,
	CivilianParkedAttractedBike = 5,
	CivilianParkedAttractedLorry = 6,
	CivilianParkedAttractedTaxi = 7,
	CivilianParkedAttractedGoKart = 8,
	NumberOf = 9
};

struct ICollector : IInterface {
	ICollector& operator=();
	ICollector();
	ICollector();
	/* vtable[1] */ virtual ICollector(ICollector*, int, void);
	/* vtable[2] */ virtual void AddResult();
};

typedef fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy> CLifeActor_TrainPtrListClass;

struct fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CLifeActor_Train*& get_node_value(/* parameters unknown */);
	static CLifeActor_Train*& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<const CLifeActor_Train *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<const CLifeActor_Train *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CLifeActor_Train*& front();
	CLifeActor_Train*& front();
	CLifeActor_Train*& back();
	CLifeActor_Train*& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct arg<2> {
};

struct arg<3> {
};

struct arg<4> {
};

struct arg<5> {
};

struct arg<6> {
};

struct arg<7> {
};

struct arg<8> {
};

struct arg<9> {
};

struct FLifeNodeDistributor {
	FLifeNodeDistributor& operator=();
	FLifeNodeDistributor();
	FLifeNodeDistributor();
	void operator()();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AIManagerCharacterClass,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AIManagerVirtualVehicleDrawOrderClass,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CLifeActor_Train*& operator*();
	CLifeActor_Train** operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeActor_Train *, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CLifeActor_Train*& operator*();
	CLifeActor_Train** operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct less<tVehicleModelUID> : binary_function<tVehicleModelUID,tVehicleModelUID,bool> {
	less<tVehicleModelUID>& operator=();
	less();
	less();
	bool operator()();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const tVehicleModelUID,float>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const tVehicleModelUID,bool>,fuz::fixed_list_node_pointers> *data;
};

struct CAutoPtr<AIVirtualVehicleClass,int> {
	AIVirtualVehicleClass *m_pPointer;
	
	CAutoPtr<AIVirtualVehicleClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIVirtualVehicleClass,int>& operator=();
	AIVirtualVehicleClass* operator->();
	AIVirtualVehicleClass* operator AIVirtualVehicleClass *();
	bool operator<();
};

extern bool AIManagerSingletonExists;
extern uint32 numberOfAntiParkingAttractors;
extern unsigned int AIManagerCurrentAttractorPtrArrayIndex;
extern unsigned int AIManagerNumberOfAttractorPtrs[2];
extern unsigned int AIMAnagerNumberOfNewAttractorPtrs;
extern MAreal AIManagerMinimumMovingObjectManagerLocationOccupiedTime;
extern MAreal AIManagerMovingObjectManagerLocationOccupiedTimeRange;
extern float PINGRADIUSTOLERANCE;
extern bool scalerunonce;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type attractor::ArrayInserter<SAttractorParkedVehicle> virtual table[4];
extern __vtbl_ptr_type attractor::ArrayInserter<SAttractorAntiParking> virtual table[4];
extern __vtbl_ptr_type AIManagerClass::IUserCommand virtual table[4];
extern __vtbl_ptr_type AIManagerClass::AcquirableVehicleManagerInterface virtual table[10];
extern __vtbl_ptr_type AIManagerClass::ResidentAreaChangedEventInterface virtual table[4];
extern __vtbl_ptr_type AIManagerClass virtual table[5];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CLifeActor_TrainPtrListClass CLifeActor_TrainPtrList;
extern fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> AIManagerAttractorPtrListArray[7];
extern CAutoPtr<ICharacter,int> AIManagerCharacterAutoPtr;
extern AIManagerVirtualVehicleDrawOrderListClass AIManagerVirtualVehicleDrawOrderList;
extern CSingleton<AIManagerClass,ESingletonType_AIManager,ECageType_End> singletonAIManager;
extern SAttractorAntiParking *antiParkingAttractorPtrArray[64];
extern SAttractorParkedVehicle *AIManagerAttractorPtrArray[2][64];
extern SAttractorParkedVehicle *AIManagerNewAttractorPtrArray[64];
extern unsigned int vehiclescales[9];
extern arg<1> {anonymous}::_1;
extern arg<2> {anonymous}::_2;
extern arg<3> {anonymous}::_3;
extern arg<4> {anonymous}::_4;
extern arg<5> {anonymous}::_5;
extern arg<6> {anonymous}::_6;
extern arg<7> {anonymous}::_7;
extern arg<8> {anonymous}::_8;
extern arg<9> {anonymous}::_9;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type AIVirtualVehicleClass virtual table[15];

void AIManagerClass::~AIManagerClass(int __in_chrg);
bool civilianVehiclePingOutAble(AIVehicleClass &AIVehicle, MAv4 &gameCameraPosition, MAv4 &gameCameraDirection);
bool parkedCivilianVehiclePingOutAble(AIVehicleClass &AIVehicle, MAv4 &gameCameraPosition, MAv4 &gameCameraDirection);
void AIVirtualVehicleDraw(AIVehicleClass &AIVehicle, fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> &characterList, CAutoPtr<IViewport_Draw,int> viewportDrawAutoPtr, bool actuallyDraw);
sDevirtBubble* AIManagerClass::VirtualiseDevirtualisePopulationOfAIVehicles__14AIManagerClass.0::sDevirtBubble::sDevirtBubble();
unsigned int AI::Manager::deleteAllVehiclesOfType(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr);
CAutoPtr<const IVehicleSpecification,int> AI::Manager::leastCommonVehicleSpecificationPtr();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(StaticNonPhysical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment);
void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment);
void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment);
void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment);
void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void void __adjust_heap<AI::Manager::VehicleSpecificationCountClass *, int, AI::Manager::VehicleSpecificationCountClass>(VehicleSpecificationCountClass *__first, int __holeIndex, int __len, VehicleSpecificationCountClass __value);
void void __partial_sort<AI::Manager::VehicleSpecificationCountClass *, AI::Manager::VehicleSpecificationCountClass>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__middle, VehicleSpecificationCountClass *__last);
void void __introsort_loop<AI::Manager::VehicleSpecificationCountClass *, AI::Manager::VehicleSpecificationCountClass, int>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__last, int __depth_limit);
void void __insertion_sort<AI::Manager::VehicleSpecificationCountClass *>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__last);
AIManagerAutoPtrClass AIManagerNew(int hamsterRandomSeed, Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles, float realVehiclePingInRadius, float realVehiclePingOutRadius, float pedestrianPingInRadius, float pedestrianPingOutRadius);
void AIManagerDelete(AIManagerAutoPtrClass &autoPtr);
AIManagerAutoPtrClass AIManagerGetSingleton();
bool AIManagerDeleteLeastSignificantVehicle(bool considerRealsOnly);
AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Class &roadNormalLane, AIExtremityEnum AILaneExitAIExtremity, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn);
AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Class &civilianJourney, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired);
AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, int AIVehicleRandomSeed, bool useHorn, bool journeyUpdatesAreRequired, Class &atlas);
void AIManagerAICivilianCarManagerRemoveVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
void AIManagerSetMaximumNumberOfAIVehicles(Enum vehicleType, unsigned int maximumNumberOfAIVehicles);
unsigned int AIManagerMaximumNumberOfAIVehicles(Enum vehicleType);
void AIManagerResetMaximumNumberForAllAIVehicleTypes(int maximumNumberOfAIVehiclesPerType, int maximumNumberOfAIVehicleChangePerType);
unsigned int AIManagerNumberOfAIVehicles(Enum vehicleType);
AIVehicleAutoPtrClass AIManagerAIVehicle(Enum vehicleType, unsigned int index);
unsigned int AIManagerNumberOfAIVehicles();
AIVehicleAutoPtrClass AIManagerAIVehicle(unsigned int index);
void AIManagerCharacterDelete(ICharacter *&characterAutoPtr);
bool AIManagerDeleteLeastSignificantCharacter();
void AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(bool includingBorrowed, bool includingHasEverBorrowed);
float AIManagerRealVehiclePingInRadius();
void AIManagerSetRealVehiclePingInRadius(float realVehiclePingInRadius);
float AIManagerRealVehiclePingOutRadius();
void AIManagerSetRealVehiclePingOutRadius(float realVehiclePingOutRadius);
float AIManagerPedestrianPingInRadius();
void AIManagerSetPedestrianPingInRadius(float pedestrianPingInRadius);
float AIManagerPedestrianPingOutRadius();
void AIManagerSetPedestrianPingOutRadius(float pedestrianPingOutRadius);
void AIManagerClearClimbingCharacter();
void AIManagerCharacterSetGroundInfo(PHobject *physicsObjectPtr, CAutoPtr<ICharacter,int> characterAutoPtr);
void AIManagerSetWeaponDischarged(MAv4ref position, MAv4ref direction);
unsigned int AIManagerAIVehiclesInCylinder(Enum vehicleType, AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize);
unsigned int AIManagerAIVehiclesInCylinder(AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize);
bool AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
bool AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr);
unsigned int AIManagerAttractorTypeIndexFromAttractorType(EAttractorSubType attractorType);
unsigned int AIManagerAcquirableVehicleManagerNumberOfVehicles();
CAutoPtr<IVehicle,int> AIManagerAcquirableVehicleManagerVehicle(unsigned int index);
CAutoPtr<IVehicle,int> AIManagerAcquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed);
float AIManagerAcquirableVehicleManagerMaximumDistance();
void AIManagerAcquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
void AIManagerAcquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr);
bool AIManagerNetworkScale(unsigned int numPlayers, void *playerinfo);
void fuz::fixed_list<AIManagerVirtualVehicleDrawOrderClass, 128, ri::fuz_container_failure_policy>::clear();
void attractor::ArrayInserter<SAttractorAntiParking>::~ArrayInserter(int __in_chrg);
void attractor::ArrayInserter<SAttractorParkedVehicle>::~ArrayInserter(int __in_chrg);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, float, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key);
MAreal& fuz::fixed_map<tVehicleModelUID, float, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key);
bool& fuz::fixed_map<tVehicleModelUID, bool, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key);
void fuz::fixed_list<AIManagerCharacterClass, 32, ri::fuz_container_failure_policy>::remove(AIManagerCharacterClass &val);
VVPointerAndDistanceSquaredStruct* fuz::fixed_vector<VVPointerAndDistanceSquaredStruct, 33, ri::fuz_container_failure_policy>::insert(VVPointerAndDistanceSquaredStruct *at, VVPointerAndDistanceSquaredStruct &val);
fixed_list_node_pointers* fuz::fixed_node_allocator<AIManagerCharacterClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AIManagerCharacterClass &val);
void AI::Manager::vehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr);
void AI::Manager::vehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr, Enum vehicleType);
void AI::Manager::characterDelete(AIManagerCharacterClass &AIManagerCharacter);
void AI::Manager::characterDelete(ICharacter *&characterAutoPtr);
unsigned int AI::Manager::deleteAllVehiclesOfType(tVehicleModelUID vehicleModelUID);
AIVirtualVehicleClass* AIVirtualVehicleClass * boost::get_pointer<AIVirtualVehicleClass>(AIVirtualVehicleClass *p);
AIVehicleClass* AIVehicleClass * boost::get_pointer<AIVehicleClass>(AIVehicleClass *p);
AIManagerCharacterClass* AIManagerCharacterClass * boost::get_pointer<AIManagerCharacterClass>(AIManagerCharacterClass *p);
VVPointerAndDistanceSquaredStruct* VVPointerAndDistanceSquaredStruct * __upper_bound<VVPointerAndDistanceSquaredStruct *, VVPointerAndDistanceSquaredStruct, int>(VVPointerAndDistanceSquaredStruct *__first, VVPointerAndDistanceSquaredStruct *__last, VVPointerAndDistanceSquaredStruct &__val);
void void __final_insertion_sort<AI::Manager::VehicleSpecificationCountClass *>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__last);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<AIManagerClass, AIManagerClass>::Create();
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, bool, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key);
void void hamster::DeleteSingletonObjectVar<AIManagerClass>(ESingletonType eSingletonType);
void AIVirtualVehicleClass::~AIVirtualVehicleClass(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Manager_AIManager.cppenbaaa();

#endif // PROJECTS_DRIVER4_AI_MANAGER_AIMANAGER_H
