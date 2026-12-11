// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_PROP_LIFEACTOR_PROP_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_PROP_LIFEACTOR_PROP_H

enum ESmashResult {
	ESmashResult_Unaffected = 0,
	ESmashResult_Broken = 1,
	ESmashResult_Destroyed = 2
};

struct ILifeActor_Prop : ILifeActor {
	ILifeActor_Prop& operator=();
	ILifeActor_Prop();
	ILifeActor_Prop();
	/* vtable[1] */ virtual ILifeActor_Prop(ILifeActor_Prop*, int, void);
	/* vtable[10] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual MAv4 GetPosition();
	/* vtable[12] */ virtual bool IsSmashed();
	/* vtable[13] */ virtual bool IsDestroyed();
	/* vtable[14] */ virtual void HideProp();
	/* vtable[15] */ virtual void AnimateProp();
	/* vtable[16] */ virtual void StopAnimation();
	/* vtable[17] */ virtual bool IsAnimating();
	/* vtable[18] */ virtual Instance* GetInstance();
	/* vtable[19] */ virtual void Move();
};

extern __vtbl_ptr_type CLifeActor_Prop::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeActor_Prop::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type CLifeActor_Prop::prop::ICallbackReceiver virtual table[8];
extern __vtbl_ptr_type CLifeActor_Prop virtual table[21];
extern CFactory<CLifeActor_Prop,EFactoryType_LifeActor_Prop,ECageType_LifeSystemActors_Small> factory_lifeActor_prop;
extern Handle g_propHack;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type prop::ICallbackReceiver virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeActor_Prop::~CLifeActor_Prop(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Prop, ILifeActor, 30>::Create();
void prop::ICallbackReceiver::~ICallbackReceiver(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Prop_LifeActor_Prop.cppaGaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_PROP_LIFEACTOR_PROP_H
