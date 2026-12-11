// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_VEHICLE_AIVEHICLE_H
#define PROJECTS_DRIVER4_AI_VEHICLE_AIVEHICLE_H

typedef MAv3 MAv3ref;

struct IPostCollisionCallBack : IInterface {
	IPostCollisionCallBack& operator=();
	IPostCollisionCallBack();
	IPostCollisionCallBack();
	/* vtable[1] */ virtual IPostCollisionCallBack(IPostCollisionCallBack*, int, void);
	/* vtable[2] */ virtual void PostCollisionCallBack();
};

enum eBikeState {
	eBikeBeingRiden = 0,
	eBikeCrashing = 1,
	eBikeCrashed = 2,
	eBikeGettingPickedUp = 3,
	eBikeGettingOn = 4,
	eBikeGettingOff = 5,
	eBikeSettingLeanSide = 6,
	eBikeParked = 7,
	eBikeError = 8
};

struct ResidentAreaDependantInterface : IInterface {
	ResidentAreaDependantInterface& operator=();
	ResidentAreaDependantInterface();
	ResidentAreaDependantInterface();
	/* vtable[1] */ virtual ResidentAreaDependantInterface(ResidentAreaDependantInterface*, int, void);
	/* vtable[2] */ virtual MAv2 residentAreaDependantPosition();
	/* vtable[3] */ virtual float residentAreaDependantRadius();
};

struct AIVehiclePostCollisionCallbackHandleClass : IPostCollisionCallbackHandle {
private:
	AIVehicleAutoPtrClass m_AIVehicleAutoPtr;
	CAutoPtr<IVehicle,int> m_vehicleAutoPtr;
	IPostCollisionCallbackHandle *m_driver3VehiclePostCollisionCallbackHandlePtr;
	
public:
	AIVehiclePostCollisionCallbackHandleClass& operator=();
	AIVehiclePostCollisionCallbackHandleClass(AIVehicleAutoPtrClass AIVehicleAutoPtr, CAutoPtr<IVehicle,int> vehicleAutoPtr, IPostCollisionCallbackHandle *driver3VehiclePostCollisionCallbackHandlePtr);
	/* vtable[1] */ virtual AIVehiclePostCollisionCallbackHandleClass(AIVehiclePostCollisionCallbackHandleClass*, int, void);
	AIVehiclePostCollisionCallbackHandleClass();
	AIVehiclePostCollisionCallbackHandleClass();
	void SetAIVehicleAutoPtr(AIVehicleAutoPtrClass AIVehicleAutoPtr);
	void SetVehicleAutoPtr(CAutoPtr<IVehicle,int> vehicleAutoPtr);
	void SetDriver3VehiclePostCollisionCallbackHandlePtr(IPostCollisionCallbackHandle *driver3VehiclePostCollisionCallbackHandlePtr);
	IPostCollisionCallbackHandle* Driver3VehiclePostCollisionCallbackHandlePtr();
	/* vtable[2] */ virtual CAutoPtr<IPostCollisionCallBack,int> HandleObject();
	/* vtable[3] */ virtual sVehicleCallbackHandle* postCollisionCallbackHandleVehicleCallbackHandlePtr();
	/* vtable[4] */ virtual CAutoPtr<IVehicle,int> postCollisionCallbackHandleVehicleAutoPtr();
};

