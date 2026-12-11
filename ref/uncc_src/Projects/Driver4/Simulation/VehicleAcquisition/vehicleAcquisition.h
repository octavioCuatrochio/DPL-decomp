// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_VEHICLEACQUISITION_VEHICLEACQUISITION_H
#define PROJECTS_DRIVER4_SIMULATION_VEHICLEACQUISITION_VEHICLEACQUISITION_H

typedef VehicleAcquisitionClass *VehicleAcquisitionAutoPtrClass;

struct VehicleAcquisitionClass : AcquirableVehicleManagerInterface {
	VehicleAcquisitionClass& operator=();
	VehicleAcquisitionClass();
	VehicleAcquisitionClass();
	/* vtable[1] */ virtual VehicleAcquisitionClass(VehicleAcquisitionClass*, int, void);
	/* vtable[4] */ virtual unsigned int acquirableVehicleManagerNumberOfVehicles();
	/* vtable[5] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerVehicle(unsigned int index);
	/* vtable[2] */ virtual float acquirableVehicleManagerMaximumHeight();
	float acquirableVehicleManagerDefaultMaximumDistance();
	/* vtable[6] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed);
	/* vtable[3] */ virtual float acquirableVehicleManagerMaximumDistance();
	/* vtable[7] */ virtual void acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
	/* vtable[8] */ virtual void acquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr);
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type VehicleAcquisitionClass virtual table[10];
extern CSingleton<VehicleAcquisitionClass,ESingletonType_vehicleAcquisition,ECageType_End> VehicleAcquisitionSingleton;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void VehicleAcquisitionClass::~VehicleAcquisitionClass(int __in_chrg);
VehicleAcquisitionAutoPtrClass vehicleAcquisitionGetSingleton();
VehicleAcquisitionAutoPtrClass vehicleAcquisitionNew();
void vehicleAcquisitionDelete(VehicleAcquisitionAutoPtrClass &vehicleAcquisitionAutoPtr);
creator_function_return_type hamster::CHamsterObjectCreator<VehicleAcquisitionClass, VehicleAcquisitionClass>::Create();
void void hamster::DeleteSingletonObjectVar<VehicleAcquisitionClass>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_VehicleAcquisition_vehicleAcquisition.cppDFaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_VEHICLEACQUISITION_VEHICLEACQUISITION_H
