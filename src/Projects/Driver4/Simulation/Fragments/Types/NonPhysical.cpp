// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Fragments/Types/NonPhysical.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/NonPhysical.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// 0x27e1c0 fragment::NonPhysical::Create
bool fragment__NonPhysical::Create(struct SCreateNonPhysical &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	m_instance_to_world = create_parameters.m_instance_to_world;
	for (int i = 0; i < 3; i++) {
		m_linear_velocity[i] = AP_F4(create_parameters.m_linear_velocity.m_Vector)[i];
	}
	for (int i = 0; i < 3; i++) {
		m_angular_velocity[i] = AP_F4(create_parameters.m_angular_velocity.m_Vector)[i];
	}
	m_model_handle = create_parameters.m_model_handle;
	m_bounding_radius = SDrawHelper::GetBoundingRadius(m_model_handle);
	m_iTimeToBounce = 0;
	m_region_id = create_parameters.m_region_id;
	ParticleEffectData__CreateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_model_handle, m_instance_to_world, 1, m_effects);
	return true;
}

// 0x27e2e0 fragment::NonPhysical::Draw
void fragment__NonPhysical::Draw(struct SDrawHelper &draw_helper, float step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 rotation;
	// float lengthSq;
	// struct MAm4 extrap_instance_to_world;
	// ELodType lod;
	// MAreal dist;
	// struct MAq quat;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// MAreal halfTheta;
	// int128_t vec1;
	// float result;
	// MAreal y;
	// MAreal z;
	// MAreal dummy;
	// MAreal bounding_radius;
	// ELodType &lod;
	// MAreal &nearest_distance;
	// struct SLitStaticInstance instance;
	if (m_iTimeToBounce == -0x4b0) {
		return;
	}
	const float k = 0.016666668f;
	MAm4 rotation;
	float lengthSq = step_fraction * (m_angular_velocity[0] * m_angular_velocity[0] + m_angular_velocity[1] * m_angular_velocity[1] + m_angular_velocity[2] * m_angular_velocity[2]) * k;
	if (0.001f < lengthSq) {
		float ax = m_angular_velocity[0] * k * step_fraction;
		float ay = m_angular_velocity[1] * k * step_fraction;
		float az = m_angular_velocity[2] * k * step_fraction;
		float halfTheta = sqrtf(lengthSq) * step_fraction * k * 0.5f;
		float q = 1.0f / sqrtf(ax * ax + ay * ay + az * az);
		float s = vu0_sin(halfTheta);
		float c = vu0_cos(halfTheta);
		MAq quat;
		AP_F4(quat.m_Quaternion)[0] = ax * q * s;
		AP_F4(quat.m_Quaternion)[1] = ay * q * s;
		AP_F4(quat.m_Quaternion)[2] = az * q * s;
		AP_F4(quat.m_Quaternion)[3] = c;
		rotation.initFromQandV3(quat, AP_VEC<MAv3>(0));
	} else {
		// identity
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(rotation.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	}
	MAm4 extrap = m_instance_to_world * rotation;
	float f = step_fraction * k;
	MAreal bounding_radius = m_bounding_radius;
	AP_F4(extrap.m_Matrix.col[3])[0] = AP_F4(m_instance_to_world.m_Matrix.col[3])[0] + m_linear_velocity[0] * f;
	AP_F4(extrap.m_Matrix.col[3])[1] = AP_F4(m_instance_to_world.m_Matrix.col[3])[1] + m_linear_velocity[1] * f;
	AP_F4(extrap.m_Matrix.col[3])[2] = AP_F4(m_instance_to_world.m_Matrix.col[3])[2] + m_linear_velocity[2] * f;
	AP_F4(extrap.m_Matrix.col[3])[3] = AP_F4(m_instance_to_world.m_Matrix.col[3])[3] + 0.0f * f;
	MAreal draw_distance = SDrawHelper::GetCutoffDistance(bounding_radius);
	MAv4 cr_position;
	for (int i = 0; i < 4; i++) {
		AP_F4(cr_position.m_Vector)[i] = AP_F4(extrap.m_Matrix.col[3])[i] - AP_F4(draw_helper.m_camera_to_world.m_Matrix.col[3])[i];
	}
	ELodType lod;
	MAreal dist;
	if (!draw_helper.IsInFrustumCamRel(cr_position, bounding_radius, draw_distance, lod, dist)) {
		return;
	}
	SLitStaticInstance instance;
	instance.hModel = m_model_handle;
	for (int c = 0; c < 4; c++) {
		instance.mtxWorldTransform.m_Matrix.col[c] = extrap.m_Matrix.col[c];
	}
	AP_F4(instance.colour.m_Vector)[0] = 1.0f;
	AP_F4(instance.colour.m_Vector)[1] = 1.0f;
	AP_F4(instance.colour.m_Vector)[2] = 1.0f;
	AP_F4(instance.colour.m_Vector)[3] = 0.0f;
	instance.fAlpha = 1.0f;
	instance.eLOD = LT_1;
	instance.roomMask = 0xffffffff;
	instance.whichSubstance = 0;
	instance.distanceFromCamera = 0.0f;
	MAv4 wherePos;
	wherePos.m_Vector = extrap.m_Matrix.col[3];
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Illuminate(wherePos, instance);
	if (m_iTimeToBounce < -600) {
		instance.eLOD = (ELodType)(instance.eLOD | 0x82);
		instance.fAlpha = (float)(-0x4b0 - m_iTimeToBounce) * vu0_from_bits(0xbada740eu);
	}
	draw_helper.m_viewport.m_pPointer->AddStaticInstance(&instance);
}

// 0x27e608 fragment::NonPhysical::Step
StepResult fragment__NonPhysical::Step(bool &fragment_was_bounced) {
	if (m_iTimeToBounce == -0x4b0) {
		return Inactive;
	}
	if (m_iTimeToBounce != 0) {
		m_iTimeToBounce = m_iTimeToBounce - 1;
		if (m_iTimeToBounce == 0) {
			float vx = m_linear_velocity[0], vy = m_linear_velocity[1], vz = m_linear_velocity[2];
			if (vx * vx + vy * vy + vz * vz < 0.25f) {
				m_iTimeToBounce = -1;
			} else {
				float ax = m_angular_velocity[0], ay = m_angular_velocity[1], az = m_angular_velocity[2];
				m_linear_velocity[2] = vz * 0.5f;
				m_linear_velocity[0] = vx * 0.5f;
				m_linear_velocity[1] = -vy * 0.5f;
				m_angular_velocity[0] = ax * -0.5f;
				m_angular_velocity[2] = az * -0.5f;
				m_angular_velocity[1] = ay * -0.5f;
			}
		}
	}
	if (!fragment_was_bounced && m_iTimeToBounce == 0) {
		CalculateBounce();
		fragment_was_bounced = true;
	}
	Update();
	ParticleEffectData__UpdateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects, m_instance_to_world);
	return (StepResult)(m_iTimeToBounce < -0x4af);
}

