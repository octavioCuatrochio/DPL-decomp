// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_RENDERER_SOURCE_RENDERER_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_RENDERER_SOURCE_RENDERER_H

struct MAv4 {
private:
	long128 m_Vector;
	
public:
	MAv4& operator=();
	MAv4();
	static MAv4 construct(/* parameters unknown */);
	static MAv4 construct(/* parameters unknown */);
	static MAv4 construct(/* parameters unknown */);
	static MAv4 construct(/* parameters unknown */);
	static MAv4 construct(/* parameters unknown */);
	MAv4();
	MAv4();
	MAv4();
	MAv4();
	MAv4& operator=();
	void setAsPosition();
	void setAsDirection();
	void setW1();
	void setW0();
	void setW();
	void setZero();
	MAreal dot();
	MAreal dotWithoutW();
	MAreal dotWithW();
	MAv4 lerp();
	MAv4 operator*();
	MAv4& operator*=();
	void shiftLeft();
	bool approxEqual();
	MAreal& operator[]();
	MAreal operator[]();
	MAv4 operator+();
	MAv4& operator+=();
	MAv4 operator-();
	MAv4& operator-=();
	MAv4 operator*();
	MAv4& operator*=();
	MAv4 operator/();
	MAv4& operator/=();
	MAv4 cross();
	MAv4 rotate(MAq &q);
	void getNormal();
	void getNormal4();
	void getNormal3();
	MAv4 operator-();
	MAreal length();
	MAreal lengthWithW();
	MAreal lengthWithoutW();
	bool isZero();
	bool isZero();
	bool isZeroExact();
	void getMaxWithW();
	void getMinWithW();
	void getFloorWithW();
	void getCeilWithW();
	void getRoundedTowardZeroWithW();
	static MAv4 Zero(/* parameters unknown */);
	static MAv4& importFromFloatArray(/* parameters unknown */);
};

struct PI_MATERIAL_HANDLE {
private:
	uint32 handle_m;
	
public:
	PI_MATERIAL_HANDLE& operator=();
	PI_MATERIAL_HANDLE();
	void MakeHandle();
	unsigned int GetId();
	unsigned int GetContainerId();
	PI_MATERIAL_HANDLE();
	PI_MATERIAL_HANDLE();
	void operator=();
	PI_MATERIAL_HANDLE();
	bool operator!=();
	bool operator==();
	bool operator<();
};

typedef PI_MATERIAL_HANDLE PI_MODEL_HANDLE;

enum EStripType {
	ST_TRIANGLE = 0,
	ST_LINE = 1,
	ST_POINT = 2,
	ST_TRIANGLE_LIST = 3,
	ST_QUAD_LIST = 4,
	ST_LINE_LIST = 5
};

struct IModelContainer : IChunkDataModule {
	IModelContainer& operator=();
	IModelContainer();
	IModelContainer();
	/* vtable[6] */ virtual IModelContainer(IModelContainer*, int, void);
	/* vtable[7] */ virtual void Initialise();
	/* vtable[8] */ virtual void Release();
	/* vtable[9] */ virtual void SetDrawInterface();
	/* vtable[10] */ virtual void Draw();
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[11] */ virtual bool UpdateModel();
	/* vtable[12] */ virtual void BeginParticleGroupCreation();
	/* vtable[13] */ virtual PI_MODEL_HANDLE AddParticleGroup();
	/* vtable[14] */ virtual void EndParticleGroupCreation();
	/* vtable[15] */ virtual void UpdateParticles();
	/* vtable[16] */ virtual void UpdateParticles();
};

struct CAutoPtr<IModelContainer,int> {
	IModelContainer *m_pPointer;
	
	CAutoPtr<IModelContainer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IModelContainer,int>& operator=();
	IModelContainer* operator->();
	IModelContainer* operator IModelContainer *();
	bool operator<();
};

