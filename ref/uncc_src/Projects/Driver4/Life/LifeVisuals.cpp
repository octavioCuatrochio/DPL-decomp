// STATUS: NOT STARTED

#include "LifeVisuals.h"

struct SHamsterObject_OnHeap<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals> {
	SHamsterObject_OnHeap<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals>,hamster::SHamsterObject_InCage<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals,ECageType_End> > : SHamsterObject_OnHeap<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals> {
};

struct CHamsterObject<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals>,hamster::SHamsterObject_InCage<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals,ECageType_End> > {
};

struct CSingleton<CLifeVisuals,ESingletonType_LifeVisuals,ECageType_End> : CHamsterObject<CLifeVisuals,hamster::ESingletonType,ESingletonType_LifeVisuals,CLifeVisuals,ECageType_End> {
};

__vtbl_ptr_type CLifeVisuals::ICharacterObserver virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeVisuals::~CLifeVisuals,
		/* .__delta2 = */ -10288
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeVisuals::Notify,
		/* .__delta2 = */ -8880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeVisuals::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeVisuals::~CLifeVisuals,
		/* .__delta2 = */ -10288
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeVisuals::ProcessCommand,
		/* .__delta2 = */ -9552
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeVisuals virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeVisuals::~CLifeVisuals,
		/* .__delta2 = */ -10288
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeVisuals::Draw,
		/* .__delta2 = */ -9000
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

CSingleton<CLifeVisuals,ESingletonType_LifeVisuals,ECageType_End> singleton_missionVisuals;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeVisuals::~CLifeVisuals(int __in_chrg) {
	CLifeVisuals *pToCopy;
	CLifeVisuals *from;
	CLifeVisuals *p;
	IDrawToViewport *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CLifeVisuals* CLifeVisuals::Initialise(EPlayer ePlayer, bool bSuspendViewports) {
	CLifeVisuals *pToCopy;
	CLifeVisuals *from;
	CLifeVisuals *p;
	IDrawToViewport *from;
	CLifeVisuals *pToCopy;
	CLifeVisuals *from;
	CLifeVisuals *p;
}

void CLifeVisuals::ProcessCommand(char *szCommand, char *szParameters) {
	CLifeVisuals *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeVisuals::Step() {}

void CLifeVisuals::Enable(bool bEnable) {}

void CLifeVisuals::Draw(CAutoPtr<IViewport,int> piViewport) {}

void CLifeVisuals::Notify() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeVisuals, CLifeVisuals>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeVisuals.cppeqaaaa() {}
