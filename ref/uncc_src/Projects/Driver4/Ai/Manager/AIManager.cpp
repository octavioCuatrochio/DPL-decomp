// STATUS: NOT STARTED

#include "AIManager.h"

struct SAttractorAntiParking {
	Base m_base;
	
	SAttractorAntiParking& operator=();
	SAttractorAntiParking();
	SAttractorAntiParking();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
	float GetRadius();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb18995;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

typedef fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> AIManagerAttractorPtrListClass;

struct fixed_node<const SAttractorParkedVehicle *,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SAttractorParkedVehicle *value;
};

struct fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SAttractorParkedVehicle*& get_node_value(/* parameters unknown */);
	static SAttractorParkedVehicle*& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<const SAttractorParkedVehicle *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<const SAttractorParkedVehicle *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SAttractorParkedVehicle*& front();
	SAttractorParkedVehicle*& front();
	SAttractorParkedVehicle*& back();
	SAttractorParkedVehicle*& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AIVehicleClass& operator*();
	AIVehicleClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AIVehicleClass& operator*();
	AIVehicleClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AIManagerCharacterClass& operator*();
	AIManagerCharacterClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AIManagerCharacterClass& operator*();
	AIManagerCharacterClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AIVehicleClass& operator*();
	AIVehicleClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AIVehicleClass& operator*();
	AIVehicleClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct AIManagerVirtualVehicleDrawOrderClass {
private:
	AIVehicleClass *m_vehiclePtr;
	float m_gameCameraToVehicleDistanceSquared;
	bool m_actuallyDraw;
	
public:
	AIManagerVirtualVehicleDrawOrderClass& operator=();
	AIManagerVirtualVehicleDrawOrderClass();
	AIManagerVirtualVehicleDrawOrderClass();
	AIVehicleClass& vehicle();
	float gameCameraToVehicleDistanceSquared();
	bool actuallyDraw();
};

typedef fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> AIManagerVirtualVehicleDrawOrderListClass;

struct fixed_node<AIManagerVirtualVehicleDrawOrderClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	AIManagerVirtualVehicleDrawOrderClass value;
};

struct fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[640];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static AIManagerVirtualVehicleDrawOrderClass& get_node_value(/* parameters unknown */);
	static AIManagerVirtualVehicleDrawOrderClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AIManagerVirtualVehicleDrawOrderClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AIManagerVirtualVehicleDrawOrderClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	AIManagerVirtualVehicleDrawOrderClass& front();
	AIManagerVirtualVehicleDrawOrderClass& front();
	AIManagerVirtualVehicleDrawOrderClass& back();
	AIManagerVirtualVehicleDrawOrderClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	AIManagerVirtualVehicleDrawOrderClass& operator*();
	AIManagerVirtualVehicleDrawOrderClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass, 128, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AIManagerVirtualVehicleDrawOrderClass& operator*();
	AIManagerVirtualVehicleDrawOrderClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct ArrayInserter<SAttractorAntiParking> : ICollector {
	SAttractorAntiParking **m_array;
	uint m_num_elements;
	uint m_max_elements;
	
	ArrayInserter<SAttractorAntiParking>& operator=();
	ArrayInserter();
	/* vtable[1] */ virtual ArrayInserter(ArrayInserter<SAttractorAntiParking>*, int, void);
	ArrayInserter();
	/* vtable[2] */ virtual void AddResult(Base &attractor);
};

struct ArrayInserter<SAttractorParkedVehicle> : ICollector {
	SAttractorParkedVehicle **m_array;
	uint m_num_elements;
	uint m_max_elements;
	
	ArrayInserter<SAttractorParkedVehicle>& operator=();
	ArrayInserter();
	/* vtable[1] */ virtual ArrayInserter(ArrayInserter<SAttractorParkedVehicle>*, int, void);
	ArrayInserter();
	/* vtable[2] */ virtual void AddResult(Base &attractor);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<const SAttractorParkedVehicle *,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SAttractorParkedVehicle*& operator*();
	SAttractorParkedVehicle** operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SAttractorParkedVehicle *, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct sDevirtBubble {
	MAv4 m_v4BubbleCenter;
	MAv4 m_v4BubbleVelocity;
	MAreal m_rBubbleVirtualiseRadiusSquared;
	MAreal m_rBubbleDevirtualiseRadiusSquared;
	bool m_bBubbleIsAI;
};

struct pair<const tVehicleModelUID,float> {
	tVehicleModelUID first;
	MAreal second;
};

struct fixed_node<pair<const tVehicleModelUID,float>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const tVehicleModelUID,float> value;
};

struct fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const tVehicleModelUID,float>& get_node_value(/* parameters unknown */);
	static pair<const tVehicleModelUID,float>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const tVehicleModelUID,float>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const tVehicleModelUID,float>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const tVehicleModelUID,float>& front();
	pair<const tVehicleModelUID,float>& front();
	pair<const tVehicleModelUID,float>& back();
	pair<const tVehicleModelUID,float>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<tVehicleModelUID,float,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy> m_list;
	less<tVehicleModelUID> m_compare;
	
public:
	fixed_map(fixed_map<tVehicleModelUID,float,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<tVehicleModelUID,float,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	MAreal& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<tVehicleModelUID> key_comp();
	value_compare value_comp();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const tVehicleModelUID,float>& operator*();
	pair<const tVehicleModelUID,float>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<tVehicleModelUID, float>, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const tVehicleModelUID,float>& operator*();
	pair<const tVehicleModelUID,float>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<const tVehicleModelUID,bool> {
	tVehicleModelUID first;
	bool second;
};

struct fixed_node<pair<const tVehicleModelUID,bool>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const tVehicleModelUID,bool> value;
};

struct fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const tVehicleModelUID,bool>& get_node_value(/* parameters unknown */);
	static pair<const tVehicleModelUID,bool>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const tVehicleModelUID,bool>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const tVehicleModelUID,bool>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const tVehicleModelUID,bool>& front();
	pair<const tVehicleModelUID,bool>& front();
	pair<const tVehicleModelUID,bool>& back();
	pair<const tVehicleModelUID,bool>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<tVehicleModelUID,bool,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy> m_list;
	less<tVehicleModelUID> m_compare;
	
