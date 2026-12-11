// STATUS: NOT STARTED

#include "virtualVehicle.h"

cBatchLinearMorphInstance &VirtualVehicle::batcher = VirtualVehicle::batchmem;
sLight *VirtualVehicle::pLightsBuffer = VirtualVehicle::lightsmem;
MAm4 VirtualVehicle::mcam;
unsigned char VirtualVehicle::batchmem[4720];
unsigned char VirtualVehicle::lightsmem[2048];
MAreal VirtualVehicle::fova;
MAreal VirtualVehicle::cfova;
MAreal VirtualVehicle::cfova2;
bool VirtualVehicle::roomzeroisvisible;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void VirtualVehicle::BeginDrawingVVs(CAutoPtr<IViewport,int> piVP) {
	CViewport *p;
	CViewport *from;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
}

void VirtualVehicle::draw(CAutoPtr<IViewport_Draw,int> piViewport, MAm4 &worldTransformationMatrix, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, int tint, ePartSubType *pLights, sLight *pIllumination) {
	MAreal flud;
	MAreal mldmconfl;
	bool headlightsareon;
	uint tint2;
	ELodType carlod;
	MAreal LM;
	cVehicleProperties *pProps;
	static eVPropID vehicle_lod_dists[4] = {
		/* [0] = */ eVProp_LOD1switchPS2,
		/* [1] = */ eVProp_LOD2switchPS2,
		/* [2] = */ eVProp_LOD3switchPS2,
		/* [3] = */ eVProp_LOD4switchPS2
	};
	int32 tr;
	static ELodType vehicle_lods[4] = {
		/* [0] = */ LT_HIGH,
		/* [1] = */ LT_1,
		/* [2] = */ LT_2,
		/* [3] = */ LT_LOW
	};
	float lld;
	float hld;
	float llf;
	float hlf;
	static eVPropID colourlist[16] = {
		/* [0] = */ eVProp_Colour1RGBA,
		/* [1] = */ eVProp_Colour2RGBA,
		/* [2] = */ eVProp_Colour3RGBA,
		/* [3] = */ eVProp_Colour4RGBA,
		/* [4] = */ eVProp_Colour5RGBA,
		/* [5] = */ eVProp_Colour6RGBA,
		/* [6] = */ eVProp_Colour7RGBA,
		/* [7] = */ eVProp_Colour8RGBA,
		/* [8] = */ eVProp_Colour9RGBA,
		/* [9] = */ eVProp_Colour10RGBA,
		/* [10] = */ eVProp_Colour11RGBA,
		/* [11] = */ eVProp_Colour12RGBA,
		/* [12] = */ eVProp_Colour13RGBA,
		/* [13] = */ eVProp_Colour14RGBA,
		/* [14] = */ eVProp_Colour15RGBA,
		/* [15] = */ eVProp_Colour16RGBA
	};
	MAm4 *this;
	MAreal result;
	MAreal result;
	ePartSubType *tpLights;
	ePartSubType &__x;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	cVehicleProperties *this;
	CViewport *p;
	CViewport *from;
	uint128_t t1;
	uint128_t t2;
	SBatchedLinearMorphInstance &instance;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	SLinearMorphInstance instance;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void VirtualVehicle::EndDrawingVVs() {}

void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_VirtualVehicle_virtualVehicle.cppTDaaaa() {}
