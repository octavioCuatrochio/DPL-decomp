// STATUS: NOT STARTED

#include "CitySpoolBuffer.h"

// warning: multiple differing types with the same name (size not equal)
union dummy_u {
	char data[8];
	a4 aligner_;
};

struct aligned_storage<file_chunker::CChunk> {
private:
	dummy_u dummy_;
	
public:
	aligned_storage<file_chunker::CChunk>& operator=();
	aligned_storage();
	aligned_storage();
	void* address();
	void* address();
};

struct optional_base<file_chunker::CChunk> : optional_tag {
private:
	bool m_initialized;
	aligned_storage<file_chunker::CChunk> m_storage;
	
public:
	optional_base<file_chunker::CChunk>& operator=();
protected:
	optional_base();
	optional_base();
	optional_base();
	optional_base();
	optional_base(optional_base<file_chunker::CChunk>*, int, void);
	void assign();
	void assign();
	void assign();
public:
	void reset();
	void reset();
	CChunk* get_ptr();
	CChunk* get_ptr();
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
	CChunk& get_impl();
	CChunk& get_impl();
	CChunk* get_ptr_impl();
	CChunk* get_ptr_impl();
private:
	CChunk* get_object();
	CChunk* get_object();
	CChunk& dereference();
	CChunk& dereference();
	CChunk& dereference();
	CChunk& dereference();
	void destroy_impl();
	void destroy_impl();
	CChunk* cast_ptr();
	CChunk* cast_ptr();
};

struct optional<file_chunker::CChunk> : optional_base<file_chunker::CChunk> {
	optional();
	optional();
	optional();
	optional();
	optional(optional<file_chunker::CChunk>*, int, void);
	optional<file_chunker::CChunk>& operator=();
	optional<file_chunker::CChunk>& operator=();
	optional<file_chunker::CChunk>& operator=();
	CChunk& get();
	CChunk& get();
	CChunk* operator->();
	CChunk* operator->();
	CChunk& operator*();
	CChunk& operator*();
	struct {
		short int __delta;
		short int __index;
		union {
			bool (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} operator bool (boost::optional_detail::optional_base<file_chunker::CChunk>::*)();
	bool operator!();
};

bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CitySpoolBuffer::RegisterData(int nIndex) {
	ESpoolType actualSpoolType;
	optional<file_chunker::CChunk> chunk;
	CAutoPtr<IChunkBuffer,int> *this;
	CAutoPtr<IChunkBuffer,int> *this;
}

optional<file_chunker::CChunk> CitySpoolBuffer::RegisterRegion(int nIndex) {
	SRegionIndex_ChunkIndexLookup *pResult;
	uint32 nNumberOfRegions;
	SRegionIndex_ChunkIndexLookup *pLookup;
	uint32 i;
	optional<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
	optional<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
}

optional<file_chunker::CChunk> CitySpoolBuffer::RegisterInterior(int nIndex) {
	SInteriorIndex_ChunkIndexLookup *pResult;
	uint32 nNumberOfInteriors;
	SInteriorIndex_ChunkIndexLookup *pLookup;
	uint32 i;
	optional<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
	optional<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
}

bool CitySpoolBuffer::AreYouDoneYet_Implementation(bool bRemove) {
	bool bDone;
	CAutoPtr<IChunkBuffer,int> *this;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	CitySpoolBuffer **from;
	size_t size;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
}

CitySpoolBuffer* CitySpoolBuffer::CitySpoolBuffer(ESpoolType eSpoolType, CAutoPtr<IChunkBuffer,int> piChunkBuffer, CAutoPtr<CitySpoolLoader,int> pCitySpoolLoader, uint32 nContainerID, bool lockedBuffer) {}

bool CitySpoolBuffer::AreYouDoneYet_CityLoaderOnlyFunction() {}

uint32 CitySpoolBuffer::GetContainerID() {}

ESpoolType CitySpoolBuffer::GetSpoolType() {}

CAutoPtr<const IChunkBuffer,int> CitySpoolBuffer::GetChunkBuffer() {}

bool boost::optional_detail::optional_base<file_chunker::CChunk>::is_initialized() {}

void CitySpoolBuffer::Activate() {}

void CitySpoolBuffer::Deactivate() {}

void CitySpoolBuffer::UnregisterData() {
	CAutoPtr<IChunkBuffer,int> *this;
}

bool CitySpoolBuffer::AreYouDoneYet() {}

int CitySpoolBuffer::LockBuffer() {}

int CitySpoolBuffer::UnlockBuffer() {}

bool CitySpoolBuffer::IsBufferLocked() {}

void* CitySpoolBuffer::GetData() {
	CAutoPtr<IChunkBuffer,int> *this;
}

optional<file_chunker::CChunk> CitySpoolBuffer::RegisterSuperRegion(int nIndex) {
	optional<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
	optional<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
	optional_base<file_chunker::CChunk> *this;
}

void CitySpoolBuffer::Busy(EBusy eBusy) {
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CitySpoolBuffer *,32,ri::fuz_container_failure_policy> *this;
}

CitySpoolBuffer** CitySpoolBuffer ** find<CitySpoolBuffer **, CitySpoolBuffer *>(CitySpoolBuffer **__first, CitySpoolBuffer **__last, CitySpoolBuffer *&__val) {
	ptrdiff_t __trip_count;
}
