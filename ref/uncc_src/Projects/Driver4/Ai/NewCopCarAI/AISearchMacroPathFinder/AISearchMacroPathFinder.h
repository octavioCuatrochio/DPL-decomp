// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHMACROPATHFINDER_AISEARCHMACROPATHFINDER_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHMACROPATHFINDER_AISEARCHMACROPATHFINDER_H

enum eSearchStatus {
	SEARCH_STATUS_UNINITIALISED = 0,
	SEARCH_STATUS_INITIALISED = 1,
	SEARCH_STATUS_SEARCHING = 2,
	SEARCH_STATUS_SUCCEEDED = 3,
	SEARCH_STATUS_FAILED = 4,
	SEARCH_STATUS_OUT_OF_MEMORY = 5,
	SEARCH_STATUS_NUMBER_OF = 6
};

struct AISearchMacroPathFinderClass {
private:
	AISearchPathFinderCellMapClass *m_pAISearchPathFinderCellMap;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> theAISearchAStar;
	AISearchPathFinderStateClass m_startStateA;
	AISearchPathFinderStateClass m_startStateB;
	AISearchPathFinderStateClass m_goalState;
	bool m_bPathFound;
	bool m_bNewSearchStarted;
	eSearchStatus searchResult;
	uint8 m_uiStartStateArrayIndexHint;
	uint8 m_uiGoalStateArrayIndexHint;
	HamsterRandomClass m_HamsterRandom;
	
public:
	AISearchMacroPathFinderClass& operator=();
	AISearchMacroPathFinderClass();
	AISearchMacroPathFinderClass(AISearchMacroPathFinderClass*, int, void);
	AISearchMacroPathFinderClass();
	void Initialise(AISearchPathFinderCellMapClass &theCellMapIn, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &PathFinderMemIn);
	void SetMapPointer(AISearchPathFinderCellMapClass &theCellMapIn);
	void UpdateStatus(AISearchPathFinderStateClass &theCurrentCopCellMapState, AIVector3FloatClass &v3VehiclePositionVector, MAreal vehicleHeading, MAreal vehicleSpeed, AIVector3FloatClass &v3TargetPositionVector, uint8 targetHeight, MAreal targetHeading, AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> &theCurrentRoute, AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath, bool targetSet, bool isRaceAI);
	bool UpdatePath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath);
	void GenerateTwinStartStates(AIVector3FloatClass startPositionVector, uint8 startHeight, MAreal startHeading, MAreal startSpeed);
	void GenerateGoalState(AIVector3FloatClass goalPositionVector, uint8 goalHeight, MAreal goalHeading);
	void SetTwinStartStates(AISearchPathFinderStateClass &startStateA, AISearchPathFinderStateClass &startStateB);
	void SetGoalState(AISearchPathFinderStateClass &goalState);
	void InitialiseTwinSearch(AISearchPathFinderStateClass &startStateA, AISearchPathFinderStateClass &startStateB, AISearchPathFinderStateClass &goalState);
	void InitialiseSearch(AISearchPathFinderStateClass &startState, AISearchPathFinderStateClass &goalState);
	void InitialiseTwinSearch();
	eSearchStatus PerformNStepSearch(short unsigned int steps);
	eSearchStatus PerformFullSearch();
	eSearchStatus AcceptBestSoFar();
	AIVector2FloatClass* GetSolutionPathStartAsPositionVector();
	int GetSolutionPathStartAsDirection();
	AISearchPathFinderStateClass* GetSolutionPathStartAsStatePointer();
	AIVector2FloatClass* GetSolutionPathGoalAsPositionVector();
	int GetSolutionPathGoalAsDirection();
	AISearchPathFinderStateClass* GetSolutionPathGoalAsStatePointer();
	AIVector2FloatClass* GetSolutionPathNextAsPositionVector();
	int GetSolutionPathNextAsDirection();
	AISearchPathFinderStateClass* GetSolutionPathNextAsStatePointer();
	AISearchPathFinderStateClass* GetSolutionPathPrevAsStatePointer();
	AISearchPathFinderCellMapClass* GetAISearchPathFinderCellMapPointer();
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>& GetAISearchAStar();
	void ExtractAndOverwriteWaypointsFromCurrentPath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath);
	void ExtractAndAppendWaypointsFromCurrentPath(AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> &theCurrentMacroWaypointPath);
	void Cleanup();
};

// warning: multiple differing types with the same name (size not equal)
struct Node {
	Node *m_pParent;
	Node *m_pChild;
	MAreal m_G;
	MAreal m_H;
	MAreal m_F;
	AISearchPathFinderStateClass m_StateRep;
};

struct HeapCompare_f {
	HeapCompare_f& operator=();
	HeapCompare_f();
	HeapCompare_f();
	bool operator()();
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
void void __adjust_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, int, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __len, Node *__value, HeapCompare_f __comp);
fixed_list_node_pointers* fuz::fixed_node_allocator<AISearchPathFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AISearchPathFinderStateClass &val);
void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SetTwinStartAndGoalStates(AISearchPathFinderStateClass &StartA, AISearchPathFinderStateClass &StartB, AISearchPathFinderStateClass &GoalA, AISearchPathFinderStateClass &GoalB);
void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::FreeAllNodes();
void AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SetStartAndGoalStates(AISearchPathFinderStateClass &Start, AISearchPathFinderStateClass &Goal);
eSearchStatus AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SearchStep();
eSearchStatus AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::AcceptBestSoFar(bool favourStart);
void void __push_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, int, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f>(Node **__first, int __holeIndex, int __topIndex, Node *__value, HeapCompare_f __comp);
void void __make_heap<AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node **, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::HeapCompare_f, AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::Node *, int>(Node **__first, Node **__last, HeapCompare_f __comp);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchMacroPathFinder_AISearchMacroPathFinder.cpppGaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHMACROPATHFINDER_AISEARCHMACROPATHFINDER_H
