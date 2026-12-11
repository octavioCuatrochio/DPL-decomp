// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAP_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAP_H

struct sTemporaryBlockage {
	AIVector2FloatClass v2Position;
	AIVector2FloatClass v2Velocity;
	AIVector2FloatClass v2Heading;
	MAreal rSpeed;
	uint8 uiHeightLevel;
	MAreal rRadiusSquared;
	MAreal rWidth;
	MAreal rLength;
};

enum eHeuristicType {
	eHeuristicType_LengthSquared = 0,
	eHeuristicType_LengthUnderEstimate = 1,
	eHeuristicType_LengthOverEstimate = 2
};

struct CAutoPtr<ICopRoutefindMap,int> {
	ICopRoutefindMap *m_pPointer;
	
	CAutoPtr<ICopRoutefindMap,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICopRoutefindMap,int>& operator=();
	ICopRoutefindMap* operator->();
	ICopRoutefindMap* operator ICopRoutefindMap *();
	bool operator<();
};

struct AISearchPathFinderCellMapClass {
private:
	CAutoPtr<ICopRoutefindMap,int> m_piCopRoutefindMap;
	uint32 m_uiNumRegionsAcrossWorld;
	AISearchPathFinderCellMapRegionClass m_sCellMapRegionArray[10];
	eHeuristicType m_uiHeuristicSetting;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *m_temporaryBlockagesListPointer;
	AISearchPathFinderCellMapPortalListClass *m_thePortalListPointer;
	CompressedMapManager m_CompressedMapManager;
	MAreal m_rReciprocalDesiredSpeed;
	bool m_bUseWideTurningCircle;
	MAreal m_rReciprocalProjectedChaseCarSpeed;
	
public:
	AISearchPathFinderCellMapClass& operator=();
	AISearchPathFinderCellMapClass(bool inUseWideTurningCircle, eHeuristicType inHeuristicSetting);
	AISearchPathFinderCellMapClass();
	AISearchPathFinderCellMapClass();
	AISearchPathFinderCellMapRegionClass* GetCellMapRegionArray();
	AISearchPathFinderStateClass GenerateState(AIVector3FloatClass &posVectIn, uint8 heightLevelIn, MAreal headingAngleIn, uint8 &arrayIndexHint, int8 parentTurningIn);
	bool GetSuccessors(AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> &theAISearchAStar, AISearchPathFinderStateClass &currentState, MAreal costSoFar);
	MAreal GetStateTransitionCost(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState);
	MAreal GetCellTransitionCost(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState);
	MAreal GetSuccessorCost(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState, MAreal costSoFar);
	MAreal GetStateEntryCost(AISearchPathFinderStateClass &targetState);
	MAreal GetCellEntryCost(AISearchPathFinderStateClass &targetState, uint8 currentHeightLevel, MAreal costSoFar);
	uint8 GetValidHeightsInCell(AISearchPathFinderStateClass &targetState);
	uint8 GetLowestHeightInCell(AISearchPathFinderStateClass &targetState);
	MAreal StateDistanceEstimate(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState);
	bool InitCellMapDataArray();
	int32 GetArrayIndexFromRegionIndex(int32 testRegionIndex);
	uint32 GetNewRegionIndexFromRegionAndCellMapCoords(uint32 oldRegionIndex, AIVector2S32Class &oldRegionCellMapCoords);
	uint8 GetHeadingIndexFromHeadingAngle(MAreal headingAngle);
	void SetTemporaryBlockagesListPointer(fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *temporaryBlockagesListPointer);
	void SetPortalListPointer();
	AISearchPathFinderCellMapPortalListClass* GetPortalListPointer();
	AISearchPathFinderStateClass GetNearestClearCell(AISearchPathFinderStateClass &currentPathFinderState, uint8 currentHeightLevel);
	void SetReciprocalDesiredSpeed();
};

struct fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> {
private:
	a4 m_array[10];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy>*, int, void);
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
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node **> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *const *> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node **> rend();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *const *> rend();
	Node*& front();
	Node*& front();
	Node*& back();
	Node*& back();
	void push_back();
	void pop_back();
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy>& operator=();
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

struct fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> {
private:
	a4 m_array[300];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy>*, int, void);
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
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node **> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *const *> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node **> rend();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *const *> rend();
	Node*& front();
	Node*& front();
	Node*& back();
	Node*& back();
	void push_back();
	void pop_back();
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy>& operator=();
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

struct fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> {
private:
	a4 m_array[600];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy>*, int, void);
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
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node **> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *const *> rbegin();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node **> rend();
	reverse_iterator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *const *> rend();
	Node*& front();
	Node*& front();
	Node*& back();
	Node*& back();
	void push_back();
	void pop_back();
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy>& operator=();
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

struct AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> {
private:
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,600,ri::fuz_container_failure_policy> m_OpenList;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,300,ri::fuz_container_failure_policy> m_ClosedList;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> m_Successors;
	int m_iSteps;
	AISearchPathFinderCellMapClass *m_Map;
	Node *m_pStartA;
	Node *m_pStartB;
	Node *m_pGoalA;
	Node *m_pGoalB;
	uint8 m_numStarts;
	uint8 m_numGoals;
	eSearchStatus m_eStatus;
	Node *m_pCurrentSolutionNode;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *m_pFixedSizeAllocator;
	int m_iAllocatedNodeCount;
	int m_iFreeNodeCount;
	Node *m_pBestSoFar;
	bool m_bSearchClosedList;
	uint8 m_ui8SolutionLength;
	
public:
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>& operator=();
	AISearchAStarClass();
	AISearchAStarClass(AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>*, int, void);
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
	AISearchPathFinderStateClass* GetSolutionStart();
	AISearchPathFinderStateClass* GetSolutionNext();
	AISearchPathFinderStateClass* GetSolutionEnd();
	AISearchPathFinderStateClass* GetSolutionPrev();
	int GetStepCount();
	uint32 GetSolutionLength();
	eSearchStatus GetCurrentSearchStatus();
	void FreeAllNodes();
private:
	void FreeUnusedNodes();
	Node* AllocateNode();
	void FreeNode();
};

struct fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[352];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	sTemporaryBlockage& at();
	sTemporaryBlockage& at();
	sTemporaryBlockage& operator[]();
	sTemporaryBlockage& operator[]();
	sTemporaryBlockage* begin();
	sTemporaryBlockage* begin();
	sTemporaryBlockage* end();
	sTemporaryBlockage* end();
	reverse_iterator<AISearchPathFinderCellMapClass::sTemporaryBlockage *> rbegin();
	reverse_iterator<const AISearchPathFinderCellMapClass::sTemporaryBlockage *> rbegin();
	reverse_iterator<AISearchPathFinderCellMapClass::sTemporaryBlockage *> rend();
	reverse_iterator<const AISearchPathFinderCellMapClass::sTemporaryBlockage *> rend();
	sTemporaryBlockage& front();
	sTemporaryBlockage& front();
	sTemporaryBlockage& back();
	sTemporaryBlockage& back();
	void push_back();
	void pop_back();
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	sTemporaryBlockage* erase();
	sTemporaryBlockage* erase();
	void clear();
	sTemporaryBlockage* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	sTemporaryBlockage* typed_array();
	sTemporaryBlockage* typed_array();
	sTemporaryBlockage* indexed_pointer();
	sTemporaryBlockage* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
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
bool AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::AddSuccessor(AISearchPathFinderStateClass &State, MAreal gCost);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchPathFinderCellMap_AISearchPathFinderCellMap.cpprDaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAP_H
