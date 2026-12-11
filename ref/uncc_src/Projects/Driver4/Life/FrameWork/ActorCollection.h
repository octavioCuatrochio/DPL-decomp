// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORCOLLECTION_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORCOLLECTION_H

extern CFactory<CLifeActorCollection<1024>,EFactoryType_LifeActorCollection,ECageType_LifeActorCollection> actor_collection;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CLifeActorCollection<1024> virtual table[10];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CCagedObjectCreator<CLifeActorCollection<1024>, ILifeActorCollection, 28>::Create();
void CLifeActorCollection<1024>::~CLifeActorCollection(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorCollection.cppapaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORCOLLECTION_H
