// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_CIVILIAN_CAR_MANAGER_AICIVILIANCARMANAGER_H
#define PROJECTS_DRIVER4_AI_CIVILIAN_CAR_MANAGER_AICIVILIANCARMANAGER_H

typedef AICivilianCarManagerClass *AICivilianCarManagerAutoPtrClass;

struct Rep {
	size_t len;
	size_t res;
	size_t ref;
	bool selfish;
	
	Rep();
	Rep();
	char* data();
	char& operator[]();
	char* grab();
	void release();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
	static Rep* create(/* parameters unknown */);
	char* clone();
	void copy();
	void move();
	void set();
	static bool excess_slop(/* parameters unknown */);
	static size_t frob_size(/* parameters unknown */);
private:
	Rep& operator=();
};

union _Obj {
	_Obj *_M_free_list_link;
	char _M_client_data[1];
};

struct fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[3616];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AICivilianCarClass& get_node_value(/* parameters unknown */);
	static AICivilianCarClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AICivilianCarClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AICivilianCarClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AICivilianCarClass& front();
	AICivilianCarClass& front();
	AICivilianCarClass& back();
	AICivilianCarClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AICivilianCarClass,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AICivilianCarClass& operator*();
	AICivilianCarClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct array<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,1920> {
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > elems[1920];
	
	array<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,1920>& operator=();
	array();
	array();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* end();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *> rbegin();
	reverse_iterator<const fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *> rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *> rend();
	reverse_iterator<const fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *> rend();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator[]();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator[]();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& at();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& at();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& front();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& front();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& back();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& back();
	static size_t size(/* parameters unknown */);
	static bool empty(/* parameters unknown */);
	static size_t max_size(/* parameters unknown */);
	void swap();
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* data();
	void assign();
private:
	static void rangecheck(/* parameters unknown */);
};

struct AICivilianCarManagerClass {
private:
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> m_AICivilianCarList;
	array<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,1920> m_AICivilianCarListIteratorArray;
	unsigned int m_AICivilianCarListIteratorArrayIndex;
	
public:
	AICivilianCarManagerClass& operator=();
	AICivilianCarManagerClass();
	AICivilianCarManagerClass(AICivilianCarManagerClass*, int, void);
	AICivilianCarManagerClass();
	void AICivilianCarManagerReinitialise();
	bool AICivilianCarManagerAddAIVehicleIsPossible();
	AICivilianCarAutoPtrClass AICivilianCarManagerAddAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, Class &journey, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired);
	AICivilianCarAutoPtrClass AICivilianCarManagerAddAIVehicle();
	void AICivilianCarManagerRemoveAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr);
	unsigned int AICivilianCarManagerNumberOfAICivilianCars();
	AICivilianCarAutoPtrClass AICivilianCarManagerAICivilianCar(unsigned int index);
	void AICivilianCarManagerAICivilianCarUpdateClosestAIJourneyParameterInSyncWithHandling(bool approximateWheelGroundHeight);
	void AICivilianCarManagerManipulateCars(float timeSinceLastAICivilianCarManagerManipulateCars, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr, bool malarkey, MAv4ref malarkeyPosition, MAreal clusterFactor);
	bool IsSuitablePingLocation(Class *roadNormalLanePtr, MAreal parameter, MAreal minimumDistanceBetweenVehicles);
};

struct CChunkDataReceiver {
private:
	uint32 m_nChunkID;
	
public:
	CChunkDataReceiver& operator=();
	CChunkDataReceiver();
protected:
	CChunkDataReceiver();
	CChunkDataReceiver(CChunkDataReceiver*, int, void);
	CChunkDataReceiver();
	uint32 GetChunkID();
};

extern MAreal GainGrad;
extern MAreal TopSpeedReverse;
extern MAreal TopSpeedForward;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CSingleton<AICivilianCarManagerClass,ESingletonType_AICivilianCarManager,ECageType_End> AICivilianCarManagerSingleton;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void AICivilianCarManagerClass::~AICivilianCarManagerClass(int __in_chrg);
fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > * find<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > *, fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >(fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *__first, fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *__last, fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__val);
MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void AI::Civilian::Journey::Class::~Class(int __in_chrg);
AICivilianCarManagerAutoPtrClass AICivilianCarManagerGetSingleton();
bool AICivilianCarManagerNewPossible();
AICivilianCarManagerAutoPtrClass AICivilianCarManagerNew();
void AICivilianCarManagerDelete(AICivilianCarManagerAutoPtrClass &autoPtr);
float AICivilianCarManagerInterpolateBoundarySpeed(float nextBoundarySpeed, float previousBoundarySpeed, float boundaryLength, float boundaryPosition);
float AICivilianCarManagerBoundarySpeed(float AISplineLineLength);
void fuz::fixed_list<AICivilianCarClass, 32, ri::fuz_container_failure_policy>::push_front(AICivilianCarClass &val);
creator_function_return_type hamster::CHamsterObjectCreator<AICivilianCarManagerClass, AICivilianCarManagerClass>::Create();
void void hamster::DeleteSingletonObjectVar<AICivilianCarManagerClass>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_Car_Manager_AICivilianCarManager.cpppOaaaa();

#endif // PROJECTS_DRIVER4_AI_CIVILIAN_CAR_MANAGER_AICIVILIANCARMANAGER_H
