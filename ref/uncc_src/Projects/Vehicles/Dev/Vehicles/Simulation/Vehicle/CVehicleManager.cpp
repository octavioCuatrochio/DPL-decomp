// STATUS: NOT STARTED

#include "CVehicleManager.h"

struct cVehicleObjectBuffer {
	void *m_pObjectBuffer;
	bool *m_ObjectInUse;
	uint m_nobj;
	size_t m_ObjectSize;
	size_t m_BufferSize;
	uint m_lowestfree;
	
	cVehicleObjectBuffer();
	cVehicleObjectBuffer();
	cVehicleObjectBuffer(cVehicleObjectBuffer*, int, void);
	void Shutdown();
	size_t Initialise();
	void* Get();
	bool Full();
	uint FreeCount();
	uint UsedCount();
	bool Release();
private:
	cVehicleObjectBuffer& operator=();
	cVehicleObjectBuffer();
};

struct cVehicleObjectBufferHolder {
	cVehicleObjectBuffer m_VehicleObjectBuffer;
	cVehicleObjectBuffer m_VehicleProxyObjectBuffer;
	cVehicleObjectBuffer m_HandlingObjectBuffer;
	cVehicleObjectBuffer m_SpecificationObjectBuffer;
	cVehicleObjectBuffer m_SoundSpecificationObjectBuffer;
	
	cVehicleObjectBufferHolder& operator=();
	cVehicleObjectBufferHolder();
	cVehicleObjectBufferHolder(cVehicleObjectBufferHolder*, int, void);
	cVehicleObjectBufferHolder();
	static size_t MAX(/* parameters unknown */);
	void Initialise();
	void Shutdown();
	void* MakeVehicleFactoryObjectFromBuffer(EFactoryType type);
	void ReleaseVehicleFactoryObjectFromBuffer(void *pObj);
	uint FreeVehicleCount();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb14337;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum eState {
	eWaiting = 0,
	ePushing = 1,
	eWaitingForPreferredRegistration = 2
};

struct cVehiclePreferredLoadManager {
private:
	eState m_state;
	MAreal m_timer;
	tVehicleModelUID m_pushee;
	
public:
	cVehiclePreferredLoadManager& operator=();
	cVehiclePreferredLoadManager();
	static MAreal GetRRTime(/* parameters unknown */);
	static MAreal GetTOTime(/* parameters unknown */);
	static MAreal GetFUBARTime(/* parameters unknown */);
	cVehiclePreferredLoadManager();
	cVehiclePreferredLoadManager(cVehiclePreferredLoadManager*, int, void);
	void Reset();
	void Step(float time);
	void Edge(eState newstate);
	tVehicleModelUID GetPushingVehicle();
	eState GetState();
	void ResetCycle();
	void ChangeToRequired();
private:
	bool TimerStep(float dt);
	void SetPushingVehicle(tVehicleModelUID newpushee);
	void FindVehicleToPush();
};

struct SVehicleData {
	CAutoPtr<IVehicle,int> piVehicle;
	CAutoPtr<IHandlingInternal,int> piHandling;
	bool bHasVultures;
};

struct fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SVehicleData& at();
	SVehicleData& at();
	SVehicleData& operator[]();
	SVehicleData& operator[]();
	SVehicleData* begin();
	SVehicleData* begin();
	SVehicleData* end();
	SVehicleData* end();
	reverse_iterator<CVehicleManager::SVehicleData *> rbegin();
	reverse_iterator<const CVehicleManager::SVehicleData *> rbegin();
	reverse_iterator<CVehicleManager::SVehicleData *> rend();
	reverse_iterator<const CVehicleManager::SVehicleData *> rend();
	SVehicleData& front();
	SVehicleData& front();
	SVehicleData& back();
	SVehicleData& back();
	void push_back();
	void pop_back();
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SVehicleData* erase();
	SVehicleData* erase();
	void clear();
	SVehicleData* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SVehicleData* typed_array();
	SVehicleData* typed_array();
	SVehicleData* indexed_pointer();
	SVehicleData* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAutoPtr<IInformOnDeletion,int> {
	IInformOnDeletion *m_pPointer;
	
	CAutoPtr<IInformOnDeletion,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IInformOnDeletion,int>& operator=();
	IInformOnDeletion* operator->();
	IInformOnDeletion* operator IInformOnDeletion *();
	bool operator<();
};

struct sVultureData {
	CAutoPtr<const IVehicle,int> piVehicle;
	CAutoPtr<IInformOnDeletion,int> piVulture;
	uint IODid;
};

struct fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> {
private:
	a4 m_array[192];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	sVultureData& at();
	sVultureData& at();
	sVultureData& operator[]();
	sVultureData& operator[]();
	sVultureData* begin();
	sVultureData* begin();
	sVultureData* end();
	sVultureData* end();
	reverse_iterator<CVehicleManager::sVultureData *> rbegin();
	reverse_iterator<const CVehicleManager::sVultureData *> rbegin();
	reverse_iterator<CVehicleManager::sVultureData *> rend();
	reverse_iterator<const CVehicleManager::sVultureData *> rend();
	sVultureData& front();
	sVultureData& front();
	sVultureData& back();
	sVultureData& back();
	void push_back();
	void pop_back();
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy>& operator=();
	void assign();
	sVultureData* erase();
	sVultureData* erase();
	void clear();
	sVultureData* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	sVultureData* typed_array();
	sVultureData* typed_array();
	sVultureData* indexed_pointer();
	sVultureData* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct cFixedStack<cQuadDecalBucket *,16> {
private:
	cQuadDecalBucket *m_Stack[16];
	cQuadDecalBucket **m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	cQuadDecalBucket*& top();
	void push();
	void pop();
	void pop();
	cQuadDecalBucket*& operator[]();
	cQuadDecalBucket*& operator[]();
	void reset();
	void clear();
	cQuadDecalBucket** raw();
private:
	cFixedStack();
	cFixedStack<cQuadDecalBucket *,16>& operator=();
};

struct sChunkRequest {
	tVehicleModelUID outgoing;
	tVehicleModelUID incoming;
	float age;
};

struct cFixedStack<CVehicleManager::sChunkRequest,12> {
private:
	sChunkRequest m_Stack[12];
	sChunkRequest *m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	sChunkRequest& top();
	void push();
	void pop();
	void pop();
	sChunkRequest& operator[]();
	sChunkRequest& operator[]();
	void reset();
	void clear();
	sChunkRequest* raw();
private:
	cFixedStack();
	cFixedStack<CVehicleManager::sChunkRequest,12>& operator=();
};

struct tRequestList {
	cFixedStack<CVehicleManager::sChunkRequest,12> list;
	
