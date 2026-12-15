// STATUS: PORTED
// note (retest 2026-12-14, classified): BeginDrawingVVs 0x3071d0 / EndDrawingVVs 0x307ce8 = bytes of the raw batchmem buffer holding a cBatchLinearMorphInstance (PC layout)
// bucket: broken   PS2 file: Projects/Vehicles/Dev/Vehicles/VirtualVehicle/virtualVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/VirtualVehicle/virtualVehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>
#include <string.h>
#include <math.h>

// Defined in this file in the original (ref/uncc_src): batcher aliases batchmem.
struct cBatchLinearMorphInstance &_14VirtualVehicle_batcher = *reinterpret_cast<struct cBatchLinearMorphInstance *>(_14VirtualVehicle_batchmem);

// 0x3071d0 VirtualVehicle::BeginDrawingVVs
void VirtualVehicle__BeginDrawingVVs(struct CAutoPtr_IViewport_int_ piVP) {
	// locals in the PS2 build (incl. inlined callees):
	// CViewport *p;
	// CViewport *from;
	// float result;
	// int128_t vec1;
	struct sLight *pLights = VehicleDayNightCycleStubs__LitInstancesRequired() ? _14VirtualVehicle_pLightsBuffer : nullptr;
	new (_14VirtualVehicle_batchmem) cBatchLinearMorphInstance(CAutoPtr_IViewport_Draw_int_{(CViewport *)piVP.m_pPointer}, nullptr, nullptr, false, pLights);
	CPS2Viewport *viewport = (CPS2Viewport *)piVP.m_pPointer;
	_14VirtualVehicle_mcam = viewport->GetCameraToWorldTransform();
	_14VirtualVehicle_fova = viewport->GetFOV();
	float half = _14VirtualVehicle_fova * 0.5f;
	_14VirtualVehicle_cfova = vu0_cos(half + BITCAST(float, 0x3e860a92u));    // vcallms 0x530; + pi/12
	_14VirtualVehicle_cfova2 = vu0_cos(half + BITCAST(float, 0x3fc90fdbu));   // + pi/2
	_14VirtualVehicle_roomzeroisvisible = true;
}

