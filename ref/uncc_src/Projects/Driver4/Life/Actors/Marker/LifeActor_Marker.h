// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_MARKER_LIFEACTOR_MARKER_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_MARKER_LIFEACTOR_MARKER_H

struct CLifeActor_Marker : ILifeActor {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_matrix;
	uint64 m_uid;
	
public:
	CLifeActor_Marker& operator=();
	CLifeActor_Marker();
	CLifeActor_Marker();
	/* vtable[1] */ virtual CLifeActor_Marker(CLifeActor_Marker*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propStream, unsigned int nObjectIndex, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	MAv4 GetPosition();
	MAreal GetHeading();
	MAm4 GetMatrix();
};

extern __vtbl_ptr_type CLifeActor_Marker virtual table[11];
extern CFactory<CLifeActor_Marker,EFactoryType_LifeActor_Marker,ECageType_LifeSystemActors_Small> factory_lifeActor_marker;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void CLifeActor_Marker::~CLifeActor_Marker(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Marker, ILifeActor, 30>::Create();
void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Actors_Marker_LifeActor_Marker.cppTwaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_MARKER_LIFEACTOR_MARKER_H
