// STATUS: NOT STARTED

#include "source_physics.h"

typedef struct {
	PHreal friction;
	PHreal elasticity;
	PHreal eT;
	PHreal pad;
} PHmaterialData;

struct SPhysicsMaterialData {
	MAreal elasticity;
	MAreal friction;
	MAreal eT;
	MAreal traction;
	uint32 colour;
	MAreal bumpiness;
};

struct Cd3phys : Id3phys {
private:
	PHengine *phys;
	char *physmem;
	MAreal m_fStepTime;
	
public:
	Cd3phys& operator=();
	Cd3phys();
	Cd3phys();
	/* vtable[1] */ virtual Cd3phys(Cd3phys*, int, void);
private:
	/* vtable[2] */ virtual PHengine* GetPhysicsEngine();
	/* vtable[3] */ virtual void Initialise(MAreal fStepTime);
	/* vtable[4] */ virtual void update();
};

struct SHamsterObject_OnHeap<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys> {
	SHamsterObject_OnHeap<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys>,hamster::SHamsterObject_InCage<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys,ECageType_End> > : SHamsterObject_OnHeap<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys> {
};

struct CHamsterObject<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys>,hamster::SHamsterObject_InCage<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys,ECageType_End> > {
};

struct CSingleton<Cd3phys,ESingletonType_d3phys,ECageType_End> : CHamsterObject<Cd3phys,hamster::ESingletonType,ESingletonType_d3phys,Id3phys,ECageType_End> {
};

SPhysicsMaterialData g_PhysicsMaterial[66] = {
	/* [0] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [1] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [2] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 2526434400,
		/* .bumpiness = */ 0.25f
	},
	/* [3] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.1f,
		/* .traction = */ 0.5f,
		/* .colour = */ 404226144,
		/* .bumpiness = */ 0.2f
	},
	/* [4] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.7f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.15f
	},
	/* [5] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 607137888,
		/* .bumpiness = */ 0.f
	},
	/* [6] = */ {
		/* .elasticity = */ 0.25f,
		/* .friction = */ 0.7f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [7] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [8] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.2f
	},
	/* [9] = */ {
		/* .elasticity = */ 0.75f,
		/* .friction = */ 0.35f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [10] = */ {
		/* .elasticity = */ 0.8f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [11] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.8f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.2f
	},
	/* [12] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [13] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.1f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [14] = */ {
		/* .elasticity = */ 0.6f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [15] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 0.8f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [16] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [17] = */ {
		/* .elasticity = */ 0.f,
		/* .friction = */ 0.f,
		/* .eT = */ 0.f,
		/* .traction = */ 0.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [18] = */ {
		/* .elasticity = */ 0.4f,
		/* .friction = */ 0.3f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [19] = */ {
		/* .elasticity = */ 0.95f,
		/* .friction = */ 0.3f,
		/* .eT = */ 0.1f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [20] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.7f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [21] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.1f
	},
	/* [22] = */ {
		/* .elasticity = */ 0.65f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [23] = */ {
		/* .elasticity = */ 0.65f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [24] = */ {
		/* .elasticity = */ 0.1f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [25] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [26] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.35f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [27] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.1f,
		/* .traction = */ 0.5f,
		/* .colour = */ 404226144,
		/* .bumpiness = */ 0.2f
	},
	/* [28] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.4f,
		/* .colour = */ 2526434400,
		/* .bumpiness = */ 0.25f
	},
	/* [29] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.75f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.2f
	},
	/* [30] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.9f,
		/* .colour = */ 607137888,
		/* .bumpiness = */ 0.2f
	},
	/* [31] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 404226144,
		/* .bumpiness = */ 0.25f
	},
	/* [32] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.75f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [33] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [34] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [35] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 2526434400,
		/* .bumpiness = */ 0.25f
	},
	/* [36] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.1f,
		/* .traction = */ 0.5f,
		/* .colour = */ 404226144,
		/* .bumpiness = */ 0.2f
	},
	/* [37] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.15f
	},
	/* [38] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 607137888,
		/* .bumpiness = */ 0.f
	},
	/* [39] = */ {
		/* .elasticity = */ 0.25f,
		/* .friction = */ 0.7f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [40] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [41] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.2f
	},
	/* [42] = */ {
		/* .elasticity = */ 0.75f,
		/* .friction = */ 0.35f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [43] = */ {
		/* .elasticity = */ 0.8f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [44] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.8f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.2f
	},
	/* [45] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [46] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.1f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [47] = */ {
		/* .elasticity = */ 0.6f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [48] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 0.8f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [49] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [50] = */ {
		/* .elasticity = */ 0.f,
		/* .friction = */ 0.f,
		/* .eT = */ 0.f,
		/* .traction = */ 0.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [51] = */ {
		/* .elasticity = */ 0.4f,
		/* .friction = */ 0.3f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [52] = */ {
		/* .elasticity = */ 0.95f,
		/* .friction = */ 0.3f,
		/* .eT = */ 0.1f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [53] = */ {
		/* .elasticity = */ 0.2f,
		/* .friction = */ 0.7f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [54] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.1f
	},
	/* [55] = */ {
		/* .elasticity = */ 0.65f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [56] = */ {
		/* .elasticity = */ 0.65f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [57] = */ {
		/* .elasticity = */ 0.1f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [58] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [59] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.35f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	},
	/* [60] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.1f,
		/* .traction = */ 0.5f,
		/* .colour = */ 404226144,
		/* .bumpiness = */ 0.2f
	},
	/* [61] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.9f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.4f,
		/* .colour = */ 2526434400,
		/* .bumpiness = */ 0.25f
	},
	/* [62] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.75f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.2f
	},
	/* [63] = */ {
		/* .elasticity = */ 0.55f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.9f,
		/* .colour = */ 607137888,
		/* .bumpiness = */ 0.2f
	},
	/* [64] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.84f,
		/* .eT = */ 1.f,
		/* .traction = */ 0.5f,
		/* .colour = */ 404226144,
		/* .bumpiness = */ 0.25f
	},
	/* [65] = */ {
		/* .elasticity = */ 0.01f,
		/* .friction = */ 0.75f,
		/* .eT = */ 1.f,
		/* .traction = */ 1.f,
		/* .colour = */ 1616928896,
		/* .bumpiness = */ 0.f
	}
};

CSingleton<Cd3phys,ESingletonType_d3phys,ECageType_End> singleton_d3phys;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type Cd3phys virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Cd3phys::~Cd3phys,
		/* .__delta2 = */ -21840
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Cd3phys::GetPhysicsEngine,
		/* .__delta2 = */ -21728
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Cd3phys::Initialise,
		/* .__delta2 = */ -21720
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Cd3phys::update,
		/* .__delta2 = */ -20736
	},
	/* [5] = */ {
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

void PostCollisionCallbackHandler(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, PHv3 *impulse) {
	PHint ud1;
	PHint ud2;
	PHcollisionFrameObject temp;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void MaterialCallback(PHint nIndex, PHmaterialData *materialDataOut) {}

creator_function_return_type hamster::CHamsterObjectCreator<Cd3phys, Id3phys>::Create() {}

void Cd3phys::~Cd3phys(int __in_chrg) {
	Id3phys *this;
	int __in_chrg;
	int __in_chrg;
	IPhysics_HamsterBypass *this;
	IInterface *this;
	int __in_chrg;
}

PHengine* Cd3phys::GetPhysicsEngine() {}

void Cd3phys::Initialise(MAreal fStepTime) {
	int enginesize;
	MAv3 gravity;
	int diff;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
}

void Cd3phys::update() {}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Physics_source_physics.cppMyaaaa() {}
