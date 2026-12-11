// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLE_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLE_H

struct MAv3 {
private:
	long128 m_Vector;
	
public:
	MAv3& operator=();
	MAv3();
	static MAv3 construct(/* parameters unknown */);
	static MAv3 construct(/* parameters unknown */);
	static MAv3 construct(/* parameters unknown */);
	static MAv3 construct(/* parameters unknown */);
	static MAv3 construct(/* parameters unknown */);
	static MAv3 construct(/* parameters unknown */);
	MAv3();
	MAv3();
	MAv3();
	MAv3();
	MAv3();
	MAv3& operator=();
	void setZero();
	void getNormal();
	MAv3 cross();
	MAv3 rotate(MAq &q);
	bool isValid();
	bool isZero();
	bool isZero();
	bool approxEqual(MAv3 &rhs);
	MAreal dot();
	MAv3 lerp();
	MAreal length();
	MAreal& operator[]();
	MAreal operator[]();
	MAv3 operator-();
	MAv3 operator*();
	MAv3 operator-();
	MAv3& operator-=();
	MAv3 operator+();
	MAv3& operator+=();
	MAv3 operator*();
	MAv3& operator*=();
	MAv3 operator/();
	MAv3& operator/=();
};

// warning: multiple differing types with the same name (size not equal)
struct _m_Matrix {
	long long int col[4];
};

struct MAm4 {
private:
	_m_Matrix m_Matrix;
	
public:
	MAm4& operator=();
	MAm4();
	static MAm4 construct(/* parameters unknown */);
	static MAm4 construct(/* parameters unknown */);
	static MAm4 construct(/* parameters unknown */);
	static MAm4 construct(/* parameters unknown */);
	MAm4();
	MAm4();
	MAm4();
	MAm4();
	void setId();
	void setXRotation(MAreal theta);
	void setYRotation(MAreal theta);
	void setZRotation(MAreal theta);
	void setZero();
	bool rotationIsOrthonormal(MAreal tolerance);
	bool rotationIsOrthonormal();
	bool isPureRotationWithTranslation();
	bool approxEqual(MAm4 &rhs);
	MAv4& operator[]();
	MAv4 operator[]();
	MAm4& operator+=(MAm4ref rhs);
	MAm4 operator+();
	MAv3 operator*(MAm4 &rhs);
	MAv4 operator*();
	MAv3 multiplyRotateTranslateM4V3();
	MAm4 operator*();
	MAm4& operator*=(MAm4 &rhs);
	MAm4 operator*();
	MAm4 operator*=();
	void getTransposeRotation();
	void invertRotateTranslate(MAm4 &rhs);
	void invertHomogenous(MAm4 &rhs);
	void getTranspose(MAm4 &rhs);
	void initFromQandV3(MAq &q, MAv3 v);
	void initFromNonUnitQuaternionAndV4();
	static MAm4& importFromFloatArray(/* parameters unknown */);
};

typedef OBobject PHobject;
typedef int int32_t;
typedef unsigned int uint;
typedef int32_t int32;

typedef struct {
	PHm3 worldToFrame;
	PHm3 frameToWorld;
} PHframe;

typedef struct {
	PHv3 velocity;
	PHv3 angularVelocity;
	PHv3 impactPoint;
	PHint materialIndex;
	PHint primitive;
	int pad[2];
} PHcollisionFrameObject;

struct sPHcollisionFrameInfo {
	PHframe frame;
	PHcollisionFrameObject object[2];
	PHv3 uInit;
	PHstatus movingApart;
	PHstatus microCollision;
	PHint flags;
	PHint pad;
};

typedef sPHcollisionFrameInfo PHcollisionFrameInfo;

