// STATUS: NOT STARTED

#include "CLifeInstance_Area.h"

struct ILifeInstance_Area : IZoneInstance {
};

enum EAreaType {
	EAreaType_Radius = 0
};

struct SData {
	uint32 nType;
	float fx;
	float fz;
	float fRadius;
};

struct CLifeInstance_Area : ILifeInstance_Area {
private:
	EAreaType m_eType;
	MAv4 m_v4Position;
	float m_fRadius;
	CAutoPtr<ILifeActor,int> m_piAttachedTo;
	
public:
	CLifeInstance_Area& operator=();
	CLifeInstance_Area();
	CLifeInstance_Area();
	/* vtable[1] */ virtual CLifeInstance_Area(CLifeInstance_Area*, int, void);
	CAutoPtr<ILifeInstance,int> Initialise(CAutoPtr<ILifeActor,int> piAttachedTo, float fRadius);
	/* vtable[3] */ virtual void Create();
	/* vtable[4] */ virtual void Delete();
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[3] */ virtual MAreal GetBoundingRadius();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[2] */ virtual CAutoPtr<IZoneInstance,int> Initialise();
	/* vtable[2] */ virtual bool Inside(MAv4 &v4Position);
	/* vtable[4] */ virtual float GetDistanceFrom(MAv4 &v4Position);
protected:
	void CoreInitialise(EAreaType eType, MAv4 &v4Position, float fRadius);
};

struct SHamsterObject_InCage<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance,ECageType_LifeSystem_SmallInstances> {
	SHamsterObject_InCage<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance,ECageType_LifeSystem_SmallInstances>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance>,hamster::SHamsterObject_InCage<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance,ECageType_LifeSystem_SmallInstances> > : SHamsterObject_InCage<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance,ECageType_LifeSystem_SmallInstances> {
};

struct CHamsterObject<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance,ECageType_LifeSystem_SmallInstances> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance>,hamster::SHamsterObject_InCage<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance,ECageType_LifeSystem_SmallInstances> > {
};

struct CFactory<CLifeInstance_Area,EFactoryType_LifeInstance_Area,ECageType_LifeSystem_SmallInstances> : CHamsterObject<CLifeInstance_Area,hamster::EFactoryType,EFactoryType_LifeInstance_Area,ILifeInstance,ECageType_LifeSystem_SmallInstances> {
};

__vtbl_ptr_type CLifeInstance_Area::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::~CLifeInstance_Area,
		/* .__delta2 = */ 10760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Area::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::~CLifeInstance_Area,
		/* .__delta2 = */ 10760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Area::IZone virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::~CLifeInstance_Area,
		/* .__delta2 = */ 10760
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::Inside,
		/* .__delta2 = */ -16704
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetBoundingRadius,
		/* .__delta2 = */ -16776
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetDistanceFrom,
		/* .__delta2 = */ -17064
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Area::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::~CLifeInstance_Area,
		/* .__delta2 = */ 10760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetPosition,
		/* .__delta2 = */ -17792
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetMatrix,
		/* .__delta2 = */ -17288
	},
	/* [5] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetHeading,
		/* .__delta2 = */ -17392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetSpeed,
		/* .__delta2 = */ -17640
	},
	/* [8] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetVelocity,
		/* .__delta2 = */ -17528
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetBoundingRadius,
		/* .__delta2 = */ -16776
	},
	/* [11] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::movingObjectWidth,
		/* .__delta2 = */ -16736
	},
	/* [12] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::movingObjectLength,
		/* .__delta2 = */ -16752
	},
	/* [13] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::movingObjectHeight,
		/* .__delta2 = */ -16768
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Area::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::~CLifeInstance_Area,
		/* .__delta2 = */ 10760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::GetPosition,
		/* .__delta2 = */ -17792
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Area virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::~CLifeInstance_Area,
		/* .__delta2 = */ 10760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::Initialise,
		/* .__delta2 = */ -16720
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::Create,
		/* .__delta2 = */ -16792
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Area::Delete,
		/* .__delta2 = */ -16784
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeInstance_Area,EFactoryType_LifeInstance_Area,ECageType_LifeSystem_SmallInstances> factory_lifeInstance_area;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type ILifeInstance_Area::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Area::~ILifeInstance_Area,
		/* .__delta2 = */ 10864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Area::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Area::~ILifeInstance_Area,
		/* .__delta2 = */ 10864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeading,
		/* .__delta2 = */ 30032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetBoundingRadius,
		/* .__delta2 = */ 30176
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Area::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Area::~ILifeInstance_Area,
		/* .__delta2 = */ 10864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Area::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Area::~ILifeInstance_Area,
		/* .__delta2 = */ 10864
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Area::IZone virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Area::~ILifeInstance_Area,
		/* .__delta2 = */ 10864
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Area virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Area::~ILifeInstance_Area,
		/* .__delta2 = */ 10864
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IZoneInstance::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &IZoneInstance::~IZoneInstance,
		/* .__delta2 = */ 7712
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IZoneInstance::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &IZoneInstance::~IZoneInstance,
		/* .__delta2 = */ 7712
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeading,
		/* .__delta2 = */ 30032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetBoundingRadius,
		/* .__delta2 = */ 30176
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IZoneInstance::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &IZoneInstance::~IZoneInstance,
		/* .__delta2 = */ 7712
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IZoneInstance::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &IZoneInstance::~IZoneInstance,
		/* .__delta2 = */ 7712
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IZoneInstance::IZone virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IZoneInstance::~IZoneInstance,
		/* .__delta2 = */ 7712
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IZoneInstance virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IZoneInstance::~IZoneInstance,
		/* .__delta2 = */ 7712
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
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

