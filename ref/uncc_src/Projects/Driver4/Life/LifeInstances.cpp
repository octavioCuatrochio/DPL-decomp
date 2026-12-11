// STATUS: NOT STARTED

#include "LifeInstances.h"

struct CLifeSystem_SoftSaveVehicle : ResidentAreaDependantEventInterface, ResidentAreaDependantInterface {
private:
	MAv4 m_position;
	tVehicleModelUID m_type;
	CAutoPtr<IVehicle,int> m_pVehicle;
	bool m_bResourceRequested;
	
public:
	CLifeSystem_SoftSaveVehicle& operator=();
	CLifeSystem_SoftSaveVehicle();
	CLifeSystem_SoftSaveVehicle();
	/* vtable[1] */ virtual CLifeSystem_SoftSaveVehicle(CLifeSystem_SoftSaveVehicle*, int, void);
	CAutoPtr<IVehicle,int> CreateVehicle(tVehicleModelUID type, MAv4ref position, MAreal heading);
	void DeleteVehicle();
	CAutoPtr<IVehicle,int> GetVehicle();
	void RequestResource(tVehicleModelUID type);
	void UnRequestResource();
	/* vtable[2] */ virtual void residentAreaDependantEventLeftResidentArea();
	/* vtable[3] */ virtual void residentAreaDependantEventEnteredResidentArea();
	/* vtable[2] */ virtual MAv2 residentAreaDependantPosition();
	/* vtable[3] */ virtual float residentAreaDependantRadius();
};

struct singleton<CLifeInstances> {
	singleton<CLifeInstances>& operator=();
	singleton();
	singleton();
	static CLifeInstances& get(/* parameters unknown */);
private:
	static CLifeInstances* create_node(/* parameters unknown */);
	static void destroy_node(/* parameters unknown */);
};

struct SPlayerVehicleInfo {
	int m_vehicleType;
	MAv4 m_position;
};

struct SCreationInfo {
	CAutoPtr<ILifeActor,int> pObject;
	bool bCreateOnStart;
};

struct fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<ISpoolableMissionObject,int> value;
};

struct fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[396];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<ISpoolableMissionObject,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<ISpoolableMissionObject,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<ISpoolableMissionObject,int>& front();
	CAutoPtr<ISpoolableMissionObject,int>& front();
	CAutoPtr<ISpoolableMissionObject,int>& back();
	CAutoPtr<ISpoolableMissionObject,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node<CLifeInstances::SCreationInfo,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SCreationInfo value;
};

