// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHMICROPATHFINDER_AISEARCHMICROPATHFINDER_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHMICROPATHFINDER_AISEARCHMICROPATHFINDER_H

struct AISearchMicroPathFinderClass {
private:
	AISearchPathFinderCellMapClass *m_pAISearchPathFinderCellMap;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> theAISearchAStar;
	AISearchPathFinderStateClass m_startStateA;
	AISearchPathFinderStateClass m_startStateB;
	AISearchPathFinderStateClass m_goalState;
	bool m_bNewSearchStarted;
	eSearchStatus searchStatus;
	uint8 m_uiStartStateArrayIndexHint;
	uint8 m_uiGoalStateArrayIndexHint;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> m_NearestCivTemporaryBlockages;
public:
	bool reverseOnly;
	bool forwardOnly;
	
	AISearchMicroPathFinderClass& operator=();
	AISearchMicroPathFinderClass();
	AISearchMicroPathFinderClass(AISearchMicroPathFinderClass*, int, void);
	AISearchMicroPathFinderClass();
	void Initialise(AISearchPathFinderCellMapClass &theCellMapIn, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &PathFinderMemIn);
	void SetMapPointer(AISearchPathFinderCellMapClass &theCellMapIn);
	bool UpdateStatus();
	bool UpdatePath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath, AIVector2FloatClass &targetPositionVector, uint8 targetHeight, MAreal targetHeading, bool targetSet);
	void GenerateTwinStartStates(AIVector2FloatClass startPositionVector, uint8 startHeight, MAreal startHeading, MAreal startSpeed);
	void GenerateGoalState(AIVector2FloatClass goalPositionVector, uint8 goalHeight, MAreal goalHeading);
	void SetTwinStartStates();
	void SetGoalState();
	void InitialiseTwinSearch();
	void InitialiseSearch();
	void InitialiseTwinSearch();
	eSearchStatus PerformNStepSearch(short unsigned int steps);
	eSearchStatus PerformFullSearch();
	eSearchStatus AcceptBestSoFar(bool inFavourStart);
	AIVector2FloatClass* GetSolutionPathStartAsPositionVector();
	int GetSolutionPathStartAsDirection();
	AISearchPathFinderStateClass* GetSolutionPathStartAsStatePointer();
	AIVector2FloatClass* GetSolutionPathGoalAsPositionVector();
	int GetSolutionPathGoalAsDirection();
	AISearchPathFinderStateClass* GetSolutionPathGoalAsStatePointer();
	AIVector2FloatClass* GetSolutionPathNextAsPositionVector();
	int GetSolutionPathNextAsDirection();
	AISearchPathFinderStateClass* GetSolutionPathNextAsStatePointer();
	AISearchPathFinderCellMapClass* GetAISearchPathFinderCellMapPointer();
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>& GetAISearchAStar();
	void CopySolutionPathFullToExternalPathClass(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath);
	void AppendSolutionPathFullToExternalPathClass(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath);
	void GetNearestCivCarsToStartPosition(AIVector3FloatClass &positionToCheck, uint8 HeightLevelToCheck, CAutoPtr<const IVehicle,int> chaseCarVehiclePtr, CAutoPtr<const IVehicle,int> targetCarVehiclePtr, bool isRaceAI);
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy>* GetNearestCivTemporaryBlockagesListPtr();
	void UpdateTemporaryBlockagesPositions();
	void Cleanup();
};

struct fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1600];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AISearchPathFinderStateClass& get_node_value(/* parameters unknown */);
	static AISearchPathFinderStateClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AISearchPathFinderStateClass& front();
	AISearchPathFinderStateClass& front();
	AISearchPathFinderStateClass& back();
	AISearchPathFinderStateClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AISearchPathFinderStateClass& operator*();
	AISearchPathFinderStateClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> {
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> m_theRoute;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_pRouteCurrentState;
	bool m_bRouteIsStraight;
	MAreal m_rRouteBendyness;
	
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass>& operator=();
	AISearchRoutePathTemplateClass();
	AISearchRoutePathTemplateClass(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass>*, int, void);
	AISearchRoutePathTemplateClass();
	AISearchRoutePathTemplateClass();
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy>* GetRoute();
	bool GetRouteIsStraight();
	void SetRouteIsStraight();
	MAreal GetRouteBendyness();
	void SetRouteBendyness();
	AISearchPathFinderStateClass* GetStartState();
	AISearchPathFinderStateClass* GetGoalState();
	AISearchPathFinderStateClass* GetCurrentPointer();
	bool IncrementCurrentPointer();
	AISearchPathFinderStateClass* GetCurrentPointerAndIncrement();
	bool DecrementCurrentPointer();
	AISearchPathFinderStateClass* GetCurrentPointerAndDecrement();
	void SetCurrentPointerToStart();
	void SetCurrentPointerToGoal();
	void DeleteStartState();
	bool GetStartStateAndDelete();
	void DeleteGoalState();
	bool GetGoalStateAndDelete();
	void AppendStartState();
	void AppendGoalState();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > DeleteStates();
	void InsertStates();
	void ReplaceStates();
	void ClearList();
	int Size();
	bool IsEmpty();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AISearchPathFinderStateClass& operator*();
	AISearchPathFinderStateClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

bool UpdateStatus__28AISearchMicroPathFinderClassRC28AISearchPathFinderStateClassGQ27hamstert8CAutoPtr2ZC8IVehicleZiT2RC19AIVector2FloatClassffT4UcfRt30AISearchRoutePathTemplateClass1Z28AISearchPathFinderStateClassT10_bN212_(AISearchPathFinderStateClass &theCurrentCopCellMapState, CAutoPtr<const IVehicle,int> chaseCarVehiclePtr, CAutoPtr<const IVehicle,int> targetCarVehiclePtr, AIVector2FloatClass &pixiePositionVector, MAreal pixieHeading, MAreal pixieSpeed, AIVector2FloatClass &targetPositionVector, uint8 targetHeight, MAreal targetHeading, AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath, AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMicroPath, bool targetSet, bool isTank, bool isRaceAI);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void __adjust_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, int, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __len, Node *__value, HeapCompare_f __comp);
void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::FreeAllNodes();
void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SetTwinStartAndGoalStates(AISearchPathFinderStateClass &StartA, AISearchPathFinderStateClass &StartB, AISearchPathFinderStateClass &GoalA, AISearchPathFinderStateClass &GoalB);
fixed_list_node_pointers* fuz::fixed_node_allocator<AISearchPathFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AISearchPathFinderStateClass &val);
eSearchStatus AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SearchStep();
eSearchStatus AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::AcceptBestSoFar(bool favourStart);
void void __push_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, int, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __topIndex, Node *__value, HeapCompare_f __comp);
void void __make_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, int>(Node **__first, Node **__last, HeapCompare_f __comp);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchMicroPathFinder_AISearchMicroPathFinder.cppXCaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHMICROPATHFINDER_AISEARCHMICROPATHFINDER_H
