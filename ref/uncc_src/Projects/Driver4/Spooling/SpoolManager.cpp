// STATUS: NOT STARTED

#include "SpoolManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9940;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager> {
	SHamsterObject_OnHeap<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager>,hamster::SHamsterObject_InCage<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager,ECageType_End> > : SHamsterObject_OnHeap<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager> {
};

struct CHamsterObject<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager>,hamster::SHamsterObject_InCage<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager,ECageType_End> > {
};

struct CSingleton<SpoolManager,ESingletonType_SpoolManager,ECageType_End> : CHamsterObject<SpoolManager,hamster::ESingletonType,ESingletonType_SpoolManager,SpoolManager,ECageType_End> {
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<unsigned short, unsigned short>, 10, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> {
private:
	a4 m_array[352];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SpoolableEntity*& at();
	SpoolableEntity*& at();
	SpoolableEntity*& operator[]();
	SpoolableEntity*& operator[]();
	SpoolableEntity** begin();
	SpoolableEntity** begin();
	SpoolableEntity** end();
	SpoolableEntity** end();
	reverse_iterator<SpoolableEntity **> rbegin();
	reverse_iterator<SpoolableEntity *const *> rbegin();
	reverse_iterator<SpoolableEntity **> rend();
	reverse_iterator<SpoolableEntity *const *> rend();
	SpoolableEntity*& front();
	SpoolableEntity*& front();
	SpoolableEntity*& back();
	SpoolableEntity*& back();
	void push_back();
	void pop_back();
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SpoolableEntity** erase();
	SpoolableEntity** erase();
	void clear();
	SpoolableEntity** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SpoolableEntity** typed_array();
	SpoolableEntity** typed_array();
	SpoolableEntity** indexed_pointer();
	SpoolableEntity** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<SpoolableEntity *,64,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SpoolableEntity *,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SpoolableEntity*& at();
	SpoolableEntity*& at();
	SpoolableEntity*& operator[]();
	SpoolableEntity*& operator[]();
	SpoolableEntity** begin();
	SpoolableEntity** begin();
	SpoolableEntity** end();
	SpoolableEntity** end();
	reverse_iterator<SpoolableEntity **> rbegin();
	reverse_iterator<SpoolableEntity *const *> rbegin();
	reverse_iterator<SpoolableEntity **> rend();
	reverse_iterator<SpoolableEntity *const *> rend();
	SpoolableEntity*& front();
	SpoolableEntity*& front();
	SpoolableEntity*& back();
	SpoolableEntity*& back();
	void push_back();
	void pop_back();
	fixed_vector<SpoolableEntity *,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SpoolableEntity** erase();
	SpoolableEntity** erase();
	void clear();
	SpoolableEntity** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SpoolableEntity** typed_array();
	SpoolableEntity** typed_array();
	SpoolableEntity** indexed_pointer();
	SpoolableEntity** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct mf0<void,SpoolManagerBufferHandler> {
private:
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} f_;
	
public:
	mf0<void,SpoolManagerBufferHandler>& operator=();
	mf0();
	mf0();
	void operator()();
	void operator()();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	bool second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[192];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	static pair<const short unsigned int,short unsigned int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& back();
	pair<const short unsigned int,short unsigned int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> m_list;
	less<short unsigned int> m_compare;
	
public:
	fixed_map(fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	SpooledEntryID& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<short unsigned int> key_comp();
	value_compare value_comp();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<unsigned short, unsigned short>, 64, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	bool second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

bool g_bDebugSpoolSystem;
char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
__wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<SpoolManager,ESingletonType_SpoolManager,ECageType_End> singleton_SpoolManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

SpoolManager* SpoolManager::SpoolManager() {
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
}

void SpoolManager::Initialise(char *city_filename) {
	size_t permanentRegionSize;
	size_t superRegionSize;
	size_t regionSize;
	size_t numInteriors;
	creator_function_return_type p;
	size_t i;
	size_t x;
	size_t y;
	size_t i;
	size_t i;
	size_t i;
	size_t i;
	int IndexDataWidth;
	uint8 *pSRMap;
	size_t x;
	size_t y;
	MAv2 result;
	size_t i;
	size_t i;
	size_t i;
	float *map;
}

void SpoolManager::~SpoolManager(int __in_chrg) {
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
}

SpoolStatus SpoolManager::Step(float step_gap, bool full_step) {
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> combined_schedule;
	size_t combined_schedule_size;
	float preferred_load_available_time;
	float cumulativeLoadTime;
	size_t m_scheduled_preferred_size;
	SpoolManager *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpoolableEntity **__first;
	int __n;
	int __k;
	float currentCumulativeLoadTime;
	size_t i;
	float current_TTL;
	float current_TTN;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	float time_available;
	size_t i;
	size_t index;
	size_t index;
	float adjusted_ttl;
	TTNZone zone;
	float ttn;
	bool readyToLoad;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	float top_ttn;
	float diff;
	size_t num_available_vehicle_slots;
	size_t num_available_character_slots;
	size_t i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t i;
	bool repopulate;
	SpooledPackageType package;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

void SpoolManager::UpdateInteriorStatus() {
	int numInteriors;
	int interiorIndex;
}

void SpoolManager::StartNewSpoolingLoad(SpoolableEntity *e) {
	fixed_vector<SpoolableEntity *,64,ri::fuz_container_failure_policy> pending_removals;
	SpooledEntryID entryID;
	SpooledPackageType package;
	ESpoolPriority priority;
	bool upgrade_to_required;
	size_t pending_removals_size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpoolableEntity **entity;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpooledPackageType otherPackage;
	size_t index;
	SpoolableEntity *&__val;
	SpoolableEntity *&val;
	SpoolableEntity *&from;
	size_t i;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpoolableEntity **from;
	size_t size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> pending_preferred_removals;
	size_t pending_preferred_removals_size;
	SpoolableEntity **preferred_entity;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	SpooledPackageType otherPackage;
	SpoolableEntity *&val;
	SpoolableEntity *&from;
	size_t i;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	SpoolableEntity **from;
	size_t size;
}

SpoolStatus SpoolManager::ShutdownStatus() {
	bool bReadyToRelease;
	size_t i;
	size_t j;
}

void SpoolManager::ScheduleEntity(SpoolableEntity *entity) {
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void SpoolManager::UnScheduleEntity(SpoolableEntity *entity) {
	bool upgraded_preferred;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpoolableEntity **from;
	size_t size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	SpoolableEntity **from;
	size_t size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	SpoolableEntity **from;
	size_t size;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t index;
	SpoolableEntity **from;
	size_t size;
}

SpooledEntryID SpoolManager::SelectRequiredSwap(SpooledPackageType package, SpooledEntryID pendingLoadEntryID, float pendingLoadTTN) {
	size_t m_resident_size;
	bool found_suitable_required;
	size_t suitable_required;
	float suitable_ttn_difference;
	size_t i;
	SpooledEntryID otherEntryID;
	SpooledPackageType otherPackage;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	size_t index;
	size_t index;
	float otherTTN;
	bool other_occurance;
	float difference;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t j;
	SpooledPackageType secondPackage;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	SpooledEntryID otherEntryID;
	size_t index;
	size_t index;
}

void SpoolManager::SetRequiredNonResident(SpooledPackageType package, SpooledEntryID pendingReleaseEntryID) {
	fixed_vector<SpoolableEntity *,64,ri::fuz_container_failure_policy> pending_removals;
	size_t m_resident_size;
	size_t pending_removals_size;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	size_t i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t i;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	SpoolableEntity **from;
	size_t size;
}

int SpoolManager::SuperRegionBufferLock(SpoolAllocationModule mode) {
	int bufferToUse;
	float leastUrgentTTN;
	size_t bufferIndex;
	float ttn;
}

SpoolManagerBufferHandler* SpoolManager::GetFreeBuffer(CityEntityType entity, float minTTN, bool bNeedToDoTheInteriorCheck, float &otherBufferTTN) {
	SpoolManagerBufferHandler *result;
	SpoolManagerBufferHandler *candidate;
	SpoolManagerBufferHandler *bufferStart;
	int bufferCount;
	float leastUrgentTTN;
	bool gotAnInteriorLoadedSoShouldntGrabAnother;
	int i;
	float ttn;
	int i;
	float ttn;
	float ttn;
}

void SpoolManager::ManageInProgressLoad() {
	ESpoolPriority priority;
	SpooledEntryID entryID;
	CAutoPtr<SpoolLoader,int> spoolLoader;
	bool initial_nominate;
	bool upgraded_preferred;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpoolableEntity **from;
	size_t size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	SpoolableEntity **from;
	size_t size;
}

void SpoolManager::CalcScheduledEntityTTNs() {
	MAv2 spoolCentre;
	float maxVelocity;
	size_t m_scheduled_size;
	size_t m_scheduled_preferred_size;
	size_t m_resident_size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t i;
	float ttn;
	MAv2 *position;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	MAv2 delta;
	float distanceToCentre;
	MAv2 &rhs;
	MAv2 result;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t i;
	float ttn;
	MAv2 *position;
	size_t index;
	size_t index;
	MAv2 delta;
	float distanceToCentre;
	MAv2 &rhs;
	MAv2 result;
	size_t index;
	size_t index;
	size_t i;
	float ttn;
	MAv2 *position;
	size_t index;
	size_t index;
	MAv2 delta;
	float distanceToCentre;
	MAv2 &rhs;
	MAv2 result;
	size_t index;
	size_t index;
}

void SpoolManager::RemoveSpoolCentre(SpoolCentre *pSC) {
	size_t m_spoolCentreList_size;
	size_t i;
	size_t index;
	size_t index;
	size_t index;
}

void SpoolManager::InsertEntitiesIntoCombined(fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> &combined_schedule) {
	size_t super_region_count;
	size_t region_count;
	size_t external_interior_count;
	bool internal_interior;
	size_t m_city_schedule_size;
	size_t i;
	CityEntityType entity_type;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t mission_count;
	size_t vehicles_count;
	size_t characters_count;
	size_t localisation_count;
	size_t audio_count;
	size_t animations_count;
	fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy> characters;
	fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy> vehicles;
	size_t m_scheduled_size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t i;
	SpooledPackageType package;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	bool aquiredBuffer;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpooledEntryID entryID;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	bool aquiredBuffer;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpooledEntryID entryID;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
}

void SpoolManager::BuildCitySchedule() {
	int listLength;
	int i;
	size_t index;
	SpoolManager *this;
	size_t spoolCentreListLength;
	size_t i;
	size_t index;
	SpoolManager *this;
	size_t spoolCentreListLength;
	size_t i;
	size_t index;
	SpoolManager *this;
	size_t spoolCentreListLength;
	size_t i;
	size_t index;
	SpoolManager *this;
	mf0<void,SpoolManagerBufferHandler> functor;
}

void SpoolManager::AdjustEntitiesRuleN(fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> &combined_schedule, float cumulativeLoadTime, size_t rule_n_index) {
	static bool adjust_debug;
	int i;
	float ttn;
	float ttl;
	bool city_entity;
	MAv2 position;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	MAv2 result;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	MAv2 *pos;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	float new_ttn;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
}

void SpoolManager::PreferredEntitiesStep() {
	size_t m_scheduled_preferred_size;
	size_t i;
	TTNZone zone;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

bool SpoolManager::CheckRequiredDataNotPresent() {
	size_t m_city_schedule_size;
	size_t i;
	size_t index;
	size_t index;
	size_t m_scheduled_size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t i;
	float ttn;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
}

void SpoolManager::CancelAnyPreferredSwaps(SpooledPackageType package) {
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> pending_removals;
	size_t m_scheduled_preferred_size;
	size_t pending_removals_size;
	size_t i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	bool reset;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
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

void void __make_heap<SpoolableEntity **, bool (*), SpoolableEntity *, int>(SpoolableEntity **__first, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */)) {
	ptrdiff_t __parent;
	SpoolableEntity **__first;
	int __holeIndex;
	SpoolableEntity *__value;
	bool (*__comp)(/* parameters unknown */);
	int __secondChild;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity *__value;
	int __holeIndex;
	SpoolableEntity **__first;
	int __parent;
}

void void pop_heap<SpoolableEntity **, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */)) {
	SpoolableEntity **__last;
	bool (*__comp)(/* parameters unknown */);
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity *__value;
	int __holeIndex;
	SpoolableEntity *__value;
	bool (*__comp)(/* parameters unknown */);
	int __secondChild;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity *__value;
	int __holeIndex;
	int __parent;
}

void void __partial_sort<SpoolableEntity **, SpoolableEntity *, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__middle, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */)) {
	SpoolableEntity **__last;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__i;
	SpoolableEntity **__first;
	SpoolableEntity **__last;
	SpoolableEntity **__result;
	SpoolableEntity *__value;
	bool (*__comp)(/* parameters unknown */);
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity *__value;
	int __holeIndex;
	SpoolableEntity **__first;
	int __secondChild;
	SpoolableEntity **__first;
	int __holeIndex;
	SpoolableEntity *__value;
	bool (*__comp)(/* parameters unknown */);
	int __parent;
	SpoolableEntity **__last;
	bool (*__comp)(/* parameters unknown */);
}

void void __introsort_loop<SpoolableEntity **, SpoolableEntity *, int, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__last, int __depth_limit, bool (*__comp)(/* parameters unknown */)) {
	SpoolableEntity **__middle;
	SpoolableEntity **__last;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity *&__a;
	SpoolableEntity *&__b;
	SpoolableEntity *&__c;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__first;
	SpoolableEntity **__last;
	SpoolableEntity *__pivot;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__b;
	SpoolableEntity **__b;
	SpoolableEntity *__tmp;
}

void void __final_insertion_sort<SpoolableEntity **, bool (*)>(SpoolableEntity **__first, SpoolableEntity **__last, bool (*__comp)(/* parameters unknown */)) {
	SpoolableEntity **__last;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__i;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__last;
	SpoolableEntity *__val;
	SpoolableEntity **__last;
	SpoolableEntity **__result;
	SpoolableEntity **__result;
	SpoolableEntity **__last;
	SpoolableEntity **__last;
	SpoolableEntity *__val;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__next;
	SpoolableEntity **__last;
	bool (*__comp)(/* parameters unknown */);
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__last;
	SpoolableEntity **__i;
	SpoolableEntity **__last;
	SpoolableEntity *__val;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__next;
	SpoolableEntity **__last;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__i;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__last;
	SpoolableEntity *__val;
	SpoolableEntity **__last;
	SpoolableEntity **__result;
	SpoolableEntity **__result;
	SpoolableEntity **__last;
	SpoolableEntity **__last;
	SpoolableEntity *__val;
	bool (*__comp)(/* parameters unknown */);
	SpoolableEntity **__next;
}

void CitySpoolLoader::~CitySpoolLoader(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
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

void SpoolManager::UpdateTime() {}

bool SpoolManager::AreAllNewSpoolingLoadsResident() {
	size_t m_scheduled_size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t i;
	ESpoolPriority priority;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
}

SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 256, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val) {
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&val;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&from;
	size_t num_to_move;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t size;
	SpoolableEntity **to_iterator;
	SpoolableEntity **from_iterator;
}

int SpoolManager::GetNumSuperRegions() {}

size_t SpoolManager::GetNumInteriors() {}

float* SpoolManager::GetInteriorMap(int i) {}

void {anonymous}::DitchIfNecessary(SpoolManagerBufferHandler &handler) {}

void SpoolManager::DiscardAllBuffers() {
	SpoolManager *this;
}

void SpoolManager::Release() {
	SpoolManager *this;
	mf0<void,SpoolManagerBufferHandler> functor;
	SpoolManagerBufferHandler &t;
	SpoolManagerBufferHandler &t;
}

void SpoolManager::GetInteriorPresentness(bool &outer_present, bool &inner_present) {}

void SpoolManager::GetCurrentlyLoadedInteriorBounds(float &radius, MAv2 &centre) {
	SpoolManager *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
	MAv2 *this;
}

SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 20, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val) {
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&val;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&from;
	size_t num_to_move;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	SpoolableEntity **to_iterator;
	SpoolableEntity **from_iterator;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_list_node_pointers *at_prev;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
}