// 0x27e730 fragment::NonPhysical::CalculateBounce
void fragment__NonPhysical::CalculateBounce() {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHLineCollisionParameters in;
	// struct PHLineCollisionResult out;
	// float ny;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 x;
	// float coeff;
	// struct MAquadratic quad_t;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// struct MAv3 dummy;
	// MAreal result;
	// MAreal b;
	// MAreal c;
	// float time;
  MAint maSolveQuad2;
  float fVar2;
  float fVar3;
  PHLineCollisionParameters in;
  PHLineCollisionResult out;
  MAquadratic quad_t;
  
  AP_SET3(in.point.m_Vector, AP_F4((this->m_instance_to_world).m_Matrix.col[3])[0] + 0.0f, AP_F4((this->m_instance_to_world).m_Matrix.col[3])[1] + 0.0f, AP_F4((this->m_instance_to_world).m_Matrix.col[3])[2] + 0.0f);
  AP_SET4(in.direction.m_Vector, 0.0f, -1.0f, 0.0f, 0.0f);
  in.lineCheck = 0x40;
  AP_F4(in.point.m_Vector)[3] = 0.0f;
  in.length = 100.0f;
  in.exclude = nullptr;
  phLineCollision(g_physics_engine,&in,&out,1,0.0f,(BPStaticOverlaps *)0x0,(BPStaticOverlaps *)0x0,4)
  ;
  if ((out.result != 2) || (AP_F4(out.normal.m_Vector)[1] <= 0.0001f)) {
    fVar3 = this->m_linear_velocity[0];
    fVar2 = this->m_linear_velocity[2];
    this->m_iTimeToBounce = 0x4b0;
    this->m_linear_velocity[1] = 0.0f;
    this->m_linear_velocity[0] = -fVar3;
    this->m_linear_velocity[2] = -fVar2;
  }
  else {
    quad_t.c = out.intercept;
    quad_t.a = -4.9f;
    quad_t.nroots = -1;
    quad_t.b = this->m_linear_velocity[1] +
               (this->m_linear_velocity[0] * AP_F4(out.normal.m_Vector)[0] + AP_F4(out.normal.m_Vector)[1] * 0.0f + this->m_linear_velocity[2] * AP_F4(out.normal.m_Vector)[2]) / AP_F4(out.normal.m_Vector)[1];
    maSolveQuad2 = maSolveQuad(&quad_t);
    if (maSolveQuad2 == 0) {
      if (quad_t.roots[0] < quad_t.roots[1]) {
        quad_t.roots[0] = quad_t.roots[1];
      }
      this->m_iTimeToBounce = (int)(quad_t.roots[0] * 60.0f);
      if ((int)(quad_t.roots[0] * 60.0f) < 2) {
        this->m_iTimeToBounce = -1;
      }
    }
  }
  return;
}

