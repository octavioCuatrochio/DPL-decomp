// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLEMANAGER_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLEMANAGER_H

enum tVehicleModelUID {
	tVehicleModelUID_First = 0,
	tVehicleModelUID_Maximum = 200,
	tVehicleModelUID_Invalid = 201
};

struct CAutoPtr<IVehicle,int> {
	IVehicle *m_pPointer;
	
	CAutoPtr<IVehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IVehicle,int>& operator=();
	IVehicle* operator->();
	IVehicle* operator IVehicle *();
	bool operator<();
};

struct IInformOnDeletion : IInterface {
	IInformOnDeletion& operator=();
	IInformOnDeletion();
	IInformOnDeletion();
	/* vtable[1] */ virtual IInformOnDeletion(IInformOnDeletion*, int, void);
	/* vtable[2] */ virtual void DeletionNotification();
};

struct CIVehicleManager : IInterface, IChunkDataCoordinator {
protected:
	CVehicleManager *m_pI;
	
public:
	CIVehicleManager& operator=();
	CIVehicleManager();
	/* vtable[1] */ virtual CIVehicleManager(CIVehicleManager*, int, void);
	void Initialise();
	void Step();
	void PostPhysicsStep();
	void Draw(CAutoPtr<IViewport_Draw,int> piVP);
	uint FreeVehicles();
	bool InformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id);
	bool CancelInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id);
	bool CancelAllInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee);
	bool VehicleTypeIsBumped(tVehicleModelUID vt);
	unsigned int GetAllVehicles(CAutoPtr<IVehicle,int> *pVehicles);
	unsigned int GetNumberOfVehicles();
	unsigned int GetNearbyVehicles(MAv4 &v1, CAutoPtr<IVehicle,int> *pFirstVehicle, unsigned int nMaxVehicleToReturn, float fRadius);
	uint GetCurrentSpooledVehicles(tVehicleModelUID *vehicles, uint max);
	void LockMultiCreation(bool set);
	bool NoInstancesRemaining(tVehicleModelUID t);
	bool IsRequired(tVehicleModelUID t);
	bool IsNominated(tVehicleModelUID t);
	bool IsDeprecated(tVehicleModelUID type);
	float GetRandom();
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool immediate_release);
	/* vtable[2] */ virtual void CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID);
	/* vtable[3] */ virtual void NowUnregisteringData(uint16_t entryID);
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t entryID, ESpoolPriority priority);
	/* vtable[6] */ virtual void SetEntityPriority(uint16_t entryID, ESpoolPriority priority);
	/* vtable[7] */ virtual void ResetPreferredCycle();
	bool GetVehicleLighting(CAutoPtr<const IVehicle,int> piv, MAm4 &m4w, ELightingConfig &conf, MAv4 &ambient, SDirLight &lite);
	uint32 GetVehicleZoneMask(CAutoPtr<const IVehicle,int> piv, MAm4 &m4w);
	bool GetHighDetailDrawPermission();
	cQuadDecalBucket* GetBulletholeRTModel(eVehicleRTModel rtm, eVehiclePriority vp, CAutoPtr<IVehicle,int> piv, MAv4 &pos);
	void ReleaseRuntimeModel(eVehicleRTModel rtm, cQuadDecalBucket *&qd);
	void* GetBulletHolder(MAv4 &v);
	void ReleaseBulletHolder(void *pbh);
	void* GetDamageSectionHolder(CAutoPtr<IVehicle,int> v);
	void ReleaseDamageSectionHolder(void *&ptr);
	void* GetMovingPartHolder(CAutoPtr<IVehicle,int> v);
	void ReleaseMovingPartHolder(void *&ptr);
	void* GetAnimatingPanelManager(CAutoPtr<IVehicle,int> v);
	void ReleaseAnimatingPanelManager(void *&ptr);
	void* GetMutableCollisionShape(CAutoPtr<IVehicle,int> v);
	void ReleaseMutableCollisionShape(void *&ptr);
	PHmulti* GetMultibody(CAutoPtr<IVehicle,int> piv, PHobject *pob);
	void HaveFreedMultibody(CAutoPtr<IVehicle,int> piv);
	bool GetMultibodyPanelToken(CAutoPtr<IVehicle,int> v);
	void ReleaseMultibodyPanelToken(CAutoPtr<IVehicle,int> v);
	sWheelPair* GetWheelPair();
	void ReleaseWheelPair(sWheelPair *&ptr);
	CVehicleManager* GetImp();
protected:
	CIVehicleManager();
	void SetImplementation(CVehicleManager *ipI);
};

struct HamsterRandomClass {
private:
	int m_index;
	int m_state[17];
	
public:
	HamsterRandomClass& operator=();
	HamsterRandomClass();
	HamsterRandomClass();
	HamsterRandomClass();
	void seed(int seed);
	int32 asInt32();
	bool asBool();
	uint32 asUInt32();
	float asFloat();
};

