// STATUS: NOT STARTED

#include "AIFelonySystemFelonyManager.h"

enum behaviourFlagMaskEnum {
	E_BEHAVIOURFLAGMASK_STOPATEND = 1,
	E_BEHAVIOURFLAGMASK_HANDBRAKEATEND = 2,
	E_BEHAVIOURFLAGMASK_RAMWHENONFOOT = 4,
	E_BEHAVIOURFLAGMASK_RAMWHENINSTATIONARYVEHICLE = 8,
	E_BEHAVIOURFLAGMASK_RAMWHENINMOVINGVEHICLE = 16,
	E_BEHAVIOURFLAGMASK_USEAPPREHENSIONSTRATEGIES = 32,
	E_BEHAVIOURFLAGMASK_PSYCHO = 64,
	E_BEHAVIOURFLAGMASK_UNUSED2 = 128
};

struct AIFelonySystemFelonyDataClass {
private:
	uint32 m_ui32FelonyStatusToggleTimerLimitOn;
	uint32 m_ui32FelonyStatusToggleTimerLimitOff;
	uint32 m_ui32FelonyStatusReOffendTimerLimit;
	uint8 m_ui8MinimumFelonyValue;
	uint8 m_ui8IncrementFelonyValue;
	uint8 m_ui8MaximumFelonyValue;
	
public:
	AIFelonySystemFelonyDataClass& operator=();
	AIFelonySystemFelonyDataClass();
	AIFelonySystemFelonyDataClass();
	uint32 GetFelonyStatusToggleTimerLimit();
	uint32 GetFelonyStatusReOffendTimerLimit();
	uint8 GetMinimumFelonyValue();
	uint8 GetIncrementFelonyValue();
	uint8 GetMaximumFelonyValue();
};

enum AnonymousFelonyStatusEnum {
	E_AFS_OPEN = 0,
	E_AFS_ASSIGNED = 1,
	E_AFS_ATTENDED = 2,
	E_AFS_CLOSED = 3
};

struct AIFelonySystemAnonymousFelonyEventClass {
	AIChaseTargetClass m_AnonymousFelonyEventChaseTarget;
	AnonymousFelonyStatusEnum m_eStatus;
	bool m_bBlocked;
	uint16 m_ui16AnonymousFelonyAttendTimer;
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb19501;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct AIFelonySystemChaseCarAllocationClass {
	CAutoPtr<AIChaseTargetClass,int> m_piChaseTarget;
	MAreal m_rFelonyLevel;
	bool m_bRecalcNeeded;
	uint8 m_ui8NumChaseCarsRequired;
	uint8 m_ui8TotalNumChaseCarsRequired;
	bool m_bChaseCarAllocated;
	float m_ChaseCarScoreArray[10];
};

struct AIFelonySystemPursuitDifficultyParameterPacket {
	MAreal m_rChasePopulationDensity;
	float m_rNumberOfDesiredChasersFelonyCutoffArray[3];
	MAreal m_rPursuerTopSpeed;
	MAreal m_rPursuitVehicleArmour;
	MAreal m_rUseSecondaryVehicleTypeFelonyCutoff;
	MAreal m_rUseHelicopterFelonyCutoff;
};

enum AIFelonySystemCityEnum {
	E_FELONYCITY_THEN = 0,
	E_FELONYCITY_NOW = 1,
	E_FELONYCITY_NUM_OF = 2,
	E_FELONYCITY_NONE = 3
};

struct AIFelonySystemPotentialPingPosition {
	uint32 m_RoadIntersectionIndex;
	float m_PatrolVehiclePingScoreArray[2];
};

struct pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> {
	CAutoPtr<const ICharacter,int> first;
	AIFelonySystemFelonySuspectClass second;
};

struct fixed_node<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> value;
};

struct fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[810];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& get_node_value(/* parameters unknown */);
	static pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& front();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& front();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& back();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct binary_function<hamster::CAutoPtr<const ICharacter,int>,hamster::CAutoPtr<const ICharacter,int>,bool> {
};

struct less<hamster::CAutoPtr<const ICharacter,int> > : binary_function<hamster::CAutoPtr<const ICharacter,int>,hamster::CAutoPtr<const ICharacter,int>,bool> {
	less<hamster::CAutoPtr<const ICharacter,int> >& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> m_list;
	less<hamster::CAutoPtr<const ICharacter,int> > m_compare;
	
public:
	fixed_map(fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	AIFelonySystemFelonySuspectClass& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<hamster::CAutoPtr<const ICharacter,int> > key_comp();
	value_compare value_comp();
};

struct pair<const hamster::CAutoPtr<const IVehicle,int>,float> {
	CAutoPtr<const IVehicle,int> first;
	MAreal second;
};

struct fixed_node<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const hamster::CAutoPtr<const IVehicle,int>,float> value;
};

struct fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[80];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const hamster::CAutoPtr<const IVehicle,int>,float>& get_node_value(/* parameters unknown */);
	static pair<const hamster::CAutoPtr<const IVehicle,int>,float>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>& front();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>& front();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>& back();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct binary_function<hamster::CAutoPtr<const IVehicle,int>,hamster::CAutoPtr<const IVehicle,int>,bool> {
};

struct less<hamster::CAutoPtr<const IVehicle,int> > : binary_function<hamster::CAutoPtr<const IVehicle,int>,hamster::CAutoPtr<const IVehicle,int>,bool> {
	less<hamster::CAutoPtr<const IVehicle,int> >& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> m_list;
	less<hamster::CAutoPtr<const IVehicle,int> > m_compare;
	
public:
	fixed_map(fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	MAreal& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<hamster::CAutoPtr<const IVehicle,int> > key_comp();
	value_compare value_comp();
};

struct fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AIFelonySystemPotentialPingPosition value;
};

