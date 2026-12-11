// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_CITYSPOOLLOADER_H
#define PROJECTS_DRIVER4_SPOOLING_CITYSPOOLLOADER_H

struct SChunkIndexLookupHeader {
	uint32 nNumRegionsPresent_m;
	uint32 nNumSuperRegionsPresent_m;
	uint32 nNumInteriorsPresent_m;
};

struct SRegionIndex_ChunkIndexLookup {
	uint32 nIndex_m;
	int32 nChunkIndex_m;
};

struct SInteriorIndex_ChunkIndexLookup {
	uint32 nIndex_m;
	int32 nChunkIndex_m;
};

struct SSuperRegionIndex_ChunkIndexLookup {
	int32 nChunkIndex_m;
};

struct CAutoPtr<CitySpoolBuffer,int> {
	CitySpoolBuffer *m_pPointer;
	
	CAutoPtr<CitySpoolBuffer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CitySpoolBuffer,int>& operator=();
	CitySpoolBuffer* operator->();
	CitySpoolBuffer* operator CitySpoolBuffer *();
	bool operator<();
};

struct fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[288];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CitySpoolBuffer& get_node_value(/* parameters unknown */);
	static CitySpoolBuffer& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CitySpoolBuffer,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CitySpoolBuffer,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CitySpoolBuffer& front();
	CitySpoolBuffer& front();
	CitySpoolBuffer& back();
	CitySpoolBuffer& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct set_facade<CitySpoolBuffer,CitySpoolBuffer::policy,fuz::fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> > {
	fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> c_;
	
	set_facade<CitySpoolBuffer,CitySpoolBuffer::policy,fuz::fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> >& operator=();
	set_facade();
	set_facade();
	set_facade(set_facade<CitySpoolBuffer,CitySpoolBuffer::policy,fuz::fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> >*, int, void);
	bool empty();
	size_t size();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CitySpoolBuffer& front();
	CitySpoolBuffer& front();
	CitySpoolBuffer& back();
	CitySpoolBuffer& back();
	fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy>& base();
	CitySpoolBuffer& operator[]();
	CitySpoolBuffer& operator[]();
	void clear();
};

struct fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CitySpoolBuffer*& at();
	CitySpoolBuffer*& at();
	CitySpoolBuffer*& operator[]();
	CitySpoolBuffer*& operator[]();
	CitySpoolBuffer** begin();
	CitySpoolBuffer** begin();
	CitySpoolBuffer** end();
	CitySpoolBuffer** end();
	reverse_iterator<CitySpoolBuffer **> rbegin();
	reverse_iterator<CitySpoolBuffer *const *> rbegin();
	reverse_iterator<CitySpoolBuffer **> rend();
	reverse_iterator<CitySpoolBuffer *const *> rend();
	CitySpoolBuffer*& front();
	CitySpoolBuffer*& front();
	CitySpoolBuffer*& back();
	CitySpoolBuffer*& back();
	void push_back();
	void pop_back();
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CitySpoolBuffer** erase();
	CitySpoolBuffer** erase();
	void clear();
	CitySpoolBuffer** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CitySpoolBuffer** typed_array();
	CitySpoolBuffer** typed_array();
	CitySpoolBuffer** indexed_pointer();
	CitySpoolBuffer** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CitySpoolLoader {
private:
	CFileChunker m_cityFileChunker;
	SSuperRegionIndex_ChunkIndexLookup *m_pSuperRegionIndexLookup;
	SRegionIndex_ChunkIndexLookup *m_pRegionIndexLookup;
	SInteriorIndex_ChunkIndexLookup *m_pInteriorIndexLookup;
	SChunkIndexLookupHeader *m_pIndexLookupHeader;
	FILECHUNKIO *m_cityIndexLookupChunk;
	uint m_nRegionBufferSize;
	uint m_nSuperRegionBufferSize;
	uint m_nGlobalRegionBufferSize;
	uint m_nExternalRoomBufferSize;
	uint m_nSpooledVehicleBufferSize;
	CAutoPtr<SpoolDataFactory,int> m_spoolDataFactory;
	set_facade<CitySpoolBuffer,CitySpoolBuffer::policy,fuz::fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> > m_buffers;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> m_vBusyBuffers;
	
public:
	CitySpoolLoader& operator=();
	CitySpoolLoader();
	CitySpoolLoader();
	CitySpoolLoader(CitySpoolLoader*, int, void);
	void Initialise(SSpoolDataHeader **ppSuperRegionIndexData);
	void Release(SSpoolDataHeader **ppSuperRegionIndexData);
	CAutoPtr<CitySpoolBuffer,int> CreateBuffer(ESpoolType eSpoolType, uint32 nSize);
	void DeleteBuffer(CAutoPtr<CitySpoolBuffer,int> &rpiBuffer);
	uint32 GetNumRegions();
	uint32 GetNumSuperRegions();
	bool AreYouDoneYet();
	uint GetRegionSize();
	uint GetSuperRegionSize();
	uint GetExternalRoomSize();
	uint GetGlobalRegionSize();
	bool SetMissionFilename();
private:
	void ProcessIndexChunk(SSpoolDataHeader **ppSpoolDataHeader);
};

