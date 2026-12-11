// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_AREA_H
#define PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_AREA_H

struct CAutoPtr<IZoneInstance,int> {
	IZoneInstance *m_pPointer;
	
	CAutoPtr<IZoneInstance,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IZoneInstance,int>& operator=();
	IZoneInstance* operator->();
	IZoneInstance* operator IZoneInstance *();
	bool operator<();
};

extern __vtbl_ptr_type CLifeInstance_Area::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Area::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeInstance_Area::IZone virtual table[6];
extern __vtbl_ptr_type CLifeInstance_Area::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type CLifeInstance_Area::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type CLifeInstance_Area virtual table[6];
extern CFactory<CLifeInstance_Area,EFactoryType_LifeInstance_Area,ECageType_LifeSystem_SmallInstances> factory_lifeInstance_area;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type ILifeInstance_Area::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Area::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type ILifeInstance_Area::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type ILifeInstance_Area::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type ILifeInstance_Area::IZone virtual table[6];
extern __vtbl_ptr_type ILifeInstance_Area virtual table[6];
extern __vtbl_ptr_type IZoneInstance::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type IZoneInstance::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type IZoneInstance::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type IZoneInstance::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type IZoneInstance::IZone virtual table[6];
extern __vtbl_ptr_type IZoneInstance virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];

void IZoneInstance::~IZoneInstance(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeInstance_Area, ILifeInstance, 35>::Create();
void CLifeInstance_Area::~CLifeInstance_Area(int __in_chrg);
void ILifeInstance_Area::~ILifeInstance_Area(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Instances_CLifeInstance_Area.cppaWaaaa();

#endif // PROJECTS_DRIVER4_LIFE_INSTANCES_CLIFEINSTANCE_AREA_H
