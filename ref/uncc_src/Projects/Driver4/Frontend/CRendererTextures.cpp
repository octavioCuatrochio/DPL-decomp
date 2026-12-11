// STATUS: NOT STARTED

#include "CRendererTextures.h"

struct CRendererTextures : ITask {
private:
	CAutoPtr<IChunkBuffer,int> m_piChunkBuffer;
	CFileChunker m_fileChunker;
	
public:
	CRendererTextures& operator=();
	CRendererTextures();
	CRendererTextures();
	/* vtable[1] */ virtual CRendererTextures(CRendererTextures*, int, void);
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct SHamsterObject_OnHeap<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask> {
	SHamsterObject_OnHeap<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask>,hamster::SHamsterObject_InCage<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask,ECageType_End> > : SHamsterObject_OnHeap<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask> {
};

struct CHamsterObject<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask>,hamster::SHamsterObject_InCage<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask,ECageType_End> > {
};

struct CSingleton<CRendererTextures,ESingletonType_RendererTextures,ECageType_End> : CHamsterObject<CRendererTextures,hamster::ESingletonType,ESingletonType_RendererTextures,ITask,ECageType_End> {
};

__vtbl_ptr_type CRendererTextures virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererTextures::~CRendererTextures,
		/* .__delta2 = */ 32256
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererTextures::AreYouDoneYet,
		/* .__delta2 = */ 32544
	},
	/* [3] = */ {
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

CSingleton<CRendererTextures,ESingletonType_RendererTextures,ECageType_End> singleton_RendererTextures;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CRendererTextures* CRendererTextures::CRendererTextures() {
	ITask *this;
	IInterface *this;
	CAutoPtr<IChunkDataManager,int> aManager;
	creator_function_return_type p;
	CRendererTextures *pToCopy;
	CRendererTextures *from;
	CRendererTextures *p;
	ITask *from;
}

void CRendererTextures::~CRendererTextures(int __in_chrg) {
	SHamsterDelete d;
	ITask *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool CRendererTextures::AreYouDoneYet() {}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CRendererTextures, ITask>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Frontend_CRendererTextures.cppMHaaaa() {}
