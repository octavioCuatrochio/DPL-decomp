// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_CLIFEACTOR_VEHICLE_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_CLIFEACTOR_VEHICLE_H

struct CLifeActor_Vehicle : ILifeActor {
	uint64 m_UID;
private:
	MAq m_orientation;
	MAm4 m_initialMatrix;
	MAv4 m_initialPosition;
	MAv4 m_positionChangePerGameStep;
	MAv2 m_spoolingPosition;
	CAutoPtr<CLifeEventData,int> m_pOwner;
	CAutoPtr<ILifeInstance_Vehicle,int> m_piVehicleInstance;
	float m_fInitialSpeed;
	float m_fInitialFelony;
	float m_fSoftness;
	float m_fISoftness;
	float m_fESoftness;
	float m_fBSoftness;
	float m_fIFragility;
	int32 m_iTintValue;
	bool m_bCanSmashStuff;
	int m_iFlags;
	int m_vehicleType;
	CAutoPtr<ILifeActor,int> m_pAttachedToActor;
	MAv4 m_pPositionAtStart;
	bool m_bSpoolRequested;
	unsigned int m_initialGameStepIndex;
	
public:
	CLifeActor_Vehicle& operator=();
	CLifeActor_Vehicle();
	CLifeActor_Vehicle();
	/* vtable[1] */ virtual CLifeActor_Vehicle(CLifeActor_Vehicle*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> piProperties, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[3] */ virtual uint64 GetUID();
	void OverrideVehicleType(int type);
	void OverrideVehicleStartPoint(MAv4ref position);
	PHobject* PHobjectPtr();
	CAutoPtr<IVehicle,int> IVehiclePtr();
	CAutoPtr<ILifeInstance_Vehicle,int> instanceVehiclePtr();
	bool CreateAtSafePositionNearPoint(MAv4 point, float heading);
	unsigned int initialGameStepIndex();
	MAv4& initialPosition();
	MAv4 positionChangePerGameStep();
	MAv4 GetPosition();
	MAv4 position(unsigned int gameStepIndex);
	MAq orientation(unsigned int gameStepIndex);
	MAm4 matrix(unsigned int gameStepIndex);
	MAv4 doorAnimStartVehicleSpacePosition(EVehicleDoor vehicleDoor);
	MAv4 doorAnimStartWorldSpacePosition(unsigned int gameStepIndex, EVehicleDoor vehicleDoor);
	float doorAnimStartVehicleSpaceHeading(EVehicleDoor vehicleDoor);
	float doorAnimStartWorldSpaceHeading(unsigned int gameStepIndex, EVehicleDoor vehicleDoor);
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr();
	CAutoPtr<const IHandlingInternal,int> handlingInternalPtr();
	float width();
	float height();
	float length();
	float damage();
	bool RequestSpooledCharacterAtNewLocation(MAv4 position, float heading);
};

struct CAutoPtr<const IHandlingInternal,int> {
	IHandlingInternal *m_pPointer;
	
	CAutoPtr<const IHandlingInternal,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IHandlingInternal,int>& operator=();
	IHandlingInternal* operator->();
	IHandlingInternal* operator IHandlingInternal *();
	bool operator<();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type CLifeActor_Vehicle virtual table[11];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeActor_Vehicle,EFactoryType_LifeActor_Vehicle,ECageType_LifeSystemActors_Medium> factory_lifeActor_vehicle;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CLifeActor_Vehicle::~CLifeActor_Vehicle(int __in_chrg);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Vehicle, ILifeActor, 31>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_CLifeActor_Vehicle.cppKEaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_CLIFEACTOR_VEHICLE_H