struct fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[320];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AIFelonySystemPotentialPingPosition& get_node_value(/* parameters unknown */);
	static AIFelonySystemPotentialPingPosition& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AIFelonySystemPotentialPingPosition& front();
	AIFelonySystemPotentialPingPosition& front();
	AIFelonySystemPotentialPingPosition& back();
	AIFelonySystemPotentialPingPosition& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct AIFelonySystemFelonyManagerClass : IFelonyManager, ICharacterObserver {
private:
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> m_FelonySuspectsMap;
	AIFelonySystemFelonySuspectClass *m_thePlayerFelonySuspectPtr;
	CAutoPtr<const IVehicle,int> m_pPlayersLastVehicle;
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> m_FelonyVehicleMap;
	AIFelonySystemAnonymousFelonyEventClass m_theAnonymousFelonyEvent;
	AIFelonySystemCopAlertStatusEnum m_eCopAlertStatus;
	int m_iMissionHelicopterInUse;
	uint32 m_ui32StepCounter;
	uint8 m_ui8currentPatrolCarTypeAsInt;
	AIFelonySystemPatrolDataClass m_PatrolDataArray[2];
	static tVehicleModelUID AIFelonySystemVehicleTypeArray[2];
	static tVehicleModelUID AIFelonySystemSecondaryVehicleTypeArray[2];
	static AIFelonySystemPursuitDifficultyParameterPacket AIFelonySystemPursuitDifficultyParameterPacketArray[4];
	AIFelonySystemCopRadioSampleManagerClass m_CopRadioSampleManager;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> m_theFelonyPotentialPingPositionList;
	static float m_rVisibilityRangeSquaredArray[2];
	static float m_rVisibilityHorizontalAngleCosineArray[2];
	static float m_rVisibilityVerticalAngleCosineArray[2];
	static float m_rAudibilityRangeSquaredArray[2];
	static float chaseCarParameterContributorObstructionScaleFactorArray[5];
	static float chaseCarParameterContributorAggressionScaleFactorArray[5];
	static float chaseCarParameterContributorPowerScaleFactorArray[5];
	static float chaseCarParameterContributorRiskScaleFactorArray[5];
	static AIFelonySystemFelonyDataClass AIFelonySystemVehicleFelonyDataClassArray[17];
	static AIFelonySystemFelonyDataClass AIFelonySystemWeaponFelonyDataClassArray[18];
	static AIFelonySystemFelonyDataClass AIFelonySystemInCarWeaponFelonyDataClassArray[10];
	AIFelonySystemChaseCarAllocationClass m_theChaseCarAllocationClassArray[6];
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> m_thePatrolCharacterArray[10];
	HamsterRandomClass m_HamsterRandom;
	AIVector2FloatClass m_v2PredominantPrimarySpoolCentreVelocity;
	uint8 m_ui8headingDirectionUpateTimer;
	AIVector3FloatClass m_v3playerFelonPositionVector;
	bool m_bFelonOverHalf;
	bool m_bCopsSecondaryVehiclePriorityHasBeenSetToRequired;
	bool m_bNoCops;
	
public:
	AIFelonySystemFelonyManagerClass& operator=();
	AIFelonySystemFelonyManagerClass();
	AIFelonySystemFelonyManagerClass();
	/* vtable[1] */ virtual AIFelonySystemFelonyManagerClass(AIFelonySystemFelonyManagerClass*, int, void);
	/* vtable[9] */ virtual void Step(Class &atlas);
	/* vtable[10] */ virtual void Notify_VehiclePingOut(CAutoPtr<const IVehicle,int> vehiclePingingOut);
	/* vtable[74] */ virtual AIFelonySystemCopAlertStatusEnum GetCopAlertStatus();
	/* vtable[13] */ virtual bool AddFelonySuspect(CAutoPtr<const CCharacter,int> inCharacter, MAreal inCopFelonyLevel, MAreal inGoonFelonyLevel, uint16 inCopTimeAtLarge, uint16 inGoonTimeAtLarge, bool inIsPriorityCharacter);
	/* vtable[14] */ virtual bool RemoveFelonySuspect(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[15] */ virtual bool RemoveAllFelonySuspects();
	bool RemoveAllFelonySuspectsButPlayer();
	/* vtable[16] */ virtual bool IsCharacterRegistered(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[17] */ virtual int32 GetFelonIndex(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[18] */ virtual uint32 GetNumFelons();
	/* vtable[19] */ virtual CAutoPtr<const ICharacter,int> GetFelonCharacterPointer(uint32 felonIndex);
	/* vtable[20] */ virtual CAutoPtr<const IVehicle,int> GetFelonVehicle(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[22] */ virtual MAreal GetCopFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[23] */ virtual MAreal GetGoonFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[24] */ virtual MAreal GetFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[25] */ virtual void SetFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, MAreal inFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[26] */ virtual MAreal GetFelonsVehicleFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[27] */ virtual void SetFelonsVehicleFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, MAreal inVehicleFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[28] */ virtual MAreal GetVehicleFelonyLevel(CAutoPtr<const IVehicle,int> inVehicle, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[29] */ virtual void SetVehicleFelonyLevel(CAutoPtr<const IVehicle,int> inVehicle, MAreal inVehicleFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[30] */ virtual MAreal GetSuspicionLevel(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[31] */ virtual void SetSuspicionLevel(CAutoPtr<const ICharacter,int> inCharacter, MAreal inSuspicionLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[32] */ virtual bool GetRelevantFelonyLevelIsVehicles(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[33] */ virtual uint16 GetCopTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[34] */ virtual void SetCopTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter, uint16 inTimeAtLarge);
	/* vtable[35] */ virtual uint16 GetGoonTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter);
	/* vtable[36] */ virtual void SetGoonTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter, uint16 inTimeAtLarge);
	/* vtable[37] */ virtual bool GetChaseCarBehaviourFlag(CAutoPtr<const ICharacter,int> inCharacter, behaviourFlagMaskEnum inBehaviourFlagMask, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[38] */ virtual void SetChaseCarBehaviourFlag(CAutoPtr<const ICharacter,int> inCharacter, bool inBehaviourFlagValue, behaviourFlagMaskEnum inBehaviourFlagMask, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[39] */ virtual bool GetFelonIsImmune(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[40] */ virtual void SetFelonIsImmune(CAutoPtr<const ICharacter,int> inCharacter, bool inIsImmune, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[21] */ virtual bool IsFelonBeingChased(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[2] */ virtual void Notify(ENotification eNotification, EDetails eDetails, CAutoPtr<ICharacter,int> pCharacter, EVehicleDoor eDoor);
	void Notify_StartedAttemptingToGetIn(EDetails eDetails);
	void Notify_StartedGettingIn(CAutoPtr<CCharacter,int> pCharacter, EDetails eDetails);
	void Notify_InVehicle(CAutoPtr<CCharacter,int> pCharacter, EDetails eDetails);
	void Notify_StartedGettingOut(CAutoPtr<CCharacter,int> pCharacter);
	void Notify_OutOfVehicle(CAutoPtr<CCharacter,int> pCharacter);
	/* vtable[11] */ virtual void Notify_PlayerIsDead();
	/* vtable[12] */ virtual void Notify_PlayerIsArrested();
	/* vtable[4] */ virtual unsigned int acquirableVehicleManagerNumberOfVehicles();
	/* vtable[5] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerVehicle(unsigned int index);
	/* vtable[2] */ virtual float acquirableVehicleManagerMaximumHeight();
	/* vtable[3] */ virtual float acquirableVehicleManagerMaximumDistance();
	/* vtable[6] */ virtual CAutoPtr<IVehicle,int> acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed);
	/* vtable[7] */ virtual void acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr);
	/* vtable[8] */ virtual void acquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr);
	/* vtable[44] */ virtual void DeletePatrolCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &inPatrolCharacterToBeDeleted, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[45] */ virtual void DeletePatrolVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &inPatrolVehicleToBeDeleted, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[46] */ virtual void DeleteAllChaseEntities(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[47] */ virtual uint32 GetNumChaseHelicopters(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[48] */ virtual CAutoPtr<AIHelicopterClass,int> GetChaseHelicopter(uint32 inChaseHelicopterIndex, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[49] */ virtual bool DeleteChaseHelicopter(uint32 inChaseHelicopterIndex, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[41] */ virtual void CreatePatrolCharacterOnFoot(MAv4 &inPosition, MAreal inHeading, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[42] */ virtual void CreatePatrolVehicleUnit(MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[43] */ virtual void CreatePatrolHelicopterUnit(MAv4 &inPosition, MAreal inHeading, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[50] */ virtual uint32 GetNumPatrolCharacters(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[51] */ virtual CAutoPtr<AIFelonySystemPatrolCharacterClass,int> GetPatrolCharacter(uint32 index, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[52] */ virtual uint32 GetNumPatrolVehicles(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[53] */ virtual CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetPatrolVehicle(uint32 index, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> GetNearestAvailablePatrolVehicle(MAv4ref inPosition, bool &outIsPassengerSeat, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[54] */ virtual uint32 GetNumPatrolCharactersInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *outPatrolCharacterList, uint8 patrolCharacterListSize, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[55] */ virtual uint32 GetNumPatrolVehiclesInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *outPatrolVehicleList, uint8 patrolVehicleListSize, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[56] */ virtual MAreal GetChaseCarPatrolDensity(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[57] */ virtual void SetChaseCarPatrolDensity(MAreal inChaseCarPatrolDensity, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[58] */ virtual uint8 GetChaseCarMaxChasers(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[59] */ virtual void SetChaseCarMaxChasers(uint8 inChaseCarMaxChasers, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[60] */ virtual MAreal GetChaseCarArmourLevel(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[61] */ virtual void SetChaseCarArmourLevel(MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[62] */ virtual void AddChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[63] */ virtual void RemoveChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[64] */ virtual void RemoveAllChaseCarVehicleTypes(bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[65] */ virtual void AddChaseCarCharacterType(ECharacterType inCharacterType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[66] */ virtual void RemoveChaseCarCharacterType(ECharacterType inCharacterType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[67] */ virtual void RemoveAllChaseCarCharacterTypes(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[68] */ virtual void AddChaseCarVehicleTint(int32 inTint, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[69] */ virtual void RemoveChaseCarVehicleTint(int32 inTint, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[70] */ virtual void RemoveAllChaseCarVehicleTints(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[71] */ virtual void AddChaseCarWeaponType(EWeapons inWeapon, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[72] */ virtual void RemoveChaseCarWeaponType(EWeapons inWeapon, AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	/* vtable[73] */ virtual void RemoveAllChaseCarWeaponTypes(AIFelonySystemPatrolCarTypeEnum inPatrolCarType);
	void SetCopsAlertStatus(AIFelonySystemCopAlertStatusEnum inCopAlertStatus);
	/* vtable[77] */ virtual void SetMissionHelicopterInUse(bool inMissionHelicopterInUse);
	/* vtable[78] */ virtual int GetMissionHelicopterInUseCount();
	/* vtable[79] */ virtual void SetMissionHelicopterInUseCount(int value);
	/* vtable[80] */ virtual void VehicleVehicleCollisionCallback(CAutoPtr<IVehicle,int> vehicleOne, CAutoPtr<IVehicle,int> vehicleTwo, MAv3 *impulse);
	/* vtable[81] */ virtual void VehicleObjectCollisionCallback(CAutoPtr<IVehicle,int> vehicle, MAv3 *impulse);
	/* vtable[82] */ virtual void VehiclePedestrianCollisionCallback(CAutoPtr<IVehicle,int> vehicle, CAutoPtr<ICharacter,int> victim);
	/* vtable[83] */ virtual void ShootWeaponCallback(CAutoPtr<const ICharacter,int> character);
	/* vtable[84] */ virtual void ShootSceneryCallback(CAutoPtr<const ICharacter,int> character);
	/* vtable[85] */ virtual void ShootVehicleCallback(CAutoPtr<const ICharacter,int> character, CAutoPtr<const IVehicle,int> victimVehicle);
	/* vtable[86] */ virtual void ShootPedCallback(CAutoPtr<const ICharacter,int> perpetrator, CAutoPtr<const ICharacter,int> victim);
	/* vtable[87] */ virtual void MeleePedCallback(CAutoPtr<const ICharacter,int> perpetrator, CAutoPtr<const ICharacter,int> victim);
	/* vtable[88] */ virtual void ShootGrenadeCallback(CAutoPtr<const ICharacter,int> perpetrator);
	/* vtable[89] */ virtual void JumpOnCarCallBack(CAutoPtr<const ICharacter,int> perpetrator, PHobject *objectJumpedOn);
	/* vtable[90] */ virtual void ScarePedsWithVehicleCallback(MAv4ref objectPosition);
private:
	void UpdatePredominantSpoolCenterVelocity();
	void UpdateFelonVisibility(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType, Class &atlas);
	void UpdateFelonPursuitAssignment(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType);
	void UpdatePatrolPingIn(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType, Class &atlas);
	/* vtable[75] */ virtual void AddPatrolCharactersToMinimap();
	/* vtable[76] */ virtual void EnableCops(bool cops);
	void LogAnonymousFelony(MAv4ref inFelonyPosition, AIFelonySystemVehicleFelonyTypeEnum vehicleFelonyType, AIFelonySystemWeaponFelonyTypeEnum weaponFelonyType, AIFelonySystemInCarWeaponFelonyTypeEnum inCarWeaponFelonyType);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>& operator*();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<hamster::CAutoPtr<IVehicle, int>, float>, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>& operator*();
	pair<const hamster::CAutoPtr<const IVehicle,int>,float>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& operator*();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>& operator*();
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AIFelonySystemPotentialPingPosition& operator*();
	AIFelonySystemPotentialPingPosition* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition, 64, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AIFelonySystemPotentialPingPosition& operator*();
	AIFelonySystemPotentialPingPosition* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct collidedVehicleData {
	bool isACop;
	bool isInAChase;
	bool isToBlame;
};

struct sSimpleYesNoQuestion<eMsgAreYouATruckCab,false> : sVehicleMessage {
	bool ret;
};

struct pair<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,bool> {
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> first;
	bool second;
};

struct SHamsterObject_InCage<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager,ECageType_FelonyManager> {
	SHamsterObject_InCage<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager,ECageType_FelonyManager>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager>,hamster::SHamsterObject_InCage<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager,ECageType_FelonyManager> > : SHamsterObject_InCage<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager,ECageType_FelonyManager> {
};

struct CHamsterObject<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager,ECageType_FelonyManager> : iif_c<false,hamster::SHamsterObject_OnHeap<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager>,hamster::SHamsterObject_InCage<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager,ECageType_FelonyManager> > {
};

struct CSingleton<AIFelonySystemFelonyManagerClass,ESingletonType_FelonyManager,ECageType_FelonyManager> : CHamsterObject<AIFelonySystemFelonyManagerClass,hamster::ESingletonType,ESingletonType_FelonyManager,IFelonyManager,ECageType_FelonyManager> {
};

int copDiff = 0;

float AIFelonySystemFelonyManagerClass::m_rVisibilityRangeSquaredArray[2] = {
	/* [0] = */ 5625.f,
	/* [1] = */ 10000.f
};

float AIFelonySystemFelonyManagerClass::m_rVisibilityHorizontalAngleCosineArray[2] = {
	/* [0] = */ 0.906307817f,
	/* [1] = */ 0.42261827f
};

float AIFelonySystemFelonyManagerClass::m_rVisibilityVerticalAngleCosineArray[2] = {
	/* [0] = */ 0.707106769f,
	/* [1] = */ 0.707106769f
};

float AIFelonySystemFelonyManagerClass::m_rAudibilityRangeSquaredArray[2] = {
	/* [0] = */ 900.f,
	/* [1] = */ 2500.f
};

float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorObstructionScaleFactorArray[5] = {
	/* [0] = */ 0.1f,
	/* [1] = */ 1.f,
	/* [2] = */ 6.94444452e-06f,
	/* [3] = */ 0.f,
	/* [4] = */ 0.f
};

float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorAggressionScaleFactorArray[5] = {
	/* [0] = */ 1.f,
	/* [1] = */ 0.1f,
	/* [2] = */ 6.94444452e-06f,
	/* [3] = */ 0.f,
	/* [4] = */ 0.f
};

float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorPowerScaleFactorArray[5] = {
	/* [0] = */ 1.f,
	/* [1] = */ 1.f,
	/* [2] = */ 6.94444452e-06f,
	/* [3] = */ 6.94444461e-05f,
	/* [4] = */ 0.f
};

float AIFelonySystemFelonyManagerClass::chaseCarParameterContributorRiskScaleFactorArray[5] = {
	/* [0] = */ 1.f,
	/* [1] = */ 1.f,
	/* [2] = */ 0.f,
	/* [3] = */ 0.f,
	/* [4] = */ 0.f
};

tVehicleModelUID AIFelonySystemFelonyManagerClass::AIFelonySystemVehicleTypeArray[2] = {
	/* [0] = */ 45,
	/* [1] = */ 11
};

tVehicleModelUID AIFelonySystemFelonyManagerClass::AIFelonySystemSecondaryVehicleTypeArray[2] = {
	/* [0] = */ 89,
	/* [1] = */ 89
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type AIFelonySystemFelonyManagerClass::ICharacterObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::~AIFelonySystemFelonyManagerClass,
		/* .__delta2 = */ -7240
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::Notify,
		/* .__delta2 = */ 2400
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIFelonySystemFelonyManagerClass virtual table[92] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::~AIFelonySystemFelonyManagerClass,
		/* .__delta2 = */ -7240
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumHeight,
		/* .__delta2 = */ 18936
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumDistance,
		/* .__delta2 = */ 18968
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::acquirableVehicleManagerNumberOfVehicles,
		/* .__delta2 = */ 18592
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::acquirableVehicleManagerVehicle,
		/* .__delta2 = */ 18704
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::acquirableVehicleManagerClosestVehicle,
		/* .__delta2 = */ 19000
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::acquirableVehicleManagerBorrowVehicle,
		/* .__delta2 = */ 19112
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::acquirableVehicleManagerReturnVehicle,
		/* .__delta2 = */ 19224
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::Step,
		/* .__delta2 = */ -6728
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::Notify_VehiclePingOut,
		/* .__delta2 = */ 14184
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::Notify_PlayerIsDead,
		/* .__delta2 = */ 18544
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::Notify_PlayerIsArrested,
		/* .__delta2 = */ 18568
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::AddFelonySuspect,
		/* .__delta2 = */ -136
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveFelonySuspect,
		/* .__delta2 = */ 1568
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveAllFelonySuspects,
		/* .__delta2 = */ 1920
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::IsCharacterRegistered,
		/* .__delta2 = */ 14472
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetFelonIndex,
		/* .__delta2 = */ 14528
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetNumFelons,
		/* .__delta2 = */ 14600
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetFelonCharacterPointer,
		/* .__delta2 = */ 14608
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetFelonVehicle,
		/* .__delta2 = */ 14832
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::IsFelonBeingChased,
		/* .__delta2 = */ 18384
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetCopFelonyLevel,
		/* .__delta2 = */ 14952
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetGoonFelonyLevel,
		/* .__delta2 = */ 15064
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetFelonyLevel,
		/* .__delta2 = */ 15176
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetFelonyLevel,
		/* .__delta2 = */ 15320
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetFelonsVehicleFelonyLevel,
		/* .__delta2 = */ 15744
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetFelonsVehicleFelonyLevel,
		/* .__delta2 = */ 15872
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetVehicleFelonyLevel,
		/* .__delta2 = */ 16136
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetVehicleFelonyLevel,
		/* .__delta2 = */ 16552
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetSuspicionLevel,
		/* .__delta2 = */ 16976
	},
	/* [31] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetSuspicionLevel,
		/* .__delta2 = */ 17104
	},
	/* [32] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetRelevantFelonyLevelIsVehicles,
		/* .__delta2 = */ 17280
	},
	/* [33] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetCopTimeAtLarge,
		/* .__delta2 = */ 17408
	},
	/* [34] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetCopTimeAtLarge,
		/* .__delta2 = */ 17504
	},
	/* [35] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetGoonTimeAtLarge,
		/* .__delta2 = */ 17608
	},
	/* [36] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetGoonTimeAtLarge,
		/* .__delta2 = */ 17704
	},
	/* [37] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetChaseCarBehaviourFlag,
		/* .__delta2 = */ 17808
	},
	/* [38] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetChaseCarBehaviourFlag,
		/* .__delta2 = */ 17952
	},
	/* [39] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetFelonIsImmune,
		/* .__delta2 = */ 18128
	},
	/* [40] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetFelonIsImmune,
		/* .__delta2 = */ 18256
	},
	/* [41] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::CreatePatrolCharacterOnFoot,
		/* .__delta2 = */ -31272
	},
	/* [42] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::CreatePatrolVehicleUnit,
		/* .__delta2 = */ -31232
	},
	/* [43] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::CreatePatrolHelicopterUnit,
		/* .__delta2 = */ -31192
	},
	/* [44] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::DeletePatrolCharacter,
		/* .__delta2 = */ -31152
	},
	/* [45] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::DeletePatrolVehicle,
		/* .__delta2 = */ -31112
	},
	/* [46] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::DeleteAllChaseEntities,
		/* .__delta2 = */ -31072
	},
	/* [47] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetNumChaseHelicopters,
		/* .__delta2 = */ -31000
	},
	/* [48] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetChaseHelicopter,
		/* .__delta2 = */ -30976
	},
	/* [49] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::DeleteChaseHelicopter,
		/* .__delta2 = */ -30936
	},
	/* [50] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetNumPatrolCharacters,
		/* .__delta2 = */ -30896
	},
	/* [51] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetPatrolCharacter,
		/* .__delta2 = */ -30872
	},
	/* [52] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetNumPatrolVehicles,
		/* .__delta2 = */ -30832
	},
	/* [53] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetPatrolVehicle,
		/* .__delta2 = */ -30808
	},
	/* [54] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetNumPatrolCharactersInVolume,
		/* .__delta2 = */ -30768
	},
	/* [55] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetNumPatrolVehiclesInVolume,
		/* .__delta2 = */ -30720
	},
	/* [56] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetChaseCarPatrolDensity,
		/* .__delta2 = */ 19328
	},
	/* [57] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetChaseCarPatrolDensity,
		/* .__delta2 = */ 19352
	},
	/* [58] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetChaseCarMaxChasers,
		/* .__delta2 = */ 19440
	},
	/* [59] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetChaseCarMaxChasers,
		/* .__delta2 = */ 19464
	},
	/* [60] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetChaseCarArmourLevel,
		/* .__delta2 = */ 19512
	},
	/* [61] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetChaseCarArmourLevel,
		/* .__delta2 = */ 19536
	},
	/* [62] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::AddChaseCarVehicleType,
		/* .__delta2 = */ 19560
	},
	/* [63] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleType,
		/* .__delta2 = */ 19600
	},
	/* [64] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTypes,
		/* .__delta2 = */ 19680
	},
	/* [65] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::AddChaseCarCharacterType,
		/* .__delta2 = */ 19720
	},
	/* [66] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveChaseCarCharacterType,
		/* .__delta2 = */ 19760
	},
	/* [67] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveAllChaseCarCharacterTypes,
		/* .__delta2 = */ 19808
	},
	/* [68] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::AddChaseCarVehicleTint,
		/* .__delta2 = */ 19936
	},
	/* [69] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleTint,
		/* .__delta2 = */ 19976
	},
	/* [70] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTints,
		/* .__delta2 = */ 20024
	},
	/* [71] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::AddChaseCarWeaponType,
		/* .__delta2 = */ 20152
	},
	/* [72] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveChaseCarWeaponType,
		/* .__delta2 = */ 20192
	},
	/* [73] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::RemoveAllChaseCarWeaponTypes,
		/* .__delta2 = */ 20240
	},
	/* [74] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetCopAlertStatus,
		/* .__delta2 = */ 14464
	},
	/* [75] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::AddPatrolCharactersToMinimap,
		/* .__delta2 = */ -30672
	},
	/* [76] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::EnableCops,
		/* .__delta2 = */ 20368
	},
	/* [77] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUse,
		/* .__delta2 = */ -30600
	},
	/* [78] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::GetMissionHelicopterInUseCount,
		/* .__delta2 = */ -30568
	},
	/* [79] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUseCount,
		/* .__delta2 = */ -30560
	},
	/* [80] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::VehicleVehicleCollisionCallback,
		/* .__delta2 = */ 4144
	},
	/* [81] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::VehicleObjectCollisionCallback,
		/* .__delta2 = */ 5512
	},
	/* [82] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::VehiclePedestrianCollisionCallback,
		/* .__delta2 = */ 5744
	},
	/* [83] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::ShootWeaponCallback,
		/* .__delta2 = */ 6168
	},
	/* [84] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::ShootSceneryCallback,
		/* .__delta2 = */ 6680
	},
	/* [85] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::ShootVehicleCallback,
		/* .__delta2 = */ 7192
	},
	/* [86] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::ShootPedCallback,
		/* .__delta2 = */ 7736
	},
	/* [87] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::MeleePedCallback,
		/* .__delta2 = */ 8672
	},
	/* [88] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::ShootGrenadeCallback,
		/* .__delta2 = */ 9264
	},
	/* [89] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::JumpOnCarCallBack,
		/* .__delta2 = */ 9736
	},
	/* [90] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIFelonySystemFelonyManagerClass::ScarePedsWithVehicleCallback,
		/* .__delta2 = */ 10016
	},
	/* [91] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
AIFelonySystemFelonyDataClass AIFelonySystemFelonyManagerClass::AIFelonySystemVehicleFelonyDataClassArray[17];
AIFelonySystemFelonyDataClass AIFelonySystemFelonyManagerClass::AIFelonySystemWeaponFelonyDataClassArray[18];
AIFelonySystemFelonyDataClass AIFelonySystemFelonyManagerClass::AIFelonySystemInCarWeaponFelonyDataClassArray[10];
AIFelonySystemPursuitDifficultyParameterPacket AIFelonySystemFelonyManagerClass::AIFelonySystemPursuitDifficultyParameterPacketArray[4];
CSingleton<AIFelonySystemFelonyManagerClass,ESingletonType_FelonyManager,ECageType_FelonyManager> singletonAIFelonySystemFelonyManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

AIFelonySystemFelonyManagerClass* AIFelonySystemFelonyManagerClass::AIFelonySystemFelonyManagerClass() {
	IFelonyManager *this;
	AcquirableVehicleManagerInterface *this;
	IInterface *this;
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	AIFelonySystemCityEnum eCity;
	AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	uint32 counter;
	uint32 counter;
}

void AIFelonySystemFelonyManagerClass::~AIFelonySystemFelonyManagerClass(int __in_chrg) {
	uint32 currentPatrolCarTypeAsInt;
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IFelonyManager *this;
	int __in_chrg;
	int __in_chrg;
	AcquirableVehicleManagerInterface *this;
	IInterface *this;
	int __in_chrg;
}

void AIFelonySystemFelonyManagerClass::Step(Class &atlas) {
	int currentLifeEventID;
	bool playerWasBeingChased;
	AIFelonySystemPatrolCarTypeEnum currentPatrolCarType;
	MAv4 anonFelonyPosition;
	MAreal result;
	MAv4 currentPosition;
	MAv4 *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	uint32 currentPatrolCarTypeAsInt;
	AIFelonySystemFelonySuspectClass *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<const IVehicle,int> vehicle;
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	MAreal felonSpeed;
	MAv4 felonPosition;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	Class *closestAIRoadNormalLanePtr;
	MAreal closestAILaneDistanceSquared;
	MAv4 closestAILaneAICurvePosition;
	MAreal closestAILaneAICurveParameter;
	AIDirectionEnum closestAILaneAIDirection;
	float closestRoadParameter;
	float closestRoadDistanceSquared;
	MAv4 closestRoadPosition;
	Class *closestRoad;
	fixed_list_node_pointers *ptrs;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	AIVector3FloatClass v3LaneHeading;
	MAv4 felonHeadingVector;
	AIVector3FloatClass v3FelonHeadingVector;
	MAreal cosAngleBetweenFelonHeadingAndLaneHeading;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	MAv4 *this;
	float x;
	float y;
	float z;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	AIExtremityEnum roadExtremity;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	uint32 currentVehicleFelonyAsInt;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	fixed_list_node_pointers *ptrs;
	uint32 currentVehicleFelonyAsIntegerPercent;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemCopRadioSampleManagerClass *this;
	AIFelonySystemCopRadioSampleManagerClass *this;
	uint32 inTimeOfLastEventOccurance;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	uint32 currentVehicleFelonyAsIntegerPercent;
	fixed_list_node_pointers *ptrs;
	uint32 inTimeOfLastEventOccurance;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	uint32 currentWeaponFelonyAsInt;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	fixed_list_node_pointers *ptrs;
	uint32 currentWeaponFelonyAsIntegerPercent;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemCopRadioSampleManagerClass *this;
	AIFelonySystemCopRadioSampleManagerClass *this;
	uint32 inTimeOfLastEventOccurance;
	AIFelonySystemFelonyDataClass *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	uint32 currentWeaponFelonyAsIntegerPercent;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	uint32 inTimeOfLastEventOccurance;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	uint32 currentInCarWeaponFelonyAsInt;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	fixed_list_node_pointers *ptrs;
	uint32 currentVehicleFelonyAsIntegerPercent;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemCopRadioSampleManagerClass *this;
	AIFelonySystemCopRadioSampleManagerClass *this;
	uint32 inTimeOfLastEventOccurance;
	AIFelonySystemFelonyDataClass *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	uint32 currentVehicleFelonyAsIntegerPercent;
	fixed_list_node_pointers *ptrs;
	uint32 inTimeOfLastEventOccurance;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<AICopCarCoordinatorClass,int> AICopCarCoordinatorPtr;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	float chaseCarParameterContributorArray[4];
	MAreal desiredChaseCarObstruction;
	MAreal desiredChaseCarAggression;
	MAreal desiredChaseCarPower;
	MAreal desiredChaseCarRisk;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	uint8 currentChaseCarParameterContributor;
	MAreal inCopObstruction;
	uint8 currentChaseCarParameterContributor;
	MAreal inCopAggresion;
	uint8 currentChaseCarParameterContributor;
	uint8 currentChaseCarParameterContributor;
	MAreal inCopPower;
	AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	AIFelonySystemPatrolDataClass *this;
	MAreal inChaseCarArmourLevel;
	AIFelonySystemPatrolDataClass *this;
	MAreal inChaseCarPatrolDensity;
	uint32 counter;
	uint32 counter;
	uint32 currentPatrolCarTypeAsInt;
	uint32 inTimeOfLastEventOccurance;
	bool bAware;
}

bool AIFelonySystemFelonyManagerClass::AddFelonySuspect(CAutoPtr<const CCharacter,int> inCharacter, MAreal inCopFelonyLevel, MAreal inGoonFelonyLevel, uint16 inCopTimeAtLarge, uint16 inGoonTimeAtLarge, bool inIsPriorityCharacter) {
	CAutoPtr<const CCharacter,int> piPlayerCharacter;
	bool spaceAvailable;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	uint32 currentPatrolCarTypeAsInt;
	AIFelonySystemFelonyManagerClass *pToCopy;
	AIFelonySystemFelonyManagerClass *from;
	AIFelonySystemFelonyManagerClass *p;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

bool AIFelonySystemFelonyManagerClass::RemoveFelonySuspect(CAutoPtr<const ICharacter,int> inCharacter) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemFelonyManagerClass *pToCopy;
	AIFelonySystemFelonyManagerClass *from;
	AIFelonySystemFelonyManagerClass *p;
	uint32 currentPatrolCarTypeAsInt;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

bool AIFelonySystemFelonyManagerClass::RemoveAllFelonySuspects() {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonyManagerClass *pToCopy;
	AIFelonySystemFelonyManagerClass *from;
	AIFelonySystemFelonyManagerClass *p;
	uint32 currentPatrolCarTypeAsInt;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	uint32 i;
	uint32 j;
}

bool AIFelonySystemFelonyManagerClass::RemoveAllFelonySuspectsButPlayer() {
	bool sts;
	CAutoPtr<const CCharacter,int> pCharacter;
	MAreal copFelonyLevel;
	MAreal goonFelonyLevel;
	uint16 copTimeAtLarge;
	uint16 goonTimeAtLarge;
	bool isPriorityCharacter;
	bool isOnFoot;
	AIFelonySystemFelonySuspectClass *suspectPtr;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonyManagerClass *pToCopy;
	AIFelonySystemFelonyManagerClass *from;
	AIFelonySystemFelonyManagerClass *p;
	uint32 currentPatrolCarTypeAsInt;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	uint32 i;
	uint32 j;
}

void AIFelonySystemFelonyManagerClass::Notify(ENotification eNotification, EDetails eDetails, CAutoPtr<ICharacter,int> pCharacter, EVehicleDoor eDoor) {}

void AIFelonySystemFelonyManagerClass::Notify_StartedGettingIn(CAutoPtr<CCharacter,int> pCharacter, EDetails eDetails) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	EDetails e;
	EDetails e;
}

void AIFelonySystemFelonyManagerClass::Notify_InVehicle(CAutoPtr<CCharacter,int> pCharacter, EDetails eDetails) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	EDetails e;
	CAutoPtr<IVehicle,int> piEnteredVehicle;
	bool vehicleIsCopCar;
	uint32 currentPatrolVehicleIndex;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	MAreal inFelonyLevel;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	MAreal inCurrentVehiclesFelonyLevel;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	uint32 inTimeOfLastEventOccurance;
	EDetails e;
}

void AIFelonySystemFelonyManagerClass::Notify_OutOfVehicle(CAutoPtr<CCharacter,int> pCharacter) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemFelonySuspectClass *this;
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	uint32 inTimeOfLastEventOccurance;
}

static __Q314IFelonyManager111VehicleVehicleCollisionCallback__32AIFelonySystemFelonyManagerClassGQ27hamstert8CAutoPtr2Z8IVehicleZiT1P4MAv3.0_19collidedVehicleData.14758() {}

collidedVehicleData* IFelonyManager::VehicleVehicleCollisionCallback__32AIFelonySystemFelonyManagerClassGQ27hamstert8CAutoPtr2Z8IVehicleZiT1P4MAv3.0::collidedVehicleData::collidedVehicleData() {}

void AIFelonySystemFelonyManagerClass::VehicleVehicleCollisionCallback(CAutoPtr<IVehicle,int> vehicleOne, CAutoPtr<IVehicle,int> vehicleTwo, MAv3 *impulse) {
	AIChaseManagerClass *pCopChaseManager;
	collidedVehicleData collidedVehicleDataArray[2];
	MAreal nearestPursuerToIncidentDistanceSquared;
	MAreal collisionMagnitude;
	uint32 currentPatrolCharacterIndex;
	IVehicle *p;
	IVehicle *from;
	MAreal result;
	sSimpleYesNoQuestion<eMsgAreYouATrailer,false> msgAreYouTrailer;
	sSimpleYesNoQuestion<eMsgAreYouATruckCab,false> msgAreYouCab;
	MAv3 *this;
	MAreal dummy;
	MAv3 dummy;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
}

void AIFelonySystemFelonyManagerClass::VehicleObjectCollisionCallback(CAutoPtr<IVehicle,int> vehicle, MAv3 *impulse) {
	MAreal dummy;
	MAv3 dummy;
	MAreal result;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *ptrs;
}

void AIFelonySystemFelonyManagerClass::VehiclePedestrianCollisionCallback(CAutoPtr<IVehicle,int> vehicle, CAutoPtr<ICharacter,int> victim) {
	bool victimIsCop;
	bool spotted;
	uint32 currentPatrolCharacterIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *ptrs;
	uint32 currentPatrolCharacterIndex;
}

void AIFelonySystemFelonyManagerClass::ShootWeaponCallback(CAutoPtr<const ICharacter,int> character) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	CAutoPtr<const IVehicle,int> charVehicle;
	CAutoPtr<const ICharacter,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *ptrs;
	int32 shortTime;
}

void AIFelonySystemFelonyManagerClass::ShootSceneryCallback(CAutoPtr<const ICharacter,int> character) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	CAutoPtr<const IVehicle,int> charVehicle;
	CAutoPtr<const ICharacter,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *ptrs;
	int32 shortTime;
}

void AIFelonySystemFelonyManagerClass::ShootVehicleCallback(CAutoPtr<const ICharacter,int> character, CAutoPtr<const IVehicle,int> victimVehicle) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	CAutoPtr<const IVehicle,int> charVehicle;
	CAutoPtr<const ICharacter,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	bool victimVehicleIsCopCar;
	uint32 currentPatrolVehicleIndex;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
}

void AIFelonySystemFelonyManagerClass::ShootPedCallback(CAutoPtr<const ICharacter,int> perpetrator, CAutoPtr<const ICharacter,int> victim) {
	bool victimIsCop;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	CAutoPtr<const IVehicle,int> perpVehicle;
	uint32 currentPatrolCharacterIndex;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	MAv4 felonyPosition;
	MAv4 felonyPosition;
}

void AIFelonySystemFelonyManagerClass::MeleePedCallback(CAutoPtr<const ICharacter,int> perpetrator, CAutoPtr<const ICharacter,int> victim) {
	bool victimIsCop;
	uint32 currentPatrolCharacterIndex;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	MAv4 felonyPosition;
	MAv4 felonyPosition;
}

void AIFelonySystemFelonyManagerClass::ShootGrenadeCallback(CAutoPtr<const ICharacter,int> perpetrator) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	CAutoPtr<const IVehicle,int> perpVehicle;
	CAutoPtr<const ICharacter,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *ptrs;
}

void AIFelonySystemFelonyManagerClass::JumpOnCarCallBack(CAutoPtr<const ICharacter,int> perpetrator, PHobject *objectJumpedOn) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	uint32 currentPatrolVehicleIndex;
}

void AIFelonySystemFelonyManagerClass::ScarePedsWithVehicleCallback(MAv4ref objectPosition) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	MAreal result;
	fixed_list_node_pointers *ptrs;
}

void AIFelonySystemFelonyManagerClass::UpdatePredominantSpoolCenterVelocity() {
	MAv2 spoolCentreVelocityMAv2;
	AIVector2FloatClass v2spoolCentreVelocity;
	float s;
	float t;
	AIVector3FloatClass newPosition;
	AIVector3FloatClass positionalChangeVector;
	MAreal result;
	MAreal result;
	MAreal result;
	CopRadioLocationEnum newCopRadioLocation;
	MAreal newHeading;
	CopRadioHeadingEnum newCopRadioHeading;
	uint32 inTimeOfLastEventOccurance;
	uint32 inTimeOfLastEventOccurance;
}

void AIFelonySystemFelonyManagerClass::UpdateFelonVisibility(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType, Class &atlas) {
	bool currentlyProcessingCops;
	AIFelonySystemPatrolDataClass *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> currentPatrolCharacter;
	MAreal currentChasePursuerDistanceSquared;
	MAv4 currentChasePursuerToFelonVector;
	uint32 currentFelonIndex;
	MAreal greatestFelonyLevel;
	bool eraIsNow;
	uint32 patrolCharacterIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal sumOfInverseSquareDistances;
	bool bCanTriggerChaseArray;
	MAv4 felonPosition;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	uint32 PatrolCharacterIndex;
	bool chasePursuerCanSeeFelon;
	bool chasePursuerCanHearFelon;
	bool chasePursuerIsConscious;
	MAv4 currentChasePursuerPosition;
	MAreal cosineOfAngleOfFelonElevation;
	MAreal currentChasePursuerToFelonVectorUnitDotCurrentChasePursuerHeadingVector;
	MAreal distanceMultiplierForHeading;
	MAv4 *this;
	MAv4 &rhs;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal inNearestPatrolEntityDistanceSquared;
	MAreal x;
	MAreal closestRoadParameter;
	MAreal closestRoadDistanceSquared;
	MAv4 closestRoadPosition;
	Class *closestRoad;
	MAreal felonClosestRoadDistanceSquared;
	MAv4 felonClosestRoadPosition;
	MAreal felonClosestRoadParameter;
	MAreal roadWidth;
	bool bounderOccluded;
	uint128_t t1;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint32 extremityAsInt;
	MAv4 bounderDirection;
	MAv4 currentChasePursuerPositionMinusBounderPosition;
	MAreal denominator;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAreal reciprocalDenominator;
	MAreal currentChasePursuerToFelonVectorIntersectionParameter;
	MAreal bounderDirectionIntersectionParameter;
	MAv4 *this;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal inverseSquareDistance;
	uint32 PatrolCharacterIndex;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal releventFelonyLevel;
	int8 desiredNumberOfPatrolCharacters;
	AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	MAreal reciprocalOfSumOfInverseSquareDistances;
	uint32 patrolCharacterIndex;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	CAutoPtr<AIChaseTargetClass,int> *this;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIChaseTargetClass *pToCopy;
	AIChaseTargetClass *from;
	AIChaseTargetClass *p;
	AIChaseTargetClass *from;
	uint32 PatrolCharacterIndex;
	EWeapons inWeapon;
	EWeapons inWeapon;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

void AIFelonySystemFelonyManagerClass::UpdateFelonPursuitAssignment(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType) {
	bool inCarCopAssignedToAnonymousFelony;
	bool onFootCopAssignedToAnonymousFelony;
	uint8 currentFelonIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > suspectIter;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolDataClass *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> patrolCharactersRequiringVehiclesArray[10];
	uint8 nextFreePatrolCharactersRequiringVehiclesArrayIndex;
	uint32 numAvailableChaseCarSlots;
	MAreal biggestTotalScore;
	uint32 indexOfPatrolCharacterWithBiggestScore;
	float totalScoreArray[20];
	MAreal biggestContributingScore;
	uint8 indexOfFelonWithBiggestContributingScore;
	bool felonFound;
	uint32 patrolCharacterIndex;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AICopCarCoordinatorClass,int> currentChaseCoordinatorPtr;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > k;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal currentFelonsContributingScore;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal currentFelonsContributingScore;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	CAutoPtr<AICopCarCoordinatorClass,int> thisChaseCarsCorrespondingCoordinator;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	MAreal inDesiredChaseSpeed;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<const IVehicle,int> felonVehicle;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<CCharacter,int> pCChar;
	CAutoPtr<const IVehicle,int> felonVehicle;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AICopCarCoordinatorClass,int> thisChaseCarsCorrespondingCoordinator;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<CCharacter,int> pCChar;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	bool chaseVehicleImmobilised;
	bool ejectPassengers;
	uint32 wheelIndex;
	AIFelonySystemCopRadioSampleManagerClass *this;
	uint32 inTimeOfLastEventOccurance;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	MAreal result;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal result;
	MAreal result;
	bool needsAssigning;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AICopCharacterListIterator;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	bool foundPursuerCloseToFelon;
	uint32 patrolCharacterIndex;
	CAutoPtr<AIChaseTargetClass,int> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	CAutoPtr<AIChaseTargetClass,int> *this;
	MAreal totalScore;
	MAreal reciprocalOfTotalScore;
	uint32 patrolCharacterIndex;
	uint32 patrolCharacterIndex;
	pair<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,bool> patrolVehicleWithAvailableSeatArray[5];
	uint8 nextFreePatrolVehicleWithAvailableSeatArrayIndex;
	float patrolCharacterToPartolVehicleWithFreeSeatScoreArray[10][5];
	bool allocationMade;
	AIFelonySystemPatrolDataClass *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	uint8 currentFullFatVehicleIndex;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> pFullFatPatrolVehicle;
	bool driverSideAssigned;
	bool passengerSideAssigned;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AICopCharacterListIterator;
	pair<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,bool> vehicleWithFreeSeat;
	pair<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,bool> vehicleWithFreeSeat;
	pair<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,bool> vehicleWithoutFreeSeat;
	pair<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,bool> vehicleWithoutFreeSeat;
	uint8 indexOfPatrolVehicleWithGreatestTotalScore;
	MAreal totalScoreOfPatrolVehicleWithGreatestTotalScore;
	uint8 indexOfPatrolCharacterWithGreatestContributingScoreToPatrolVehicleWithGreatestTotalScore;
	uint8 currentPatrolVehicleWithFreeSeatIndex;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	MAreal currentPatrolVehiclesTotalScore;
	uint8 indexOfPatrolCharacterWithGreatestContributingScore;
	MAreal contributingScoreOfPatrolCharacterWithGreatestContributingScore;
	MAv4 currentPatrolVehiclePosition;
	uint8 currentPatrolCharacterRequiringVehicleIndex;
	MAreal currentPatrolCharactersContributingScore;
	MAreal result;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	uint8 currentPatrolCharacterRequiringVehicleIndex;
}

void AIFelonySystemFelonyManagerClass::UpdatePatrolPingIn(AIFelonySystemPatrolCarTypeEnum currentPatrolCarType, Class &atlas) {
	bool currentlyProcessingCops;
	CAutoPtr<SpoolCentre,int> spoolCentreAutoPtr;
	uint32 numAvailableChaseCarSlots;
	uint32 numberOfChaseCarsOfThisType;
	uint32 numAvailableChaseCarsOfThisType;
	uint32 numAvailableChaseCars;
	uint32 numAvailableRoadBlockChaseCars;
	MAv2 spoolCentrePositionMAv2;
	AIVector2FloatClass v2spoolCentrePosition;
	MAv2 spoolCentreVelocityMAv2;
	AIVector2FloatClass v2spoolCentreVelocity;
	MAreal minValueOfCosOfFrontRange;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > neediestFelonIterator;
	uint8 currentFelonIndex;
	uint8 greatestNeed;
	uint8 indexOfFelonWithTheGreatestNeed;
	MAv4 felonPosition;
	MAv4 felonHeadingUnitVector;
	MAreal felonSpeed;
	bool considerRoadBlock;
	bool considerOutboundPingIn;
	bool considerHelicopter;
	bool considerOnFoot;
	bool considerSecondaryVehicle;
	AIVector2FloatClass v2felonPosition;
	AIVector2FloatClass v2spoolCenterToFelonVector;
	AIVector2FloatClass v2felonHeadingUnitVector;
	AIVector2FloatClass desiredPingInDirection;
	bool pingInOnFoot;
	bool inhibitOnFootPingIn;
	MAreal totalInboundScore;
	MAreal totalOutboundScore;
	uint8 numScores;
	static AIPingRoadDoughnutIntersectionClass DoughnutIntersectionArray[64];
	MAreal pingInRadiusSquared;
	MAreal pingInRadiusReciprocal;
	uint32 numberOfDoughnutIntersections;
	uint8 pingInAttemptCount;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	float s;
	float t;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	CAutoPtr<AIChaseTargetClass,int> *this;
	uint8 thisFelonsNumChaseCarsRequired;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal felonFelony;
	AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPursuitDifficultyParameterPacket currentPursuitDifficultyParameterPacket;
	AIFelonySystemPatrolDataClass *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > felonIterator;
	int32 felonIndex;
	float s;
	float t;
	MAreal dummy;
	float s;
	float t;
	float thisLength;
	MAreal greatestCosAngle;
	uint32 IntersectionWithGreatestCosAngle;
	AIVector2FloatClass HeadingToIntersectionWithGreatestCosAngle;
	bool roadIsClearWinner;
	static AIPingRoadDoughnutIntersectionClass DoughnutIntersectionArray[64];
	uint32 numberOfDoughnutIntersections;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	MAv2 result;
	MAv2 result;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	MAv2 HeadingToIntersectionMAv2;
	AIVector2FloatClass v2HeadingToIntersection;
	MAreal cosOfDeviationFromSpoolHeading;
	MAreal cosOfDeviationFromDesiredPingInDirection;
	MAreal outScore;
	MAreal inScore;
	uint32 inRoadIntersectionIndex;
	MAreal inpatrolVehiclePingScoreInbound;
	MAreal inpatrolVehiclePingScoreOutbound;
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> *to;
	void *place;
	MAreal parameterOnRoadToPingOnTo;
	AIVector3FloatClass AIRoadAICurveTangentDirectionUnit;
	AIVector3FloatClass positionOnRoad;
	AIVector3FloatClass positionOnLaneFurthestFromRoadCenter;
	AIVector3FloatClass positionOnLaneSecondFurthestFromRoadCenter;
	MAreal distanceSquaredFromRoadCenterOfLaneFurthestFromRoadCenter;
	MAreal distanceSquaredFromRoadCenterOfLaneSecondFurthestFromRoadCenter;
	AIVector3FloatClass vectorSpanningRoad;
	uint32 numCarsRequired;
	AIPingRoadDoughnutIntersectionClass *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	unsigned char currentPavementLaneIndex;
	MAv4 positionOnPavementLaneMAv4;
	AIVector3FloatClass positionOnPavementLane;
	MAreal result;
	MAreal result;
	MAreal result;
	unsigned char currentParkingLaneIndex;
	MAv4 positionOnParkingLaneMAv4;
	AIVector3FloatClass positionOnParkingLane;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 positionOnNormalLaneMAv4;
	AIVector3FloatClass positionOnNormalLane;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 positionOnNormalLaneMAv4;
	AIVector3FloatClass positionOnNormalLane;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal desiredFantasyChaseVehicleFacingDirection;
	float characterPositionOffset;
	MAreal desiredFantasyChaseCharacterFacingDirection;
	MAreal reciprocalTwiceNumCarsRequired;
	uint32 currentRoadBlockVehicleIndex;
	AIVector3FloatClass positionToPingOnTo;
	AIVector3FloatClass lateralOffSet;
	MAreal desiredFantasyChaseVehicleFacingDirectionWithRotationalOffset;
	PHengine *physicsEnginePtr;
	PHWorlCollisionResult physicsWorlCollisionResult[1];
	MAv3 phv3PositionToPingOnTo;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> pPatrolVehicle;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> pPatrolCharacter;
	uint128_t t1;
	uint128_t t2;
	uint32 inTimeOfLastEventOccurance;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	MAv2 result;
	MAv2 result;
	AIFelonySystemPatrolDataClass *this;
	AIFelonySystemPatrolDataClass *this;
	MAv2 HeadingToIntersectionMAv2;
	AIVector2FloatClass v2HeadingToIntersection;
	MAreal cosOfDeviationFromSpoolHeading;
	MAreal cosOfDeviationFromDesiredPingInDirection;
	MAreal outScore;
	MAreal inScore;
	uint32 inRoadIntersectionIndex;
	MAreal inpatrolVehiclePingScoreInbound;
	MAreal inpatrolVehiclePingScoreOutbound;
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,fuz::fixed_list_node_pointers> *to;
	void *place;
	MAreal totalScore;
	MAreal scoreCutoff;
	fixed_list_iterator<fuz::fixed_node_allocator<AIFelonySystemFelonyManagerClass::AIFelonySystemPotentialPingPosition,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	bool desiredPingInIsInbound;
	MAreal parameterOnRoadToPingOnTo;
	AIVector3FloatClass AIRoadAICurveTangentDirectionUnit;
	MAv2 HeadingToIntersectionMAv2;
	AIVector2FloatClass HeadingToIntersection;
	AIDirectionEnum AIDirection;
	MAreal mult;
	MAreal headingOfRoadAtPointToPingInTo;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	HamsterRandomClass *this;
	AIPingRoadDoughnutIntersectionClass *this;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	AIPingRoadDoughnutIntersectionClass *this;
	MAv4 positionToPingOnTo;
	bool typesToConciderArray[4];
	PHLineCollisionParameters lineCollisionParameters;
	PHLineCollisionResult lineCollisionResult;
	MAv4 &rhs;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIFelonySystemPatrolCharacterClass,int> piNewPatrolCharacter;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolDataClass *this;
	AIDirectionEnum direction;
	Class *lanePtr;
	MAv4 positionToPingOnTo;
	bool typesToConsiderArray[4];
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> pPatrolVehicle;
	AIFelonySystemCopRadioSampleManagerClass *this;
	uint32 inTimeOfLastEventOccurance;
	uint32 inTimeOfLastEventOccurance;
	uint32 inTimeOfLastEventOccurance;
	bool immediateChase;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *this;
	AIFelonySystemPatrolDataClass *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
}

void AIFelonySystemFelonyManagerClass::LogAnonymousFelony(MAv4ref inFelonyPosition, AIFelonySystemVehicleFelonyTypeEnum vehicleFelonyType, AIFelonySystemWeaponFelonyTypeEnum weaponFelonyType, AIFelonySystemInCarWeaponFelonyTypeEnum inCarWeaponFelonyType) {
	uint32 inTimeOfLastEventOccurance;
	uint32 inTimeOfLastEventOccurance;
	uint32 inTimeOfLastEventOccurance;
	AIFelonySystemPatrolDataClass *this;
	int32 shortTime;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void HamsterRandomClass::seed(int seed) {
	int i;
}

bool FelonySystemChaseStatusClass::GetRelevantFelonyLevelIsVehicles() {}

float AIVector2FloatClass::length() {
	AIVector2FloatClass *this;
	AIVector2FloatClass &rhs;
	AIVector2FloatClass *this;
}

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AIChasePursuerClass::GetPursuerHeadingVector() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

void fuz::fixed_list<EWeapons, 5, ri::fuz_container_failure_policy>::remove(EWeapons &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, float, 20, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<const IVehicle,int> &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const IVehicle,int> &__y;
	CAutoPtr<const IVehicle,int> &rhs;
	CAutoPtr<const IVehicle,int> &__x;
	CAutoPtr<const IVehicle,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void AIFelonySystemFelonyManagerClass::Notify_VehiclePingOut(CAutoPtr<const IVehicle,int> vehiclePingingOut) {
	CAutoPtr<const IVehicle,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	IVehicle *p;
}

AIFelonySystemCopAlertStatusEnum AIFelonySystemFelonyManagerClass::GetCopAlertStatus() {}

bool AIFelonySystemFelonyManagerClass::IsCharacterRegistered(CAutoPtr<const ICharacter,int> inCharacter) {
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

int32 AIFelonySystemFelonyManagerClass::GetFelonIndex(CAutoPtr<const ICharacter,int> inCharacter) {
	int32 felonIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

uint32 AIFelonySystemFelonyManagerClass::GetNumFelons() {}

CAutoPtr<const ICharacter,int> AIFelonySystemFelonyManagerClass::GetFelonCharacterPointer(uint32 felonIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass, 5, less<hamster::CAutoPtr<ICharacter, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<const ICharacter,int> &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const ICharacter,int> &__y;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<const ICharacter,int> &__x;
	CAutoPtr<const ICharacter,int> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

CAutoPtr<const IVehicle,int> AIFelonySystemFelonyManagerClass::GetFelonVehicle(CAutoPtr<const ICharacter,int> inCharacter) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

MAreal AIFelonySystemFelonyManagerClass::GetCopFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

MAreal AIFelonySystemFelonyManagerClass::GetGoonFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

MAreal AIFelonySystemFelonyManagerClass::GetFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

void AIFelonySystemFelonyManagerClass::SetFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, MAreal inFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal inFelonyLevel;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

MAreal AIFelonySystemFelonyManagerClass::GetFelonsVehicleFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

void AIFelonySystemFelonyManagerClass::SetFelonsVehicleFelonyLevel(CAutoPtr<const ICharacter,int> inCharacter, MAreal inVehicleFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal inVehicleFelonyLevel;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

MAreal AIFelonySystemFelonyManagerClass::GetVehicleFelonyLevel(CAutoPtr<const IVehicle,int> inVehicle, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<ICharacter,int> vehicleDriver;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

MAreal& fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, float, 20, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<const IVehicle,int> &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	CAutoPtr<const IVehicle,int> &__a;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void AIFelonySystemFelonyManagerClass::SetVehicleFelonyLevel(CAutoPtr<const IVehicle,int> inVehicle, MAreal inVehicleFelonyLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const IVehicle,int> &key;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<hamster::CAutoPtr<const IVehicle,int>,float,20,less<hamster::CAutoPtr<const IVehicle,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const IVehicle,int>,float>,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > j;
	CAutoPtr<const IVehicle,int> felonVehicle;
	fixed_list_node_pointers *ptrs;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal inCurrentVehiclesFelonyLevel;
}

MAreal AIFelonySystemFelonyManagerClass::GetSuspicionLevel(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

void AIFelonySystemFelonyManagerClass::SetSuspicionLevel(CAutoPtr<const ICharacter,int> inCharacter, MAreal inSuspicionLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	MAreal inSuspicionLevel;
}

bool AIFelonySystemFelonyManagerClass::GetRelevantFelonyLevelIsVehicles(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

uint16 AIFelonySystemFelonyManagerClass::GetCopTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void AIFelonySystemFelonyManagerClass::SetCopTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter, uint16 inTimeAtLarge) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	uint16 inTimeAtLarge;
}

uint16 AIFelonySystemFelonyManagerClass::GetGoonTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void AIFelonySystemFelonyManagerClass::SetGoonTimeAtLarge(CAutoPtr<const ICharacter,int> inCharacter, uint16 inTimeAtLarge) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	uint16 inTimeAtLarge;
}

bool AIFelonySystemFelonyManagerClass::GetChaseCarBehaviourFlag(CAutoPtr<const ICharacter,int> inCharacter, behaviourFlagMaskEnum inBehaviourFlagMask, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	behaviourFlagMaskEnum inBehaviourFlagMask;
	behaviourFlagMaskEnum inBehaviourFlagMask;
}

void AIFelonySystemFelonyManagerClass::SetChaseCarBehaviourFlag(CAutoPtr<const ICharacter,int> inCharacter, bool inBehaviourFlagValue, behaviourFlagMaskEnum inBehaviourFlagMask, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	bool inBehaviourFlagValue;
	behaviourFlagMaskEnum inBehaviourFlagMask;
	behaviourFlagMaskEnum inBehaviourFlagMask;
	bool inBehaviourFlagValue;
}

bool AIFelonySystemFelonyManagerClass::GetFelonIsImmune(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

void AIFelonySystemFelonyManagerClass::SetFelonIsImmune(CAutoPtr<const ICharacter,int> inCharacter, bool inIsImmune, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	bool inIsImmune;
}

bool AIFelonySystemFelonyManagerClass::IsFelonBeingChased(CAutoPtr<const ICharacter,int> inCharacter, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
	AIFelonySystemFelonySuspectClass *this;
	AIFelonySystemPatrolCarTypeEnum patrolCarType;
}

void AIFelonySystemFelonyManagerClass::Notify_PlayerIsDead() {
	uint32 inTimeOfLastEventOccurance;
}

void AIFelonySystemFelonyManagerClass::Notify_PlayerIsArrested() {
	uint32 inTimeOfLastEventOccurance;
}

unsigned int AIFelonySystemFelonyManagerClass::acquirableVehicleManagerNumberOfVehicles() {
	unsigned int totalAcquirableVehicles;
	int32 currentPatrolCarTypeAsInt;
	AIFelonySystemPatrolDataClass *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<IVehicle,int> AIFelonySystemFelonyManagerClass::acquirableVehicleManagerVehicle(unsigned int index) {
	int32 currentPatrolCarTypeAsInt;
	uint32 numAcquirableVehiclesOfCurrentType;
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> pPatrolVehicle;
}

float AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumHeight() {}

float AIFelonySystemFelonyManagerClass::acquirableVehicleManagerMaximumDistance() {}

CAutoPtr<IVehicle,int> AIFelonySystemFelonyManagerClass::acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed) {}

void AIFelonySystemFelonyManagerClass::acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {
	int32 currentPatrolCarTypeAsInt;
}

void AIFelonySystemFelonyManagerClass::acquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr) {
	int32 currentPatrolCarTypeAsInt;
}

MAreal AIFelonySystemFelonyManagerClass::GetChaseCarPatrolDensity(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

void AIFelonySystemFelonyManagerClass::SetChaseCarPatrolDensity(MAreal inChaseCarPatrolDensity, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	MAreal inChaseCarPatrolDensity;
}

uint8 AIFelonySystemFelonyManagerClass::GetChaseCarMaxChasers(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

void AIFelonySystemFelonyManagerClass::SetChaseCarMaxChasers(uint8 inChaseCarMaxChasers, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

MAreal AIFelonySystemFelonyManagerClass::GetChaseCarArmourLevel(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

void AIFelonySystemFelonyManagerClass::SetChaseCarArmourLevel(MAreal inChaseCarArmourLevel, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

void AIFelonySystemFelonyManagerClass::AddChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	tVehicleModelUID inVehicleType;
}

void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTypes(bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::AddChaseCarCharacterType(ECharacterType inCharacterType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::RemoveChaseCarCharacterType(ECharacterType inCharacterType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	ECharacterType inCharacterType;
}

void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarCharacterTypes(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
}

void AIFelonySystemFelonyManagerClass::AddChaseCarVehicleTint(int32 inTint, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::RemoveChaseCarVehicleTint(int32 inTint, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	int32 inTint;
}

void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarVehicleTints(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
}

void AIFelonySystemFelonyManagerClass::AddChaseCarWeaponType(EWeapons inWeapon, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::RemoveChaseCarWeaponType(EWeapons inWeapon, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	EWeapons inWeapon;
}

void AIFelonySystemFelonyManagerClass::RemoveAllChaseCarWeaponTypes(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<EWeapons,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<EWeapons,5,ri::fuz_container_failure_policy> *this;
}

void AIFelonySystemFelonyManagerClass::SetCopsAlertStatus(AIFelonySystemCopAlertStatusEnum inCopAlertStatus) {}

void AIFelonySystemFelonyManagerClass::EnableCops(bool cops) {}

fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list<pair<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass>, 5, ri::fuz_container_failure_policy>::insert(fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > at, pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> &val) {
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> &val;
	fixed_node<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> &from;
	fixed_node<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,fuz::fixed_list_node_pointers> *to;
	void *place;
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> &val;
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> &from;
	fixed_node<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,fuz::fixed_list_node_pointers> *to;
	void *place;
	pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass> &val;
}

void AIFelonySystemFelonyManagerClass::Notify_StartedAttemptingToGetIn(EDetails eDetails) {}

void AIFelonySystemFelonyManagerClass::Notify_StartedGettingOut(CAutoPtr<CCharacter,int> pCharacter) {}

void AIFelonySystemFelonyManagerClass::CreatePatrolCharacterOnFoot(MAv4 &inPosition, MAreal inHeading, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::CreatePatrolVehicleUnit(MAv4 &inPosition, MAreal inHeading, bool inSnapToTerrain, bool inIsSecondaryVehicleType, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::CreatePatrolHelicopterUnit(MAv4 &inPosition, MAreal inHeading, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::DeletePatrolCharacter(CAutoPtr<AIFelonySystemPatrolCharacterClass,int> &inPatrolCharacterToBeDeleted, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::DeletePatrolVehicle(CAutoPtr<AIFelonySystemPatrolVehicleClass,int> &inPatrolVehicleToBeDeleted, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::DeleteAllChaseEntities(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

uint32 AIFelonySystemFelonyManagerClass::GetNumChaseHelicopters(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

CAutoPtr<AIHelicopterClass,int> AIFelonySystemFelonyManagerClass::GetChaseHelicopter(uint32 inChaseHelicopterIndex, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

bool AIFelonySystemFelonyManagerClass::DeleteChaseHelicopter(uint32 inChaseHelicopterIndex, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolCharacters(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

CAutoPtr<AIFelonySystemPatrolCharacterClass,int> AIFelonySystemFelonyManagerClass::GetPatrolCharacter(uint32 index, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolVehicles(AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {
	AIFelonySystemPatrolDataClass *this;
}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemFelonyManagerClass::GetPatrolVehicle(uint32 index, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

CAutoPtr<AIFelonySystemPatrolVehicleClass,int> AIFelonySystemFelonyManagerClass::GetNearestAvailablePatrolVehicle(MAv4ref inPosition, bool &outIsPassengerSeat, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolCharactersInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolCharacterClass,int> *outPatrolCharacterList, uint8 patrolCharacterListSize, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

uint32 AIFelonySystemFelonyManagerClass::GetNumPatrolVehiclesInVolume(MAv4ref inPosition, MAreal inRadius, CAutoPtr<AIFelonySystemPatrolVehicleClass,int> *outPatrolVehicleList, uint8 patrolVehicleListSize, AIFelonySystemPatrolCarTypeEnum inPatrolCarType) {}

void AIFelonySystemFelonyManagerClass::AddPatrolCharactersToMinimap() {
	int32 currentPatrolCarTypeAsInt;
}

void AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUse(bool inMissionHelicopterInUse) {}

int AIFelonySystemFelonyManagerClass::GetMissionHelicopterInUseCount() {}

void AIFelonySystemFelonyManagerClass::SetMissionHelicopterInUseCount(int value) {}

creator_function_return_type hamster::CCagedObjectCreator<AIFelonySystemFelonyManagerClass, IFelonyManager, 12>::Create() {}

int32 HamsterRandomClass::asInt32() {}

void fuz::fixed_list<d4::assets::character::type, 5, ri::fuz_container_failure_policy>::remove(ECharacterType &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<d4::assets::character::type,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<d4::assets::character::type,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<int, 5, ri::fuz_container_failure_policy>::remove(int32 &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<int,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<int,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<tVehicleModelUID, 5, ri::fuz_container_failure_policy>::remove(tVehicleModelUID &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<tVehicleModelUID,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<tVehicleModelUID,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass, 5, less<hamster::CAutoPtr<ICharacter, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<const ICharacter,int> &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_map<hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass,5,less<hamster::CAutoPtr<const ICharacter,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const ICharacter,int> &__y;
	CAutoPtr<const ICharacter,int> &rhs;
	CAutoPtr<const ICharacter,int> &__x;
	CAutoPtr<const ICharacter,int> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<const ICharacter,int>,AIFelonySystemFelonySuspectClass>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_FelonySystem_AIFelonySystemFelonyManager_AIFelonySystemFelonyManager.cppuEaaaa() {}
