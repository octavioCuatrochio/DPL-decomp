// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_DRAW_DRAWVEHICLE_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_DRAW_DRAWVEHICLE_H

struct CNewVehicleHierarchyWalker {
protected:
	SNewVehicleHierarchyPart *m_pFirstPart;
	SNewVehicleHierarchyPart *m_pLastPart;
	SNewVehicleHierarchyPart *m_pCurrentPart;
	uint32 m_PartBits;
	
public:
	CNewVehicleHierarchyWalker();
	CNewVehicleHierarchyWalker();
	CNewVehicleHierarchyWalker();
	void Reset();
	void Reset();
	SNewVehicleHierarchyPart& GetCurrentPart();
	SNewVehicleHierarchyPart& GetFirstPart();
	SNewVehicleHierarchyPart& GetBasePart();
	SNewVehicleHierarchyPart& GetParentPart();
	SNewVehicleHierarchyPart& GetParentPart();
	int GetCurrentPartIndex();
	bool Finished();
	bool AdvanceDepthFirst();
	bool AdvanceDepthFirstRegardless();
	bool AdvanceSkippingChildren();
	bool Find();
protected:
	CNewVehicleHierarchyWalker operator=();
};

struct SBatchedLinearMorphInstance : SLinearMorphInstance {
	int nTransformIndex;
	int nLightIndex;
};

struct SLitLinearMorphInstances : SLinearMorphInstances {
	MAv4 ambColour;
	SDirLight light;
	ELightingConfig eConfig;
};

struct cInitLightingSettings {
private:
	ELightingConfig m_LT;
	MAv4 m_Amb;
	SDirLight m_DL;
	bool m_bothered;
	
public:
	cInitLightingSettings& operator=();
	cInitLightingSettings(CAutoPtr<IVehicleManager,int> piVM, CAutoPtr<const IVehicle,int> piVehicle, MAm4 &m4VM);
	cInitLightingSettings();
	bool Bothered();
	void operator()(SLitLinearMorphInstances &instance);
	void operator()();
};

struct cBatchLinearMorphInstance {
private:
	unsigned char m_Instances[4608];
	SMultiLightLinearMorphInstances m_Batch;
	CAutoPtr<IViewport_Draw,int> m_piVP;
	uint m_nLights;
	bool m_bDynamicLighting;
	
public:
	cBatchLinearMorphInstance& operator=();
	cBatchLinearMorphInstance(CAutoPtr<IViewport_Draw,int> ipiVP, MAm4 *pMats, cInitLightingSettings *pinitlight, bool bdynamic, sLight *pLights);
	cBatchLinearMorphInstance();
	cBatchLinearMorphInstance(cBatchLinearMorphInstance*, int, void);
	void Switch(bool bdynamiclightingnow);
	void Send();
	SBatchedLinearMorphInstance* Get();
	uint GetLight();
	void operator()(SBatchedLinearMorphInstance &instance);
	SLitLinearMorphInstances& GetLitInstances();
private:
	void Flush();
};

extern float MiscVehicleStuff::fHeightIncrement;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void MiscVehicleStuff::DrawFakeShadow(MAm4 &worldTransformationMatrix, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, bool bGroundPlaneIsWheelPlane);
void MiscVehicleStuff::DrawFakeHeadlightBeams(CAutoPtr<IViewport,int> piViewport, MAm4 &m4VehicleMatrix, CAutoPtr<const IVehicleSpecification,int> piSpec, bool drawleft, bool drawright);
void MiscVehicleStuff::DrawPS2RTQuadHeadLights(CAutoPtr<IViewport,int> piViewport, MAm4 &m4VehicleMatrix, CAutoPtr<const IVehicleSpecification,int> piSpec, bool drawleft, bool drawright);
void MiscVehicleStuff::DrawVehicleBasic(CAutoPtr<IViewport,int> piViewport, MAm4 &m4VehicleMatrix, ELodType carlod, MAv4ref tint, CAutoPtr<const IVehicleSpecification,int> piSpec, uint scratchbase, ePartSubType *pLights, uint optionin);
void cBatchLinearMorphInstance::~cBatchLinearMorphInstance(int __in_chrg);
bool MiscVehicleStuff::AdvanceSkipMaybe(CNewVehicleHierarchyWalker &walker, bool skip);

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_DRAW_DRAWVEHICLE_H
