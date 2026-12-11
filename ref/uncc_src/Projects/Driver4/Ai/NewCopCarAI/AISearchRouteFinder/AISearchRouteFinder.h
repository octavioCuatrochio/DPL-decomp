// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDER_AISEARCHROUTEFINDER_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDER_AISEARCHROUTEFINDER_H

struct AISearchRouteFinderClass {
private:
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> theAISearchAStar;
	AISearchRouteFinderRoadMapClass *m_pAISearchRouteFinderRoadMap;
	AISearchRouteFinderStateClass m_startStateA;
	AISearchRouteFinderStateClass m_startStateB;
	AISearchRouteFinderStateClass m_goalStateA;
	AISearchRouteFinderStateClass m_goalStateB;
	bool m_bRouteFound;
	bool m_bRouteUpdateRequired;
	
public:
	AISearchRouteFinderClass& operator=();
	AISearchRouteFinderClass();
	AISearchRouteFinderClass(AISearchRouteFinderClass*, int, void);
	AISearchRouteFinderClass();
	void Initialise(AISearchRouteFinderRoadMapClass &theRoadMapIn, FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> &RouteFinderMemIn);
	void SetMapPointer(AISearchRouteFinderRoadMapClass &theRoadMapIn);
	void GenerateStartStates(AIVector3FloatClass &vehiclePositionVector, AIVector2FloatClass &vehicleHeadingVector, MAreal vehicleSpeed, bool driveAsCiv, bool isHelicopter);
	void UpdateStatus(AIVector3FloatClass &vehiclePositionVector, AIVector2FloatClass &vehicleHeadingVector, MAreal vehicleSpeed, AIVector3FloatClass &targetPositionVector, AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theCurrentRoute, bool targetSet, bool driveAsCiv, bool inCommitToDirection, bool requireJoinPoint, bool isTank, bool isHelicopter, bool createNominalRoute);
	bool UpdateRoute(AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theCurrentRoute, bool targetSet);
	void SetStartAndGoal(Class *&startAIRoad, Class *&goalAIRoad, Class *&startAILane, Class *&goalAILane, AIExtremityEnum startLeavingExtremity, AIExtremityEnum goalLeavingExtremity);
	void SetStartAndGoal();
	eSearchStatus PerformNStepSearch(short unsigned int steps);
	eSearchStatus PerformFullSearch();
	Class* GetSolutionRouteStartAs();
	AISearchRouteFinderStateClass* GetSolutionRouteStartAsStatePointer();
	Class* GetSolutionRouteNextAs();
	AISearchRouteFinderStateClass* GetSolutionRouteNextAsStatePointer();
	void GetSolutionRouteFullAsList(fixed_list<const AI::Road::Class *,100,ri::fuz_container_failure_policy> &theListToPutThemIn);
	void GetSolutionRouteFullAsStatePointerList(fixed_list<const AISearchRouteFinderStateClass *,100,ri::fuz_container_failure_policy> &theListToPutThemIn);
	void CopySolutionRouteFullToRouteClass(AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theRouteToPutThemIn);
	void AppendSolutionRouteFullToRouteClass(AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theRouteToPutThemIn);
	AISearchRouteFinderRoadMapClass* GetAISearchRouteFinderRoadMapPointer();
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>& GetAISearchAStar();
	void Cleanup();
};

struct fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AISearchRouteFinderStateClass& front();
	AISearchRouteFinderStateClass& front();
	AISearchRouteFinderStateClass& back();
	AISearchRouteFinderStateClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AISearchRouteFinderStateClass& operator*();
	AISearchRouteFinderStateClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> {
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> m_theRoute;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_pRouteCurrentState;
	bool m_bRouteIsStraight;
	MAreal m_rRouteBendyness;
	
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>& operator=();
	AISearchRoutePathTemplateClass();
	AISearchRoutePathTemplateClass(AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>*, int, void);
	AISearchRoutePathTemplateClass();
	AISearchRoutePathTemplateClass();
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy>* GetRoute();
	bool GetRouteIsStraight();
	void SetRouteIsStraight();
	MAreal GetRouteBendyness();
	void SetRouteBendyness();
	AISearchRouteFinderStateClass* GetStartState();
	AISearchRouteFinderStateClass* GetGoalState();
	AISearchRouteFinderStateClass* GetCurrentPointer();
	bool IncrementCurrentPointer();
	AISearchRouteFinderStateClass* GetCurrentPointerAndIncrement();
	bool DecrementCurrentPointer();
	AISearchRouteFinderStateClass* GetCurrentPointerAndDecrement();
	void SetCurrentPointerToStart();
	void SetCurrentPointerToGoal();
	void DeleteStartState();
	bool GetStartStateAndDelete();
	void DeleteGoalState();
	bool GetGoalStateAndDelete();
	void AppendStartState();
	void AppendGoalState(AISearchRouteFinderStateClass &stateToAppend);
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > DeleteStates();
	void InsertStates();
	void ReplaceStates();
	void ClearList();
	int Size();
	bool IsEmpty();
};

struct FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> {
private:
	FSA_ELEMENT *m_pFirstFree;
	FSA_ELEMENT *m_pFirstUsed;
	unsigned int m_MaxElements;
	FSA_ELEMENT *m_pMemory;
	
public:
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node>& operator=();
	FixedSizeAllocator();
	FixedSizeAllocator();
	void Initialise();
	void Reset();
	FixedSizeAllocator(FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node>*, int, void);
	Node* Allocate();
	void Free();
	void Debug();
	Node* GetFirst();
	Node* GetNext();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AISearchRouteFinderStateClass& operator*();
	AISearchRouteFinderStateClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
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

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void __adjust_heap<AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node **, int, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node *, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __len, Node *__value, HeapCompare_f __comp);
void AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::FreeAllNodes();
void AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SetTwinStartAndGoalStates(AISearchRouteFinderStateClass &StartA, AISearchRouteFinderStateClass &StartB, AISearchRouteFinderStateClass &GoalA, AISearchRouteFinderStateClass &GoalB);
void AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SetStartAndGoalStates(AISearchRouteFinderStateClass &Start, AISearchRouteFinderStateClass &Goal);
eSearchStatus AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SearchStep();
void void __push_heap<AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node **, int, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node *, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __topIndex, Node *__value, HeapCompare_f __comp);
void void __make_heap<AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node **, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::HeapCompare_f, AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::Node *, int>(Node **__first, Node **__last, HeapCompare_f __comp);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinder_AISearchRouteFinder.cppKQaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDER_AISEARCHROUTEFINDER_H
