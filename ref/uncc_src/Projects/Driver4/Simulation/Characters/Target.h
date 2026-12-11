// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_TARGET_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_TARGET_H

struct CTarget {
	float m_fTimeSinceDeath;
private:
	MAv4 m_vecPosition;
	ETargetType m_eType;
	float m_fScale;
	union {
	private:
		ICharacter *m_p_Character;
		AIVehicleClass *m_p_aiVehicle;
		AIManagerCharacterClass *m_p_aiCharacter;
		CNetworkCharacter *m_p_netCharacter;
		CNetworkVehicle *m_p_netVehicle;
		PedestrianClass *m_p_Pedestrian;
		AIFelonySystemPatrolCharacterClass *m_p_felCharacter;
		AIFelonySystemPatrolVehicleClass *m_p_felVehicle;
		CLifeInstance_Vehicle *m_p_lsVehicle;
		CLifeInstance_Character *m_p_lsCharacter;
		ILifeActor_Prop *m_p_lsProp;
		CLifeActor_Helicopter *m_p_lsHelicopter;
		AIHelicopterClass *m_p_felHelicopter;
	};
	CAutoPtr<CTarget,int> m_p_targetNext;
	CAutoPtr<CTarget,int> m_p_targetPrev;
	
public:
	CTarget& operator=();
	CTarget();
	CTarget();
	CTarget(CTarget*, int, void);
	bool IsValid();
	void Invalidate();
	void SetAsPosition(MAv4ref pos);
	MAv4 GetPosition();
	void InvalidateIfMatches(void *p_vObject, ETargetType eType);
	float GetScale();
	float GetHealth();
	bool IsAggressiveToPlayer();
	Instance* GetInstance();
	PHobject* GetPhysicsObject();
	void SetAsCharacter(CAutoPtr<ICharacter,int> character);
	CAutoPtr<ICharacter,int> GetCharacter();
	ETargetType GetType();
	void AssignTarget(CAutoPtr<CTarget,int> p_NewTarget);
	void AssignTarget();
	void SetAsAICharacter(CAutoPtr<AIManagerCharacterClass,int> p_aiCharacter);
	void SetAsAIVehicle(CAutoPtr<AIVehicleClass,int> p_aiVehicle);
	void SetAsNetworkVehicle(CNetworkVehicle *p_netVehicle);
	void SetAsNetworkCharacter(CNetworkCharacter *p_netCharacter);
	void SetAsPedestrian(CAutoPtr<PedestrianClass,int> p_pedestrian);
	CAutoPtr<PedestrianClass,int> GetPedestrianPtr();
	void SetAsFelonyVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> p_felVehicle);
	void SetAsFelonyCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> p_felCharacter);
	void SetAsFelonyHelicopter(CAutoPtr<AIHelicopterClass,int> p_felHelicopter);
	void SetAsLifeSystemCharacter(CAutoPtr<CLifeInstance_Character,int> p_lsCharacter);
	void SetAsLifeSystemVehicle(CAutoPtr<CLifeInstance_Vehicle,int> p_lsVehicle);
	void SetAsLifeSystemProp(CAutoPtr<ILifeActor_Prop,int> p_lsProp);
	void SetAsLifeSystemHelicopter(CAutoPtr<CLifeActor_Helicopter,int> p_lsHelicopter);
	void SetNextItem();
	void SetPrevItem();
	CAutoPtr<CTarget,int> GetNextItem();
	CAutoPtr<CTarget,int> GetPrevItem();
	bool operator==(CTarget &targetRef);
	bool operator!=(CTarget &targetRef);
	bool Matches(CTarget &targetRef);
	bool Matches();
	CAutoPtr<ICharacter,int> GetICharacter();
	CAutoPtr<IVehicle,int> GetIVehicle();
private:
	MAv4 GetPosition_Internal();
	float GetScale_Internal();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CFactory<CTarget,EFactoryType_CharacterTarget,ECageType_CharacterTarget> factory_CharacterTarget;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CTarget::~CTarget(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CTarget, CTarget, 23>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_Target.cpp1Eaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_TARGET_H
