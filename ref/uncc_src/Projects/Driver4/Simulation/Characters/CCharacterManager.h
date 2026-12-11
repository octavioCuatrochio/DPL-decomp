// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERMANAGER_H

struct CAutoPtr<ICharacter,int> {
	ICharacter *m_pPointer;
	
	CAutoPtr<ICharacter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICharacter,int>& operator=();
	ICharacter* operator->();
	ICharacter* operator ICharacter *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ICharacter,int>& at();
	CAutoPtr<ICharacter,int>& at();
	CAutoPtr<ICharacter,int>& operator[]();
	CAutoPtr<ICharacter,int>& operator[]();
	CAutoPtr<ICharacter,int>* begin();
	CAutoPtr<ICharacter,int>* begin();
	CAutoPtr<ICharacter,int>* end();
	CAutoPtr<ICharacter,int>* end();
	reverse_iterator<hamster::CAutoPtr<ICharacter,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ICharacter,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ICharacter,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ICharacter,int> *> rend();
	CAutoPtr<ICharacter,int>& front();
	CAutoPtr<ICharacter,int>& front();
	CAutoPtr<ICharacter,int>& back();
	CAutoPtr<ICharacter,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ICharacter,int>* erase();
	CAutoPtr<ICharacter,int>* erase();
	void clear();
	CAutoPtr<ICharacter,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ICharacter,int>* typed_array();
	CAutoPtr<ICharacter,int>* typed_array();
	CAutoPtr<ICharacter,int>* indexed_pointer();
	CAutoPtr<ICharacter,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy> {
private:
	a4 m_array[48];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ICharacter,int>& at();
	CAutoPtr<ICharacter,int>& at();
	CAutoPtr<ICharacter,int>& operator[]();
	CAutoPtr<ICharacter,int>& operator[]();
	CAutoPtr<ICharacter,int>* begin();
	CAutoPtr<ICharacter,int>* begin();
	CAutoPtr<ICharacter,int>* end();
	CAutoPtr<ICharacter,int>* end();
	reverse_iterator<hamster::CAutoPtr<ICharacter,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ICharacter,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ICharacter,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ICharacter,int> *> rend();
	CAutoPtr<ICharacter,int>& front();
	CAutoPtr<ICharacter,int>& front();
	CAutoPtr<ICharacter,int>& back();
	CAutoPtr<ICharacter,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ICharacter,int>* erase();
	CAutoPtr<ICharacter,int>* erase();
	void clear();
	CAutoPtr<ICharacter,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ICharacter,int>* typed_array();
	CAutoPtr<ICharacter,int>* typed_array();
	CAutoPtr<ICharacter,int>* indexed_pointer();
	CAutoPtr<ICharacter,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct IDelete<const ICharacter> : IInterface {
	IDelete<const ICharacter>& operator=();
	IDelete();
	IDelete();
	/* vtable[1] */ virtual IDelete(IDelete<const ICharacter>*, int, void);
private:
	/* vtable[2] */ virtual void DeleteObject();
};

enum ECreationReason {
	eCreationReason_Walker = 0,
	eCreationReason_Coppa = 1,
	eCreationReason_CivDriver = 2,
	eCreationReason_End = 3
};

struct pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> > {
	EVehicleDoor first;
	CAutoPtr<ICharacter,int> second;
};

struct fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[16];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& get_node_value(/* parameters unknown */);
	static pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& front();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& front();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& back();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct less<const EVehicleDoor> : binary_function<const EVehicleDoor,const EVehicleDoor,bool> {
	less<const EVehicleDoor>& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> m_list;
	less<const EVehicleDoor> m_compare;
	
public:
	fixed_map(fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	CAutoPtr<ICharacter,int>& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<const EVehicleDoor> key_comp();
	value_compare value_comp();
};

struct SCharEnterExitCharacters {
	fixed_map<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int>,4,less<const EVehicleDoor>,ri::fuz_container_failure_policy> m_enterExitCharacters;
	
	SCharEnterExitCharacters& operator=();
	SCharEnterExitCharacters();
	SCharEnterExitCharacters();
	SCharEnterExitCharacters(SCharEnterExitCharacters*, int, void);
	void Reset();
	EVehicleDoor Find(EVehicleDoor door);
	CAutoPtr<ICharacter,int> Find();
	bool Add(CAutoPtr<ICharacter,int> piCharacter, EVehicleDoor enterExitDoor);
	bool Remove(CAutoPtr<ICharacter,int> piCharacter);
	bool IsEmpty();
	bool IsFull();
	void ExitVehicleImmediate();
};

struct pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> {
	CAutoPtr<IVehicle,int> first;
	SCharEnterExitCharacters second;
};

struct fixed_node<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> value;
};

struct fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[200];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& get_node_value(/* parameters unknown */);
	static pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& front();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& front();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& back();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct less<const hamster::CAutoPtr<IVehicle,int> > : binary_function<const hamster::CAutoPtr<IVehicle,int>,const hamster::CAutoPtr<IVehicle,int>,bool> {
	less<const hamster::CAutoPtr<IVehicle,int> >& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,ri::fuz_container_failure_policy> m_list;
	less<const hamster::CAutoPtr<IVehicle,int> > m_compare;
	
public:
	fixed_map(fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	SCharEnterExitCharacters& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<const hamster::CAutoPtr<IVehicle,int> > key_comp();
	value_compare value_comp();
};

struct CCharEnterExitManager {
private:
	static uint32 s_nEnterExitVehicles;
	static uint32 s_nEnterExitCharactersPerVehicle;
	fixed_map<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters,8,less<const hamster::CAutoPtr<IVehicle,int> >,ri::fuz_container_failure_policy> m_enterExitVehicles;
	
public:
	CCharEnterExitManager& operator=();
	CCharEnterExitManager();
	CCharEnterExitManager();
	CCharEnterExitManager(CCharEnterExitManager*, int, void);
	void Reset();
	EVehicleDoor Find(SCharEnterExitCharacters *&enterExitCharacters, CAutoPtr<IVehicle,int> piVehicle);
	CAutoPtr<ICharacter,int> Find();
	bool Add(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter, EVehicleDoor enterExitDoor);
	bool Remove(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter);
	bool IsEmpty();
	bool IsFull();
	bool IsEnterExitVehicle(CAutoPtr<IVehicle,int> piVehicle);
	void ExitVehicleImmediate(CAutoPtr<IVehicle,int> piVehicle);
	uint32 GetMaxEnterExitVehicles();
	uint32 GetMaxEnterExitCharactersPerVehicle();
private:
	bool Find();
	bool Find();
	bool Remove();
};

struct fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SCreatedCharacters& front();
	SCreatedCharacters& front();
	SCreatedCharacters& back();
	SCreatedCharacters& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CCharacterManager : IDelete<const ICharacter> {
	static uint32 MAX_CHARACTERS_ALLOWED;
	static uint32 MAX_ACTIVE_CHARACTERS_ALLOWED;
	static uint32 MAX_PEDESTRIANS;
	static uint32 MAX_ENTEREXIT_VEHICLES_ALLOWED;
	static uint32 MAX_ENTEREXIT_CHARACTERS_PERVEHICLE_ALLOWED;
private:
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy> m_characterContainers[6];
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,48,ri::fuz_container_failure_policy> m_freeCharacters;
	fixed_list<CCharacterManager::SCreatedCharacters,48,ri::fuz_container_failure_policy> m_createdCharacters;
	HamsterRandomClass m_piRandomNumberGenerator;
	unsigned int m_numCreated[3];
	static unsigned int m_maxCharacterType[3];
	CCharEnterExitManager m_enterExitVehicleManager;
	uint32 m_checkOptionsCounter;
	bool m_tannerOnlyOverrideOn;
	uint8 m_PingStepCounter;
	
public:
	CCharacterManager& operator=();
	CCharacterManager();
	CCharacterManager();
	/* vtable[1] */ virtual CCharacterManager(CCharacterManager*, int, void);
	uint32 GetMaxCharacterType(ECreationReason reason);
	uint32 GetNumberCreated(ECreationReason reason);
	uint32 GetMaxEnterExitVehicles();
	uint32 GetMaxEnterExitCharactersPerVehicle();
	bool IsEnterExitVehicle(CAutoPtr<IVehicle,int> piVehicle);
	EVehicleDoor FindEnterExitCharacterInVehicle(CAutoPtr<IVehicle,int> piVehicle, EVehicleDoor door);
	CAutoPtr<ICharacter,int> FindEnterExitCharacterInVehicle();
	bool AddEnterExitCharacterToVehicle(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter, EVehicleDoor enterExitDoor);
	bool RemoveEnterExitCharacterFromVehicle(CAutoPtr<IVehicle,int> piVehicle, CAutoPtr<ICharacter,int> piCharacter);
	void Initialise();
	void Step();
	void Draw(CAutoPtr<IViewport_Draw,int> piDraw);
	MAreal GetCharacterStepFraction(bool bStep, bool bBound);
	fixed_vector<hamster::CAutoPtr<ICharacter,int>,32,ri::fuz_container_failure_policy>& GetCharacters(ECharacterRoles eRole);
	CAutoPtr<ICharacter,int> CreateRemoteCharacter(ECharacterType eType, MAv4 &v4Position, MAreal fHeading, EnumAnimCondition eAnimCondition, ECharacterRoles eRole);
	CAutoPtr<ICharacter,int> CreateCharacter(ECharacterType eType, CAutoPtr<IVehicle,int> piVehicle, MAv4 &v4Offset, ECharacterRoles eRole, EVehicleDoor eDoor, eAnimCondition eCondition, eAnimState eState, CAutoPtr<IWeapon,int> weapon, eWeaponAnimType eHanded, float health);
	CAutoPtr<ICharacter,int> CreateCharacter();
	CAutoPtr<ICharacter,int> CreatePingedCharacter(MAv4ref position, MAreal heading, ECharacterRoles role, ECreationReason reason, ECharacterType eCharacterType);
	uint32 TotalPingedCharacters();
	eCharAnimType GetCharacterAnimationType(ECharacterType eType);
	eCharAnimType GetSkinGenericAnimationType(ECharacterType eType);
	uint16 GetCharacterIdleFlags(ECharacterType eType);
	ECharacterType GetCharacterTypeFromCategory(uint32 uiSelectionSeed, uint32 uiIncludeCategories, uint32 uiExcludeCategories, bool bAllowNullReturn, bool bIgnoreProbabilities);
	void SetExtrasProbability();
	/* vtable[2] */ virtual void DeleteObject(CAutoPtr<const ICharacter,int> &piCharacter);
	float GetRandomFloat01();
private:
	bool CreateUninitialisedCharacter(ECharacterType eType, ECharacterRoles eRole, CAutoPtr<ICharacter,int> &pC);
	CAutoPtr<ICharacter,int> GetFreeCharacter();
	void ClearUpDeadCharacters();
	void FreeCharacter(CAutoPtr<const ICharacter,int> &piCharacter);
	bool InNeighborhood(CAutoPtr<ICharacter,int> &us, CAutoPtr<ICharacter,int> &other, MAreal minDistance, MAreal maxDistance, MAreal cosMaxAngle);
	void GetPossiblePingInPoints();
	void AddCharacterToTrack(CAutoPtr<ICharacter,int> piCharacter, ECreationReason reason);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SCreatedCharacters& operator*();
	SCreatedCharacters* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters, 48, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SCreatedCharacters& operator*();
	SCreatedCharacters* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CCharacterManager::SCreatedCharacters,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& operator*();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>& operator*();
	pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& operator*();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<EVehicleDoor, hamster::CAutoPtr<ICharacter, int> >, 4, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >& operator*();
	pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern unsigned int CCharacterManager::m_maxCharacterType[3];
extern uint32 CCharacterManager::CCharEnterExitManager::s_nEnterExitVehicles;
extern uint32 CCharacterManager::CCharEnterExitManager::s_nEnterExitCharactersPerVehicle;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CCharacterManager virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CCharacterManager,ESingletonType_CharacterManager,ECageType_End> singleton_CharacterManager;
extern uint32 g_numWalkers;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CCharacterManager::~CCharacterManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
CAutoPtr<ICharacter,int>* hamster::CAutoPtr<ICharacter, int> * find<hamster::CAutoPtr<ICharacter, int> *, hamster::CAutoPtr<ICharacter, int> >(CAutoPtr<ICharacter,int> *__first, CAutoPtr<ICharacter,int> *__last, CAutoPtr<const ICharacter,int> &__val);
CCharacterManager* hamster::SHamsterNew<CCharacterManager>::New();
void CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::~SCharEnterExitCharacters(int __in_chrg);
SBonedInstanceWrapper* SBonedInstanceWrapper::SBonedInstanceWrapper();
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<IVehicle,int> &key);
SCharEnterExitCharacters& fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<IVehicle,int> &key);
fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy>& fuz::fixed_list<pair<EVehicleDoor, hamster::CAutoPtr<ICharacter, int> >, 4, ri::fuz_container_failure_policy>::operator=(fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> &rhs);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<IVehicle,int> &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::equal_range(EVehicleDoor &key);
CAutoPtr<ICharacter,int>& fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::operator[](EVehicleDoor &key);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::equal_range(EVehicleDoor &key);
FDeleteFactoryObject hamster::FDeleteFactoryObject for_each<hamster::CAutoPtr<ICharacter, int> *, hamster::FDeleteFactoryObject>(CAutoPtr<ICharacter,int> *__first, CAutoPtr<ICharacter,int> *__last, FDeleteFactoryObject __f);
creator_function_return_type hamster::CHamsterObjectCreator<CCharacterManager, CCharacterManager>::Create();
fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy>* fuz::fixed_list<pair<EVehicleDoor, hamster::CAutoPtr<ICharacter, int> >, 4, ri::fuz_container_failure_policy>::fixed_list(fixed_list<pair<const EVehicleDoor,hamster::CAutoPtr<ICharacter,int> >,4,ri::fuz_container_failure_policy> &rhs);
fixed_list_node_pointers* fuz::fixed_node_allocator<pair<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters>, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(pair<const hamster::CAutoPtr<IVehicle,int>,CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters> &val);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterManager.cppFHaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERMANAGER_H
