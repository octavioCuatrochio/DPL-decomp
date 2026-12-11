// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMPATROLDATA_AIFELONYSYSTEMPATROLDATA_H
#define PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMPATROLDATA_AIFELONYSYSTEMPATROLDATA_H

struct CAutoPtr<CCharacter,int> {
	CCharacter *m_pPointer;
	
	CAutoPtr<CCharacter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CCharacter,int>& operator=();
	CCharacter* operator->();
	CCharacter* operator CCharacter *();
	bool operator<();
};

struct IVirtualVehicle : IMovingObject {
	IVirtualVehicle& operator=();
	IVirtualVehicle();
	IVirtualVehicle();
	/* vtable[1] */ virtual IVirtualVehicle(IVirtualVehicle*, int, void);
	/* vtable[14] */ virtual void SetPosition();
	/* vtable[15] */ virtual void SetVelocity();
	/* vtable[16] */ virtual void SetHeading();
	/* vtable[17] */ virtual void SetIsSafeToDevirtualise();
	/* vtable[18] */ virtual bool GetIsSafeToDevirtualise();
	/* vtable[19] */ virtual void SetIsSafeToDevirtualise2();
	/* vtable[20] */ virtual bool GetIsSafeToDevirtualise2();
	/* vtable[21] */ virtual void SetIsSafeToDevirtualise3();
	/* vtable[22] */ virtual bool GetIsSafeToDevirtualise3();
	/* vtable[23] */ virtual void SetIsSafeToDevirtualise4();
	/* vtable[24] */ virtual bool GetIsSafeToDevirtualise4();
	/* vtable[25] */ virtual void* GetDamageBufferPtr();
};

struct CAutoPtr<IVirtualVehicle,int> {
	IVirtualVehicle *m_pPointer;
	
	CAutoPtr<IVirtualVehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVirtualVehicle,int>& operator=();
	IVirtualVehicle* operator->();
	IVirtualVehicle* operator IVirtualVehicle *();
	bool operator<();
};

struct CAutoPtr<AIHelicopterClass,int> {
	AIHelicopterClass *m_pPointer;
	
	CAutoPtr<AIHelicopterClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIHelicopterClass,int>& operator=();
	AIHelicopterClass* operator->();
	AIHelicopterClass* operator AIHelicopterClass *();
	bool operator<();
};

enum EDetails {
	EDetails_Teleport = -1,
	EDetails_None = 0
};

struct CAutoPtr<AIFelonySystemPatrolCharacterClass,int> {
	AIFelonySystemPatrolCharacterClass *m_pPointer;
	
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& operator=();
	AIFelonySystemPatrolCharacterClass* operator->();
	AIFelonySystemPatrolCharacterClass* operator AIFelonySystemPatrolCharacterClass *();
	bool operator<();
};

enum patrolCharacterStatusEnum {
	E_PCS_DRIVING = 0,
	E_PCS_PASSENGER = 1,
	E_PCS_ON_FOOT = 2,
	E_PCS_DEAD = 3,
	E_PCS_NUM_OF = 4,
	E_PCS_UNITIALISED = 5
};

struct CAutoPtr<AIFelonySystemPatrolVehicleClass,int> {
	AIFelonySystemPatrolVehicleClass *m_pPointer;
	
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& operator=();
	AIFelonySystemPatrolVehicleClass* operator->();
	AIFelonySystemPatrolVehicleClass* operator AIFelonySystemPatrolVehicleClass *();
	bool operator<();
};

struct AIFelonySystemPatrolCharacterClass {
private:
	CAutoPtr<AIChasePursuerClass,int> m_theChasePurser;
	patrolCharacterStatusEnum m_eStatus;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> m_piPatrolVehicle;
	uint16 m_ui16DeathTimer;
	bool m_bIsStillCiv;
	bool m_bIsEnteringVehicle;
	bool m_bIsExitingVehicle;
	bool m_bStealthModeOn;
	
public:
	AIFelonySystemPatrolCharacterClass& operator=();
	AIFelonySystemPatrolCharacterClass();
	AIFelonySystemPatrolCharacterClass();
	AIFelonySystemPatrolCharacterClass();
	void Initialise();
	AIFelonySystemPatrolCharacterClass(AIFelonySystemPatrolCharacterClass*, int, void);
	void SetChasePursuer();
	CAutoPtr<AIChasePursuerClass,int> GetChasePursuer();
	void SetStatus();
	patrolCharacterStatusEnum GetStatus();
	void SetPatrolVehicle();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetPatrolVehicle();
	void SetDeathTimer();
	bool DecrementDeathTimer();
	uint16 GetDeathTimer();
	void SetIsStillCiv();
	bool GetIsStillCiv();
	void SetIsEnteringVehicle();
	bool GetIsEnteringVehicle();
	void SetIsExitingVehicle();
	bool GetIsExitingVehicle();
	void SetStealthModeOn();
	bool GetStealthModeOn();
};

