// STATUS: NOT STARTED

#include "CLifeInstance_Volume.h"

struct CVolume {
	float m_fWidthOrRadius;
	float m_fHeight;
	float m_fLength;
	float m_fRotation;
	MAv4 m_vPosition;
	uint32 m_uiType;
};

struct ILifeInstance_Volume : IZoneInstance {
	ILifeInstance_Volume& operator=();
	ILifeInstance_Volume();
	ILifeInstance_Volume();
	/* vtable[1] */ virtual ILifeInstance_Volume(ILifeInstance_Volume*, int, void);
	/* vtable[5] */ virtual bool GetPosition();
	/* vtable[6] */ virtual CAutoPtr<ILifeInstance,int> Initialise();
};

enum EVolumeType {
	EVolumeType_Cylinder = 1,
	EVolumeType_Box = 2,
	EVolumeType_NumTypes = 3
};

struct CAutoPtr<CVolume,int> {
	CVolume *m_pPointer;
	
	CAutoPtr<CVolume,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CVolume,int>& operator=();
	CVolume* operator->();
	CVolume* operator CVolume *();
	bool operator<();
};

struct CLifeInstance_Volume : ILifeInstance_Volume {
private:
	MAm4 m_rotMatrix;
	MAv4 m_v4PositionOfVolume;
	float m_fWidthOrRadiusOfVolume;
	float m_fHeightOfVolume;
	float m_fLengthOfVolume;
	float m_fRotationOfVolume;
	MAv4 m_positionalOffset;
	bool m_offsetCalculated;
	EVolumeType m_eTypeOfVolume;
	CAutoPtr<CVolume,int> m_pVolume;
	CAutoPtr<ILifeEventCreationData,int> m_piData;
	CAutoPtr<ILifeActor,int> m_piAttachedTo;
	
public:
	CLifeInstance_Volume& operator=();
	CLifeInstance_Volume();
	CLifeInstance_Volume();
	/* vtable[1] */ virtual CLifeInstance_Volume(CLifeInstance_Volume*, int, void);
	CAutoPtr<ILifeInstance,int> Initialise(CAutoPtr<ILifeActor,int> piAttachedTo, float fRadius);
	/* vtable[6] */ virtual CAutoPtr<ILifeInstance,int> Initialise();
	/* vtable[3] */ virtual void Create();
	/* vtable[4] */ virtual void Delete();
	/* vtable[3] */ virtual MAv4 GetPosition(MAv4 &vPos);
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[3] */ virtual MAreal GetBoundingRadius();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[5] */ virtual bool GetPosition();
	/* vtable[2] */ virtual CAutoPtr<IZoneInstance,int> Initialise();
	/* vtable[2] */ virtual bool Inside(MAv4 &v4Position);
	/* vtable[4] */ virtual float GetDistanceFrom(MAv4 &v4TestPos);
protected:
	void CoreInitialise(CAutoPtr<ILifeEventCreationData,int> piData);
	bool InsideCylinder(MAv4 &v4Position);
	bool InsideBox(MAv4 &v4TestPos);
};

struct SHamsterObject_InCage<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance,ECageType_LifeSystem_SmallInstances> {
	SHamsterObject_InCage<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance,ECageType_LifeSystem_SmallInstances>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance>,hamster::SHamsterObject_InCage<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance,ECageType_LifeSystem_SmallInstances> > : SHamsterObject_InCage<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance,ECageType_LifeSystem_SmallInstances> {
};

struct CHamsterObject<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance,ECageType_LifeSystem_SmallInstances> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance>,hamster::SHamsterObject_InCage<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance,ECageType_LifeSystem_SmallInstances> > {
};

struct CFactory<CLifeInstance_Volume,EFactoryType_LifeInstance_Volume,ECageType_LifeSystem_SmallInstances> : CHamsterObject<CLifeInstance_Volume,hamster::EFactoryType,EFactoryType_LifeInstance_Volume,ILifeInstance,ECageType_LifeSystem_SmallInstances> {
};

__vtbl_ptr_type CLifeInstance_Volume::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::~CLifeInstance_Volume,
		/* .__delta2 = */ 16600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Volume::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::~CLifeInstance_Volume,
		/* .__delta2 = */ 16600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Volume::IZone virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::~CLifeInstance_Volume,
		/* .__delta2 = */ 16600
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::Inside,
		/* .__delta2 = */ 11616
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::GetBoundingRadius,
		/* .__delta2 = */ 11496
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::GetDistanceFrom,
		/* .__delta2 = */ 10416
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Volume::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::~CLifeInstance_Volume,
		/* .__delta2 = */ 16600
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
		/* .__pfn = */ &CLifeInstance_Volume::GetPosition,
		/* .__delta2 = */ 8784
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::GetMatrix,
		/* .__delta2 = */ 9320
	},
	/* [5] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::GetHeading,
		/* .__delta2 = */ 9216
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
		/* .__pfn = */ &CLifeInstance_Volume::GetSpeed,
		/* .__delta2 = */ 8968
	},
	/* [8] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::GetVelocity,
		/* .__delta2 = */ 9080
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
		/* .__pfn = */ &CLifeInstance_Volume::GetBoundingRadius,
		/* .__delta2 = */ 11496
	},
	/* [11] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::movingObjectWidth,
		/* .__delta2 = */ 11576
	},
	/* [12] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::movingObjectLength,
		/* .__delta2 = */ 11544
	},
	/* [13] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::movingObjectHeight,
		/* .__delta2 = */ 11536
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Volume::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::~CLifeInstance_Volume,
		/* .__delta2 = */ 16600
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
		/* .__pfn = */ &CLifeInstance_Volume::GetPosition,
		/* .__delta2 = */ 8784
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeInstance_Volume virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::~CLifeInstance_Volume,
		/* .__delta2 = */ 16600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::Initialise,
		/* .__delta2 = */ 11600
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::Create,
		/* .__delta2 = */ 11480
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::Delete,
		/* .__delta2 = */ 11488
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::GetPosition,
		/* .__delta2 = */ 11584
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeInstance_Volume::Initialise,
		/* .__delta2 = */ 8648
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeInstance_Volume,EFactoryType_LifeInstance_Volume,ECageType_LifeSystem_SmallInstances> factory_lifeInstance_Volume;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type ILifeInstance_Volume::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Volume::~ILifeInstance_Volume,
		/* .__delta2 = */ 16704
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Volume::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Volume::~ILifeInstance_Volume,
		/* .__delta2 = */ 16704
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

