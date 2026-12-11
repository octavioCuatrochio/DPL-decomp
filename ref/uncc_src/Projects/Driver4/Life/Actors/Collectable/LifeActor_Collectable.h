// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_COLLECTABLE_LIFEACTOR_COLLECTABLE_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_COLLECTABLE_LIFEACTOR_COLLECTABLE_H

enum EStatus {
	eCollectableStatus_None = 0,
	eCollectableStatus_Available = 1,
	eCollectableStatus_Collected = 2
};

struct CLifeActor_Collectable : ILifeActor, QueryGameInterface<IGetPosition> {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	MAv4 m_attachedOffset;
	int m_type;
	MAreal m_value;
	MAreal m_respawnTime;
	bool m_physical;
	CAutoPtr<ILifeActor,int> m_attachedTo;
	AttractorHandle m_attractorHandle;
	EStatus m_eCollectableStatus;
	uint64 m_uid;
	
public:
	CLifeActor_Collectable& operator=();
	CLifeActor_Collectable();
	CLifeActor_Collectable();
	/* vtable[1] */ virtual CLifeActor_Collectable(CLifeActor_Collectable*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	void SetStatus(EStatus eStatus);
	EStatus GetStatus();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[3] */ virtual MAv4 GetPosition();
private:
	bool CoreCreate();
	MAm4 GetAttachedMatrix();
};

extern __vtbl_ptr_type CLifeActor_Collectable::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeActor_Collectable::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type CLifeActor_Collectable virtual table[11];
extern CFactory<CLifeActor_Collectable,EFactoryType_LifeActor_Collectable,ECageType_LifeSystemActors_Small> factory_lifeActor_collectable;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Collectable, ILifeActor, 30>::Create();
void CLifeActor_Collectable::~CLifeActor_Collectable(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Collectable_LifeActor_Collectable.cppqyaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_COLLECTABLE_LIFEACTOR_COLLECTABLE_H
