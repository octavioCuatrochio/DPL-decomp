// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_TRAIN_LIFEACTOR_TRAIN_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_TRAIN_LIFEACTOR_TRAIN_H

struct QueryGameInterface<IMovingObject> : IMovingObject, IQueryActorInterface {
};

struct CLifeActor_Train : ILifeActor, ILifeEntity, QueryGameInterface<IGetPosition>, QueryGameInterface<IMovingObject> {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	MAm4 m_TrainToWorld;
	uint64_t m_uid;
	PI_MODEL_HANDLE m_propModelHandle;
	Handle m_propHandle;
	MAreal m_journeyLength;
	MAreal m_targetParameter;
	MAreal m_start_slowing_parameter;
	MAreal m_step_parameter;
	MAreal m_last_update_parameter;
	MAreal m_topSpeed;
	MAreal m_speed;
	MAreal m_direction;
	int m_track;
	int m_updateTimer;
	bool m_visible;
	
public:
	CLifeActor_Train& operator=();
	CLifeActor_Train();
	CLifeActor_Train();
	/* vtable[1] */ virtual CLifeActor_Train(CLifeActor_Train*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects);
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface(EActorInterface eInterface);
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[3] */ virtual MAv4 GetPosition();
	MAreal GetCurrentPathParameter();
	void SetTargetParameter(MAreal targetParameter);
	void SetTopSpeed(MAreal top_speed);
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	bool IsVisible();
private:
	MAv4 GetJourneyPosition(MAreal spline_time);
	void UpdateSplinePosition();
	void UpdateVelocity();
	void UpdatePosition();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CLifeActor_Train::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeActor_Train::QueryGameInterface<IMovingObject> virtual table[15];
extern __vtbl_ptr_type CLifeActor_Train::IQueryActorInterface virtual table[3];
extern __vtbl_ptr_type CLifeActor_Train::QueryGameInterface<IGetPosition> virtual table[5];
extern __vtbl_ptr_type CLifeActor_Train::ILifeEntity virtual table[5];
extern __vtbl_ptr_type CLifeActor_Train virtual table[11];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CLifeActor_Train,EFactoryType_LifeActor_Train,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Train;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

void CLifeActor_Train::~CLifeActor_Train(int __in_chrg);
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void fuz::fixed_list<CLifeActor_Train *, 32, ri::fuz_container_failure_policy>::remove(CLifeActor_Train *&val);
creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Train, ILifeActor, 30>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Train_LifeActor_Train.cppHHaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_TRAIN_LIFEACTOR_TRAIN_H
