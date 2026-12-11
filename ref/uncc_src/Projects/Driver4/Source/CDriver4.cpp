// STATUS: NOT STARTED

#include "CDriver4.h"

struct CDriver4 : ITimeFrame, IGame {
	CDriver4& operator=();
	CDriver4();
	CDriver4();
	/* vtable[1] */ virtual CDriver4(CDriver4*, int, void);
	/* vtable[2] */ virtual void StartGame();
	/* vtable[3] */ virtual void EndGame();
	/* vtable[2] */ virtual void Step();
	/* vtable[3] */ virtual void TimeUpdate(difference diff);
};

struct SHamsterObject_OnHeap<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame> {
	SHamsterObject_OnHeap<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame>,hamster::SHamsterObject_InCage<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame,ECageType_End> > : SHamsterObject_OnHeap<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame> {
};

struct CHamsterObject<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame>,hamster::SHamsterObject_InCage<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame,ECageType_End> > {
};

struct CSingleton<CDriver4,ESingletonType_Game,ECageType_End> : CHamsterObject<CDriver4,hamster::ESingletonType,ESingletonType_Game,IGame,ECageType_End> {
};

CSingleton<CDriver4,ESingletonType_Game,ECageType_End> g_cDriver4;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CDriver4 virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriver4::~CDriver4,
		/* .__delta2 = */ -9440
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriver4::Step,
		/* .__delta2 = */ -9040
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriver4::TimeUpdate,
		/* .__delta2 = */ -8992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CDriver4::IGame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriver4::~CDriver4,
		/* .__delta2 = */ -9440
	},
	/* [2] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriver4::StartGame,
		/* .__delta2 = */ -9336
	},
	/* [3] = */ {
		/* .__delta = */ -24,
		/* .__index = */ 0,
		/* .__pfn = */ &CDriver4::EndGame,
		/* .__delta2 = */ -9176
	},
	/* [4] = */ {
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

creator_function_return_type hamster::CHamsterObjectCreator<CDriver4, IGame>::Create() {
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	IGame *this;
	IInterface *this;
}

void CDriver4::~CDriver4(int __in_chrg) {
	ITimeFrame *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what;
	IInterface *this;
}

void CDriver4::StartGame() {
	creator_function_return_type p;
}

void CDriver4::EndGame() {}

void CDriver4::Step() {}

void CDriver4::TimeUpdate(difference diff) {}

void ITimeFrame::~ITimeFrame(int __in_chrg) {
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what;
	IInterface *this;
}

void ITimeFrame::TimeUpdate() {}

void void hamster::DeleteSingletonObjectVar<IState>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IState *p;
	IState *pPointer;
	ECageType eCage;
	IState *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Source_CDriver4.cppWHaaaa() {}