	tRequestList& operator=();
	tRequestList();
	tRequestList();
	void Reset();
	void AgeRequests(float time);
	uint FindOutgoing(tVehicleModelUID outgoing);
	uint FindIncoming(tVehicleModelUID incoming);
	uint FindOldestRequest();
	uint FindYoungestRequest();
	void RemoveRequest(uint i);
};

struct fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[32];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<IVehicle,int>& at();
	CAutoPtr<IVehicle,int>& at();
	CAutoPtr<IVehicle,int>& operator[]();
	CAutoPtr<IVehicle,int>& operator[]();
	CAutoPtr<IVehicle,int>* begin();
	CAutoPtr<IVehicle,int>* begin();
	CAutoPtr<IVehicle,int>* end();
	CAutoPtr<IVehicle,int>* end();
	reverse_iterator<hamster::CAutoPtr<IVehicle,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<IVehicle,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<IVehicle,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<IVehicle,int> *> rend();
	CAutoPtr<IVehicle,int>& front();
	CAutoPtr<IVehicle,int>& front();
	CAutoPtr<IVehicle,int>& back();
	CAutoPtr<IVehicle,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<IVehicle,int>* erase();
	CAutoPtr<IVehicle,int>* erase();
	void clear();
	CAutoPtr<IVehicle,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<IVehicle,int>* typed_array();
	CAutoPtr<IVehicle,int>* typed_array();
	CAutoPtr<IVehicle,int>* indexed_pointer();
	CAutoPtr<IVehicle,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CVehicleManager : ICreateVehicle {
private:
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> m_vVehicles;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> m_vVultures;
	HamsterRandomClass m_Rand;
	uint m_MultisInUse;
	uint m_PanelMultiTokens;
	CAutoPtr<IModelContainer,int> m_piVRTMMC[2];
	cFixedStack<cQuadDecalBucket *,16> m_FreeModels[2];
	cFixedStack<void *,3> m_FreeHolders;
	cVehicleObjectBuffer m_DamageSectionHolders;
	cVehicleObjectBuffer m_MovingPartHolders;
	cVehicleObjectBuffer m_CollisionShapeHolders;
	cVehicleObjectBuffer m_AnimatingPanelManagers;
	cVehicleObjectBuffer m_WheelPairs;
	tRequestList m_HighRequests;
	tRequestList m_LowRequests;
	tRequestList m_Available;
	uint m_DrawHigh;
	bool m_bMultiLock;
	cVehiclePreferredLoadManager m_pref;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> m_vHitlist;
	
public:
	CVehicleManager& operator=();
	CVehicleManager();
	CVehicleManager();
	/* vtable[1] */ virtual CVehicleManager(CVehicleManager*, int, void);
	void Initialise();
	bool InformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id);
	bool CancelInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id);
	bool CancelAllInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee);
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool immediate_release);
	/* vtable[2] */ virtual void CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID);
	/* vtable[3] */ virtual void NowUnregisteringData(uint16_t entryID);
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority);
	/* vtable[6] */ virtual void SetEntityPriority(uint16_t entryID, ESpoolPriority priority);
	/* vtable[7] */ virtual void ResetPreferredCycle();
	uint FreeVehicles();
	bool VehicleTypeIsBumped(tVehicleModelUID type);
	unsigned int GetAllVehicles(CAutoPtr<IVehicle,int> *pVehicles);
	unsigned int GetNumberOfVehicles();
	unsigned int GetNearbyVehicles(MAv4 &v4Position, CAutoPtr<IVehicle,int> *pVehicles, unsigned int nMaxVehiclesToReturn, float fRadius);
	uint GetCurrentSpooledVehicles(tVehicleModelUID *vehicles, uint max);
	bool NoInstancesRemaining(tVehicleModelUID type);
	bool IsRequired(tVehicleModelUID type);
	bool IsNominated(tVehicleModelUID type);
	bool IsDeprecated(tVehicleModelUID type);
	void LockMultiCreation(bool set);
	float GetRandom();
	cQuadDecalBucket* GetBulletholeRTModel(eVehicleRTModel type, MAv4 &pos);
	void ReleaseRuntimeModel(eVehicleRTModel type, cQuadDecalBucket *&pModel);
	void* GetBulletHolder(MAv4 &pos);
	void ReleaseBulletHolder(void *pholder);
	void* GetDamageSectionHolder(CAutoPtr<IVehicle,int> piApplicant);
	void ReleaseDamageSectionHolder(void *&ptr);
	void* GetMovingPartHolder(CAutoPtr<IVehicle,int> piApplicant);
	void ReleaseMovingPartHolder(void *&ptr);
	void* GetAnimatingPanelManager(CAutoPtr<IVehicle,int> piApplicant);
	void ReleaseAnimatingPanelManager(void *&ptr);
	void* GetMutableCollisionShape(CAutoPtr<IVehicle,int> piApplicant);
	void ReleaseMutableCollisionShape(void *&ptr);
	bool GetMultibodyPanelToken();
	void ReleaseMultibodyPanelToken();
	sWheelPair* GetWheelPair();
	void ReleaseWheelPair(sWheelPair *&pRel);
	void* GetLampStateHolder();
	void ReleaseLampStateHolder(void *&ptr);
	bool GetVehicleLighting(MAm4 &m4VehicleMatrix, ELightingConfig &conf, MAv4 &ambient, SDirLight &dlite);
	uint32 GetVehicleZoneMask();
	bool GetHighDetailDrawPermission();
	PHmulti* GetMultibody(CAutoPtr<IVehicle,int> piVehicle, PHobject *pObj);
	void HaveFreedMultibody();
	void Step();
	/* vtable[4] */ virtual void PublishAll();
	void PostPhysicsStep();
	void Draw(CAutoPtr<IViewport_Draw,int> piDraw);
	/* vtable[3] */ virtual CAutoPtr<IVehicle,int> CreateVehicle(void *pData, tVehicleModelUID eType);
	/* vtable[5] */ virtual CAutoPtr<IVehicle,int> CreateVehicle();
	/* vtable[2] */ virtual void DeleteObject(CAutoPtr<const IVehicle,int> &rpiVehicle);
