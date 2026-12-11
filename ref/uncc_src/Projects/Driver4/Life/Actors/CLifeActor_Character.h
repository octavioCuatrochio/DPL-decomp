// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_CLIFEACTOR_CHARACTER_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_CLIFEACTOR_CHARACTER_H

enum EDriverEmbarkationState {
	EDriverEmbarkationState_AttemptingToGetIn = 0,
	EDriverEmbarkationState_OutOfVehicle = 1,
	EDriverEmbarkationState_PullingSomeoneOut = 2,
	EDriverEmbarkationState_GettingIn = 3,
	EDriverEmbarkationState_Driving = 4,
	EDriverEmbarkationState_Passenger = 5,
	EDriverEmbarkationState_GettingOut = 6,
	EDriverEmbarkationState_AttemptingToGetOut = 7
};

enum eMissionAnimationPlayingState {
	eMissionAnimationPlayingState_notStarted = 0,
	eMissionAnimationPlayingState_playing = 1,
	eMissionAnimationPlayingState_finished = 2,
	eMissionAnimationPlayingState_failed = 3
};

struct CAutoPtr<CLifePropertyStream,int> {
	CLifePropertyStream *m_pPointer;
	
	CAutoPtr<CLifePropertyStream,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifePropertyStream,int>& operator=();
	CLifePropertyStream* operator->();
	CLifePropertyStream* operator CLifePropertyStream *();
	bool operator<();
};

struct IQueryActorInterface : IInterface {
};

struct PositionCallBackClass {
	__vtbl_ptr_type *$vf34929;
	