struct cQuadDecalBucket {
private:
	uint m_MaxQuads;
	SStripVertexPNTC *m_Verts;
	uint32 m_nQuads;
	uint32 m_Next;
	PI_MODEL_HANDLE m_hModel;
	PI_MATERIAL_HANDLE m_hMat;
	CAutoPtr<IModelContainer,int> m_piMC;
	bool m_selfallocatedbuffer;
	
public:
	cQuadDecalBucket& operator=();
	cQuadDecalBucket(uint nquads, PI_MODEL_HANDLE hModel, PI_MATERIAL_HANDLE hMat, CAutoPtr<IModelContainer,int> piMC, SStripVertexPNTC *pBuffer);
	cQuadDecalBucket();
	cQuadDecalBucket(cQuadDecalBucket*, int, void);
	void Reset();
	static uint SeparateModelsRequired(/* parameters unknown */);
	static uint VerticesPerModel(/* parameters unknown */);
	static EStripType PrimitiveType(/* parameters unknown */);
private:
	void SetVert(SStripVertexPNTC &svert, MAv4 &vert, MAv4 &normal, MAreal U, MAreal V, MAv4 &colour);
	void AddQuadInternal(MAv4 &vert1, MAv4 &normal1, MAreal U1, MAreal V1, MAv4 &colour1, MAv4 &vert2, MAv4 &normal2, MAreal U2, MAreal V2, MAv4 &colour2, MAv4 &vert3, MAv4 &normal3, MAreal U3, MAreal V3, MAv4 &colour3, MAv4 &vert4, MAv4 &normal4, MAreal U4, MAreal V4, MAv4 &colour4);
	void Inc();
public:
	void AddQuad(MAv4 &vert1, MAv4 &normal1, MAreal U1, MAreal V1, MAv4 &colour1, MAv4 &vert2, MAv4 &normal2, MAreal U2, MAreal V2, MAv4 &colour2, MAv4 &vert3, MAv4 &normal3, MAreal U3, MAreal V3, MAv4 &colour3, MAv4 &vert4, MAv4 &normal4, MAreal U4, MAreal V4, MAv4 &colour4);
	void AddQuadNoUpdate(MAv4 &vert1, MAv4 &normal1, MAreal U1, MAreal V1, MAv4 &colour1, MAv4 &vert2, MAv4 &normal2, MAreal U2, MAreal V2, MAv4 &colour2, MAv4 &vert3, MAv4 &normal3, MAreal U3, MAreal V3, MAv4 &colour3, MAv4 &vert4, MAv4 &normal4, MAreal U4, MAreal V4, MAv4 &colour4);
	void Update(CAutoPtr<IModelContainer,int> piToMC);
	void Update();
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &transform, sPassLightsAround *pcopylight, bool dolighting, bool dovisibilitytest, uint whichsubstance);
};

struct SBonedInstance : SInstanceBase {
	int nNumBones;
	MAm4 *pBoneTransforms;
	ELodType eLod;
	float fAlpha;
	float fScale;
};