void SpoolManager::CancelSelectedRequiredSwap(SpooledPackageType package, SpooledEntryID pendingReleaseEntryID) {
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list<pair<const short unsigned int,short unsigned int>,10,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

bool SpoolManager::IsNominatedRequiredSwap(SpooledPackageType package, SpooledEntryID entryID) {
	fixed_map<short unsigned int,short unsigned int,10,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,10,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

bool SpoolManager::IsLoadInProgress() {}

void* SpoolManager::SuperRegionBufferAlloc(size_t allocation_size) {}

void SpoolManager::SuperRegionBufferFree(void *mem) {}

void* SpoolManager::SuperRegionBufferAlignedAlloc(size_t alignment, size_t allocation_size) {
	void *allocation;
}

void SpoolManager::SuperRegionBufferAlignedFree(void *mem) {}

int SpoolManager::SuperRegionBufferUnLockWhenFree() {}

void SpoolManager::ShutdownSubHeap() {}

bool SpoolManager::SuperRegionBufferIsLocked() {}

void SpoolManager::VisitNearbySpoolableEntitiesCalling(TSpoolableEntityVisitor visit, bool computeDistance) {
	size_t spoolCentreListLength;
	size_t i;
	size_t index;
}

static void resetTTN(SpoolableEntity *pSE, float param) {}

static void updateTTN(SpoolableEntity *pSE, float param) {}

static void insertIntoUrgentList(SpoolableEntity *pSE, float param) {}

bool sort_by_SE_TTN(SpoolableEntity *lhs, SpoolableEntity *rhs) {
	float lhs_TTN;
}

bool SpoolManager::TryStartCityLoad(SpoolableEntity *pMostUrgent) {
	CityEntityType entity_type;
	float mostUrgentTTN;
	float otherBufferTTN;
}

void SpoolManager::ScheduleCityEntity(SpoolableEntity *pSE) {
	size_t index;
}

size_t SpoolManager::GetNumOverstretchedSlotsRequired(SpooledPackageType package) {
	size_t count;
	size_t m_scheduled_size;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t i;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<SpoolableEntity *,256,ri::fuz_container_failure_policy> *this;
}

void SpoolManager::AddSpoolCentre(SpoolCentre *pSC, bool primary) {
	MAv2 centre;
	SpoolCentre *item;
}

unsigned int SpoolManager::spoolManagerNumberOfSpoolCentres() {}

CAutoPtr<SpoolCentre,int> SpoolManager::spoolManagerSpoolCentre(unsigned int index) {}

CAutoPtr<SpoolCentre,int> SpoolManager::spoolManagerPrimarySpoolCentre() {}

unsigned int SpoolManager::spoolManagerPrimarySpoolCentreIndex() {
	SpoolManager *this;
	unsigned int spoolCentreIndex;
	size_t index;
}

void SpoolManager::ResidentAreaStep() {}

SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 352, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val) {
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&val;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&from;
	size_t num_to_move;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,352,ri::fuz_container_failure_policy> *this;
	size_t size;
	SpoolableEntity **to_iterator;
	SpoolableEntity **from_iterator;
}

void fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::~fixed_map(int __in_chrg) {
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_list_node_pointers *at_prev;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
}

float SpoolManager::GetResidentEntityTTN(SpooledPackageType package, SpooledEntryID entryID) {
	float lowest_ttn;
	bool got_ttn;
	size_t m_resident_size;
	size_t i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	float ttn;
	size_t index;
	size_t index;
}

size_t SpoolManager::GetNumResidentEntities(SpooledPackageType package) {
	size_t count;
	size_t m_resident_size;
	size_t i;
	size_t index;
	size_t index;
}

char* SpoolManager::getSpoolState() {}

void SpoolManager::CalcTTN(SpoolableEntity *e) {
	MAv2 spoolCentre;
	float maxVelocity;
	float ttn;
	MAv2 *position;
	MAv2 delta;
	float distanceToCentre;
	MAv2 &rhs;
	MAv2 result;
}

SpoolableEntity** SpoolableEntity ** __lower_bound<SpoolableEntity **, SpoolableEntity *, bool (*), int>(SpoolableEntity **__first, SpoolableEntity **__last, SpoolableEntity *&__val, bool (*__comp)(/* parameters unknown */)) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
}

