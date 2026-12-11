// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_ROUTEFIND_CREGIONROUTEFINDMODULE_H
#define PROJECTS_DRIVER4_DATA_ROUTEFIND_CREGIONROUTEFINDMODULE_H

extern __vtbl_ptr_type CRegionRoutefindModule virtual table[8];
extern CFactory<CRegionRoutefindModule,EFactoryType_RegionRoutefindModule,ECageType_End> factory_RegionRoutefindModule;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];

void CRegionRoutefindModule::~CRegionRoutefindModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CRegionRoutefindModule, IChunkDataModule>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Routefind_CRegionRoutefindModule.cpp1waaaa();

#endif // PROJECTS_DRIVER4_DATA_ROUTEFIND_CREGIONROUTEFINDMODULE_H