struct fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[30];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& front();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& front();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& back();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& front();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& front();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& back();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[30];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<IVirtualVehicle,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<IVirtualVehicle,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<IVirtualVehicle,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<IVirtualVehicle,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<IVirtualVehicle,int>& front();
	CAutoPtr<IVirtualVehicle,int>& front();
	CAutoPtr<IVirtualVehicle,int>& back();
	CAutoPtr<IVirtualVehicle,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[3];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<AIHelicopterClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<AIHelicopterClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<AIHelicopterClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<AIHelicopterClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<AIHelicopterClass,int>& front();
	CAutoPtr<AIHelicopterClass,int>& front();
	CAutoPtr<AIHelicopterClass,int>& back();
	CAutoPtr<AIHelicopterClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static ECharacterType& get_node_value(/* parameters unknown */);
	static ECharacterType& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<d4::assets::character::type,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<d4::assets::character::type,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	ECharacterType& front();
	ECharacterType& front();
	ECharacterType& back();
	ECharacterType& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static tVehicleModelUID& get_node_value(/* parameters unknown */);
	static tVehicleModelUID& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<tVehicleModelUID,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	tVehicleModelUID& front();
	tVehicleModelUID& front();
	tVehicleModelUID& back();
	tVehicleModelUID& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static int32& get_node_value(/* parameters unknown */);
	static int32& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<int,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<int,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<int,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<int,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	int32& front();
	int32& front();
	int32& back();
	int32& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<int,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static EWeapons& get_node_value(/* parameters unknown */);
	static EWeapons& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<EWeapons,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<EWeapons,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<EWeapons,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<EWeapons,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	EWeapons& front();
	EWeapons& front();
	EWeapons& back();
	EWeapons& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct AIFelonySystemPatrolDataClass : ICharacterObserver {
private:
	AIFelonySystemPatrolCarTypeEnum m_ePatrolCarType;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,ri::fuz_container_failure_policy> m_PatrolCharacterList;
	fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,ri::fuz_container_failure_policy> m_PatrolVehicleList;
	fixed_list<hamster::CAutoPtr<IVirtualVehicle,int>,10,ri::fuz_container_failure_policy> m_ChaseVirtualVehicleList;
	fixed_list<hamster::CAutoPtr<AIHelicopterClass,int>,1,ri::fuz_container_failure_policy> m_ChaseHelicopterList;
	uint8 m_ui8NumFullVehicles;
	uint8 m_ui8NumSecondaryVehicles;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> m_CharacterTypeList;
	ECharacterRoles m_eChaseCarCharacterRole;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> m_CarVehicleTypeList;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> m_CarSecondaryVehicleTypeList;
	fixed_list<int,5,ri::fuz_container_failure_policy> m_VehicleTintList;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> m_WeaponTypeList;
	MAreal m_rChaseCarPatrolDensity;
	uint8 m_ui8ChaseCarMaxChasers;
	MAreal m_rChaseCarArmourLevel;
	int32 m_i32DesiredTimeBetweenChaseCarPingIn;
	int32 m_i32TimeTillNextChaseCarPingIn;
	HamsterRandomClass m_HamsterRandom;
	MAreal m_rChasePopulationPingInRadius;
	MAreal m_rChasePopulationPingInRadiusSquared;
	MAreal m_rChasePopulationPingInRadiusReciprocal;
	MAreal m_rChasePopulationPingOutRadius;
	MAreal m_rChasePopulationPingOutRadiusSquared;
	MAreal m_rChasePopulationPingOutRadiusReciprocal;
	MAreal m_rChasePopulationSpoolInRadius;
	MAreal m_rChasePopulationSpoolInRadiusSquared;
	MAreal m_rChasePopulationSpoolInRadiusReciprocal;
	MAreal m_rChasePopulationSpoolOutRadius;
	MAreal m_rChasePopulationSpoolOutRadiusSquared;
	MAreal m_rChasePopulationSpoolOutRadiusReciprocal;
	
public:
	AIFelonySystemPatrolDataClass& operator=();
	AIFelonySystemPatrolDataClass(ECharacterRoles inChaseCarCharacterRole, MAreal inChaseCarPatrolDensity, uint8 inChaseCarMaxChasers, MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[1] */ virtual AIFelonySystemPatrolDataClass(AIFelonySystemPatrolDataClass*, int, void);
	AIFelonySystemPatrolDataClass();
	AIFelonySystemPatrolDataClass();
	void Initialise(ECharacterRoles inChaseCarCharacterRole, MAreal inChaseCarPatrolDensity, uint8 inChaseCarMaxChasers, MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	ECharacterType GetRandomChaseCarCharacterType(bool inIsSecondaryVehicleType);
	bool AddChaseCarCharacterType(ECharacterType inCharacterType);
	void RemoveChaseCarCharacterType(ECharacterType inCharacterType);
	void RemoveAllChaseCarCharacterTypes();
	int32 GetRandomChaseCarVehicleTint();
	bool AddChaseCarVehicleTint(int32 inTint);
	void RemoveChaseCarVehicleTint(int32 inTint);
	void RemoveAllChaseCarVehicleTints();
	EWeapons GetRandomChaseCarWeaponType();
	bool AddChaseCarWeaponType(EWeapons inWeapon);
	void RemoveChaseCarWeaponType(EWeapons inWeapon);
	void RemoveAllChaseCarWeaponTypes();
	ECharacterRoles GetChaseCarCharacterRole();
	void SetChaseCarCharacterRole(ECharacterRoles inCharacterRole);
	tVehicleModelUID GetRandomChaseCarVehicleType(bool inUseSecondaryVehicleType);
	bool AddChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType);
	void RemoveChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType);
	void RemoveAllChaseCarVehicleTypes(bool inIsSecondaryVehicleType);
	MAreal GetChaseCarPatrolDensity();
	void SetChaseCarPatrolDensity(MAreal inChaseCarPatrolDensity);
	uint8 GetChaseCarMaxChasers();
	void SetChaseCarMaxChasers(uint8 inChaseCarMaxChasers);
	MAreal GetChaseCarArmourLevel();
	void SetChaseCarArmourLevel(MAreal inChaseCarArmourLevel);
	int32 GetTimeTillNextChaseCarPingIn();
	void DecrementTimeTillNextChaseCarPingIn();
	void SetTimeTillNextChaseCarPingInToDesiredTimeBetweenChaseCarPingIn();
	void SetTimeTillNextChaseCarPingInToSoon();
	uint32 GetNumChaseHelicopters();
	CAutoPtr<AIHelicopterClass,int> GetChaseHelicopter(uint32 inChaseHelicopterIndex);
	bool DeleteChaseHelicopter(CAutoPtr<AIHelicopterClass,int> &pChaseHelicopter);
	uint32 GetNumPatrolVehicles();
	uint8 GetNumFullFatVehicles();
	uint8 GetNumSecondaryVehicles();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetPatrolVehicle(uint32 inPatrolVehicleIndex);
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetPatrolVehicle();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetNearestAvailablePatrolVehicle(MAv4ref inPosition, bool &outIsPassengerSeat);
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetFullFatPatrolVehicle(uint32 inPatrolVehicleIndex);
	uint32 GetNumPatrolCharacters();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> GetPatrolCharacter(CAutoPtr<CCharacter,int> inCharacter);
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> GetPatrolCharacter();
	uint32 GetNumPatrolCharactersInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *outPatrolCharacterList, uint8 patrolCharacterListSize);
	uint32 GetNumPatrolVehiclesInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *outPatrolVehicleList, uint8 patrolVehicleListSize);
	CAutoPtr<IVehicle,int> CreateChaseVehicle(MAv4ref inPosition, MAreal inHeading, MAv4ref inVelocity, bool inSnapToTerrain, bool inUseSecondaryVehicleType);
	void DeleteChaseVehicle(CAutoPtr<IVehicle,int> &piChaseVehicle);
	CAutoPtr<IVirtualVehicle,int> CreateChaseVirtualVehicle(MAv4 &inVirtualVehiclePosition, MAv4 &inVirtualVehicleVelocity, MAreal inVirtualVehicleHeading);
	void DeleteChaseVirtualVehicle(CAutoPtr<IVirtualVehicle,int> &piChaseVirtualVehicle);
	CAutoPtr<AIHelicopterClass,int> CreateChaseHelicopter(MAv4 &inHelicopterPosition, MAv4 &inHelicopterVelocity, MAreal inHelicopterHeading);
	void DeleteChaseHelicopter();
	CAutoPtr<ICharacter,int> CreateChaseCharacter(CAutoPtr<IVehicle,int> piChaseVehicle, bool inIsPassenger, bool inIsSecondaryVehicleType);
	CAutoPtr<ICharacter,int> CreateChaseCharacter();
	void DeleteChaseCharacter(CAutoPtr<CCharacter,int> &piChaseCharacter);
	CAutoPtr<AIChasePursuerClass,int> CreateChaseCharacterPursuer(CAutoPtr<CCharacter,int> pCharacter);
	CAutoPtr<AIChasePursuerClass,int> CreateChaseVirtualVehiclePursuer(CAutoPtr<IVirtualVehicle,int> piChaseVirtualVehicle);
	CAutoPtr<AIChasePursuerClass,int> CreateChaseHelicopterPursuer(CAutoPtr<AIHelicopterClass,int> pChaseHelicopter);
	void DeleteChasePursuer(CAutoPtr<AIChasePursuerClass,int> &inChasePursuer);
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> CreatePatrolCharacter(CAutoPtr<AIChasePursuerClass,int> piChasePursuer);
	void DeletePatrolCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &inPatrolCharacter);
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> CreatePatrolVehicle(CAutoPtr<IVehicle,int> piChaseVehicle);
	void DeletePatrolVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &piPatrolVehicle);
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> CreatePatrolCharacterOnFoot(MAv4 &inPosition, MAreal inHeading);
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> CreatePatrolCharacterInCar(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle, bool inIsPassenger, bool inIsSecondaryVehicleType);
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> CreateEmptyPatrolVehicle(MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inUseSecondaryVehicleType);
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> CreatePatrolVehicleUnit(MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inUseSecondaryVehicleType);
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> CreatePatrolHelicopterUnit(MAv4 &inPosition, MAreal inHeading);
	void DeletePatrolCharacterOnFoot(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &inPatrolCharacter);
	void CompleteDeletePatrolVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &piPatrolVehicle);
	void DeleteAllPatrolCharacters();
	void DeleteAllPatrolVehicles();
	void DeleteAllPatrolHelicopters();
	void DeleteDistantPatrolCharacters();
	void DeleteTimedOutDeadCharacters();
	bool SwitchPatrolCharacterToFullCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> inPatrolCharacter);
	bool SwitchPatrolCharacterToVirtualCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> inPatrolCharacter);
	void DeleteDistantPatrolVehicles();
	CAutoPtr<IVehicle,int> SwitchPatrolVehicleToFullVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle);
	bool SwitchPatrolVehicleToVirtualVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle);
	bool RegisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> inChasePursuer);
	void UnregisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> inChasePursuer);
	bool IsOutsideResidentArea(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> inPatrolVehicle);
	bool IsOutsideResidentArea();
	bool IsPositionWithinSpoolCentres(MAv2ref position, MAreal radius);
	bool IsPositionWithinDistance(MAv2ref position, MAreal objectRadius, MAreal maxDistance);
	void AddPatrolCharactersToMinimap();
	/* vtable[2] */ virtual void Notify(ENotification eNotification, EDetails eDetails, CAutoPtr<ICharacter,int> pCharacter, EVehicleDoor eDoor);
	void Notify_StartedAttemptingToGetIn(EDetails eDetails);
	void Notify_StartedGettingIn(CAutoPtr<CCharacter,int> pCharacter, EVehicleDoor eDoor, EDetails eDetails);
	void Notify_InVehicle(CAutoPtr<CCharacter,int> pCharacter, EVehicleDoor eDoor, EDetails eDetails);
	void Notify_StartedGettingOut(CAutoPtr<CCharacter,int> pCharacter);
	void Notify_OutOfVehicle(CAutoPtr<CCharacter,int> pCharacter, EDetails eDetails);
	void SetChasePopulationSpoolInRadius(MAreal inChasePopulationSpoolInRadius);
	void SetChasePopulationSpoolOutRadius(MAreal inChasePopulationSpoolOutRadius);
	MAreal GetChasePopulationPingInRadiusSquared();
	MAreal GetChasePopulationPingInRadiusReciprocal();
	MAreal GetChasePopulationSpoolInRadiusSquared();
	MAreal GetChasePopulationSpoolInRadiusReciprocal();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	ECharacterType& operator*();
	ECharacterType* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	ECharacterType& operator*();
	ECharacterType* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	int32& operator*();
	int32* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<int, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	int32& operator*();
	int32* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	EWeapons& operator*();
	EWeapons* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	EWeapons& operator*();
	EWeapons* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	tVehicleModelUID& operator*();
	tVehicleModelUID* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	tVehicleModelUID& operator*();
	tVehicleModelUID* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& operator*();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& operator*();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass, int>, 10, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>& operator*();
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>& operator*();
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<IVirtualVehicle,int>& operator*();
	CAutoPtr<IVirtualVehicle,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle, int>, 10, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<IVirtualVehicle,int>& operator*();
	CAutoPtr<IVirtualVehicle,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IVirtualVehicle,int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<AIHelicopterClass,int>& operator*();
	CAutoPtr<AIHelicopterClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass, int>, 1, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<AIHelicopterClass,int>& operator*();
	CAutoPtr<AIHelicopterClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIHelicopterClass,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type AIFelonySystemPatrolDataClass virtual table[4];
