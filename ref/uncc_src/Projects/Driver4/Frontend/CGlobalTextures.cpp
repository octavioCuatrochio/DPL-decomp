// STATUS: NOT STARTED

#include "CGlobalTextures.h"

struct CGlobalTextures : ITask {
private:
	CAutoPtr<IChunkBuffer,int> m_piChunkBuffer;
	CFileChunker m_fileChunker;
	
public:
	CGlobalTextures& operator=();
	CGlobalTextures();
	CGlobalTextures();
	/* vtable[1] */ virtual CGlobalTextures(CGlobalTextures*, int, void);
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct SHamsterObject_OnHeap<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask> {
	SHamsterObject_OnHeap<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask>,hamster::SHamsterObject_InCage<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask,ECageType_End> > : SHamsterObject_OnHeap<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask> {
};

struct CHamsterObject<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask>,hamster::SHamsterObject_InCage<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask,ECageType_End> > {
};

struct CSingleton<CGlobalTextures,ESingletonType_GlobalTextures,ECageType_End> : CHamsterObject<CGlobalTextures,hamster::ESingletonType,ESingletonType_GlobalTextures,ITask,ECageType_End> {
};

__vtbl_ptr_type CGlobalTextures virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGlobalTextures::~CGlobalTextures,
		/* .__delta2 = */ 31584
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGlobalTextures::AreYouDoneYet,
		/* .__delta2 = */ 31872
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

CSingleton<CGlobalTextures,ESingletonType_GlobalTextures,ECageType_End> singleton_GlobalTextures;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CGlobalTextures* CGlobalTextures::CGlobalTextures() {
	ITask *this;
	IInterface *this;
	CAutoPtr<IChunkDataManager,int> aManager;
	creator_function_return_type p;
	CGlobalTextures *pToCopy;
	CGlobalTextures *from;
	CGlobalTextures *p;
	ITask *from;
}

void CGlobalTextures::~CGlobalTextures(int __in_chrg) {
	SHamsterDelete d;
	ITask *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool CGlobalTextures::AreYouDoneYet() {}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGlobalTextures, ITask>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Frontend_CGlobalTextures.cppDDaaaa() {}