private:
	pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > CreateUninitialisedVehicle(tVehicleModelUID &eType);
	void FeedTheVultures(CAutoPtr<const IVehicle,int> piOutgoing);
	void RemoveFromAllLists(tVehicleModelUID removeme);
	void StartupVehicleSpooling();
	void ShutdownVehicleSpooling();
	void UpdateSpoolingFun();
	tVehicleModelUID GetNextVehicleToSpool();
	tVehicleModelUID GetNextVehicleToDrop();
	void SetupOutgoingVehicleType(tVehicleModelUID outgoing);
	float InitiateIncoming(tVehicleModelUID incoming);
	bool ForceFreeSlot(tVehicleModelUID type);
public:
	tVehicleModelUID GetYoungestPreferredVehicle();
	float GetPreferredAge(tVehicleModelUID type);
	uint GetNumberOfPreferredVehicles();
private:
	void MarkForRemoval(CAutoPtr<IVehicle,int> piVehicle);
	void RemoveFromMarkList(CAutoPtr<IVehicle,int> piVehicle);
};

struct iterator_facade<boost::reverse_iterator<CVehicleManager::sVultureData *>,CVehicleManager::sVultureData,boost::random_access_traversal_tag,CVehicleManager::sVultureData &,int> {
	iterator_facade<boost::reverse_iterator<CVehicleManager::sVultureData *>,CVehicleManager::sVultureData,boost::random_access_traversal_tag,CVehicleManager::sVultureData &,int>& operator=();
	iterator_facade();
	iterator_facade();
private:
	reverse_iterator<CVehicleManager::sVultureData *>& derived();
	reverse_iterator<CVehicleManager::sVultureData *>& derived();
public:
	sVultureData& operator*();
	sVultureData* operator->();
	operator_brackets_proxy<boost::reverse_iterator<CVehicleManager::sVultureData *> > operator[]();
	reverse_iterator<CVehicleManager::sVultureData *>& operator++();
	reverse_iterator<CVehicleManager::sVultureData *> operator++();
	reverse_iterator<CVehicleManager::sVultureData *>& operator--();
	reverse_iterator<CVehicleManager::sVultureData *> operator--();
	reverse_iterator<CVehicleManager::sVultureData *>& operator+=();
	reverse_iterator<CVehicleManager::sVultureData *>& operator-=();
	reverse_iterator<CVehicleManager::sVultureData *> operator-();
};

struct iterator_adaptor<boost::reverse_iterator<CVehicleManager::sVultureData *>,CVehicleManager::sVultureData *,boost::use_default,boost::use_default,boost::use_default,boost::use_default> : iterator_facade<boost::reverse_iterator<CVehicleManager::sVultureData *>,CVehicleManager::sVultureData,boost::random_access_traversal_tag,CVehicleManager::sVultureData &,int> {
private:
	sVultureData *m_iterator;
	
public:
	iterator_adaptor<boost::reverse_iterator<CVehicleManager::sVultureData *>,CVehicleManager::sVultureData *,boost::use_default,boost::use_default,boost::use_default,boost::use_default>& operator=();
	iterator_adaptor();
	iterator_adaptor();
	iterator_adaptor();
	sVultureData*& base();
protected:
	sVultureData*& base_reference();
	sVultureData*& base_reference();
private:
	sVultureData& dereference();
	void advance();
	void increment();
	void decrement();
};

struct reverse_iterator<CVehicleManager::sVultureData *> : iterator_adaptor<boost::reverse_iterator<CVehicleManager::sVultureData *>,CVehicleManager::sVultureData *,boost::use_default,boost::use_default,boost::use_default,boost::use_default> {
	reverse_iterator<CVehicleManager::sVultureData *>& operator=();
	reverse_iterator();
	reverse_iterator();
	reverse_iterator();
private:
	sVultureData& dereference();
	void increment();
	void decrement();
	void advance();
};

struct SHamsterObject_OnHeap<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager> {
	SHamsterObject_OnHeap<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager>,hamster::SHamsterObject_InCage<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager,ECageType_End> > : SHamsterObject_OnHeap<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager> {
};

struct CHamsterObject<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager>,hamster::SHamsterObject_InCage<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager,ECageType_End> > {
};

struct CSingleton<CVehicleManager,ESingletonType_VehicleManager,ECageType_End> : CHamsterObject<CVehicleManager,hamster::ESingletonType,ESingletonType_VehicleManager,IVehicleManager,ECageType_End> {
};

struct SVehicleAndDistance {
	CVehicleManipulator piVehicle;
	float fDistanceSquared;
	
