// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AITARGET_H
#define PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AITARGET_H

struct CVirtualVehicle : IVirtualVehicle {
private:
	MAv4 m_Position;
	MAv4 m_Velocity;
	MAreal m_fHeading;
	bool m_bIsSafeToDevirtualise;
	bool m_bIsSafeToDevirtualise2;
	bool m_bIsSafeToDevirtualise3;
	bool m_bIsSafeToDevirtualise4;
	unsigned char m_ui8DamageBuffer[128];
	
public:
	CVirtualVehicle& operator=();
	CVirtualVehicle();
	/* vtable[1] */ virtual CVirtualVehicle(CVirtualVehicle*, int, void);
	CVirtualVehicle();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[6] */ virtual MAv4 GetHeadingVector();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[9] */ virtual MAreal GetTopSpeed();
	/* vtable[10] */ virtual MAreal GetBoundingRadius();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[14] */ virtual void SetPosition(MAv4 &v4position);
	/* vtable[15] */ virtual void SetVelocity(MAv4 &v4velocity);
	/* vtable[16] */ virtual void SetHeading(MAreal fHeading);
	/* vtable[17] */ virtual void SetIsSafeToDevirtualise(bool inIsSafe);
	/* vtable[18] */ virtual bool GetIsSafeToDevirtualise();
	/* vtable[19] */ virtual void SetIsSafeToDevirtualise2(bool inIsSafe);
	/* vtable[20] */ virtual bool GetIsSafeToDevirtualise2();
	/* vtable[21] */ virtual void SetIsSafeToDevirtualise3(bool inIsSafe);
	/* vtable[22] */ virtual bool GetIsSafeToDevirtualise3();
	/* vtable[23] */ virtual void SetIsSafeToDevirtualise4(bool inIsSafe);
	/* vtable[24] */ virtual bool GetIsSafeToDevirtualise4();
	/* vtable[25] */ virtual void* GetDamageBufferPtr();
};

struct CLife_AITarget : ISpoolableMissionObject {
private:
	CAutoPtr<AIChaseTargetClass,int> m_pAITargetObject;
	CAutoPtr<ILifeActor,int> m_pActor;
	CAutoPtr<IMovingObject,int> m_pMovingObject;
	MAv4 m_v4Position;
	CAutoPtr<ILifeInstance_Character,int> m_pCharacter;
	uint16 m_refCount;
	CVirtualVehicle m_virtual;
	bool m_useSpoolHandler;
	CSpoolableMissionObject m_spoolHandler;
	
public:
	CLife_AITarget& operator=();
	CLife_AITarget();
	CLife_AITarget();
	/* vtable[1] */ virtual CLife_AITarget(CLife_AITarget*, int, void);
	void SetTarget(CAutoPtr<ILifeActor,int> pActor);
	CAutoPtr<ILifeActor,int> GetCharacterActor();
	CAutoPtr<AIChaseTargetClass,int> GetAIObject();
	MAv4 GetTargetPosition();
	void SetUsed();
	void SetUnused();
	bool IsUsed();
	/* vtable[2] */ virtual bool Create();
	/* vtable[3] */ virtual void Delete();
	/* vtable[4] */ virtual bool IsCoreCreatePossible();
	/* vtable[5] */ virtual void CoreCreate();
	/* vtable[6] */ virtual void CoreDelete();
	/* vtable[7] */ virtual void SetUnowned();
	/* vtable[8] */ virtual bool IsOwned();
	/* vtable[11] */ virtual bool IsWorldObjectCreated();
	/* vtable[13] */ virtual CSpoolableMissionObject* GetSpoolHandler();
	/* vtable[12] */ virtual bool IsCreated();
private:
	void SetCharacterTarget(CAutoPtr<ILifeActor,int> pCharacterActor);
	void SetTargetMovingObject(CAutoPtr<ILifeActor,int> pMovingObject);
	void SetTargetPosition(CAutoPtr<ILifeActor,int> pActor);
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type CLife_AITarget virtual table[15];
extern CFactory<CLife_AITarget,EFactoryType_Life_AITarget,ECageType_Life_AITarget> factory_life_aitarget;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type CVirtualVehicle virtual table[27];
extern __vtbl_ptr_type CSpoolableMissionObject virtual table[15];
extern __vtbl_ptr_type IInterface virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CCagedObjectCreator<CLife_AITarget, CLife_AITarget, 44>::Create();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CLife_AITarget::~CLife_AITarget(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
void CSpoolableMissionObject::~CSpoolableMissionObject(int __in_chrg);
void CVirtualVehicle::~CVirtualVehicle(int __in_chrg);
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void void hamster::SHamsterDelete::operator()<AIChaseTargetClass>(AIChaseTargetClass *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AITarget.cppwOaaaa();

#endif // PROJECTS_DRIVER4_LIFE_AI_VEHICLE_LIFESYSTEM_AITARGET_H
