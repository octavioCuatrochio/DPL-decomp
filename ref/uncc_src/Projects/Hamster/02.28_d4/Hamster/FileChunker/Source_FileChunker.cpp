// STATUS: NOT STARTED

#include "Source_FileChunker.h"

struct __copy_backward_dispatch<SDataModule **,SDataModule **,__true_type> {
	__copy_backward_dispatch<SDataModule **,SDataModule **,__true_type>& operator=();
	__copy_backward_dispatch();
	__copy_backward_dispatch();
	static SDataModule** copy(/* parameters unknown */);
};

struct CAutoPtr<IChunkMemoryPool,int> {
	IChunkMemoryPool *m_pPointer;
	
	CAutoPtr<IChunkMemoryPool,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IChunkMemoryPool,int>& operator=();
	IChunkMemoryPool* operator->();
	IChunkMemoryPool* operator IChunkMemoryPool *();
	bool operator<();
};

struct SManagerAndModule {
	CAutoPtr<IChunkDataManager,int> piManager;
	CAutoPtr<IChunkDataModule,int> piModule;
};

typedef fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> TCompletionVector;

struct registration {
	SManagerAndModule *pManagerAndModule;
	TCompletionVector *are_you_done_yet;
};

// warning: multiple differing types with the same name (size not equal)
union dummy_u {
	char data[4];
	a4 aligner_;
};

struct aligned_storage<unsigned int> {
private:
	dummy_u dummy_;
	
public:
	aligned_storage<unsigned int>& operator=();
	aligned_storage();
	aligned_storage();
	void* address();
	void* address();
};

