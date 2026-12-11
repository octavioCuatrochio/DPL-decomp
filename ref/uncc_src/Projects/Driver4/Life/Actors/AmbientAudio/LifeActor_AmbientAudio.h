// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_AMBIENTAUDIO_LIFEACTOR_AMBIENTAUDIO_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_AMBIENTAUDIO_LIFEACTOR_AMBIENTAUDIO_H

extern __vtbl_ptr_type CLifeActor_AmbientAudio::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeActor_AmbientAudio virtual table[11];
extern CFactory<CLifeActor_AmbientAudio,EFactoryType_LifeActor_AmbientAudio,ECageType_LifeSystemActors_Small> factorytype_lifeactor_AmbientAudio;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeActor_AmbientAudio::~CLifeActor_AmbientAudio(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_AmbientAudio, ILifeActor, 30>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_AmbientAudio_LifeActor_AmbientAudio.cppvraaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_AMBIENTAUDIO_LIFEACTOR_AMBIENTAUDIO_H