	SVehicleAndDistance& operator=(SVehicleAndDistance*, SVehicleAndDistance&, void);
	SVehicleAndDistance(SVehicleAndDistance*, SVehicleAndDistance&, void);
	SVehicleAndDistance(SVehicleAndDistance*, CAutoPtr<IVehicle,int>, float, void);
	bool operator<(SVehicleAndDistance*, SVehicleAndDistance&, void);
};

typedef fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> TVehicleAndDistanceVector;

struct fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> {
private:
	a4 m_array[66];
	size_t m_size;
	
public:
	fixed_vector(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	fixed_vector(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, SVehicleAndDistance&, void);
	fixed_vector(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>&, void);
	fixed_vector(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, int, void);
	size_t size(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	bool empty(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	size_t capacity(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	size_t max_size(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance& at(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, void);
	SVehicleAndDistance& at(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, void);
	SVehicleAndDistance& operator[](fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, void);
	SVehicleAndDistance& operator[](fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, void);
	SVehicleAndDistance* begin(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance* begin(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance* end(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance* end(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	reverse_iterator<{anonymous}::SVehicleAndDistance *> rbegin(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	reverse_iterator<const {anonymous}::SVehicleAndDistance *> rbegin(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	reverse_iterator<{anonymous}::SVehicleAndDistance *> rend(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	reverse_iterator<const {anonymous}::SVehicleAndDistance *> rend(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance& front(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance& front(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance& back(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance& back(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	void push_back(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, SVehicleAndDistance&, void);
	void pop_back(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>& operator=(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>&, void);
	void assign(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, SVehicleAndDistance&, void);
	SVehicleAndDistance* erase(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, SVehicleAndDistance*, void);
	SVehicleAndDistance* erase(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, SVehicleAndDistance*, SVehicleAndDistance*, void);
	void clear(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance* insert(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, SVehicleAndDistance*, SVehicleAndDistance&, void);
	void insert(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, SVehicleAndDistance*, unsigned int, SVehicleAndDistance&, void);
	void resize(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, SVehicleAndDistance&, void);
	void reserve(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, void);
	void swap(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>&, void);
private:
	SVehicleAndDistance* typed_array(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance* typed_array(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, void);
	SVehicleAndDistance* indexed_pointer(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, void);
	SVehicleAndDistance* indexed_pointer(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, unsigned int, void);
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>&, void);
	bool less(fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>*, fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy>&, void);
};

typedef pair<float,hamster::CAutoPtr<IVehicle,int> > distanceSquaredAndVehiclePointerPair;

struct pair<float,hamster::CAutoPtr<IVehicle,int> > {
	MAreal first;
	CAutoPtr<IVehicle,int> second;
};

struct fixed_node<pair<float,hamster::CAutoPtr<IVehicle,int> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	distanceSquaredAndVehiclePointerPair value;
};

struct fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[128];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static distanceSquaredAndVehiclePointerPair& get_node_value(/* parameters unknown */);
	static distanceSquaredAndVehiclePointerPair& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<float,hamster::CAutoPtr<IVehicle,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<float,hamster::CAutoPtr<IVehicle,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	distanceSquaredAndVehiclePointerPair& front();
	distanceSquaredAndVehiclePointerPair& front();
	distanceSquaredAndVehiclePointerPair& back();
	distanceSquaredAndVehiclePointerPair& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	distanceSquaredAndVehiclePointerPair& operator*();
	distanceSquaredAndVehiclePointerPair* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float, hamster::CAutoPtr<IVehicle, int> >, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	distanceSquaredAndVehiclePointerPair& operator*();
	distanceSquaredAndVehiclePointerPair* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > {
	CAutoPtr<IHandlingInternal,int> first;
	CAutoPtr<const IVehicleSpecification,int> second;
};

struct pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > {
	CAutoPtr<IVehicle,int> first;
	pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > second;
};

cVehicleObjectBufferHolder *gpVehicleObjectBufferHolder = NULL;
tVehicleModelUID g_DebugDodgyVehicleUse = tVehicleModelUID_Invalid;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer,
		/* .__delta2 = */ -12392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CDeleteRuntimeModelContainer::AreYouDoneYet,
		/* .__delta2 = */ -12344
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicleManager::IChunkDataCoordinator virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::NominateReleaseEntryID,
		/* .__delta2 = */ -10704
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::CancelNominatedRelease,
		/* .__delta2 = */ -5152
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::NowUnregisteringData,
		/* .__delta2 = */ -4952
	},
	/* [4] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::NowUnregisteringData,
		/* .__delta2 = */ -4888
	},
	/* [5] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::RegistrationCompleted,
		/* .__delta2 = */ -4824
	},
	/* [6] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::SetEntityPriority,
		/* .__delta2 = */ -8064
	},
	/* [7] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::ResetPreferredCycle,
		/* .__delta2 = */ -4720
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicleManager::IVehicleManager virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::~CVehicleManager,
		/* .__delta2 = */ -23608
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CVehicleManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::~CVehicleManager,
		/* .__delta2 = */ -23608
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::DeleteObject,
		/* .__delta2 = */ -15872
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::CreateVehicle,
		/* .__delta2 = */ -18112
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::PublishAll,
		/* .__delta2 = */ -6192
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleManager::CreateVehicle,
		/* .__delta2 = */ -16504
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CIVehicleManager virtual table[3];

__vtbl_ptr_type CIVehicleManager::IChunkDataCoordinator virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CIVehicleManager::NominateReleaseEntryID,
		/* .__delta2 = */ -1808
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CIVehicleManager::CancelNominatedRelease,
		/* .__delta2 = */ -1752
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CIVehicleManager::NowUnregisteringData,
		/* .__delta2 = */ -1696
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CIVehicleManager::NowUnregisteringData,
		/* .__delta2 = */ -1640
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CIVehicleManager::RegistrationCompleted,
		/* .__delta2 = */ -1584
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CIVehicleManager::SetEntityPriority,
		/* .__delta2 = */ -1528
	},
	/* [7] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CIVehicleManager::ResetPreferredCycle,
		/* .__delta2 = */ -1472
	},
	/* [8] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CVehicleManager,ESingletonType_VehicleManager,ECageType_End> singleton_VehicleManager;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

void SetUpVehicleFactoryObjectBuffers() {}

void ShutdownVehicleFactoryObjectBuffers() {}

void cVehicleObjectBufferHolder::Initialise() {
	cVehicleObjectBuffer *this;
	size_t objectsize;
	uint i;
	size_t objectsize;
	uint i;
	size_t objectsize;
	uint i;
	size_t objectsize;
	uint i;
	size_t objectsize;
	uint i;
}

void cVehicleObjectBufferHolder::ReleaseVehicleFactoryObjectFromBuffer(void *pObj) {
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
}

void* cVehicleObjectBufferHolder::MakeVehicleFactoryObjectFromBuffer(EFactoryType type) {
	void *pmemory;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	cVehicleObjectBuffer *this;
	uint i;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

void cVehiclePreferredLoadManager::Step(float time) {
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
}

void cVehiclePreferredLoadManager::FindVehicleToPush() {
	tVehicleModelUID buffy[12];
	uint num;
	tVehicleModelUID notme;
	tVehicleModelUID gamechoice;
	uint r;
	uint rch;
	uint newbie;
	int index;
	uint i;
	uint index;
	int index;
	uint index;
	int index;
	uint index;
	int index;
}

void CVehicleManager::~CVehicleManager(int __in_chrg) {
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	int32 i;
	cFixedStack<cQuadDecalBucket *,16> *this;
	cFixedStack<cQuadDecalBucket *,16> *this;
	cFixedStack<cQuadDecalBucket *,16> *this;
	CAutoPtr<IModelContainer,int> *this;
	size_t size;
	size_t size;
	size_t size;
	ICreateVehicle *this;
	int __in_chrg;
	int __in_chrg;
	IDelete<const IVehicle> *this;
	IInterface *this;
	int __in_chrg;
}

void CVehicleManager::Initialise() {
	SRTModel createmodel;
	static short unsigned int containerIDs[2] = {
		/* [0] = */ 1085,
		/* [1] = */ 1086
	};
	tRequestList *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tRequestList *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tRequestList *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	HamsterRandomClass *this;
	int seed;
	int i;
	int32 i;
	size_t objectsize;
	uint i;
	size_t objectsize;
	uint i;
	size_t objectsize;
	uint i;
	size_t objectsize;
	uint i;
	uint i;
	int32 i;
	PI_MATERIAL_HANDLE mhdl;
	CAutoPtr<IModelContainer,int> *this;
	cFixedStack<cQuadDecalBucket *,16> *this;
	int32 j;
	cFixedStack<cQuadDecalBucket *,16> *this;
}

unsigned int CVehicleManager::GetNearbyVehicles(MAv4 &v4Position, CAutoPtr<IVehicle,int> *pVehicles, unsigned int nMaxVehiclesToReturn, float fRadius) {
	TVehicleAndDistanceVector vDistances;
	float fRadiusSquared;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	MAv4 v4Offset;
	float fDistanceSquared;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	MAv4 &rhs;
	MAv4 *this;
	SVehicleAndDistance vehicleAndDistance;
	SVehicleAndDistance *iInsertionPoint;
	float fDistanceSquaredIn;
	size_t index;
	SVehicleAndDistance *i;
	size_t size;
}

void CVehicleManager::Step() {
	uint sanity;
	static uint stepcount = 0;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	CVehicleManager *this;
	int i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	uint i;
	tVehicleModelUID type;
	int index;
}

bool CVehicleManager::InformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id) {
	SVehicleData *i;
	CAutoPtr<IVehicle,int> &lhs;
	uint IODidIn;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
}

bool CVehicleManager::CancelInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id) {
	reverse_iterator<CVehicleManager::sVultureData *> i;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	size_t index;
}

bool CVehicleManager::CancelAllInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee) {
	reverse_iterator<CVehicleManager::sVultureData *> i;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	size_t index;
}

static void __tcf_0() {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void CVehicleManager::Draw(CAutoPtr<IViewport_Draw,int> piDraw) {
	MAv4 mav4CameraPosition;
	MAv4 mav4CameraFacingVector;
	GameCamera *pCameraInstance;
	static fixed_list<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,ri::fuz_container_failure_policy> sortedVehicleDrawList;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	MAm4 m4CameraMatrix;
	MAreal dummy;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	MAreal cameraToVehicleDistanceSquared;
	MAreal result;
	distanceSquaredAndVehiclePointerPair distSquaredWithVehiclePointer;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_node_pointers *at_prev;
	fixed_node<pair<float,hamster::CAutoPtr<IVehicle,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<pair<float,hamster::CAutoPtr<IVehicle,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<float,hamster::CAutoPtr<IVehicle,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<float,hamster::CAutoPtr<IVehicle,int> >,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

CAutoPtr<IVehicle,int> CVehicleManager::CreateVehicle(tVehicleModelUID eType, MAv4 position, MAreal fHeading, bool bsnapterrain, bool bsnapphysics, bool bnetworkpublish) {
	MAq qOrientation;
	pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > pairVehicleAndStuff;
	bool snapToTerrainFailed;
	bool bSnapToWaterSucceded;
	float fWaterCheckHeight;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	long int dummy;
	MAv3 v3WaterCheckPos;
	MAv2 v2CheckPos;
	float fWaterHeight;
	MAv3 *this;
	MAv4 &rhs;
	MAv4 &rhs;
	MAv4 &rhs;
	STerrainInformation *pResult;
	MAreal RH;
	MAv4 *this;
	MAreal s;
	MAreal dummy;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	PHLineCollisionParameters params;
	PHLineCollisionResult result;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	IHandlingInternal *p;
	IHandling *from;
	IHandlingInternal *p;
	IHandling *from;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<IVehicle,int> CVehicleManager::CreateVehicle(void *pData, tVehicleModelUID eType) {
	pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > pairVehicleAndStuff;
	sVehicleDataHeader *this;
	sVehicleDataHeader *this;
	sVehicleDataHeader *this;
	sVehicleDataHeader *this;
	IHandlingInternal *p;
	IHandling *from;
	IHandlingInternal *p;
	IHandling *from;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
}

void CVehicleManager::DeleteObject(CAutoPtr<const IVehicle,int> &rpiVehicle) {
	CAutoPtr<const IVehicle,int> rpiVI;
	SVehicleData *i;
	CAutoPtr<IHandlingInternal,int> rpiHandling;
	CAutoPtr<IVehicle,int> &lhs;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CVehicleManager *this;
	int i;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	SVehicleData *remove;
	size_t index;
	SVehicleData *from;
	size_t size;
	CAutoPtr<const IVehicle,int> *this;
}

pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > CVehicleManager::CreateUninitialisedVehicle(tVehicleModelUID &eType) {
	CAutoPtr<const IVehicleSpecification,int> piSpecification;
	pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > *this;
	pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > *this;
	pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > *this;
	pair<hamster::CAutoPtr<IVehicle,int>,pair<hamster::CAutoPtr<IHandlingInternal,int>,hamster::CAutoPtr<const IVehicleSpecification,int> > > *this;
}

PHmulti* CVehicleManager::GetMultibody(CAutoPtr<IVehicle,int> piVehicle, PHobject *pObj) {
	eVehiclePriority pri;
	PHmulti *pMulti;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
}

cQuadDecalBucket* CVehicleManager::GetBulletholeRTModel(eVehicleRTModel type, MAv4 &pos) {
	cQuadDecalBucket *pbucket;
	cFixedStack<cQuadDecalBucket *,16> *this;
	CAutoPtr<IVehicle,int> piVictim;
	MAreal maxLsq;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal result;
	cFixedStack<cQuadDecalBucket *,16> *this;
	cFixedStack<cQuadDecalBucket *,16> *this;
	cFixedStack<cQuadDecalBucket *,16> *this;
	cQuadDecalBucket *this;
}

void* CVehicleManager::GetBulletHolder(MAv4 &pos) {
	void *pholder;
	cFixedStack<void *,3> *this;
	CAutoPtr<IVehicle,int> piVictim;
	MAreal maxLsq;
	CAutoPtr<IVehicle,int> piVictim2;
	uint minnum;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	uint held;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal result;
	CAutoPtr<IVehicle,int> *this;
}

void* CVehicleManager::GetDamageSectionHolder(CAutoPtr<IVehicle,int> piApplicant) {
	void *ret;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	eVehicleControl pri;
	CAutoPtr<IVehicle,int> piRobbee;
	MAm4 matcam;
	MAreal furthest;
	MAreal result;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	eVehicleControl pri2;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	MAv4 diff;
	MAreal check;
	CAutoPtr<IVehicle,int> *this;
	MAreal result;
	MAreal x;
	MAreal s;
	MAreal dummy;
	MAreal result;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	CVehicleManager *this;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void* CVehicleManager::GetMovingPartHolder(CAutoPtr<IVehicle,int> piApplicant) {
	void *ret;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	eVehicleControl pri;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

void* CVehicleManager::GetAnimatingPanelManager(CAutoPtr<IVehicle,int> piApplicant) {
	void *ret;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	eVehicleControl pri;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

void* CVehicleManager::GetMutableCollisionShape(CAutoPtr<IVehicle,int> piApplicant) {
	void *ret;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	eVehicleControl pri;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

sWheelPair* CVehicleManager::GetWheelPair() {
	sWheelPair *pRet;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
	void *place;
}

uint16_t CVehicleManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool immediate_release) {
	tVehicleModelUID outgoing;
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	int index;
	CVehicleManager *this;
	tVehicleModelUID type;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	CVehicleManager *this;
	tVehicleModelUID type;
	uint i;
	int index;
	CVehicleManager *this;
	CVehicleManager *this;
	CVehicleManager *this;
	CVehicleManager *this;
	uint evict;
	uint mind;
	float mage;
	uint i;
	int index;
	int index;
	int index;
	CVehicleManager *this;
	CVehicleManager *this;
	uint inavail;
	tVehicleModelUID in;
	uint i;
	int index;
	uint i;
	int index;
}

void CVehicleManager::RemoveFromAllLists(tVehicleModelUID removeme) {
	uint doubt;
	tRequestList *this;
	tVehicleModelUID outgoing;
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tRequestList *this;
	uint i;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tVehicleModelUID outgoing;
	uint i;
	int index;
	tVehicleModelUID outgoing;
	uint i;
	int index;
	tRequestList *this;
	uint i;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tVehicleModelUID outgoing;
	uint i;
	int index;
	tVehicleModelUID incoming;
	uint i;
	int index;
	tRequestList *this;
	uint i;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tVehicleModelUID incoming;
	uint i;
	int index;
}

void CVehicleManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {
	uint i;
	tRequestList *this;
	tVehicleModelUID incoming;
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tRequestList *this;
	uint i;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	tVehicleModelUID incoming;
	uint i;
	int index;
	tVehicleModelUID incoming;
	uint i;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	uint i;
	int index;
	tVehicleModelUID type;
	tRequestList *this;
	tVehicleModelUID incoming;
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	CVehicleManager *this;
	tVehicleModelUID type;
	tVehicleModelUID in;
	tVehicleModelUID incoming;
	uint i;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	uint i;
	int index;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

void void DeleteVehicle<IHandlingInternal, IVehicle>(CAutoPtr<IHandlingInternal,int> &rpiHandling, CAutoPtr<IVehicle,int> &rpiVehicle) {
	CAutoPtr<ICharacter,int> piDriver;
	CAutoPtr<ICharacter,int> chars[8];
	uint nchars;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
	uint i;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> &rcpToCopy;
	CAutoPtr<IVehicle,int> &from;
	CAutoPtr<IHandlingInternal,int> *this;
	CAutoPtr<IHandlingInternal,int> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> &r;
	CAutoPtr<IHandlingInternal,int> *this;
	CAutoPtr<IHandlingInternal,int> &r;
}

void void DeleteVehicle<IHandlingInternal, IVehicle>(CAutoPtr<IHandlingInternal,int> &rpiHandling, CAutoPtr<const IVehicle,int> &rpiVehicle) {
	CAutoPtr<ICharacter,int> piDriver;
	CAutoPtr<ICharacter,int> chars[8];
	uint nchars;
	CAutoPtr<const IVehicle,int> *this;
	CAutoPtr<const IVehicle,int> *this;
	uint i;
	CAutoPtr<const IVehicle,int> *this;
	CAutoPtr<IHandlingInternal,int> *this;
	CAutoPtr<IHandlingInternal,int> *this;
	CAutoPtr<const IVehicle,int> *this;
	CAutoPtr<const IVehicle,int> &r;
	CAutoPtr<IHandlingInternal,int> *this;
	CAutoPtr<IHandlingInternal,int> &r;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

int32 HamsterRandomClass::asInt32() {}

void CIVehicleManager::~CIVehicleManager(int __in_chrg) {
	IInterface *this;
}

CVehicleManager* CIVehicleManager::GetImp() {}

CIVehicleManager* CIVehicleManager::CIVehicleManager() {
	IInterface *this;
}

void CIVehicleManager::SetImplementation(CVehicleManager *ipI) {}

void cVehicleObjectBuffer::Shutdown() {}

HAwheel* HAwheel::HAwheel() {
	MAm4 *this;
	MAm4 *this;
}

void* MakeVehicleFactoryObjectFromBuffer(EFactoryType type) {}

void ReleaseVehicleFactoryObjectFromBuffer(void *pObj) {}

void cVehicleObjectBufferHolder::Shutdown() {}

uint cVehicleObjectBufferHolder::FreeVehicleCount() {
	cVehicleObjectBuffer *this;
	uint count;
	uint i;
}

CVehicleManager* CVehicleManager::CVehicleManager() {
	ICreateVehicle *this;
	IDelete<const IVehicle> *this;
	IInterface *this;
	CVehicleManager *ipI;
}

void CVehicleManager::LockMultiCreation(bool set) {}

void* CVehicleManager::GetLampStateHolder() {}

void CVehicleManager::ReleaseLampStateHolder(void *&ptr) {}

void CVehicleManager::FeedTheVultures(CAutoPtr<const IVehicle,int> piOutgoing) {
	reverse_iterator<CVehicleManager::sVultureData *> i;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::sVultureData,64,ri::fuz_container_failure_policy> *this;
	size_t index;
}

tVehicleModelUID CVehicleManager::GetYoungestPreferredVehicle() {
	uint newbie;
	int index;
}

float CVehicleManager::GetPreferredAge(tVehicleModelUID type) {
	uint index;
	int index;
}

uint CVehicleManager::GetNumberOfPreferredVehicles() {
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
}

void CVehicleManager::MarkForRemoval(CAutoPtr<IVehicle,int> piVehicle) {
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CVehicleManager::RemoveFromMarkList(CAutoPtr<IVehicle,int> piVehicle) {
	int i;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IVehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

void cVehiclePreferredLoadManager::Edge(eState newstate) {}

bool cVehiclePreferredLoadManager::TimerStep(float dt) {}

void cVehiclePreferredLoadManager::SetPushingVehicle(tVehicleModelUID newpushee) {}

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	bool bDone;
	CAutoPtr<IModelContainer,int> *this;
}

float CVehicleManager::GetRandom() {}

unsigned int CVehicleManager::GetAllVehicles(CAutoPtr<IVehicle,int> *pVehicles) {
	int n;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
}

unsigned int CVehicleManager::GetNumberOfVehicles() {}

SVehicleAndDistance* fuz::fixed_vector<{anonymous}::SVehicleAndDistance, 33, ri::fuz_container_failure_policy>::insert(SVehicleAndDistance *at, SVehicleAndDistance &val) {
	fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> *this;
	SVehicleAndDistance &val;
	fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> *this;
	SVehicleAndDistance &from;
	SVehicleAndDistance *at_ptr;
	size_t num_to_move;
	fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> *this;
	fixed_vector<{anonymous}::SVehicleAndDistance,33,ri::fuz_container_failure_policy> *this;
	SVehicleAndDistance *from;
	size_t size;
	SVehicleAndDistance *from;
	SVehicleAndDistance *to_iterator;
	SVehicleAndDistance *from_iterator;
}

void CVehicleManager::PublishAll() {
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
}

void CVehicleManager::PostPhysicsStep() {
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
}

uint CVehicleManager::FreeVehicles() {
	uint count;
	uint i;
}

void CVehicleManager::HaveFreedMultibody() {}

void CVehicleManager::ReleaseRuntimeModel(eVehicleRTModel type, cQuadDecalBucket *&pModel) {
	cFixedStack<cQuadDecalBucket *,16> *this;
	cQuadDecalBucket *&_Val;
}

void CVehicleManager::ReleaseBulletHolder(void *pholder) {}

void CVehicleManager::ReleaseDamageSectionHolder(void *&ptr) {
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
}

void CVehicleManager::ReleaseMovingPartHolder(void *&ptr) {
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
}

void CVehicleManager::ReleaseAnimatingPanelManager(void *&ptr) {
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
}

void CVehicleManager::ReleaseMutableCollisionShape(void *&ptr) {
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
}

bool CVehicleManager::GetMultibodyPanelToken() {}

void CVehicleManager::ReleaseMultibodyPanelToken() {}

void CVehicleManager::ReleaseWheelPair(sWheelPair *&pRel) {
	cVehicleObjectBuffer *this;
	void *pObj;
	uint8 *ptr;
	uint i;
}

bool CVehicleManager::GetVehicleLighting(MAm4 &m4VehicleMatrix, ELightingConfig &conf, MAv4 &ambient, SDirLight &dlite) {
	Illumination lighting;
	MAm4 *this;
}

uint32 CVehicleManager::GetVehicleZoneMask() {}

bool CVehicleManager::GetHighDetailDrawPermission() {}

void CVehicleManager::StartupVehicleSpooling() {}

void CVehicleManager::ShutdownVehicleSpooling() {}

uint CVehicleManager::GetCurrentSpooledVehicles(tVehicleModelUID *vehicles, uint max) {}

tVehicleModelUID CVehicleManager::GetNextVehicleToSpool() {}

tVehicleModelUID CVehicleManager::GetNextVehicleToDrop() {}

void CVehicleManager::SetupOutgoingVehicleType(tVehicleModelUID outgoing) {}

void CVehicleManager::UpdateSpoolingFun() {}

float CVehicleManager::InitiateIncoming(tVehicleModelUID incoming) {}

bool CVehicleManager::NoInstancesRemaining(tVehicleModelUID type) {
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
}

bool CVehicleManager::IsRequired(tVehicleModelUID type) {}

bool CVehicleManager::IsNominated(tVehicleModelUID type) {}

bool CVehicleManager::IsDeprecated(tVehicleModelUID type) {
	CVehicleManager *this;
	tVehicleModelUID type;
}

bool CVehicleManager::VehicleTypeIsBumped(tVehicleModelUID type) {}

bool CVehicleManager::ForceFreeSlot(tVehicleModelUID type) {}

void CVehicleManager::tRequestList::AgeRequests(float time) {
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
}

uint CVehicleManager::tRequestList::FindOutgoing(tVehicleModelUID outgoing) {
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
}

uint CVehicleManager::tRequestList::FindIncoming(tVehicleModelUID incoming) {
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
}

uint CVehicleManager::tRequestList::FindOldestRequest() {
	float mage;
	uint maxd;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
}

uint CVehicleManager::tRequestList::FindYoungestRequest() {
	float mage;
	uint mind;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	uint i;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	int index;
}

void CVehicleManager::tRequestList::RemoveRequest(uint i) {
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
}

void CVehicleManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
}

void CVehicleManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {}

void CVehicleManager::NowUnregisteringData(uint16_t entryID) {}

void CVehicleManager::RegistrationCompleted(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority) {
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
}

void CVehicleManager::ResetPreferredCycle() {}

void CIVehicleManager::Initialise() {}

void CIVehicleManager::Step() {}

void CIVehicleManager::PostPhysicsStep() {
	CVehicleManager *this;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
}

void CIVehicleManager::Draw(CAutoPtr<IViewport_Draw,int> piVP) {}

uint CIVehicleManager::FreeVehicles() {
	uint count;
	uint i;
}

bool CIVehicleManager::InformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id) {}

bool CIVehicleManager::CancelInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee, CAutoPtr<const IVehicle,int> piSubject, uint id) {}

bool CIVehicleManager::CancelAllInformOfDeletion(CAutoPtr<IInformOnDeletion,int> piInformee) {}

bool CIVehicleManager::VehicleTypeIsBumped(tVehicleModelUID vt) {}

unsigned int CIVehicleManager::GetNearbyVehicles(MAv4 &v1, CAutoPtr<IVehicle,int> *pFirstVehicle, unsigned int nMaxVehicleToReturn, float fRadius) {}

unsigned int CIVehicleManager::GetAllVehicles(CAutoPtr<IVehicle,int> *pVehicles) {
	CVehicleManager *this;
	CAutoPtr<IVehicle,int> *pVehicles;
	int n;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<IVehicle,int> *this;
}

unsigned int CIVehicleManager::GetNumberOfVehicles() {
	CVehicleManager *this;
}

uint CIVehicleManager::GetCurrentSpooledVehicles(tVehicleModelUID *vehicles, uint max) {}

void CIVehicleManager::LockMultiCreation(bool set) {
	CVehicleManager *this;
}

float CIVehicleManager::GetRandom() {
	CVehicleManager *this;
}

bool CIVehicleManager::GetVehicleLighting(CAutoPtr<const IVehicle,int> piv, MAm4 &m4w, ELightingConfig &conf, MAv4 &ambient, SDirLight &lite) {
	MAm4 &m4VehicleMatrix;
	ELightingConfig &conf;
	MAv4 &ambient;
	SDirLight &dlite;
	Illumination lighting;
	MAm4 *this;
}

uint32 CIVehicleManager::GetVehicleZoneMask(CAutoPtr<const IVehicle,int> piv, MAm4 &m4w) {}

bool CIVehicleManager::GetHighDetailDrawPermission() {
	CVehicleManager *this;
}

cQuadDecalBucket* CIVehicleManager::GetBulletholeRTModel(eVehicleRTModel rtm, eVehiclePriority vp, CAutoPtr<IVehicle,int> piv, MAv4 &pos) {}

void CIVehicleManager::ReleaseRuntimeModel(eVehicleRTModel rtm, cQuadDecalBucket *&qd) {
	CVehicleManager *this;
	cQuadDecalBucket *&pModel;
	cQuadDecalBucket *&_Val;
	cFixedStack<cQuadDecalBucket *,16> *this;
}

void* CIVehicleManager::GetBulletHolder(MAv4 &v) {}

void CIVehicleManager::ReleaseBulletHolder(void *pbh) {
	CVehicleManager *this;
}

void* CIVehicleManager::GetDamageSectionHolder(CAutoPtr<IVehicle,int> v) {}

void CIVehicleManager::ReleaseDamageSectionHolder(void *&ptr) {
	CVehicleManager *this;
	void *&ptr;
	void *pObj;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

void* CIVehicleManager::GetMovingPartHolder(CAutoPtr<IVehicle,int> v) {}

void CIVehicleManager::ReleaseMovingPartHolder(void *&ptr) {
	CVehicleManager *this;
	void *&ptr;
	void *pObj;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

void* CIVehicleManager::GetAnimatingPanelManager(CAutoPtr<IVehicle,int> v) {}

void CIVehicleManager::ReleaseAnimatingPanelManager(void *&ptr) {
	CVehicleManager *this;
	void *&ptr;
	void *pObj;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

void* CIVehicleManager::GetMutableCollisionShape(CAutoPtr<IVehicle,int> v) {}

void CIVehicleManager::ReleaseMutableCollisionShape(void *&ptr) {
	CVehicleManager *this;
	void *&ptr;
	void *pObj;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

bool CIVehicleManager::GetMultibodyPanelToken(CAutoPtr<IVehicle,int> v) {
	CVehicleManager *this;
}

void CIVehicleManager::ReleaseMultibodyPanelToken(CAutoPtr<IVehicle,int> v) {
	CVehicleManager *this;
}

sWheelPair* CIVehicleManager::GetWheelPair() {}

void CIVehicleManager::ReleaseWheelPair(sWheelPair *&ptr) {
	CVehicleManager *this;
	sWheelPair *&pRel;
	void *pObj;
	cVehicleObjectBuffer *this;
	uint8 *ptr;
	uint i;
}

PHmulti* CIVehicleManager::GetMultibody(CAutoPtr<IVehicle,int> piv, PHobject *pob) {}

void CIVehicleManager::HaveFreedMultibody(CAutoPtr<IVehicle,int> piv) {
	CVehicleManager *this;
}

bool CIVehicleManager::NoInstancesRemaining(tVehicleModelUID t) {
	CVehicleManager *this;
	tVehicleModelUID type;
	SVehicleData *i;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CVehicleManager::SVehicleData,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<IVehicle,int> *this;
	CAutoPtr<IVehicle,int> *this;
}

bool CIVehicleManager::IsRequired(tVehicleModelUID t) {
	CVehicleManager *this;
	tVehicleModelUID type;
}

bool CIVehicleManager::IsNominated(tVehicleModelUID t) {
	CVehicleManager *this;
	tVehicleModelUID type;
}

bool CIVehicleManager::IsDeprecated(tVehicleModelUID type) {
	CVehicleManager *this;
	tVehicleModelUID type;
	tVehicleModelUID type;
	CVehicleManager *this;
}

uint16_t CIVehicleManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool immediate_release) {}

void CIVehicleManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {}

void CIVehicleManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {}

void CIVehicleManager::NowUnregisteringData(uint16_t entryID) {}

void CIVehicleManager::RegistrationCompleted(uint16_t entryID, ESpoolPriority priority) {}

void CIVehicleManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {}

void CIVehicleManager::ResetPreferredCycle() {}

SVehicleAndDistance* {anonymous}::SVehicleAndDistance * __upper_bound<{anonymous}::SVehicleAndDistance *, {anonymous}::SVehicleAndDistance, int>(SVehicleAndDistance *__first, SVehicleAndDistance *__last, SVehicleAndDistance &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	SVehicleAndDistance *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CVehicleManager, IVehicleManager>::Create() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

void cVehiclePreferredLoadManager::Reset() {}

tRequestList* CVehicleManager::tRequestList::tRequestList() {
	cFixedStack<CVehicleManager::sChunkRequest,12> *this;
}

void CVehicleManager::tRequestList::Reset() {}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_CVehicleManager.cppJobaaa() {}