struct SSpoolDataHeader {
	uint32 nNumSuperRegions;
	uint32 nNumRegions;
	float fRegionSize;
	union {
		uint32 nDataOffset;
		uint8 *pRegionData;
	};
	uint32 nHeaderVersion;
	uint32 nInteriors;
	union {
		uint32 nInteriorsMapOffset;
		float *pInteriorsMap;
	};
	uint32 nCityBudgetInBytes;
	uint8 nSuperRegionSlots;
	uint8 nRegionSlots;
	uint8 nExternallyVisibleInteriorSlots;
	uint8 nPad0;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CitySpoolBuffer,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CitySpoolBuffer& operator*();
	CitySpoolBuffer* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CitySpoolBuffer& operator*();
	CitySpoolBuffer* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern CSingleton<CitySpoolLoader,ESingletonType_CitySpoolLoader,ECageType_End> singleton_CitySpoolLoader;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

fixed_list_iterator<fuz::fixed_node_allocator<CitySpoolBuffer,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > set_facade::set_facade<CitySpoolBuffer, CitySpoolBuffer::policy, fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy> >::iterator set_facade::find<set_facade::set_facade<CitySpoolBuffer, CitySpoolBuffer::policy, fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy> >, hamster::CAutoPtr<CitySpoolBuffer, int> >(set_facade<CitySpoolBuffer,CitySpoolBuffer::policy,fuz::fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> > &f, CAutoPtr<CitySpoolBuffer,int> &t);
CitySpoolBuffer** CitySpoolBuffer ** find_if<CitySpoolBuffer **, boost::_mfi::mf0<bool, CitySpoolBuffer> >(CitySpoolBuffer **__first, CitySpoolBuffer **__last, mf0<bool,CitySpoolBuffer> __pred);
fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy>* fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy>::fixed_list(fixed_list<CitySpoolBuffer,32,ri::fuz_container_failure_policy> &rhs);
mf0<bool,CitySpoolBuffer> boost::_mfi::mf0<bool, CitySpoolBuffer> boost::mem_fn<bool, CitySpoolBuffer>(struct {
	short int __delta;
	short int __index;
	union {
		bool (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} f);
CitySpoolBuffer** CitySpoolBuffer ** remove_if<CitySpoolBuffer **, boost::_mfi::mf0<bool, CitySpoolBuffer> >(CitySpoolBuffer **__first, CitySpoolBuffer **__last, mf0<bool,CitySpoolBuffer> __pred);
creator_function_return_type hamster::CHamsterObjectCreator<CitySpoolLoader, CitySpoolLoader>::Create();
void void set_facade::set_facade<CitySpoolBuffer, CitySpoolBuffer::policy, fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy> >::insert<CitySpoolBuffer>(CitySpoolBuffer &t);
void _GLOBAL_$I$z__Projects_Driver4_Spooling_CitySpoolLoader.cppu7aaaa();

#endif // PROJECTS_DRIVER4_SPOOLING_CITYSPOOLLOADER_H
