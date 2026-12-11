// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_TEXT_SPOOLINGTEXTMANAGER_H
#define PROJECTS_DRIVER4_DATA_TEXT_SPOOLINGTEXTMANAGER_H

extern __vtbl_ptr_type SpoolingTextManager virtual table[8];
extern CSingleton<SpoolingTextManager,ESingletonType_SpoolingTextManager,ECageType_End> singleton_SpoolingTextManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void SpoolingTextManager::~SpoolingTextManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<SpoolingTextManager, IChunkDataManager>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_Text_SpoolingTextManager.cppBCaaaa();

#endif // PROJECTS_DRIVER4_DATA_TEXT_SPOOLINGTEXTMANAGER_H