struct SLitBonedInstance : SBonedInstance {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

struct SParticleGroup {
	PI_MATERIAL_HANDLE hMaterial;
	int nNumParticles;
	EParticleType eType;
};

struct IRuntimeModelModule : IInterface {
	IRuntimeModelModule& operator=();
	IRuntimeModelModule();
	IRuntimeModelModule();
	/* vtable[1] */ virtual IRuntimeModelModule(IRuntimeModelModule*, int, void);
	/* vtable[2] */ virtual bool Initialise();
	/* vtable[3] */ virtual SStripVertexPNTC* GetVertexPointer();
	/* vtable[4] */ virtual void UpdateModel();
	/* vtable[5] */ virtual void DrawModel();
	/* vtable[6] */ virtual void DrawLitModel();
	/* vtable[7] */ virtual void SetDrawInterface();
};

struct IDrawToRuntimeModelModule : IInterface {
	IDrawToRuntimeModelModule& operator=();
	IDrawToRuntimeModelModule();
	IDrawToRuntimeModelModule();
	/* vtable[1] */ virtual IDrawToRuntimeModelModule(IDrawToRuntimeModelModule*, int, void);
	/* vtable[2] */ virtual void Draw();
};

struct ITimeFrame : IInterface, link<ITimeFrame,ri::chain::impl::DefaultGroupId> {
private:
	difference m_step_remain;
	difference m_step_time;
	bool m_paused;
	
public:
	ITimeFrame& operator=();
	ITimeFrame();
	ITimeFrame();
	/* vtable[1] */ virtual ITimeFrame(ITimeFrame*, int, void);
	/* vtable[2] */ virtual void Step();
	float GetStepFraction();
	/* vtable[3] */ virtual void TimeUpdate();
	void SetTimeFrameStepRate();
	bool StepOccursBefore();
};

struct SStripVertexPC {
	float pos[3];
	float colour[4];
	float pad[5];
};

struct CPS2Viewport {
private:
	PS2Viewport *actualViewport_m;
	CAutoPtr<IDrawToViewport,int> drawToViewport_m;
	MAm4 cameraToWorld_m;
	
public:
	CPS2Viewport& operator=();
	CPS2Viewport();
	CPS2Viewport();
	CPS2Viewport(CPS2Viewport*, int, void);
	float GetWidth();
	float GetHeight();
	void SetViewportSize(float fWidth, float fHeight);
	float GetXPosition();
	float GetYPosition();
	void SetViewportPosition(float fX, float fY);
	float GetFOV();
	void SetFOV(float fFOV);
	float GetAspectRatio();
	void SetAspectRatio(float fAspect);
	void SetLightingConfig(ELightingConfig eConfig);
	void SetAmbientLight(MAv4 *ambient);
	void SetDirectionalLight(SDirLight *sun, SDirLight *shadow);
	MAm4& GetCameraToWorldTransform();
	void SetCameraToWorldTransform(MAm4 &mtxCamera);
	void SetOccluders(CFrustrum *pFrustrum);
	void SetFog(SFog *pFog);
	void SetMotionBlur(float fMotionBlur);
	void GetViewportPosition(MAv4 &viewportPosition, MAv4 worldPosition);
	void SetDrawInterface(CAutoPtr<IDrawToViewport,int> piDrawToViewport);
	void AddRegion();
	bool IsBoxVisible(MAv4 *box, bool bOccluderCheck, bool bUseAntiOccluders, uint32 roomMask);
	bool IsModelVisible(SInstanceBase *instance);
	void AddStaticInstance(SLitStaticInstance *pInstance);
	int AddStaticInstances(SLitStaticInstance *pInstance, int n);
	int AddStaticInstances();
	void AddStaticInstance();
	void AddBonedInstance(SLitBonedInstance *pInstance);
	void AddBonedInstance();
	bool AddLinearMorphInstance(SLitLinearMorphInstance *pInstance);
	bool AddLinearMorphInstance();
	bool AddLinearMorphInstance();
	bool AddLinearMorphInstance();
	bool AddLinearMorphInstance();
	void AddRunTimeModelInstance(SLitRunTimeModelInstance *pInstance);
	void AddRunTimeModelInstance();
	void AddSpriteInstance(SSpriteInstance *pInstance);
	void AddStripInstance(SStripInstancePNTC *pInstance);
	void AddStripInstance();
	void AddStripInstance();
	void AddStripInstance();
	void AddStripInstance();
	void AddParticleGroupInstance(SParticleGroupInstance *pInstance);
	void AddPerVertexColourResponseInstance(SPerVertexColourResponseInstance *instance);
	void AddAntiShadowConeInstance(SAntiShadowConeInstance *instance);
	int RemainingInstances();
	void SetActualViewport(PS2Viewport *viewport);
	PS2Viewport* GetActualViewport();
	CPS2Viewport* GetPointer();
	static void Draw(/* parameters unknown */);
};

struct CAutoPtr<IViewport_Draw,int> {
	CViewport *m_pPointer;
	