SpoolableEntity** SpoolableEntity ** find<SpoolableEntity **, SpoolableEntity *>(SpoolableEntity **__first, SpoolableEntity **__last, SpoolableEntity *&__val) {
	ptrdiff_t __trip_count;
}

mf0<void,SpoolManagerBufferHandler> boost::_mfi::mf0<void, SpoolManagerBufferHandler> boost::mem_fn<void, SpoolManagerBufferHandler>(struct {
	short int __delta;
	short int __index;
	union {
		void (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} f) {
	mf0<void,SpoolManagerBufferHandler> *this;
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} f;
}

mf0<void,SpoolManagerBufferHandler> boost::_mfi::mf0<void, SpoolManagerBufferHandler> for_each<SpoolManagerBufferHandler *, boost::_mfi::mf0<void, SpoolManagerBufferHandler> >(SpoolManagerBufferHandler *__first, SpoolManagerBufferHandler *__last, mf0<void,SpoolManagerBufferHandler> __f) {
	mf0<void,SpoolManagerBufferHandler> *this;
	SpoolManagerBufferHandler &t;
}

ptrdiff_t iterator_traits<SpoolableEntity **>::difference_type count<SpoolableEntity **, SpoolableEntity *>(SpoolableEntity **__first, SpoolableEntity **__last, SpoolableEntity *&__value) {
	ptrdiff_t __n;
}

creator_function_return_type hamster::CHamsterObjectCreator<SpoolManager, SpoolManager>::Create() {}

SpoolableEntity** fuz::fixed_vector<SpoolableEntity *, 96, ri::fuz_container_failure_policy>::insert(SpoolableEntity **at, SpoolableEntity *&val) {
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&val;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	SpoolableEntity *&from;
	size_t num_to_move;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	fixed_vector<SpoolableEntity *,96,ri::fuz_container_failure_policy> *this;
	size_t size;
	SpoolableEntity **to_iterator;
	SpoolableEntity **from_iterator;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,64,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,64,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,64,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void (*)(/* parameters unknown */) void (*) for_each<SpoolManagerBufferHandler *, void (*)>(SpoolManagerBufferHandler *__first, SpoolManagerBufferHandler *__last, void (*__f)(/* parameters unknown */)) {}

void void hamster::DeleteSingletonObjectVar<CitySpoolLoader>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CitySpoolLoader *p;
	CitySpoolLoader *pPointer;
	ECageType eCage;
	CitySpoolLoader *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolManager.cppL8aaaa() {}
