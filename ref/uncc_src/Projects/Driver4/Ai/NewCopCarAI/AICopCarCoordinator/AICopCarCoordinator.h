// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATOR_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATOR_H

struct fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AISearchPathFinderStateClass value;
};

struct fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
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

struct fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AISearchPathFinderStateClass& front();
	AISearchPathFinderStateClass& front();
	AISearchPathFinderStateClass& back();
	AISearchPathFinderStateClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AISearchPathFinderStateClass& operator*();
	AISearchPathFinderStateClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_node<AISearchPathFinderCellMapPortalClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AISearchPathFinderCellMapPortalClass value;
};

struct fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1152];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AISearchPathFinderCellMapPortalClass& get_node_value(/* parameters unknown */);
	static AISearchPathFinderCellMapPortalClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AISearchPathFinderCellMapPortalClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AISearchPathFinderCellMapPortalClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AISearchPathFinderCellMapPortalClass& front();
	AISearchPathFinderCellMapPortalClass& front();
	AISearchPathFinderCellMapPortalClass& back();
	AISearchPathFinderCellMapPortalClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct AISearchPathFinderCellMapPortalListClass {
private:
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> m_thePortalList;
	uint8 m_ui8LowerPortalIndex;
	uint8 m_ui8UpperPortalIndex;
	
public:
	AISearchPathFinderCellMapPortalListClass& operator=();
	AISearchPathFinderCellMapPortalListClass();
	AISearchPathFinderCellMapPortalListClass(AISearchPathFinderCellMapPortalListClass*, int, void);
	AISearchPathFinderCellMapPortalListClass();
	uint8 AddPortal();
	uint8 RemoveOldestPortal();
	void RemoveAllPortals();
	uint8 GetLowerPortalIndex();
	uint8 GetUpperPortalIndex();
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy>& GetPortalList();
	AISearchPathFinderCellMapPortalClass* GetPortal();
private:
	uint8 IncrementLowerPortalIndex();
	uint8 IncrementUpperPortalIndex();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AISearchPathFinderCellMapPortalClass& operator*();
	AISearchPathFinderCellMapPortalClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AISearchPathFinderStateClass& operator*();
	AISearchPathFinderStateClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[42];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AICopCarCoordinatorBehaviourStepClass& get_node_value(/* parameters unknown */);
	static AICopCarCoordinatorBehaviourStepClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AICopCarCoordinatorBehaviourStepClass& front();
	AICopCarCoordinatorBehaviourStepClass& front();
	AICopCarCoordinatorBehaviourStepClass& back();
	AICopCarCoordinatorBehaviourStepClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AICopCarCoordinatorBehaviourStepClass,6,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> {
private:
	FSA_ELEMENT *m_pFirstFree;
	FSA_ELEMENT *m_pFirstUsed;
	unsigned int m_MaxElements;
	FSA_ELEMENT *m_pMemory;
	
public:
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node>& operator=();
	FixedSizeAllocator();
	FixedSizeAllocator();
	void Initialise();
	void Reset();
	FixedSizeAllocator(FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node>*, int, void);
	Node* Allocate();
	void Free();
	void Debug();
	Node* GetFirst();
	Node* GetNext();
};

// warning: multiple differing types with the same name (size not equal)
struct FSA_ELEMENT {
	Node UserType;
	FSA_ELEMENT *pPrev;
	FSA_ELEMENT *pNext;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AICopCarCoordinatorBehaviourStepClass,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AICopCarCoordinatorBehaviourStepClass& operator*();
	AICopCarCoordinatorBehaviourStepClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct AICopCarCoordinatorCopStatusClass {
private:
	CAutoPtr<AICopCarAIClass,int> m_theCopCar;
	AICopCarCoordinatorBehaviourScriptClass m_theBehaviourScript;
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorBehaviourStepClass,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_BehaviourStepIterator;
	uint32 m_ui32GainTimer;
	uint32 m_ui32AtTimer;
	bool m_bOnFinalStep;
	bool m_bSyncFlag;
	
public:
	AICopCarCoordinatorCopStatusClass& operator=();
	AICopCarCoordinatorCopStatusClass(CAutoPtr<AICopCarAIClass,int> inCopCarPointer);
	AICopCarCoordinatorCopStatusClass();
	AICopCarCoordinatorCopStatusClass();
	AICopCarCoordinatorCopStatusClass(AICopCarCoordinatorCopStatusClass*, int, void);
	CAutoPtr<AICopCarAIClass,int> GetCopCarPointer();
	AICopCarCoordinatorBehaviourScriptClass& theBehaviourScript();
	AICopCarCoordinatorBehaviourStepClass& GetCurrentBehaviourStep();
	void IncrementCurrentBehaviourStep();
	void DecrementCurrentBehaviourStep();
	void ResetBehaviourStepIterator();
	void IncrementGainTimer();
	void DecrementGainTimer();
	void SetGainTimer();
	uint32 GetGainTimer();
	void IncrementAtTimer();
	void DecrementAtTimer();
	void SetAtTimer();
	uint32 GetAtTimer();
	void SetOnFinalStep();
	bool GetOnFinalStep();
	void SetSyncFlag();
	bool GetSyncFlag();
};

struct targetLocomotiveDataPacket {
	MAv4 m_mav4TargetPosition;
	MAv4 m_mav4TargetHeadingVector;
	MAv4 m_mav4TargetVelocity;
	MAreal m_rTargetHeading;
	MAreal m_rTargetSpeed;
};

struct fixed_node<AICopCarCoordinatorCopStatusClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AICopCarCoordinatorCopStatusClass value;
};

struct fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[165];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AICopCarCoordinatorCopStatusClass& get_node_value(/* parameters unknown */);
	static AICopCarCoordinatorCopStatusClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AICopCarCoordinatorCopStatusClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AICopCarCoordinatorCopStatusClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AICopCarCoordinatorCopStatusClass& front();
	AICopCarCoordinatorCopStatusClass& front();
	AICopCarCoordinatorCopStatusClass& back();
	AICopCarCoordinatorCopStatusClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass,3,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<AICopCarAIClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<AICopCarAIClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<AICopCarAIClass,int>& front();
	CAutoPtr<AICopCarAIClass,int>& front();
	CAutoPtr<AICopCarAIClass,int>& back();
	CAutoPtr<AICopCarAIClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AICopCarAIClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a16 m_array[150];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static targetLocomotiveDataPacket& get_node_value(/* parameters unknown */);
	static targetLocomotiveDataPacket& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AICopCarCoordinatorClass::targetLocomotiveDataPacket,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AICopCarCoordinatorClass::targetLocomotiveDataPacket,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	targetLocomotiveDataPacket& front();
	targetLocomotiveDataPacket& front();
	targetLocomotiveDataPacket& back();
	targetLocomotiveDataPacket& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct AICopCarCoordinatorClass {
private:
	CAutoPtr<AIChaseTargetClass,int> m_theChaseTargetPtr;
	AIVector3FloatClass m_v3TargetLocation;
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> m_ActiveBehaviourCopList;
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> m_PursuitConvoyCopList;
	fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket,30,ri::fuz_container_failure_policy> reactionTimeLocomotiveDataPacketList;
	MAreal m_rTargetFelony;
	MAreal m_rCopAggression;
	MAreal m_rCopObstruction;
	MAreal m_rCopPower;
	MAreal m_rCopRisk;
	uint8 m_ui8SyncronisationCounter;
	uint8 m_ui8NumCops;
	uint16 m_ui16ChaseDuration;
	uint16 m_ui16LastCopCountdown;
	AICopCarCoordinatorBehaviourParserClass *m_theBehaviourParser;
	AICopCarCoordinatorSatelliteLibraryClass *m_theSatelliteLibrary;
	AISearchPathFinderStateClass m_theCurrentTargetCellMapState;
	bool m_bTargetCellMapStateUpdated;
	MAreal distanceToNextCrumbDrop;
	uint8 m_ui8TargetStateArrayIndexHint;
	AISearchPathFinderCellMapClass *m_theAISearchMacroPathFinderCellMap;
	AISearchPathFinderCellMapPortalListClass *m_thePortalListPointer;
	uint8 m_ui8currentPortalIndex;
	AISearchMacroPathFinderClass m_theTargetTrackingMacroPathFinder;
	HamsterRandomClass m_HamsterRandom;
	
public:
	AICopCarCoordinatorClass(AICopCarCoordinatorBehaviourParserClass &inBehaviourParser, AISearchPathFinderCellMapClass &inAISearchMacroPathFinderCellMap, AISearchPathFinderCellMapPortalListClass &inPortalListPointer, AICopCarCoordinatorSatelliteLibraryClass &inSatelliteLibrary, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &inPathFinderMemory, CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr);
	AICopCarCoordinatorClass();
	AICopCarCoordinatorClass();
	AICopCarCoordinatorClass();
	void Initialise(AICopCarCoordinatorBehaviourParserClass &inBehaviourParser, AISearchPathFinderCellMapClass &inAISearchMacroPathFinderCellMap, AISearchPathFinderCellMapPortalListClass &inPortalListPointer, AICopCarCoordinatorSatelliteLibraryClass &inSatelliteLibrary, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &inPathFinderMemory, CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr);
	AICopCarCoordinatorClass(AICopCarCoordinatorClass*, int, void);
	AICopCarCoordinatorClass& operator=(AICopCarCoordinatorClass &rhs);
	CAutoPtr<AIChaseTargetClass,int> GetChaseTarget();
	void SetChaseTarget(CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr);
	fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy>& GetActiveBehaviourCopList();
	fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy>& GetPursuitConvoyCopList();
	void SetTargetFelonyLevel();
	void AddTargetFelonyLevel();
	void UpdateCopPersonalityValues();
	MAreal GetCopAggression();
	void SetCopAggression();
	MAreal GetCopObstruction();
	void SetCopObstruction();
	MAreal GetCopPower();
	void SetCopPower();
	MAreal GetCopRisk();
	void SetCopRisk();
	uint16 GetChaseDuration();
	void SetChaseDuration();
	void IncrementChaseDuration();
	uint8 GetSyncronisationCounter();
	uint8 GetNumCops();
	uint16 GetLastCopCountdown();
	void SetLastCopCountdown();
	void DecrementLastCopCountdown();
	AICopCarCoordinatorBehaviourParserClass* GetBehaviourParser();
	AICopCarCoordinatorSatelliteLibraryClass* GetSatelliteLibrary();
	AISearchPathFinderStateClass& GetCurrentTargetCellMapState();
	uint8 GetTargetStateArrayIndexHint();
	bool GetTargetCellMapStateUpdated();
	AISearchPathFinderCellMapClass* GetAISearchMacroPathFinderCellMap();
	AISearchMacroPathFinderClass& GetTargetTrackingMacroPathFinder();
	AISearchPathFinderCellMapPortalListClass* GetPortalListPointer();
	bool RegisterCop(CAutoPtr<AICopCarAIClass,int> copCarAIPtr);
	bool UnregisterCop(CAutoPtr<AICopCarAIClass,int> copCarAIPtr);
	bool IsCopRegistered(CAutoPtr<AICopCarAIClass,int> copCarAIPtr);
	bool UnregisterAllCops();
	void Update();
private:
	void UpdateTargetCellMapState(AIVector3FloatClass &v3TargetsNewPosition, MAreal rTargetsNewHeading);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AICopCarCoordinatorCopStatusClass,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AICopCarAIClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AICopCarCoordinatorClass::targetLocomotiveDataPacket,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AICopCarCoordinatorBehaviourClass,fuz::fixed_list_node_pointers> *data;
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CFactory<AICopCarCoordinatorClass,EFactoryType_ChaseCarCoordinator,ECageType_ChaseCarCoordinator> factoryChaseCarCoordinator;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AICopCarCoordinatorCopStatusClass::~AICopCarCoordinatorCopStatusClass(int __in_chrg);
void AICopCarCoordinatorClass::~AICopCarCoordinatorClass(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
fixed_list_node_pointers* fuz::fixed_node_allocator<AISearchPathFinderStateClass, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AISearchPathFinderStateClass &val);
void fuz::fixed_list<AISearchPathFinderCellMapPortalClass, 16, ri::fuz_container_failure_policy>::push_back(AISearchPathFinderCellMapPortalClass &val);
AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>& AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::operator=(AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> &_ctor_arg);
void fuz::fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket, 30, ri::fuz_container_failure_policy>::push_back(targetLocomotiveDataPacket &val);
fixed_list_node_pointers* fuz::fixed_node_allocator<AICopCarCoordinatorCopStatusClass, 3, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AICopCarCoordinatorCopStatusClass &val);
fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy>& fuz::fixed_list<AICopCarCoordinatorCopStatusClass, 3, ri::fuz_container_failure_policy>::operator=(fixed_list<AICopCarCoordinatorCopStatusClass,3,ri::fuz_container_failure_policy> &rhs);
fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy>& fuz::fixed_list<hamster::CAutoPtr<AICopCarAIClass, int>, 5, ri::fuz_container_failure_policy>::operator=(fixed_list<hamster::CAutoPtr<AICopCarAIClass,int>,5,ri::fuz_container_failure_policy> &rhs);
creator_function_return_type hamster::CCagedObjectCreator<AICopCarCoordinatorClass, AICopCarCoordinatorClass, 14>::Create();
fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy>* fuz::fixed_list<AISearchPathFinderStateClass, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> &rhs);
void fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate(fixed_list_node_pointers *ptr);
void fuz::fixed_list<AICopCarCoordinatorBehaviourStepClass, 6, ri::fuz_container_failure_policy>::push_back(AICopCarCoordinatorBehaviourStepClass &val);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarCoordinator_AICopCarCoordinator.cpprDaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARCOORDINATOR_AICOPCARCOORDINATOR_H
