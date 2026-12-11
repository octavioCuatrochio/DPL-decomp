// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_ATTRACTOR_ATTRACTORDYNAMICMAP_H
#define PROJECTS_DRIVER4_ATTRACTOR_ATTRACTORDYNAMICMAP_H

enum EAttractorType {
	EAttractorType_None = 0,
	EAttractorType_ParkedVehicle = 1,
	EAttractorType_AntiParking = 2,
	EAttractorType_Tree = 3,
	EAttractorType_StreetLight = 4,
	EAttractorType_TrafficLight = 5,
	EAttractorType_Sound = 6,
	EAttractorType_ParticleEffect = 7,
	EAttractorType_VolumeParticleEffect = 8,
	EAttractorType_Collectable = 9,
	EAttractorType_CharacterSnapToLocation = 10,
	EAttractorType_GunEffect = 11,
	EAttractorType_GarageDisplayPosition = 12,
	EAttractorType_SoundVolume = 13,
	EAttractorType_EnvironmentLight = 14,
	EAttractorType_ParkedPed = 15,
	EAttractorType_NumberOf = 16
};

struct Search {
	MAv4 m_where;
	EAttractorType m_type;
	float m_radius;
	bool m_search_static_structures;
	bool m_search_runtime_structures;
};

struct SAttractorCollectable {
	Base m_base;
	
	SAttractorCollectable& operator=();
	SAttractorCollectable();
	SAttractorCollectable();
	MAv4 GetPosition();
	EAttractorType GetType();
	EAttractorSubType GetSubType();
};

typedef void *StorageHandle;

