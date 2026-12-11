// STATUS: NOT STARTED

#include "Source_Timer.h"

struct SHamsterObject_OnHeap<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime> {
	SHamsterObject_OnHeap<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime>,hamster::SHamsterObject_InCage<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime,ECageType_End> > : SHamsterObject_OnHeap<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime> {
};

struct CHamsterObject<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime>,hamster::SHamsterObject_InCage<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime,ECageType_End> > {
};

struct CSingleton<CGameTime,ESingletonType_Time,ECageType_End> : CHamsterObject<CGameTime,hamster::ESingletonType,ESingletonType_Time,CGameTime,ECageType_End> {
};

struct CFPSCounter : IFPSCounter {
private:
	time m_nLastFPSTime;
	float m_fPreviousDuration;
	float m_fCurrentFPS;
	int m_nNumberOfFrames;
	int m_nPreviousNumberOfFrames;
	
public:
	CFPSCounter& operator=();
	CFPSCounter();
	CFPSCounter();
	/* vtable[1] */ virtual CFPSCounter(CFPSCounter*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void Reset();
	/* vtable[4] */ virtual void FramePassed();
	/* vtable[5] */ virtual float GetFPS();
};

struct SHamsterObject_OnHeap<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter> {
	SHamsterObject_OnHeap<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter>,hamster::SHamsterObject_InCage<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter,ECageType_End> > : SHamsterObject_OnHeap<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter> {
};

struct CHamsterObject<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter>,hamster::SHamsterObject_InCage<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter,ECageType_End> > {
};

struct CFactory<CFPSCounter,EObjectType_FPSCounter,ECageType_End> : CHamsterObject<CFPSCounter,hamster::EFactoryType,EObjectType_FPSCounter,IFPSCounter,ECageType_End> {
};

CSingleton<CGameTime,ESingletonType_Time,ECageType_End> singleton_Time;
CFactory<CFPSCounter,EObjectType_FPSCounter,ECageType_End> g_cFPSCounter;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type CFPSCounter virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCounter::~CFPSCounter,
		/* .__delta2 = */ -17944
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCounter::Initialise,
		/* .__delta2 = */ -17896
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCounter::Reset,
		/* .__delta2 = */ -17864
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCounter::FramePassed,
		/* .__delta2 = */ -17840
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFPSCounter::GetFPS,
		/* .__delta2 = */ -17640
	},
	/* [6] = */ {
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

creator_function_return_type hamster::CHamsterObjectCreator<CGameTime, CGameTime>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CFPSCounter, IFPSCounter>::Create() {}

void CFPSCounter::~CFPSCounter(int __in_chrg) {
	IFPSCounter *this;
	IInterface *this;
}

void CFPSCounter::Initialise() {}

void CFPSCounter::Reset() {
	uint32 t;
}

void CFPSCounter::FramePassed() {
	float fDuration;
	int nNumberOfFrames;
	uint32 t;
}

float CFPSCounter::GetFPS() {}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Timer_Source_Timer.cppTzaaaa() {}
