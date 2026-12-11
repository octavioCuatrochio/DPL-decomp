// STATUS: NOT STARTED

#include "Source_Renderer.h"

struct SLitRunTimeModelInstance : SRunTimeModelInstance {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

struct SStripVertexPNC {
	float pos[3];
	float normal[3];
	float colour[4];
	float pad[2];
};

struct SStripVertexPNT {
	float pos[3];
	float normal[3];
	float uv[2];
	float pad[4];
};

struct SStripBase {
	EStripType type;
	unsigned int numVertices;
	PI_MATERIAL_HANDLE materialID;
	MAm4 mtxObjectToWorldTransform;
};

struct SStripInstancePC : SStripBase {
	SStripVertexPC *pVertices;
};

struct SStripInstancePNC : SStripBase {
	SStripVertexPNC *pVertices;
};

struct SStripInstancePNT : SStripBase {
	SStripVertexPNT *pVertices;
};

struct SStripInstancePNTC : SStripBase {
	SStripVertexPNTC *pVertices;
};

enum EModelContainer {
	MC_SPOOLED = 0,
	MC_RUNTIMEGEOM = 1,
	MC_PARTICLE = 2,
	MC_CHARACTER = 3,
	MC_NUM = 4,
	MC_Undefined = 5
};

enum ERendererMood {
	ERendererMood_DisplayMode = 1,
	ERendererMood_ScreenOffsetX = 2,
	ERendererMood_ScreenOffsetY = 3,
	ERendererMood_EnableColourClear = 4,
	ERendererMood_FrameRateHack = 5,
	ERendererMood_EmissiveAmount = 6,
	ERendererMood_Headlights = 7,
	ERendererMood_HeadlightIntensity = 8,
	ERendererMood_NightLightGlow = 16,
	ERendererMood_CarSpecularColour = 9,
	ERendererMood_CarSpecularIntensity = 10,
	ERendererMood_CarSpecularIntensityAwaySun = 11,
	ERendererMood_ShinyRoadTint = 12,
	ERendererMood_ShinyRoadIntensity = 13,
	ERendererMood_EnableLightGlow = 14,
	ERendererMood_LightGlowIntensity = 15,
	ERendererMood_TreeRange = 17,
	ERendererMood_TreeOffset = 18,
	ERendererMood_TreeColourVariation = 19,
	ERendererMood_TreeBrightnessVariation = 20,
	ERendererMood_ZoomRadius = 21,
	ERendererMood_ZoomShape = 22,
	ERendererMood_ZoomColour = 23,
	ERendererMood_ZoomSpeedThreshold = 24,
	ERendererMood_ZoomSpeedAmount = 25,
	ERendererMood_ZoomAmountOverride = 26,
	ERendererMood_ZoomCameraVelocity = 27,
	ERendererMood_ProjectedHeadlightColour = 0,
	ERendererMood_CarEnvLerpFactor = 0,
	ERendererMood_DirectionalFadeColour = 0,
	ERendererMood_TreeWallColour = 28,
	ERendererMood_Tripotron = 29
};

struct fixed_node<hamster::CAutoPtr<IRenderer,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	CAutoPtr<IRenderer,int> value;
};

