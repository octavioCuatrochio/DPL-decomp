// STATUS: NOT STARTED

#include "CMenuScreenLoader.h"

enum EMenuScrLoaderState {
	eMenuScrLoaderState_Idle = 0,
	eMenuScrLoaderState_Loading = 1,
	eMenuScrLoaderState_Unloading = 2,
	eMenuScrLoaderState_Deactivate = 3
};

struct CMenuScreenLoader : IMenuScreenLoader, ITask {
	bool m_bActivated;
	EMenuScrLoaderState m_eState;
	bool m_bLoaded;
	uint8 m_nContainerID;
private:
	CFileChunker m_cFileChunker;
	CAutoPtr<IChunkBuffer,int> m_piChunkBuf;
	CAutoPtr<IChunkDataManager,int> m_piChunkDataManager;
	char m_strScreenLoading[8];
	char m_strScreenLoaded[8];
	char m_strScreenQueued[8];
	int16 m_nQueuedIndex;
	bool m_bFileOpened;
	
public:
	CMenuScreenLoader& operator=();
	CMenuScreenLoader();
	CMenuScreenLoader();
	/* vtable[1] */ virtual CMenuScreenLoader(CMenuScreenLoader*, int, void);
	/* vtable[2] */ virtual EMenuScrLoaderReturn LoadMaterials(char *strScreenName, int16 nChunkIndex);
	/* vtable[3] */ virtual void UnloadMaterials(char *strScreenName, bool bDeactivate);
	/* vtable[4] */ virtual bool IsMaterialsLoaded(char *strScreenName);
	/* vtable[5] */ virtual uint8 GetContainerID();
	/* vtable[6] */ virtual bool AreYouDoneYet();
	void ForceComplete();
};

struct SHamsterObject_OnHeap<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader> {
	SHamsterObject_OnHeap<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader>,hamster::SHamsterObject_InCage<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader,ECageType_End> > : SHamsterObject_OnHeap<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader> {
};

struct CHamsterObject<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader>,hamster::SHamsterObject_InCage<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader,ECageType_End> > {
};

struct CSingleton<CMenuScreenLoader,ESingletonType_MenuScreenLoader,ECageType_End> : CHamsterObject<CMenuScreenLoader,hamster::ESingletonType,ESingletonType_MenuScreenLoader,IMenuScreenLoader,ECageType_End> {
};

__vtbl_ptr_type CMenuScreenLoader::ITask virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::~CMenuScreenLoader,
		/* .__delta2 = */ -5904
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::AreYouDoneYet,
		/* .__delta2 = */ -7360
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMenuScreenLoader virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::~CMenuScreenLoader,
		/* .__delta2 = */ -5904
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::LoadMaterials,
		/* .__delta2 = */ -6888
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::UnloadMaterials,
		/* .__delta2 = */ -6352
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::IsMaterialsLoaded,
		/* .__delta2 = */ -5736
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::GetContainerID,
		/* .__delta2 = */ -5744
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuScreenLoader::AreYouDoneYet,
		/* .__delta2 = */ -7360
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CMenuScreenLoader,ESingletonType_MenuScreenLoader,ECageType_End> singlerton_menuScreenLoader;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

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

CMenuScreenLoader* CMenuScreenLoader::CMenuScreenLoader() {
	IMenuScreenLoader *this;
	IInterface *this;
	CAutoPtr<IChunkDataManager,int> *this;
	creator_function_return_type p;
}

bool CMenuScreenLoader::AreYouDoneYet() {}

EMenuScrLoaderReturn CMenuScreenLoader::LoadMaterials(char *strScreenName, int16 nChunkIndex) {
	char szFilename[128];
	CMenuScreenLoader *pToCopy;
	CMenuScreenLoader *from;
	CMenuScreenLoader *p;
}

void CMenuScreenLoader::UnloadMaterials(char *strScreenName, bool bDeactivate) {
	CMenuScreenLoader *pToCopy;
	CMenuScreenLoader *from;
	CMenuScreenLoader *p;
}

void CMenuScreenLoader::ForceComplete() {
	ERendererMode old;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CMenuScreenLoader::~CMenuScreenLoader(int __in_chrg) {
	SHamsterDelete d;
	IMenuScreenLoader *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

uint8 CMenuScreenLoader::GetContainerID() {}

bool CMenuScreenLoader::IsMaterialsLoaded(char *strScreenName) {}

creator_function_return_type hamster::CHamsterObjectCreator<CMenuScreenLoader, IMenuScreenLoader>::Create() {}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Menu_CMenuScreenLoader.cppeBaaaa() {}
