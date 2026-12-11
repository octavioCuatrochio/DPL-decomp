// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_DATA_CVEHICLESPECIFICATIONMANAGER_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_DATA_CVEHICLESPECIFICATIONMANAGER_H

struct IChunkDataManager : IInterface {
	IChunkDataManager& operator=();
	IChunkDataManager();
	IChunkDataManager();
	/* vtable[1] */ virtual IChunkDataManager(IChunkDataManager*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual void ModuleActive();
	/* vtable[5] */ virtual void ModuleInactive();
};

struct SOldVehicleHierarchyHeader {
	char m_sFileType[4];
	unsigned int m_dwUID[2];
	uint32 m_uiVersion;
	uint32 m_uiNumParts;
	uint32 m_nVehicleType;
	uint32 m_SizeOfPhysics;
	unsigned int pad[1];
};

struct IVehicleSpecification : CVehicleSpecification {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,fuz::fixed_list_node_pointers> *data;
};

extern __vtbl_ptr_type CVehicleSpecificationManager_Proper virtual table[27];
extern CSingleton<CVehicleSpecificationManager_Proper,ESingletonType_VehicleSpecificationManager,ECageType_End> singleton_vehicleSpecificationManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule> virtual table[27];
extern __vtbl_ptr_type IVehicleSpecificationManager_Data virtual table[27];
extern __vtbl_ptr_type IInterface virtual table[3];

CAutoPtr<IChunkDataModule,int> VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::CreateModule();
void VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule);
void CVehicleSpecificationManager_Proper::~CVehicleSpecificationManager_Proper(int __in_chrg);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,CVehicleSpecificationManager_Proper::sSpecificationInfo>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key);
sSpecificationInfo& fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key);
creator_function_return_type hamster::CHamsterObjectCreator<CVehicleSpecificationManager_Proper, IVehicleSpecificationManager>::Create();
void VehicleDataManagerBase<IVehicleSpecificationManager_Data, 12, IChunkDataModule>::~VehicleDataManagerBase(int __in_chrg);
void IVehicleSpecificationManager_Data::~IVehicleSpecificationManager_Data(int __in_chrg);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationManager.cppjLaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_DATA_CVEHICLESPECIFICATIONMANAGER_H