public:
	fixed_map(fixed_map<tVehicleModelUID,bool,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<tVehicleModelUID,bool,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	bool& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<tVehicleModelUID> key_comp();
	value_compare value_comp();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const tVehicleModelUID,bool>& operator*();
	pair<const tVehicleModelUID,bool>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<tVehicleModelUID, bool>, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const tVehicleModelUID,bool>& operator*();
	pair<const tVehicleModelUID,bool>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct VVPointerAndDistanceSquaredStruct {
	CAutoPtr<AIVirtualVehicleClass,int> m_pVirtualVehicle;
	MAreal m_rDistanceSquared;
	
	VVPointerAndDistanceSquaredStruct& operator=();
	VVPointerAndDistanceSquaredStruct();
	VVPointerAndDistanceSquaredStruct();
	bool operator<();
};

typedef fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> theVVPointerAndDistanceSquaredVectorType;

struct fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> {
private:
	a4 m_array[66];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	VVPointerAndDistanceSquaredStruct& at();
	VVPointerAndDistanceSquaredStruct& at();
	VVPointerAndDistanceSquaredStruct& operator[]();
	VVPointerAndDistanceSquaredStruct& operator[]();
	VVPointerAndDistanceSquaredStruct* begin();
	VVPointerAndDistanceSquaredStruct* begin();
	VVPointerAndDistanceSquaredStruct* end();
	VVPointerAndDistanceSquaredStruct* end();
	reverse_iterator<VVPointerAndDistanceSquaredStruct *> rbegin();
	reverse_iterator<const VVPointerAndDistanceSquaredStruct *> rbegin();
	reverse_iterator<VVPointerAndDistanceSquaredStruct *> rend();
	reverse_iterator<const VVPointerAndDistanceSquaredStruct *> rend();
	VVPointerAndDistanceSquaredStruct& front();
	VVPointerAndDistanceSquaredStruct& front();
	VVPointerAndDistanceSquaredStruct& back();
	VVPointerAndDistanceSquaredStruct& back();
	void push_back();
	void pop_back();
	fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy>& operator=();
	void assign();
	VVPointerAndDistanceSquaredStruct* erase();
	VVPointerAndDistanceSquaredStruct* erase();
	void clear();
	VVPointerAndDistanceSquaredStruct* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	VVPointerAndDistanceSquaredStruct* typed_array();
	VVPointerAndDistanceSquaredStruct* typed_array();
	VVPointerAndDistanceSquaredStruct* indexed_pointer();
	VVPointerAndDistanceSquaredStruct* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct SHamsterObject_OnHeap<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass> {
	SHamsterObject_OnHeap<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass>,hamster::SHamsterObject_InCage<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass,ECageType_End> > : SHamsterObject_OnHeap<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass> {
};

struct CHamsterObject<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass>,hamster::SHamsterObject_InCage<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass,ECageType_End> > {
};

struct CSingleton<AIManagerClass,ESingletonType_AIManager,ECageType_End> : CHamsterObject<AIManagerClass,hamster::ESingletonType,ESingletonType_AIManager,AIManagerClass,ECageType_End> {
};

struct VehicleSpecificationCountClass {
private:
	CAutoPtr<const IVehicleSpecification,int> m_vehicleSpecificationPtr;
	unsigned int m_count;
	
public:
	VehicleSpecificationCountClass& operator=();
	VehicleSpecificationCountClass();
	VehicleSpecificationCountClass();
	bool operator<();
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr();
	unsigned int count();
	void setCount();
};

typedef fixed_vector<AI::Manager::VehicleSpecificationCountClass,32,ri::fuz_container_failure_policy> VehicleSpecificationCountVectorClass;

struct fixed_vector<AI::Manager::VehicleSpecificationCountClass,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<AI::Manager::VehicleSpecificationCountClass,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	VehicleSpecificationCountClass& at();
	VehicleSpecificationCountClass& at();
	VehicleSpecificationCountClass& operator[]();
	VehicleSpecificationCountClass& operator[]();
	VehicleSpecificationCountClass* begin();
	VehicleSpecificationCountClass* begin();
	VehicleSpecificationCountClass* end();
	VehicleSpecificationCountClass* end();
	reverse_iterator<AI::Manager::VehicleSpecificationCountClass *> rbegin();
	reverse_iterator<const AI::Manager::VehicleSpecificationCountClass *> rbegin();
	reverse_iterator<AI::Manager::VehicleSpecificationCountClass *> rend();
	reverse_iterator<const AI::Manager::VehicleSpecificationCountClass *> rend();
	VehicleSpecificationCountClass& front();
	VehicleSpecificationCountClass& front();
	VehicleSpecificationCountClass& back();
	VehicleSpecificationCountClass& back();
	void push_back();
	void pop_back();
	fixed_vector<AI::Manager::VehicleSpecificationCountClass,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	VehicleSpecificationCountClass* erase();
	VehicleSpecificationCountClass* erase();
	void clear();
	VehicleSpecificationCountClass* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	VehicleSpecificationCountClass* typed_array();
	VehicleSpecificationCountClass* typed_array();
	VehicleSpecificationCountClass* indexed_pointer();
	VehicleSpecificationCountClass* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

bool AIManagerSingletonExists = false;
uint32 numberOfAntiParkingAttractors = 0;
unsigned int AIManagerCurrentAttractorPtrArrayIndex = 0;

unsigned int AIManagerNumberOfAttractorPtrs[2] = {
	/* [0] = */ 0,
	/* [1] = */ 0
};

unsigned int AIMAnagerNumberOfNewAttractorPtrs = 0;
MAreal AIManagerMinimumMovingObjectManagerLocationOccupiedTime = 5.f;
MAreal AIManagerMovingObjectManagerLocationOccupiedTimeRange = 0.f;
float PINGRADIUSTOLERANCE = 0.8f;
bool scalerunonce;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type attractor::ArrayInserter<SAttractorParkedVehicle> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorParkedVehicle>::~ArrayInserter,
		/* .__delta2 = */ -5328
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorParkedVehicle>::AddResult,
		/* .__delta2 = */ -3960
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::ArrayInserter<SAttractorAntiParking> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorAntiParking>::~ArrayInserter,
		/* .__delta2 = */ -5376
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorAntiParking>::AddResult,
		/* .__delta2 = */ -3912
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIManagerClass::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::~AIManagerClass,
		/* .__delta2 = */ -26496
	},
	/* [2] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::ProcessCommand,
		/* .__delta2 = */ 15024
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIManagerClass::AcquirableVehicleManagerInterface virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::~AIManagerClass,
		/* .__delta2 = */ -26496
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::acquirableVehicleManagerMaximumHeight,
		/* .__delta2 = */ 14504
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::acquirableVehicleManagerMaximumDistance,
		/* .__delta2 = */ 14536
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::acquirableVehicleManagerNumberOfVehicles,
		/* .__delta2 = */ 1432
	},
	/* [5] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::acquirableVehicleManagerVehicle,
		/* .__delta2 = */ 1640
	},
	/* [6] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::acquirableVehicleManagerClosestVehicle,
		/* .__delta2 = */ 14568
	},
	/* [7] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::acquirableVehicleManagerBorrowVehicle,
		/* .__delta2 = */ 14688
	},
	/* [8] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::acquirableVehicleManagerReturnVehicle,
		/* .__delta2 = */ 1880
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIManagerClass::ResidentAreaChangedEventInterface virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::~AIManagerClass,
		/* .__delta2 = */ -26496
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::residentAreaChangedEvent,
		/* .__delta2 = */ 15000
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIManagerClass virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::~AIManagerClass,
		/* .__delta2 = */ -26496
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::residentAreaDependantEventLeftResidentArea,
		/* .__delta2 = */ 2392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIManagerClass::residentAreaDependantEventEnteredResidentArea,
		/* .__delta2 = */ 14992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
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
CLifeActor_TrainPtrListClass CLifeActor_TrainPtrList;
fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> AIManagerAttractorPtrListArray[7];
CAutoPtr<ICharacter,int> AIManagerCharacterAutoPtr;
AIManagerVirtualVehicleDrawOrderListClass AIManagerVirtualVehicleDrawOrderList;
CSingleton<AIManagerClass,ESingletonType_AIManager,ECageType_End> singletonAIManager;

static EAttractorSubType AIManagerAttractorTypeArray[7] = {
	/* [0] = */ EAttractorSubType_ParkedVehicle_Generic,
	/* [1] = */ EAttractorSubType_ParkedVehicle_FourWheelDrive,
	/* [2] = */ EAttractorSubType_ParkedVehicle_Sports,
	/* [3] = */ EAttractorSubType_ParkedVehicle_Truck,
	/* [4] = */ EAttractorSubType_ParkedVehicle_Chopper,
	/* [5] = */ EAttractorSubType_ParkedVehicle_SportsBike,
	/* [6] = */ EAttractorSubType_ParkedVehicle_Motocross
};

static EAttractorSubType AIManagerVehicleClassTypeAttractorTypeArray[14] = {
	/* [0] = */ EAttractorSubType_ParkedVehicle_Generic,
	/* [1] = */ EAttractorSubType_ParkedVehicle_Sports,
	/* [2] = */ EAttractorSubType_ParkedVehicle_Generic,
	/* [3] = */ EAttractorSubType_ParkedVehicle_Truck,
	/* [4] = */ EAttractorSubType_ParkedVehicle_Truck,
	/* [5] = */ EAttractorSubType_ParkedVehicle_Generic,
	/* [6] = */ EAttractorSubType_ParkedVehicle_SportsBike,
	/* [7] = */ EAttractorSubType_ParkedVehicle_Generic,
	/* [8] = */ EAttractorSubType_ParkedVehicle_SportsBike,
	/* [9] = */ EAttractorSubType_ParkedVehicle_SportsBike,
	/* [10] = */ EAttractorSubType_ParkedVehicle_Generic,
	/* [11] = */ EAttractorSubType_ParkedVehicle_FourWheelDrive,
	/* [12] = */ EAttractorSubType_ParkedVehicle_Motocross,
	/* [13] = */ EAttractorSubType_ParkedVehicle_Chopper
};

SAttractorAntiParking *antiParkingAttractorPtrArray[64];
SAttractorParkedVehicle *AIManagerAttractorPtrArray[2][64];
SAttractorParkedVehicle *AIManagerNewAttractorPtrArray[64];
unsigned int vehiclescales[9];
arg<1> {anonymous}::_1;
arg<2> {anonymous}::_2;
arg<3> {anonymous}::_3;
arg<4> {anonymous}::_4;
arg<5> {anonymous}::_5;
arg<6> {anonymous}::_6;
arg<7> {anonymous}::_7;
arg<8> {anonymous}::_8;
arg<9> {anonymous}::_9;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type AIVirtualVehicleClass virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::~AIVirtualVehicleClass,
		/* .__delta2 = */ -18520
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetPosition,
		/* .__delta2 = */ -18288
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetMatrix,
		/* .__delta2 = */ -18168
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetHeading,
		/* .__delta2 = */ -18280
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetHeadingVector,
		/* .__delta2 = */ -18176
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetSpeed,
		/* .__delta2 = */ -18224
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetVelocity,
		/* .__delta2 = */ -18232
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetBoundingRadius,
		/* .__delta2 = */ -18104
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::movingObjectWidth,
		/* .__delta2 = */ -18128
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::movingObjectLength,
		/* .__delta2 = */ -18120
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::movingObjectHeight,
		/* .__delta2 = */ -18112
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