extern CFactory<CVirtualVehicle,EFactoryType_FelonyVirtualVehicle,ECageType_FelonyVirtualVehicle> factoryFelonyVirtualVehicle;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];
extern __vtbl_ptr_type CVirtualVehicle virtual table[27];

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void AIFelonySystemPatrolDataClass::~AIFelonySystemPatrolDataClass(int __in_chrg);
void fuz::fixed_list<hamster::CAutoPtr<IVirtualVehicle, int>, 10, ri::fuz_container_failure_policy>::remove(CAutoPtr<IVirtualVehicle,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<AIHelicopterClass, int>, 1, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIHelicopterClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass, int>, 10, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &val);
void fuz::fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &val);
void void hamster::SHamsterDelete::operator()<IVirtualVehicle>(IVirtualVehicle *pPointer);
void void hamster::SHamsterDelete::operator()<AIHelicopterClass>(AIHelicopterClass *pPointer);
void void hamster::SHamsterDelete::operator()<AIChasePursuerClass>(AIChasePursuerClass *pPointer);
void void hamster::SHamsterDelete::operator()<AIFelonySystemPatrolCharacterClass>(AIFelonySystemPatrolCharacterClass *pPointer);
void void hamster::SHamsterDelete::operator()<AIFelonySystemPatrolVehicleClass>(AIFelonySystemPatrolVehicleClass *pPointer);
creator_function_return_type hamster::CCagedObjectCreator<CVirtualVehicle, CVirtualVehicle, 18>::Create();
void fuz::fixed_list<d4::assets::character::type, 5, ri::fuz_container_failure_policy>::remove(ECharacterType &val);
void fuz::fixed_list<int, 5, ri::fuz_container_failure_policy>::remove(int32 &val);
void fuz::fixed_list<EWeapons, 5, ri::fuz_container_failure_policy>::remove(EWeapons &val);
void fuz::fixed_list<tVehicleModelUID, 5, ri::fuz_container_failure_policy>::remove(tVehicleModelUID &val);
void CVirtualVehicle::~CVirtualVehicle(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemPatrolData_AIFelonySystemPatrolData.cppEOaaaa();

#endif // PROJECTS_DRIVER4_AI_FELONYSYSTEM_AIFELONYSYSTEMPATROLDATA_AIFELONYSYSTEMPATROLDATA_H
