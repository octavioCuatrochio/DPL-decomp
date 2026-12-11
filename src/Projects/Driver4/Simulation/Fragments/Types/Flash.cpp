// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Fragments/Types/Flash.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/Flash.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x27d8a8 fragment::Flash::Create
bool fragment__Flash::Create(struct SCreateFlash &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DynamicLightSettings light_settings;
	// unsigned int nContainerID;
	// unsigned int nId;
	// uint128_t t2;
	// uint128_t t1;
	this->m_instance_to_world = create_parameters.m_instance_to_world;
	PI_HANDLE handle = ((CGadgetHandler *)(_7hamster_g_aSingletons[0xab]))->GetGadgetModelHandle((uint)create_parameters.m_nFlash + 0x18);
	this->m_model_handle.handle_m = (uint32)((uint32)(handle.handle_m & 0xffffu) >> 10) << 0x10 | (uint32)(handle.handle_m & 0x3ffu);
	this->m_fAlphaLast = 1.0f;
	this->m_bFirstPerson = create_parameters.m_bFirstPerson;
	this->m_fAlpha = 1.0f;
	DynamicLightSettings light_settings;
	AP_COPY4(light_settings.m_position.m_Vector, this->m_instance_to_world.m_Matrix.col[3]);
	AP_SET4(light_settings.m_colour.m_Vector, 1.0f, 1.0f, 1.0f, 1.0f);
	light_settings.m_power = 2.0f;
	light_settings.m_radius = 12.0f;
	light_settings.m_decay_time = 0.2f;
	((LightingEnvironment *)(_7hamster_g_aSingletons[0x5c]))->CreateLight(light_settings);
	return true;
}

