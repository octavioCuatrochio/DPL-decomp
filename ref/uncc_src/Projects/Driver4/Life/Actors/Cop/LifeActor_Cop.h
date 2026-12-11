// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_COP_LIFEACTOR_COP_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_COP_LIFEACTOR_COP_H

extern __vtbl_ptr_type CLifeActor_Cop virtual table[11];
extern CFactory<CLifeActor_Cop,EFactoryType_LifeActor_Cop,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Cop;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeActor_Cop::~CLifeActor_Cop(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Cop, ILifeActor, 30>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Cop_LifeActor_Cop.cpp1Faaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_COP_LIFEACTOR_COP_H
