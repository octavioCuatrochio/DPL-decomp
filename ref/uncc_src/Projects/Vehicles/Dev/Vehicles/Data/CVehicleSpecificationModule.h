// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_DATA_CVEHICLESPECIFICATIONMODULE_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_DATA_CVEHICLESPECIFICATIONMODULE_H

struct IChunkDataModule : SDataModule {
	__vtbl_ptr_type *$vf9553;
	
	IChunkDataModule& operator=();
	IChunkDataModule();
	IChunkDataModule();
	/* vtable[1] */ virtual void RegisterData();
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
	/* vtable[6] */ virtual IChunkDataModule(IChunkDataModule*, int, void);
};

extern __vtbl_ptr_type {anonymous}::CVehicleSpecificationModule::IVehicleSpecificationModule virtual table[3];
extern __vtbl_ptr_type {anonymous}::CVehicleSpecificationModule virtual table[8];
extern CFactory<{anonymous}::CVehicleSpecificationModule,EFactoryType_VehicleSpecificationModule,ECageType_End> {anonymous}::factory_vehicleSpecificationModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void {anonymous}::CVehicleSpecificationModule::~CVehicleSpecificationModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<{anonymous}::CVehicleSpecificationModule, IChunkDataModule>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Data_CVehicleSpecificationModule.cpp8qbaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_DATA_CVEHICLESPECIFICATIONMODULE_H