__vtbl_ptr_type ILifeInstance_Volume::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Volume::~ILifeInstance_Volume,
		/* .__delta2 = */ 16704
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ILifeInstance_Volume::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Volume::~ILifeInstance_Volume,
		/* .__delta2 = */ 16704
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

__vtbl_ptr_type ILifeInstance_Volume::IZone virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Volume::~ILifeInstance_Volume,
		/* .__delta2 = */ 16704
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

__vtbl_ptr_type ILifeInstance_Volume virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeInstance_Volume::~ILifeInstance_Volume,
		/* .__delta2 = */ 16704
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
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [7] = */ {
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

CAutoPtr<ILifeInstance,int> CLifeInstance_Volume::Initialise(MAm4ref matrix, float widthOrRadius, float height, float length, float rotation, uint32 type, CAutoPtr<ILifeActor,int> pAttachedTo) {
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	CLifeInstance_Volume *pToCopy;
	CLifeInstance_Volume *from;
	CLifeInstance_Volume *p;
	ILifeInstance *from;
}

MAv4 CLifeInstance_Volume::GetPosition() {
	MAv4 v4WorldPos;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
	MAm4 objectPos;
}

MAreal CLifeInstance_Volume::GetSpeed() {
	MAreal fSpeed;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

MAv4 CLifeInstance_Volume::GetVelocity() {
	MAv4 v4Velocity;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

MAreal CLifeInstance_Volume::GetHeading() {
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

MAm4 CLifeInstance_Volume::GetMatrix() {
	MAm4 m4Matrix;
	MAv4 v4Position;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
}

bool CLifeInstance_Volume::InsideCylinder(MAv4 &v4Position) {
	MAv4 v4WorldPos;
	float dx;
	float dz;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
}

bool CLifeInstance_Volume::InsideBox(MAv4 &v4TestPos) {
	bool bInside;
	MAm4 m4RotMatrix;
	MAv4 v4WorldPos;
	MAm4 m4BoxMatrix;
	MAv4 v4LocalSpace;
	MAv4 v4Dimensions;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
	MAm4 matObject;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
	int i;
	MAint i;
	MAint i;
	MAint i;
	MAint i;
}

float CLifeInstance_Volume::GetDistanceFrom(MAv4 &v4TestPos) {
	MAv4 v4WorldPos;
	float fDistance2d;
	MAv4 *this;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAm4 m4RotMatrix;
	MAv4 v4WorldPos;
	MAm4 m4BoxMatrix;
	MAv4 v4LocalSpace;
	MAv4 v4Dimensions;
	MAv4 v4distance;
	CAutoPtr<QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
	MAm4 matObject;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal x;
	MAreal x;
	MAreal x;
	MAv4 *this;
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

creator_function_return_type hamster::CCagedObjectCreator<CLifeInstance_Volume, ILifeInstance, 35>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAm4& MAm4::operator*=(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::invertHomogenous(MAm4 &rhs) {
	float m[16];
	MAv4 v;
	float det;
	float oodet;
	MAm4 *this;
	MAv4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAreal dummy;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAm4 *this;
	MAreal w;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAm4 *this;
}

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

void CLifeInstance_Volume::~CLifeInstance_Volume(int __in_chrg) {
	ILifeInstance_Volume *this;
}

CAutoPtr<ILifeInstance,int> CLifeInstance_Volume::Initialise(CAutoPtr<ILifeEventCreationData,int> piData) {
	CLifeInstance_Volume *pToCopy;
	CLifeInstance_Volume *from;
	CLifeInstance_Volume *p;
	ILifeInstance *from;
}

void CLifeInstance_Volume::Create() {}

void CLifeInstance_Volume::Delete() {}

MAreal CLifeInstance_Volume::GetBoundingRadius() {}

float CLifeInstance_Volume::movingObjectHeight() {}

float CLifeInstance_Volume::movingObjectLength() {}

float CLifeInstance_Volume::movingObjectWidth() {}

bool CLifeInstance_Volume::GetPosition(MAv4 &vPos) {}

CAutoPtr<IZoneInstance,int> CLifeInstance_Volume::Initialise(CAutoPtr<ILifeActor,int> piAttachedTo, float fRadius) {
	CLifeInstance_Volume *pToCopy;
	CLifeInstance_Volume *from;
	CLifeInstance_Volume *p;
	IZoneInstance *from;
}

bool CLifeInstance_Volume::Inside(MAv4 &v4Position) {
	bool bInside;
}

void CLifeInstance_Volume::CoreInitialise(CAutoPtr<ILifeEventCreationData,int> piData) {}

MAreal IMovingObject::GetHeading() {
	MAv4 fHeadingVector;
}

MAreal IMovingObject::GetBoundingRadius() {}

void ILifeInstance_Volume::~ILifeInstance_Volume(int __in_chrg) {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Volume.cpp2Laaaa() {}
