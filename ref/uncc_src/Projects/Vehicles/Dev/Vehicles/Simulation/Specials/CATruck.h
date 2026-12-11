// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_SPECIALS_CATRUCK_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_SPECIALS_CATRUCK_H

struct CAutoPtr<const IVehicleSpecification,int> {
	IVehicleSpecification *m_pPointer;
	
	CAutoPtr<const IVehicleSpecification,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IVehicleSpecification,int>& operator=();
	IVehicleSpecification* operator->();
	IVehicleSpecification* operator IVehicleSpecification *();
	bool operator<();
};

extern size_t sizeof_catruck;
extern size_t sizeof_catrailer;
extern __vtbl_ptr_type CATrailer::IControlPhysicsObject virtual table[6];
extern __vtbl_ptr_type CATrailer::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type CATrailer::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type CATrailer::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type CATrailer::ILodHint virtual table[5];
extern __vtbl_ptr_type CATrailer::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type CATrailer::IVehicleInstanceSettings virtual table[7];
extern __vtbl_ptr_type CATrailer::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type CATrailer::IVehicleInteractions virtual table[12];
extern __vtbl_ptr_type CATrailer::IMovingObject virtual table[15];
extern __vtbl_ptr_type CATrailer virtual table[110];
extern __vtbl_ptr_type CATruck::IControlPhysicsObject virtual table[6];
extern __vtbl_ptr_type CATruck::IAIHandlingOverride virtual table[4];
extern __vtbl_ptr_type CATruck::ISaveRestoreSnapshot virtual table[6];
extern __vtbl_ptr_type CATruck::IObjectGetSFX virtual table[4];
extern __vtbl_ptr_type CATruck::ILodHint virtual table[5];
extern __vtbl_ptr_type CATruck::ISaveCreationData virtual table[5];
extern __vtbl_ptr_type CATruck::IVehicleInstanceSettings virtual table[7];
extern __vtbl_ptr_type CATruck::IPostCollisionCallBack virtual table[4];
extern __vtbl_ptr_type CATruck::IVehicleInteractions virtual table[12];
extern __vtbl_ptr_type CATruck::IMovingObject virtual table[15];
extern __vtbl_ptr_type CATruck virtual table[110];
extern __vtbl_ptr_type IInterface virtual table[3];
extern MAv4 nIATrailer::g_DummyVector;
extern CFactory<CATruck,EFactoryType_ATruck,ECageType_End> factory_ATruck;
extern CFactory<CATrailer,EFactoryType_ATrailer,ECageType_End> factory_ATrailer;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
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

bool nTrailerMissionSpecial::VehicleBIsInsideVehicleA2(PHobject *pObjT, PHcollisionModel *pColT, CAutoPtr<const IVehicle,int> piVehicleB);
void CATruck::~CATruck(int __in_chrg);
void CATrailer::~CATrailer(int __in_chrg);
void IVehicle::~IVehicle(int __in_chrg);
bool nTrailerMissionSpecial::VehicleBIsInsideVehicleA(CAutoPtr<const IVehicle,int> piVehicleA, CAutoPtr<const IVehicle,int> piVehicleB);
void CreateInPlace_CATruck(void *pmemory);
void CreateInPlace_CATrailer(void *pmemory);
creator_function_return_type hamster::CHamsterObjectCreator<CATruck, IVehicle>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CATrailer, IVehicle>::Create();
void sVehicleCallbackHandle::~sVehicleCallbackHandle(int __in_chrg);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Specials_CATruck.cppVHaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_SPECIALS_CATRUCK_H
