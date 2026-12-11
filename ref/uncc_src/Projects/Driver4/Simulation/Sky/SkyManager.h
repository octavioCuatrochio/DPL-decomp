// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_SKY_SKYMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_SKY_SKYMANAGER_H

struct CloudVert {
	MAv4 m_v4Pos;
	float m_fU;
	float m_fV;
};

struct CloudQuad {
	union {
		struct {
			CloudVert v1;
			CloudVert v2;
			CloudVert v3;
			CloudVert v4;
		};
		struct {
			CloudVert Vertices[4];
		};
	};
};

struct CloudQuadInstance {
	MAm4 m_m4PrevTransform;
	MAm4 m_m4Transform;
	MAv4 m_v4PrevColour;
	MAv4 m_v4Colour;
	float m_fNextStepZAngle;
	float m_fNextStepXAngle;
	CloudQuad *m_pOrigCloud;
};

struct SkyVertPos {
	float fX;
	float fY;
	float fZ;
};

struct SCloud {
	float m_fUmin;
	float m_fVmin;
	float m_fUmax;
	float m_fVmax;
	uint32 m_uiMatIndex;
};

struct fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy> {
private:
	a16 m_array[120];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CloudQuad& at();
	CloudQuad& at();
	CloudQuad& operator[]();
	CloudQuad& operator[]();
	CloudQuad* begin();
	CloudQuad* begin();
	CloudQuad* end();
	CloudQuad* end();
	reverse_iterator<CloudQuad *> rbegin();
	reverse_iterator<const CloudQuad *> rbegin();
	reverse_iterator<CloudQuad *> rend();
	reverse_iterator<const CloudQuad *> rend();
	CloudQuad& front();
	CloudQuad& front();
	CloudQuad& back();
	CloudQuad& back();
	void push_back();
	void pop_back();
	fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CloudQuad* erase();
	CloudQuad* erase();
	void clear();
	CloudQuad* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CloudQuad* typed_array();
	CloudQuad* typed_array();
	CloudQuad* indexed_pointer();
	CloudQuad* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<CloudQuadInstance,34,ri::fuz_container_failure_policy> {
private:
	a16 m_array[374];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CloudQuadInstance,34,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CloudQuadInstance& at();
	CloudQuadInstance& at();
	CloudQuadInstance& operator[]();
	CloudQuadInstance& operator[]();
	CloudQuadInstance* begin();
	CloudQuadInstance* begin();
	CloudQuadInstance* end();
	CloudQuadInstance* end();
	reverse_iterator<CloudQuadInstance *> rbegin();
	reverse_iterator<const CloudQuadInstance *> rbegin();
	reverse_iterator<CloudQuadInstance *> rend();
	reverse_iterator<const CloudQuadInstance *> rend();
	CloudQuadInstance& front();
	CloudQuadInstance& front();
	CloudQuadInstance& back();
	CloudQuadInstance& back();
	void push_back();
	void pop_back();
	fixed_vector<CloudQuadInstance,34,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CloudQuadInstance* erase();
	CloudQuadInstance* erase();
	void clear();
	CloudQuadInstance* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CloudQuadInstance* typed_array();
	CloudQuadInstance* typed_array();
	CloudQuadInstance* indexed_pointer();
	CloudQuadInstance* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<SCloudPositionAngles,34,ri::fuz_container_failure_policy> {
private:
	a4 m_array[68];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SCloudPositionAngles,34,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SCloudPositionAngles& at();
	SCloudPositionAngles& at();
	SCloudPositionAngles& operator[]();
	SCloudPositionAngles& operator[]();
	SCloudPositionAngles* begin();
	SCloudPositionAngles* begin();
	SCloudPositionAngles* end();
	SCloudPositionAngles* end();
	reverse_iterator<SCloudPositionAngles *> rbegin();
	reverse_iterator<const SCloudPositionAngles *> rbegin();
	reverse_iterator<SCloudPositionAngles *> rend();
	reverse_iterator<const SCloudPositionAngles *> rend();
	SCloudPositionAngles& front();
	SCloudPositionAngles& front();
	SCloudPositionAngles& back();
	SCloudPositionAngles& back();
	void push_back();
	void pop_back();
	fixed_vector<SCloudPositionAngles,34,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SCloudPositionAngles* erase();
	SCloudPositionAngles* erase();
	void clear();
	SCloudPositionAngles* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SCloudPositionAngles* typed_array();
	SCloudPositionAngles* typed_array();
	SCloudPositionAngles* indexed_pointer();
	SCloudPositionAngles* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CSkyManager : IChunkDataReceiverTemplate<IChunkDataModule> {
private:
	fixed_vector<CloudQuad,15,ri::fuz_container_failure_policy> m_CloudQuads;
	fixed_vector<CloudQuadInstance,34,ri::fuz_container_failure_policy> m_CloudQuadInstances;
	fixed_vector<SCloudPositionAngles,34,ri::fuz_container_failure_policy> m_CloudPositioningAnglesArray;
	CloudQuadInstance m_SunQuadInstance;
	CloudQuadInstance m_SunGlowQuadInstance;
	CloudQuadInstance m_MoonQuadInstance;
	CloudQuadInstance m_MoonGlowQuadInstance;
	CloudQuad m_SunQuad;
	CloudQuad m_SunGlowQuad;
	CloudQuad m_MoonQuad;
	CloudQuad m_MoonGlowQuad;
	MAm4 m_m4SunMoonTransform;
	MAm4 m_m4PrevSunMoonTransform;
	MAm4 m_m4SunMoonGlowTransform;
	MAm4 m_m4PrevSunMoonGlowTransform;
	MAv4 m_v4SunAndMoonSphereCentre;
	MAv4 m_v4SunMoonColour;
	MAv4 m_v4PrevSunMoonColour;
	MAv4 m_v4SunMoonGlowColour;
	MAv4 m_v4PrevSunMoonGlowColour;
	MAv4 m_v4SpherePos;
	MAv4 m_v4PrevSpherePos;
	MAv4 m_v4CloudSphereCentre;
	MAv3 m_v3CloudSphereDirection;
	uint *m_pHeaderData;
	SkyVertPos *m_pVertPositionData;
	SkyVertPos *m_pVertColourSetData;
	SCloud *m_pCloudData;
	SCloud *m_pSunData;
	SCloud *m_pSunGlowData;
	SCloud *m_pMoonData;
	SCloud *m_pMoonGlowData;
	uint32 m_uiNumSkyDomeVertices;
	uint32 m_uiNumColourSets;
	uint32 m_uiCloudMatIndex;
	uint32 m_uiNumVertsPerCloud;
	uint32 m_uiMaxNumRTClouds;
	float m_fSkyDomeWidth;
	float m_fZCloudDegsSeperationAngle;
	float m_fXCloudDegsSeperationAngle;
	float m_fCloudHeight;
	float m_fCloudSphereRadius;
	float m_fCloudRangeRadAngle;
	float m_fCloudRangeDegAngle;
	float m_fCloudRangeArcLength;
	float m_fCloudSphereCircumference;
	float m_fCloudScaleValue;
	float m_fSunAndMoonSphereRadius;
	float m_fSunAndMoonGlowSphereRadius;
	float m_fSunMoonSizeModifier;
	float m_fPrevSunMoonSizeModifier;
	float m_fSunMoonGlowSizeModifier;
	float m_fPrevSunMoonGlowSizeModifier;
	float m_fCloudAngleIncrement;
	CAutoPtr<IRuntimeModelModule,int> m_piRTSkyDomeModel;
	CAutoPtr<IRuntimeModelModule,int> m_piRTCloudQuads;
	CAutoPtr<IRuntimeModelModule,int> m_piRTSunModel;
	CAutoPtr<IRuntimeModelModule,int> m_piRTSunGlowModel;
	CAutoPtr<IRuntimeModelModule,int> m_piRTMoonModel;
	CAutoPtr<IRuntimeModelModule,int> m_piRTMoonGlowModel;
	void *m_pChunkData;
	CLifeMood *m_pLifeMood;
	bool m_bStepCalled;
	bool m_bInitialised;
	bool m_bSunWasSteppedLastTime;
	uint32_t m_uiStepCounter;
	MAm4 m_m4CameraTeleportBug;
	bool m_bCameraTeleportBug;
	
public:
	CSkyManager& operator=();
	CSkyManager(int __in_chrg);
	CSkyManager();
	/* vtable[1] */ virtual CSkyManager(CSkyManager*, int, void);
	CAutoPtr<CSkyManager,int> Initialise();
	void Step(CLifeMood *pLifeMood, uint uiColourSet1, uint uiColourSet2, float fBlendFactor);
	void Draw(CViewport *piViewport);
	void TeleportReset();
	void CameraTeleportReset(MAm4ref m4Camera);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
private:
	void InitialiseData(void *pData);
	void ReadChunkData(void *pData);
	void RegisterSkyDome();
	void RegisterClouds();
	void RegisterSunAndMoon();
	void StepSkyDomeMood(uint uiColourSet1, uint uiColourSet2, float fBlendFactor);
	void StepClouds(CLifeMood *pLifeMood);
	void StepSunAndMoon(CLifeMood *pLifeMood);
	void StepSkyObject(MAm4 &m4TransformRef, MAm4 &m4PrevTransformRef, MAv4 &v4Colour, MAv4 &v4PrevColour, float &fSizeModifier, float &fPrevSizeModifier, CLifeMood *pLifeMood, MAv4 v4MoodColour, float fDisplaySphereRadius, float fMoodSizeModifier);
	void StepStaticWindowGlowSphere();
	void UpdateCloudVerts(float fStepFraction);
	void UpdateSunAndMoon(float fStepFraction);
	void UpdateSkyObjectVerts(CAutoPtr<IRuntimeModelModule,int> pModel, CloudQuadInstance *pObject, MAm4ref m4PrevTransformRef, MAm4ref m4TransformRef, MAv4ref v4PrevColour, MAv4ref v4Colour, float fPrevSizeModifier, float fSizeModifier, float fStepFraction);
	void DrawSkyDome(CViewport *piViewport);
	void DrawClouds(CViewport *piViewport);
	void DrawSunAndMoon(CViewport *piViewport);
	void GenerateCloudQuads();
	void GenerateCloudInstances();
	void GenerateCloudDimensions(SCloud *pCloudData, float &fHeight, float &fWidth);
	void GenerateQuad(CloudQuad &Quad, SCloud *pQuadData);
	void GenerateCloudSphere();
	void GenerateSunAndMoonSphere();
	float GetCloudSeperationAngle(float fSize);
	bool AreCloudSeperationAnglesValid(float fZDegAngle, float fXDegAngle);
	MAm4 GetCloudTransformMatrix(MAv4 &v4SphereCentre, float &fSphereRadius, float &fRadXAngle, float &fRadYAngle, float &fRadZAngle);
	MAv4 GetCloudColour(float fRadCloudAngle, MAv4 v4EastColour, MAv4 v4WestColour);
	bool IsOccludedSunMoonVisible(MAv4ref v4SunMoonPos, float &fAlpha);
	void DrawStaticWindowGlowSphere(CViewport *piViewport, float fStepFraction);
	void ResetInterpolation();
};

struct CAutoPtr<CSkyManager,int> {
	CSkyManager *m_pPointer;
	
	CAutoPtr<CSkyManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CSkyManager,int>& operator=();
	CSkyManager* operator->();
	CSkyManager* operator CSkyManager *();
	bool operator<();
};

extern float g_fSkyLightning;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CSkyManager::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CSkyManager virtual table[7];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CSkyManager,ESingletonType_SkyManager,ECageType_End> singleton_skymanager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSkyManager::~CSkyManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CSkyManager, CSkyManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Sky_SkyManager.cppGEaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_SKY_SKYMANAGER_H