struct optional_base<unsigned int> : optional_tag {
private:
	bool m_initialized;
	aligned_storage<unsigned int> m_storage;
	
public:
	optional_base<unsigned int>& operator=();
protected:
	optional_base();
	optional_base();
	optional_base();
	optional_base();
	optional_base(optional_base<unsigned int>*, int, void);
	void assign();
	void assign();
	void assign();
public:
	void reset();
	void reset();
	uint32* get_ptr();
	uint32* get_ptr();
	bool is_initialized();
protected:
	void construct();
	void destroy();
	struct {
		short int __delta;
		short int __index;
		union {
			bool (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} safe_bool();
	uint32& get_impl();
	uint32& get_impl();
	uint32* get_ptr_impl();
	uint32* get_ptr_impl();
private:
	uint32* get_object();
	uint32* get_object();
	uint32& dereference();
	uint32& dereference();
	uint32& dereference();
	uint32& dereference();
	void destroy_impl();
	void destroy_impl();
	uint32* cast_ptr();
	uint32* cast_ptr();
};

struct optional<unsigned int> : optional_base<unsigned int> {
	optional();
	optional();
	optional();
	optional();
	optional(optional<unsigned int>*, int, void);
	optional<unsigned int>& operator=();
	optional<unsigned int>& operator=();
	optional<unsigned int>& operator=();
	uint32& get();
	uint32& get();
	uint32* operator->();
	uint32* operator->();
	uint32& operator*();
	uint32& operator*();
	struct {
		short int __delta;
		short int __index;
		union {
			bool (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} operator bool (boost::optional_detail::optional_base<unsigned int>::*)();
	bool operator!();
};

struct register_parameters : registration {
	CChunk *chunk;
	optional<unsigned int> opt_container_id;
};

typedef set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > TRegistrationSet;

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_Idle = 0,
	EState_GettingChunk = 1,
	EState_RegisteringChunk = 2,
	EState_UnregisteringChunk = 3
};

struct pair<const unsigned int,chunk_buffer::SManagerAndModule> {
	uint32 first;
	SManagerAndModule second;
};

struct fixed_node<pair<const unsigned int,chunk_buffer::SManagerAndModule>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const unsigned int,chunk_buffer::SManagerAndModule> value;
};

struct fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[80];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const unsigned int,chunk_buffer::SManagerAndModule>& get_node_value(/* parameters unknown */);
	static pair<const unsigned int,chunk_buffer::SManagerAndModule>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const unsigned int,chunk_buffer::SManagerAndModule>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const unsigned int,chunk_buffer::SManagerAndModule>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const unsigned int,chunk_buffer::SManagerAndModule>& front();
	pair<const unsigned int,chunk_buffer::SManagerAndModule>& front();
	pair<const unsigned int,chunk_buffer::SManagerAndModule>& back();
	pair<const unsigned int,chunk_buffer::SManagerAndModule>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct binary_function<unsigned int,unsigned int,bool> {
};

struct less<unsigned int> : binary_function<unsigned int,unsigned int,bool> {
	less<unsigned int>& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<unsigned int,chunk_buffer::SManagerAndModule,16,less<unsigned int>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> m_list;
	less<unsigned int> m_compare;
	
public:
	fixed_map(fixed_map<unsigned int,chunk_buffer::SManagerAndModule,16,less<unsigned int>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<unsigned int,chunk_buffer::SManagerAndModule,16,less<unsigned int>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	SManagerAndModule& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<unsigned int> key_comp();
	value_compare value_comp();
};

struct fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> {
private:
	a4 m_array[16];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<IChunkDataModule,int>& at();
	CAutoPtr<IChunkDataModule,int>& at();
	CAutoPtr<IChunkDataModule,int>& operator[]();
	CAutoPtr<IChunkDataModule,int>& operator[]();
	CAutoPtr<IChunkDataModule,int>* begin();
	CAutoPtr<IChunkDataModule,int>* begin();
	CAutoPtr<IChunkDataModule,int>* end();
	CAutoPtr<IChunkDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<IChunkDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<IChunkDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<IChunkDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<IChunkDataModule,int> *> rend();
	CAutoPtr<IChunkDataModule,int>& front();
	CAutoPtr<IChunkDataModule,int>& front();
	CAutoPtr<IChunkDataModule,int>& back();
	CAutoPtr<IChunkDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<IChunkDataModule,int>* erase();
	CAutoPtr<IChunkDataModule,int>* erase();
	void clear();
	CAutoPtr<IChunkDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<IChunkDataModule,int>* typed_array();
	CAutoPtr<IChunkDataModule,int>* typed_array();
	CAutoPtr<IChunkDataModule,int>* indexed_pointer();
	CAutoPtr<IChunkDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	registration& at();
	registration& at();
	registration& operator[]();
	registration& operator[]();
	registration* begin();
	registration* begin();
	registration* end();
	registration* end();
	reverse_iterator<chunk_buffer::registration *> rbegin();
	reverse_iterator<const chunk_buffer::registration *> rbegin();
	reverse_iterator<chunk_buffer::registration *> rend();
	reverse_iterator<const chunk_buffer::registration *> rend();
	registration& front();
	registration& front();
	registration& back();
	registration& back();
	void push_back();
	void pop_back();
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy>& operator=();
	void assign();
	registration* erase();
	registration* erase();
	void clear();
	registration* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	registration* typed_array();
	registration* typed_array();
	registration* indexed_pointer();
	registration* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > {
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> c_;
	
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> >& operator=();
	set_facade();
	set_facade();
	set_facade(set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> >*, int, void);
	bool empty();
	size_t size();
	registration* begin();
	registration* begin();
	registration* end();
	registration* end();
	reverse_iterator<chunk_buffer::registration *> rbegin();
	reverse_iterator<const chunk_buffer::registration *> rbegin();
	reverse_iterator<chunk_buffer::registration *> rend();
	reverse_iterator<const chunk_buffer::registration *> rend();
	registration& front();
	registration& front();
	registration& back();
	registration& back();
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy>& base();
	registration& operator[]();
	registration& operator[]();
	void clear();
};

struct CChunkBuffer : IChunkBuffer {
private:
	EState m_eState;
	fixed_map<unsigned int,chunk_buffer::SManagerAndModule,16,less<unsigned int>,ri::fuz_container_failure_policy> m_mModuleMap;
	TCompletionVector m_vAreYouDoneYet;
	TRegistrationSet m_registrations;
	CFileChunker *m_pFileChunker;
	optional<unsigned int> opt_container_id;
	FILECHUNKIO *m_pData;
	size_t m_buffer_size;
	CAutoPtr<IChunkMemoryPool,int> m_piHeap;
	bool m_allocatedByCChunkBuffer;
	unsigned int m_nReplaySafeOrderIndex;
	
public:
	CChunkBuffer& operator=();
	CChunkBuffer();
	CChunkBuffer();
	/* vtable[1] */ virtual CChunkBuffer(CChunkBuffer*, int, void);
	/* vtable[2] */ virtual IChunkBuffer* Initialise(CAutoPtr<IChunkDataManager,int> *pDataManager, CAutoPtr<IChunkDataManager,int> *pDataManagersEnd, size_t buffer_size, CAutoPtr<IChunkMemoryPool,int> piHeap);
	/* vtable[9] */ virtual bool AreYouDoneYet();
	/* vtable[3] */ virtual void RegisterData(uint32 nContainerId, CFileChunker &rFileChunker, uint32 nIndex);
	/* vtable[4] */ virtual void RegisterData();
	/* vtable[5] */ virtual void UnregisterData();
	/* vtable[6] */ virtual void Activate();
	/* vtable[7] */ virtual void Deactivate();
	/* vtable[8] */ virtual void* GetDataBuffer();
	/* vtable[11] */ virtual bool IsIdle();
	/* vtable[10] */ virtual bool IsInUse();
	/* vtable[12] */ virtual bool IsUnregistering();
private:
	bool RegisterChunk();
	bool AreModulesDoneYet();
	void RegisterData_Implementation(CFileChunker &rFileChunker, uint32 nIndex);
};

struct IsModuleDoneYet {
	IsModuleDoneYet& operator=();
	IsModuleDoneYet();
	IsModuleDoneYet();
	bool operator()();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const unsigned int,chunk_buffer::SManagerAndModule>,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const unsigned int,chunk_buffer::SManagerAndModule>& operator*();
	pair<const unsigned int,chunk_buffer::SManagerAndModule>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<unsigned int, chunk_buffer::SManagerAndModule>, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct SHamsterObject_OnHeap<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer> {
	SHamsterObject_OnHeap<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer>,hamster::SHamsterObject_InCage<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer,ECageType_End> > : SHamsterObject_OnHeap<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer> {
};

struct CHamsterObject<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer>,hamster::SHamsterObject_InCage<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer,ECageType_End> > {
};

struct CFactory<CChunkBuffer,EFactoryType_ChunkBuffer,ECageType_End> : CHamsterObject<CChunkBuffer,hamster::EFactoryType,EFactoryType_ChunkBuffer,IChunkBuffer,ECageType_End> {
};

struct CAutoPtr<IFile,int> {
	IFile *m_pPointer;
	
	CAutoPtr<IFile,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IFile,int>& operator=();
	IFile* operator->();
	IFile* operator IFile *();
	bool operator<();
};

struct CGrandioseFileWrapper {
private:
	static CGrandioseFileWrapper *pThis;
	CAutoPtr<IFile,int> pFile[32];
	bool bInUse[32];
	int nFilesInUse;
	
public:
	CGrandioseFileWrapper& operator=();
	CGrandioseFileWrapper();
private:
	CGrandioseFileWrapper();
	CGrandioseFileWrapper(CGrandioseFileWrapper*, int, void);
public:
	static CGrandioseFileWrapper* get(/* parameters unknown */);
	RI_HFILE fileOpen();
	void fileClose(CGrandioseFileWrapper*, int, void);
	void fileRead();
	void fileWrite();
	int32 fileSize();
	int32 fileSeek();
	bool fileIOCompleted();
	uint32 fileGetSectorSize();
};

struct CLzw {
protected:
	uint8 *m_p_src;
	uint8 *m_p_dst;
	uint8 *m_p_src_post;
	uint8 *m_p_src_max16;
	uint8 **m_hash;
	uint32 m_control;
	unsigned int m_literals;
	unsigned int m_cycle;
	unsigned char m_auiWorkBuffer[16400];
	
public:
	CLzw& operator=();
	CLzw();
	CLzw();
	CLzw(CLzw*, int, void);
	void Compress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len);
	uint32 GetUnpackedSize(uint8 *p_src_first);
	uint32 GetPackedSize(uint8 *p_src_first);
	void Decompress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len);
	bool PrepareDecompress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len);
	uint32 DecompressBlock(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len, bool bFinalBlock);
};

struct READSTUFF {
	uint8 *src;
	uint8 *src_post;
	uint8 *src_max16;
	uint32 uiWorkSize;
	bool bFinal;
};

struct find_predicate<chunk_buffer::registration_policy,chunk_buffer::registration> {
private:
	registration &t_;
};

CGrandioseFileWrapper *CGrandioseFileWrapper::pThis = NULL;

__vtbl_ptr_type CChunkBuffer virtual table[14] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::~CChunkBuffer,
		/* .__delta2 = */ 20648
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::Initialise,
		/* .__delta2 = */ 21072
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::RegisterData,
		/* .__delta2 = */ 27392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::RegisterData,
		/* .__delta2 = */ 27424
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::UnregisterData,
		/* .__delta2 = */ 27504
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::Activate,
		/* .__delta2 = */ 27608
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::Deactivate,
		/* .__delta2 = */ 27760
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::GetDataBuffer,
		/* .__delta2 = */ 27896
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::AreYouDoneYet,
		/* .__delta2 = */ 27240
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::IsInUse,
		/* .__delta2 = */ 27184
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::IsIdle,
		/* .__delta2 = */ 27120
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CChunkBuffer::IsUnregistering,
		/* .__delta2 = */ 27168
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CFileChunker virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFileChunker::~CFileChunker,
		/* .__delta2 = */ 28560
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

CFactory<CChunkBuffer,EFactoryType_ChunkBuffer,ECageType_End> factory_chunkBuffer;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CChunkBuffer::RegisterChunk() {
	CFileChunker fileChunker;
	int nChunkCount;
	int n;
	CChunk chunk;
	uint32 chunkContext;
	int nChunkIndex;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	optional<unsigned int> opt_container_id_in;
	SManagerAndModule *pManagerAndModule;
	TCompletionVector *are_you_done_yet;
	TCompletionVector *are_you_done_yet_in;
	SManagerAndModule *pManagerAndModuleIn;
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	size_t index;
}

bool CChunkBuffer::AreModulesDoneYet() {
	fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	ptrdiff_t num_remove;
	size_t size;
	size_t size;
	size_t size;
}

void CChunkBuffer::RegisterData_Implementation(CFileChunker &rFileChunker, uint32 nIndex) {
	char temp[5];
	char message[96];
	size_t allocChunkSize;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iModule;
	fixed_list_node_pointers *ptrs;
	uint32 nAlloc;
}

void CChunkBuffer::~CChunkBuffer(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	size_t size;
	size_t size;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IChunkBuffer *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

IChunkBuffer* CChunkBuffer::Initialise(CAutoPtr<IChunkDataManager,int> *pDataManager, CAutoPtr<IChunkDataManager,int> *pDataManagersEnd, size_t buffer_size, CAutoPtr<IChunkMemoryPool,int> piHeap) {
	uint32 nAlloc;
	SManagerAndModule managerAndModule;
	uint32 nContext;
}

void fileClose(RI_HFILE iHandle) {
	CGrandioseFileWrapper *this;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	int i;
	SHamsterDelete d;
}

void CAsyncChunkLoader::SeekAndLoad(RI_HFILE iFileHandle, uint32 uiFileOffset, uint32 uiReadSize, void *lpDataOUT) {
	CAutoPtr<IFile,int> *this;
	CAsyncChunkLoader *this;
	uint32 uiOffsetFromStart;
	uint32 uiOffsetFromStart;
	CAutoPtr<IFile,int> *this;
	CAsyncChunkLoader *this;
}

bool CAsyncChunkLoader::IsBusy() {
	CAutoPtr<IFile,int> *this;
	RI_HFILE iHandle;
	void *lpData;
	int32 iSize;
	int32 iSize;
	void *lpData;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
}

void CFileChunker::Release() {
	size_t iChunks;
	size_t iChunk;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void* CFileChunker::GetChunkData(size_t iChunk, void *lpDestDataOUT, CHUNKCOPYTYPE cct) {
	uintptr uiSizeToRead;
	uintptr uiAdditionalOffset;
	void *lpSourceData;
	uintptr uiSizeToAlloc;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CLzw lzw;
	uint32 uiUnpackedSize;
	uint32 uiPackedSize;
	uintptr totalChunkSize;
	size_t index;
	size_t index;
}

void CFileChunker::ExtractCompressedDescription(size_t uiChunk, char *strDesc) {
	char *lpData;
	CFileChunker *this;
	size_t iChunk;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CFileChunker::GetChunkDescription(size_t iChunk, char *strDesc) {
	uint8 uiStringSize;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
}

void CFileChunker::SetChunk(size_t uiChunk, void *lpData, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {
	CFileChunker *this;
	size_t uiChunk;
	void *lpData;
	uintptr iSize;
	uint32 alignment;
	size_t index;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	void *lpChunkData;
	size_t index;
	size_t index;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

size_t CFileChunker::AddChunk(void *lpData, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {
	size_t iNewChunk;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t index;
	size_t index;
	size_t size;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CHUNKHEADER &val;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CHUNKHEADER &from;
	CHUNKHEADER &from;
	size_t size;
}

size_t CFileChunker::AddChunk(void *lpData, uintptr iSize, uint32 context, uint8 version, char *description, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {
	size_t iChunk;
	CFileChunker *this;
	size_t iChunk;
	uint8 *pData;
	size_t iChunk;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	char *strDesc;
	uint8 *pData;
	size_t iChunk;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	uint32 dwContext;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	uint32 uiContext;
	CFileChunker *this;
	size_t iChunk;
	uint8 uiVersion;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	uint8 uiVersion;
}

uintptr CFileChunker::CalculateFileChunkDataSize() {
	uintptr uiStructSize;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t iChunk;
	char strDesc[256];
	size_t additionalSize;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t bytes;
}

FILECHUNKIO* CFileChunker::GetFileChunkData() {
	uintptr totalFileChunkerSize;
	FILECHUNKIO *pFileIO;
	size_t currentOffset;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t iChunk;
	char strDesc[256];
	uintptr chunkDataTotalSize;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t bytes;
}

int32 CFileChunker::GetFileChunkerVersion(char *strFilename) {
	int iFile;
	FILECHUNKIO fcFileHeader;
	uint32 iVersion;
	char *strFilename;
	char *strFilename;
	CGrandioseFileWrapper *this;
	int i;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	RI_HFILE uiHandle;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
}

bool CFileChunker::ReadFileChunkData3(FILECHUNKIO *pFileIO, CHUNKCOPYTYPE cctCopyType) {
	size_t iChunks;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	CHUNKHEADER &val;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CHUNKHEADER &from;
	CHUNKHEADER &from;
	size_t size;
	size_t size;
	size_t index;
	size_t index;
	size_t size;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t iChunk;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
}

bool CFileChunker::LoadChunks(char *strFilename) {
	FILECHUNKIO *pChunks;
	char *strFilename;
	char *strFilename;
	CGrandioseFileWrapper *this;
	int i;
	CAutoPtr<IFile,int> *this;
	void *lpData;
	void *lpData;
	CAutoPtr<IFile,int> *this;
	CAutoPtr<IFile,int> *this;
	CFileChunker *this;
	FILECHUNKIO *pFileIO;
	int32 uiVersion;
	FILECHUNKIO *pFileIO;
}

bool CFileChunker::OpenChunks(char *strFilename) {
	uintptr iHeaderSize;
	char *strFilename;
	char *strFilename;
	CGrandioseFileWrapper *this;
	int i;
	CAutoPtr<IFile,int> *this;
	FILECHUNKIO *pfcFileHeader;
	uintptr iFileChunkerHeaderReadSize;
	int32 iVersion;
	RI_HFILE iHandle;
	void *lpData;
	int32 iSize;
	int32 iSize;
	void *lpData;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	RI_HFILE uiHandle;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	FILECHUNKIO *pFileIO;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	CHUNKHEADER &val;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CHUNKHEADER &from;
	CHUNKHEADER &from;
	size_t size;
	size_t size;
	size_t index;
	size_t index;
	size_t size;
	uintptr uiAllocSize;
	CHUNKHEADER *pchHeader;
	size_t bytes;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	RI_HFILE uiHandle;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	RI_HFILE iHandle;
	void *lpData;
	int32 iSize;
	int32 iSize;
	void *lpData;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	RI_HFILE uiHandle;
	RI_HFILE iHandle;
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
}

bool CFileChunker::BuildFileIOHeader(void *lpDestMem) {
	CHUNKHEADER *pChunkHeaders;
	uintptr uiChunkIOOffset;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t iChunk;
	uintptr iChunkStructSize;
	char strDesc[256];
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	uintptr uiOffset;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	int n;
	int8 res;
}

bool CFileChunker::SaveChunks(char *strFilename) {
	unsigned char padding[4096];
	char strDesc[256];
	char strDesc[256];
}

void CFileChunker::ClearStrings() {
	size_t i;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CFileChunker *this;
	size_t iChunk;
	uint8 *pData;
	size_t iChunk;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

bool CFileChunker::SaveCompressedChunks(char *strFilename) {
	uintptr uiCompSize;
	CLzw lzw;
	char strDesc[256];
	uint32 dwFiller;
	uint32 dwFiller;
	uint32 dwFiller;
	uint32 dwFiller;
}

void CLzw::Compress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len) {
	uint8 *m_p_src;
	uint8 *m_p_dst;
	uint8 *m_p_src_post;
	uint8 *p_dst_post;
	uint8 *p_src_max1;
	uint8 *m_p_src_max16;
	uint8 *p_control;
	uint32 m_control;
	uint8 **m_hash;
	uint8 **p_h1;
	uint8 **p_h2;
	unsigned int m_cycle;
	unsigned char start_string_18_buf0[19];
	uint8 *p_ziv;
	unsigned int i;
	unsigned int i;
	unsigned int unroll;
	unsigned int index;
	uint8 **p_h0;
	unsigned int bestlen;
	unsigned int bestpos;
	uint8 *s;
	uint8 *p;
	unsigned int len;
}

void CLzw::Decompress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len) {
	uint8 *pTempBuffer[2];
	uint32 uiWorkSize;
	uint32 uiReadOffset;
	uint uiCurrentBuffer;
	uint uiNextBuffer;
	READSTUFF bufferdata[2];
	uint32 uiUnread;
	size_t &__a;
	size_t &__b;
	size_t &__a;
	size_t &__b;
	long unsigned int copy_length;
	uint32 uiStart;
	size_t &__a;
	size_t &__b;
	size_t &__a;
	size_t &__b;
	uint __tmp;
}

bool CLzw::PrepareDecompress(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len) {
	unsigned char start_string_18_buf1[19];
	unsigned int i;
}

uint32 CLzw::DecompressBlock(uint8 *p_src_first, uint32 src_len, uint8 *p_dst_first, uint32 *p_dst_len, bool bFinalBlock) {
	uint8 *p;
	unsigned int lenmt;
	uint8 *p_ziv;
	unsigned int index;
	uint8 *r;
	uint8 *p;
}

CAutoPtr<IChunkDataModule,int>* hamster::CAutoPtr<IChunkDataModule, int> * find_if<hamster::CAutoPtr<IChunkDataModule, int> *, IsModuleDoneYet>(CAutoPtr<IChunkDataModule,int> *__first, CAutoPtr<IChunkDataModule,int> *__last, IsModuleDoneYet __pred) {
	ptrdiff_t __trip_count;
}

registration* chunk_buffer::registration * find_if<chunk_buffer::registration *, set_facade::find_predicate<chunk_buffer::registration_policy, chunk_buffer::registration> >(registration *__first, registration *__last, find_predicate<chunk_buffer::registration_policy,chunk_buffer::registration> __pred) {
	ptrdiff_t __trip_count;
	registration &u;
	registration &rhs;
	registration &u;
	registration &rhs;
	registration &u;
	registration &rhs;
	registration &u;
	registration &rhs;
	registration &u;
	registration &rhs;
	registration &u;
	registration &rhs;
	registration &u;
	registration &rhs;
}

CChunkBuffer* CChunkBuffer::CChunkBuffer() {
	IChunkBuffer *this;
	IInterface *this;
	fixed_map<unsigned int,chunk_buffer::SManagerAndModule,16,less<unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool CFileChunker::IsUsingOpenChunks() {}

bool CFileChunker::IsCompressed() {}

void active_modules::Initialise(SDataModule **pBegin, unsigned int nSize) {}

void active_modules::Insert(SDataModule *val, SDataModule **begin, SDataModule **end, unsigned int index, unsigned int *indices_begin) {
	unsigned int *indices_end;
	SDataModule **modules_pos;
	unsigned int *__last;
	SDataModule **__first;
	SDataModule **__last;
	SDataModule **__result;
	SDataModule **__result;
	SDataModule **__last;
	SDataModule **__first;
	unsigned int *__last;
	unsigned int *__result;
	unsigned int *__result;
	unsigned int *__last;
}

void active_modules::Erase(SDataModule *val, SDataModule **begin, SDataModule **end, unsigned int *indices_begin) {
	unsigned int *indices_pos;
	SDataModule **__last;
	SDataModule **__first;
	SDataModule **__last;
	SDataModule **__last;
	SDataModule **__first;
	SDataModule **__first;
	SDataModule **__last;
	unsigned int *__first;
	unsigned int *__last;
	unsigned int *__result;
	unsigned int *__result;
	unsigned int *__last;
	unsigned int *__first;
	unsigned int *__first;
	unsigned int *__last;
	unsigned int *__result;
}

bool boost::optional_detail::optional_base<unsigned int>::is_initialized() {}

void OutputRegistrationLog() {}

void* NChunkMemoryManagement::myMalloc(uint32 nAlloc) {}

void NChunkMemoryManagement::myFree(void *pData) {}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned int, chunk_buffer::SManagerAndModule, 16, less<unsigned int>, ri::fuz_container_failure_policy>::equal_range(uint32 &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<unsigned int,chunk_buffer::SManagerAndModule,16,less<unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<unsigned int,chunk_buffer::SManagerAndModule,16,less<unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	uint32 &__y;
	uint32 &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

registration chunk_buffer::registration chunk_buffer::registration_policy::pre_insert<set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> > >(register_parameters &r) {
	CChunk *this;
	CChunk *this;
	fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> *this;
}

registration* fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy>::insert(registration *at, registration &val) {
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	registration &val;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	registration &from;
	registration *at_ptr;
	size_t num_to_move;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	registration *from;
	size_t size;
	registration *from;
	registration *to_iterator;
	registration *from_iterator;
}

bool CChunkBuffer::IsIdle() {}

bool CChunkBuffer::IsUnregistering() {}

bool CChunkBuffer::IsInUse() {}

SManagerAndModule& fuz::fixed_map<unsigned int, chunk_buffer::SManagerAndModule, 16, less<unsigned int>, ri::fuz_container_failure_policy>::operator[](uint32 &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	uint32 &__a;
	fixed_list<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const unsigned int,chunk_buffer::SManagerAndModule>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const unsigned int,chunk_buffer::SManagerAndModule>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const unsigned int,chunk_buffer::SManagerAndModule>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

bool CChunkBuffer::AreYouDoneYet() {
	bool bDone;
}

void CChunkBuffer::RegisterData(CFileChunker &rFileChunker, uint32 nIndex) {}

void CChunkBuffer::RegisterData(uint32 nContainerId, CFileChunker &rFileChunker, uint32 nIndex) {}

void CChunkBuffer::UnregisterData() {
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > *this;
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CChunkBuffer::Activate() {
	registration *i;
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<IChunkDataManager,int> *this;
}

void CChunkBuffer::Deactivate() {
	registration *i;
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<IChunkDataManager,int> *this;
}

void* CChunkBuffer::GetDataBuffer() {}

CGrandioseFileWrapper* CGrandioseFileWrapper::get() {
	creator_function_return_type p;
}

RI_HFILE fileOpen(char *strFilename, int32 iAccess) {
	CGrandioseFileWrapper *this;
	char *strFilename;
	int32 iAccess;
	int i;
}

void fileRead(RI_HFILE iHandle, void *lpData, int32 iSize) {
	RI_HFILE iHandle;
	void *lpData;
	int32 iSize;
	CAutoPtr<IFile,int> *this;
}

void fileWrite(RI_HFILE iHandle, void *lpData, int32 iSize) {}

int32 fileSize(RI_HFILE iHandle) {
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
}

int32 fileSeek(RI_HFILE iHandle, uint32 uiOffsetFromStart) {
	RI_HFILE iHandle;
	uint32 uiOffsetFromStart;
	CAutoPtr<IFile,int> *this;
}

bool fileIsBusy(RI_HFILE iHandle) {
	RI_HFILE iHandle;
	CAutoPtr<IFile,int> *this;
}

uint32 fileGetSectorSize() {}

void CHUNKHEADER::SetAlignment(uint32 uiAlignment) {
	int n;
	int8 res;
}

void WaitForFileIO(RI_HFILE uiHandle) {
	CAutoPtr<IFile,int> *this;
}

CFileChunker* CFileChunker::CFileChunker() {
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
}

void CFileChunker::~CFileChunker(int __in_chrg) {
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CFileChunker::ReleaseChunkData(size_t uiChunk) {
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

size_t CFileChunker::GetChunkCount() {}

uint32 CFileChunker::GetChunkContext(size_t iChunk) {}

void CFileChunker::SetChunkContext(size_t iChunk, uint32 dwContext) {}

uint8 CFileChunker::GetChunkVersion(size_t iChunk) {}

void CFileChunker::SetChunkVersion(size_t iChunk, uint8 uiVersion) {}

void* CFileChunker::GetChunkData(size_t iChunk) {}

uintptr CFileChunker::GetChunkDataOffset(size_t iChunk) {}

bool CFileChunker::IsBusy() {}

uintptr CFileChunker::GetChunkSize(size_t iChunk) {}

uintptr CFileChunker::GetPaddedChunkSize(size_t iChunk) {
	uintptr chunkAlignment;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t alignment;
}

uintptr CFileChunker::GetSectorChunkSize(size_t iChunk, size_t sectorSize) {
	size_t alignment;
}

unsigned int CFileChunker::GetChunkAlignment(size_t iChunk) {}

void CFileChunker::SetChunkDescription(size_t iChunk, char *strDesc) {
	uint8 *pData;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

void CFileChunker::SetChunk(size_t uiChunk, void *lpData, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	void *lpChunkData;
	size_t index;
	size_t index;
}

void CFileChunker::SetChunkAlignment(size_t iChunk, unsigned int alignment) {
	int n;
	int8 res;
}

size_t CFileChunker::AddChunk(void *lpData, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {}

size_t CFileChunker::AddChunk(void *lpData, uintptr iSize, uint32 context, uint8 version, char *description, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {}

int32 CFileChunker::GetFileChunkDataSize(FILECHUNKIO *pFileIO) {}

int32 CFileChunker::GetFileChunkerVersion(FILECHUNKIO *pFileIO) {}

bool CFileChunker::ReadFileChunkData(FILECHUNKIO *pFileIO, CHUNKCOPYTYPE cctCopyType) {
	int32 uiVersion;
	FILECHUNKIO *pFileIO;
}

void CFileChunker::CloseChunks() {}

uint8 CFileChunker::GetIOStringSize(size_t uiChunk) {}

uintptr CFileChunker::CalcChunkIOSize(size_t uiChunk) {
	size_t bytes;
}

bool CFileChunker::FillChunkIOData(size_t uiChunk, void *lpDestMem) {
	char strDesc[256];
	size_t stringLength;
	CFileChunker *this;
	size_t uiChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	CFileChunker *this;
	size_t iChunk;
	size_t index;
	size_t index;
}

unsigned int CFileChunker::CalculateMaxChunkAlignment() {
	unsigned int n;
	unsigned int alignment;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	CFileChunker *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	unsigned int &__a;
	unsigned int &__b;
}

void CFileChunker::SetPadMemory(void *lpData, uintptr uiSize) {
	uint32 dwFiller;
	uint8_t *pbytFiller;
	uint8_t *pDataClear;
	uintptr uiMem;
	uint32 uiMaxDWORDSize;
}

void CFileChunker::SetChunkCommon(size_t uiChunk, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment) {
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> *this;
	int n;
	int8 res;
	size_t index;
	size_t index;
}

CLzw* CLzw::CLzw() {}

void CLzw::~CLzw(int __in_chrg) {}

uint32 CLzw::GetUnpackedSize(uint8 *p_src_first) {
	uint32 uiret;
}

uint32 CLzw::GetPackedSize(uint8 *p_src_first) {
	uint32 uiret;
}

SDataModule** SDataModule ** active_modules::FindEnd<SDataModule **>(SDataModule **pBegin, unsigned int nSize) {
	SDataModule **pEnd;
}

SDataModule** SDataModule ** active_modules::FindEnd<SDataModule **>(SDataModule **pBegin, unsigned int nSize) {
	SDataModule **pEnd;
}

CAutoPtr<IChunkDataModule,int>* hamster::CAutoPtr<IChunkDataModule, int> * remove_if<hamster::CAutoPtr<IChunkDataModule, int> *, IsModuleDoneYet>(CAutoPtr<IChunkDataModule,int> *__first, CAutoPtr<IChunkDataModule,int> *__last, IsModuleDoneYet __pred) {
	CAutoPtr<IChunkDataModule,int> *__last;
	CAutoPtr<IChunkDataModule,int> *__first;
	CAutoPtr<IChunkDataModule,int> *__last;
	CAutoPtr<IChunkDataModule,int> *__result;
}

void void hamster::SHamsterDelete::operator()<IFile>(IFile *pPointer) {
	ECageType eCage;
	IFile *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CChunkBuffer, IChunkBuffer>::Create() {}

void CAsyncChunkLoader::Reset() {}

void void set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >::erase<chunk_buffer::registration>(registration &t) {
	registration *i;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	registration *remove;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	registration *from;
	size_t size;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	registration &r;
	fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkDataModule,int>,16,ri::fuz_container_failure_policy> *this;
}

unsigned int* unsigned int * __lower_bound<unsigned int *, unsigned int, int>(unsigned int *__first, unsigned int *__last, unsigned int &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
}

SDataModule** SDataModule ** find<SDataModule **, SDataModule *>(SDataModule **__first, SDataModule **__last, SDataModule *&__val) {
	ptrdiff_t __trip_count;
}

registration* set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >::iterator set_facade::find<set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >, chunk_buffer::registration>(set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > &f, registration &t) {
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> *this;
	registration &t;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_FileChunker_Source_FileChunker.cppVwaaaa() {}