CAutoPtr<ILifeInstance,int> CLifeInstance_Area::Initialise(CBinaryStream &bs) {
	SData data;
	CBinaryStream *this;
	unsigned int in;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CLifeInstance_Area *pToCopy;
	CLifeInstance_Area *from;
	CLifeInstance_Area *p;
	ILifeInstance *from;
}

MAv4 CLifeInstance_Area::GetPosition() {
	MAv4 v4WorldPos;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

MAreal CLifeInstance_Area::GetSpeed() {
	MAreal fSpeed;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

MAv4 CLifeInstance_Area::GetVelocity() {
	MAv4 v4Velocity;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

MAreal CLifeInstance_Area::GetHeading() {
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

MAm4 CLifeInstance_Area::GetMatrix() {
	MAm4 m4Matrix;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

float CLifeInstance_Area::GetDistanceFrom(MAv4 &v4Position) {
	MAv4 v4WorldPos;
	float dx;
	float dz;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
}

IZoneInstance* IZoneInstance::IZoneInstance() {
	ILifeInstance *this;
	IQueryActorInterface *this;
	IInterface *this;
}

void IZoneInstance::~IZoneInstance(int __in_chrg) {
	ILifeInstance *this;
	IQueryActorInterface *this;
	IInterface *this;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeInstance_Area, ILifeInstance, 35>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAv4 IGetPosition::GetPosition() {}

MAv4 IMovingObject::GetHeadingVector() {
	MAreal fHeading;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
}

MAreal IMovingObject::GetTopSpeed() {}

void CLifeInstance_Area::~CLifeInstance_Area(int __in_chrg) {
	ILifeInstance_Area *this;
}

void CLifeInstance_Area::Create() {}

void CLifeInstance_Area::Delete() {}

MAreal CLifeInstance_Area::GetBoundingRadius() {}

float CLifeInstance_Area::movingObjectHeight() {}

float CLifeInstance_Area::movingObjectLength() {}

float CLifeInstance_Area::movingObjectWidth() {}

CAutoPtr<IZoneInstance,int> CLifeInstance_Area::Initialise(CAutoPtr<ILifeActor,int> piAttachedTo, float fRadius) {
	CLifeInstance_Area *pToCopy;
	CLifeInstance_Area *from;
	CLifeInstance_Area *p;
	IZoneInstance *from;
}

bool CLifeInstance_Area::Inside(MAv4 &v4Position) {
	MAv4 v4WorldPos;
	float dx;
	float dz;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CLifeInstance_Area::CoreInitialise(EAreaType eType, MAv4 &v4Position, float fRadius) {}

MAreal IMovingObject::GetHeading() {
	MAv4 fHeadingVector;
}

MAreal IMovingObject::GetBoundingRadius() {}

void ILifeInstance_Area::~ILifeInstance_Area(int __in_chrg) {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Area.cppaWaaaa() {}