AIManagerClass* AIManagerClass::AIManagerClass() {
	ResidentAreaDependantEventInterface *this;
	IInterface *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	AIManagerClass *pToCopy;
	AIManagerClass *from;
	AIManagerClass *p;
	unsigned int vehicleTypeIndex;
}

void AIManagerClass::AIManagerInitialise(int hamsterRandomSeed, Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles, float realVehiclePingInRadius, float realVehiclePingOutRadius, float pedestrianPingInRadius, float pedestrianPingOutRadius) {
	HamsterRandomClass *this;
	int seed;
	int i;
	AIManagerClass *this;
	float realVehiclePingInRadius;
	MAreal x;
	AIManagerClass *this;
	float realVehiclePingOutRadius;
	MAreal x;
	AIManagerClass *this;
	float pedestrianPingInRadius;
	MAreal x;
	AIManagerClass *this;
	float pedestrianPingOutRadius;
	MAreal x;
}

void AIManagerClass::AIManagerReinitialise(int randomSeed, Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles) {
	HamsterRandomClass *this;
	int seed;
	int i;
	uint128_t t1;
	uint128_t t2;
}

void AIManagerClass::~AIManagerClass(int __in_chrg) {
	AIManagerClass *pToCopy;
	AIManagerClass *from;
	AIManagerClass *p;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ResidentAreaDependantEventInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool civilianVehiclePingOutAble(AIVehicleClass &AIVehicle, MAv4 &gameCameraPosition, MAv4 &gameCameraDirection) {
	MAv4 &rhs;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

bool parkedCivilianVehiclePingOutAble(AIVehicleClass &AIVehicle, MAv4 &gameCameraPosition, MAv4 &gameCameraDirection) {
	MAv4 &rhs;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void AIManagerClass::step(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked, Class &atlas) {
	MAv4 malarkeyPosition;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> characterAutoPtr;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	AIVirtualVehicleClass &AIVehicleAIVirtualVehicle;
	fixed_list_node_pointers *ptrs;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	MAm4 gameCameraMatrix;
	MAv4 gameCameraPosition;
	MAv4 gameCameraDirection;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> characterAutoPtr;
	CAutoPtr<IVehicle,int> vehicleAutoPtr;
	Enum vehicleType;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	bool beingDriven;
	unsigned int numberOfAICivilianCars;
	unsigned int AICivilianCarIndex;
	AIDirectionEnum atlasClosestRoadNormalLaneDirection;
	float atlasClosestRoadNormalLaneParameter;
	float atlasClosestRoadNormalLaneDistanceSquared;
	MAv4 atlasClosestRoadNormalLanePosition;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	bool getOut;
	MAv4 *this;
	MAreal result;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	unsigned int characterRoleIndex;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> &characterManagerCharacterContainer;
	CAutoPtr<ICharacter,int> *characterManagerCharacterContainerIterator;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ICharacter,int> *this;
	CAutoPtr<ICharacter,int> *this;
	float smallestAICopCarAIToAIChaseTargetDirectionLengthSquared;
	uint128_t t1;
	uint128_t t2;
	unsigned int theAIChaseManagerIndex;
	AIChaseManagerClass *AIChaseManagerPtr;
	AIChaseManagerClass *this;
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int chasePursuerIndex;
	CAutoPtr<AICopCarAIClass,int> AICopCarAIAutoPtr;
	CAutoPtr<AIChaseTargetClass,int> AIChaseTargetAutoPtr;
	MAv3 AICopCarAIPositionMAv3;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
}

void AIVirtualVehicleDraw(AIVehicleClass &AIVehicle, fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> &characterList, CAutoPtr<IViewport_Draw,int> viewportDrawAutoPtr, bool actuallyDraw) {
	AIVirtualVehicleClass *pVirtualVehicle;
	ePartSubType pLights[10];
	int32 lightsArrayIndex;
	MAreal stepFraction;
	MAm4 oldTransformationMatrix;
	MAm4 newTransformationMatrix;
	MAm4 lerpedTransformationMatrix;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	ECharacterType charType;
	bool foundAIManagerCharacter;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	AIVehicleClass *p;
	MAv4 offset;
	ECheapAnim eCheapAnim;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
}

void AIManagerClass::draw(CAutoPtr<IViewport_Draw,int> viewportDrawAutoPtr) {
	MAm4 gameCameraMatrix;
	unsigned int vehicleTypeIndex;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	MAv4 vehiclePosition;
	float vehicleRadius;
	float gameCameraToVehicleDistanceSquared;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > orderListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	float gameCameraToVehicleDistanceSquared;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	float gameCameraToVehicleDistanceSquared;
	fixed_list_node_pointers *at_prev;
	fixed_node<AIManagerVirtualVehicleDrawOrderClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<AIManagerVirtualVehicleDrawOrderClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AIManagerVirtualVehicleDrawOrderClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > orderListIterator;
}

void AIManagerClass::maximisePopulationOfAIVehicles(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked) {
	bool didNotPingDueToNoVehicles;
	unsigned int AIManagerAttractorTypeIndex;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	CAutoPtr<SpoolCentre,int> primarySpoolCentreAutoPtr;
	MAv2 spoolCentrePositionMAv2;
	MAv3 spoolCentrePositionMAv3;
	unsigned int previousAttractorPtrArrayIndex;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	Search search;
	ArrayInserter<SAttractorAntiParking> attractorInserter;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	AccessorObject<attractor::pred::AlwaysTrue> *this;
	AccessorObjectBase *this;
	Search search;
	ArrayInserter<SAttractorParkedVehicle> attractorInserter;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	SAttractorParkedVehicle **array;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	unsigned int attractorPtrIndex;
	bool newAttractor;
	unsigned int previousAttractorPtrIndex;
	unsigned int AIManagerAttractorTypeIndex;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const SAttractorParkedVehicle *,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<const SAttractorParkedVehicle *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const SAttractorParkedVehicle *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	unsigned int vehicleTypeIndex;
	unsigned int AIManagerAttractorTypeIndex;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int numberToPing;
	static VehicleSpecificationAutoPtrVectorClass attractorVehicleSpecificationAutoPtrVector;
	bool possibleToPing;
	unsigned int failedAttemptCount;
	unsigned int attractorVehicleSpecificationAutoPtrIndex;
	size_t size;
	vehicleSpecificationWithWeight *vehicleSpecificationAutoPtrVectorIterator;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	vehicleSpecificationWithWeight &val;
	vehicleSpecificationWithWeight &from;
	vehicleSpecificationWithWeight &val;
	vehicleSpecificationWithWeight &from;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerAttractorPtrListIterator;
	MAv4 attractorDirectionUnit;
	bool typesToConciderArray[4];
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	HamsterRandomClass *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	size_t index;
	size_t index;
	fixed_list_node_pointers *ptrs;
	uint128_t t1;
	uint128_t t2;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass normalDirectionUnit;
	AIVector3FloatClass binormalDirectionUnit;
	float x;
	float thisLength;
	float thisLength;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int vehicleTypeIndex;
	unsigned int numberOfTypeAIVehicles;
	unsigned int maximumNumberOfTypeAIVehicles;
	bool possibleToPing;
	unsigned int pingLocationNoGoodCount;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	bool rareSelected;
	int32 index;
	MAv4 position;
	MAv4 tangentDirectionUnit;
	MAv4 normalDirectionUnit;
	MAv4 binormalDirectionUnit;
	bool gotLocation;
	Class *roadPtr;
	AIDirectionEnum laneAIDirection;
	Class *roadLanePtr;
	Class *roadNormalLanePtr;
	Class *roadPavementLanePtr;
	Class *roadParkingLanePtr;
	float parameter;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	MAreal randomSelecta;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	MAv2 roadLaneOffsetPosition;
	Class *roadPtr;
	MAv4 AILanePosition;
	MAv4 AIRoadTangentDirectionUnit;
	MAv4 AIRoadNormalDirectionUnit;
	MAv4 AIRoadBinormalDirectionUnit;
	bool antiParkingAttractorCollisionAvoided;
	MAreal dummy;
	MAreal dummy;
	uint32 antiParkingAttracterIndex;
	MAreal minimumDistance;
	MAreal minimumDistanceSquared;
	MAreal result;
	Class *this;
	Class *this;
	bool notTooClose;
	MAreal tooCloseDistanceSquared;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > vehicleIterator;
	MAreal result;
	bool typesToConsiderArray[4];
	AIVector3FloatClass v3Position;
	AIVector3FloatClass v3TangentDirectionUnit;
	AIVector3FloatClass v3NormalDirectionUnit;
	AIVector3FloatClass v3BinormalDirectionUnit;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	bool possibleToPing;
	unsigned int pingLocationNoGoodCount;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	bool rareSelected;
	int32 index;
	Class *roadPtr;
	AIDirectionEnum laneAIDirection;
	Class *roadLanePtr;
	Class *roadNormalLanePtr;
	Class *roadPavementLanePtr;
	Class *roadParkingLanePtr;
	float parameter;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	MAreal randomSelecta;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<AI::Manager::vehicleSpecificationWithWeight,16,ri::fuz_container_failure_policy> *this;
	Class *this;
	MAv4 locationPosition;
	MAv4 locationTangentDirectionUnit;
	MAv4 locationNormalDirectionUnit;
	MAv4 locationBinormalDirectionUnit;
	float initialSpeed;
	float movingObjectManagerLocationOccupiedTime;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	AICivilianRoadMapClass *this;
	float AILaneAICurveLength;
	float minimumParameter;
	float parameterRange;
	Enum AILaneAICurveAISplineCurvature;
	MAreal s;
	MAreal dummy;
	MAv4 result;
	bool typesToConsiderArray[4];
	bool tooClose;
	AICivilianRoadMapClass *this;
	uint32 numCopChasers;
	MAreal result;
	uint32 numGoonChasers;
	MAreal result;
	uint32 numMissionChasers;
	MAreal result;
	uint32 uiIncludeCategories;
	tVSCTEntry *pVSCT;
	ECharacterType characterType;
	AIVector3FloatClass v3Position;
	AIVector3FloatClass v3TangentDirectionUnit;
	AIVector3FloatClass v3NormalDirectionUnit;
	AIVector3FloatClass v3BinormalDirectionUnit;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AICivilianRoadMapClass *this;
}

static __Q314AIManagerClass64VirtualiseDevirtualisePopulationOfAIVehicles__14AIManagerClass.0_13sDevirtBubble.14040() {}

sDevirtBubble* AIManagerClass::VirtualiseDevirtualisePopulationOfAIVehicles__14AIManagerClass.0::sDevirtBubble::sDevirtBubble() {}

void AIManagerClass::VirtualiseDevirtualisePopulationOfAIVehicles() {
	sDevirtBubble devirtBubblesArray[64];
	uint8 numBubbles;
	uint8 firstNonPlayerBubbleIndex;
	uint8 cameraBubbleIndex;
	GameCamera *pCameraInstance;
	uint32 numCopChasers;
	uint32 numGoonChasers;
	uint32 numMissionChasers;
	uint8 iFirstTrianBubbleIndex;
	uint8 iLastTrianBubbleIndex;
	bool bIsTrain;
	DevirtObject devirt_object;
	DevirtObjContext devirt_object_context;
	bool deletionMade;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > postDeletionIterator;
	MAm4 m4CameraMatrix;
	MAreal dummy;
	MAreal dummy;
	CAutoPtr<AIChasePursuerClass,int> copPursuer;
	CAutoPtr<AIChasePursuerClass,int> goonPursuer;
	CAutoPtr<AIChasePursuerClass,int> missionPursuer;
	fixed_list_const_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > trainPtrListIterator;
	CLifeActor_Train *pTrain;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> piVehicle;
	MAv4 velocity;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	bool isCloseEnoughToAnyPlayerToDevirt;
	bool isInsideAnyDevirtBubble;
	bool isOutsideAllVirtBubble;
	MAreal nearestBubbleDistanceSquared;
	MAv4 v4CivVehiclePosition;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	uint8 bubbleIndex;
	MAreal bubbleCenterToCivVehiclePositionDistanceSquared;
	MAv4 &rhs;
	fixed_list_node_pointers *ptrs;
	tVehicleModelUID currentVehicleType;
	fixed_list_node_pointers *ptrs;
	uint currentVehicleTint;
	fixed_list_node_pointers *ptrs;
	MAv4 &rhs;
	MAreal result;
	tVehicleModelUID newType;
	uint newTint;
	CAutoPtr<const IVehicleSpecification,int> piNewVehicleSpec;
	MAreal restHeightDifference;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	int32 inTint;
	fixed_list_node_pointers *ptrs;
	AIVehicleAutoPtrClass pVehicle;
	MAreal result;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dotTest;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	MAreal inNearestLODSpikeDistanceSquared;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	bool bDoVirtualise;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
}

void AIManagerClass::AIManagerAIVehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr, Enum vehicleType) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > foundCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > characterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	AIVehicleClass *p;
	CAutoPtr<ICharacter,int> piCharacter;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<CCharacter,int> pCChar;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AIManagerClass::AIManagerAIVehicleDeleteAll(tVehicleModelUID vehicleTypeID) {
	unsigned int vehicleTypeIndex;
	bool deletionMade;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
	AIVehicleAutoPtrClass pAIVehicle;
	CAutoPtr<IVehicle,int> pVehicle;
	bool match;
}

void AIManagerClass::AIManagerAIVehicleDeleteAll(tVehicleModelUID vehicleTypeID, Enum vehicleType) {
	bool deletionMade;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
	AIVehicleAutoPtrClass pAIVehicle;
	CAutoPtr<IVehicle,int> pVehicle;
	bool match;
}

bool AIManagerClass::AIManagerAIVehicleHotSwapAll(tVehicleModelUID vehicleTypeID, Enum vehicleType) {
	tVehicleModelUID newType;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
	AIVehicleAutoPtrClass pAIVehicle;
	bool match;
	uint newTint;
	MAreal restHeightDifference;
	int32 inTint;
}

bool AIManagerClass::AIManagerDeleteLeastSignificantVehicle(bool considerRealsOnly) {
	Enum leastSignificantVehicleVehicleType;
	AIVehicleAutoPtrClass leastSignificantVehicleAIVehicleAutoPtr;
	CAutoPtr<SpoolCentre,int> primarySpoolCentreAutoPtr;
	MAv2 spoolCentrePositionMAv2;
	float greatestSpoolCentrePositionToAIVehiclePositionLengthSquared;
	uint128_t t1;
	uint128_t t2;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
}

AICivilianCarAutoPtrClass AIManagerClass::AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Class &roadNormalLane, AIExtremityEnum AILaneExitAIExtremity, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn) {
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr;
	AIVector3FloatClass position;
	MAm4 vehicleMatrix;
	AIVector3FloatClass tangentDirectionUnit;
	AIVector3FloatClass normalDirectionUnit;
	AIVector3FloatClass binormalDirectionUnit;
	AIVector3FloatClass velocity;
	AIVehicleClass &val;
	AIVehicleClass &val;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	AIVehicleClass &from;
	void *place;
	AIVehicleClass &val;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	AIVehicleClass &from;
	void *place;
	AIVehicleClass &val;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
}

AICivilianCarAutoPtrClass AIManagerClass::AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Class &civilianJourney, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr;
	AIVector3FloatClass position;
	MAm4 vehicleMatrix;
	AIVector3FloatClass tangentDirectionUnit;
	AIVector3FloatClass normalDirectionUnit;
	AIVector3FloatClass binormalDirectionUnit;
	AIVector3FloatClass velocity;
	AIVehicleClass &val;
	AIVehicleClass &val;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	AIVehicleClass &from;
	void *place;
	AIVehicleClass &val;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	AIVehicleClass &from;
	void *place;
	AIVehicleClass &val;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
}