enum ePartSubType {
	PST_NONE = 0,
	PST_DOOR = 1,
	PST_WING = 2,
	PST_ROOF = 3,
	PST_BONNET = 4,
	PST_BOOT = 5,
	PST_BUMPER = 6,
	PST_MIRROR = 7,
	PST_WINDOW = 8,
	PST_HEADLIGHT = 9,
	PST_BRAKELIGHT = 10,
	PST_REVERSE = 11,
	PST_IND_LEFT = 12,
	PST_IND_RIGHT = 13,
	PST_ENGINE = 14,
	PST_EXHAUST = 15,
	PST_SIRENLIGHT = 16,
	PST_BLURRY_WHEEL = 17,
	PST_FL_BLURRY_WHEEL = 18,
	PST_FR_BLURRY_WHEEL = 19,
	PST_BL_BLURRY_WHEEL = 20,
	PST_BR_BLURRY_WHEEL = 21,
	PST_COLLIDE = 22,
	PST_FIRE_EFFECT1 = 23,
	PST_FIRE_EFFECT2 = 24,
	PST_SMOKE_EFFECT = 25,
	PST_LARGE_PANEL = 26,
	PST_FL_WHEEL = 27,
	PST_FR_WHEEL = 28,
	PST_BL_WHEEL = 29,
	PST_BR_WHEEL = 30,
	PST_LDOOR = 31,
	PST_RDOOR = 32,
	PST_LWING = 33,
	PST_RWING = 34,
	PST_FBUMPER = 35,
	PST_BBUMPER = 36,
	PST_FCHASSIS = 37,
	PST_MCHASSIS = 38,
	PST_BCHASSIS = 39,
	PST_LWMIRROR = 40,
	PST_RWMIRROR = 41,
	PST_ML_WHEEL = 42,
	PST_MR_WHEEL = 43,
	PST_RIG_ATTACHER = 44,
	PST_KICKSTAND = 45,
	PST_LBRAKELIGHT = 46,
	PST_RBRAKELIGHT = 47,
	PST_LREVERSELIGHT = 48,
	PST_RREVERSELIGHT = 49,
	PST_LHEADLIGHT = 50,
	PST_RHEADLIGHT = 51,
	PST_FLDOOR = 31,
	PST_FRDOOR = 32,
	PST_MLDOOR = 52,
	PST_MRDOOR = 53,
	PST_BLDOOR = 54,
	PST_BRDOOR = 55,
	PST_BLDOOR2 = 56,
	PST_BRDOOR2 = 57,
	PST_FRONT_FORKS = 58,
	PST_SWINGARM = 59,
	PST_HANDLEBARS = 60,
	PST_RAMP = 61,
	PST_LRAMPDOOR = 62,
	PST_RRAMPDOOR = 63,
	PST_LSWATDOOR = 64,
	PST_RSWATDOOR = 65,
	PST_COLLISIONATTACH1 = 66,
	PST_COLLISIONATTACH2 = 67,
	PST_COLLISIONATTACH3 = 68,
	PST_COLLISIONATTACH4 = 69,
	PST_FLINDICATOR = 70,
	PST_FRINDICATOR = 71,
	PST_BLINDICATOR = 12,
	PST_BRINDICATOR = 13,
	PST_DAMAGEWHEEL = 72,
	PST_FLDAMAGEWHEEL = 72,
	PST_FRDAMAGEWHEEL = 73,
	PST_BLDAMAGEWHEEL = 74,
	PST_BRDAMAGEWHEEL = 75,
	PST_MLDAMAGEWHEEL = 76,
	PST_MRDAMAGEWHEEL = 77,
	PST_LSIDELIGHT = 78,
	PST_RSIDELIGHT = 79,
	PST_SIRENLIGHT1 = 80,
	PST_SIRENLIGHT2 = 81,
	PST_SIRENLIGHT3 = 82,
	PST_SIRENLIGHT4 = 83,
	PST_LSIRENLIGHT1 = 80,
	PST_LSIRENLIGHT2 = 81,
	PST_RSIRENLIGHT1 = 82,
	PST_RSIRENLIGHT2 = 83,
	PST_FTRAMSTEERING = 84,
	PST_BTRAMSTEERING = 85,
	PST_CARGOCRATE = 86,
	PST_FORKLIFTLIFT = 87,
	PST_TRAMWHEEL = 88,
	PST_FORKLIFTFORKS = 89,
	PST_PNLSPARE1 = 90,
	PST_PNLSPARE2 = 91,
	PST_PNLSPARE3 = 92,
	PST_PNLSPARE4 = 93,
	PST_PNLSPARE5 = 94,
	PST_PNLSPARE6 = 95,
	PST_PNLSPARE7 = 96,
	PST_PNLSPARE8 = 97,
	PST_PNLSPARE9 = 98,
	PST_PNLSPARE10 = 99,
	PST_LMPSPARE1 = 100,
	PST_LMPSPARE2 = 101,
	PST_LMPSPARE3 = 102,
	PST_LMPSPARE4 = 103,
	PST_LMPSPARE5 = 104,
	PST_LMPSPARE6 = 105,
	PST_LMPSPARE7 = 106,
	PST_LMPSPARE8 = 107,
	PST_LMPSPARE9 = 108,
	PST_LMPSPARE10 = 109,
	PST_LMPSPARE11 = 110,
	PST_LMPSPARE12 = 111,
	PST_FCRUMPLE = 112,
	PST_BCRUMPLE = 113,
	PST_REARCAB = 39,
	PST_MAINARM = 115,
	PST_TARM1 = 116,
	PST_TARM2 = 117,
	PST_TARM3 = 118,
	PST_MAGNET = 120,
	PST_LIFTINGARM = 121,
	PST_HYDRAULICARM = 122,
	PST_FSPOILER = 123,
	PST_BSPOILER = 124,
	PST_SKIRTS = 125,
	PST_LSKIRTS = 125,
	PST_RSKIRTS = 126,
	PST_BULLBAR = 127,
	PST_SUPERCHARGER = 128,
	PST_FSPLITTER = 129,
	PST_BSPLITTER = 130,
	PST_ROOFRACK = 131,
	PST_UNSPECIFIED_MOD1 = 132,
	PST_UNSPECIFIED_MOD2 = 133,
	PST_UNSPECIFIED_MOD3 = 134,
	PST_UNSPECIFIED_MOD4 = 135,
	PST_LEXHAUST = 15,
	PST_REXHAUST = 136,
	PST_ML_WHEEL1 = 42,
	PST_MR_WHEEL1 = 43,
	PST_ML_WHEEL2 = 137,
	PST_MR_WHEEL2 = 138,
	PST_ML_WHEEL3 = 139,
	PST_MR_WHEEL3 = 140,
	PST_ALLIN1NIGHTLIGHTS = 141,
	PST_LOWLODNIGHT = 142,
	PST_ALLIN1NIGHTLIGHTS_2 = 100,
	PST_TURRET = 143,
	PST_GUN = 144,
	PST_LAST = 145,
	PST_INVALID = 999
};