struct IStore : IInterface {
	IStore& operator=();
	IStore();
	IStore();
	/* vtable[1] */ virtual IStore(IStore*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,4> {
	type x[1];
};

typedef buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,4> IterStorage;

// warning: multiple differing types with the same name (size not equal)
struct Element {
	uint32_t m_segment;
	uint32_t m_type;
	uint32_t m_issue;
	float m_position[2];
	StorageHandle m_storage_handle;
	IterStorage m_iter;
};

// warning: multiple differing types with the same name (name not equal)
struct Handle {
private:
	Element *m_element;
	uint32_t m_issue;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<attractor::dynamic_map::Element,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Element& operator*();
	Element* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct Store<SAttractorNone,0> : IStore {
	Store<SAttractorNone,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorNone,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorParkedVehicle,0> : IStore {
	Store<SAttractorParkedVehicle,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorParkedVehicle,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorAntiParking,0> : IStore {
	Store<SAttractorAntiParking,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorAntiParking,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorTree,0> : IStore {
	Store<SAttractorTree,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorTree,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorStreetLight,0> : IStore {
	Store<SAttractorStreetLight,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorStreetLight,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorTrafficLight,0> : IStore {
	Store<SAttractorTrafficLight,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorTrafficLight,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorSound,0> : IStore {
	Store<SAttractorSound,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorSound,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorParticleEffect,0> : IStore {
	Store<SAttractorParticleEffect,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorParticleEffect,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorVolumeParticleEffect,0> : IStore {
	Store<SAttractorVolumeParticleEffect,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorVolumeParticleEffect,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

// warning: multiple differing types with the same name (size not equal)
struct Element {
	SAttractorCollectable m_attractor;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,4> m_iter;
};

struct fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1000];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Element& get_node_value(/* parameters unknown */);
	static Element& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<attractor::Store<SAttractorCollectable,200>::Element,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<attractor::Store<SAttractorCollectable,200>::Element,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Element& front();
	Element& front();
	Element& back();
	Element& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<attractor::Store<SAttractorCollectable,200>::Element,200,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Element& operator*();
	Element* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable, 200>::Element, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct Store<SAttractorCharacterSnapToLocation,0> : IStore {
	Store<SAttractorCharacterSnapToLocation,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorCharacterSnapToLocation,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorGunEffect,0> : IStore {
	Store<SAttractorGunEffect,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorGunEffect,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorGarageDisplayPosition,0> : IStore {
	Store<SAttractorGarageDisplayPosition,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorGarageDisplayPosition,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorSoundVolume,0> : IStore {
	Store<SAttractorSoundVolume,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorSoundVolume,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorEnvironmentLight,0> : IStore {
	Store<SAttractorEnvironmentLight,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorEnvironmentLight,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct Store<SAttractorParkedPed,0> : IStore {
	Store<SAttractorParkedPed,0>& operator=();
	Store();
	Store();
	/* vtable[1] */ virtual Store(Store<SAttractorParkedPed,0>*, int, void);
	/* vtable[2] */ virtual void Clear();
	/* vtable[3] */ virtual StorageHandle Add();
	/* vtable[4] */ virtual Base& Get();
	/* vtable[5] */ virtual void Delete();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	Element& operator*();
	Element* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	Element& operator*();
	Element* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::Store<SAttractorCollectable,200>::Element,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern __vtbl_ptr_type attractor::Store<SAttractorParkedPed, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorEnvironmentLight, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorSoundVolume, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorGarageDisplayPosition, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorGunEffect, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorCharacterSnapToLocation, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorCollectable, 200> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorVolumeParticleEffect, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorParticleEffect, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorSound, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorTrafficLight, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorStreetLight, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorTree, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorAntiParking, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorParkedVehicle, 0> virtual table[7];
extern __vtbl_ptr_type attractor::Store<SAttractorNone, 0> virtual table[7];
extern Handle INVALID_ATTRACTOR_HANDLE;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __lower_bound<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, EAttractorType, int>(fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, EAttractorType &__val);
fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __lower_bound<fuz::fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, unsigned int, int>(fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, unsigned int &__val);
fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __lower_bound<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element, 1000, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, EAttractorType, int>(fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_const_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, EAttractorType &__val);
void attractor::Store<SAttractorCollectable, 200>::Clear();
void fuz::fixed_list<attractor::Store<SAttractorCollectable, 200>::Element, 200, ri::fuz_container_failure_policy>::push_front(Element &val);
uint32_t attractor::GetSize(uint32_t type);
void attractor::Store<SAttractorNone, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorParkedVehicle, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorAntiParking, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorTree, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorStreetLight, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorTrafficLight, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorSound, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorParticleEffect, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorVolumeParticleEffect, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorCollectable, 200>::~Store(int __in_chrg);
void attractor::Store<SAttractorCharacterSnapToLocation, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorGunEffect, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorGarageDisplayPosition, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorSoundVolume, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorEnvironmentLight, 0>::~Store(int __in_chrg);
void attractor::Store<SAttractorParkedPed, 0>::~Store(int __in_chrg);
fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::insert(size_t seg, fixed_list_iterator<fuz::fixed_node_allocator<attractor::dynamic_map::Element,1000,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > at, Element &val);
void attractor::Store<SAttractorParkedPed, 0>::Clear();
StorageHandle attractor::Store<SAttractorParkedPed, 0>::Add();
Base& attractor::Store<SAttractorParkedPed, 0>::Get();
void attractor::Store<SAttractorParkedPed, 0>::Delete();
void attractor::Store<SAttractorEnvironmentLight, 0>::Clear();
StorageHandle attractor::Store<SAttractorEnvironmentLight, 0>::Add();
Base& attractor::Store<SAttractorEnvironmentLight, 0>::Get();
void attractor::Store<SAttractorEnvironmentLight, 0>::Delete();
void attractor::Store<SAttractorSoundVolume, 0>::Clear();
StorageHandle attractor::Store<SAttractorSoundVolume, 0>::Add();
Base& attractor::Store<SAttractorSoundVolume, 0>::Get();
void attractor::Store<SAttractorSoundVolume, 0>::Delete();
void attractor::Store<SAttractorGarageDisplayPosition, 0>::Clear();
StorageHandle attractor::Store<SAttractorGarageDisplayPosition, 0>::Add();
Base& attractor::Store<SAttractorGarageDisplayPosition, 0>::Get();
void attractor::Store<SAttractorGarageDisplayPosition, 0>::Delete();
void attractor::Store<SAttractorGunEffect, 0>::Clear();
StorageHandle attractor::Store<SAttractorGunEffect, 0>::Add();
Base& attractor::Store<SAttractorGunEffect, 0>::Get();
void attractor::Store<SAttractorGunEffect, 0>::Delete();
void attractor::Store<SAttractorCharacterSnapToLocation, 0>::Clear();
StorageHandle attractor::Store<SAttractorCharacterSnapToLocation, 0>::Add();
Base& attractor::Store<SAttractorCharacterSnapToLocation, 0>::Get();
void attractor::Store<SAttractorCharacterSnapToLocation, 0>::Delete();
StorageHandle attractor::Store<SAttractorCollectable, 200>::Add(Base *base);
Base& attractor::Store<SAttractorCollectable, 200>::Get(StorageHandle handle);
void attractor::Store<SAttractorCollectable, 200>::Delete(StorageHandle handle);
void attractor::Store<SAttractorVolumeParticleEffect, 0>::Clear();
StorageHandle attractor::Store<SAttractorVolumeParticleEffect, 0>::Add();
Base& attractor::Store<SAttractorVolumeParticleEffect, 0>::Get();
void attractor::Store<SAttractorVolumeParticleEffect, 0>::Delete();
void attractor::Store<SAttractorParticleEffect, 0>::Clear();
StorageHandle attractor::Store<SAttractorParticleEffect, 0>::Add();
Base& attractor::Store<SAttractorParticleEffect, 0>::Get();
void attractor::Store<SAttractorParticleEffect, 0>::Delete();
void attractor::Store<SAttractorSound, 0>::Clear();
StorageHandle attractor::Store<SAttractorSound, 0>::Add();
Base& attractor::Store<SAttractorSound, 0>::Get();
void attractor::Store<SAttractorSound, 0>::Delete();
void attractor::Store<SAttractorTrafficLight, 0>::Clear();
StorageHandle attractor::Store<SAttractorTrafficLight, 0>::Add();
Base& attractor::Store<SAttractorTrafficLight, 0>::Get();
void attractor::Store<SAttractorTrafficLight, 0>::Delete();
void attractor::Store<SAttractorStreetLight, 0>::Clear();
StorageHandle attractor::Store<SAttractorStreetLight, 0>::Add();
Base& attractor::Store<SAttractorStreetLight, 0>::Get();
void attractor::Store<SAttractorStreetLight, 0>::Delete();
void attractor::Store<SAttractorTree, 0>::Clear();
StorageHandle attractor::Store<SAttractorTree, 0>::Add();
Base& attractor::Store<SAttractorTree, 0>::Get();
void attractor::Store<SAttractorTree, 0>::Delete();
void attractor::Store<SAttractorAntiParking, 0>::Clear();
StorageHandle attractor::Store<SAttractorAntiParking, 0>::Add();
Base& attractor::Store<SAttractorAntiParking, 0>::Get();
void attractor::Store<SAttractorAntiParking, 0>::Delete();
void attractor::Store<SAttractorParkedVehicle, 0>::Clear();
StorageHandle attractor::Store<SAttractorParkedVehicle, 0>::Add();
Base& attractor::Store<SAttractorParkedVehicle, 0>::Get();
void attractor::Store<SAttractorParkedVehicle, 0>::Delete();
void attractor::Store<SAttractorNone, 0>::Clear();
StorageHandle attractor::Store<SAttractorNone, 0>::Add();
Base& attractor::Store<SAttractorNone, 0>::Get();
void attractor::Store<SAttractorNone, 0>::Delete();
void ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::clear();
uint32_t unsigned int attractor::impl::GetSize<void>(uint32_t type);
void _GLOBAL_$I$z__Projects_Driver4_Attractor_AttractorDynamicMap.cppWFaaaa();

#endif // PROJECTS_DRIVER4_ATTRACTOR_ATTRACTORDYNAMICMAP_H
