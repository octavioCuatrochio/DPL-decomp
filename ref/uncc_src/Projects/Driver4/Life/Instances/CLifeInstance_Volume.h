// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_VOLUME_H
#define PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_VOLUME_H

struct ILifeInstance : IQueryActorInterface {
};

struct CAutoPtr<ILifeInstance,int> {
	ILifeInstance *m_pPointer;
	
	CAutoPtr<ILifeInstance,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeInstance,int>& operator=();
	ILifeInstance* operator->();
	ILifeInstance* operator ILifeInstance *();
	bool operator<();
};

struct IZoneInstance : ILifeInstance, IZone, QueryGameInterface<IGetPosition>, QueryGameInterface<IMovingObject> {
	IZoneInstance& operator=();
	IZoneInstance();
	IZoneInstance();
	/* vtable[1] */ virtual IZoneInstance(IZoneInstance*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IZoneInstance,int> Initialise();
	/* vtable[3] */ virtual void Create();
	/* vtable[4] */ virtual void Delete();
};

extern __vtbl_ptr_type CLifeInstance_Volume::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Volume::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Volume::IZone virtual table[6];
extern __vtbl_ptr_type CLifeInstance_Volume::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type CLifeInstance_Volume::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Volume virtual table[8];
extern CFactory<CLifeInstance_Volume,EFactoryType_LifeInstance_Volume,ECageType_LifeSystem_SmallInstances> factory_lifeInstance_Volume;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type ILifeInstance_Volume::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Volume::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type ILifeInstance_Volume::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Volume::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type ILifeInstance_Volume::IZone virtual table[6];
extern __vtbl_ptr_type ILifeInstance_Volume virtual table[8];
extern __vtbl_ptr_type IZoneInstance::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type IZoneInstance::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type IZoneInstance::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type IZoneInstance::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type IZoneInstance::IZone virtual table[6];
extern __vtbl_ptr_type IZoneInstance virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];

void IZoneInstance::~IZoneInstance(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeInstance_Volume, ILifeInstance, 35>::Create();
void CLifeInstance_Volume::~CLifeInstance_Volume(int __in_chrg);
void ILifeInstance_Volume::~ILifeInstance_Volume(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Volume.cpp2Laaaa();

#endif // PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_VOLUME_H
