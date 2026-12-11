// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_RESTARTPOINT_LIFEACTOR_RESTARTPOINT_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_RESTARTPOINT_LIFEACTOR_RESTARTPOINT_H

extern __vtbl_ptr_type CLifeActor_RestartPoint virtual table[11];
extern CFactory<CLifeActor_RestartPoint,EFactoryType_LifeActor_RestartPoint,ECageType_LifeSystemActors_Small> factory_lifeActor_restartpoint;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeActor_RestartPoint::~CLifeActor_RestartPoint(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_RestartPoint, ILifeActor, 30>::Create();
void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_RestartPoint_LifeActor_RestartPoint.cpp3Eaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_RESTARTPOINT_LIFEACTOR_RESTARTPOINT_H
