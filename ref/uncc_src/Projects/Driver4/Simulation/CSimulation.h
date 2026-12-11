// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CSIMULATION_H
#define PROJECTS_DRIVER4_SIMULATION_CSIMULATION_H

typedef fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class,10,ri::fuz_container_failure_policy> ListClass;

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	FelonySystemChaseStatusClass *m_felonySystemChaseStatusPtr;
	ListClass m_characterDataList;
	float m_satelliteInitialAngle;
	unsigned int m_numberOfWarnSteps;
	bool m_everMeleed;
	
public:
	Class& operator=();
	Class();
	Class(Class*, int, void);
private:
	Class();
public:
	FelonySystemChaseStatusClass& felonySystemChaseStatus();
	ListClass& characterDataList();
	bool addCharacterPossible();
private:
	void addCharacter();
	void removeCharacter();
public:
	void arrest();
	bool arrestOpportunity();
	float satelliteInitialAngle();
	unsigned int numberOfWarnSteps();
	bool everMeleed();
private:
	void step();
};

struct fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[1104];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Class& get_node_value(/* parameters unknown */);
	static Class& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Cop::Character::Class,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Class& front();
	Class& front();
	Class& back();
	Class& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	Class& operator*();
	Class* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

typedef fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> FelonAnonymousListClass;
typedef fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> FelonSuspectListClass;

struct fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[40];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Class& get_node_value(/* parameters unknown */);
	static Class& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Class& front();
	Class& front();
	Class& back();
	Class& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Cop::Felon::Anonymous::Class,4,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	Class value;
};

struct fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[225];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Class& get_node_value(/* parameters unknown */);
	static Class& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Class& front();
	Class& front();
	Class& back();
	Class& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	CharacterListClass m_characterList;
	FelonAnonymousListClass m_felonAnonymousList;
	FelonSuspectListClass m_felonSuspectList;
	HamsterRandomClass m_hamsterRandom;
	unsigned int m_numberOfStepsUntilSound;
	
public:
	Class& operator=();
	Class();
	Class(Class*, int, void);
	Class();
	CharacterListClass& characterList();
	FelonAnonymousListClass& felonAnonymousList();
	FelonSuspectListClass& felonSuspectList();
	HamsterRandomClass& hamsterRandom();
	unsigned int numberOfStepsUntilSound();
	void characterSetWeapon(CCharacter &cCharacter, EWeapons weapon);
	void characterSetShouldArrest(CCharacter &cCharacter);
	void characterClearShouldArrest(CCharacter &cCharacter);
	void characterGetInToVehicle(CCharacter &cCharacter, CAutoPtr<IVehicle,int> vehiclePtr, EVehicleDoor vehicleDoor);
	void characterGetOutOfVehicle(CCharacter &cCharacter);
	void characterSetNoFelon(CCharacter &cCharacter);
	void characterInvestigateAnonymousFelon(CCharacter &cCharacter, MAv4 &position);
	void characterRespondToFelonSuspect(CCharacter &cCharacter, FelonySystemChaseStatusClass &felonySystemChaseStatus);
	void removeFelonSuspect(FelonySystemChaseStatusClass &felonySystemChaseStatus);
private:
	void disassociateCharacter(Class &character);
public:
	void removeCharacter();
	void vehicleAboutToBeDeleted(CAutoPtr<const IVehicle,int> vehiclePtr);
	void step();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Class& operator*();
	Class* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class, 48, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	Class& operator*();
	Class* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Cop::Felon::Suspect::Class,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Class& operator*();
	Class* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	Class& operator*();
	Class* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct ISimulation : IInterface {
	ISimulation& operator=();
	ISimulation();
	ISimulation();
	/* vtable[1] */ virtual ISimulation(ISimulation*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void Step();
	/* vtable[4] */ virtual void Draw();
	/* vtable[5] */ virtual void AIManagerMaximisePopulationOfVehicles();
	/* vtable[6] */ virtual time& constructionTime();
};

extern bool g_SimulationPaused;
extern bool nSimulation::g_bSimulationValid;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CSimulation virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CSimulation,ESingletonType_Simulation,ECageType_End> singleton_Simulation;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

void CSimulation::~CSimulation(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment);
bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(StaticNonPhysical &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment);
fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment);
void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment);
void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment);
void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val);
bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment);
void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container);
void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container);
void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container);
void void hamster::SHamsterDelete::operator()<MovingObjectManagerClass>(MovingObjectManagerClass *pPointer);
void AI::Cop::Class::~Class(int __in_chrg);
void nSimulation::SetSimulationValid();
void nSimulation::SetSimulationInvalid();
bool nSimulation::IsSimulationValid();
void void hamster::DeleteSingletonObjectVar<IFelonyManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<ICopCarAIManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<AIPedestrianManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<AITrafficlightSingletonClass>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCharacterManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CCharacterTargetManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IWeaponsStore>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CParticleEffectSearchManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CTrafficLightManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<Ikillkillkill>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CTerrainSearch>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<StaticInstanceManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<AnimatedObjectManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<FragmentManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<LightingEnvironment>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<PropManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<IInputManager_detail>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CWaterManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CProjectedMeshManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<MovingObjectManagerClass>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CSimulation, ISimulation>::Create();
fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Cop::Character::Class, 48, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Cop::Character::Class,48,ri::fuz_container_failure_policy> &rhs);
void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::clear();
void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::push_back(Class &val);
fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Cop::Felon::Suspect::Class, 5, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Cop::Felon::Suspect::Class,5,ri::fuz_container_failure_policy> &rhs);
void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::~fixed_list(int __in_chrg);
void void fuz::memory_op::resolve_trivial<false>::destruct_iterator_range<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >(fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from, fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to);
fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy>* fuz::fixed_list<AI::Cop::Character::Class *, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> &rhs);
void fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate(fixed_list_node_pointers *ptr);
void fuz::fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class, 10, ri::fuz_container_failure_policy>::push_back(Class &val);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_CSimulation.cppqCaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CSIMULATION_H
