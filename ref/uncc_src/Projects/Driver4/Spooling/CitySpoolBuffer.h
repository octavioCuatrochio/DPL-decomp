// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_CITYSPOOLBUFFER_H
#define PROJECTS_DRIVER4_SPOOLING_CITYSPOOLBUFFER_H

enum ESpoolType {
	ESpoolType_SuperRegion = 0,
	ESpoolType_Region = 1,
	ESpoolType_Vehicle = 2,
	ESpoolType_Interior = 3,
	ESpoolType_Mission = 4,
	ESpoolType_Unified = 5,
	ESpoolType_Num = 6,
	ESpoolType_Undefined = 7
};

enum EBusy {
	Idle = 0,
	Register = 1,
	Unregister = 2
};

struct CAutoPtr<CitySpoolLoader,int> {
	CitySpoolLoader *m_pPointer;
	
	CAutoPtr<CitySpoolLoader,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CitySpoolLoader,int>& operator=();
	CitySpoolLoader* operator->();
	CitySpoolLoader* operator CitySpoolLoader *();
	bool operator<();
};

struct CitySpoolBuffer {
	static uint32 DONT_FORCE_CONTAINER_ID;
private:
	CAutoPtr<IChunkBuffer,int> m_piChunkBuffer;
	ESpoolType m_eSpoolType;
	unsigned int m_nSize;
	CAutoPtr<CitySpoolLoader,int> m_pCitySpoolLoader;
	uint32 m_nContainerID;
	EBusy m_eBusy;
	bool m_lockedBuffer;
	
public:
	CitySpoolBuffer& operator=();
	CitySpoolBuffer(ESpoolType eSpoolType, CAutoPtr<IChunkBuffer,int> piChunkBuffer, CAutoPtr<CitySpoolLoader,int> pCitySpoolLoader, uint32 nContainerID, bool lockedBuffer);
	CitySpoolBuffer();
	bool AreYouDoneYet_CityLoaderOnlyFunction();
	uint32 GetContainerID();
	ESpoolType GetSpoolType();
	CAutoPtr<const IChunkBuffer,int> GetChunkBuffer();
	bool RegisterData(int nIndex);
	void Activate();
	void Deactivate();
	void UnregisterData();
	bool AreYouDoneYet();
	int LockBuffer();
	int UnlockBuffer();
	bool IsBufferLocked();
	void* GetData();
private:
	optional<file_chunker::CChunk> RegisterSuperRegion(int nIndex);
	optional<file_chunker::CChunk> RegisterRegion(int nIndex);
	optional<file_chunker::CChunk> RegisterInterior(int nIndex);
	optional<file_chunker::CChunk> RegisterMission();
	bool AreYouDoneYet_Implementation(bool bRemove);
	void Busy(EBusy eBusy);
};

struct optional_tag {
};

struct CAutoPtr<const IChunkBuffer,int> {
	IChunkBuffer *m_pPointer;
	
	CAutoPtr<const IChunkBuffer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IChunkBuffer,int>& operator=();
	IChunkBuffer* operator->();
	IChunkBuffer* operator IChunkBuffer *();
	bool operator<();
};

extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

bool boost::optional_detail::optional_base<file_chunker::CChunk>::is_initialized();
CitySpoolBuffer** CitySpoolBuffer ** find<CitySpoolBuffer **, CitySpoolBuffer *>(CitySpoolBuffer **__first, CitySpoolBuffer **__last, CitySpoolBuffer *&__val);

#endif // PROJECTS_DRIVER4_SPOOLING_CITYSPOOLBUFFER_H
