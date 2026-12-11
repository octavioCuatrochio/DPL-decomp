// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIANSTATE_H
#define PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIANSTATE_H

enum BehaviourPersistence {
	Persist_Repeat = 0,
	Persist_Reissue = 1,
	Persist_Forever = 2
};

struct PedestrianAction {
	ePedestrianAction eAction;
	MAreal rTime;
	BehaviourPersistence m_ePersist;
	uint8 m_uiCount;
};

enum ePedestrianReaction {
	eREACT_NONE = 0,
	eREACT_WAIT_FOREVER = 1,
	eREACT_RUN_FROM_GUN_SEEN = 2,
	eREACT_RUN_FROM_GUN_HEARD = 3,
	eREACT_SHOOT_AT_SOMEONE = 4,
	eREACT_TURN_180 = 5,
	eREACT_SWAP_DIRECTION_WITH = 6,
	eREACT_SWAP_PAVEMENT_SIDE = 7,
	eREACT_AVOID_MOVING_OBJECT = 8,
	eREACT_GET_OUT_OF_WAY = 9,
	eREACT_CAR_SHOCK = 10,
	eREACT_GOTO_NEAREST_ROAD = 11,
	eREACT_GREEN_CROSS_CODE = 12,
	eREACT_WAIT_SHORT = 13,
	eREACT_CHAT = 14,
	eREACT_MELEE = 15,
	eREACT_CAR_LEFT_OWN_ACCORD = 16,
	eREACT_CAR_JACKED_PASSIVE_RUN = 17,
	eREACT_CAR_JACKED_AGGRESSIVE_ATTACK = 18,
	eREACT_HIT_BY_CAR_PASSIVE = 19,
	eREACT_HIT_BY_CAR_AGGRESSIVE = 20,
	eREACT_SHOT_MISS_PASSIVE = 21,
	eREACT_SHOT_MISS_AGGRESSIVE_SHOOT = 22,
	eREACT_SHOT_MISS_AGGRESSIVE_MELEE = 23,
	eREACT_SHOT_HIT_PASSIVE = 24,
	eREACT_SHOT_HIT_AGGRESSIVE_SHOOT = 25,
	eREACT_SHOT_HIT_AGGRESSIVE_MELEE = 26,
	eREACT_MELEED_PASSIVE = 27,
	eREACT_MELEED_AGGRESSIVE_SHOOT = 28,
	eREACT_MELEED_AGGRESSIVE_MELEE = 29,
	eREACT_TARGETED_PASSIVE_COWER = 30,
	eREACT_TARGETED_PASSIVE_RUN = 31,
	eREACT_TARGETED_AGRESSIVE_THREATEN = 32,
	eREACT_TARGETED_AGRESSIVE_ATTACK = 33,
	eREACT_BIDI_BLOCKED = 34,
	eREACT_NUMBER_OF = 35
};

struct Personality_State_Reaction_Class {
private:
	ePedestrianReaction *m_pActions;
	int m_ui8Num;
	
public:
	Personality_State_Reaction_Class(ePedestrianReaction *INpActions, int arraySize);
	Personality_State_Reaction_Class();
	Personality_State_Reaction_Class();
	ePedestrianReaction PedestrianReaction();
	void operator=(Personality_State_Reaction_Class &pCopied);
};

