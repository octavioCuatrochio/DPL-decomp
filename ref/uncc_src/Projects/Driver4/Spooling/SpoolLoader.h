// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_SPOOLLOADER_H
#define PROJECTS_DRIVER4_SPOOLING_SPOOLLOADER_H

typedef short unsigned int uint16_t;

struct IChunkDataCoordinator {
	__vtbl_ptr_type *$vf10187;
	
	IChunkDataCoordinator& operator=();
	IChunkDataCoordinator();
	IChunkDataCoordinator();
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID();
	/* vtable[2] */ virtual void CancelNominatedRelease();
	/* vtable[3] */ virtual void NowUnregisteringData();
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted();
	/* vtable[6] */ virtual void SetEntityPriority();
	/* vtable[7] */ virtual void ResetPreferredCycle();
};

typedef uint16_t SpooledEntryID;

struct CAutoPtr<IChunkBuffer,int> {
	IChunkBuffer *m_pPointer;
	
	CAutoPtr<IChunkBuffer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IChunkBuffer,int>& operator=();
	IChunkBuffer* operator->();
	IChunkBuffer* operator IChunkBuffer *();
	bool operator<();
};

struct less<short unsigned int> : binary_function<short unsigned int,short unsigned int,bool> {
	less<short unsigned int>& operator=();
	less();
	less();
	bool operator()();
};

typedef struct {
	uint16 m_entryID;
	uint16 m_chunkIndex;
	uint16 m_slotType;
} SSLP_Entry;

typedef struct {
	uint8 m_spoolType;
	uint8 m_pad;
	uint16 m_numEntries;
	uint32 m_totalPaddedMemoryBudgetInBytes;
	unsigned int m_bufferSizes[4];
	unsigned char m_numBuffers[4];
} SSLP_Header;

enum LoaderState {
	LoaderState_Uninitialised = 0,
	LoaderState_PackageLoading = 1,
	LoaderState_RegistrationInProgress = 2,
	LoaderState_ReadyForRequests = 3,
	LoaderState_UnregisteringPending = 4,
	LoaderState_ShuttingDownBuffers = 5,
	LoaderState_ShuttingDownPermanents = 6,
	LoaderState_ClosingPackage = 7,
	LoaderState_NumSpoolStates = 8
};

struct fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> {
private:
	a4 m_array[16];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<IChunkBuffer,int>& at();
	CAutoPtr<IChunkBuffer,int>& at();
	CAutoPtr<IChunkBuffer,int>& operator[]();
	CAutoPtr<IChunkBuffer,int>& operator[]();
	CAutoPtr<IChunkBuffer,int>* begin();
	CAutoPtr<IChunkBuffer,int>* begin();
	CAutoPtr<IChunkBuffer,int>* end();
	CAutoPtr<IChunkBuffer,int>* end();
	reverse_iterator<hamster::CAutoPtr<IChunkBuffer,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<IChunkBuffer,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<IChunkBuffer,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<IChunkBuffer,int> *> rend();
	CAutoPtr<IChunkBuffer,int>& front();
	CAutoPtr<IChunkBuffer,int>& front();
	CAutoPtr<IChunkBuffer,int>& back();
	CAutoPtr<IChunkBuffer,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<IChunkBuffer,int>* erase();
	CAutoPtr<IChunkBuffer,int>* erase();
	void clear();
	CAutoPtr<IChunkBuffer,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<IChunkBuffer,int>* typed_array();
	CAutoPtr<IChunkBuffer,int>* typed_array();
	CAutoPtr<IChunkBuffer,int>* indexed_pointer();
	CAutoPtr<IChunkBuffer,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > {
	SpooledEntryID first;
	CAutoPtr<IChunkBuffer,int> second;
};

struct fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& front();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& front();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& back();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> m_list;
	less<short unsigned int> m_compare;
	
public:
	fixed_map(fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	CAutoPtr<IChunkBuffer,int>& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<short unsigned int> key_comp();
	value_compare value_comp();
};

struct fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& front();
	pair<const short unsigned int,short unsigned int>& back();
	pair<const short unsigned int,short unsigned int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> m_list;
	less<short unsigned int> m_compare;
	
public:
	fixed_map(fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	SpooledEntryID& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<short unsigned int> key_comp();
	value_compare value_comp();
};

struct CAutoPtr<IChunkDataCoordinator,int> {
	IChunkDataCoordinator *m_pPointer;
	
