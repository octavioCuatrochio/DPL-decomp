// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_SPECIALEFFECT_LIFEACTOR_SPECIALEFFECT_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_SPECIALEFFECT_LIFEACTOR_SPECIALEFFECT_H

extern __vtbl_ptr_type CLifeActor_SpecialEffect::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeActor_SpecialEffect virtual table[11];
extern CFactory<CLifeActor_SpecialEffect,EFactoryType_LifeActor_SpecialEffect,ECageType_LifeSystemActors_Small> factorytype_lifeactor_SpecialEffect;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeActor_SpecialEffect::~CLifeActor_SpecialEffect(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_SpecialEffect, ILifeActor, 30>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_SpecialEffect_LifeActor_SpecialEffect.cppHJaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_SPECIALEFFECT_LIFEACTOR_SPECIALEFFECT_H