	PositionCallBackClass& operator=();
	PositionCallBackClass();
	PositionCallBackClass();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterPositionCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> PositionCallBackStack;

struct CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> {
	PositionCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& operator=();
	PositionCallBackClass* operator->();
	PositionCallBackClass* operator Life::Actor::Character::PositionCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct PositionChangePerGameStepCallBackClass {
	__vtbl_ptr_type *$vf35037;
	
	PositionChangePerGameStepCallBackClass& operator=();
	PositionChangePerGameStepCallBackClass();
	PositionChangePerGameStepCallBackClass();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterPositionChangePerGameStepCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> PositionChangePerGameStepCallBackStack;

struct CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> {
	PositionChangePerGameStepCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& operator=();
	PositionChangePerGameStepCallBackClass* operator->();
	PositionChangePerGameStepCallBackClass* operator Life::Actor::Character::PositionChangePerGameStepCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct ConstrainPositionChangeCallBackClass {
	__vtbl_ptr_type *$vf35145;
	
	ConstrainPositionChangeCallBackClass& operator=();
	ConstrainPositionChangeCallBackClass();
	ConstrainPositionChangeCallBackClass();
	/* vtable[1] */ virtual bool lifeActorCharacterConstrainPositionChangeCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> ConstrainPositionChangeCallBackStack;

struct CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> {
	ConstrainPositionChangeCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& operator=();
	ConstrainPositionChangeCallBackClass* operator->();
	ConstrainPositionChangeCallBackClass* operator Life::Actor::Character::ConstrainPositionChangeCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct PhysicsObjectTypesCallBackClass {
	__vtbl_ptr_type *$vf35253;
	
	PhysicsObjectTypesCallBackClass& operator=();
	PhysicsObjectTypesCallBackClass();
	PhysicsObjectTypesCallBackClass();
	/* vtable[1] */ virtual EPhysicsObjectTypes lifeActorCharacterPhysicsObjectTypesCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> PhysicsObjectTypesCallBackStack;

struct CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> {
	PhysicsObjectTypesCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& operator=();
	PhysicsObjectTypesCallBackClass* operator->();
	PhysicsObjectTypesCallBackClass* operator Life::Actor::Character::PhysicsObjectTypesCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct HeadingCallBackClass {
	__vtbl_ptr_type *$vf35361;
	
	HeadingCallBackClass& operator=();
	HeadingCallBackClass();
	HeadingCallBackClass();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> HeadingCallBackStack;

struct CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> {
	HeadingCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& operator=();
	HeadingCallBackClass* operator->();
	HeadingCallBackClass* operator Life::Actor::Character::HeadingCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct HeadingChangePerGameStepCallBackClass {
	__vtbl_ptr_type *$vf35469;
	
	HeadingChangePerGameStepCallBackClass& operator=();
	HeadingChangePerGameStepCallBackClass();
	HeadingChangePerGameStepCallBackClass();
	/* vtable[1] */ virtual float lifeActorCharacterHeadingChangePerGameStepCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> HeadingChangePerGameStepCallBackStack;

struct CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> {
	HeadingChangePerGameStepCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& operator=();
	HeadingChangePerGameStepCallBackClass* operator->();
	HeadingChangePerGameStepCallBackClass* operator Life::Actor::Character::HeadingChangePerGameStepCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CrouchCallBackClass {
	__vtbl_ptr_type *$vf35577;
	
	CrouchCallBackClass& operator=();
	CrouchCallBackClass();
	CrouchCallBackClass();
	/* vtable[1] */ virtual bool lifeActorCharacterCrouchCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> CrouchCallBackStack;

struct CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> {
	CrouchCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& operator=();
	CrouchCallBackClass* operator->();
	CrouchCallBackClass* operator Life::Actor::Character::CrouchCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct StrafeAndWeaponDrawnCallBackClass {
	__vtbl_ptr_type *$vf35685;
	
	StrafeAndWeaponDrawnCallBackClass& operator=();
	StrafeAndWeaponDrawnCallBackClass();
	StrafeAndWeaponDrawnCallBackClass();
	/* vtable[1] */ virtual bool lifeActorCharacterStrafeAndWeaponDrawnCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> StrafeAndWeaponDrawnCallBackStack;

struct CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> {
	StrafeAndWeaponDrawnCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& operator=();
	StrafeAndWeaponDrawnCallBackClass* operator->();
	StrafeAndWeaponDrawnCallBackClass* operator Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct ShootIfWeaponDrawnCallBackClass {
	__vtbl_ptr_type *$vf35793;
	
	ShootIfWeaponDrawnCallBackClass& operator=();
	ShootIfWeaponDrawnCallBackClass();
	ShootIfWeaponDrawnCallBackClass();
	/* vtable[1] */ virtual bool lifeActorCharacterShootIfWeaponDrawnCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> ShootIfWeaponDrawnCallBackStack;

struct CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> {
	ShootIfWeaponDrawnCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& operator=();
	ShootIfWeaponDrawnCallBackClass* operator->();
	ShootIfWeaponDrawnCallBackClass* operator Life::Actor::Character::ShootIfWeaponDrawnCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct MeleeCallBackClass {
	__vtbl_ptr_type *$vf35901;
	
	MeleeCallBackClass& operator=();
	MeleeCallBackClass();
	MeleeCallBackClass();
	/* vtable[1] */ virtual bool lifeActorCharacterMeleeCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> MeleeCallBackStack;

struct CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> {
	MeleeCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& operator=();
	MeleeCallBackClass* operator->();
	MeleeCallBackClass* operator Life::Actor::Character::MeleeCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct WeaponDrawnCallBackClass {
	__vtbl_ptr_type *$vf36009;
	
	WeaponDrawnCallBackClass& operator=();
	WeaponDrawnCallBackClass();
	WeaponDrawnCallBackClass();
	/* vtable[1] */ virtual bool lifeActorCharacterWeaponDrawnCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> WeaponDrawnCallBackStack;

struct CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> {
	WeaponDrawnCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& operator=();
	WeaponDrawnCallBackClass* operator->();
	WeaponDrawnCallBackClass* operator Life::Actor::Character::WeaponDrawnCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct VehiclePtrCallBackClass {
	__vtbl_ptr_type *$vf36117;
	
	VehiclePtrCallBackClass& operator=();
	VehiclePtrCallBackClass();
	VehiclePtrCallBackClass();
	/* vtable[1] */ virtual CAutoPtr<CLifeActor_Vehicle,int> lifeActorCharacterVehiclePtrCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> VehiclePtrCallBackStack;

struct CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> {
	VehiclePtrCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& operator=();
	VehiclePtrCallBackClass* operator->();
	VehiclePtrCallBackClass* operator Life::Actor::Character::VehiclePtrCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct VehicleDoorCallBackClass {
	__vtbl_ptr_type *$vf36226;
	
	VehicleDoorCallBackClass& operator=();
	VehicleDoorCallBackClass();
	VehicleDoorCallBackClass();
	/* vtable[1] */ virtual EVehicleDoor lifeActorCharacterVehicleDoorCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> VehicleDoorCallBackStack;

struct CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> {
	VehicleDoorCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& operator=();
	VehicleDoorCallBackClass* operator->();
	VehicleDoorCallBackClass* operator Life::Actor::Character::VehicleDoorCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct TargetPositionCallBackClass {
	__vtbl_ptr_type *$vf36334;
	
	TargetPositionCallBackClass& operator=();
	TargetPositionCallBackClass();
	TargetPositionCallBackClass();
	/* vtable[1] */ virtual MAv4 lifeActorCharacterTargetPositionCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> TargetPositionCallBackStack;

struct CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> {
	TargetPositionCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& operator=();
	TargetPositionCallBackClass* operator->();
	TargetPositionCallBackClass* operator Life::Actor::Character::TargetPositionCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct TargetInaccuracyCallBackClass {
	__vtbl_ptr_type *$vf36442;
	
	TargetInaccuracyCallBackClass& operator=();
	TargetInaccuracyCallBackClass();
	TargetInaccuracyCallBackClass();
	/* vtable[1] */ virtual float lifeActorCharacterTargetInaccuracyCallBack();
};

typedef fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> TargetInaccuracyCallBackStack;

struct CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> {
	TargetInaccuracyCallBackClass *m_pPointer;
	
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& operator=();
	TargetInaccuracyCallBackClass* operator->();
	TargetInaccuracyCallBackClass* operator Life::Actor::Character::TargetInaccuracyCallBackClass *();
	bool operator<();
};

struct fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& front();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& back();
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CLifeActor_Character : ILifeActor, ILifeEntity {
	bool m_created;
private:
	CWeapon m_weapon;
	MAm4 m_matrix;
	MAv2 m_spoolPosition;
	MAv4 m_initialPosition;
	MAv4 m_positionChangePerGameStep;
	MAv4 m_targetPosition;
	uint64 m_UID;
	CAutoPtr<CLifeEventData,int> m_pOwner;
	PositionCallBackStack m_positionCallBackStack;
	PositionChangePerGameStepCallBackStack m_positionChangePerGameStepCallBackStack;
	ConstrainPositionChangeCallBackStack m_constrainPositionChangeCallBackStack;
	PhysicsObjectTypesCallBackStack m_physicsObjectTypesCallBackStack;
	HeadingCallBackStack m_headingCallBackStack;
	HeadingChangePerGameStepCallBackStack m_headingChangePerGameStepCallBackStack;
	CrouchCallBackStack m_crouchCallBackStack;
	StrafeAndWeaponDrawnCallBackStack m_strafeAndWeaponDrawnCallBackStack;
	ShootIfWeaponDrawnCallBackStack m_shootIfWeaponDrawnCallBackStack;
	MeleeCallBackStack m_meleeCallBackStack;
	WeaponDrawnCallBackStack m_weaponDrawnCallBackStack;
	VehiclePtrCallBackStack m_vehiclePtrCallBackStack;
	VehicleDoorCallBackStack m_vehicleDoorCallBackStack;
	TargetPositionCallBackStack m_targetPositionCallBackStack;
	TargetInaccuracyCallBackStack m_targetInaccuracyCallBackStack;
	CAutoPtr<ILifeInstance_Character,int> m_piCharacterInstance;
	CAutoPtr<CLifeActor_Vehicle,int> m_vehiclePtr;
	int m_originalSeat;
	int m_skin;
	int m_stepsSincelastFired;
	unsigned int m_initialGameStepIndex;
	EPlayer m_ePlayerNumber;
	ECharacterRoles m_eRole;
	EVehicleDoor m_vehicleDoor;
	float m_fVulnerability;
	float m_fFelony;
	float m_initialHeading;
	float m_headingChangePerGameStep;
	float m_targetInaccuracy;
	float m_health;
	bool m_skinOK;
	bool m_bPlayer;
	bool m_bAddToFelonyManager;
	bool m_bCreateFromStart;
	bool m_bDoNotUseIdleAnims;
	bool m_constrainPositionChange;
	bool m_crouch;
	bool m_cowerIfCrouched;
	bool m_strafeAndWeaponDrawn;
	bool m_shootIfWeaponDrawn;
	bool m_melee;
	bool m_weaponDrawn;
	bool m_arrested;
	EPhysicsObjectTypes m_defaultPhysicsObjectTypes;
	ECollisionType m_defaultCollisionType;
	
public:
	CLifeActor_Character& operator=();
	CLifeActor_Character();
	CLifeActor_Character();
	/* vtable[1] */ virtual CLifeActor_Character(CLifeActor_Character*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> piProperties, unsigned int nActorReference, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	CAutoPtr<ILifeInstance,int> CreateInstance();
	/* vtable[5] */ virtual bool Create();
	bool CreateAtSafePositionNearPoint(MAv4 point, float heading);
	CAutoPtr<CTarget,int> GetActualTarget();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	bool IsDriving();
	/* vtable[3] */ virtual uint64 GetUID();
	MAv4 GetTargettablePosition();
	CAutoPtr<const ILifeInstance_Character,int> lifeInstance_CharacterPtr();
	CAutoPtr<ILifeInstance_Character,int> lifeInstance_CharacterPtr();
	MAreal GetFelony(AIFelonySystemPatrolCarTypeEnum eFelonyType);
	bool HasATail();
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
	unsigned int initialGameStepIndex();
	unsigned int numberOfGameStepsUntilUpdate();
	MAv4& initialPosition();
	CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> positionCallBackPtr();
	void pushPositionCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> positionCallBackPtr);
	void removePositionCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> positionCallBackPtr);
	MAv4 positionChangePerGameStep();
	CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> positionChangePerGameStepCallBackPtr();
	void pushPositionChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> positionChangePerGameStepCallBackPtr);
	void removePositionChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> positionChangePerGameStepCallBackPtr);
	bool constrainPositionChange();
	CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> constrainPositionChangeCallBackPtr();
	void pushConstrainPositionChangeCallBackPtr(CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> constrainPositionChangeCallBackPtr);
	void removeConstrainPositionChangeCallBackPtr(CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> constrainPositionChangeCallBackPtr);
	MAv4 position(unsigned int gameStepIndex);
	CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> physicsObjectTypesCallBackPtr();
	void pushPhysicsObjectTypesCallBackPtr(CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> physicsObjectTypesCallBackPtr);
	void removePhysicsObjectTypesCallBackPtr(CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> physicsObjectTypesCallBackPtr);
	float initialHeading();
	CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> headingCallBackPtr();
	void pushHeadingCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> headingCallBackPtr);
	void removeHeadingCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> headingCallBackPtr);
	float headingChangePerGameStep();
	CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> headingChangePerGameStepCallBackPtr();
	void pushHeadingChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> headingChangePerGameStepCallBackPtr);
	void removeHeadingChangePerGameStepCallBackPtr(CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> headingChangePerGameStepCallBackPtr);
	float heading(unsigned int gameStepIndex);
	bool crouch();
	CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> crouchCallBackPtr();
	void pushCrouchCallBackPtr(CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> crouchCallBackPtr);
	void removeCrouchCallBackPtr(CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> crouchCallBackPtr);
	bool cowerIfCrouched();
	bool strafeAndWeaponDrawn();
	CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> strafeAndWeaponDrawnCallBackPtr();
	void pushStrafeAndWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> strafeAndWeaponDrawnCallBackPtr);
	void removeStrafeAndWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> strafeAndWeaponDrawnCallBackPtr);
	CWeapon weapon();
	bool shootIfWeaponDrawn();
	CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> shootIfWeaponDrawnCallBackPtr();
	void pushShootIfWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> shootIfWeaponDrawnCallBackPtr);
	void removeShootIfWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> shootIfWeaponDrawnCallBackPtr);
	bool melee();
	CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> meleeCallBackPtr();
	void pushMeleeCallBackPtr(CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> meleeCallBackPtr);
	void removeMeleeCallBackPtr(CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> meleeCallBackPtr);
	bool weaponDrawn();
	CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> weaponDrawnCallBackPtr();
	void pushWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> weaponDrawnCallBackPtr);
	void removeWeaponDrawnCallBackPtr(CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> weaponDrawnCallBackPtr);
	PHobject* floorPHObjectPtr();
	bool standingOnMissionTruck();
	bool inVehicle();
	CAutoPtr<IVehicle,int> IVehiclePtr();
	CAutoPtr<ILifeInstance_Vehicle,int> instanceVehiclePtr();
	CAutoPtr<CLifeActor_Vehicle,int> actorVehiclePtr();
	void setActorVehiclePtr(CAutoPtr<CLifeActor_Vehicle,int> vehiclePtr);
	CAutoPtr<const IVehicle,int> enteringIVehiclePtr();
	CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> vehiclePtrCallBackPtr();
	void pushVehiclePtrCallBackPtr(CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> vehiclePtrCallBackPtr);
	void removeVehiclePtrCallBackPtr(CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> vehiclePtrCallBackPtr);
	EVehicleDoor vehicleDoor();
	CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> vehicleDoorCallBackPtr();
	void pushVehicleDoorCallBackPtr(CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> vehicleDoorCallBackPtr);
	void removeVehicleDoorCallBackPtr(CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> vehicleDoorCallBackPtr);
	MAv4 targetPosition();
	CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> targetPositionCallBackPtr();
	void pushTargetPositionCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> targetPositionCallBackPtr);
	void removeTargetPositionCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> targetPositionCallBackPtr);
	void pushTargetInaccuracyCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> targetInaccuracyCallBackPtr);
	void removeTargetInaccuracyCallBackPtr(CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> targetInaccuracyCallBackPtr);
	CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> targetInaccuracyCallBackPtr();
	bool isReloading();
	bool arrested();
	float health();
	void setVulnerability(MAreal vulnerability);
	void setHealth(float health);
	float speed(Enum AICharacterSpeed);
	float walkSpeed();
	float runSpeed();
	float dashSpeed();
	float strafeSpeed();
	bool PlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot, bool startNow);
	void KillMissionAnimations();
	eMissionAnimationPlayingState IsPlayMissionSpecificAnimation(unsigned int hashName, unsigned int slot);
private:
	void DealWtihPlayerCollision(MAv4 &PlayersLocation, MAv4 &CharactersLocation, MAv4 &PositionChange);
public:
	bool RequestSpooledCharacterAtNewLocation(MAv4 position, float heading);
	EDriverEmbarkationState GetEmbarkationState();
	bool IsExitingMissionTruck();
};

struct CAutoPtr<const ILifeInstance_Character,int> {
	ILifeInstance_Character *m_pPointer;
	
	CAutoPtr<const ILifeInstance_Character,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const ILifeInstance_Character,int>& operator=();
	ILifeInstance_Character* operator->();
	ILifeInstance_Character* operator ILifeInstance_Character *();
	bool operator<();
};

struct CAutoPtr<IQueryActorInterface,int> {
	IQueryActorInterface *m_pPointer;
	
	CAutoPtr<IQueryActorInterface,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IQueryActorInterface,int>& operator=();
	IQueryActorInterface* operator->();
	IQueryActorInterface* operator IQueryActorInterface *();
	bool operator<();
};

enum EActorInterface {
	EActorInterface_Atom = 0,
	EActorInterface_DamagableObject = 1,
	EActorInterface_FelonyRegisteredObject = 2,
	EActorInterface_GetDamage = 3,
	EActorInterface_GetPhysicsObject = 4,
	EActorInterface_GetPosition = 5,
	EActorInterface_GetMatrix = 6,
	EActorInterface_SetMatrix = 7,
	EActorInterface_Lightable = 8,
	EActorInterface_MovingObject = 9,
	EActorInterface_SetAnimation = 10,
	EActorInterface_VehicleStats = 11,
	EActorInterface_Zone = 12,
	EActorInterface_GetCameraObject = 13,
	EActorInterface_Attractor = 14,
	EActorInterface_Collectable = 15,
	EActorInterface_Prop = 16,
	EActorInterface_NumberOf = 17
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int>,fuz::fixed_list_node_pointers> *data;
};

struct CAutoPtr<const IQueryActorInterface,int> {
	IQueryActorInterface *m_pPointer;
	
	CAutoPtr<const IQueryActorInterface,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IQueryActorInterface,int>& operator=();
	IQueryActorInterface* operator->();
	IQueryActorInterface* operator IQueryActorInterface *();
	bool operator<();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeActor_Character::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeActor_Character virtual table[11];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeActor_Character,EFactoryType_LifeActor_Character,ECageType_LifeSystemActors_Large> factory_lifeActor_character;
extern AIColliderVectorClass Life::Actor::Character::AIColliderVector;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CLifeActor_Character::~CLifeActor_Character(int __in_chrg);
SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void Life::Actor::Character::step();
AIColliderVectorClass& Life::Actor::Character::getAIColliderVector();
bool Life::Actor::Character::addAIColliderPossible();
void Life::Actor::Character::addAICollider(Class &AICollider);
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Character, ILifeActor, 32>::Create();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PositionCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::PositionCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PositionChangePerGameStepCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::PositionChangePerGameStepCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::ConstrainPositionChangeCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::ConstrainPositionChangeCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PhysicsObjectTypesCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::PhysicsObjectTypesCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::HeadingCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::HeadingCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::HeadingChangePerGameStepCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::HeadingChangePerGameStepCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::CrouchCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::CrouchCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::ShootIfWeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::ShootIfWeaponDrawnCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::MeleeCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::MeleeCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::WeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::WeaponDrawnCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::VehiclePtrCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::VehiclePtrCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::VehicleDoorCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::VehicleDoorCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::TargetPositionCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::TargetPositionCallBackClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::TargetInaccuracyCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<const Life::Actor::Character::TargetInaccuracyCallBackClass,int> &val);
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_CLifeActor_Character.cppWsaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_CLIFEACTOR_CHARACTER_H