struct SNewVehicleHierarchyPart {
	uint16 m_eType;
	uint16 m_eSubType;
	uint32 m_ChildTypes;
	uint32 m_PartFlags;
	uint16 m_nskip;
	uint16 m_npop;
	uint16 m_nskip_pop;
	uint16 m_ModelHandle;
	uint16 m_PhysicsModelRef;
	int16 m_MarkerPointRef;
	int16 m_MovingPartRef;
	int16 m_DamagePartRef;
	int16 m_InstancePartRef;
	uint16 pad16;
};

struct SNewVehicleHierarchyDamagingPart {
	MAm4 m_PhysTrans;
	MAv4 m_MOIandMass;
};

struct IGetPosition : IInterface {
	IGetPosition& operator=();
	IGetPosition();
	IGetPosition();
	/* vtable[1] */ virtual IGetPosition(IGetPosition*, int, void);
	/* vtable[2] */ virtual MAv4 GetPosition();
	/* vtable[3] */ virtual MAv4 GetPosition();
};

struct IVehicleManager : CIVehicleManager {
};

struct IMovingObject : IGetMatrix {
	IMovingObject& operator=();
	IMovingObject();
	IMovingObject();
	/* vtable[1] */ virtual IMovingObject(IMovingObject*, int, void);
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[9] */ virtual MAreal GetTopSpeed();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum eState {
	eNormal = 0,
	eFirstPhysical = 1,
	eFirstMoving = 1,
	eFakeJoint = 1,
	eFirstControllingPhysical = 2,
	ePoweredJoint = 2,
	eLoose = 3,
	eDetached = 4
};

// warning: multiple differing types with the same name (enum constant not equal)
enum eWindowState {
	eWindow_Normal = 0,
	eWindow_Frosted = 1,
	eWindow_Smashed = 2,
	eNumWindowStates = 3
};

struct cMaskedSnapshot {
private:
	MAv4 position;
	MAq orientation;
	MAv4 velocity;
	MAv4 avel;
	float steer;
	float fwspeed;
	float rwspeed;
	uint32 flags;
	
public:
	cMaskedSnapshot& operator=();
	cMaskedSnapshot();
	cMaskedSnapshot();
	void SetFromPhysicsObject(PHobject *pObj, eSnapshotFlags mask);
	void SetFromVehicle(CAutoPtr<const IVehicle,int> piVehicle, eSnapshotFlags mask);
	void Apply(PHobject *pObj);
	void SetPosition(MAv4ref vin);
	void SetOrientation(MAqref qin);
	void SetVelocity(MAv4ref vin);
	void SetAngularVelocity(MAv4ref vin);
	void SetSteer(float fin);
	void SetFWSpeed(float fin);
	void SetRWSpeed(float fin);
	void SetShortHop(bool yn);
	void SetDoNotUpdate(bool yn);
	bool UsePosition(bool yn);
	bool UseOrientation(bool yn);
	bool UseVelocity(bool yn);
	bool UseAngularVelocity(bool yn);
	bool UseSteer(bool yn);
	bool UseFWSpeed(bool yn);
	bool UseRWSpeed(bool yn);
	bool ShortHop();
	bool DoNotUpdate();
	void UsePosition();
	void UseOrientation();
	void UseVelocity();
	void UseAngularVelocity();
	void UseSteer();
	void UseFWSpeed();
	void UseRWSpeed();
	MAv4 GetPosition();
	MAq GetOrientation();
	MAv4 GetVelocity();
	MAv4 GetAngularVelocity();
	float GetSteer();
	float GetFWSpeed();
	float GetRWSpeed();
private:
	void SetFlag(eSnapshotFlags flag, bool b);
	void UnSetFlag(eSnapshotFlags flag);
	void SetFlag();
	bool GetFlag(eSnapshotFlags flag);
};

struct Physical {
protected:
	MAm4 m_prev_instance_to_world;
	MAm4 m_graphics_to_physics;
	MAq m_initial_orientation;
	MAv4 m_initial_position;
	PHobject *m_physics_object;
	PHmulti *m_multi_object;
	MAreal m_bounding_radius;
	bool m_visible;
	RegionId m_region_id;
	Overrides m_prop_overrides;
	PI_MODEL_HANDLE m_model_handle;
	TParticleEffects m_effects;
	
public:
	Physical& operator=();
	Physical(Physical &_ctor_arg);
	Physical();
	Physical(Physical*, int, void);
	bool Create(SCreatePhysical3 &create_parameters);
	bool Create();
	bool Create();
	void Delete();
	void Draw(SDrawHelper &draw_helper, float step_fraction);
	void Step();
	bool IsResident();
	bool IsInRegion();
	bool UsesContainer();
	bool UsesPhysicsObject();
	bool IsVisible();
	PI_MODEL_HANDLE GetModelHandle();
	MAm4ref GetFragmentToWorld();
	PHobject* GetPhysicsObject();
	RegionId GetRegionId();
	Overrides& GetPropDataOverrides();
	MAm4 GetInitialInstanceToWorld();
	static bool CanUseThisContainer(/* parameters unknown */);
	static float CalculateStepFraction(/* parameters unknown */);
};

struct NonPhysical {
private:
	MAm4 m_instance_to_world;
	float m_linear_velocity[3];
	float m_angular_velocity[3];
	MAreal m_bounding_radius;
	PI_MODEL_HANDLE m_model_handle;
	int32 m_iTimeToBounce;
	TParticleEffects m_effects;
	RegionId m_region_id;
	
public:
	NonPhysical& operator=();
	NonPhysical(NonPhysical &_ctor_arg);
	NonPhysical();
	NonPhysical(NonPhysical*, int, void);
	bool Create(SCreateNonPhysical &create_parameters);
	void Delete();
	void Draw(SDrawHelper &draw_helper, float step_fraction);
	StepResult Step(bool &fragment_was_bounced);
	bool IsResident();
	bool IsInRegion();
	bool UsesContainer();
	static bool CanUseThisContainer(/* parameters unknown */);
	static float CalculateStepFraction(/* parameters unknown */);
private:
	void CalculateBounce();
	void Update();
	float LengthSq();
	float Length();
	float* Multiply();
};

struct StaticNonPhysical {
private:
	MAm4 m_instance_to_world;
	PI_MODEL_HANDLE m_model_handle;
	MAreal m_bounding_radius;
	bool m_visible;
	RegionId m_region_id;
	StepResult m_active;
	TParticleEffects m_effects;
	
public:
	StaticNonPhysical& operator=();
	StaticNonPhysical(StaticNonPhysical &_ctor_arg);
	StaticNonPhysical();
	StaticNonPhysical(StaticNonPhysical*, int, void);
	bool Create(SCreateStaticNonPhysical &create_parameters);
	void Delete();
	void Draw(SDrawHelper &draw_helper);
	StepResult Step();
	bool IsResident();
	bool IsInRegion();
	bool UsesContainer();
	bool IsVisible();
	static bool CanUseThisContainer(/* parameters unknown */);
};

struct fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	VehiclePanel value;
};

