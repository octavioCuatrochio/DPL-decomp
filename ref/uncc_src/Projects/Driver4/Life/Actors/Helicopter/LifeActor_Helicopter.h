// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_HELICOPTER_LIFEACTOR_HELICOPTER_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_HELICOPTER_LIFEACTOR_HELICOPTER_H

struct CLifeActor_Helicopter : ILifeActor, QueryGameInterface<IGetPosition> {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	int m_iHelicopterType;
	CAutoPtr<AIHelicopterClass,int> m_helicopter;
	uint64 m_uid;
	bool m_created;
	
public:
	CLifeActor_Helicopter& operator=();
	CLifeActor_Helicopter();
	CLifeActor_Helicopter();
	/* vtable[1] */ virtual CLifeActor_Helicopter(CLifeActor_Helicopter*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	CAutoPtr<AIHelicopterClass,int> GetAIHelicopterObject();
	/* vtable[3] */ virtual MAv4 GetPosition();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeActor_Helicopter::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeActor_Helicopter::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type CLifeActor_Helicopter virtual table[11];
extern CFactory<CLifeActor_Helicopter,EFactoryType_LifeActor_Helicopter,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Helicopter;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Helicopter, ILifeActor, 30>::Create();
void CLifeActor_Helicopter::~CLifeActor_Helicopter(int __in_chrg);
void void hamster::SHamsterDelete::operator()<AIHelicopterClass>(AIHelicopterClass *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Helicopter_LifeActor_Helicopter.cpptIaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_HELICOPTER_LIFEACTOR_HELICOPTER_H
