// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Fragments/Types/VehiclePanel.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/VehiclePanel.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// PS2 cvt.w.s: truncate toward zero, saturating.
static inline int vp_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x27fd60 fragment::VehiclePanel::Create
bool fragment__VehiclePanel::Create(struct SCreateVehiclePanel1 &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	if (!fragment__Physical::Create(create_parameters.m_physical)) {
		return false;
	}
	float scale = vu0_from_bits(0x437f0000u);
	this->m_rgba_colour.r = (uint8_t)vp_f2i(AP_F4(create_parameters.m_rgba_colour.m_Vector)[0] * scale);
	this->m_rgba_colour.g = (uint8_t)vp_f2i(AP_F4(create_parameters.m_rgba_colour.m_Vector)[1] * scale);
	this->m_rgba_colour.b = (uint8_t)vp_f2i(AP_F4(create_parameters.m_rgba_colour.m_Vector)[2] * scale);
	this->m_rgba_colour.a = (uint8_t)vp_f2i(AP_F4(create_parameters.m_rgba_colour.m_Vector)[3] * scale);
	this->m_substance = create_parameters.m_substance;
	this->m_morphable = create_parameters.m_morphable;
	this->m_zone1 = create_parameters.m_zone1;
	this->m_zone2 = create_parameters.m_zone2;
	phObjectCollisionGroupSet((PHbaseObj *)this->m_physics_object, 2);
	unsigned int lineCheck = phObjectGetLineCheck((PHbaseObj *)this->m_physics_object);
	phObjectSetLineCheck((PHbaseObj *)this->m_physics_object, lineCheck ^ 2);
	return true;
}

// 0x27fe88 fragment::VehiclePanel::Draw
void fragment__VehiclePanel::Draw(struct SDrawHelper &draw_helper, float step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 inst_to_world;
	// ELodType lod;
	// MAreal dist;
	// MAreal bounding_radius;
	// ELodType &lod;
	// MAreal &nearest_distance;
	// struct SLitLinearMorphInstance instance;
	// struct Illumination lighting;
	// uint128_t t2;
	// uint128_t t1;
	MAm4 &to = *(MAm4 *)phObjectTransform((PHbaseObj *)this->m_physics_object);
	MAm4 blended = maSimpleBlend(this->m_prev_instance_to_world, to, step_fraction);
	MAm4 inst_to_world = blended * this->m_graphics_to_physics;
	// the PS2 reuses the product's stack slot as the Illumination (ambient/directional/direction = columns 0..2)
	Illumination lighting;
	memcpy(&lighting, &inst_to_world, sizeof(lighting));
	float bounding_radius = this->m_bounding_radius;
	float draw_distance = SDrawHelper::GetCutoffDistance(bounding_radius);
	MAv4 cr_position;
	for (int i = 0; i < 4; i++) {
		AP_F4(cr_position.m_Vector)[i] = vu0_sub(AP_F4(inst_to_world.m_Matrix.col[3])[i], AP_F4(draw_helper.m_camera_to_world.m_Matrix.col[3])[i]);
	}
	ELodType lod = (ELodType)0;
	float dist = 0.0f;
	if (!draw_helper.IsInFrustumCamRel(cr_position, bounding_radius, draw_distance, lod, dist)) {
		return;
	}
	SLitLinearMorphInstance instance;
	memset(&instance, 0, sizeof(instance));
	float colourScale = vu0_from_bits(0x3b808081u);
	AP_F4(instance.colour.m_Vector)[0] = (float)(int)this->m_rgba_colour.r * colourScale;
	AP_F4(instance.colour.m_Vector)[1] = (float)(int)this->m_rgba_colour.g * colourScale;
	AP_F4(instance.colour.m_Vector)[2] = (float)(int)this->m_rgba_colour.b * colourScale;
	AP_F4(instance.colour.m_Vector)[3] = (float)(int)this->m_rgba_colour.a * colourScale;
	instance.whichSubstance = (int)this->m_substance;
	instance.hModel = this->m_model_handle;
	instance.fZone2 = this->m_zone2;
	instance.fZone1 = this->m_zone1;
	instance.mtxWorldTransform = inst_to_world;
	instance.fAlpha = 1.0f;
	instance.eLOD = LT_HIGH;
	instance.roomMask = 0xffffffff;
	instance.bDisableShininess = false;
	instance.distanceFromCamera = 0.0f;
	MAv4 position;
	position.m_Vector = inst_to_world.m_Matrix.col[3];
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Illuminate(position, lighting);
	instance.eConfig = LC_AMDIR2;
	instance.ambColour = lighting.m_ambient_colour;
	instance.light.vDir = lighting.m_direction;
	instance.light.vColour = lighting.m_directional_colour;
	static_cast<CPS2Viewport *>(draw_helper.m_viewport.m_pPointer)->AddLinearMorphInstance(&instance);
}

