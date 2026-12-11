// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_TESTVOLUME_CLIFEACTOR_TESTVOLUME_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_TESTVOLUME_CLIFEACTOR_TESTVOLUME_H

struct CLifeActor_TestVolume : ILifeActor {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	CAutoPtr<IZoneInstance,int> m_piZone;
	CAutoPtr<ILifeActor,int> m_pActorRef;
	uint64 m_UID;
	
public:
	CLifeActor_TestVolume& operator=();
	CLifeActor_TestVolume();
	CLifeActor_TestVolume();
	/* vtable[1] */ virtual CLifeActor_TestVolume(CLifeActor_TestVolume*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> piProperties, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[3] */ virtual uint64 GetUID();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type CLifeActor_TestVolume virtual table[11];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeActor_TestVolume,EFactoryType_LifeActor_TestVolume,ECageType_LifeSystemActors_Small> factory_lifeActor_testVolume;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
void IZoneInstance::~IZoneInstance(int __in_chrg);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CLifeActor_TestVolume::~CLifeActor_TestVolume(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_TestVolume, ILifeActor, 30>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void void hamster::SHamsterDelete::operator()<IZoneInstance>(IZoneInstance *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_TestVolume_CLifeActor_TestVolume.cppbCaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_TESTVOLUME_CLIFEACTOR_TESTVOLUME_H