struct fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[360];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static VehiclePanel& get_node_value(/* parameters unknown */);
	static VehiclePanel& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct FragmentManager : IDataObserver {
private:
	uint32_t m_step_counter;
	TPhysical m_physical;
	TNonPhysical m_non_physical;
	TStaticNonPhysical m_static_non_physical;
	TVehiclePanel m_vehicle_panel;
	TGrenade m_grenade;
	TFlash m_flash;
	TRocket m_rocket;
	
public:
	FragmentManager& operator=();
	FragmentManager();
	FragmentManager();
	/* vtable[1] */ virtual FragmentManager(FragmentManager*, int, void);
	void Initialise();
	void Draw(MAm4ref camera_to_world, CAutoPtr<IViewport_Draw,int> viewport);
	void Step();
	/* vtable[2] */ virtual void OnDataEvent(void *event_data, void *user_data);
	bool CreateFragment(SCreateRocket &create_parameters, Rocket **fragment);
	bool CreateFragment();
	bool CreateFragment();
	bool CreateFragment();
	bool CreateFragment();
	bool CreateFragment();
	bool CreateFragment();
	bool CreateFragment();
	bool CreateFragment();
	void RemoveAllFragments();
	void RemoveFragments(EType type);
	void RemoveFragments();
	void RemoveFragments();
	void RemoveFragments();
	void RemoveFragment(Rocket *frag);
	void RemoveFragment();
	void RemoveFragment();
	void RemoveFragment();
	void RemoveFragment();
	void RemoveFragment();
	void RemoveFragment();
	bool IsPhysicalFragmentPointer(void *pointer);
	bool DevirtualisingObject(DevirtObject &object, DevirtObjContext &context);
};