struct AIVehicleClass : ResidentAreaDependantInterface, IPostCollisionCallBack {
private:
	CAutoPtr<IVehicle,int> m_driver3VehicleAutoPtr;
	AIVirtualVehicleClass m_VirtualVehicle;
	bool m_responsibleForDriver3Vehicle;
	int m_tint;
	HamsterRandomClass m_hamsterRandom;
	bool m_bIsBorrowed;
	bool m_bHasEverBeenBorrowed;
	bool m_postCollisionCallBacked;
	float m_maximumPostCollisionCallBackImpulseMagnitudeSquared;
	uint8 m_ui8PostCollisionCountdown;
	bool m_driverIsDead;
	CAutoPtr<ICharacter,int> m_climbingCharacterAutoPtr;
	bool m_weaponDischargedTowards;
	bool m_failedHijack;
	bool m_awayFromJourney;
public:
	MAreal m_rNumberOfStepsBetweenAICivilianCarStep;
	MAreal m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
private:
	bool m_bReactToChaseAIInFront;
	bool m_bReactToChaseAIBehind;
	MAreal m_rNearestLODSpikeDistanceSquared;
	AIVehiclePostCollisionCallbackHandleClass m_AIVehiclePostCollisionCallbackHandle;
	
public:
	AIVehicleClass& operator=();
	AIVehicleClass(AIVehicleClass &_ctor_arg);
	AIVehicleClass();
	void AIVehicleInitialise(CAutoPtr<IVehicle,int> driver3VehicleAutoPtr, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, int tint, bool borrowed, bool driverIsDead, bool responsibleForDriver3Vehicle);
	/* vtable[1] */ virtual AIVehicleClass(AIVehicleClass*, int, void);
	void release();
	/* vtable[2] */ virtual MAv2 residentAreaDependantPosition();
	/* vtable[3] */ virtual float residentAreaDependantRadius();
	void AIVehicleSetIsBorrowed(bool inIsBorrowed);
	bool AIVehicleGetIsBorrowed();
	bool AIVehicleGetHasEverBeenBorrowed();
	bool AIVehiclePostCollisionCallBacked();
	float AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared();
	void AIVehicleSetDriverIsDead();
	void AIVehicleClearDriverIsDead();
	bool AIVehicleDriverIsDead();
	CAutoPtr<ICharacter,int> climbingCharacter();
	void setClimbingCharacter(CAutoPtr<ICharacter,int> characterAutoPtr);
	bool weaponDischargedTowards();
	void setWeaponDischargedTowards();
	bool failedHijack();
	void setFailedHijack();
	void setAwayFromJourney();
	void clearAwayFromJourney();
	bool awayFromJourney();
	/* vtable[2] */ virtual void PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse);
	bool AIVehicleRandomAsBool();
	unsigned int AIVehicleRandomAsUnsignedInt();
	unsigned int AIVehicleRandomAsInt();
	float AIVehicleRandomAsFloat();
	void vehicleSetCollisionGroup(uint32 index);
	void vehicleActivateLamp(ePartSubType type, bool b, bool override);
	void vehicleDisableBrakeSound(bool b);
	MAv4 frontWheelPosition();
	void vehicleSpecificationGetMarkerPosition(MAv4 &position, ePartType partType, ePartSubType partSubType);
	CAutoPtr<const IGetMatrix,int> vehicleGetMatrixAutoPtr();
	bool isPhysicsObject(PHobject *physicsObjectPtr);
	bool isVehicle(CAutoPtr<const IVehicle,int> vehicleAutoPtr);
	MAv4 position();
	MAv4 velocity();
	float heading();
	float speed();
	float width();
	float length();
	float height();
	float radius();
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr();
	eVehicleControl vehiclePhysicsPriority();
	void vehicleSetPhysicsPriority(eVehicleControl vehicleControl);
	eVehicleControl vehicleRenderingPriority();
	void vehicleSetRenderingPriority(eVehicleControl vehicleControl);
	float vehicleHandlingGetUpdateFraction();
	float vehicleHandlingGetUpdateRate();
	bool vehicleIsWheelPresent(eWheelIndex wheelIndex);
	MAm4 matrix();
	PHobject* vehiclePhysicsObjectPtr();
	MAv4 vehicleGetWheelContactPosition(eWheelIndex wheelIndex);
	bool vehicleIsMovingObject(CAutoPtr<const IMovingObject,int> movingObjectPtr);
	void vehicleHandlingDonateWheelSuspensionCompressions(float *alm, MAv4 *norm, int *surf);
	void vehicleSendManipulationPacket(SVehicleManipulationPacket &vehicleManipulationPacket);
	CAutoPtr<IVehicle,int> vehicleAutoPtr();
	CAutoPtr<const IVehicle,int> vehicleAutoPtr();
	AIVirtualVehicleClass* GetVirtualVehiclePtr();
	AIVirtualVehicleClass* GetVirtualVehiclePtr();
	bool vehicleHandlingGetHandbrakeState();
	bool isBike();
	eBikeState vehicleHandlingBikeGetState();
	int tint();
	void Virtualise(Class *journey, MAreal desiredWithinLaneOffset);
	void Devirtualise(CAutoPtr<IVehicle,int> driver3VehicleAutoPtr);
	void SetReactToChaseAIInFront(bool inReactToChaseAIInFront);
	bool GetReactToChaseAIInFront();
	void SetReactToChaseAIBehind(bool inReactToChaseAIBehind);
	bool GetReactToChaseAIBehind();
	void SetNearestLODSpikeDistanceSquared(MAreal inNearestLODSpikeDistanceSquared);
	MAreal GetNearestLODSpikeDistanceSquared();
	bool GetDriver();
};

struct CAutoPtr<IPostCollisionCallBack,int> {
	IPostCollisionCallBack *m_pPointer;
	
	CAutoPtr<IPostCollisionCallBack,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IPostCollisionCallBack,int>& operator=();
	IPostCollisionCallBack* operator->();
	IPostCollisionCallBack* operator IPostCollisionCallBack *();
	bool operator<();
};

extern bool USE_CIV_VV_FOR_JOURNEY;
extern __vtbl_ptr_type AIVehicleClass::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type AIVehicleClass virtual table[5];
extern __vtbl_ptr_type AIVehiclePostCollisionCallbackHandleClass virtual table[6];
extern __vtbl_ptr_type AIVirtualVehicleClass virtual table[15];
extern __vtbl_ptr_type IInterface virtual table[3];
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

CAutoPtr<IVehicle,int> AIVehicleInitialiseCreateVehicle(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, bool snapToTerrain, int tint);
MAv4 AIVehicleFrontWheelPosition(CAutoPtr<const IVehicle,int> vehicleAutoPtr);
void AIVehicleClass::~AIVehicleClass(int __in_chrg);
MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void AIVirtualVehicleClass::~AIVirtualVehicleClass(int __in_chrg);
void AIVehiclePostCollisionCallbackHandleClass::~AIVehiclePostCollisionCallbackHandleClass(int __in_chrg);

#endif // PROJECTS_DRIVER4_AI_VEHICLE_AIVEHICLE_H