	CAutoPtr<IChunkDataCoordinator,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IChunkDataCoordinator,int>& operator=();
	IChunkDataCoordinator* operator->();
	IChunkDataCoordinator* operator IChunkDataCoordinator *();
	bool operator<();
};

struct SpoolLoader : IChunkDataReceiverTemplate<IChunkDataModule> {
private:
	bool m_fileopen;
	LoaderState m_state;
	CFileChunker m_fileChunker;
	CAutoPtr<IChunkBuffer,int> m_permanentBuffer;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> m_buffers;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> m_availableBuffers[2];
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> m_in_use_buffers;
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> m_pendingReleaseBuffers;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> m_loading_entryIDs;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> m_loaded_entryIDs;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> m_pending_replace_entryIDs;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> m_pending_replace_refs;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> m_unregistering_refs;
	CAutoPtr<IChunkDataCoordinator,int> m_chunkDataCoordinator;
	uint32 m_permanentBufferSize;
	SSLP_Header *m_sslp_header;
	SSLP_Entry *m_sslp_entries;
	SpooledPackageType m_package_type;
	
public:
	SpoolLoader& operator=();
	SpoolLoader(int __in_chrg);
	SpoolLoader();
	/* vtable[1] */ virtual SpoolLoader(SpoolLoader*, int, void);
	void Initialise(char *filename, SpooledPackageType package);
	void Release();
	bool DoneYet();
	void Step();
	void StartLoading(SpooledEntryID entryID, CAutoPtr<IChunkBuffer,int> buffer, ESpoolPriority priority, float ttn);
	CAutoPtr<IChunkBuffer,int> GetSpoolSwapBuffer(SpooledEntryID pendingLoadEntryID);
	CAutoPtr<IChunkBuffer,int> GetNominatedSwapBuffer(uint16_t entryID, uint16_t beingReleasedEntryID, uint8_t slot_type);
	CAutoPtr<IChunkBuffer,int> GetFreshBuffer(SpooledEntryID pendingLoadEntryID, uint8_t slot_type);
	void CheckNoOtherSwapInInProgress(SpooledEntryID entryID, SpooledEntryID beingReleasedEntryID);
	bool GetSwapBufferLock(SpooledEntryID pendingLoadEntryID);
	SpooledEntryID GetSwapBufferNominatedEntryID(SpooledEntryID pendingLoadEntryID);
	void RemoveAnySwapBufferLock(SpooledEntryID pendingLoadEntryID);
	bool ReleaseSwapBuffer(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID pendingLoadEntryID, SpooledEntryID pendingReplaceEntryID);
	void ReleaseFreshBuffer(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID entryID);
	void TakeOverBufferRelease(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID pendingReleaseEntryID);
	bool IsSwapReferenced(SpooledEntryID pendingLoadEntryID);
	bool IsUnregistering(SpooledEntryID pendingLoadEntryID);
	bool IsSlotUnregistering(SpooledEntryID unloadingEntryID);
	void UpdateAllocatedSpoolBuffer(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID entryID);
	void RegistrationCompleted(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID entryID);
	void SetChunkDataCoordinator(CAutoPtr<IChunkDataCoordinator,int> coordinator);
	CAutoPtr<IChunkDataCoordinator,int> GetChunkDataCoordinator();
	int ReleaseBuffer(SpooledEntryID entryID);
	void ReleaseAllEntities();
	bool IsValidEntryID(SpooledEntryID entryID);
	bool IsReadyForRequests();
	bool IsInitialised();
	bool IsAllocatedBuffer(SpooledEntryID entryID);
	size_t GetNumSlots(size_t slotType);
	size_t GetNumAvailableSlots(size_t slotType);
	float GetTTL(uint8_t num_loads, size_t slotType);
	bool IsEntityLoading(SpooledEntryID entryID);
	bool IsEntityLoaded(SpooledEntryID entryID);
	bool IsEntityPendingRelease(SpooledEntryID pendingReleaseEntryID);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	uint8_t GetSlotType(SpooledEntryID entryID);
private:
	void InitialiseBuffers();
	size_t GetChunkIndex(SpooledEntryID entryID);
	bool ReleasePending();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> *data;
};

extern char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
extern __wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
extern __vtbl_ptr_type SpoolLoader::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type SpoolLoader virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void SpoolLoader::~SpoolLoader(int __in_chrg);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
SpooledEntryID& fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::operator[](SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
CAutoPtr<IChunkBuffer,int>& fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::operator[](SpooledEntryID &key);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &val);
void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolLoader.cppg7aaaa();

#endif // PROJECTS_DRIVER4_SPOOLING_SPOOLLOADER_H