struct sVehicleCallbackHandle : IPostCollisionCallbackHandle {
	CAutoPtr<IPostCollisionCallBack,int> piVehicle;
	sVehicleCallbackHandle *pChain;
	
	sVehicleCallbackHandle& operator=();
	sVehicleCallbackHandle();
	/* vtable[1] */ virtual sVehicleCallbackHandle(sVehicleCallbackHandle*, int, void);
	sVehicleCallbackHandle();
	/* vtable[2] */ virtual CAutoPtr<IPostCollisionCallBack,int> HandleObject();
	/* vtable[3] */ virtual sVehicleCallbackHandle* postCollisionCallbackHandleVehicleCallbackHandlePtr();
	/* vtable[4] */ virtual CAutoPtr<IVehicle,int> postCollisionCallbackHandleVehicleAutoPtr();
};

struct sOpenTheDoor {
	ePartSubType partID;
	MAreal delay;
	MAreal time;
	MAreal startangle;
	MAreal endangle;
	uint32 fBlendFromPhysics : 1;
	uint32 fBlendToPhysics : 1;
	uint32 fForcePhysical : 1;
	uint32 fForceNonPhysical : 1;
	uint32 isslidingdoor : 1;
	uint32 pad : 27;
};

struct cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> {
private:
	sCameraSpaceInstanceState m_Queue[8];
	int m_first;
	int m_size;
	
public:
	cFixedQueue();
	bool empty();
	int size();
	sCameraSpaceInstanceState& top();
	void push();
	void pop();
	void pop();
	sCameraSpaceInstanceState& operator[]();
	sCameraSpaceInstanceState& operator[]();
	void reset();
	void clear();
private:
	int Wrap();
	cFixedQueue();
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8>& operator=();
};

struct cFixedQueue<unsigned int,8> {
private:
	unsigned int m_Queue[8];
	int m_first;
	int m_size;
	
public:
	cFixedQueue();
	bool empty();
	int size();
	uint& top();
	void push();
	void pop();
	void pop();
	uint& operator[]();
	uint& operator[]();
	void reset();
	void clear();
private:
	int Wrap();
	cFixedQueue();
	cFixedQueue<unsigned int,8>& operator=();
};