void AIManagerClass::AIManagerAICivilianCarManagerRemoveVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {
	bool found;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > externalAIVehicleAutoPtrListIterator;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AIManagerClass::AIManagerResetMaximumNumberForAllAIVehiclesToDefaults() {
	AIManagerClass *this;
	AIManagerClass *this;
	AIManagerClass *this;
	AIManagerClass *this;
	AIManagerClass *this;
	AIManagerClass *this;
	AIManagerClass *this;
	AIManagerClass *this;
	AIManagerClass *this;
}

AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(unsigned int index) {
	unsigned int subIndex;
	unsigned int vehicleTypeIndex;
	Enum vehicleType;
	Enum vehicleType;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(Enum vehicleType, CAutoPtr<IVehicle,int> vehicleAutoPtr) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
}

unsigned int AIManagerClass::AIManagerNumberOfAIVehicles(tVehicleModelUID vehicleTypeID) {
	uint32 numVehicle;
	unsigned int vehicleTypeIndex;
	AIManagerClass *this;
	Enum vehicleType;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int AIVehicleIndex;
	CAutoPtr<IVehicle,int> pVehicle;
	bool match;
	AIManagerClass *this;
	Enum vehicleType;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

tVehicleModelUID AIManagerClass::AIManagerLeastSignificantVehicleType() {
	MAv4 mav4CameraPosition;
	MAv4 mav4CameraFacingVector;
	GameCamera *pCameraInstance;
	tVehicleModelUID vehicleModelUIDArray[16];
	unsigned int numberOfLoadedVehicles;
	fixed_map<tVehicleModelUID,float,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> loadedPreferredVehiclesWithSignificanceScore;
	fixed_map<tVehicleModelUID,bool,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> loadedPreferredVehiclesWithHotSwappable;
	MAreal smallestSignificanceScore;
	tVehicleModelUID leastSignificantCiv;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	MAm4 m4CameraMatrix;
	MAreal dummy;
	uint vehicleModelUIDArrayIndex;
	tVehicleModelUID newType;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> pVehicle;
	tVehicleModelUID currentVehiclesUID;
	fixed_list_node_pointers *ptrs;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	MAreal inFrontOfCameraScoringDistance;
	MAreal significanceScore;
	MAreal cameraPositionToCivVehiclePositionDistanceSquared;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void AIManagerClass::AIManagerCharacterDelete(AIManagerCharacterClass &AIManagerCharacter) {
	bool foundAIVehicle;
	AIVehicleAutoPtrClass removeAIVehicleAutoPtr;
	unsigned int vehicleTypeIndex;
	AIManagerClass *this;
	Enum vehicleType;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int AIVehicleIndex;
	AIManagerClass *this;
	Enum vehicleType;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<CCharacter,int> pCChar;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AIManagerClass::AIManagerCharacterDelete(ICharacter *&characterAutoPtr) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > removeAIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	ICharacter *p;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
}

bool AIManagerClass::AIManagerDeleteLeastSignificantCharacter() {
	AIManagerCharacterAutoPtrClass leastSignificantCharacterAIManagerCharacterAutoPtr;
	CAutoPtr<SpoolCentre,int> primarySpoolCentreAutoPtr;
	MAv2 spoolCentrePositionMAv2;
	float greatestSpoolCentrePositionToAIManagerCharacterPositionLengthSquared;
	uint128_t t1;
	uint128_t t2;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	MAreal result;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
}

void AIManagerClass::AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(bool includingBorrowed, bool includingHasEverBorrowed) {
	unsigned int vehicleTypeIndex;
	unsigned int numberBorrowed;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	bool doDelete;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	int32 count;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	AIManagerClass *this;
	AIVehicleAutoPtrClass &AIVehicleAutoPtr;
	unsigned int vehicleTypeIndex;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
}

AIManagerCharacterClass AIManagerClass::AIManagerCharacter(unsigned int index) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	AIManagerCharacterClass *this;
	ResidentAreaDependantInterface *this;
	IInterface *this;
}

void AIManagerClass::clearClimbingCharacter() {
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > externalAIVehicleListIterator;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,8,ri::fuz_container_failure_policy> *this;
}

void AIManagerClass::characterSetGroundInfo(PHobject *physicsObjectPtr, CAutoPtr<ICharacter,int> characterAutoPtr) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
}

void AIManagerClass::setWeaponDischarged(MAv4ref position, MAv4ref direction) {
	uint128_t t1;
	uint128_t t2;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	MAreal result;
	MAv4 weaponDischargedPositionToAIVehiclePositionDirectionUnit;
	MAreal result;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
}

unsigned int AIManagerClass::AIManagerAIVehiclesInCylinder(Enum vehicleType, AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize) {
	AIVector2FloatClass XZPosition;
	unsigned int numberOfAIVehiclesInCylinder;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	MAv4 AIVehiclePosition;
	AIVector3FloatClass *this;
	MAreal result;
	AIVector3FloatClass *this;
	MAreal result;
	MAreal result;
	fixed_list_node_pointers *ptrs;
}

unsigned int AIManagerClass::acquirableVehicleManagerNumberOfVehicles() {
	unsigned int returnValue;
	unsigned int vehicleTypeIndex;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
}

CAutoPtr<IVehicle,int> AIManagerClass::acquirableVehicleManagerVehicle(unsigned int index) {
	unsigned int count;
	unsigned int vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
}

void AIManagerClass::acquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr) {
	Enum vehicleType;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	AIManagerClass *this;
	Enum &vehicleType;
	unsigned int vehicleTypeIndex;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	SVehicleManipulationPacket vehicleManipulationPacket;
	MAv4 AIVehiclePosition;
	MAreal result;
	MAreal result;
	MAv2 result;
	CAutoPtr<IVehicle,int> *this;
	AIManagerClass *this;
	AIVehicleAutoPtrClass &AIVehicleAutoPtr;
	unsigned int vehicleTypeIndex;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
}

