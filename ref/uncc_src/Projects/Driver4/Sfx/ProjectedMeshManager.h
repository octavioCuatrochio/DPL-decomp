// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_PROJECTEDMESHMANAGER_H
#define PROJECTS_DRIVER4_SFX_PROJECTEDMESHMANAGER_H

struct CAutoPtr<IRuntimeModelModule,int> {
	IRuntimeModelModule *m_pPointer;
	
	CAutoPtr<IRuntimeModelModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IRuntimeModelModule,int>& operator=();
	IRuntimeModelModule* operator->();
	IRuntimeModelModule* operator IRuntimeModelModule *();
	bool operator<();
};

typedef CPS2Viewport CViewport;

struct SRealWorldTimeInfo {
private:
	MAreal m_fHours;
	MAreal m_fMinutes;
	MAreal m_fSeconds;
	uint32_t m_uiTicks;
	
public:
	SRealWorldTimeInfo& operator=();
	SRealWorldTimeInfo();
	SRealWorldTimeInfo();
	void operator++();
	MAreal GetHours();
	MAreal GetMins();
	MAreal GetSeconds();
	uint32_t GetTicks();
};

struct CProjectedMeshManager : IDrawToRuntimeModelModule {
private:
	CViewport *m_piViewport;
	CAutoPtr<IRuntimeModelModule,int> m_piTreeShadowRTModel;
	CAutoPtr<IRuntimeModelModule,int> m_piStreetLightRTModel;
	CAutoPtr<IRuntimeModelModule,int> m_piStreetLightFlaresRTModel;
	float m_fTreeShadowOpacity;
	float m_fStreetLampOpacity;
	float m_fStreetLampSizeXModifier;
	float m_fStreetLampSizeYModifier;
	uint m_uiStreetLampSubstance;
	MAv4 m_v4CameraPreviousPos;
	float m_fPrevUpdateTime;
	uint32_t m_uiNumTreeShadowsVertsToDraw;
	uint32_t m_uiNumStreetPoolVertsToDraw;
	uint32_t m_uiNumStreetFlareVertsToDraw;
	SRealWorldTimeInfo m_Timer;
	
public:
	CProjectedMeshManager& operator=();
	CProjectedMeshManager();
	CProjectedMeshManager();
	/* vtable[1] */ virtual CProjectedMeshManager(CProjectedMeshManager*, int, void);
	CAutoPtr<CProjectedMeshManager,int> Initialise();
	void Step(CLifeMood *pLifeMood);
	void Draw(CAutoPtr<const IRuntimeModelModule,int> piModelContainer);
	/* vtable[2] */ virtual void Draw();
private:
	void DrawLitMeshes(CViewport *piViewport, CAutoPtr<IRuntimeModelModule,int> piRTModel, uint uiSubstanceNum);
	void DrawUnlitMeshes(CViewport *piViewport, CAutoPtr<IRuntimeModelModule,int> piRTModel, uint uiSubstanceNum);
	uint StepMeshes(CViewport *piViewport, CAutoPtr<IRuntimeModelModule,int> piRTModel, EAttractorType EnumAttractorType, float fMaxOpacity);
	uint StepStreetLightFlareMeshes(float fMaxOpacity, float fSizeXModifier, float fSizeYModifier);
	bool IsMeshVisible(CViewport *piViewport, ProjectedMeshDataModule *pProjectedMeshModule, uint uiMeshIndex, MAv4 v4MeshPos, DebugBox *pDebugBox, MAv4 *pDebugBoxColour);
	void GetTextureFixUpValues(Base *pAttractor, EAttractorType EnumAttractorType, float &fUVRange, float &fUVIncrement);
	float GetMeshOpacity(MAv4ref v4CameraPos, MAv4ref v4AttractorPos, float fAttractorSearchDist, float fMaxOpacity);
	float GetLightAttenuation(float fYOffset);
	bool IsTimeToUpdate();
	void CreateFlareVert(SStripVertexPNTC *pRTVerts, uint uiRTVertIndex, MAm4ref m4Transform, float fSizeXModifier, float fSizeYModifier, float fSizeZModifier, float fX, float fY, float fZ, float fAlpha, float fU, float fV);
};

struct CAutoPtr<CProjectedMeshManager,int> {
	CProjectedMeshManager *m_pPointer;
	
	CAutoPtr<CProjectedMeshManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CProjectedMeshManager,int>& operator=();
	CProjectedMeshManager* operator->();
	CProjectedMeshManager* operator CProjectedMeshManager *();
	bool operator<();
};

extern __vtbl_ptr_type ProjectedMeshInserter virtual table[4];
extern __vtbl_ptr_type CProjectedMeshManager virtual table[4];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CProjectedMeshManager,ESingletonType_ProjectedMeshManager,ECageType_End> singleton_projectedmeshmanager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CProjectedMeshManager::~CProjectedMeshManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CProjectedMeshManager, CProjectedMeshManager>::Create();
void ProjectedMeshInserter::~ProjectedMeshInserter(int __in_chrg);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
void _GLOBAL_$I$z__Projects_Driver4_Sfx_ProjectedMeshManager.cppbCaaaa();

#endif // PROJECTS_DRIVER4_SFX_PROJECTEDMESHMANAGER_H