struct fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[6];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<IRenderer,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<IRenderer,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<IRenderer,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<IRenderer,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<IRenderer,int>& front();
	CAutoPtr<IRenderer,int>& front();
	CAutoPtr<IRenderer,int>& back();
	CAutoPtr<IRenderer,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct CRendererHandler : IRendererHandler, ITimeFrame {
private:
	CAutoPtr<IRenderer,int> m_piMainRenderer;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> m_contRenderers;
	time m_previous_render_time;
	float m_min_framerate;
	float m_max_framerate;
	
public:
	CRendererHandler& operator=();
	CRendererHandler();
	CRendererHandler();
	/* vtable[1] */ virtual CRendererHandler(CRendererHandler*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[7] */ virtual void DrawIfReady();
	/* vtable[3] */ virtual CAutoPtr<IRenderer,int> CreateRenderer();
	/* vtable[4] */ virtual void DeleteRenderer(CAutoPtr<IRenderer,int> &rpiRenderer);
	/* vtable[2] */ virtual void Step();
	/* vtable[5] */ virtual void SetMinimumFrameRate(float fps);
	/* vtable[6] */ virtual void SetMaximumFrameRate(float fps);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IRenderer,int>,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<IRenderer,int>& operator*();
	CAutoPtr<IRenderer,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer, int>, 2, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct SHamsterObject_OnHeap<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler> {
	SHamsterObject_OnHeap<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler>,hamster::SHamsterObject_InCage<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler,ECageType_End> > : SHamsterObject_OnHeap<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler> {
};

struct CHamsterObject<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler>,hamster::SHamsterObject_InCage<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler,ECageType_End> > {
};

struct CSingleton<CRendererHandler,EObjectType_RendererHandler,ECageType_End> : CHamsterObject<CRendererHandler,hamster::ESingletonType,EObjectType_RendererHandler,IRendererHandler,ECageType_End> {
};

struct IDebugModel : IInterface {
	IDebugModel& operator=();
	IDebugModel();
	IDebugModel();
	/* vtable[1] */ virtual IDebugModel(IDebugModel*, int, void);
	/* vtable[2] */ virtual void DrawSphere();
	/* vtable[3] */ virtual void DrawCuboid();
	/* vtable[4] */ virtual void DrawCylinder();
};

struct DebugModel : IDebugModel {
	DebugModel& operator=();
	DebugModel();
	DebugModel();
	/* vtable[1] */ virtual DebugModel(DebugModel*, int, void);
	/* vtable[2] */ virtual void DrawSphere(MAm4 &matWorld, float fRadius, MAv4 &colour, CAutoPtr<IViewport_Draw,int> viewport);
	/* vtable[3] */ virtual void DrawCuboid(MAm4 &matWorld, MAv3 &dimensions, MAv4 &colour, CAutoPtr<IViewport_Draw,int> viewport);
	/* vtable[4] */ virtual void DrawCylinder(MAm4 &matWorld, MAv2 &dimensions, MAv4 &colour, CAutoPtr<IViewport_Draw,int> viewport);
};

struct SHamsterObject_OnHeap<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel> {
	SHamsterObject_OnHeap<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel>,hamster::SHamsterObject_InCage<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel,ECageType_End> > : SHamsterObject_OnHeap<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel> {
};

struct CHamsterObject<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel>,hamster::SHamsterObject_InCage<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel,ECageType_End> > {
};

struct CSingleton<DebugModel,ESingletonType_DebugModel,ECageType_End> : CHamsterObject<DebugModel,hamster::ESingletonType,ESingletonType_DebugModel,IDebugModel,ECageType_End> {
};

struct IOccluderModule : IChunkDataModule {
	IOccluderModule& operator=();
	IOccluderModule();
	IOccluderModule();
	/* vtable[6] */ virtual IOccluderModule(IOccluderModule*, int, void);
	/* vtable[7] */ virtual void GetOccluders();
	/* vtable[8] */ virtual bool GetCentre();
};

struct SOccluderHeader {
	MAv4 RegionCentre;
	uint32 nNumOccluders;
	unsigned int pad[3];
};

struct OCCLUDER {
	MAv4 points[4];
};

struct CAutoPtr<IOccluderModule,int> {
	IOccluderModule *m_pPointer;
	
	CAutoPtr<IOccluderModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IOccluderModule,int>& operator=();
	IOccluderModule* operator->();
	IOccluderModule* operator IOccluderModule *();
	bool operator<();
};

struct SOccluderModule {
	CAutoPtr<IOccluderModule,int> piModule;
	uint32 nNumOccluders;
	uint32 nAddToFrustum;
	OCCLUDER *pOccluderData;
};

struct COccluderManager : IOccluderManager {
private:
	uint m_maxOccludersInFrustum;
	SOccluderModule m_pModules[9];
	CFrustrum m_Frustra;
	
public:
	COccluderManager& operator=();
	COccluderManager();
	/* vtable[6] */ virtual void Build(CAutoPtr<IViewport,int> piViewportConst);
	/* vtable[7] */ virtual void Clear(CAutoPtr<IViewport,int> piViewport);
	/* vtable[8] */ virtual void AddAntiOccluder(MAm4ref antiOccluder, uint32 roomMask);
	/* vtable[9] */ virtual void SetCurrentCameraRoomMask(uint32 roomMask);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule);
	COccluderManager();
	/* vtable[1] */ virtual COccluderManager(COccluderManager*, int, void);
};

struct SHamsterObject_OnHeap<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager> {
	SHamsterObject_OnHeap<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager>,hamster::SHamsterObject_InCage<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager,ECageType_End> > : SHamsterObject_OnHeap<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager> {
};

struct CHamsterObject<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager>,hamster::SHamsterObject_InCage<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager,ECageType_End> > {
};

struct CSingleton<COccluderManager,ESingletonType_OccluderManager,ECageType_End> : CHamsterObject<COccluderManager,hamster::ESingletonType,ESingletonType_OccluderManager,IOccluderManager,ECageType_End> {
};

struct COccluderModule : IOccluderModule {
private:
	SOccluderHeader *m_pHeader;
	uint m_nNumOccluders;
	OCCLUDER *m_pOccluders;
	
public:
	COccluderModule& operator=();
	COccluderModule();
	/* vtable[6] */ virtual COccluderModule(COccluderModule*, int, void);
	/* vtable[7] */ virtual void GetOccluders(uint32 *pNum, OCCLUDER **ppOcc);
	/* vtable[8] */ virtual bool GetCentre(MAv4 &centre);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pChunk, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[5] */ virtual uint32 GetChunkID();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	COccluderModule();
};

struct SHamsterObject_OnHeap<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule> {
	SHamsterObject_OnHeap<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule>,hamster::SHamsterObject_InCage<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule,ECageType_End> > : SHamsterObject_OnHeap<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule> {
};

struct CHamsterObject<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule>,hamster::SHamsterObject_InCage<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule,ECageType_End> > {
};

struct CFactory<COccluderModule,EFactoryType_OccluderModule,ECageType_End> : CHamsterObject<COccluderModule,hamster::EFactoryType,EFactoryType_OccluderModule,IOccluderModule,ECageType_End> {
};

struct CRuntimeModelManager : IRuntimeModelManager {
private:
	CAutoPtr<IRuntimeModelModule,int> m_modelModules[1068];
	
public:
	CRuntimeModelManager& operator=();
	CRuntimeModelManager();
	CRuntimeModelManager();
	/* vtable[1] */ virtual CRuntimeModelManager(CRuntimeModelManager*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IRuntimeModelModule,int> CreateRuntimeModelModule(EStripType stripType, int numModels, int numVertsPerModel, PI_MATERIAL_HANDLE hMaterial);
	/* vtable[3] */ virtual void DeleteRuntimeModelModule(CAutoPtr<IRuntimeModelModule,int> &piRegister);
};

struct SHamsterObject_OnHeap<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager> {
	SHamsterObject_OnHeap<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager>,hamster::SHamsterObject_InCage<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager,ECageType_End> > : SHamsterObject_OnHeap<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager> {
};

struct CHamsterObject<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager>,hamster::SHamsterObject_InCage<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager,ECageType_End> > {
};

struct CSingleton<CRuntimeModelManager,ESingletonType_RuntimeModelManager,ECageType_End> : CHamsterObject<CRuntimeModelManager,hamster::ESingletonType,ESingletonType_RuntimeModelManager,IRuntimeModelManager,ECageType_End> {
};

struct CAutoPtr<IDrawToRuntimeModelModule,int> {
	IDrawToRuntimeModelModule *m_pPointer;
	
	CAutoPtr<IDrawToRuntimeModelModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IDrawToRuntimeModelModule,int>& operator=();
	IDrawToRuntimeModelModule* operator->();
	IDrawToRuntimeModelModule* operator IDrawToRuntimeModelModule *();
	bool operator<();
};

struct CRuntimeModelModule : IRuntimeModelModule, IDrawToModelContainer {
private:
	CAutoPtr<IModelContainer,int> m_modelContainer;
	CAutoPtr<IDrawToRuntimeModelModule,int> m_piDrawToModule;
	int m_containerID;
	int m_numModels;
	int m_numVertsPerModel;
	static SStripVertexPNTC m_Buffer[506];
	int *m_numUsedVertices;
	
public:
	CRuntimeModelModule& operator=();
	CRuntimeModelModule();
	CRuntimeModelModule();
	/* vtable[1] */ virtual CRuntimeModelModule(CRuntimeModelModule*, int, void);
	/* vtable[2] */ virtual bool Initialise(int containerID, EStripType stripType, int numModels, int numVertsPerModel, PI_MATERIAL_HANDLE hMaterial);
	/* vtable[3] */ virtual SStripVertexPNTC* GetVertexPointer();
	/* vtable[4] */ virtual void UpdateModel(int modelNum, int numVerts);
	/* vtable[5] */ virtual void DrawModel(int modelNum, MAm4 *transform, CAutoPtr<IViewport_Draw,int> piViewport, int iSubstanceNum);
	/* vtable[6] */ virtual void DrawLitModel(int modelNum, MAm4 *transform, CAutoPtr<IViewport_Draw,int> piViewport, MAv4 colour, sRTLitInstanceLighting &Lighting, int iSubstanceNum);
	/* vtable[7] */ virtual void SetDrawInterface(CAutoPtr<IDrawToRuntimeModelModule,int> piDrawToModule);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IModelContainer,int> piModelContainer);
};

struct SHamsterObject_OnHeap<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule> {
	SHamsterObject_OnHeap<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule>,hamster::SHamsterObject_InCage<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule,ECageType_End> > : SHamsterObject_OnHeap<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule> {
};

struct CHamsterObject<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule>,hamster::SHamsterObject_InCage<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule,ECageType_End> > {
};

struct CFactory<CRuntimeModelModule,EFactoryType_RuntimeModelModule,ECageType_End> : CHamsterObject<CRuntimeModelModule,hamster::EFactoryType,EFactoryType_RuntimeModelModule,IRuntimeModelModule,ECageType_End> {
};

struct CAutoPtr<IDrawToModelContainer,int> {
	IDrawToModelContainer *m_pPointer;
	
	CAutoPtr<IDrawToModelContainer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IDrawToModelContainer,int>& operator=();
	IDrawToModelContainer* operator->();
	IDrawToModelContainer* operator IDrawToModelContainer *();
	bool operator<();
};

struct helper<const CRuntimeModelModule *> {
	helper<const CRuntimeModelModule *>& operator=();
	helper();
	helper();
	static CRuntimeModelModule* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct IModelContainerPrivate : IModelContainer {
	IModelContainerPrivate& operator=();
	IModelContainerPrivate();
	IModelContainerPrivate();
	/* vtable[6] */ virtual IModelContainerPrivate(IModelContainerPrivate*, int, void);
	/* vtable[17] */ virtual void SetActualModelContainer();
	/* vtable[18] */ virtual PS2ModelContainer* GetActualModelContainer();
};

struct CPS2ModelContainer : IModelContainerPrivate {
private:
	EModelContainer type_m;
	PS2ModelContainer *actualModelContainer_m;
	CAutoPtr<IDrawToModelContainer,int> drawToModelContainer_m;
	
public:
	CPS2ModelContainer& operator=();
	CPS2ModelContainer();
	CPS2ModelContainer();
	/* vtable[6] */ virtual CPS2ModelContainer(CPS2ModelContainer*, int, void);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pChunk, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
	/* vtable[7] */ virtual void Initialise(EModelContainer type, void *data);
	/* vtable[8] */ virtual void Release();
	/* vtable[11] */ virtual bool UpdateModel(SUpdateModel *data);
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[12] */ virtual void BeginParticleGroupCreation();
	/* vtable[13] */ virtual PI_MODEL_HANDLE AddParticleGroup(SParticleGroup *data);
	/* vtable[14] */ virtual void EndParticleGroupCreation();
	/* vtable[15] */ virtual void UpdateParticles(SUpdateLineParticle *data);
	/* vtable[16] */ virtual void UpdateParticles();
	/* vtable[17] */ virtual void SetActualModelContainer(PS2ModelContainer *modelContainer);
	/* vtable[18] */ virtual PS2ModelContainer* GetActualModelContainer();
	void SetModelContainerType(EModelContainer containerType);
	/* vtable[9] */ virtual void SetDrawInterface(CAutoPtr<IDrawToModelContainer,int> piDrawToModelContainer);
	/* vtable[10] */ virtual void Draw(void *self);
	static void Draw(/* parameters unknown */);
};

struct CAutoPtr<INextMovieFrame,int> {
	INextMovieFrame *m_pPointer;
	
	CAutoPtr<INextMovieFrame,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<INextMovieFrame,int>& operator=();
	INextMovieFrame* operator->();
	INextMovieFrame* operator INextMovieFrame *();
	bool operator<();
};

struct CPS2MovieDecoder : IMovieDecoder {
private:
	CAutoPtr<INextMovieFrame,int> nextMovieFrame_m;
	SMovieInfo movieInfo_m;
	void *movieBuffer_m;
	IRendererMovie *renderer_m;
	
public:
	CPS2MovieDecoder& operator=();
	CPS2MovieDecoder();
	CPS2MovieDecoder();
	/* vtable[1] */ virtual CPS2MovieDecoder(CPS2MovieDecoder*, int, void);
	/* vtable[2] */ virtual void SetNextMovieFrameInterface(CAutoPtr<INextMovieFrame,int> piNextMovieFrame);
	/* vtable[3] */ virtual void* GetMovieBufferMemory(SMovieInfo *pSMovieInfo);
	/* vtable[4] */ virtual PI_MATERIAL_HANDLE DecodeMovieFrame(void *pData, uint32 nDataSize);
	void Init(IRendererMovie *renderer);
	void Release();
	void NextFrame();
};

struct IRendererMovie : IRenderer {
	IRendererMovie& operator=();
	IRendererMovie();
	IRendererMovie();
	/* vtable[1] */ virtual IRendererMovie(IRendererMovie*, int, void);
	/* vtable[29] */ virtual void DecodeMovieFrame();
};

struct IRenderTarget : IInterface {
	IRenderTarget& operator=();
	IRenderTarget();
	IRenderTarget();
	/* vtable[1] */ virtual IRenderTarget(IRenderTarget*, int, void);
	/* vtable[2] */ virtual PI_MATERIAL_HANDLE CaptureNextFrame();
	/* vtable[3] */ virtual bool AreYouDoneYet();
	/* vtable[4] */ virtual bool ReleaseCapture();
};

struct CPS2RenderTarget : IRenderTarget {
private:
	PS2RenderTarget *actualRenderTarget_m;
	
public:
	CPS2RenderTarget& operator=();
	CPS2RenderTarget();
	CPS2RenderTarget();
	/* vtable[1] */ virtual CPS2RenderTarget(CPS2RenderTarget*, int, void);
	/* vtable[2] */ virtual PI_MATERIAL_HANDLE CaptureNextFrame();
	/* vtable[3] */ virtual bool AreYouDoneYet();
	/* vtable[4] */ virtual bool ReleaseCapture();
	void SetActualRenderTarget(PS2RenderTarget *target);
	PS2RenderTarget* GetActualRenderTarget();
};

struct CPS2Renderer : IRendererMovie {
private:
	ERendererMode rendererMode_m;
	PS2Renderer *actualRenderer_m;
	CPS2MovieDecoder movieDecoder_m;
	bool drawifreadyEnabled_m;
	
public:
	CPS2Renderer& operator=();
	CPS2Renderer();
	CPS2Renderer();
	/* vtable[1] */ virtual CPS2Renderer(CPS2Renderer*, int, void);
	/* vtable[6] */ virtual bool Initialise();
	/* vtable[7] */ virtual void Release();
	/* vtable[10] */ virtual void DrawIfReady();
	/* vtable[11] */ virtual CAutoPtr<IModelContainer,int> CreateModelContainer(EModelContainer type, void *data);
	/* vtable[12] */ virtual void DeleteModelContainer(CAutoPtr<IModelContainer,int> &piModelContainer);
	/* vtable[13] */ virtual CAutoPtr<IViewport,int> CreateViewport(CAutoPtr<IDrawToViewport,int> drawToViewport);
	/* vtable[14] */ virtual void DeleteViewport(CAutoPtr<IViewport,int> &piViewport);
	/* vtable[15] */ virtual CAutoPtr<IViewport,int> CreateViewport2D(CAutoPtr<IDrawToViewport,int> drawToViewport);
	/* vtable[16] */ virtual void DeleteViewport2D(CAutoPtr<IViewport,int> &piViewport);
	/* vtable[17] */ virtual CAutoPtr<IMovieDecoder,int> CreateMovieDecoder(CAutoPtr<INextMovieFrame,int> nextFrame);
	/* vtable[18] */ virtual void DeleteMovieDecoder(CAutoPtr<IMovieDecoder,int> &decoder);
	/* vtable[8] */ virtual bool SetRendererMode(ERendererMode mode);
	/* vtable[9] */ virtual ERendererMode GetRendererMode();
	/* vtable[23] */ virtual void* OhMyGod(uint size);
	/* vtable[24] */ virtual void WereAllDoomed(void *block);
	/* vtable[25] */ virtual void GetBoundingBox(PI_MODEL_HANDLE hModel, MAv4 *result);
	/* vtable[26] */ virtual ERendererLightingMode GetLightingMode(PI_MODEL_HANDLE hModel);
	/* vtable[27] */ virtual void SetLightingMode(PI_MODEL_HANDLE hModel, ERendererLightingMode mode);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
	/* vtable[19] */ virtual CAutoPtr<IRenderTarget,int> CreateRenderTarget(SRenderTarget *data);
	/* vtable[20] */ virtual void DeleteRenderTarget(CAutoPtr<IRenderTarget,int> &wrapper);
	/* vtable[28] */ virtual void SetMoodPrivate(ERendererMood mood_id, void *pData);
	/* vtable[21] */ virtual void SetGameTime(float gameTime);
	/* vtable[22] */ virtual CAutoPtr<IViewport,int> TheyThinkItsAllOver();
	/* vtable[2] */ virtual unsigned int GetNumberDebugOptions();
	/* vtable[3] */ virtual char* GetDebugOptionName(unsigned int index);
	/* vtable[4] */ virtual int GetDebugOptionMin(unsigned int index);
	/* vtable[5] */ virtual int GetDebugOptionMax(unsigned int index);
	/* vtable[6] */ virtual int GetDebugOptionValue(unsigned int index);
	/* vtable[7] */ virtual void SetDebugOptionValue(unsigned int index, int value);
	/* vtable[29] */ virtual void DecodeMovieFrame(void *data, unsigned int dataSize, SMovieInfo *movieInfo);
};

struct CAutoPtr<CPS2Viewport,int> {
	CPS2Viewport *m_pPointer;
	
	CAutoPtr<CPS2Viewport,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CPS2Viewport,int>& operator=();
	CPS2Viewport* operator->();
	CPS2Viewport* operator CPS2Viewport *();
	bool operator<();
};

struct PS2DrawToViewport {
private:
	CAutoPtr<IDrawToViewport,int> actualDrawToViewport_m;
	CAutoPtr<CPS2Viewport,int> hamsterViewports_m[8];
	
public:
	PS2DrawToViewport& operator=();
	PS2DrawToViewport();
	PS2DrawToViewport();
	void Draw(PS2Viewport *viewport);
	void SetActualDrawToViewport(CAutoPtr<IDrawToViewport,int> drawToViewport);
	void setHamsterViewport(unsigned int viewportIndex, CAutoPtr<CPS2Viewport,int> viewportWrapper);
};

struct SPS2LitSimpleBonedInstance : SPS2SimpleBonedInstance {
	MAv4 sunDirection;
	MAv4 sunColour;
	MAv4 ambientColour;
	ELightingConfig eConfig;
};

struct SHamsterObject_OnHeap<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer> {
	SHamsterObject_OnHeap<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer>,hamster::SHamsterObject_InCage<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer,ECageType_End> > : SHamsterObject_OnHeap<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer> {
};

struct CHamsterObject<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer>,hamster::SHamsterObject_InCage<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer,ECageType_End> > {
};

struct CSingleton<CPS2Renderer,EObjectType_MainRenderer,ECageType_End> : CHamsterObject<CPS2Renderer,hamster::ESingletonType,EObjectType_MainRenderer,IRenderer,ECageType_End> {
};

struct CAutoPtr<IRenderTarget,int> {
	IRenderTarget *m_pPointer;
	
	CAutoPtr<IRenderTarget,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IRenderTarget,int>& operator=();
	IRenderTarget* operator->();
	IRenderTarget* operator IRenderTarget *();
	bool operator<();
};

bool g_bExtendOccluders = true;
bool g_bDebugOccluders;
bool g_bDrawOccluders;
bool g_bUseAntiOccluders = true;
float g_fOccluderSolidAngleValue = 0.05f;
char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
__wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];

__vtbl_ptr_type CPS2Renderer::IRendererDebugOptions virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::~CPS2Renderer,
		/* .__delta2 = */ 26304
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetNumberDebugOptions,
		/* .__delta2 = */ 27760
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetDebugOptionName,
		/* .__delta2 = */ 27792
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetDebugOptionMin,
		/* .__delta2 = */ 27824
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetDebugOptionMax,
		/* .__delta2 = */ 27856
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetDebugOptionValue,
		/* .__delta2 = */ 27888
	},
	/* [7] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::SetDebugOptionValue,
		/* .__delta2 = */ 27920
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPS2Renderer virtual table[31] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::~CPS2Renderer,
		/* .__delta2 = */ 26304
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::CreateModule,
		/* .__delta2 = */ 27312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DeleteModule,
		/* .__delta2 = */ 27360
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::Initialise,
		/* .__delta2 = */ 26448
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::Release,
		/* .__delta2 = */ 26576
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::SetRendererMode,
		/* .__delta2 = */ 27952
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetRendererMode,
		/* .__delta2 = */ 28032
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DrawIfReady,
		/* .__delta2 = */ 26608
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::CreateModelContainer,
		/* .__delta2 = */ 19944
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DeleteModelContainer,
		/* .__delta2 = */ 26696
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::CreateViewport,
		/* .__delta2 = */ 26816
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DeleteViewport,
		/* .__delta2 = */ 26952
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::CreateViewport2D,
		/* .__delta2 = */ 27064
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DeleteViewport2D,
		/* .__delta2 = */ 27200
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::CreateMovieDecoder,
		/* .__delta2 = */ 28040
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DeleteMovieDecoder,
		/* .__delta2 = */ 28056
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::CreateRenderTarget,
		/* .__delta2 = */ 27488
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DeleteRenderTarget,
		/* .__delta2 = */ 27568
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::SetGameTime,
		/* .__delta2 = */ 27680
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::TheyThinkItsAllOver,
		/* .__delta2 = */ 27712
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::OhMyGod,
		/* .__delta2 = */ 27424
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::WereAllDoomed,
		/* .__delta2 = */ 27456
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetBoundingBox,
		/* .__delta2 = */ 28120
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::GetLightingMode,
		/* .__delta2 = */ 28152
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::SetLightingMode,
		/* .__delta2 = */ 28184
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::SetMoodPrivate,
		/* .__delta2 = */ 27648
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2Renderer::DecodeMovieFrame,
		/* .__delta2 = */ 28064
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPS2RenderTarget virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2RenderTarget::~CPS2RenderTarget,
		/* .__delta2 = */ 26168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2RenderTarget::CaptureNextFrame,
		/* .__delta2 = */ 26272
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2RenderTarget::AreYouDoneYet,
		/* .__delta2 = */ 26288
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2RenderTarget::ReleaseCapture,
		/* .__delta2 = */ 26296
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPS2MovieDecoder virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2MovieDecoder::~CPS2MovieDecoder,
		/* .__delta2 = */ -20520
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2MovieDecoder::SetNextMovieFrameInterface,
		/* .__delta2 = */ 25960
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2MovieDecoder::GetMovieBufferMemory,
		/* .__delta2 = */ 25968
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2MovieDecoder::DecodeMovieFrame,
		/* .__delta2 = */ 26096
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPS2ModelContainer virtual table[20] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::RegisterData,
		/* .__delta2 = */ 25472
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::RegisterData,
		/* .__delta2 = */ 25392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::UnRegisterData,
		/* .__delta2 = */ 25536
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::AreYouDoneYet,
		/* .__delta2 = */ 25568
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::GetChunkID,
		/* .__delta2 = */ 25600
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::~CPS2ModelContainer,
		/* .__delta2 = */ 25344
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::Initialise,
		/* .__delta2 = */ 25616
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::Release,
		/* .__delta2 = */ 25624
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::SetDrawInterface,
		/* .__delta2 = */ 25888
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::Draw,
		/* .__delta2 = */ 25896
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::UpdateModel,
		/* .__delta2 = */ 25632
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::BeginParticleGroupCreation,
		/* .__delta2 = */ 25728
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::AddParticleGroup,
		/* .__delta2 = */ 25760
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::EndParticleGroupCreation,
		/* .__delta2 = */ 25792
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::UpdateParticles,
		/* .__delta2 = */ 25824
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::UpdateParticles,
		/* .__delta2 = */ 25856
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::SetActualModelContainer,
		/* .__delta2 = */ 25664
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPS2ModelContainer::GetActualModelContainer,
		/* .__delta2 = */ 25720
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CRuntimeModelModule::IDrawToModelContainer virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::~CRuntimeModelModule,
		/* .__delta2 = */ 16728
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::Draw,
		/* .__delta2 = */ 23648
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CRuntimeModelModule virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::~CRuntimeModelModule,
		/* .__delta2 = */ 16728
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::Initialise,
		/* .__delta2 = */ 22880
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::GetVertexPointer,
		/* .__delta2 = */ 23088
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::UpdateModel,
		/* .__delta2 = */ 23104
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::DrawModel,
		/* .__delta2 = */ 23208
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::DrawLitModel,
		/* .__delta2 = */ 23376
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelModule::SetDrawInterface,
		/* .__delta2 = */ 23592
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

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

__vtbl_ptr_type CRuntimeModelManager virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelManager::~CRuntimeModelManager,
		/* .__delta2 = */ 22664
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelManager::CreateRuntimeModelModule,
		/* .__delta2 = */ 16512
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRuntimeModelManager::DeleteRuntimeModelModule,
		/* .__delta2 = */ 22760
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type COccluderModule virtual table[10] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderModule::RegisterData,
		/* .__delta2 = */ 22432
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderModule::UnRegisterData,
		/* .__delta2 = */ 22624
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderModule::AreYouDoneYet,
		/* .__delta2 = */ 22656
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderModule::GetChunkID,
		/* .__delta2 = */ 22640
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderModule::~COccluderModule,
		/* .__delta2 = */ -20568
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderModule::GetOccluders,
		/* .__delta2 = */ 22376
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderModule::GetCentre,
		/* .__delta2 = */ 22400
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type COccluderManager virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderManager::~COccluderManager,
		/* .__delta2 = */ 22128
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderManager::CreateModule,
		/* .__delta2 = */ 15408
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderManager::DeleteModule,
		/* .__delta2 = */ 22176
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderManager::Build,
		/* .__delta2 = */ 15544
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderManager::Clear,
		/* .__delta2 = */ 22272
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderManager::AddAntiOccluder,
		/* .__delta2 = */ 22304
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COccluderManager::SetCurrentCameraRoomMask,
		/* .__delta2 = */ 22368
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type DebugModel virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DebugModel::~DebugModel,
		/* .__delta2 = */ 21776
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DebugModel::DrawSphere,
		/* .__delta2 = */ 21832
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DebugModel::DrawCuboid,
		/* .__delta2 = */ 21824
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &DebugModel::DrawCylinder,
		/* .__delta2 = */ 21840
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

CSingleton<CRendererHandler,EObjectType_RendererHandler,ECageType_End> g_cRendererHandler;
CSingleton<DebugModel,ESingletonType_DebugModel,ECageType_End> {anonymous}::singleton_DebugModel;
CSingleton<COccluderManager,ESingletonType_OccluderManager,ECageType_End> singleton_occluderManager;
CFactory<COccluderModule,EFactoryType_OccluderModule,ECageType_End> factory_occluderModule;
CSingleton<CRuntimeModelManager,ESingletonType_RuntimeModelManager,ECageType_End> singleton_RuntimModelManager;
CFactory<CRuntimeModelModule,EFactoryType_RuntimeModelModule,ECageType_End> factory_RuntimeModelModule;
CSingleton<CPS2Renderer,EObjectType_MainRenderer,ECageType_End> ps2MainRenderer_g;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
SStripVertexPNTC CRuntimeModelModule::m_Buffer[506];

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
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
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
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
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CRendererHandler::ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::~CRendererHandler,
		/* .__delta2 = */ -20040
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::Step,
		/* .__delta2 = */ -19096
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CRendererHandler virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::~CRendererHandler,
		/* .__delta2 = */ -20040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::Initialise,
		/* .__delta2 = */ -19752
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::CreateRenderer,
		/* .__delta2 = */ -19568
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::DeleteRenderer,
		/* .__delta2 = */ -19280
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::SetMinimumFrameRate,
		/* .__delta2 = */ -18712
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::SetMaximumFrameRate,
		/* .__delta2 = */ -18704
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CRendererHandler::DrawIfReady,
		/* .__delta2 = */ -19664
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::~ITimeFrame,
		/* .__delta2 = */ -13088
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
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

MAv4 CFrustrum::buildPlane(MAv4 a, MAv4 b, MAv4 c) {
	MAv4 result;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal result;
}

void CFrustrum::extrudePoints(MAv4 &pointA, MAv4 &pointB, MAv4 V, SFrustra &rFrustrum) {
	float tA;
	float tB;
	MAv4 vDot;
	MAv4 aDot;
	MAv4 bDot;
	float vDot0;
	float vDot1;
	float vDotNear;
	MAm4 *this;
	MAm4 *this;
	MAv4 &v0;
	MAm4 *this;
	MAv4 &v0;
	float tempTA;
	float tempTB;
	MAreal y;
	MAreal y;
	MAreal result;
	float tempTA;
	float tempTB;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAreal y;
	MAreal y;
	MAreal y;
	MAreal dummy;
	MAv4 *this;
	MAreal y;
	MAreal dummy;
	MAv4 *this;
}

void CFrustrum::SetViewFrustrumPresent(bool bPresent) {
	float solidAngle;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

void CFrustrum::AddQuadOccluder(MAv4 topLeft, MAv4 topRight, MAv4 bottomRight, MAv4 bottomLeft) {
	int i;
	int destQuadFrustra;
	uint8 r;
	float solidAngle;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	uint8 rl;
	uint8 rr;
	CFrustrum *this;
	uint8 result;
	MAreal result;
	CFrustrum *this;
	uint8 result;
	MAreal result;
	CFrustrum *this;
	uint8 result;
	MAreal result;
	CFrustrum *this;
	uint8 result;
	MAreal result;
	MAreal result;
	uint8 rl;
	uint8 rr;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
}

void CFrustrum::AddQuadAntiOccluder(MAv4 topLeft, MAv4 topRight, MAv4 bottomRight, MAv4 bottomLeft, uint32 roomMask) {
	MAreal result;
	MAv4 *this;
	MAv4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

bool CFrustrum::IsBoxFullyOccluded(MAv4 *corners) {
	uint8 r;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	int i;
	CFrustrum *this;
	uint8 result;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
}

bool CFrustrum::IsSphereFullyOccluded(MAv4 sphere) {
	MAv4 tmp;
	uint128_t t1;
	uint128_t t2;
	int i;
	float radius;
	MAv4 *this;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
}

bool CFrustrum::IsSpherePartiallyOccluded(MAv4 sphere) {
	MAv4 tmp;
	uint128_t t1;
	uint128_t t2;
	int i;
	float radius;
	MAv4 *this;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
}

bool CFrustrum::IsBoxAntiOccluded(MAv4 *corners, uint32 roomMask) {
	uint8 r;
	int nAO;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
}

bool CFrustrum::IsBoxInFrustrum(MAv4 *corners) {
	uint8 r;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
	CFrustrum *this;
	SFrustra &rFrustrum;
	uint8 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal result;
}

COccluderManager* COccluderManager::COccluderManager() {
	IOccluderManager *this;
	IChunkDataManager *this;
	IInterface *this;
	CFrustrum *this;
}

CAutoPtr<IChunkDataModule,int> COccluderManager::CreateModule() {
	bool bFound;
	creator_function_return_type p;
	uint i;
	CAutoPtr<IOccluderModule,int> *this;
}

void COccluderManager::Build(CAutoPtr<IViewport,int> piViewportConst) {
	int nCurrentRegion;
	MAv4 cameraPos;
	uint i;
	CAutoPtr<IOccluderModule,int> *this;
	MAv4 centre;
	CAutoPtr<IOccluderModule,int> *this;
	float lowerX;
	float upperX;
	float lowerZ;
	float upperZ;
	MAv4 boundingPoints[8];
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t2;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	MAv4 *this;
	OCCLUDER *pOccluders;
	CAutoPtr<IOccluderModule,int> *this;
	uint j;
	uint i;
	OCCLUDER *pOccluders;
	CAutoPtr<IOccluderModule,int> *this;
	uint j;
}

CAutoPtr<IRuntimeModelModule,int> CRuntimeModelManager::CreateRuntimeModelModule(EStripType stripType, int numModels, int numVertsPerModel, PI_MATERIAL_HANDLE hMaterial) {
	int i;
	creator_function_return_type p;
}

void CRuntimeModelModule::~CRuntimeModelModule(int __in_chrg) {
	IRuntimeModelModule *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void cQuadDecalBucket::AddQuadInternal(MAv4 &vert1, MAv4 &normal1, MAreal U1, MAreal V1, MAv4 &colour1, MAv4 &vert2, MAv4 &normal2, MAreal U2, MAreal V2, MAv4 &colour2, MAv4 &vert3, MAv4 &normal3, MAreal U3, MAreal V3, MAv4 &colour3, MAv4 &vert4, MAv4 &normal4, MAreal U4, MAreal V4, MAv4 &colour4) {
	MAv4 &normal3;
	MAv4 &colour3;
	MAv4 &vert4;
	MAv4 &normal4;
	MAv4 &colour4;
	cQuadDecalBucket *this;
	SStripVertexPNTC &svert;
	MAv4 &vert;
	MAv4 &normal;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	cQuadDecalBucket *this;
	SStripVertexPNTC &svert;
	MAv4 &vert;
	MAv4 &normal;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	cQuadDecalBucket *this;
	SStripVertexPNTC &svert;
	MAv4 &vert;
	MAv4 &normal;
	MAv4 &colour;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	cQuadDecalBucket *this;
	SStripVertexPNTC &svert;
	MAv4 &vert;
	MAv4 &normal;
	MAv4 &colour;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void cQuadDecalBucket::Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &transform, sPassLightsAround *pcopylight, bool dolighting, bool dovisibilitytest, uint whichsubstance) {
	SLitRunTimeModelInstance inst;
	uint128_t t2;
	uint128_t t1;
	unsigned int nContainerID;
	unsigned int nId;
}

void cRMMQuadDecalBucket::AddQuad(MAv4ref position, MAv4ref normal, MAreal size) {
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

void cRMMQuadDecalBucket::UpdateRTModel(uint8 bin) {
	MAreal alpha;
	SStripVertexPNTC *vb;
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<IRuntimeModelModule,int> *this;
	uint8 q;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<IRuntimeModelModule,int> *this;
}

void cRMMQuadDecalBucket::UpdateQuad(SStripVertexPNTC *vb, MAv4ref position, MAv4ref normal, MAreal size, MAv4ref colour) {
	MAv4 x;
	MAv4 y;
	MAv4 z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAreal x;
	MAreal x;
	MAreal dummy;
	MAreal dummy;
}

void cRMMQuadDecalBucket::Step() {
	uint8 b;
}

CPS2Renderer* CPS2Renderer::CPS2Renderer() {
	IRendererMovie *this;
	IRenderer *this;
	IChunkDataManager *this;
	IInterface *this;
	IRendererMovie *renderer;
}

CAutoPtr<IModelContainer,int> CPS2Renderer::CreateModelContainer(EModelContainer type, void *data) {
	PS2ModelContainer *modelContainer;
	EModelContainer containerType;
}

void CPS2Viewport::SetCameraToWorldTransform(MAm4 &mtxCamera) {
	MAm4 worldToCamera;
}

bool CPS2Viewport::AddLinearMorphInstance(SLinearMorphInstances *pInstances) {
	bool result;
	SLinearMorphInstance lmInstance;
	uint128_t t1;
	uint128_t t2;
	int i;
}

bool CPS2Viewport::AddLinearMorphInstance(SLitLinearMorphInstances *pInstances) {
	bool result;
	SLitLinearMorphInstance lmInstance;
	uint128_t t2;
	uint128_t t1;
	int i;
	CPS2Viewport *this;
}

bool CPS2Viewport::AddLinearMorphInstance(SMultiLightLinearMorphInstances *pInstances) {
	bool result;
	SLitLinearMorphInstance lmInstance;
	uint128_t t2;
	uint128_t t1;
	int i;
	int lindex;
	CPS2Viewport *this;
}

void CPS2Viewport::AddStripInstance(SStripInstanceSCT *pInstance) {
	PS2StripInstance screenInstance;
	PS2StripVertex *vertices;
	unsigned int i;
}

void CPS2Viewport::AddStripInstance(SStripInstancePC *pInstance) {
	PS2StripInstance screenInstance;
	PS2StripVertex *vertices;
	unsigned int numVertices;
	unsigned int i;
	SStripVertexPC c;
	MAv4 cPos;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	MAreal w;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

CRendererHandler* CRendererHandler::CRendererHandler() {
	IRendererHandler *this;
	IInterface *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void MAm4::getTranspose(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

DebugModel* DebugModel::DebugModel() {
	IDebugModel *this;
	IInterface *this;
}

void DebugModel::~DebugModel(int __in_chrg) {
	IDebugModel *this;
	IInterface *this;
}

void DebugModel::DrawCuboid(MAm4 &matWorld, MAv3 &dimensions, MAv4 &colour, CAutoPtr<IViewport_Draw,int> viewport) {}

void DebugModel::DrawSphere(MAm4 &matWorld, float fRadius, MAv4 &colour, CAutoPtr<IViewport_Draw,int> viewport) {}

void DebugModel::DrawCylinder(MAm4 &matWorld, MAv2 &dimensions, MAv4 &colour, CAutoPtr<IViewport_Draw,int> viewport) {}

void CFrustrum::SetCurrentCameraRoomMask(uint32 roomMask) {}

bool CFrustrum::IsBoxOccluded(MAv4 *corners) {}

void COccluderManager::~COccluderManager(int __in_chrg) {
	IOccluderManager *this;
	IChunkDataManager *this;
	IInterface *this;
}

void COccluderManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &rpiModule) {
	bool bFound;
	uint i;
	IOccluderModule *p;
	IChunkDataModule *from;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IChunkDataModule,int> &r;
}

void COccluderManager::Clear(CAutoPtr<IViewport,int> piViewport) {}

void COccluderManager::AddAntiOccluder(MAm4ref antiOccluder, uint32 roomMask) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void COccluderManager::SetCurrentCameraRoomMask(uint32 roomMask) {}

void COccluderModule::~COccluderModule(int __in_chrg) {
	IOccluderModule *this;
	IChunkDataModule *this;
	SDataModule *this;
}

COccluderModule* COccluderModule::COccluderModule() {
	IOccluderModule *this;
	IChunkDataModule *this;
}

void COccluderModule::GetOccluders(uint32 *pNum, OCCLUDER **ppOcc) {}

bool COccluderModule::GetCentre(MAv4 &centre) {}

void COccluderModule::RegisterData(CFileChunker *pChunk, uint32 nChunk) {
	char *pData;
	char *pData;
}

void COccluderModule::UnRegisterData() {}

uint32 COccluderModule::GetChunkID() {}

bool COccluderModule::AreYouDoneYet() {}

CRuntimeModelManager* CRuntimeModelManager::CRuntimeModelManager() {
	IRuntimeModelManager *this;
	IInterface *this;
	int i;
}

void CRuntimeModelManager::~CRuntimeModelManager(int __in_chrg) {
	int i;
	IRuntimeModelManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CRuntimeModelManager::DeleteRuntimeModelModule(CAutoPtr<IRuntimeModelModule,int> &piRegister) {
	CAutoPtr<IRuntimeModelModule,int> *this;
	int i;
	SHamsterDelete d;
}

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

bool CDeleteRuntimeModelContainer::AreYouDoneYet() {
	bool bDone;
	CAutoPtr<IModelContainer,int> *this;
}

CRuntimeModelModule* CRuntimeModelModule::CRuntimeModelModule() {
	IRuntimeModelModule *this;
	IInterface *this;
}

bool CRuntimeModelModule::Initialise(int containerID, EStripType stripType, int numModels, int numVertsPerModel, PI_MATERIAL_HANDLE hMaterial) {
	SRTModel RTmodel;
}

SStripVertexPNTC* CRuntimeModelModule::GetVertexPointer() {}

void CRuntimeModelModule::UpdateModel(int modelNum, int numVerts) {
	SUpdateModel Umodel;
	unsigned int containerId;
	unsigned int id;
}

void CRuntimeModelModule::DrawModel(int modelNum, MAm4 *transform, CAutoPtr<IViewport_Draw,int> piViewport, int iSubstanceNum) {
	SRunTimeModelInstance RTinstance;
	uint128_t t1;
	uint128_t t2;
	unsigned int containerId;
	unsigned int id;
}

void CRuntimeModelModule::DrawLitModel(int modelNum, MAm4 *transform, CAutoPtr<IViewport_Draw,int> piViewport, MAv4 colour, sRTLitInstanceLighting &Lighting, int iSubstanceNum) {
	SLitRunTimeModelInstance RTLitInstance;
	uint128_t t2;
	uint128_t t1;
	unsigned int containerId;
	unsigned int id;
}

void CRuntimeModelModule::SetDrawInterface(CAutoPtr<IDrawToRuntimeModelModule,int> piDrawToModule) {
	CRuntimeModelModule *pToCopy;
	CRuntimeModelModule *from;
	CRuntimeModelModule *p;
}

void CRuntimeModelModule::Draw(CAutoPtr<IModelContainer,int> piModelContainer) {
	CRuntimeModelModule *pToCopy;
	CRuntimeModelModule *from;
	CRuntimeModelModule *p;
	IRuntimeModelModule *from;
}

cQuadDecalBucket* cQuadDecalBucket::cQuadDecalBucket(uint nquads, PI_MODEL_HANDLE hModel, PI_MATERIAL_HANDLE hMat, CAutoPtr<IModelContainer,int> piMC, SStripVertexPNTC *pBuffer) {
	cQuadDecalBucket *this;
	uint i;
	uint j;
}

void cQuadDecalBucket::~cQuadDecalBucket(int __in_chrg) {}

void cQuadDecalBucket::SetVert(SStripVertexPNTC &svert, MAv4 &vert, MAv4 &normal, MAreal U, MAreal V, MAv4 &colour) {
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void cQuadDecalBucket::Inc() {}

void cQuadDecalBucket::AddQuad(MAv4 &vert1, MAv4 &normal1, MAreal U1, MAreal V1, MAv4 &colour1, MAv4 &vert2, MAv4 &normal2, MAreal U2, MAreal V2, MAv4 &colour2, MAv4 &vert3, MAv4 &normal3, MAreal U3, MAreal V3, MAv4 &colour3, MAv4 &vert4, MAv4 &normal4, MAreal U4, MAreal V4, MAv4 &colour4) {
	MAv4 &normal3;
	MAv4 &colour3;
	MAv4 &vert4;
	MAv4 &normal4;
	MAv4 &colour4;
	cQuadDecalBucket *this;
}

void cQuadDecalBucket::AddQuadNoUpdate(MAv4 &vert1, MAv4 &normal1, MAreal U1, MAreal V1, MAv4 &colour1, MAv4 &vert2, MAv4 &normal2, MAreal U2, MAreal V2, MAv4 &colour2, MAv4 &vert3, MAv4 &normal3, MAreal U3, MAreal V3, MAv4 &colour3, MAv4 &vert4, MAv4 &normal4, MAreal U4, MAreal V4, MAv4 &colour4) {
	MAv4 &normal3;
	MAv4 &colour3;
	MAv4 &vert4;
	MAv4 &normal4;
	MAv4 &colour4;
	cQuadDecalBucket *this;
}

void cQuadDecalBucket::Update() {}

void cQuadDecalBucket::Update(CAutoPtr<IModelContainer,int> piToMC) {
	SUpdateModel updater;
	unsigned int nContainerID;
	unsigned int nId;
}

cRMMQuadDecalBucket* cRMMQuadDecalBucket::cRMMQuadDecalBucket() {
	CAutoPtr<IRuntimeModelModule,int> *this;
}

void cRMMQuadDecalBucket::~cRMMQuadDecalBucket(int __in_chrg) {
	uint32 i;
}

void cRMMQuadDecalBucket::Initialise(uint32 num_quads, MAreal max_quad_size, PI_MATERIAL_HANDLE material_handle) {
	uint8 quads_per_bin;
	uint8 i;
}

void cRMMQuadDecalBucket::SetVert(SStripVertexPNTC &vert, MAv4ref pos, MAv4ref norm, MAreal u, MAreal v, MAv4ref colour) {
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

void cRMMQuadDecalBucket::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	uint8 b;
	CAutoPtr<IRuntimeModelModule,int> *this;
}

CPS2ModelContainer* CPS2ModelContainer::CPS2ModelContainer() {
	IModelContainerPrivate *this;
	IModelContainer *this;
	IChunkDataModule *this;
}

void CPS2ModelContainer::~CPS2ModelContainer(int __in_chrg) {
	IModelContainerPrivate *this;
	IModelContainer *this;
	IChunkDataModule *this;
	SDataModule *this;
}

void CPS2ModelContainer::SetModelContainerType(EModelContainer containerType) {}

void CPS2ModelContainer::RegisterData(uint32 nOverride, CFileChunker *pChunker, uint32 nChunk) {}

void CPS2ModelContainer::RegisterData(CFileChunker *pChunk, uint32 nChunk) {}

void CPS2ModelContainer::UnRegisterData() {}

bool CPS2ModelContainer::AreYouDoneYet() {}

uint32 CPS2ModelContainer::GetChunkID() {}

void CPS2ModelContainer::Initialise(EModelContainer type, void *data) {}

void CPS2ModelContainer::Release() {}

bool CPS2ModelContainer::UpdateModel(SUpdateModel *data) {}

void CPS2ModelContainer::SetActualModelContainer(PS2ModelContainer *modelContainer) {}

PS2ModelContainer* CPS2ModelContainer::GetActualModelContainer() {}

void CPS2ModelContainer::BeginParticleGroupCreation() {}

PI_MODEL_HANDLE CPS2ModelContainer::AddParticleGroup(SParticleGroup *data) {}

void CPS2ModelContainer::EndParticleGroupCreation() {}

void CPS2ModelContainer::UpdateParticles(SUpdateParticle *data) {}

void CPS2ModelContainer::UpdateParticles(SUpdateLineParticle *data) {}

void CPS2ModelContainer::SetDrawInterface(CAutoPtr<IDrawToModelContainer,int> piDrawToModelContainer) {}

void CPS2ModelContainer::Draw() {}

void CPS2ModelContainer::Draw(void *self) {}

void CPS2MovieDecoder::~CPS2MovieDecoder(int __in_chrg) {
	IMovieDecoder *this;
	IInterface *this;
}

void CPS2MovieDecoder::SetNextMovieFrameInterface(CAutoPtr<INextMovieFrame,int> piNextMovieFrame) {}

void* CPS2MovieDecoder::GetMovieBufferMemory(SMovieInfo *pSMovieInfo) {}

PI_MATERIAL_HANDLE CPS2MovieDecoder::DecodeMovieFrame(void *pData, uint32 nDataSize) {}

void CPS2MovieDecoder::Init(IRendererMovie *renderer) {}

void CPS2MovieDecoder::Release() {}

void CPS2MovieDecoder::NextFrame() {
	CPS2MovieDecoder *pToCopy;
	CPS2MovieDecoder *from;
	CPS2MovieDecoder *p;
	IMovieDecoder *from;
}

CPS2RenderTarget* CPS2RenderTarget::CPS2RenderTarget() {
	IRenderTarget *this;
	IInterface *this;
}

void CPS2RenderTarget::~CPS2RenderTarget(int __in_chrg) {
	IRenderTarget *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

PI_MATERIAL_HANDLE CPS2RenderTarget::CaptureNextFrame() {}

bool CPS2RenderTarget::AreYouDoneYet() {}

bool CPS2RenderTarget::ReleaseCapture() {}

void CPS2RenderTarget::SetActualRenderTarget(PS2RenderTarget *target) {}

PS2RenderTarget* CPS2RenderTarget::GetActualRenderTarget() {}

void CPS2Renderer::~CPS2Renderer(int __in_chrg) {
	IRendererMovie *this;
	int __in_chrg;
	int __in_chrg;
	IRenderer *this;
	IChunkDataManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CPS2Renderer::Initialise() {
	EDisplayMode displayMode;
	RendererDisplayMode realDisplayMode;
}

void CPS2Renderer::Release() {}

void CPS2Renderer::DrawIfReady() {}

void CPS2Renderer::DeleteModelContainer(CAutoPtr<IModelContainer,int> &piModelContainer) {
	PS2ModelContainer *modelContainer;
	IModelContainer *p;
	IModelContainer *p;
}

CAutoPtr<IViewport,int> CPS2Renderer::CreateViewport(CAutoPtr<IDrawToViewport,int> drawToViewport) {
	CPS2Viewport *viewportWrapper;
	CPS2Viewport *pToCopy;
	CPS2Viewport *from;
	CPS2Viewport *p;
	CViewport *from;
}

void CPS2Renderer::DeleteViewport(CAutoPtr<IViewport,int> &piViewport) {
	CPS2Viewport *pViewportWrapper;
	PS2Viewport *viewport;
	CAutoPtr<IViewport,int> &rcpToCopy;
	CAutoPtr<IViewport,int> &from;
	CAutoPtr<IViewport,int> *this;
}

CAutoPtr<IViewport,int> CPS2Renderer::CreateViewport2D(CAutoPtr<IDrawToViewport,int> drawToViewport) {
	CPS2Viewport *viewportWrapper;
	CPS2Viewport *pToCopy;
	CPS2Viewport *from;
	CPS2Viewport *p;
	CViewport *from;
}

void CPS2Renderer::DeleteViewport2D(CAutoPtr<IViewport,int> &piViewport) {
	CPS2Viewport *pViewportWrapper;
	PS2Viewport *viewport;
	CAutoPtr<IViewport,int> &rcpToCopy;
	CAutoPtr<IViewport,int> &from;
	CAutoPtr<IViewport,int> *this;
}

CAutoPtr<IChunkDataModule,int> CPS2Renderer::CreateModule() {}

void CPS2Renderer::DeleteModule(CAutoPtr<IChunkDataModule,int> &module) {
	CAutoPtr<IModelContainer,int> piModelContainer;
	CAutoPtr<IChunkDataModule,int> &rcpToCopy;
	CAutoPtr<IChunkDataModule,int> &from;
	IChunkDataModule *p;
	IChunkDataModule *p;
	CAutoPtr<IChunkDataModule,int> *this;
}

void* CPS2Renderer::OhMyGod(uint size) {}

void CPS2Renderer::WereAllDoomed(void *block) {}

CAutoPtr<IRenderTarget,int> CPS2Renderer::CreateRenderTarget(SRenderTarget *data) {
	PS2RenderTarget *actualRenderTarget;
	PS2RenderTarget *target;
}

void CPS2Renderer::DeleteRenderTarget(CAutoPtr<IRenderTarget,int> &wrapper) {
	CAutoPtr<IRenderTarget,int> &rcpToCopy;
	CAutoPtr<IRenderTarget,int> &from;
	IRenderTarget *p;
	IRenderTarget *p;
	CAutoPtr<IRenderTarget,int> &r;
}

void CPS2Renderer::SetMoodPrivate(ERendererMood mood_id, void *pData) {}

void CPS2Renderer::SetGameTime(float gameTime) {}

CAutoPtr<IViewport,int> CPS2Renderer::TheyThinkItsAllOver() {
	PS2Viewport *result;
	CPS2Viewport *wrapper;
	PS2Viewport *this;
	CPS2Viewport *pToCopy;
	CPS2Viewport *from;
	CPS2Viewport *p;
	CViewport *from;
}

unsigned int CPS2Renderer::GetNumberDebugOptions() {}

char* CPS2Renderer::GetDebugOptionName(unsigned int index) {}

int CPS2Renderer::GetDebugOptionMin(unsigned int index) {}

int CPS2Renderer::GetDebugOptionMax(unsigned int index) {}

int CPS2Renderer::GetDebugOptionValue(unsigned int index) {}

void CPS2Renderer::SetDebugOptionValue(unsigned int index, int value) {}

bool CPS2Renderer::SetRendererMode(ERendererMode mode) {}

ERendererMode CPS2Renderer::GetRendererMode() {}

CAutoPtr<IMovieDecoder,int> CPS2Renderer::CreateMovieDecoder(CAutoPtr<INextMovieFrame,int> nextFrame) {}

void CPS2Renderer::DeleteMovieDecoder(CAutoPtr<IMovieDecoder,int> &decoder) {}

void CPS2Renderer::DecodeMovieFrame(void *data, unsigned int dataSize, SMovieInfo *movieInfo) {
	SPS2MovieInstance instance;
}

void CPS2Renderer::GetBoundingBox(PI_MODEL_HANDLE hModel, MAv4 *result) {}

ERendererLightingMode CPS2Renderer::GetLightingMode(PI_MODEL_HANDLE hModel) {}

void CPS2Renderer::SetLightingMode(PI_MODEL_HANDLE hModel, ERendererLightingMode mode) {}

CPS2Viewport* CPS2Viewport::CPS2Viewport() {}

void CPS2Viewport::~CPS2Viewport(int __in_chrg) {}

float CPS2Viewport::GetWidth() {
	PS2Viewport *this;
}

float CPS2Viewport::GetHeight() {
	PS2Viewport *this;
}

void CPS2Viewport::SetViewportSize(float fWidth, float fHeight) {}

float CPS2Viewport::GetXPosition() {
	PS2Viewport *this;
}

float CPS2Viewport::GetYPosition() {
	PS2Viewport *this;
}

void CPS2Viewport::SetViewportPosition(float fX, float fY) {}

float CPS2Viewport::GetFOV() {
	PS2Viewport *this;
}

void CPS2Viewport::SetFOV(float fFOV) {}

float CPS2Viewport::GetAspectRatio() {
	PS2Viewport *this;
}

void CPS2Viewport::SetAspectRatio(float fAspect) {
	PS2Viewport *this;
}

void CPS2Viewport::SetLightingConfig(ELightingConfig eConfig) {}

void CPS2Viewport::SetAmbientLight(MAv4 *ambient) {}

void CPS2Viewport::SetDirectionalLight(SDirLight *sun, SDirLight *shadow) {
	MAv4 *this;
	MAv4 *this;
	PS2Viewport *this;
	MAv4 *this;
	PS2Viewport *this;
}

MAm4& CPS2Viewport::GetCameraToWorldTransform() {}

void CPS2Viewport::SetFog(SFog *pFog) {}

void CPS2Viewport::SetMotionBlur(float fMotionBlur) {
	PS2Viewport *this;
}

void CPS2Viewport::SetDrawInterface(CAutoPtr<IDrawToViewport,int> piDrawToViewport) {}

void CPS2Viewport::AddRegion() {}

bool CPS2Viewport::IsBoxVisible(MAv4 *box, bool bOccluderCheck, bool bUseAntiOccluders, uint32 roomMask) {}

bool CPS2Viewport::IsModelVisible(SInstanceBase *instance) {}

void CPS2Viewport::AddStaticInstance(SStaticInstance *pInstance) {}

int CPS2Viewport::AddStaticInstances(SStaticInstance *pInstance, int n) {}

int CPS2Viewport::AddStaticInstances(SLitStaticInstance *pInstance, int n) {}

void CPS2Viewport::AddStaticInstance(SLitStaticInstance *pInstance) {}

bool CPS2Viewport::AddLinearMorphInstance(SLinearMorphInstance *pInstance) {}

bool CPS2Viewport::AddLinearMorphInstance(SLitLinearMorphInstance *pInstance) {}

void CPS2Viewport::AddRunTimeModelInstance(SRunTimeModelInstance *pInstance) {}

void CPS2Viewport::AddRunTimeModelInstance(SLitRunTimeModelInstance *pInstance) {}

void CPS2Viewport::AddBonedInstance(SBonedInstance *pInstance) {
	SPS2SimpleBonedInstance simpleInstance;
}

void CPS2Viewport::AddBonedInstance(SLitBonedInstance *pInstance) {
	SPS2LitSimpleBonedInstance simpleInstance;
}

void CPS2Viewport::AddSpriteInstance(SSpriteInstance *pInstance) {}

void CPS2Viewport::AddPerVertexColourResponseInstance(SPerVertexColourResponseInstance *instance) {}

void CPS2Viewport::AddAntiShadowConeInstance(SAntiShadowConeInstance *instance) {}

void CPS2Viewport::AddStripInstance(SStripInstancePNC *pInstance) {}

void CPS2Viewport::AddStripInstance(SStripInstancePNT *pInstance) {}

void CPS2Viewport::AddStripInstance(SStripInstancePNTC *pInstance) {}

void CPS2Viewport::AddParticleGroupInstance(SParticleGroupInstance *pInstance) {}

void CPS2Viewport::SetOccluders(CFrustrum *pFrustrum) {}

void CPS2Viewport::SetActualViewport(PS2Viewport *viewport) {}

PS2Viewport* CPS2Viewport::GetActualViewport() {}

CPS2Viewport* CPS2Viewport::GetPointer() {}

void CPS2Viewport::Draw(void *self) {}

void CPS2Viewport::GetViewportPosition(MAv4 &viewportPosition, MAv4 worldPosition) {}

int CPS2Viewport::RemainingInstances() {}

void PS2DrawToViewport::Draw(PS2Viewport *viewport) {
	CAutoPtr<IDrawToViewport,int> *this;
	CAutoPtr<CPS2Viewport,int> &rcpToCopy;
	CAutoPtr<CPS2Viewport,int> &from;
}

void PS2DrawToViewport::setHamsterViewport(unsigned int viewportIndex, CAutoPtr<CPS2Viewport,int> viewportWrapper) {}

void PS2DrawToViewport::SetActualDrawToViewport(CAutoPtr<IDrawToViewport,int> drawToViewport) {}

void PS2DrawToViewport_Draw(void *self, PS2Viewport *viewport) {
	CAutoPtr<CPS2Viewport,int> &rcpToCopy;
	CAutoPtr<CPS2Viewport,int> &from;
}

creator_function_return_type hamster::CHamsterObjectCreator<CRendererHandler, IRendererHandler>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<DebugModel, IDebugModel>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<COccluderManager, IOccluderManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<COccluderModule, IOccluderModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CRuntimeModelManager, IRuntimeModelManager>::Create() {
	int i;
}

creator_function_return_type hamster::CHamsterObjectCreator<CRuntimeModelModule, IRuntimeModelModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CPS2Renderer, IRenderer>::Create() {}

static void MovieCallbackFunction(void *callbackData) {
	CPS2MovieDecoder *this;
	CPS2MovieDecoder *pToCopy;
	CPS2MovieDecoder *from;
	CPS2MovieDecoder *p;
	IMovieDecoder *from;
}

void ITimeFrame::TimeUpdate() {}

void CRendererHandler::~CRendererHandler(int __in_chrg) {
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	SHamsterDelete d;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IRendererHandler *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CRendererHandler::Initialise() {}

void CRendererHandler::DrawIfReady() {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

CAutoPtr<IRenderer,int> CRendererHandler::CreateRenderer() {
	bool bMainRendererCreated;
	CAutoPtr<IRenderer,int> piRenderer;
	creator_function_return_type p;
	creator_function_return_type p;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<IRenderer,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<IRenderer,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<IRenderer,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IRenderer,int>,2,ri::fuz_container_failure_policy> *this;
}

void CRendererHandler::DeleteRenderer(CAutoPtr<IRenderer,int> &rpiRenderer) {
	CAutoPtr<IRenderer,int> &__val;
	CAutoPtr<IRenderer,int> &__val;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	CAutoPtr<IRenderer,int> &rhs;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	CAutoPtr<IRenderer,int> &lhs;
	CAutoPtr<IRenderer,int> &r;
	CAutoPtr<IRenderer,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IRenderer,int> &r;
}

void CRendererHandler::Step() {
	CRendererHandler *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IRenderer,int>,2,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	uint32 t;
	float &__b;
	float &__b;
	float hz;
}

void CRendererHandler::SetMinimumFrameRate(float fps) {}

void CRendererHandler::SetMaximumFrameRate(float fps) {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer) {
	ECageType eCage;
	IChunkDataModule *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<IRuntimeModelModule>(IRuntimeModelModule *pPointer) {
	ECageType eCage;
	IRuntimeModelModule *ptr;
	ECageType eCage;
}

void ITimeFrame::~ITimeFrame(int __in_chrg) {
	IInterface *this;
	int __in_chrg;
}

void void hamster::SHamsterDelete::operator()<IRenderer>(IRenderer *pPointer) {
	ECageType eCage;
	IRenderer *ptr;
	ECageType eCage;
}

void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

void void hamster::DeleteSingletonObjectVar<IRenderer>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	IRenderer *p;
	IRenderer *pPointer;
	ECageType eCage;
	IRenderer *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Renderer_Source_Renderer.cppKdbaaa() {}