struct fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[528];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SCreationInfo& get_node_value(/* parameters unknown */);
	static SCreationInfo& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CLifeInstances::SCreationInfo,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CLifeInstances::SCreationInfo,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SCreationInfo& front();
	SCreationInfo& front();
	SCreationInfo& back();
	SCreationInfo& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CLifeInstances : singleton<CLifeInstances> {
private:
	static int MaxInstances;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> m_instances;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> m_removalList;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> m_attemptCreationList;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> m_creationList;
	CLifeSystem_SoftSaveVehicle m_softSaveVehicle;
	SPlayerVehicleInfo m_lastPlayerVehicle;
	
public:
	CLifeInstances& operator=();
	CLifeInstances();
	CLifeInstances(CLifeInstances*, int, void);
	CLifeInstances();
	void AskForInstance(CAutoPtr<ILifeActor,int> pActor, bool bCreateOnStart);
	void RemoveInstance(CAutoPtr<ISpoolableMissionObject,int> pLifeInstance);
	void RemoveAll();
	void RemoveAllUnwanted(bool destroyAttemptedList);
	void RemoveUnwantedInCylinder(MAv4ref position, MAreal radiusSquared, MAreal height);
	void RemoveAllWaiting(int eID);
	void Step();
	void MarkForRemoval(CAutoPtr<ISpoolableMissionObject,int> pObject);
	void MarkForCreation(CAutoPtr<ISpoolableMissionObject,int> pObject);
	bool WaitingForCreation();
	CAutoPtr<IVehicle,int> CreateVehicle(tVehicleModelUID type, MAv4ref position, MAreal heading);
	void DeleteSoftSaveVehicle();
	CAutoPtr<IVehicle,int> GetSoftSaveVehicle();
	void UnrequestSoftSaveVehicle();
	void RemoveFromCreationList(CAutoPtr<ILifeActor,int> pActor);
	void InformPlayerEnteringVehicle(int vehicleType);
	void InformPlayerExitingVehicle(int vehicleType, MAv4ref position);
	void ClearLastPlayerVehicle();
private:
	void RequestPlayerVehicle(int vehicleType);
	void UnrequestPlayerVehicle(int vehicleType);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<ISpoolableMissionObject,int>& operator*();
	CAutoPtr<ISpoolableMissionObject,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject, int>, 132, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<ISpoolableMissionObject,int>& operator*();
	CAutoPtr<ISpoolableMissionObject,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SCreationInfo& operator*();
	SCreationInfo* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo, 132, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SCreationInfo& operator*();
	SCreationInfo* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

__vtbl_ptr_type CLifeSystem_SoftSaveVehicle::ResidentAreaDependantInterface virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystem_SoftSaveVehicle::~CLifeSystem_SoftSaveVehicle,
		/* .__delta2 = */ 31584
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystem_SoftSaveVehicle::residentAreaDependantPosition,
		/* .__delta2 = */ 31872
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystem_SoftSaveVehicle::residentAreaDependantRadius,
		/* .__delta2 = */ 31968
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeSystem_SoftSaveVehicle virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystem_SoftSaveVehicle::~CLifeSystem_SoftSaveVehicle,
		/* .__delta2 = */ 31584
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystem_SoftSaveVehicle::residentAreaDependantEventLeftResidentArea,
		/* .__delta2 = */ 31832
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystem_SoftSaveVehicle::residentAreaDependantEventEnteredResidentArea,
		/* .__delta2 = */ 31864
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CLifeInstances g_lifeInstances;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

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

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CAutoPtr<IVehicle,int> CLifeSystem_SoftSaveVehicle::CreateVehicle(tVehicleModelUID type, MAv4ref position, MAreal heading) {
	CAutoPtr<ICreateVehicle,int> piVehicleManager;
	ICreateVehicle *result;
	ResidentAreaAutoPtrClass resi;
	SPingRadii radii;
}

void CLifeSystem_SoftSaveVehicle::DeleteVehicle() {
	CAutoPtr<ICreateVehicle,int> piVehicleManager;
	ICreateVehicle *result;
	CAutoPtr<const IVehicle,int> piToDelete1;
	IVehicle *p;
	IVehicle *from;
}

CLifeInstances* CLifeInstances::CLifeInstances() {
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
}

void CLifeInstances::AskForInstance(CAutoPtr<ILifeActor,int> pActor, bool bCreateOnStart) {
	bool bNeedOnStart;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CLifeInstances::SCreationInfo,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CLifeInstances::SCreationInfo,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CLifeInstances::SCreationInfo,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeInstances::SCreationInfo,132,ri::fuz_container_failure_policy> *this;
}

void CLifeInstances::RemoveInstance(CAutoPtr<ISpoolableMissionObject,int> pLifeInstance) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

void CLifeInstances::Step() {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	SHamsterDelete d;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	MAreal result;
}

void CLifeInstances::MarkForRemoval(CAutoPtr<ISpoolableMissionObject,int> pObject) {
	bool add;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
}

void CLifeInstances::MarkForCreation(CAutoPtr<ISpoolableMissionObject,int> pObject) {
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
}

void CLifeInstances::RemoveAll() {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	SHamsterDelete d;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

void CLifeInstances::RemoveAllUnwanted(bool destroyAttemptedList) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void CLifeInstances::RemoveUnwantedInCylinder(MAv4ref position, MAreal radiusSquared, MAreal height) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	MAv2 XZPosition;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	MAreal result;
	MAreal result;
	MAv2 result;
	bool wantToDelete;
	CSpoolableMissionObject *so;
	CSpoolableMissionObject *this;
	MAreal result;
	MAreal result;
	MAv2 diff;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
	CAutoPtr<IVehicle,int> pPlayerVehicle;
	CAutoPtr<IVehicle,int> pPlayerEnteringVehicle;
	MAv4 vehiclePosition;
	MAreal result;
	MAreal result;
	MAv2 diff;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAv2 result;
}

void CLifeInstances::RemoveAllWaiting(int eID) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter_current;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<ISpoolableMissionObject,int>,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	int ownerID;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

bool CLifeInstances::WaitingForCreation() {
	bool bWaiting;
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
}

void CLifeInstances::RemoveFromCreationList(CAutoPtr<ILifeActor,int> pActor) {
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeInstances::SCreationInfo,132,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterCurrent;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

CLifeInstances& getLifeInstanceManager() {}

CLifeSystem_SoftSaveVehicle* CLifeSystem_SoftSaveVehicle::CLifeSystem_SoftSaveVehicle() {
	ResidentAreaDependantEventInterface *this;
	IInterface *this;
}

void CLifeSystem_SoftSaveVehicle::~CLifeSystem_SoftSaveVehicle(int __in_chrg) {
	ResidentAreaDependantEventInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<IVehicle,int> CLifeSystem_SoftSaveVehicle::GetVehicle() {}

void CLifeSystem_SoftSaveVehicle::RequestResource(tVehicleModelUID type) {}

void CLifeSystem_SoftSaveVehicle::UnRequestResource() {}

void CLifeSystem_SoftSaveVehicle::residentAreaDependantEventLeftResidentArea() {}

void CLifeSystem_SoftSaveVehicle::residentAreaDependantEventEnteredResidentArea() {}

MAv2 CLifeSystem_SoftSaveVehicle::residentAreaDependantPosition() {
	MAv4 position;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

float CLifeSystem_SoftSaveVehicle::residentAreaDependantRadius() {}

CAutoPtr<IVehicle,int> CLifeInstances::CreateVehicle(tVehicleModelUID type, MAv4ref position, MAreal heading) {}

void CLifeInstances::DeleteSoftSaveVehicle() {}

CAutoPtr<IVehicle,int> CLifeInstances::GetSoftSaveVehicle() {}

void CLifeInstances::UnrequestSoftSaveVehicle() {}

void CLifeInstances::ClearLastPlayerVehicle() {}

void CLifeInstances::InformPlayerEnteringVehicle(int vehicleType) {}

void CLifeInstances::InformPlayerExitingVehicle(int vehicleType, MAv4ref position) {}

void CLifeInstances::RequestPlayerVehicle(int vehicleType) {}

void CLifeInstances::UnrequestPlayerVehicle(int vehicleType) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<ISpoolableMissionObject>(ISpoolableMissionObject *pPointer) {
	ECageType eCage;
	ISpoolableMissionObject *ptr;
	ECageType eCage;
}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeInstances.cppoSaaaa() {}