	CAutoPtr<IViewport_Draw,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IViewport_Draw,int>& operator=();
	CViewport* operator->();
	CViewport* operator CPS2Viewport *();
	bool operator<();
};

struct IRuntimeModelManager : IInterface {
	IRuntimeModelManager& operator=();
	IRuntimeModelManager();
	IRuntimeModelManager();
	/* vtable[1] */ virtual IRuntimeModelManager(IRuntimeModelManager*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IRuntimeModelModule,int> CreateRuntimeModelModule();
	/* vtable[3] */ virtual void DeleteRuntimeModelModule();
};

struct IDrawToModelContainer : IInterface {
	IDrawToModelContainer& operator=();
	IDrawToModelContainer();
	IDrawToModelContainer();
	/* vtable[1] */ virtual IDrawToModelContainer(IDrawToModelContainer*, int, void);
	/* vtable[2] */ virtual void Draw();
};

enum ERendererMode {
	RM_NORMAL = 0,
	RM_MOVIE = 1,
	RM_FASTLOAD = 2,
	RM_QUIT = 3,
	RM_DISABLE_DRAWIFREADY = 4,
	RM_ENABLE_DRAWIFREADY = 5,
	RM_NUM = 6
};

struct IRendererDebugOptions : IBaseDebugOptions {
};

enum ERendererLightingMode {
	LM_None = 0,
	LM_Reflective = 1,
	LM_Emissive_Night = 2,
	LM_Emissive_24hr = 3,
	LM_No_Mood_Influence = 4
};

struct IRenderer : IChunkDataManager, IRendererDebugOptions {
	IRenderer& operator=();
	IRenderer();
	IRenderer();
	/* vtable[1] */ virtual IRenderer(IRenderer*, int, void);
	/* vtable[6] */ virtual bool Initialise();
	/* vtable[7] */ virtual void Release();
	/* vtable[8] */ virtual bool SetRendererMode();
	/* vtable[9] */ virtual ERendererMode GetRendererMode();
	/* vtable[10] */ virtual void DrawIfReady();
	/* vtable[11] */ virtual CAutoPtr<IModelContainer,int> CreateModelContainer();
	/* vtable[12] */ virtual void DeleteModelContainer();
	/* vtable[13] */ virtual CAutoPtr<IViewport,int> CreateViewport();
	/* vtable[14] */ virtual void DeleteViewport();
	/* vtable[15] */ virtual CAutoPtr<IViewport,int> CreateViewport2D();
	/* vtable[16] */ virtual void DeleteViewport2D();
	/* vtable[17] */ virtual CAutoPtr<IMovieDecoder,int> CreateMovieDecoder();
	/* vtable[18] */ virtual void DeleteMovieDecoder();
	/* vtable[19] */ virtual CAutoPtr<IRenderTarget,int> CreateRenderTarget();
	/* vtable[20] */ virtual void DeleteRenderTarget();
	/* vtable[21] */ virtual void SetGameTime();
	/* vtable[22] */ virtual CAutoPtr<IViewport,int> TheyThinkItsAllOver();
	/* vtable[23] */ virtual void* OhMyGod();
	/* vtable[24] */ virtual void WereAllDoomed();
	/* vtable[25] */ virtual void GetBoundingBox();
	/* vtable[26] */ virtual ERendererLightingMode GetLightingMode();
	/* vtable[27] */ virtual void SetLightingMode();
private:
	/* vtable[28] */ virtual void SetMoodPrivate();
};

struct SLitStaticInstance : SStaticInstance {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

struct IMovieDecoder : IInterface {
	IMovieDecoder& operator=();
	IMovieDecoder();
	IMovieDecoder();
	/* vtable[1] */ virtual IMovieDecoder(IMovieDecoder*, int, void);
	/* vtable[2] */ virtual void SetNextMovieFrameInterface();
	/* vtable[3] */ virtual void* GetMovieBufferMemory();
	/* vtable[4] */ virtual PI_MATERIAL_HANDLE DecodeMovieFrame();
};

struct INextMovieFrame : IInterface {
	INextMovieFrame& operator=();
	INextMovieFrame();
	INextMovieFrame();
	/* vtable[1] */ virtual INextMovieFrame(INextMovieFrame*, int, void);
	/* vtable[2] */ virtual void NextMovieFrame();
};

struct CAutoPtr<IMovieDecoder,int> {
	IMovieDecoder *m_pPointer;
	
