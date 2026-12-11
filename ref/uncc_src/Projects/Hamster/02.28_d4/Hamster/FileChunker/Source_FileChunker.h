// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_FILECHUNKER_SOURCE_FILECHUNKER_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_FILECHUNKER_SOURCE_FILECHUNKER_H

typedef unsigned int size_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef uint8_t uint8;

struct SDataModule {
};

typedef uint32_t uintptr_t;
typedef uintptr_t uintptr;
typedef int32 RI_HFILE;

enum CHUNKCOPYTYPE {
	CCT_COPY = 0,
	CCT_REFERENCE = 1,
	CCT_ADOPT = 2
};

struct CHUNKHEADER {
private:
	uint32 m_uiContext;
	uint32 m_uiOffset;
	uint8 m_uiChunkVersion;
	uint8 m_uiDescStringSize;
	uint8 m_uiAlignment;
	uint8 m_uiCopyType;
	uint32 m_uiDataSize;
	
public:
	CHUNKHEADER& operator=();
	CHUNKHEADER();
	CHUNKHEADER();
	void SetDataSize();
	uintptr GetDataSize();
	void SetContext();
	uint32 GetContext();
	void SetDataOffset();
	uintptr GetDataOffset();
	void SetVersion();
	uint8 GetVersion();
	void SetStringSize();
	uint8 GetStringSize();
	void SetCopyType();
	CHUNKCOPYTYPE GetCopyType();
	void SetAlignment(uint32 uiAlignment);
	uint32 GetAlignment();
private:
	static uint8 ilog2(/* parameters unknown */);
	static int isPow2(/* parameters unknown */);
};

struct CAsyncChunkLoader {
private:
	uint32 m_uiStage;
	RI_HFILE m_iFileHandle;
	uint32 m_uiReadSize;
	void *m_pDestData;
	
public:
	CAsyncChunkLoader& operator=();
	CAsyncChunkLoader();
private:
	CAsyncChunkLoader();
	CAsyncChunkLoader(CAsyncChunkLoader*, int, void);
	void SeekAndLoad(RI_HFILE iFileHandle, uint32 uiFileOffset, uint32 uiReadSize, void *lpDataOUT);
	bool IsBusy();
	void Reset();
};

struct FILECHUNKIO {
	uint32 uiFileChunkID;
	uint32 uiStructSize;
	uint32 iChunkCount;
	uint32 uiFileChunkVer;
	CHUNKHEADER chHeaders[1];
};