struct fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	ePedestrianReaction& front();
	ePedestrianReaction& front();
	ePedestrianReaction& back();
	ePedestrianReaction& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct PersonalityClass {
private:
	ePedestrianReaction eACT_None[1];
	Personality_State_Reaction_Class ACT_None;
	ePedestrianReaction eACT_Worried[1];
	Personality_State_Reaction_Class ACT_Worried;
	ePedestrianReaction eACT_Scared[1];
	Personality_State_Reaction_Class ACT_Scared;
	ePedestrianReaction eACT_Lost[1];
	Personality_State_Reaction_Class ACT_Lost;
	ePedestrianReaction eACT_Gun_Fight[11];
	Personality_State_Reaction_Class ACT_Gun_Fight;
	ePedestrianReaction eACT_Is_Blocked_Passive[4];
	Personality_State_Reaction_Class ACT_Is_Blocked_Passive;
	ePedestrianReaction eACT_Is_Blocked_Agressive[5];
	Personality_State_Reaction_Class ACT_Is_Blocked_Agressive;
	ePedestrianReaction eACT_Avoid_Moving_Object[1];
	Personality_State_Reaction_Class ACT_Avoid_Moving_Object;
	ePedestrianReaction eACT_Bumped[1];
	Personality_State_Reaction_Class ACT_Bumped;
	ePedestrianReaction eACT_Car_Jacked_Passive[1];
	Personality_State_Reaction_Class ACT_Car_Jacked_Passive;
	ePedestrianReaction eACT_Car_Jacked_Aggressive[1];
	Personality_State_Reaction_Class ACT_Car_Jacked_Aggressive;
	ePedestrianReaction eACT_Hit_By_Car_Passive[1];
	Personality_State_Reaction_Class ACT_Hit_By_Car_Passive;
	ePedestrianReaction eACT_Hit_By_Car_Aggressive[1];
	Personality_State_Reaction_Class ACT_Hit_By_Car_Aggressive;
	ePedestrianReaction eACT_Shot_Miss_Passive[1];
	Personality_State_Reaction_Class ACT_Shot_Miss_Passive;
	ePedestrianReaction eACT_Shot_Miss_Agressive[2];
	Personality_State_Reaction_Class ACT_Shot_Miss_Aggressive;
	ePedestrianReaction eACT_Shot_Hit_Passive[1];
	Personality_State_Reaction_Class ACT_Shot_Hit_Passive;
	ePedestrianReaction eACT_Shot_Hit_Aggressive[2];
	Personality_State_Reaction_Class ACT_Shot_Hit_Aggressive;
	ePedestrianReaction eACT_Meleed_Passive[1];
	Personality_State_Reaction_Class ACT_Meleed_Passive;
	ePedestrianReaction eACT_Meleed_Aggressive[2];
	Personality_State_Reaction_Class ACT_Meleed_Aggressive;
	ePedestrianReaction eACT_Targeted_Passive[2];
	Personality_State_Reaction_Class ACT_Targeted_Passive;
	ePedestrianReaction eACT_Targeted_Aggressive[2];
	Personality_State_Reaction_Class ACT_Targeted_Aggressive;
	ePedestrianReaction eACT_BIDI_Blocked[1];
	Personality_State_Reaction_Class ACT_BIDI_Blocked;
	Personality_State_Reaction_Class Personality_State_Reaction_Matrix[16][3];
	fixed_list<ePedestrianReaction,35,ri::fuz_container_failure_policy> m_tReactionBuffer;
	
public:
	PersonalityClass& operator=();
	PersonalityClass();
	PersonalityClass(PersonalityClass*, int, void);
	PersonalityClass();
	void initialise();
	ePedestrianReaction GetReaction(uint16 INui16Personality, uint16 INui16State);
	void Overrides(uint16 &ui16State);
private:
	void fillArray(ePedestrianReaction *OUTeReaction, ePedestrianReaction *eReaction, int arraySize);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<ePedestrianReaction,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	ePedestrianReaction& operator*();
	ePedestrianReaction* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction,35,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ePedestrianReaction, 35, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CSingleton<PersonalityClass,ESingletonType_AIPersonalityManager,ECageType_End> singleton_AIPersonalityManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
PedestrianAction* PedestrianAction::PedestrianAction(ePedestrianAction INeAction, MAreal INrTime, BehaviourPersistence ePersist, uint8 uiCount);
creator_function_return_type hamster::CHamsterObjectCreator<PersonalityClass, PersonalityClass>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianState.cppFHaaaa();

#endif // PROJECTS_DRIVER4_AI_AIPEDESTRIAN_AIPEDESTRIANSTATE_H