// 0x27d998 fragment::Flash::Draw
void fragment__Flash::Draw(struct SDrawHelper &draw_helper, float fStepFraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStaticInstance instance;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal xShift;
	// MAreal fudgeFactor;
	// MAreal xRatio;
	// MAreal yRatio;
	// struct MAv4 ray;
	// MAreal dummy;
	// MAreal s;
	auto *draw_helper__p = &draw_helper;
  ulong uVar1;
  MAv4ref normal;
  MAv4ref from;
  MAv4ref to;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  SStaticInstance instance;
  MAm4 MStack_80;
  MAv4 ray;
  
  instance.hModel.handle_m = 0xcccccccc;
  AP_F4(instance.colour.m_Vector)[0] = 1.0f;
  AP_F4(instance.colour.m_Vector)[1] = 1.0f;
  AP_F4(instance.colour.m_Vector)[2] = 1.0f;
  AP_F4(instance.colour.m_Vector)[3] = 0.0f;
  instance.roomMask = 1;
  instance.whichSubstance = 0;
  instance.distanceFromCamera = 0.0f;
  if (this->m_bFirstPerson == false) {
    AP_F4(MStack_80.m_Matrix.col[0])[0] = AP_F4((this->m_instance_to_world).m_Matrix.col[0])[0];
    AP_F4(MStack_80.m_Matrix.col[0])[1] = AP_F4((this->m_instance_to_world).m_Matrix.col[0])[1];
    AP_F4(MStack_80.m_Matrix.col[0])[2] = AP_F4((this->m_instance_to_world).m_Matrix.col[0])[2];
    AP_F4(MStack_80.m_Matrix.col[0])[3] = AP_F4((this->m_instance_to_world).m_Matrix.col[0])[3];
    AP_F4(MStack_80.m_Matrix.col[1])[0] = AP_F4((this->m_instance_to_world).m_Matrix.col[1])[0];
    AP_F4(MStack_80.m_Matrix.col[1])[1] = AP_F4((this->m_instance_to_world).m_Matrix.col[1])[1];
    AP_F4(MStack_80.m_Matrix.col[1])[2] = AP_F4((this->m_instance_to_world).m_Matrix.col[1])[2];
    AP_F4(MStack_80.m_Matrix.col[1])[3] = AP_F4((this->m_instance_to_world).m_Matrix.col[1])[3];
    AP_F4(MStack_80.m_Matrix.col[2])[0] = AP_F4((this->m_instance_to_world).m_Matrix.col[2])[0];
    AP_F4(MStack_80.m_Matrix.col[2])[1] = AP_F4((this->m_instance_to_world).m_Matrix.col[2])[1];
    AP_F4(MStack_80.m_Matrix.col[2])[2] = AP_F4((this->m_instance_to_world).m_Matrix.col[2])[2];
    AP_F4(MStack_80.m_Matrix.col[2])[3] = AP_F4((this->m_instance_to_world).m_Matrix.col[2])[3];
    AP_F4(MStack_80.m_Matrix.col[3])[0] = AP_F4((this->m_instance_to_world).m_Matrix.col[3])[0];
    AP_F4(MStack_80.m_Matrix.col[3])[1] = AP_F4((this->m_instance_to_world).m_Matrix.col[3])[1];
    AP_F4(MStack_80.m_Matrix.col[3])[2] = AP_F4((this->m_instance_to_world).m_Matrix.col[3])[2];
    AP_F4(MStack_80.m_Matrix.col[3])[3] = AP_F4((this->m_instance_to_world).m_Matrix.col[3])[3];
  }
  else {
    uVar1 = SUB168(ZEXT416(0x3f800000),0) << 0x20;
    AP_F4(normal.m_Vector)[2] = 0.0f;
    AP_F4(normal.m_Vector)[3] = 0.0f;
    AP_F4(normal.m_Vector)[0] = BITCAST(float,(int)uVar1);
    AP_F4(normal.m_Vector)[1] = BITCAST(float,(int)(uVar1 >> 0x20));
    fVar6 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[2])[0];
    fVar7 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[2])[1];
    fVar8 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[2])[2];
    fVar9 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[2])[3];
    fVar2 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[3])[0];
    fVar3 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[3])[1];
    fVar4 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[3])[2];
    fVar5 = AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[3])[3];
    AP_F4(ray.m_Vector)[0] = (draw_helper__p->m_tan_FOV - 0.22f) * 0.71428573f;
    AP_F4(ray.m_Vector)[1] = -(draw_helper__p->m_tan_FOV / draw_helper__p->m_aspect) * 0.71428573f;
    AP_F4(ray.m_Vector)[2] = -0.71428573f;
    AP_F4(ray.m_Vector)[3] = 1.0f;
    AP_F4(to.m_Vector)[1] = fVar3 - fVar7 * 3.0f;
    AP_F4(to.m_Vector)[0] = fVar2 - fVar6 * 3.0f;
    AP_F4(to.m_Vector)[2] = fVar4 - fVar8 * 3.0f;
    AP_F4(to.m_Vector)[3] = fVar5 - fVar9 * 3.0f;
    AP_F4(from.m_Vector)[1] =
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[0])[1] * AP_F4(ray.m_Vector)[0] +
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[1])[1] * AP_F4(ray.m_Vector)[1] + fVar7 * -0.71428573f
         + fVar3 * 1.0f;
    AP_F4(from.m_Vector)[0] =
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[0])[0] * AP_F4(ray.m_Vector)[0] +
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[1])[0] * AP_F4(ray.m_Vector)[1] + fVar6 * -0.71428573f
         + fVar2 * 1.0f;
    AP_F4(from.m_Vector)[2] =
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[0])[2] * AP_F4(ray.m_Vector)[0] +
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[1])[2] * AP_F4(ray.m_Vector)[1] + fVar8 * -0.71428573f
         + fVar4 * 1.0f;
    AP_F4(from.m_Vector)[3] =
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[0])[3] * AP_F4(ray.m_Vector)[0] +
         AP_F4((draw_helper__p->m_camera_to_world).m_Matrix.col[1])[3] * AP_F4(ray.m_Vector)[1] + fVar9 * -0.71428573f
         + fVar5 * 1.0f;
    MStack_80 = CreateLookAtMatrix(from, to, normal);
  }
  instance.hModel.handle_m = (this->m_model_handle).handle_m;
  instance.eLOD = (ELodType)(LT_ALPHA|LT_3|LT_2|LT_1|LT_HIGH);
  instance.roomMask = 0xffffffff;
  instance.fAlpha = this->m_fAlpha * fStepFraction + this->m_fAlphaLast * (1.0f - fStepFraction);
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[0] = AP_F4(MStack_80.m_Matrix.col[0])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[1] = AP_F4(MStack_80.m_Matrix.col[0])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[2] = AP_F4(MStack_80.m_Matrix.col[0])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[3] = AP_F4(MStack_80.m_Matrix.col[0])[3];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[0] = AP_F4(MStack_80.m_Matrix.col[1])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[1] = AP_F4(MStack_80.m_Matrix.col[1])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[2] = AP_F4(MStack_80.m_Matrix.col[1])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[3] = AP_F4(MStack_80.m_Matrix.col[1])[3];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[0] = AP_F4(MStack_80.m_Matrix.col[2])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[1] = AP_F4(MStack_80.m_Matrix.col[2])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[2] = AP_F4(MStack_80.m_Matrix.col[2])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[3] = AP_F4(MStack_80.m_Matrix.col[2])[3];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[0] = AP_F4(MStack_80.m_Matrix.col[3])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[1] = AP_F4(MStack_80.m_Matrix.col[3])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[2] = AP_F4(MStack_80.m_Matrix.col[3])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[3] = AP_F4(MStack_80.m_Matrix.col[3])[3];
  ((CPS2Viewport *)((draw_helper__p->m_viewport).m_pPointer))->CPS2Viewport::AddStaticInstance(&instance);
  return;
}

// 0x27db88 fragment::Flash::Delete
void fragment__Flash::Delete() {
                    /* end of inlined section */
  return;
}

// 0x27db90 fragment::Flash::Step
StepResult fragment__Flash::Step() {
  float fAlpha;
  
  fAlpha = this->m_fAlpha;
  if (fAlpha == 0.0f) {
    return Inactive;
  }
  this->m_fAlphaLast = fAlpha;
  this->m_fAlpha = fAlpha - 0.5f;
  return Active;
}