void AIManagerClass::residentAreaDependantEventLeftResidentArea(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr) {
	unsigned int vehicleTypeIndex;
	AIManagerClass *this;
	Enum vehicleType;
	unsigned int AIVehicleIndex;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	AIManagerClass *this;
	Enum vehicleType;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	bool bDoDelete;
	AIManagerClass *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int AIManagerCharacterIndex;
	AIManagerClass *this;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	bool deleteCharacter;
	unsigned int vehicleTypeIndex;
	AIManagerClass *this;
	Enum vehicleType;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int AIVehicleIndex;
	AIManagerClass *this;
	Enum vehicleType;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

bool AIManagerClass::AIManagerNetworkScale(unsigned int numPlayers, void *playerinfo) {
	unsigned int vehicleTypeIndex;
	unsigned int playerstosavefor;
	unsigned int roamingcars;
	unsigned int parkedcars;
	unsigned int numberOfTypeAIVehicles;
	unsigned int maximumNumberOfTypeAIVehicles;
	AIManagerClass *this;
	Enum vehicleType;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AIVehicleAutoPtrClass leastSignificantVehicleAIVehicleAutoPtr;
	CAutoPtr<SpoolCentre,int> primarySpoolCentreAutoPtr;
	MAv2 spoolCentrePositionMAv2;
	float greatestSpoolCentrePositionToAIVehiclePositionLengthSquared;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	uint128_t t1;
	uint128_t t2;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	AIManagerClass *this;
	Enum vehicleType;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

uint32 AIManagerClass::GetNearbyActiveVirtualVehicles(MAv4ref v4Position, CAutoPtr<AIVirtualVehicleClass,int> *virtualVehiclePtrList, uint32 virtualVehiclePtrListSize, MAreal maxRadiusToConsider) {
	MAreal maxRadiusToConsiderSquared;
	theVVPointerAndDistanceSquaredVectorType VVPointerAndDistanceSquaredVector;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	MAreal positionToCivVehiclePositionDistanceSquared;
	fixed_list_node_pointers *ptrs;
	VVPointerAndDistanceSquaredStruct VVPointerAndDistanceSquared;
	VVPointerAndDistanceSquaredStruct *insertPositionIterator;
	fixed_list_node_pointers *ptrs;
	MAreal rDistanceSquaredIn;
	size_t index;
	VVPointerAndDistanceSquaredStruct *iter;
	size_t size;
}

void AIManagerClass::DevirtualiseVVAtRiskOfBeingShot(MAv4ref shotFiredFromPosition, MAv4ref shotFiredDirection) {
	MAreal nearestHitVVDistance;
	AIVehicleClass *nearestHitVVPtr;
	uint32 vehicleTypeIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	MAv4 VVPosition;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	MAv3 VVSize;
	MAreal dummy;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal dummy;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list_node_pointers *ptrs;
}

void AIManagerClass::TeleportUpdate() {
	VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorDriving;
	VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorParked;
	unsigned int attractorTypeIndex;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const SAttractorParkedVehicle *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const SAttractorParkedVehicle *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	AICivilianRoadMapClass *this;
	MAreal radiusToUse;
	MAreal radiusToUse;
	size_t size;
	size_t size;
}

bool AIManagerClass::MaximisePedestrianPopulation() {
	bool bSuccess;
	AICivilianRoadMapClass *this;
	MAreal radiusToUse;
	MAreal radiusToUse;
}

bool AIManagerClass::AIManagerCivilianPingInVirtual(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Class &roadNormalLane, AIExtremityEnum AIExtremity, ECharacterType characterType, bool characterGoingToGetOut, float characterTimeToGetOut, int tint, bool snapToTerrain) {
	bool characterGoingToGetOut;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

bool AIManagerClass::AIManagerParkedCivilianPingInVirtual(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Enum vehicleType, int tint, bool snapToTerrain) {
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
}

bool AIManagerClass::AIManagerCivilianPingInReal(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Class &roadNormalLane, AIExtremityEnum AIExtremity, ECharacterType characterType, bool characterGoingToGetOut, float characterTimeToGetOut, int tint, bool snapToTerrain) {
	bool characterGoingToGetOut;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> vehicleAutoPtr;
	AIVector3FloatClass *this;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

bool AIManagerClass::AIManagerParkedCivilianPingInReal(int AIVehicleRandomSeed, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, Enum vehicleType, int tint, bool snapToTerrain) {
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> vehicleAutoPtr;
	AIVector3FloatClass *this;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<AIVehicleClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass &rhs;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
}

void AIManagerClass::VirtualiseAIVehicle(AIVehicleClass *AIVehicleAutoPtr) {
	bool foundAIManagerCharacter;
	AIManagerCharacterClass *removeAIManagerCharacterPtr;
	AICivilianCarAutoPtrClass civilianCarPtr;
	Class *journey;
	MAreal desiredWithinLaneOffset;
	AIManagerClass *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int AIManagerCharacterIndex;
	AIManagerClass *this;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	AIVehicleClass *p;
	CAutoPtr<ICharacter,int> piCharacter;
	CAutoPtr<CCharacter,int> pCChar;
	int32 civilianCarIndex;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
}

bool AIManagerClass::DevirtualiseAIVehicle(AIVehicleClass *AIVehicleAutoPtr) {
	AIVirtualVehicleClass *pVirtualVehicle;
	MAm4 oldTransformationMatrix;
	MAm4 newTransformationMatrix;
	MAm4 lerpedTransformationMatrix;
	CAutoPtr<IVehicle,int> vehicleAutoPtr;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	bool foundAIManagerCharacter;
	AIManagerCharacterAutoPtrClass AIManagerCharacterAutoPtr;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	AIManagerClass *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	unsigned int AIManagerCharacterIndex;
	AIManagerClass *this;
	unsigned int index;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	AIVehicleClass *p;
	CAutoPtr<ICharacter,int> piDriverCharacter;
	AIVirtualVehicleClass *this;
}

unsigned int AI::Manager::deleteAllVehiclesOfType(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr) {
	unsigned int numberOfVehiclesDeleted;
	bool vehicleDeleted;
	unsigned int vehicleIndex;
	AIVehicleAutoPtrClass vehiclePtr;
	unsigned int index;
	AIVehicleAutoPtrClass &AIVehicleAutoPtr;
	AIVehicleAutoPtrClass &AIVehicleAutoPtr;
	unsigned int vehicleTypeIndex;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
}

CAutoPtr<const IVehicleSpecification,int> AI::Manager::leastCommonVehicleSpecificationPtr() {
	static VehicleSpecificationCountVectorClass vehicleSpecificationCountVector;
	size_t size;
	unsigned int vehicleIndex;
	AIVehicleAutoPtrClass vehiclePtr;
	CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationPtr;
	VehicleSpecificationCountClass *vehicleSpecificationCountVectorIterator;
	bool found;
	unsigned int index;
	size_t index;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass *this;
	unsigned int count;
	VehicleSpecificationCountClass *__first;
	int __n;
	int __k;
	size_t size;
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

Physical* fragment::Physical::Physical(Physical &_ctor_arg) {
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>(SCreatePhysical1 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical2>(SCreatePhysical2 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>(SCreatePhysical3 &create_parameters, TPhysical &container, Physical **fragment) {
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::Physical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
}

NonPhysical* fragment::NonPhysical::NonPhysical(NonPhysical &_ctor_arg) {
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>(SCreateNonPhysical &create_parameters, TNonPhysical &container, NonPhysical **fragment) {
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<fragment::NonPhysical,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::StaticNonPhysical, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(StaticNonPhysical &val) {
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	StaticNonPhysical &from;
	void *place;
	StaticNonPhysical &val;
	StaticNonPhysical &_ctor_arg;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node<fragment::StaticNonPhysical,fuz::fixed_list_node_pointers> *to;
	StaticNonPhysical &from;
	void *place;
	StaticNonPhysical &val;
	StaticNonPhysical &_ctor_arg;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> &rhs;
	fixed_vector<ParticleEffectData::EffectRef,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>(SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, StaticNonPhysical **fragment) {
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<fragment::VehiclePanel, 20, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(VehiclePanel &val) {
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
	fixed_node<fragment::VehiclePanel,fuz::fixed_list_node_pointers> *to;
	VehiclePanel &from;
	void *place;
	VehiclePanel &val;
	VehiclePanel &_ctor_arg;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>(SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, VehiclePanel **fragment) {
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front(Grenade &val) {
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &val;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	Grenade &from;
	fixed_node<fragment::Grenade,fuz::fixed_list_node_pointers> *to;
	void *place;
	Grenade &val;
	Grenade &_ctor_arg;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>(SCreateGrenade &create_parameters, TGrenade &container, Grenade **fragment) {
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front(Flash &val) {
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &val;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	Flash &from;
	fixed_node<fragment::Flash,fuz::fixed_list_node_pointers> *to;
	void *place;
	Flash &val;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>(SCreateFlash &create_parameters, TFlash &container, Flash **fragment) {
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front(Rocket &val) {
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &val;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	Rocket &from;
	fixed_node<fragment::Rocket,fuz::fixed_list_node_pointers> *to;
	void *place;
	Rocket &val;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

bool bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>(SCreateRocket &create_parameters, TRocket &container, Rocket **fragment) {
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >(Physical *frag, TPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Physical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Physical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >(NonPhysical *frag, TNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::NonPhysical,60,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::NonPhysical,60,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >(StaticNonPhysical *frag, TStaticNonPhysical &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::StaticNonPhysical,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_node_allocator<fragment::StaticNonPhysical,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >(VehiclePanel *frag, TVehiclePanel &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::VehiclePanel,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::VehiclePanel,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >(Grenade *frag, TGrenade &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Grenade,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Grenade,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >(Flash *frag, TFlash &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Flash,20,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Flash,20,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void void FragmentManager::RemoveFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >(Rocket *frag, TRocket &container) {
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list<fragment::Rocket,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<fragment::Rocket,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

void void __adjust_heap<AI::Manager::VehicleSpecificationCountClass *, int, AI::Manager::VehicleSpecificationCountClass>(VehicleSpecificationCountClass *__first, int __holeIndex, int __len, VehicleSpecificationCountClass __value) {
	int __topIndex;
	int __secondChild;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass *__first;
	int __holeIndex;
	int __topIndex;
	VehicleSpecificationCountClass __value;
	int __parent;
	VehicleSpecificationCountClass *this;
}

void void __partial_sort<AI::Manager::VehicleSpecificationCountClass *, AI::Manager::VehicleSpecificationCountClass>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__middle, VehicleSpecificationCountClass *__last) {
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass *__last;
	ptrdiff_t __parent;
	VehicleSpecificationCountClass *__i;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *__first;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass *__result;
	VehicleSpecificationCountClass __value;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass __value;
	VehicleSpecificationCountClass *__first;
}

void void __introsort_loop<AI::Manager::VehicleSpecificationCountClass *, AI::Manager::VehicleSpecificationCountClass, int>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__last, int __depth_limit) {
	VehicleSpecificationCountClass *__middle;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass &__a;
	VehicleSpecificationCountClass &__b;
	VehicleSpecificationCountClass &__c;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass *__first;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass __pivot;
	VehicleSpecificationCountClass *this;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *__b;
	VehicleSpecificationCountClass *__b;
	VehicleSpecificationCountClass __tmp;
}

void void __insertion_sort<AI::Manager::VehicleSpecificationCountClass *>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__last) {
	VehicleSpecificationCountClass *__i;
	VehicleSpecificationCountClass *__first;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass __val;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass *__first;
	VehicleSpecificationCountClass *__first;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass *__first;
	ptrdiff_t __n;
	VehicleSpecificationCountClass __val;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass *__next;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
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

int32 HamsterRandomClass::asInt32() {}

float AIVector3FloatClass::length() {
	AIVector3FloatClass *this;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass *this;
}

void AIVirtualVehicleClass::ChangeRestHeight(MAreal inRestHeightAdjustment) {
	MAreal dummy;
}

AIVehicleClass* AIVehicleClass::AIVehicleClass(AIVehicleClass &_ctor_arg) {
	ResidentAreaDependantInterface *this;
	ResidentAreaDependantInterface &_ctor_arg;
	IInterface &_ctor_arg;
	IInterface *this;
}

float AIManagerClass::realVehiclePingInRadius() {}

void AIManagerClass::setRealVehiclePingInRadius(float realVehiclePingInRadius) {
	MAreal x;
}

float AIManagerClass::realVehiclePingOutRadius() {}

void AIManagerClass::setRealVehiclePingOutRadius(float realVehiclePingOutRadius) {
	MAreal x;
}

float AIManagerClass::pedestrianPingInRadius() {}

void AIManagerClass::setPedestrianPingInRadius(float pedestrianPingInRadius) {
	MAreal x;
}

float AIManagerClass::pedestrianPingOutRadius() {}

void AIManagerClass::setPedestrianPingOutRadius(float pedestrianPingOutRadius) {
	MAreal x;
}

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AIChasePursuerClass::GetPursuerVelocity() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

AIManagerAutoPtrClass AIManagerNew(int hamsterRandomSeed, Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles, float realVehiclePingInRadius, float realVehiclePingOutRadius, float pedestrianPingInRadius, float pedestrianPingOutRadius) {
	unsigned int maximumNumberOfParkedAttractedLorryAIVehicles;
	unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles;
	creator_function_return_type p;
}

void AIManagerDelete(AIManagerAutoPtrClass &autoPtr) {}

AIManagerAutoPtrClass AIManagerGetSingleton() {}

bool AIManagerDeleteLeastSignificantVehicle(bool considerRealsOnly) {}

AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Class &roadNormalLane, AIExtremityEnum AILaneExitAIExtremity, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn) {}

AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Class &civilianJourney, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {}

AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, int AIVehicleRandomSeed, bool useHorn, bool journeyUpdatesAreRequired, Class &atlas) {}

void AIManagerAICivilianCarManagerRemoveVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {}

void AIManagerSetMaximumNumberOfAIVehicles(Enum vehicleType, unsigned int maximumNumberOfAIVehicles) {}

unsigned int AIManagerMaximumNumberOfAIVehicles(Enum vehicleType) {}

void AIManagerResetMaximumNumberForAllAIVehicleTypes(int maximumNumberOfAIVehiclesPerType, int maximumNumberOfAIVehicleChangePerType) {}

unsigned int AIManagerNumberOfAIVehicles(Enum vehicleType) {}

AIVehicleAutoPtrClass AIManagerAIVehicle(Enum vehicleType, unsigned int index) {}

unsigned int AIManagerNumberOfAIVehicles() {}

AIVehicleAutoPtrClass AIManagerAIVehicle(unsigned int index) {}

void AIManagerCharacterDelete(ICharacter *&characterAutoPtr) {}

bool AIManagerDeleteLeastSignificantCharacter() {}

void AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(bool includingBorrowed, bool includingHasEverBorrowed) {}

float AIManagerRealVehiclePingInRadius() {}

void AIManagerSetRealVehiclePingInRadius(float realVehiclePingInRadius) {
	float realVehiclePingInRadius;
	MAreal x;
}

float AIManagerRealVehiclePingOutRadius() {}

void AIManagerSetRealVehiclePingOutRadius(float realVehiclePingOutRadius) {
	float realVehiclePingOutRadius;
	MAreal x;
}

float AIManagerPedestrianPingInRadius() {}

void AIManagerSetPedestrianPingInRadius(float pedestrianPingInRadius) {
	float pedestrianPingInRadius;
	MAreal x;
}

float AIManagerPedestrianPingOutRadius() {}

void AIManagerSetPedestrianPingOutRadius(float pedestrianPingOutRadius) {
	float pedestrianPingOutRadius;
	MAreal x;
}

void AIManagerClearClimbingCharacter() {}

void AIManagerCharacterSetGroundInfo(PHobject *physicsObjectPtr, CAutoPtr<ICharacter,int> characterAutoPtr) {}

void AIManagerSetWeaponDischarged(MAv4ref position, MAv4ref direction) {}

unsigned int AIManagerAIVehiclesInCylinder(Enum vehicleType, AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize) {
	AIVector3FloatClass &rhs;
}

unsigned int AIManagerAIVehiclesInCylinder(AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize) {
	AIVector3FloatClass &rhs;
}

bool AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	float &returnLaneParameter;
	HamsterRandomClass *hamsterRandomAutoPtr;
}

bool AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	float &returnLaneParameter;
	HamsterRandomClass *hamsterRandomAutoPtr;
}

unsigned int AIManagerAttractorTypeIndexFromAttractorType(EAttractorSubType attractorType) {
	unsigned int AIManagerAttractorTypeIndex;
}

unsigned int AIManagerAcquirableVehicleManagerNumberOfVehicles() {}

CAutoPtr<IVehicle,int> AIManagerAcquirableVehicleManagerVehicle(unsigned int index) {}

CAutoPtr<IVehicle,int> AIManagerAcquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed) {}

float AIManagerAcquirableVehicleManagerMaximumDistance() {}

void AIManagerAcquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {}

void AIManagerAcquirableVehicleManagerReturnVehicle(CAutoPtr<IVehicle,int> &vehicleAutoPtr) {}

bool AIManagerNetworkScale(unsigned int numPlayers, void *playerinfo) {}

void fuz::fixed_list<AIManagerVirtualVehicleDrawOrderClass, 128, ri::fuz_container_failure_policy>::clear() {
	size_t s;
	fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerVirtualVehicleDrawOrderClass,128,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AIManagerVirtualVehicleDrawOrderClass,128,ri::fuz_container_failure_policy> *this;
}

void attractor::ArrayInserter<SAttractorAntiParking>::~ArrayInserter(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

void attractor::ArrayInserter<SAttractorParkedVehicle>::~ArrayInserter(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

static void __tcf_0() {
	size_t size;
}

void AIManagerClass::AIManagerVehicleDelete(CAutoPtr<IVehicle,int> &vehicleAutoPtr) {
	Enum vehicleType;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	CAutoPtr<IVehicle,int> *this;
}

void AIManagerClass::AIManagerAIVehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr) {
	unsigned int vehicleTypeIndex;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
}

bool AIManagerClass::AIManagerAIVehicleHotSwapAll(tVehicleModelUID vehicleTypeID) {
	unsigned int vehicleTypeIndex;
}

AICivilianCarAutoPtrClass AIManagerClass::AIManagerAICivilianCarManagerAddVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, int AIVehicleRandomSeed, bool useHorn, bool journeyUpdatesAreRequired, Class &atlas) {
	MAv4 vehiclePosition;
	AIDirectionEnum atlasClosestRoadNormalLaneDirection;
	float atlasClosestRoadNormalLaneParameter;
	float atlasClosestRoadNormalLaneDistanceSquared;
	MAv4 atlasClosestRoadNormalLanePosition;
	Class *AICivilianRoadMapClosestLanePtr;
	uint128_t t1;
	uint128_t t2;
}

void AIManagerClass::SetVehicleDensity(Enum vehicleType, MAreal vehicleDensity) {}

MAreal AIManagerClass::GetVehicleDensity(Enum vehicleType) {}

void AIManagerClass::SetVehiclePingAllowed(Enum vehicleType, bool pingAllowed) {}

bool AIManagerClass::GetVehiclePingAllowed(Enum vehicleType) {}

void AIManagerClass::AIManagerSetMaximumNumberOfAIVehicles(Enum vehicleType, unsigned int maximumNumberOfAIVehicles) {}

unsigned int AIManagerClass::AIManagerMaximumNumberOfAIVehicles(Enum vehicleType) {}

void AIManagerClass::AIManagerResetMaximumNumberForAllAIVehicleTypes(int maximumNumberOfAIVehiclesPerType, int maximumNumberOfAIVehicleChangePerType) {
	unsigned int vehicleTypeIndex;
	Enum vehicleType;
	unsigned int maximumNumberOfAIVehicles;
}

unsigned int AIManagerClass::AIManagerNumberOfAIVehicles(Enum vehicleType) {
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(Enum vehicleType, unsigned int index) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIVehicleListIterator;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIVehicleClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIVehicleClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

unsigned int AIManagerClass::AIManagerNumberOfAIVehicles() {
	unsigned int returnValue;
	unsigned int vehicleTypeIndex;
	Enum vehicleType;
}

AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr, Enum &vehicleType) {
	unsigned int vehicleTypeIndex;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
}

unsigned int AIManagerClass::AIManagerAICivilianCarManagerNumberOfAICivilianCars() {}

AICivilianCarAutoPtrClass AIManagerClass::AIManagerAICivilianCarManagerAICivilianCar(unsigned int index) {}

AICivilianCarAutoPtrClass AIManagerClass::GetCivilianCarPointer(AIVehicleAutoPtrClass AIVehicleAutoPtr) {
	AICivilianCarAutoPtrClass civilianCarPtr;
	int32 civilianCarIndex;
	AICivilianCarClass *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, float, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<tVehicleModelUID,float,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,float,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &__y;
	tVehicleModelUID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

MAreal& fuz::fixed_map<tVehicleModelUID, float, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	tVehicleModelUID &__a;
	fixed_list<pair<const tVehicleModelUID,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,float>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const tVehicleModelUID,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,float>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const tVehicleModelUID,float>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

bool& fuz::fixed_map<tVehicleModelUID, bool, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[](tVehicleModelUID &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	tVehicleModelUID &__a;
	fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,bool>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const tVehicleModelUID,bool>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const tVehicleModelUID,bool>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void fuz::fixed_list<AIManagerCharacterClass, 32, ri::fuz_container_failure_policy>::remove(AIManagerCharacterClass &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	AIManagerCharacterClass &rhs;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

unsigned int AIManagerClass::numberOfAIManagerCharacters() {
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

AIManagerCharacterClass* AIManagerClass::AIManagerCharacterPtr(unsigned int index) {
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AIManagerCharacterListIterator;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AIManagerCharacterClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

unsigned int AIManagerClass::AIManagerAIVehiclesInCylinder(AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize) {
	unsigned int numberOfAIVehiclesInCylinder;
	unsigned int vehicleTypeIndex;
	AIVector3FloatClass &rhs;
}

bool AIManagerClass::AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	AIDirectionEnum &returnLaneDirection;
	float &returnLaneParameter;
	HamsterRandomClass *hamsterRandomAutoPtr;
}

bool AIManagerClass::AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, Class *&returnRoadPtr, Class *&returnRoadLanePtr, Class *&returnRoadNormalLanePtr, Class *&returnRoadPavementLanePtr, Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, HamsterRandomClass *hamsterRandomAutoPtr) {
	AIDirectionEnum &returnLaneDirection;
	float &returnLaneParameter;
	HamsterRandomClass *hamsterRandomAutoPtr;
}

float AIManagerClass::acquirableVehicleManagerMaximumHeight() {}

float AIManagerClass::acquirableVehicleManagerMaximumDistance() {}

CAutoPtr<IVehicle,int> AIManagerClass::acquirableVehicleManagerClosestVehicle(CAutoPtr<const ICharacter,int> piCharacter, float maximumDistance, float maximumSpeed) {}

void AIManagerClass::acquirableVehicleManagerBorrowVehicle(CAutoPtr<IVehicle,int> vehicleAutoPtr) {
	Enum vehicleType;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	AIManagerClass *this;
	Enum &vehicleType;
	unsigned int vehicleTypeIndex;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
}

void AIManagerClass::residentAreaDependantEventEnteredResidentArea() {}

void AIManagerClass::residentAreaChangedEvent() {}

void AIManagerClass::ProcessCommand() {}

VVPointerAndDistanceSquaredStruct* fuz::fixed_vector<VVPointerAndDistanceSquaredStruct, 33, ri::fuz_container_failure_policy>::insert(VVPointerAndDistanceSquaredStruct *at, VVPointerAndDistanceSquaredStruct &val) {
	fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> *this;
	VVPointerAndDistanceSquaredStruct &val;
	fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> *this;
	VVPointerAndDistanceSquaredStruct &from;
	VVPointerAndDistanceSquaredStruct *at_ptr;
	size_t num_to_move;
	fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<VVPointerAndDistanceSquaredStruct,33,ri::fuz_container_failure_policy> *this;
	VVPointerAndDistanceSquaredStruct *from;
	size_t size;
	VVPointerAndDistanceSquaredStruct *from;
	VVPointerAndDistanceSquaredStruct *to_iterator;
	VVPointerAndDistanceSquaredStruct *from_iterator;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<AIManagerCharacterClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AIManagerCharacterClass &val) {
	fixed_node<AIManagerCharacterClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AIManagerCharacterClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AIManagerCharacterClass,fuz::fixed_list_node_pointers> *to;
	AIManagerCharacterClass &from;
	void *place;
	AIManagerCharacterClass &val;
	AIManagerCharacterClass &_ctor_arg;
	ResidentAreaDependantInterface &_ctor_arg;
	IInterface &_ctor_arg;
	fixed_node<AIManagerCharacterClass,fuz::fixed_list_node_pointers> *to;
	AIManagerCharacterClass &from;
	void *place;
	AIManagerCharacterClass &val;
	AIManagerCharacterClass &_ctor_arg;
	ResidentAreaDependantInterface &_ctor_arg;
	IInterface &_ctor_arg;
}

void AI::Manager::vehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr) {
	AIVehicleAutoPtrClass &AIVehicleAutoPtr;
	unsigned int vehicleTypeIndex;
	unsigned int numberOfAIVehicles;
	unsigned int AIVehicleIndex;
}

void AI::Manager::vehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr, Enum vehicleType) {}

void AI::Manager::characterDelete(AIManagerCharacterClass &AIManagerCharacter) {}

void AI::Manager::characterDelete(ICharacter *&characterAutoPtr) {}

unsigned int AI::Manager::deleteAllVehiclesOfType(tVehicleModelUID vehicleModelUID) {}

static void __tcf_1() {
	size_t size;
}

AIVirtualVehicleClass* AIVirtualVehicleClass * boost::get_pointer<AIVirtualVehicleClass>(AIVirtualVehicleClass *p) {}

AIVehicleClass* AIVehicleClass * boost::get_pointer<AIVehicleClass>(AIVehicleClass *p) {}

AIManagerCharacterClass* AIManagerCharacterClass * boost::get_pointer<AIManagerCharacterClass>(AIManagerCharacterClass *p) {}

VVPointerAndDistanceSquaredStruct* VVPointerAndDistanceSquaredStruct * __upper_bound<VVPointerAndDistanceSquaredStruct *, VVPointerAndDistanceSquaredStruct, int>(VVPointerAndDistanceSquaredStruct *__first, VVPointerAndDistanceSquaredStruct *__last, VVPointerAndDistanceSquaredStruct &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	VVPointerAndDistanceSquaredStruct *this;
}

void void __final_insertion_sort<AI::Manager::VehicleSpecificationCountClass *>(VehicleSpecificationCountClass *__first, VehicleSpecificationCountClass *__last) {
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass *__i;
	VehicleSpecificationCountClass *__last;
	VehicleSpecificationCountClass __val;
	VehicleSpecificationCountClass *__next;
	VehicleSpecificationCountClass &vehicleSpecificationCount;
}

void attractor::ArrayInserter<SAttractorParkedVehicle>::AddResult(Base &attractor) {
	Base &rhs;
}

void attractor::ArrayInserter<SAttractorAntiParking>::AddResult(Base &attractor) {
	Base &rhs;
}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

creator_function_return_type hamster::CHamsterObjectCreator<AIManagerClass, AIManagerClass>::Create() {}

AIVirtualVehicleClass* AIVirtualVehicleClass::AIVirtualVehicleClass(AIVirtualVehicleClass &_ctor_arg) {
	IMovingObject *this;
	IMovingObject &_ctor_arg;
	IGetMatrix &_ctor_arg;
	IGetMatrix *this;
	IGetPosition *this;
	IGetPosition &_ctor_arg;
	IInterface &_ctor_arg;
	IInterface *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<tVehicleModelUID, bool, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range(tVehicleModelUID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<tVehicleModelUID,bool,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<tVehicleModelUID,bool,16,less<tVehicleModelUID>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const tVehicleModelUID,bool>,16,ri::fuz_container_failure_policy> *this;
	tVehicleModelUID &__y;
	tVehicleModelUID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const tVehicleModelUID,bool>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void void hamster::DeleteSingletonObjectVar<AIManagerClass>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	AIManagerClass *p;
	AIManagerClass *pPointer;
	ECageType eCage;
	AIManagerClass *ptr;
	ECageType eCage;
}

MAv4 IGetPosition::GetPosition() {}

MAreal IMovingObject::GetTopSpeed() {}

void AIVirtualVehicleClass::~AIVirtualVehicleClass(int __in_chrg) {
	AIVirtualVehicleClass *pToCopy;
	AIVirtualVehicleClass *from;
	AIVirtualVehicleClass *p;
	AIVirtualVehicleClass *from;
	IMovingObject *this;
	int __in_chrg;
	int __in_chrg;
	IGetMatrix *this;
	IGetPosition *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

MAv4 AIVirtualVehicleClass::GetPosition() {}

MAreal AIVirtualVehicleClass::GetHeading() {}

MAv4 AIVirtualVehicleClass::GetVelocity() {}

MAreal AIVirtualVehicleClass::GetSpeed() {
	MAreal result;
}

MAv4 AIVirtualVehicleClass::GetHeadingVector() {}

MAm4 AIVirtualVehicleClass::GetMatrix() {}

float AIVirtualVehicleClass::movingObjectWidth() {}

float AIVirtualVehicleClass::movingObjectLength() {}

float AIVirtualVehicleClass::movingObjectHeight() {}

MAreal AIVirtualVehicleClass::GetBoundingRadius() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Manager_AIManager.cppenbaaa() {}
