// STATUS: NOT STARTED

#include "DrawVehicle.h"

float MiscVehicleStuff::fHeightIncrement;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void MiscVehicleStuff::DrawFakeShadow(MAm4 &worldTransformationMatrix, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, bool bGroundPlaneIsWheelPlane) {
	sBlobShadow blobbo;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
}

void MiscVehicleStuff::DrawFakeHeadlightBeams(CAutoPtr<IViewport,int> piViewport, MAm4 &m4VehicleMatrix, CAutoPtr<const IVehicleSpecification,int> piSpec, bool drawleft, bool drawright) {
	int HLLS[2];
	sLampInfo *pLampInfo;
	float fade;
	MAm4 *this;
	MAreal result;
	STerrainInformation *pResult;
	sHeadlightsOnRoad HLinst;
	MAv4 tpos;
	MAv4 vpos;
	MAv4 vn;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAv4 &rhs;
	MAreal dummy;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAv4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MiscVehicleStuff::DrawPS2RTQuadHeadLights(CAutoPtr<IViewport,int> piViewport, MAm4 &m4VehicleMatrix, CAutoPtr<const IVehicleSpecification,int> piSpec, bool drawleft, bool drawright) {
	int HLLS[2];
	sLampInfo *pLampInfo;
	float fade;
	MAm4 *this;
	MAreal result;
	sHeadlightsOnRoad HLinst;
	MAv4 tpos;
	PHLineCollisionParameters lineParameters;
	PHLineCollisionResult lineResults;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAv4 &rhs;
	MAreal dummy;
	MAm4 *this;
	MAv4 result;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

void MiscVehicleStuff::DrawVehicleBasic(CAutoPtr<IViewport,int> piViewport, MAm4 &m4VehicleMatrix, ELodType carlod, MAv4ref tint, CAutoPtr<const IVehicleSpecification,int> piSpec, uint scratchbase, ePartSubType *pLights, uint optionin) {
	cInitLightingSettings initlight;
	int option;
	uint8 *pScratch;
	MAm4 m4local[2];
	cBatchLinearMorphInstance &BatchLinearMorphInstance;
	SNewVehicleHierarchyInstancePart *pIParts;
	SNewVehicleHierarchyPart *pParts;
	CNewVehicleHierarchyWalker walker;
	bool headlightson;
	MAm4 &m4VM;
	SDirLight *this;
	MAv4 *this;
	void *place;
	SNewVehicleHierarchyPart *pFirstPart;
	cBatchLinearMorphInstance *this;
	SBatchedLinearMorphInstance *pret;
	void *place;
	uint128_t t1;
	uint128_t t2;
	ELodType lhs;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint skip;
	CNewVehicleHierarchyWalker walker;
	cBatchLinearMorphInstance *this;
	SNewVehicleHierarchyPart *pFirstPart;
	ePartSubType *tpLight;
	ePartSubType &__y;
	cBatchLinearMorphInstance *this;
	SBatchedLinearMorphInstance *pret;
	void *place;
	uint128_t t1;
	uint128_t t2;
	uint32 model;
	uint base;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint vehicle_UID;
	uint skip;
	cBatchLinearMorphInstance *this;
	CAutoPtr<IFlareManager,int> piFlares;
	MAv4 hlfcol;
	int HLLS[2];
	sLampInfo *pLampInfo;
	MAv4 *this;
	MAm4 *this;
	MAv4 &v0;
	MAm4 *this;
	MAm4 *this;
	MAv4 &v0;
	MAm4 *this;
}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

cInitLightingSettings* cInitLightingSettings::cInitLightingSettings(CAutoPtr<IVehicleManager,int> piVM, CAutoPtr<const IVehicle,int> piVehicle, MAm4 &m4VM) {
	SDirLight *this;
	MAv4 *this;
}

bool cInitLightingSettings::Bothered() {}

void cInitLightingSettings::operator()(SLitLinearMorphInstance &instance) {}

void cInitLightingSettings::operator()(SLitLinearMorphInstances &instance) {}

cBatchLinearMorphInstance* cBatchLinearMorphInstance::cBatchLinearMorphInstance(CAutoPtr<IViewport_Draw,int> ipiVP, MAm4 *pMats, cInitLightingSettings *pinitlight, bool bdynamic, sLight *pLights) {
	cInitLightingSettings *this;
}

void cBatchLinearMorphInstance::~cBatchLinearMorphInstance(int __in_chrg) {}

void cBatchLinearMorphInstance::Switch(bool bdynamiclightingnow) {}

void cBatchLinearMorphInstance::Send() {}

SBatchedLinearMorphInstance* cBatchLinearMorphInstance::Get() {
	SBatchedLinearMorphInstance *pret;
	void *place;
	uint128_t t2;
	uint128_t t1;
}

uint cBatchLinearMorphInstance::GetLight() {}

void cBatchLinearMorphInstance::operator()(SBatchedLinearMorphInstance &instance) {}

SLitLinearMorphInstances& cBatchLinearMorphInstance::GetLitInstances() {}

void cBatchLinearMorphInstance::Flush() {
	cBatchLinearMorphInstance *this;
}

bool MiscVehicleStuff::AdvanceSkipMaybe(CNewVehicleHierarchyWalker &walker, bool skip) {
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	CNewVehicleHierarchyWalker *this;
	uint skip;
	CNewVehicleHierarchyWalker *this;
}
