// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_WATER_CWATERMANAGER_H
#define PROJECTS_DRIVER4_DATA_WATER_CWATERMANAGER_H

struct SStripVertexPNTC {
	float pos[3];
	float normal[3];
	float uv[2];
	float colour[4];
};

struct Face {
	MAv4 m_Verts[4];
	
	Face& operator=();
	Face();
	Face();
	MAv4 GetVert();
};

struct DebugBox {
	Face m_Faces[6];
	float m_fXWidth;
	float m_fYHeight;
	float m_fZLength;
	
	DebugBox& operator=();
	DebugBox(float fXWidth, float fYHeight, float fZLength);
	DebugBox();
	DebugBox();
	void SetWidth();
	void SetHeight();
	void SetLength();
	void SetPoints(float fLowX, float fLowY, float fLowZ, float fHighX, float fHighY, float fHighZ);
	float GetWidth();
	float GetHeight();
	float GetLength();
	Face& GetFace();
	void SetVerts(float fXWidth, float fYHeight, float fZLength);
};

typedef struct {
	float CX;
	float CZ;
	float CT;
	float DX;
	float DZ;
	float DT;
	float scaleCX;
	float scaleCZ;
	float scaleDX;
	float scaleDZ;
	float halfSize;
} WaveData;

struct CWaterManager : IDrawToRuntimeModelModule {
private:
	float m_fTimeOffset;
	CAutoPtr<IRuntimeModelModule,int> m_pRTNearWaterModel;
	float m_fWaveFactor;
	float m_fAmplitudeFactor;
	float m_fSpeedFactor;
	float m_fScale;
	float m_fYScale;
	float m_fTexScale;
	uint m_nModelNum;
	float m_fWaterRed;
	float m_fWaterGreen;
	float m_fWaterBlue;
	float m_fWaterAlpha;
	float m_fCameraX;
	float m_fCameraY;
	float m_fCameraZ;
	float m_fWaterHeight;
	MAv2 m_v2StartTexCoords;
	float m_fXStart;
	float m_fZStart;
	int m_iMeshSideLength;
	float m_fCurrentTime;
	float m_fRangeFactor;
	bool m_bUpdateWaterMesh;
	float m_fSpecColourR;
	float m_fSpecColourG;
	float m_fSpecColourB;
	float m_fLightX;
	float m_fLightY;
	float m_fLightZ;
	WaveData m_waves[3];
	CVSfxSeaSparkles *m_pSeaSparkles;
	CAutoPtr<IRuntimeModelModule,int> m_pRTHorizonGlowModel;
	CAutoPtr<IRuntimeModelModule,int> m_pRTSunGlowModel;
	CAutoPtr<IRuntimeModelModule,int> m_pRTSemiCircleGlowModel;
	PI_MATERIAL_HANDLE m_StencilClearHandle;
	bool m_bDrawHorizonGlow;
	bool m_bSpecular;
	uint32_t m_uiCurTerrainPosScan;
	MAv4 m_v4TerrainScanPoints[7];
	bool m_bTerrainActivePoints[7];
	bool m_bWaterVisible;
	MAv4 m_v4PrevScanPos;
	bool m_bPrevScanResult;
	DebugBox m_WaterVisibilityBoundingBoxes[4];
	MAm4 m_m4WaterVisibilityBoundingBoxTransforms[4];
	MAv4 m_v4WaterVisibilityBoxColours[4];
	
public:
	CWaterManager& operator=();
	CWaterManager();
	CWaterManager();
	/* vtable[1] */ virtual CWaterManager(CWaterManager*, int, void);
	void Initialise();
	void Draw(MAm4ref m4CameraMatrix, CAutoPtr<IViewport,int> piViewport);
	void Step();
	float GetSeaLevel();
	bool IsWaterPresent(MAv2ref Pos, float &fWaterHeight);
	void SetCurrentTime(float time);
	/* vtable[2] */ virtual void Draw();
	void CreateWaterRTModel(CAutoPtr<IRuntimeModelModule,int> &piRTModel, PI_MATERIAL_HANDLE hMaterial, uint uiNumModels, uint uiNumVerts);
	float GetWaveY(float x, float y, float z, MAv4 *normal, float fYScale, float time);
private:
	bool WaterVisibility();
	bool IsCameraInWaterVisibilityBoxes(MAv4ref v4CameraPos);
	bool IsCameraInWaterVisibilityBox(DebugBox *pBox, MAm4ref m4BoxTransform, MAv4 &v4BoxColour, MAv4ref v4CameraPos);
	void DrawNearWater(MAm4ref m4CameraMatrix, CAutoPtr<IViewport,int> piViewport);
	void DrawHorizonGlow(MAm4ref m4CameraMatrix, CAutoPtr<IViewport_Draw,int> piViewport);
	void DrawSeaSparkles(MAm4ref m4CameraMatrix);
	void CalculateRowAllWaves(SStripVertexPNTC *row, SinCosVal &seeds[3][2], float xPos, float texU);
	void CalculateRow(SStripVertexPNTC *row, int rowWidth, SinCosVal *data, WaveData *wave);
	void WriteStripedRow(SStripVertexPNTC *meshSeg, int direction, SStripVertexPNTC *row1, SStripVertexPNTC *row2);
	void SetGridVal(SStripVertexPNTC &vertex, SinCosVal &val, WaveData *wave);
};

struct CAutoPtr<const IRuntimeModelModule,int> {
	IRuntimeModelModule *m_pPointer;
	
	CAutoPtr<const IRuntimeModelModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IRuntimeModelModule,int>& operator=();
	IRuntimeModelModule* operator->();
	IRuntimeModelModule* operator IRuntimeModelModule *();
	bool operator<();
};

extern float g_fWidthModifier;
extern bool WATER_DEBUG;
extern bool PS2_SUN_GLOW_ON;
extern bool PS2_SEMI_CIRCLE_ON;
extern bool PS2_HORIZON_GLOW_ON;
extern bool PS2_STENCIL_BUFFERING_ON;
extern bool bMatrixCameraStore;
extern __vtbl_ptr_type CWaterManager virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern MAm4 m4Camera;
extern CSingleton<CWaterManager,ESingletonType_WaterManager,ECageType_End> singleton_WaterManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void CWaterManager::~CWaterManager(int __in_chrg);
MAreal maSin(MAreal x);
MAreal maCos(MAreal x);
void SetSStripVertexPNTC(SStripVertexPNTC *vertex, MAv4ref position, MAv4ref normal, MAv2ref texcoords, MAv4ref colour);
creator_function_return_type hamster::CHamsterObjectCreator<CWaterManager, CWaterManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Data_Water_CWaterManager.cpp6Faaaa();

#endif // PROJECTS_DRIVER4_DATA_WATER_CWATERMANAGER_H