	CAutoPtr<IMovieDecoder,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMovieDecoder,int>& operator=();
	IMovieDecoder* operator->();
	IMovieDecoder* operator IMovieDecoder *();
	bool operator<();
};

struct SStripInstanceSCT {
	EStripType type;
	unsigned int numVertices;
	PI_MATERIAL_HANDLE materialID;
	SStripVertexSCT *pVertices;
};

struct QuadBin {
	PackedQuad *m_quads;
	uint8 m_rtm;
	uint8 m_max_quads;
	uint8 m_num_quads;
	uint8 m_fade_step;
	uint32 m_time_to_live;
};

struct cRMMQuadDecalBucket {
private:
	CAutoPtr<IRuntimeModelModule,int> m_rtm_quads;
	MAreal m_max_quad_size;
	MAm4 m_identity;
	QuadBin m_quad_bin[5];
	uint8 m_bin;
	float m_zbias;
	
public:
	cRMMQuadDecalBucket& operator=();
	cRMMQuadDecalBucket();
	cRMMQuadDecalBucket();
	cRMMQuadDecalBucket(cRMMQuadDecalBucket*, int, void);
	void Initialise(uint32 num_quads, MAreal max_quad_size, PI_MATERIAL_HANDLE material_handle);
	void AddQuad(MAv4ref position, MAv4ref normal, MAreal size);
	void Step();
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
private:
	void UpdateRTModel(uint8 bin);
	void UpdateQuad(SStripVertexPNTC *vb, MAv4ref position, MAv4ref normal, MAreal size, MAv4ref colour);
	void SetVert(SStripVertexPNTC &vert, MAv4ref pos, MAv4ref norm, MAreal u, MAreal v, MAv4ref colour);
};

struct sRTLitInstanceLighting {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

struct SUpdateParticleCommon {
	int nFirstParticle;
	int nNumParticles;
	PI_MODEL_HANDLE hParticleGroup;
};

struct SUpdateParticle : SUpdateParticleCommon {
	SParticle *pParticles;
};

struct SUpdateLineParticle : SUpdateParticleCommon {
	SLineParticle *pLineParticles;
};

struct SLinearMorphInstance : SInstanceBase {
	ELodType eLOD;
	float fAlpha;
	float fZone1;
	float fZone2;
	bool bDisableShininess;
};

struct SLitLinearMorphInstance : SLinearMorphInstance {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

struct IOccluderManager : IChunkDataManager {
	IOccluderManager& operator=();
	IOccluderManager();
	IOccluderManager();
	/* vtable[1] */ virtual IOccluderManager(IOccluderManager*, int, void);
	/* vtable[6] */ virtual void Build();
	/* vtable[7] */ virtual void Clear();
	/* vtable[8] */ virtual void AddAntiOccluder();
	/* vtable[9] */ virtual void SetCurrentCameraRoomMask();
};

struct CAutoPtr<IRenderer,int> {
	IRenderer *m_pPointer;
	
