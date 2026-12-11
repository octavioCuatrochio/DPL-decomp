// STATUS: NOT STARTED

#include "CWipeManager.h"

struct SHamsterObject_OnHeap<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager> {
	SHamsterObject_OnHeap<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager>,hamster::SHamsterObject_InCage<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager,ECageType_End> > : SHamsterObject_OnHeap<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager> {
};

struct CHamsterObject<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager>,hamster::SHamsterObject_InCage<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager,ECageType_End> > {
};

struct CSingleton<CWipeManager,ESingletonType_WipeManager,ECageType_End> : CHamsterObject<CWipeManager,hamster::ESingletonType,ESingletonType_WipeManager,CWipeManager,ECageType_End> {
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	wipe_pair& operator*();
	wipe_pair* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair, 4, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	wipe_pair& operator*();
	wipe_pair* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

__vtbl_ptr_type CWipeManager::ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CWipeManager::~CWipeManager,
		/* .__delta2 = */ 18032
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CWipeManager::Step,
		/* .__delta2 = */ 18976
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CWipeManager virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWipeManager::~CWipeManager,
		/* .__delta2 = */ 18032
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CWipeManager::ProcessCommand,
		/* .__delta2 = */ 19560
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::~ITimeFrame,
		/* .__delta2 = */ -13088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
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

CSingleton<CWipeManager,ESingletonType_WipeManager,ECageType_End> g_cWipeManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CWipeManager::~CWipeManager(int __in_chrg) {
	CWipeManager *pToCopy;
	CWipeManager *from;
	CWipeManager *p;
	IUserCommand *from;
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IUserCommand *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CWipeManager::SpeedDependentStep() {
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > wipe;
	IWipe *p;
	IWipe *piWipe;
	Allocator<64,4,16> *this;
	void *address;
	void *pointer;
	MemoryBlocks<64,4,16> *this;
	unsigned int address;
	unsigned int begin;
	unsigned int end;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	void *address;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

void CWipeManager::ResetWipes() {
	IWipe *p;
	IWipe *piWipe;
	Allocator<64,4,16> *this;
	void *address;
	void *pointer;
	MemoryBlocks<64,4,16> *this;
	unsigned int address;
	unsigned int begin;
	unsigned int end;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	void *address;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
}

void CWipeManager::Draw(CAutoPtr<IViewport,int> piViewport) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

void CWipeManager::Step() {
	fixed_list_iterator<fuz::fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > wipe;
	IWipe *p;
	IWipe *piWipe;
	Allocator<64,4,16> *this;
	void *address;
	void *pointer;
	MemoryBlocks<64,4,16> *this;
	unsigned int address;
	unsigned int begin;
	unsigned int end;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	void *address;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

CWipeManager* CWipeManager::CWipeManager() {
	IUserCommand *this;
	IInterface *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	WipeDrawHelper *this;
	Sprite *this;
	MAv4 *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void ITimeFrame::~ITimeFrame(int __in_chrg) {
	IInterface *this;
	int __in_chrg;
}

void ITimeFrame::TimeUpdate() {}

CWipeManager* CWipeManager::Initialise() {
	CWipeManager *pToCopy;
	CWipeManager *from;
	CWipeManager *p;
	IUserCommand *from;
}

WipeDrawHelper* WipeDrawHelper::WipeDrawHelper() {
	Sprite *this;
	MAv4 *this;
}

void WipeDrawHelper::DrawColouredBlock(float x, float y, float width, float height, MAv4ref colour, bool additive) {}

void CWipeManager::ProcessCommand(char *szCommand) {}

bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end) {}

void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

creator_function_return_type hamster::CHamsterObjectCreator<CWipeManager, CWipeManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Wipes_CWipeManager.cppXRaaaa() {}