struct ICreateVehicle : IDelete<const IVehicle>, IVehicleManager {
	ICreateVehicle& operator=();
	ICreateVehicle();
	ICreateVehicle();
	/* vtable[1] */ virtual ICreateVehicle(ICreateVehicle*, int, void);
	/* vtable[3] */ virtual CAutoPtr<IVehicle,int> CreateVehicle();
	/* vtable[4] */ virtual void PublishAll();
	/* vtable[5] */ virtual CAutoPtr<IVehicle,int> CreateVehicle();
};

enum ELightingConfig {
	LC_AMDIR = 0,
	LC_AMDIR2 = 1,
	LC_AMSPOT = 2,
	LC_NUM = 3
};

enum ESpoolPriority {
	ESpoolPriority_Uninitialised = 0,
	ESpoolPriority_Required = 1,
	ESpoolPriority_Preferred = 2
};

struct CDeleteRuntimeModelContainer : ITask {
private:
	CAutoPtr<IModelContainer,int> m_piContainer;
	
public:
	CDeleteRuntimeModelContainer& operator=();
	CDeleteRuntimeModelContainer();
	/* vtable[1] */ virtual CDeleteRuntimeModelContainer(CDeleteRuntimeModelContainer*, int, void);
	CDeleteRuntimeModelContainer();
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct HAwheel {
	MAm4 m_contactFrame;
	MAv4 m_pointVelocity;
	MAv3 m_rubberDeformation;
	float susCompression;
	uint32 locked : 1;
	uint32 onGrass : 1;
	uint32 hitdynamic : 1;
	uint32 waterdetected : 1;
	uint32 smoking : 1;
	uint32 skidding : 1;
	uint32 ispresent : 1;
	uint32 isdetached : 1;
	uint32 isshot : 1;
	uint32 isforcing : 1;
	uint32 hblocks : 1;
	uint32 steering : 1;
	uint32 driving : 1;
	uint32 pad : 19;
	int32 surfaceType;
	MAreal contactspeed;
	float LF;
	float skiddingAmount;
	float skiddingVelocity;
	
	HAwheel& operator=();
	HAwheel();
	void Log();
	HAwheel();
	void Reset();
};

struct sWheelPair {
	HAwheel wheel[2];
	sPWheel Pwheel[2];
};

enum eVehicleRTModel {
	eVRTMBulletHoles = 0,
	eVRTMBulletHolesGlass = 1,
	eVRTMNumRTModels = 2,
	eVRTBulletHolesFirst = 0,
	eVRTBulletHolesLast = 1,
	eVRTNumBulletholeRTModels = 2
};

struct CAutoPtr<IHandlingInternal,int> {
	IHandlingInternal *m_pPointer;
	
	CAutoPtr<IHandlingInternal,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IHandlingInternal,int>& operator=();
	IHandlingInternal* operator->();
	IHandlingInternal* operator IHandlingInternal *();
	bool operator<();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<float,hamster::CAutoPtr<IVehicle,int> >,fuz::fixed_list_node_pointers> *data;
};

extern cVehicleObjectBufferHolder *gpVehicleObjectBufferHolder;
extern tVehicleModelUID g_DebugDodgyVehicleUse;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4];
extern __vtbl_ptr_type CVehicleManager::IChunkDataCoordinator virtual table[9];
extern __vtbl_ptr_type CVehicleManager::IVehicleManager virtual table[3];
extern __vtbl_ptr_type CVehicleManager virtual table[7];
extern __vtbl_ptr_type CIVehicleManager virtual table[3];
extern __vtbl_ptr_type CIVehicleManager::IChunkDataCoordinator virtual table[9];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CVehicleManager,ESingletonType_VehicleManager,ECageType_End> singleton_VehicleManager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void SetUpVehicleFactoryObjectBuffers();
void ShutdownVehicleFactoryObjectBuffers();
void CVehicleManager::~CVehicleManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void DeleteVehicle<IHandlingInternal, IVehicle>(CAutoPtr<IHandlingInternal,int> &rpiHandling, CAutoPtr<IVehicle,int> &rpiVehicle);
void void DeleteVehicle<IHandlingInternal, IVehicle>(CAutoPtr<IHandlingInternal,int> &rpiHandling, CAutoPtr<const IVehicle,int> &rpiVehicle);
void CIVehicleManager::~CIVehicleManager(int __in_chrg);
void* MakeVehicleFactoryObjectFromBuffer(EFactoryType type);
void ReleaseVehicleFactoryObjectFromBuffer(void *pObj);
void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg);
SVehicleAndDistance* fuz::fixed_vector<{anonymous}::SVehicleAndDistance, 33, ri::fuz_container_failure_policy>::insert(SVehicleAndDistance *at, SVehicleAndDistance &val);
SVehicleAndDistance* {anonymous}::SVehicleAndDistance * __upper_bound<{anonymous}::SVehicleAndDistance *, {anonymous}::SVehicleAndDistance, int>(SVehicleAndDistance *__first, SVehicleAndDistance *__last, SVehicleAndDistance &__val);
creator_function_return_type hamster::CHamsterObjectCreator<CVehicleManager, IVehicleManager>::Create();
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleManager.cppJobaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CVEHICLEMANAGER_H
