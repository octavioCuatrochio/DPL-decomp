// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AIANTITARGET_H
#define PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AIANTITARGET_H

struct CAutoPtr<ILifeActor,int> {
	ILifeActor *m_pPointer;
	
	CAutoPtr<ILifeActor,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeActor,int>& operator=();
	ILifeActor* operator->();
	ILifeActor* operator ILifeActor *();
	bool operator<();
};

struct AIChaseAntiTargetClass {
private:
	CAutoPtr<const CCharacter,int> m_piAntiTargetCharacter;
	CAutoPtr<const IMovingObject,int> m_piAntiTargetMovingObject;
	MAv4 m_vec4AntiTargetPosition;
	AntiTargetTypeEnum eAntiTargetType;
	MAreal m_rRepulsionStrength;
	MAreal m_rRepulsionRangeSquared;
	
public:
	AIChaseAntiTargetClass& operator=();
	AIChaseAntiTargetClass();
	AIChaseAntiTargetClass();
	AIChaseAntiTargetClass();
	AIChaseAntiTargetClass();
	AIChaseAntiTargetClass();
	AntiTargetTypeEnum GetAntiTargetType();
	CAutoPtr<const CCharacter,int> GetAntiTargetCharacter();
	void SetAntiTargetCharacter();
	CAutoPtr<const IMovingObject,int> GetAntiTargetMovingObject();
	void SetAntiTargetMovingObject();
	void SetAntiTargetPosition();
	MAreal GetAntiTargetHeading();
	MAv4 GetAntiTargetHeadingVector();
	MAreal GetAntiTargetSpeed();
	MAv4 GetAntiTargetPosition();
	MAreal GetAntiTargetRepulsionStrength();
	void SetAntiTargetRepulsionStrength();
	MAreal GetAntiTargetRepulsionRangeSquared();
	void SetAntiTargetRepulsionRangeSquared();
};

struct CLife_AIAntiTarget : ISpoolableMissionObject {
private:
	CAutoPtr<AIChaseAntiTargetClass,int> m_pAITargetObject;
	CAutoPtr<ILifeActor,int> m_pActor;
	CAutoPtr<IMovingObject,int> m_pMovingObject;
	MAv4 m_v4Position;
	CAutoPtr<ILifeInstance_Character,int> m_pCharacter;
	uint16 m_refCount;
	CVirtualVehicle m_virtual;
	bool m_useSpoolHandler;
	CSpoolableMissionObject m_spoolHandler;
	
public:
	CLife_AIAntiTarget& operator=();
	CLife_AIAntiTarget();
	CLife_AIAntiTarget();
	/* vtable[1] */ virtual CLife_AIAntiTarget(CLife_AIAntiTarget*, int, void);
	void SetTarget(CAutoPtr<ILifeActor,int> pActor);
	CAutoPtr<ILifeActor,int> GetCharacterActor();
	CAutoPtr<AIChaseAntiTargetClass,int> GetAIObject();
	MAv4 GetTargetPosition();
	void SetUsed();
	void SetUnused();
	bool IsUsed();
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
private:
	void SetCharacterTarget(CAutoPtr<ILifeActor,int> pCharacterActor);
	void SetTargetMovingObject(CAutoPtr<ILifeActor,int> pMovingObject);
	void SetTargetPosition(CAutoPtr<ILifeActor,int> pActor);
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLife_AIAntiTarget virtual table[15];
extern CFactory<CLife_AIAntiTarget,EFactoryType_Life_AIAntiTarget,ECageType_Life_AIAntiTarget> factory_life_aiAntitarget;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type CVirtualVehicle virtual table[27];
extern __vtbl_ptr_type CSpoolableMissionObject virtual table[15];
extern __vtbl_ptr_type IInterface virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CCagedObjectCreator<CLife_AIAntiTarget, CLife_AIAntiTarget, 45>::Create();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CLife_AIAntiTarget::~CLife_AIAntiTarget(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
void CSpoolableMissionObject::~CSpoolableMissionObject(int __in_chrg);
void CVirtualVehicle::~CVirtualVehicle(int __in_chrg);
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void void hamster::SHamsterDelete::operator()<AIChaseAntiTargetClass>(AIChaseAntiTargetClass *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIAntiTarget.cpplBaaaa();

#endif // PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AIANTITARGET_H
