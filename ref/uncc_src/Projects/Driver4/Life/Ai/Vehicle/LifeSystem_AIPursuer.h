// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AIPURSUER_H
#define PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AIPURSUER_H

struct CLife_AIPursuer : ISpoolableMissionObject, IVirtualObject {
private:
	CAutoPtr<AIChasePursuerClass,int> m_pPursuer;
	CVirtualVehicle m_virtual;
	CSpoolableMissionObject m_spoolHandler;
	CAutoPtr<ILifeActor,int> m_characterActor;
	CAutoPtr<ILifeInstance_Character,int> m_lifePursuerObject;
	int m_usedCount;
	
public:
	CLife_AIPursuer& operator=();
	CLife_AIPursuer();
	CLife_AIPursuer();
	/* vtable[1] */ virtual CLife_AIPursuer(CLife_AIPursuer*, int, void);
	void Initialise(CAutoPtr<ILifeActor,int> pActor);
	/* vtable[2] */ virtual bool Create();
	/* vtable[3] */ virtual void Delete();
	/* vtable[4] */ virtual bool IsCoreCreatePossible();
	/* vtable[5] */ virtual void CoreCreate();
	/* vtable[6] */ virtual void CoreDelete();
	/* vtable[7] */ virtual void SetUnowned();
	/* vtable[8] */ virtual bool IsOwned();
	/* vtable[11] */ virtual bool IsWorldObjectCreated();
	/* vtable[13] */ virtual CSpoolableMissionObject* GetSpoolHandler();
	/* vtable[12] */ virtual bool IsCreated();
	/* vtable[2] */ virtual void CreateVirtualObject();
	/* vtable[3] */ virtual void DeleteVirtualObject();
	/* vtable[4] */ virtual bool SafeToDevirtualise();
	/* vtable[5] */ virtual IMovingObject* GetVirtualMovingObject();
	CAutoPtr<AIChasePursuerClass,int> GetAIObject();
	CAutoPtr<ILifeActor,int> GetActor();
	MAv4 GetPosition();
	bool IsInPursuit();
	bool IsUsed();
	void SetUsed();
	void SetUnused();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLife_AIPursuer::IVirtualObject virtual table[7];
extern __vtbl_ptr_type CLife_AIPursuer virtual table[15];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLife_AIPursuer,EFactoryType_Life_AIPursuer,ECageType_Life_AIPursuer> factory_life_aipursuer;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type CVirtualVehicle virtual table[27];
extern __vtbl_ptr_type CSpoolableMissionObject virtual table[15];

void CLife_AIPursuer::~CLife_AIPursuer(int __in_chrg);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CCagedObjectCreator<CLife_AIPursuer, CLife_AIPursuer, 43>::Create();
deleter_node*& ri_detail::singleton::deleter_list_begin();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<AIChasePursuerClass>(AIChasePursuerClass *pPointer);
void ri_detail::singleton::delete_all();
void CSpoolableMissionObject::~CSpoolableMissionObject(int __in_chrg);
void CVirtualVehicle::~CVirtualVehicle(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIPursuer.cppyCaaaa();

#endif // PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AIPURSUER_H
