// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_ROADS_SOURCE_ROADS_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_ROADS_SOURCE_ROADS_H

struct IRoadData : IChunkDataManager, IChunkDataModule {
};

extern __vtbl_ptr_type CRoadData virtual table[7];
extern __vtbl_ptr_type CRoadData::IChunkDataModule virtual table[8];
extern CSingleton<CRoadData,ESingletonType_RoadData,ECageType_End> singleton_RoadData;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void CRoadData::~CRoadData(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CRoadData, IRoadData>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Roads_source_roads.cppWIaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_ROADS_SOURCE_ROADS_H
