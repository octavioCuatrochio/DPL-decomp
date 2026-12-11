// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_WORLDPROP_LIFEACTOR_WORLDPROP_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_WORLDPROP_LIFEACTOR_WORLDPROP_H

struct Instance {
	uint32_t m_orientation;
	uint32_t m_position_x;
	uint32_t m_position_y;
	uint32_t m_position_z;
	
	Instance& operator=();
	Instance();
	Instance();
	PI_HANDLE GetModelHandle();
	uint32_t GetNextGroupInstanceIndex();
	uint32_t GetInstanceType();
	uint32_t GetFlags();
	MAv4 GetPosition();
	MAm4 GetTransform();
	MAm4 GetRotationOnlyTransform();
	MAm4 DecompressTransform();
	void SetModelHandle();
	void SetNextGroupInstanceIndex();
	void SetInstanceType();
	void SetFlags();
	void SetTransform();
};

struct CAutoPtr<IDataObserver,int> {
	IDataObserver *m_pPointer;
	
	CAutoPtr<IDataObserver,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IDataObserver,int>& operator=();
	IDataObserver* operator->();
	IDataObserver* operator IDataObserver *();
	bool operator<();
};

struct IDataObserver {
	__vtbl_ptr_type *$vf18949;
	
	IDataObserver& operator=();
	IDataObserver();
	IDataObserver();
	/* vtable[1] */ virtual IDataObserver(IDataObserver*, int, void);
	/* vtable[2] */ virtual void OnDataEvent();
};

struct SObserverData {
	CAutoPtr<IDataObserver,int> m_observer;
	void *m_user_data;
};

extern __vtbl_ptr_type CLifeActor_WorldProp::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeActor_WorldProp::QueryGameInterface<IGetPhysicsObject> virtual table[4];
extern __vtbl_ptr_type CLifeActor_WorldProp::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeActor_WorldProp::IDataObserver virtual table[4];
extern __vtbl_ptr_type CLifeActor_WorldProp virtual table[21];
extern CFactory<CLifeActor_WorldProp,EFactoryType_LifeActor_WorldProp,ECageType_LifeSystemActors_Medium> factory_lifeActor_worldprop;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IDataObserver virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val);
void CLifeActor_WorldProp::~CLifeActor_WorldProp(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_WorldProp, ILifeActor, 31>::Create();
void IDataObserver::~IDataObserver(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_WorldProp_LifeActor_WorldProp.cppoPaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_WORLDPROP_LIFEACTOR_WORLDPROP_H