	CAutoPtr<IRenderer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IRenderer,int>& operator=();
	IRenderer* operator->();
	IRenderer* operator IRenderer *();
	bool operator<();
};

typedef struct {
	uint32 videoWidth;
	uint32 videoHeight;
	uint32 videoDepth;
	uint32 numBuffers;
	uint32 allocationSize;
} SMovieInfo;

struct SLinearMorphInstances {
	int nNumInstances;
	SBatchedLinearMorphInstance *pBatchedInstances;
	MAm4 *pObject2WorldTransforms;
};

struct SPerVertexColourResponseInstance : SInstanceBase {
	MAm4 mtxVertexLightingFixer;
	ELodType eLod;
};

struct SMultiLightLinearMorphInstances : SLitLinearMorphInstances {
	sLight *pLights;
};

struct SAntiShadowConeInstance {
	MAm4 mtxObjectToWorld;
	float angle;
	float length;
};

struct sPassLightsAround {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

enum EFormat {
	FMT_DEFAULT = 0,
	FMT_NUM = 1
};

struct SRenderTarget {
	int nHeight;
	int nWidth;
	int nRenderBin;
	EFormat format;
	bool bUseMinimalMemory;
};

struct SFrustra {
	MAm4 mtxEdges;
	MAm4 quadPoints;
	MAv4 vecNearClip;
	bool bInFrustrum;
private:
	unsigned char pad1[3];
	uint32 pad2;
public:
	uint32 roomMask;
};

struct CFrustrum {
private:
	SFrustra m_QuadFrustra[30];
	MAv4 m_vecCameraPos;
	int m_nNumUsedQuadFrustra;
	bool m_bViewFrustrumPresent;
	float m_fSolidAngleCullValue;
	int m_pFreeList[30];
	int m_nFreeListLength;
	int m_nNumUsedAntiOccluders;
	uint32 m_currentCameraRoomMask;
	SFrustra m_AntiOccluders[30];
	
public:
	CFrustrum& operator=();
	CFrustrum();
private:
	uint8 testPointInside();
	uint8 testPointInside();
	MAv4 buildPlane(MAv4 a, MAv4 b, MAv4 c);
	void extrudePoints(MAv4 &pointA, MAv4 &pointB, MAv4 V, SFrustra &rFrustrum);
public:
	void SetCameraPosition();
	void SetCurrentCameraRoomMask(uint32 roomMask);
	void SetViewFrustrumPresent(bool bPresent);
	void AddQuadOccluder(MAv4 topLeft, MAv4 topRight, MAv4 bottomRight, MAv4 bottomLeft);
	void AddQuadAntiOccluder(MAv4 topLeft, MAv4 topRight, MAv4 bottomRight, MAv4 bottomLeft, uint32 roomMask);
	bool IsBoxFullyOccluded(MAv4 *corners);
	bool IsSphereFullyOccluded(MAv4 sphere);
	bool IsSpherePartiallyOccluded(MAv4 sphere);
	bool IsBoxOccluded(MAv4 *corners);
	bool IsBoxInFrustrum(MAv4 *corners);
	bool IsBoxAntiOccluded(MAv4 *corners, uint32 roomMask);
	bool IsBoxPartiallyOccluded();
	bool IsPointOccluded();
	bool IsLineOccluded();
	bool IsQuadOccluded();
	bool IsBoxVisible();
	int GetNumOccluders();
	CFrustrum();
	MAv4 GetCameraPos();
};

struct PS2RenderTarget {
private:
	PS2Renderer *renderer_m;
	SRenderTarget data_m;
	
public:
	PS2RenderTarget& operator=();
	PS2RenderTarget();
	PS2RenderTarget();
	void initialise();
	void setData();
	PI_MATERIAL_HANDLE captureNextFrame();
	bool releaseCapture();
	bool areYouDoneYet();
};

extern bool g_bExtendOccluders;
extern bool g_bDebugOccluders;
extern bool g_bDrawOccluders;
extern bool g_bUseAntiOccluders;
extern float g_fOccluderSolidAngleValue;
extern char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
extern __wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
extern __vtbl_ptr_type CPS2Renderer::IRendererDebugOptions virtual table[9];
extern __vtbl_ptr_type CPS2Renderer virtual table[31];
extern __vtbl_ptr_type CPS2RenderTarget virtual table[6];
extern __vtbl_ptr_type CPS2MovieDecoder virtual table[6];
extern __vtbl_ptr_type CPS2ModelContainer virtual table[20];
extern __vtbl_ptr_type CRuntimeModelModule::IDrawToModelContainer virtual table[4];
extern __vtbl_ptr_type CRuntimeModelModule virtual table[9];
extern __vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4];
extern __vtbl_ptr_type CRuntimeModelManager virtual table[5];
extern __vtbl_ptr_type COccluderModule virtual table[10];
extern __vtbl_ptr_type COccluderManager virtual table[11];
extern __vtbl_ptr_type DebugModel virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CRendererHandler,EObjectType_RendererHandler,ECageType_End> g_cRendererHandler;
extern CSingleton<DebugModel,ESingletonType_DebugModel,ECageType_End> {anonymous}::singleton_DebugModel;
extern CSingleton<COccluderManager,ESingletonType_OccluderManager,ECageType_End> singleton_occluderManager;
extern CFactory<COccluderModule,EFactoryType_OccluderModule,ECageType_End> factory_occluderModule;
extern CSingleton<CRuntimeModelManager,ESingletonType_RuntimeModelManager,ECageType_End> singleton_RuntimModelManager;
extern CFactory<CRuntimeModelModule,EFactoryType_RuntimeModelModule,ECageType_End> factory_RuntimeModelModule;
extern CSingleton<CPS2Renderer,EObjectType_MainRenderer,ECageType_End> ps2MainRenderer_g;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern SStripVertexPNTC CRuntimeModelModule::m_Buffer[506];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CRendererHandler::ITimeFrame virtual table[5];
extern __vtbl_ptr_type CRendererHandler virtual table[9];
extern __vtbl_ptr_type ITimeFrame virtual table[5];

void CRuntimeModelModule::~CRuntimeModelModule(int __in_chrg);
void DebugModel::~DebugModel(int __in_chrg);
void COccluderManager::~COccluderManager(int __in_chrg);
void COccluderModule::~COccluderModule(int __in_chrg);
void CRuntimeModelManager::~CRuntimeModelManager(int __in_chrg);
void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg);
void cQuadDecalBucket::~cQuadDecalBucket(int __in_chrg);
void cRMMQuadDecalBucket::~cRMMQuadDecalBucket(int __in_chrg);
void CPS2ModelContainer::~CPS2ModelContainer(int __in_chrg);
void CPS2MovieDecoder::~CPS2MovieDecoder(int __in_chrg);
void CPS2RenderTarget::~CPS2RenderTarget(int __in_chrg);
void CPS2Renderer::~CPS2Renderer(int __in_chrg);
void CPS2Viewport::~CPS2Viewport(int __in_chrg);
void PS2DrawToViewport_Draw(void *self, PS2Viewport *viewport);
creator_function_return_type hamster::CHamsterObjectCreator<CRendererHandler, IRendererHandler>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<DebugModel, IDebugModel>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<COccluderManager, IOccluderManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<COccluderModule, IOccluderModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CRuntimeModelManager, IRuntimeModelManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CRuntimeModelModule, IRuntimeModelModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CPS2Renderer, IRenderer>::Create();
void CRendererHandler::~CRendererHandler(int __in_chrg);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer);
void void hamster::SHamsterDelete::operator()<IRuntimeModelModule>(IRuntimeModelModule *pPointer);
void ITimeFrame::~ITimeFrame(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IRenderer>(IRenderer *pPointer);
void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
void void hamster::DeleteSingletonObjectVar<IRenderer>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Renderer_Source_Renderer.cppKdbaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_RENDERER_SOURCE_RENDERER_H
