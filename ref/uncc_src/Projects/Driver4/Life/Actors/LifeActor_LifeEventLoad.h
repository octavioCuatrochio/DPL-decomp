// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_LIFEACTOR_LIFEEVENTLOAD_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_LIFEACTOR_LIFEEVENTLOAD_H

extern __vtbl_ptr_type CLifeActor_LifeEventLoad::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeActor_LifeEventLoad::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type CLifeActor_LifeEventLoad::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeActor_LifeEventLoad virtual table[11];
extern CFactory<CLifeActor_LifeEventLoad,EFactoryType_LifeActor_LifeEventLoad,ECageType_LifeSystemActors_Small> factory_lifeActor_lifeEventLoad;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeActor_LifeEventLoad::~CLifeActor_LifeEventLoad(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_LifeEventLoad, ILifeActor, 30>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_LifeActor_LifeEventLoad.cppkHaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_LIFEACTOR_LIFEEVENTLOAD_H
