// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_SWITCH_LIFEACTOR_SWITCH_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_SWITCH_LIFEACTOR_SWITCH_H

struct CLifeActor_Switch : ILifeActor, ILifeEntity {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	Input m_input;
	uint64 m_uid;
	int m_sleep;
	bool m_bPressed;
	
public:
	CLifeActor_Switch& operator=();
	CLifeActor_Switch();
	CLifeActor_Switch();
	/* vtable[1] */ virtual CLifeActor_Switch(CLifeActor_Switch*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	bool IsPressed();
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeActor_Switch::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeActor_Switch virtual table[11];
extern CFactory<CLifeActor_Switch,EFactoryType_LifeActor_Switch,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Switch;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void CLifeActor_Switch::~CLifeActor_Switch(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Switch, ILifeActor, 30>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Switch_LifeActor_Switch.cppwQaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_SWITCH_LIFEACTOR_SWITCH_H