struct cCameraSpaceInstanceTrail {
	static float TRAIL_MIN_INTERVAL;
private:
	cFixedQueue<cCameraSpaceInstanceTrail::sCameraSpaceInstanceState,8> m_trail;
	cFixedQueue<unsigned int,8> m_dtrail;
	float m_Radius;
	float m_Length;
	
public:
	cCameraSpaceInstanceTrail& operator=();
	cCameraSpaceInstanceTrail();
	cCameraSpaceInstanceTrail();
	void Reset();
	void SetRadius();
	void SetLength();
	void Push(MAm4 &mtxworld, MAm4 &mtxIcam);
	uint Draw(sGhostInstance *insts, uint skip);
};

struct CAutoPtr<IVehicleManager,int> {
	IVehicleManager *m_pPointer;
	
	CAutoPtr<IVehicleManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicleManager,int>& operator=();
	IVehicleManager* operator->();
	IVehicleManager* operator IVehicleManager *();
	bool operator<();
};

struct sDamageDigest {
	float panelmorph[20][2];
	eState panelstate[20];
	eWindowState panelwindow[20];
	bool lampsmashed[20];
	bool wheelshot[8];
	bool wheeloff[8];
	unsigned int bulletholes[20];
};

struct d3bulletv3 {
	int mx : 10;
	int my : 10;
	int mz : 12;
	
	d3bulletv3& operator=(d3bulletv3*, d3bulletv3&, void);
	d3bulletv3(d3bulletv3*, d3bulletv3&, void);
	d3bulletv3(d3bulletv3*, void);
	int x(d3bulletv3*, void);
	int y(d3bulletv3*, void);
	int z(d3bulletv3*, void);
	void setx(d3bulletv3*, int, void);
	void sety(d3bulletv3*, int, void);
	void setz(d3bulletv3*, int, void);
	d3bulletv3& operator=(d3bulletv3*, MAv4&, void);
	MAreal operator[](d3bulletv3*, int, void);
};

struct d3bulletn3 {
	uint8 x;
	uint8 y;
	uint8 z;
	
	d3bulletn3& operator=(d3bulletn3*, d3bulletn3&, void);
	d3bulletn3(d3bulletn3*, d3bulletn3&, void);
	d3bulletn3(d3bulletn3*, void);
	d3bulletn3& operator=(d3bulletn3*, MAv4&, void);
	MAreal operator[](d3bulletn3*, int, void);
};

struct sd3bulletlerp {
	uint16 lerp;
};

typedef struct {
	d3bulletv3 m_fCleanPos;
	d3bulletv3 m_fDamagePos;
	d3bulletn3 m_fCleanNorm;
	uint8 m_bIsOnGlass;
	d3bulletn3 m_fDamageNorm;
	uint8 pad1;
	sd3bulletlerp m_fLerpValue;
	unsigned char pad2[2];
	
	SBullet& operator=(SBullet*, SBullet&, void);
	$_220(SBullet*, SBullet&, void);
	$_220(SBullet*, void);
	void SetIsOnGlass(SBullet*, bool, void);
	MAv4 CleanNorm(SBullet*, void);
	MAv4 DamageNorm(SBullet*, void);
	MAv4 CleanPos(SBullet*, void);
	MAv4 DamagePos(SBullet*, void);
	MAreal LRLerpValue(SBullet*, void);
	bool IsOnGlass(SBullet*, void);
} SBullet;