// 0x27e900 fragment::NonPhysical::Update
void fragment__NonPhysical::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAq quat;
	// struct MAm4 rotation;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
	const float k = 0.016666668f;
	float wx = m_angular_velocity[0], wy = m_angular_velocity[1], wz = m_angular_velocity[2];
	float lengthSq = wx * wx + wy * wy + wz * wz;
	if (1e-05f < lengthSq) {
		float ax = wx * k, ay = wy * k, az = wz * k;
		float halfTheta = sqrtf(lengthSq) * k * 0.5f;
		float q = 1.0f / sqrtf(ax * ax + ay * ay + az * az);
		float s = vu0_sin(halfTheta);
		float c = vu0_cos(halfTheta);
		MAq quat;
		AP_F4(quat.m_Quaternion)[0] = ax * q * s;
		AP_F4(quat.m_Quaternion)[1] = ay * q * s;
		AP_F4(quat.m_Quaternion)[2] = az * q * s;
		AP_F4(quat.m_Quaternion)[3] = c;
		MAm4 rotation;
		rotation.initFromQandV3(quat, AP_VEC<MAv3>(0));
		MAm4 product = m_instance_to_world * rotation;
		m_instance_to_world = product;
	}
	AP_F4(m_instance_to_world.m_Matrix.col[3])[0] = AP_F4(m_instance_to_world.m_Matrix.col[3])[0] + m_linear_velocity[0] * k;
	AP_F4(m_instance_to_world.m_Matrix.col[3])[1] = AP_F4(m_instance_to_world.m_Matrix.col[3])[1] + m_linear_velocity[1] * k;
	AP_F4(m_instance_to_world.m_Matrix.col[3])[2] = AP_F4(m_instance_to_world.m_Matrix.col[3])[2] + m_linear_velocity[2] * k;
	AP_F4(m_instance_to_world.m_Matrix.col[3])[3] = 1.0f;
	m_linear_velocity[1] = m_linear_velocity[1] - 0.1633333f;
	if (AP_F4(m_instance_to_world.m_Matrix.col[3])[1] < -500.0f) {
		m_iTimeToBounce = -0x4b0;
	}
}

// 0x27eae8 fragment::NonPhysical::Delete
void fragment__NonPhysical::Delete() {
	ParticleEffectData__DeletedParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects);
	m_iTimeToBounce = -0x4b0;
}

// 0x27eb18 fragment::NonPhysical::CalculateStepFraction
float fragment__NonPhysical::CalculateStepFraction(uint32_t step_count, float step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// float steps;
  return (step_fraction + (float)(step_count & 1)) * 0.5f;
}

