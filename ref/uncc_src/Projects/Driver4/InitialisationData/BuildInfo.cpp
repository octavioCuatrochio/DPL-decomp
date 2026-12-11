// STATUS: NOT STARTED

#include "BuildInfo.h"

struct SBuildInfo {
	char m_filename[2048];
	char m_buildInfo[2048];
};

struct fixed_node<CBuildInfo::SBuildInfo,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SBuildInfo value;
};

struct fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[12312];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SBuildInfo& get_node_value(/* parameters unknown */);
	static SBuildInfo& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<CBuildInfo::SBuildInfo,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<CBuildInfo::SBuildInfo,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SBuildInfo& front();
	SBuildInfo& front();
	SBuildInfo& back();
	SBuildInfo& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CBuildInfo {
private:
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> m_buildInfo;
	
public:
	CBuildInfo& operator=();
	CBuildInfo();
	CBuildInfo();
	CBuildInfo(CBuildInfo*, int, void);
	bool CheckForBuildInfoChunk(char *filename, CFileChunker &fileChunk);
	void ClearBuildInfoData();
	void DumpBuildInfo();
	char* GetBuildInfo(char *filename);
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SBuildInfo& operator*();
	SBuildInfo* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SBuildInfo& operator*();
	SBuildInfo* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

CBuildInfo g_buildInfo;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CBuildInfo::CheckForBuildInfoChunk(char *filename, CFileChunker &fileChunk) {
	bool foundChunk;
	uint nNumChunks;
	uint i;
	uint32 realChunkSize;
	uint32 chunkSize;
	char *chunkData;
	SBuildInfo info;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
}

void CBuildInfo::ClearBuildInfoData() {
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void CBuildInfo::DumpBuildInfo() {
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

fixed_list_node_pointers* fuz::fixed_node_allocator<CBuildInfo::SBuildInfo, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(SBuildInfo &val) {
	fixed_node<CBuildInfo::SBuildInfo,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CBuildInfo::SBuildInfo,fuz::fixed_list_node_pointers> *to;
	SBuildInfo &from;
	void *place;
	SBuildInfo &val;
	fixed_node<CBuildInfo::SBuildInfo,fuz::fixed_list_node_pointers> *to;
	SBuildInfo &from;
	void *place;
	SBuildInfo &val;
}

char* CBuildInfo::GetBuildInfo(char *filename) {
	char *pInfo;
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<CBuildInfo::SBuildInfo,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
	fixed_list<CBuildInfo::SBuildInfo,12,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_InitialisationData_BuildInfo.cppxFaaaa() {}