extern uint nCVehicleDebug::gMaxHigh;
extern unsigned int nVehiclePhysicsGroups::VehicleCollisionGroups[12];
extern unsigned int nVehiclePhysicsGroups::VehicleLineCheckFlags[12];
extern eVehicleRTModel sBulletHolder::materials[2];
extern size_t sizeof_sbulletholder;
extern size_t sizeof_cdamagesectionholder;
extern size_t sizeof_cmovingpartholder;
extern size_t sizeof_cmutablecollisionshape;
extern size_t sizeof_canimatingpanelmanager;
extern size_t sizeof_clampstateholder;
extern size_t sizeof_cvehicle;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CVehicle::IControlPhysicsObject virtual table[6];
extern __vtbl_ptr_type CVehicle::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type CVehicle::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type CVehicle::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type CVehicle::ILodHint virtual table[5];
extern __vtbl_ptr_type CVehicle::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type CVehicle::IVehicleInstanceSettings virtual table[7];
extern __vtbl_ptr_type CVehicle::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type CVehicle::IVehicleInteractions virtual table[12];
extern __vtbl_ptr_type CVehicle::IMovingObject virtual table[15];
extern __vtbl_ptr_type CVehicle virtual table[110];
extern __vtbl_ptr_type sMovingPart virtual table[4];
extern __vtbl_ptr_type cDamageSection virtual table[9];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CVehicle,EFactoryType_Vehicle,ECageType_End> factory_Vehicle;
extern MAv3 colpoint_ori;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type sVehicleCallbackHandle virtual table[6];
extern __vtbl_ptr_type IVehicle::IControlPhysicsObject virtual table[6];
extern __vtbl_ptr_type IVehicle::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type IVehicle::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type IVehicle::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type IVehicle::ILodHint virtual table[5];
extern __vtbl_ptr_type IVehicle::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type IVehicle::IVehicleInstanceSettings virtual table[7];
extern __vtbl_ptr_type IVehicle::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type IVehicle::IVehicleInteractions virtual table[12];
extern __vtbl_ptr_type IVehicle::IMovingObject virtual table[15];
extern __vtbl_ptr_type IVehicle virtual table[110];

MAm4 DrawLinearInterpolate(MAm4 &from, MAm4 &to, float frac);
int32 FindDPIDFromSubType(ePartSubType stype, SNewVehicleHierarchyHeader *pHierarchy);
void CVehicle::~CVehicle(int __in_chrg);
void nDrawVehicleHierarchy::GetWheelTransform(CVehicle &drawdata, SWheelDrawData &wheeldrawdata, SNewVehicleHierarchyPart &CPart, MAm4 &m4out, MAm4 &m4in, MAm4 &m1, MAm4 &m2);
void IVehicle::Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.0::sDrawShadowOnly::DrawShadowOnly(CVehicle *pthis, MAm4 &m4VehicleMatrix, CAutoPtr<IViewport_Draw,int> piViewport);
bool IVehicle::Draw__C8CVehicleGQ27hamstert8CAutoPtr2Z14IViewport_DrawZi.1::sGetCarShadowPlane::GetCarShadowPlane(CAutoPtr<const IQueryHandling,int> piHandling, MAm4 &m4VehicleMatrix, MAm4 &frameout, bool isbike, float vwidth, float ffrac, bool isplayer);
void FillDamageDigest(CVehicle *pVehicle, sDamageDigest &digest);
void fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::push_front(Physical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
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
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void nRICarPartCharacteristics::GetPartHingeZero(ePartSubType part, float *zero);
void IVehicle::~IVehicle(int __in_chrg);
void nCVehicleDebug::UpdateVehicleDebug();
void vehicle_debug_render::ExternDrawDebugBox();
void vehicle_debug_render::ExternDrawDebugBoxDraw();
void vehicle_debug_render::ExternDrawCollisionModel();
void nVehicleCollisionRecords::ResetCollisionRecords();
void cDamageSection::~cDamageSection(int __in_chrg);
void sMovingPart::~sMovingPart(int __in_chrg);
void CreateInPlace_CVehicle(void *pmemory);
SWheelDrawData LinearInterpolate(SWheelDrawData &lhs, SWheelDrawData &rhs, MAreal t);
uint nDrawVehicleHierarchy::GetWheelBlur(float speed, float bodge, cVehicleProperties *pParams);
void ApplyDamageDigest(CVehicle *pVehicle, sDamageDigest &digest);
void nVehicleHackyWorkAroundAnnoyances::WindowFrostEvent(CVehicle *pVehicle);
bool nVehicleHackyWorkAroundAnnoyances::HasBulletproofGlass(CVehicle *pVehicle);
bool nVehicleHackyWorkAroundAnnoyances::IsIndestructible(CVehicle *pVehicle);
bool nVehicleHackyWorkAroundAnnoyances::HasWindow(CVehicle *pVehicle, cDamageSection *pDSec);
creator_function_return_type hamster::CHamsterObjectCreator<CVehicle, IVehicle>::Create();
void sVehicleCallbackHandle::~sVehicleCallbackHandle(int __in_chrg);
sPassenger* CVehicle::sPassengers::sPassenger::sPassenger(CAutoPtr<ICharacter,int> charin, bool bCBDin);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicle.cppFNaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLE_H