// 0x3072f0 VirtualVehicle::draw
void VirtualVehicle__draw(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAm4 &worldTransformationMatrix, struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, int tint, ePartSubType *pLights, unsigned int unused5, struct sLight *pIllumination) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal flud;
	// MAreal mldmconfl;
	// bool headlightsareon;
	// uint tint2;
	// ELodType carlod;
	// MAreal LM;
	// struct cVehicleProperties *pProps;
	// eVPropID vehicle_lod_dists[4];
	// int32 tr;
	// ELodType vehicle_lods[4];
	// float lld;
	// float hld;
	// float llf;
	// float hlf;
	// eVPropID colourlist[16];
	// MAreal result;
	// ePartSubType *tpLights;
	// ePartSubType &__x;
	// CViewport *p;
	// CViewport *from;
	// uint128_t t1;
	// uint128_t t2;
	// struct SBatchedLinearMorphInstance &instance;
	// struct SLinearMorphInstance instance;
	// struct CAutoPtr_IFlareManager_int_ piFlares;
	// struct MAv4 hlfcol;
	// int HLLS[2];
	// struct sLampInfo *pLampInfo;
	// struct MAv4 &v0;
	// Hand-written from the asm (0x3072f0).
	if (!_14VirtualVehicle_roomzeroisvisible)
		return;
	struct MAm4 &mat = worldTransformationMatrix;
	CVehicleSpecification *spec = static_cast<CVehicleSpecification *>(vehicleSpecificationAutoPtr.m_pPointer);
	const float *mpos = AP_F4(mat.m_Matrix.col[3]);
	const float *cpos = AP_F4(_14VirtualVehicle_mcam.m_Matrix.col[3]);
	const float *cdir = AP_F4(_14VirtualVehicle_mcam.m_Matrix.col[2]);
	float d[4];
	for (int l = 0; l < 4; l++)
		d[l] = mpos[l] - cpos[l];
	float dist = sqrtf(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]);
	float cosang = (((d[0] * cdir[0] + d[1] * cdir[1]) + d[2] * cdir[2]) + d[3] * cdir[3]) / dist;
	if (-_14VirtualVehicle_cfova2 < cosang && 24.0f < dist)
		return;
	bool headlights = false;
	if (pLights != nullptr) {
		for (ePartSubType *p = pLights; (int)*p != 999; p++) {
			int t = (int)*p;
			if ((unsigned int)(t - 0x4e) < 2u || t == 0x32 || t == 0x33) {
				headlights = true;
				break;
			}
		}
	}
	if (headlights && VehicleDayNightCycleStubs__HeadlightBeamsRequired() && dist < 75.0f)
		MiscVehicleStuff__DrawFakeHeadlightBeams(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, mat, vehicleSpecificationAutoPtr, true, true);
	if (-_14VirtualVehicle_cfova < cosang && 8.0f < dist)
		return;
	const float halfPi = BITCAST(float, 0x3fc90fdbu);
	const struct sValue *tweak = spec->m_HandlingMagicVals.m_TweakVals;
	float size = 0.0f;
	float screen = dist * _14VirtualVehicle_fova;
	if (!(screen == 0.0f))
		size = spec->m_BoundingRadius / screen;
	int lodIndex = 0;
	while (size < 3.0f / (BITCAST(float, tweak[VirtualVehicle__draw__vehicle_lod_dists[lodIndex]].data) * halfPi) && lodIndex != 3)
		lodIndex++;
	int carlod = (int)VirtualVehicle__draw__vehicle_lods[lodIndex];
	if (carlod == 2 && !((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetHighDetailDrawPermission())
		carlod = 4;
	if (carlod != 1 && VehicleDayNightCycleStubs__BlobShadowsRequired())
		MiscVehicleStuff__DrawFakeShadow(mat, vehicleSpecificationAutoPtr, true);
	float fadeNear = 3.0f / (BITCAST(float, tweak[VirtualVehicle__draw__vehicle_lod_dists[2]].data) * halfPi);
	float fadeFar = 3.0f / (((BITCAST(float, tweak[VirtualVehicle__draw__vehicle_lod_dists[0]].data) + BITCAST(float, tweak[VirtualVehicle__draw__vehicle_lod_dists[1]].data)) * 0.5f) * halfPi);
	bool bLightsVisible = fadeNear <= size;
	unsigned int option = (unsigned int)tint & 7u;
	uint32 rgba = tweak[VirtualVehicle__draw__colourlist[option]].data;
	const float inv255 = BITCAST(float, 0x3b808081u);
	float r = (float)(int)(rgba >> 24) * inv255;
	float g = (float)(int)((rgba & 0xff0000u) >> 16) * inv255;
	float b = (float)(int)((rgba & 0xff00u) >> 8) * inv255;
	float a = (float)(int)(rgba & 0xffu) * inv255;
	if (carlod == 2 || carlod == 4) {
		int shadow1 = VehicleDayNightCycleStubs__ShadowsRequired() ? 0x20 : 0;
		carlod = carlod | shadow1 | 0x100;
		int shadow2 = VehicleDayNightCycleStubs__ShadowsRequired() ? 0x20 : 0;
		carlod = carlod | shadow2;
		struct MAv4 colour;
		AP_SET4(colour.m_Vector, r, g, b, a);
		MiscVehicleStuff__DrawVehicleBasic(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, mat, (ELodType)carlod, colour, vehicleSpecificationAutoPtr, 0,
			bLightsVisible ? nullptr : pLights, option);
		if (!bLightsVisible)
			return;
	} else {
		struct SBatchedLinearMorphInstance *inst = _14VirtualVehicle_batcher.Get();
		inst->nTransformIndex = -1;
		inst->mtxWorldTransform = mat;
		AP_SET4(inst->colour.m_Vector, r, g, b, a);
		inst->fAlpha = 0.0f;
		inst->eLOD = (ELodType)carlod;
		float zero = inst->fAlpha;
		inst->whichSubstance = 0;
		inst->fZone2 = zero;
		inst->fZone1 = zero;
		inst->hModel = spec->m_LODhandle;
		if (VehicleDayNightCycleStubs__LitInstancesRequired()) {
			uint idx = _14VirtualVehicle_batcher.GetLight();
			inst->nLightIndex = (int)idx;
			struct sLight *light = &_14VirtualVehicle_pLightsBuffer[idx & 0x03ffffffu];   // PS2: idx << 6 wraps at 32 bits
			if (pIllumination != nullptr) {
				*light = *pIllumination;
			} else if (!((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetVehicleLighting(CAutoPtr_const_IVehicle_int_{nullptr}, mat, light->eConfig, light->ambColour, light->light)) {
				light->eConfig = (ELightingConfig)0;
				AP_SET4(light->light.vDir.m_Vector, zero, -1.0f, zero, zero);
				AP_SET4(light->light.vColour.m_Vector, zero, zero, zero, zero);
				AP_SET4(light->ambColour.m_Vector, zero, zero, zero, zero);
			}
		}
	}
	if (pLights == nullptr || !headlights)
		return;
	if (spec->m_Allin1lighthandle.handle_m == (decltype(spec->m_Allin1lighthandle.handle_m))0xccccccccu)
		return;
	float fade = 1.0f - (size - fadeNear) / (fadeFar - fadeNear);
	fade = fade < 1.0f ? fade : 1.0f;   // min.s
	fade = fade > 0.0f ? fade : 0.0f;   // max.s
	struct SLinearMorphInstance instance;
	instance.mtxWorldTransform = mat;
	AP_SET4(instance.colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	instance.hModel.handle_m = (decltype(instance.hModel.handle_m))0xccccccccu;
	instance.roomMask = 1;
	instance.distanceFromCamera = 0.0f;
	instance.eLOD = (ELodType)2;
	instance.whichSubstance = 0;
	instance.bDisableShininess = false;
	instance.fAlpha = VehicleDayNightCycleStubs__DimLightValue();
	instance.whichSubstance = 0;
	instance.hModel = spec->m_Allin1lighthandle;
	float zone = fade * (instance.fAlpha * BITCAST(float, 0x3f4ccccdu));   // 0.8
	instance.fZone1 = zone;
	instance.fZone2 = zone;
	((CPS2Viewport *)piViewport.m_pPointer)->AddLinearMorphInstance(&instance);
	if (!VehicleDayNightCycleStubs__HeadlightFlaresRequired() || carlod == 1)
		return;
	struct CAutoPtr_IFlareManager_int_ flares = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetFlareManager();
	struct MAv4 flareColour = ((CLifeEnvironment *)_7hamster_g_aSingletons[0xaf])->GetHeadlightFlareColour();
	AP_F4(flareColour.m_Vector)[3] = VehicleDayNightCycleStubs__DimLightValue();
	int HLLS[2];
	spec->GetHeadlights(HLLS);
	struct sLampInfo *lamps = spec->GetLampInfo();
	const float *c0 = AP_F4(mat.m_Matrix.col[0]), *c1 = AP_F4(mat.m_Matrix.col[1]);
	const float *c2 = AP_F4(mat.m_Matrix.col[2]), *c3 = AP_F4(mat.m_Matrix.col[3]);
	for (int n = 0; n < 2; n++) {
		if (HLLS[n] == -1)
			continue;
		if (n == 1 && HLLS[1] == HLLS[0])
			continue;
		const float *lp = AP_F4(lamps[HLLS[n]].info.pos.m_Vector);
		struct MAv4 pos, dir;
		float w[4];
		for (int l = 0; l < 4; l++)
			w[l] = ((c0[l] * lp[0] + c1[l] * lp[1]) + c2[l] * lp[2]) + c3[l] * lp[3];
		memcpy(AP_F4(pos.m_Vector), w, 16);
		dir.m_Vector = mat.m_Matrix.col[2];
		flares.m_pPointer->CIFlareManager::AddDirectionalFlare(pos, dir, 1.5f, 1.0f, flareColour);
	}
}

// 0x307ce8 VirtualVehicle::EndDrawingVVs
void VirtualVehicle__EndDrawingVVs() {
	_14VirtualVehicle_batcher.~cBatchLinearMorphInstance();
}

