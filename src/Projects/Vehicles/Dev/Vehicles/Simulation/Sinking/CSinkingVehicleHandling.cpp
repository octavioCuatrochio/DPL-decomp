// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Sinking/CSinkingVehicleHandling.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Sinking/CSinkingVehicleHandling.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>

// 0x2e03d0 CSinkingVehicleHandling::Step
float CSinkingVehicleHandling::Step(struct MAv3 &impulse, struct MAv3 &twist, bool doPoolWaterTest, int &wheelsInWaterCount) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *params;
	// struct MAv4 wheelPos[4];
	// int wheelCount;
	// struct MAv4 linearVel;
	// struct MAv4 angularVel;
	// float massScale;
	// float ooMassScale;
	// float maxDepth;
	// uint128_t t1;
	// uint128_t t2;
	// uint32 i;
	// eWheelIndex i;
	// int i;
	// struct MAm4 where;
	// struct MAv4 wheelWorldPos;
	// struct MAv3 waterPos;
	// float depth;
	// float springK;
	// float vertVel;
	// float springD;
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 result;
	// Hand-written from the asm (0x2e03d0).
	IVehicleSpecification *spec = this->m_piSpecification.m_pPointer;
	const cVehicleProperties &params = spec->m_HandlingMagicVals;
	const float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	float wheelPos[4][4];
	for (int k = 0; k < 4; k++) { wheelPos[k][0] = 0.0f; wheelPos[k][1] = 0.0f; wheelPos[k][2] = 0.0f; wheelPos[k][3] = 1.0f; }
	wheelsInWaterCount = 0;
	int validCount = 0;
	{
		IVehicleSpecification *s = this->m_piSpecification.m_pPointer;
		for (uint32 i = 0; i < 8; i++)
			if (s->m_bWheelIsValid[i] != 0) validCount++;
	}
	int wheelCount;
	{
		IVehicleSpecification *s = this->m_piSpecification.m_pPointer;
		float a[4], b[4];
		if (validCount == 2) {
			wheelCount = 2;
			for (int w = 0; w < 2; w++) {
				IVehicleSpecification *sp = w == 0 ? s : this->m_piSpecification.m_pPointer;
				memcpy(a, &sp->m_WheelPositions[2 + w], 16);
				memcpy(b, &sp->m_RideHeight[2 + w], 16);
				for (int k = 0; k < 4; k++) wheelPos[w][k] = a[k] + b[k];
			}
		} else {
			wheelCount = 4;
			for (int w = 0; w < 4; w++) {
				IVehicleSpecification *sp = w == 0 ? s : this->m_piSpecification.m_pPointer;
				memcpy(a, &sp->m_WheelPositions[w], 16);
				memcpy(b, &sp->m_RideHeight[w], 16);
				for (int k = 0; k < 4; k++) wheelPos[w][k] = a[k] + b[k];
			}
		}
	}
	float linearVel[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	float angularVel[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	{
		alignas(16) struct MAv3 lv, av;
		memset(&lv, 0, sizeof(lv));
		memset(&av, 0, sizeof(av));
		phObjectGetVelocity(this->m_body, &lv);
		memcpy(linearVel, &lv, 16);
		linearVel[3] = 0.0f;
		phObjectGetAngularVelocity(this->m_body, &av);
		memcpy(angularVel, &av, 16);
		angularVel[3] = 0.0f;
	}
	float tweak0, tweak1, tweak2;
	memcpy(&tweak0, &params.m_TweakVals[0].data, 4);
	float massScale = tweak0 * 0.0007936508f;
	float ooMassScale = 1.0f / massScale;
	if (1.0f < ooMassScale) ooMassScale = 1.0f;
	float maxDepth = angularVel[3];
	this->m_maxdepth = maxDepth;
	for (int i = 0; i < wheelCount; i++) {
		this->m_depth[i] = 0.0f;
		float *m = phObjectTransform((PHbaseObj *)this->m_body);
		float where[4][4];
		memcpy(where, m, 64);
		const float *wp = wheelPos[i];
		float world[4];
		for (int k = 0; k < 4; k++)
			world[k] = where[0][k] * wp[0] + where[1][k] * wp[1] + where[2][k] * wp[2] + where[3][k] * wp[3];
		alignas(16) struct MAv3 waterPos;
		{
			float t[4] = {0.0f + world[0], 0.0f + world[1], 0.0f + world[2], 0.0f};
			memcpy(&waterPos, t, 16);
		}
		bool inWater = IsInWater(waterPos, doPoolWaterTest, this->m_body);
		float depth = 0.0f;
		bool tilt;
		if (inWater) {
			float wpos[4];
			memcpy(wpos, &waterPos, 16);
			depth = wpos[1] - world[1];
			this->m_depth[i] = depth;
			if (maxDepth < depth) {
				this->m_maxdepth = depth;
				maxDepth = depth;
			}
			if (0.3f < depth) depth = 0.3f;
			if (0.0f < depth) {
				wheelsInWaterCount = wheelsInWaterCount + 1;
				float r[4];
				for (int k = 0; k < 4; k++) r[k] = world[k] - where[3][k];
				memcpy(&tweak1, &params.m_TweakVals[1].data, 4);
				float springK = ((depth * tweak1) * this->m_springDecay[i]) * ooMassScale;
				// velocity of the wheel point = angularVel x wheelPos + linearVel
				float vel[4];
				vel[0] = angularVel[1] * wp[2] - wp[1] * angularVel[2];
				vel[1] = angularVel[2] * wp[0] - wp[2] * angularVel[0];
				vel[2] = angularVel[0] * wp[1] - wp[0] * angularVel[1];
				vel[3] = 0.0f;
				for (int k = 0; k < 4; k++) vel[k] = vel[k] + linearVel[k];
				float force[4];
				for (int k = 0; k < 4; k++) force[k] = up[k] * springK;
				float torque[4];
				torque[0] = r[1] * force[2] - force[1] * r[2];
				torque[1] = r[2] * force[0] - force[2] * r[0];
				torque[2] = r[0] * force[1] - force[0] * r[1];
				torque[3] = 0.0f;
				float vertVel = ((vel[0] * up[0] + vel[1] * up[1]) + vel[2] * up[2]) + vel[3] * up[3];
				float horiz[4];
				for (int k = 0; k < 4; k++) horiz[k] = vel[k] - up[k] * vertVel;
				float springD;
				if (0.06f < vertVel) springD = -0.06f;
				else if (vertVel < -0.06f) springD = 0.06f;
				else springD = -vertVel;
				memcpy(&tweak2, &params.m_TweakVals[2].data, 4);
				springD = springD * tweak2;
				float friction[4], damping[4];
				for (int k = 0; k < 3; k++) {
					friction[k] = ((0.0f - horiz[k]) * 20.0f) * massScale;
					damping[k] = up[k] * springD;
				}
				friction[3] = 0.0f;
				damping[3] = 0.0f;
				force[3] = 0.0f;
				float imp[4];
				memcpy(imp, &impulse, 16);
				for (int k = 0; k < 4; k++) imp[k] = imp[k] + force[k];
				for (int k = 0; k < 4; k++) imp[k] = imp[k] + damping[k];
				for (int k = 0; k < 4; k++) imp[k] = imp[k] + friction[k];
				memcpy(&impulse, imp, 16);
				float tw[4];
				memcpy(tw, &twist, 16);
				float angDamp[4];
				for (int k = 0; k < 3; k++) angDamp[k] = (angularVel[k] * -100.0f) * massScale;
				angDamp[3] = 0.0f;
				for (int k = 0; k < 4; k++) tw[k] = tw[k] + torque[k];
				for (int k = 0; k < 4; k++) tw[k] = tw[k] + angDamp[k];
				memcpy(&twist, tw, 16);
				this->m_springDecay[i] = this->m_springDecay[i] * 0.985f;
				continue;
			}
			tilt = 0.0f < where[1][1];
		} else {
			tilt = 0.0f < where[1][1];
		}
		if (tilt) {
			float d = this->m_springDecay[i] * 1.05f;
			this->m_springDecay[i] = d;
			if (0.5f < d) this->m_springDecay[i] = 0.5f;
		}
	}
	return maxDepth;
}

// 0x2e0988 IsInWater
bool IsInWater(struct MAv3 &waterPos, bool doPoolWaterTest, PHobject *ignore) {
	// locals in the PS2 build (incl. inlined callees):
	// float seaHeight;
	// float depth;
	// struct MAv2 wp;
	// float fWaterHeight;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// struct MAv3 point;
	// struct PHLineCollisionParameters stuff;
	// struct PHLineCollisionResult result;
	// uint128_t t1;
	// uint128_t t2;
	// float posy;
	// Hand-written from the asm (0x2e0988).
	float seaHeight = ((CWaterManager *)_7hamster_g_aSingletons[ESingletonType_WaterManager])->GetSeaLevel();
	float depth = seaHeight - AP_F4(waterPos.m_Vector)[1];
	if (0.0f < depth && depth < 3.0f) {
		MAv2 wp;
		wp.m_Vector.v[0] = AP_F4(waterPos.m_Vector)[0];
		wp.m_Vector.v[1] = AP_F4(waterPos.m_Vector)[2];
		float fWaterHeight = seaHeight;
		if (((CWaterManager *)_7hamster_g_aSingletons[ESingletonType_WaterManager])->IsWaterPresent(wp, fWaterHeight)) {
			AP_F4(waterPos.m_Vector)[1] = fWaterHeight;
			return true;
		}
	}
	if (!doPoolWaterTest) return false;
	struct MAv3 point;
	memcpy(&point, &waterPos, sizeof(point));
	AP_F4(point.m_Vector)[1] = AP_F4(point.m_Vector)[1] + 1.0f;
	struct PHLineCollisionParameters stuff;
	memset(&stuff, 0, sizeof(stuff));
	stuff.exclude = ignore;
	memcpy(&stuff.point, &point, sizeof(point));
	AP_F4(stuff.direction.m_Vector)[0] = 0.0f;
	AP_F4(stuff.direction.m_Vector)[1] = -1.0f;
	AP_F4(stuff.direction.m_Vector)[2] = 0.0f;
	AP_F4(stuff.direction.m_Vector)[3] = 0.0f;
	stuff.length = 2.0f;
	stuff.lineCheck = 0x1ff;
	struct PHLineCollisionResult result;
	memset(&result, 0, sizeof(result));
	phLineCollision(g_physics_engine, &stuff, &result, 1, 0.0f, nullptr, nullptr, 4);
	if (result.water_intercept == -1.0f) return false;
	float posy = AP_F4(point.m_Vector)[1] - result.water_intercept;
	if (AP_F4(waterPos.m_Vector)[1] < posy) {
		AP_F4(waterPos.m_Vector)[1] = posy;
		return true;
	}
	return false;
}

// 0x2e0b28 CSinkingVehicleHandling::CSinkingVehicleHandling
CSinkingVehicleHandling::CSinkingVehicleHandling() {
  this->m_initialised = false;
}

// 0x2e0b38 CSinkingVehicleHandling::~CSinkingVehicleHandling
CSinkingVehicleHandling::~CSinkingVehicleHandling() {
  return;
}

// 0x2e0b60 CSinkingVehicleHandling::Initialise
void CSinkingVehicleHandling::Initialise(PHobject *body, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  float *pfVar1;
  int i;
  
  (this->m_piSpecification).m_pPointer = piSpecification.m_pPointer;
  this->m_initialised = true;
  i = 3;
  this->m_body = body;
  pfVar1 = this->m_depth;
  this->m_maxdepth = 0.0f;
  do {
    pfVar1[-4] = 0.5f;
    i = i + -1;
    *pfVar1 = 0.0f;
    pfVar1 = pfVar1 + 1;
  } while (-1 < i);
  return;
}

// 0x2e0ba8 CSinkingVehicleHandling::MaxDepth
float CSinkingVehicleHandling::MaxDepth() {
  return this->m_maxdepth;
}

// 0x2e0bb0 CSinkingVehicleHandling::Depth
float CSinkingVehicleHandling::Depth(eWheelIndex wi) {
	// locals in the PS2 build (incl. inlined callees):
	// uint index;
	// eWheelIndex i;
	// uint i;
  int iVar1;
  int iVar2;
  int *piVar3;
  
  piVar3 = ((this->m_piSpecification).m_pPointer)->m_bWheelIsValid;
  if (piVar3[wi] == 0) {
    return 0.0f;
  }
  iVar2 = 0;
  if (0 < (int)wi) {
    do {
      iVar1 = *piVar3;
      piVar3 = piVar3 + 1;
      wi = (eWheelIndex)(wi - eWheelBR);
      if (iVar1 != 0) {
        iVar2 = iVar2 + 1;
      }
    } while (wi != eWheelFR);
  }
  return this->m_depth[iVar2];
}

