// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACQUIRABLEVEHICLEMANAGER_LIFEACQUIRABLEVEHICLEMANAGER_H
#define PROJECTS_DRIVER4_LIFE_ACQUIRABLEVEHICLEMANAGER_LIFEACQUIRABLEVEHICLEMANAGER_H

typedef ILifeAcquirableVehicleManager *LifeAcquirableVehicleManagerAutoPtrClass;

struct ILifeAcquirableVehicleManager : AcquirableVehicleManagerInterface {
	ILifeAcquirableVehicleManager& operator=();
	ILifeAcquirableVehicleManager();
	ILifeAcquirableVehicleManager();
	/* vtable[1] */ virtual ILifeAcquirableVehicleManager(ILifeAcquirableVehicleManager*, int, void);
	/* vtable[9] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> GetMissionVehicle();
	/* vtable[10] */ virtual CAutoPtr<ILifeInstance_Vehicle,int> GetMissionVehicle();
	/* vtable[11] */ virtual void lifeAcquirableVehicleManagerAddVehicle();
	/* vtable[12] */ virtual void lifeAcquirableVehicleManagerRemoveVehicle();
	/* vtable[13] */ virtual void clearVehicleList();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CSingleton<LifeAcquirableVehicleManagerClass,ESingletonType_lifeAcquirableVehicleManager,ECageType_End> LifeAcquirableVehicleManagerSingleton;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type LifeAcquirableVehicleManagerClass virtual table[15];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
extern __vtbl_ptr_type IInterface virtual table[3];

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
LifeAcquirableVehicleManagerAutoPtrClass lifeAcquirableVehicleManagerGetSingleton();
LifeAcquirableVehicleManagerAutoPtrClass lifeAcquirableVehicleManagerNew();
void lifeAcquirableVehicleManagerDelete(LifeAcquirableVehicleManagerAutoPtrClass &lifeAcquirableVehicleManagerAutoPtr);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CHamsterObjectCreator<LifeAcquirableVehicleManagerClass, LifeAcquirableVehicleManagerClass>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void LifeAcquirableVehicleManagerClass::~LifeAcquirableVehicleManagerClass(int __in_chrg);
void void hamster::DeleteSingletonObjectVar<LifeAcquirableVehicleManagerClass>(ESingletonType eSingletonType);
void void fuz::fixed_list<life_vehicle_acquisition::SVehicle, 32, ri::fuz_container_failure_policy>::remove_if<LifeAcquirableVehicleManagerFindIfSameVehicleClass>(LifeAcquirableVehicleManagerFindIfSameVehicleClass pred);
void _GLOBAL_$I$create_node__Q22rit9singleton1Z19SLifeEventDebuggingz__Projects_Driver4_Life_AcquirableVehicleManager_lifeAcquirableVehicleManager.cppqDaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACQUIRABLEVEHICLEMANAGER_LIFEACQUIRABLEVEHICLEMANAGER_H