struct fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1520];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CHUNKHEADER& at();
	CHUNKHEADER& at();
	CHUNKHEADER& operator[]();
	CHUNKHEADER& operator[]();
	CHUNKHEADER* begin();
	CHUNKHEADER* begin();
	CHUNKHEADER* end();
	CHUNKHEADER* end();
	reverse_iterator<CHUNKHEADER *> rbegin();
	reverse_iterator<const CHUNKHEADER *> rbegin();
	reverse_iterator<CHUNKHEADER *> rend();
	reverse_iterator<const CHUNKHEADER *> rend();
	CHUNKHEADER& front();
	CHUNKHEADER& front();
	CHUNKHEADER& back();
	CHUNKHEADER& back();
	void push_back();
	void pop_back();
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CHUNKHEADER* erase();
	CHUNKHEADER* erase();
	void clear();
	CHUNKHEADER* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CHUNKHEADER* typed_array();
	CHUNKHEADER* typed_array();
	CHUNKHEADER* indexed_pointer();
	CHUNKHEADER* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<void *,380,ri::fuz_container_failure_policy> {
private:
	a4 m_array[380];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<void *,380,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	void*& at();
	void*& at();
	void*& operator[]();
	void*& operator[]();
	void** begin();
	void** begin();
	void** end();
	void** end();
	reverse_iterator<void **> rbegin();
	reverse_iterator<void *const *> rbegin();
	reverse_iterator<void **> rend();
	reverse_iterator<void *const *> rend();
	void*& front();
	void*& front();
	void*& back();
	void*& back();
	void push_back();
	void pop_back();
	fixed_vector<void *,380,ri::fuz_container_failure_policy>& operator=();
	void assign();
	void** erase();
	void** erase();
	void clear();
	void** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	void** typed_array();
	void** typed_array();
	void** indexed_pointer();
	void** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CFileChunker {
private:
	fixed_vector<CHUNKHEADER,380,ri::fuz_container_failure_policy> m_achChunks;
	fixed_vector<void *,380,ri::fuz_container_failure_policy> m_apChunkData;
	RI_HFILE m_iFile;
	bool m_bCompressed;
	CAsyncChunkLoader m_AsyncLoader;
public:
	__vtbl_ptr_type *$vf7604;
	
	CFileChunker& operator=(CFileChunker &_ctor_arg);
	CFileChunker();
	CFileChunker();
	/* vtable[1] */ virtual CFileChunker(CFileChunker*, int, void);
	void Release();
	bool OpenChunks(char *strFilename);
	void* GetChunkData(size_t iChunk);
	void CloseChunks();
	bool IsBusy();
	bool IsUsingOpenChunks();
	bool IsCompressed();
	void GetChunkDescription(size_t iChunk, char *strDesc);
	void* GetChunkData();
	uint32 GetChunkContext(size_t iChunk);
	uint8 GetChunkVersion(size_t iChunk);
	size_t GetChunkCount();
	uintptr GetChunkSize(size_t iChunk);
	uintptr GetPaddedChunkSize(size_t iChunk);
	uintptr GetSectorChunkSize(size_t iChunk, size_t sectorSize);
	unsigned int GetChunkAlignment(size_t iChunk);
	size_t AddChunk(void *lpData, uintptr iSize, uint32 context, uint8 version, char *description, CHUNKCOPYTYPE cctCopyType, uint32 alignment);
	size_t AddChunk();
	size_t AddChunk();
	size_t AddChunk();
	void SetChunkDescription(size_t iChunk, char *strDesc);
	void SetChunkContext(size_t iChunk, uint32 dwContext);
	void SetChunkVersion(size_t iChunk, uint8 uiVersion);
	void SetChunk(size_t uiChunk, void *lpData, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment);
	void SetChunk();
	void SetChunkAlignment(size_t iChunk, unsigned int alignment);
	FILECHUNKIO* GetFileChunkData();
	uintptr CalculateFileChunkDataSize();
	unsigned int CalculateMaxChunkAlignment();
	uintptr GetChunkDataOffset(size_t iChunk);
	void ClearStrings();
	bool LoadChunks(char *strFilename);
	bool SaveChunks(char *strFilename);
	bool SaveCompressedChunks(char *strFilename);
	static int32 GetFileChunkDataSize(/* parameters unknown */);
	static int32 GetFileChunkerVersion(/* parameters unknown */);
	static int32 GetFileChunkerVersion(/* parameters unknown */);
	bool ReadFileChunkData(FILECHUNKIO *pFileIO, CHUNKCOPYTYPE cctCopyType);
private:
	void ExtractCompressedDescription(size_t uiChunk, char *strDesc);
	void SetPadMemory(void *lpData, uintptr uiSize);
	uint8 GetIOStringSize(size_t uiChunk);
	uintptr CalcChunkIOSize(size_t uiChunk);
	bool FillChunkIOData(size_t uiChunk, void *lpDestMem);
	uintptr GetFileIOHeaderSize();
	bool BuildFileIOHeader(void *lpDestMem);
	void ReleaseChunkData(size_t uiChunk);
	bool ReadFileChunkData1();
	bool ReadFileChunkData2();
	bool ReadFileChunkData3(FILECHUNKIO *pFileIO, CHUNKCOPYTYPE cctCopyType);
	void SetChunkCommon(size_t uiChunk, uintptr iSize, CHUNKCOPYTYPE cctCopyType, uint32 alignment);
};

struct IFile : IInterface {
	IFile& operator=();
	IFile();
	IFile();
	/* vtable[1] */ virtual IFile(IFile*, int, void);
	/* vtable[2] */ virtual bool Open();
	/* vtable[3] */ virtual bool Close();
	/* vtable[4] */ virtual bool Read();
	/* vtable[5] */ virtual int32 Seek();
	/* vtable[6] */ virtual int32 GetSize();
	/* vtable[7] */ virtual bool HasIOCompleted();
};

struct IChunkMemoryPool : IInterface {
	IChunkMemoryPool& operator=();
	IChunkMemoryPool();
	IChunkMemoryPool();
	/* vtable[1] */ virtual IChunkMemoryPool(IChunkMemoryPool*, int, void);
	/* vtable[2] */ virtual void* mymalloc();
	/* vtable[3] */ virtual void myfree();
};

extern CGrandioseFileWrapper *CGrandioseFileWrapper::pThis;
extern __vtbl_ptr_type CChunkBuffer virtual table[14];
extern __vtbl_ptr_type CFileChunker virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CChunkBuffer,EFactoryType_ChunkBuffer,ECageType_End> factory_chunkBuffer;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CChunkBuffer::~CChunkBuffer(int __in_chrg);
void fileClose(RI_HFILE iHandle);
CAutoPtr<IChunkDataModule,int>* hamster::CAutoPtr<IChunkDataModule, int> * find_if<hamster::CAutoPtr<IChunkDataModule, int> *, IsModuleDoneYet>(CAutoPtr<IChunkDataModule,int> *__first, CAutoPtr<IChunkDataModule,int> *__last, IsModuleDoneYet __pred);
registration* chunk_buffer::registration * find_if<chunk_buffer::registration *, set_facade::find_predicate<chunk_buffer::registration_policy, chunk_buffer::registration> >(registration *__first, registration *__last, find_predicate<chunk_buffer::registration_policy,chunk_buffer::registration> __pred);
void active_modules::Initialise(SDataModule **pBegin, unsigned int nSize);
void active_modules::Insert(SDataModule *val, SDataModule **begin, SDataModule **end, unsigned int index, unsigned int *indices_begin);
void active_modules::Erase(SDataModule *val, SDataModule **begin, SDataModule **end, unsigned int *indices_begin);
void OutputRegistrationLog();
void* NChunkMemoryManagement::myMalloc(uint32 nAlloc);
void NChunkMemoryManagement::myFree(void *pData);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const unsigned int,chunk_buffer::SManagerAndModule>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned int, chunk_buffer::SManagerAndModule, 16, less<unsigned int>, ri::fuz_container_failure_policy>::equal_range(uint32 &key);
registration chunk_buffer::registration chunk_buffer::registration_policy::pre_insert<set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> > >(register_parameters &r);
registration* fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy>::insert(registration *at, registration &val);
SManagerAndModule& fuz::fixed_map<unsigned int, chunk_buffer::SManagerAndModule, 16, less<unsigned int>, ri::fuz_container_failure_policy>::operator[](uint32 &key);
RI_HFILE fileOpen(char *strFilename, int32 iAccess);
void fileRead(RI_HFILE iHandle, void *lpData, int32 iSize);
void fileWrite(RI_HFILE iHandle, void *lpData, int32 iSize);
int32 fileSize(RI_HFILE iHandle);
int32 fileSeek(RI_HFILE iHandle, uint32 uiOffsetFromStart);
bool fileIsBusy(RI_HFILE iHandle);
uint32 fileGetSectorSize();
void WaitForFileIO(RI_HFILE uiHandle);
void CFileChunker::~CFileChunker(int __in_chrg);
void CLzw::~CLzw(int __in_chrg);
SDataModule** SDataModule ** active_modules::FindEnd<SDataModule **>(SDataModule **pBegin, unsigned int nSize);
SDataModule** SDataModule ** active_modules::FindEnd<SDataModule **>(SDataModule **pBegin, unsigned int nSize);
CAutoPtr<IChunkDataModule,int>* hamster::CAutoPtr<IChunkDataModule, int> * remove_if<hamster::CAutoPtr<IChunkDataModule, int> *, IsModuleDoneYet>(CAutoPtr<IChunkDataModule,int> *__first, CAutoPtr<IChunkDataModule,int> *__last, IsModuleDoneYet __pred);
void void hamster::SHamsterDelete::operator()<IFile>(IFile *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CChunkBuffer, IChunkBuffer>::Create();
void void set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >::erase<chunk_buffer::registration>(registration &t);
unsigned int* unsigned int * __lower_bound<unsigned int *, unsigned int, int>(unsigned int *__first, unsigned int *__last, unsigned int &__val);
SDataModule** SDataModule ** find<SDataModule **, SDataModule *>(SDataModule **__first, SDataModule **__last, SDataModule *&__val);
registration* set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >::iterator set_facade::find<set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >, chunk_buffer::registration>(set_facade<chunk_buffer::registration,chunk_buffer::registration_policy,fuz::fixed_vector<chunk_buffer::registration,16,ri::fuz_container_failure_policy> > &f, registration &t);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_FileChunker_Source_FileChunker.cppVwaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_FILECHUNKER_SOURCE_FILECHUNKER_H
