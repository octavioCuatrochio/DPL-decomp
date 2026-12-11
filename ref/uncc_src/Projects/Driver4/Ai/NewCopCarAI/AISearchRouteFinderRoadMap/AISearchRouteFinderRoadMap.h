// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDERROADMAP_AISEARCHROUTEFINDERROADMAP_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDERROADMAP_AISEARCHROUTEFINDERROADMAP_H

struct AISearchRouteFinderRoadMapClass {
private:
	Class *m_atlasPtr;
	HamsterRandomClass m_HamsterRandom;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *m_chaseCarAntiTargetListPtr;
	Class **m_permittedRoadsSubSetArrayPtr;
	uint32 m_ui32PermittedRoadsSubSetArraySize;
	uint8 m_ui8PermittedRoadTypeFlags;
	bool m_bIsTank;
	bool m_bIsHelicopter;
	
public:
	AISearchRouteFinderRoadMapClass& operator=();
	AISearchRouteFinderRoadMapClass(Class &atlas);
	AISearchRouteFinderRoadMapClass();
	void SetAntiTargetListPointer();
	void SetPermittedRoadsSubSetArrayPtrAndSize();
	void SetPermittedRoadTypeFlags();
	void SetIsTank();
	void SetIsHelicopter();
	bool GetSuccessors(AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> &theAISearchAStar, AISearchRouteFinderStateClass &currentState, MAreal costSoFar);
	bool GetRandomSuccessor(AISearchRouteFinderStateClass &currentState, AISearchRouteFinderStateClass &outSuccessorState, bool avoidAntiTargets, bool favourTurns);
	MAreal GetStateTransitionCost(AISearchRouteFinderStateClass &currentState, AISearchRouteFinderStateClass &targetState);
	MAreal GetSuccessorCost(AISearchRouteFinderStateClass &parentState, AISearchRouteFinderStateClass &childState);
	MAreal GetTraversalCost(AISearchRouteFinderStateClass &pState);
	MAreal GetTotalAntiTargetCost(AISearchRouteFinderStateClass &pState);
	MAreal GetJunctionTraversalCost(AISearchRouteFinderStateClass &parentState, AISearchRouteFinderStateClass &childState);
	MAreal StateDistanceEstimate(AISearchRouteFinderStateClass &currentState, AISearchRouteFinderStateClass &targetState);
	MAreal PositionDistanceEstimate(AISearchRouteFinderStateClass &currentState, MAv4ref targetCoord);
	Class* GetNearestRoadToPosition(AIVector3FloatClass &positionToCheck, MAreal &outDistanceSquared, AIVector3FloatClass &outPositionOnRoad, MAreal &outParameterOnRoad, bool considerHelicopterRouteFindRoads, bool considerVehicleRouteFindRoads);
	bool GetRoadIsPermittable(Class *roadPtr, AIExtremityEnum roadJoiningExtremity);
};

struct fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> {
private:
	a4 m_array[10];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Node*& at();
	Node*& at();
	Node*& operator[]();
	Node*& operator[]();
	Node** begin();
	Node** begin();
	Node** end();
	Node** end();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node **> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *const *> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node **> rend();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *const *> rend();
	Node*& front();
	Node*& front();
	Node*& back();
	Node*& back();
	void push_back();
	void pop_back();
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Node** erase();
	Node** erase();
	void clear();
	Node** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Node** typed_array();
	Node** typed_array();
	Node** indexed_pointer();
	Node** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> {
private:
	a4 m_array[300];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Node*& at();
	Node*& at();
	Node*& operator[]();
	Node*& operator[]();
	Node** begin();
	Node** begin();
	Node** end();
	Node** end();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node **> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *const *> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node **> rend();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *const *> rend();
	Node*& front();
	Node*& front();
	Node*& back();
	Node*& back();
	void push_back();
	void pop_back();
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Node** erase();
	Node** erase();
	void clear();
	Node** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Node** typed_array();
	Node** typed_array();
	Node** indexed_pointer();
	Node** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> {
private:
	a4 m_array[600];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	Node*& at();
	Node*& at();
	Node*& operator[]();
	Node*& operator[]();
	Node** begin();
	Node** begin();
	Node** end();
	Node** end();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node **> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *const *> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node **> rend();
	reverse_iterator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *const *> rend();
	Node*& front();
	Node*& front();
	Node*& back();
	Node*& back();
	void push_back();
	void pop_back();
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy>& operator=();
	void assign();
	Node** erase();
	Node** erase();
	void clear();
	Node** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	Node** typed_array();
	Node** typed_array();
	Node** indexed_pointer();
	Node** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> {
private:
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> m_OpenList;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> m_ClosedList;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> m_Successors;
	int m_iSteps;
	AISearchRouteFinderRoadMapClass *m_Map;
	Node *m_pStartA;
	Node *m_pStartB;
	Node *m_pGoalA;
	Node *m_pGoalB;
	uint8 m_numStarts;
	uint8 m_numGoals;
	eSearchStatus m_eStatus;
	Node *m_pCurrentSolutionNode;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *m_pFixedSizeAllocator;
	int m_iAllocatedNodeCount;
	int m_iFreeNodeCount;
	Node *m_pBestSoFar;
	bool m_bSearchClosedList;
	uint8 m_ui8SolutionLength;
	
public:
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>& operator=();
	AISearchAStarClass();
	AISearchAStarClass(AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>*, int, void);
	AISearchAStarClass();
	void SetMapPointer();
	void Initialise();
	void CancelSearch();
	eSearchStatus AcceptBestSoFar();
	void SetStartAndGoalStates();
	void SetTwinStartAndGoalStates();
	eSearchStatus SearchStep();
	bool AddSuccessor();
	void FreeSolutionNodes();
	AISearchRouteFinderStateClass* GetSolutionStart();
	AISearchRouteFinderStateClass* GetSolutionNext();
	AISearchRouteFinderStateClass* GetSolutionEnd();
	AISearchRouteFinderStateClass* GetSolutionPrev();
	int GetStepCount();
	uint32 GetSolutionLength();
	eSearchStatus GetCurrentSearchStatus();
	void FreeAllNodes();
private:
	void FreeUnusedNodes();
	Node* AllocateNode();
	void FreeNode();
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
bool AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::AddSuccessor(AISearchRouteFinderStateClass &State, MAreal gCost);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinderRoadMap_AISearchRouteFinderRoadMap.cppXEaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHROUTEFINDERROADMAP_AISEARCHROUTEFINDERROADMAP_H
