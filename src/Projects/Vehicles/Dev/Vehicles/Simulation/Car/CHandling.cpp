// STATUS: PORTED untested: 0x2db528(PS2 crashes: norms array out of bounds) 0x2dabf0(PS2 crashes) tester gaps: 0x2da9d0/0x3d1e90 (&_25nVehicleHardcodedDefaults_TomsSpecialHandling mapped to 0x486d24, PS2 0x486d28); 0x2d65b0 FPU rounding noise ~1.3e-5 in acceleration; 0x2d6408 raw void* creation blob bytes differ (5/300); 0x2d9c50 PS2 denormal flush (2/300); 0x2d96d0 FAIL 150/300 (code matches asm, phObjectGetVelocity/AngularVelocity outputs differ); whole-file run: port process dies after 0x2dadb8 (each function passes alone) | untested asm-reviewed line by line 2026-12-12
// note (retest 2026-12-11, ticked per policy): SaveCreationData padding/pointer bytes; Teleport 1 garbage trial; UpdatePhysicsValues massTensor.w register leftover fixed 2026-12-14 (now PASS)
// note (retest 2026-12-14, classified): GetWheelDrawOffsets 0x2daf30 1/200 = pPwheel[2]->suscompress read through a random sPWheel pointer into the raw HAwheel block (tester HAwheel marshalling gap)
// bucket: broken   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Car/CHandling.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Car/CHandling.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// PS2 min.s / max.s
static inline float ps2_minf(float a, float b) { return (a < b) ? a : b; }
static inline float ps2_maxf(float a, float b) { return (a > b) ? a : b; }
// PS2 vehicle-priority test: (unsigned)mypri < 3 && mypri != 0
static inline bool IsAIPriority(eVehiclePriority pri) { return (unsigned int)pri < 3u && (unsigned int)pri != 0u; }
static inline float TweakF(cVehicleProperties *p, int i) { return BITCAST(float, p->m_TweakVals[i].data); }
static inline MAv4 ColV4(const MAm4 &m, int c) { MAv4 v; memcpy(&v, &m.m_Matrix.col[c], sizeof(v)); return v; }

// 0x2d61e0 CCarHandling::~CCarHandling
CCarHandling::~CCarHandling() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// int __in_chrg;
  PHobject *pPVar1;
  void *this_00;
  sWheelPair **ppsVar2;
  sWheelPair **ptr;
  uint uVar3;
  
  pPVar1 = (this->m_handlingData).body;

  ptr = this->m_WheelPairs;

  uVar3 = 0;

  phObjectKill((PHbaseObj *)pPVar1);
  this_00 = _7hamster_g_aSingletons[0xc4];
  ppsVar2 = ptr;
  do {
    if (*ppsVar2 != (sWheelPair *)0x0) {
      ((CIVehicleManager *)(this_00))->CIVehicleManager::ReleaseWheelPair(*(ptr));
      *ppsVar2 = (sWheelPair *)0x0;
    }
    uVar3 = uVar3 + 1;
    ppsVar2 = ppsVar2 + 1;
    ptr = ptr + 1;
  } while (uVar3 < 4);

  return;
}

// 0x2d62f8 CCarHandling::Initialise
bool CCarHandling::Initialise(struct MAv4 v4Position, struct MAq qOrientation, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCarCreationData cardummy;
	// struct sPhysicsObjectPositionCreationState carcreate;
	// struct sPhysicsObjectVelocityCreationState veldummy;
	sCarCreationData cardummy;
	sPhysicsObjectPositionCreationState carcreate;
	sPhysicsObjectVelocityCreationState veldummy;
	memset(&cardummy, 0, sizeof(cardummy));
	memset(&carcreate, 0, sizeof(carcreate));
	memset(&veldummy, 0, sizeof(veldummy));
	cardummy.version = 1;
	cardummy.size = 0x24;
	cardummy.hasvelocity = 0;
	cardummy.pad16 = 0;
	for (int i = 0; i < 8; i++) cardummy.wheels[i].suspension = 0.0f;
	carcreate.version = 1;
	carcreate.size = 0x24;
	carcreate.position[0] = AP_F4(v4Position.m_Vector)[0];
	carcreate.position[1] = AP_F4(v4Position.m_Vector)[1];
	carcreate.position[2] = AP_F4(v4Position.m_Vector)[2];
	carcreate.position[3] = 1.0f;
	for (int i = 0; i < 4; i++) carcreate.orientation[i] = AP_F4(qOrientation.m_Quaternion)[i];
	veldummy.version = 1;
	veldummy.size = 0x24;
	for (int i = 0; i < 4; i++) {
		veldummy.velocity[i] = 0.0f;
		veldummy.angvel[i] = 0.0f;
	}
	return this->CoreInitialise(cardummy, carcreate, veldummy, piSpecification);
}

// 0x2d6408 CCarHandling::Initialise
bool CCarHandling::Initialise(void *pData, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sPhysicsObjectPositionCreationState *pPPData;
	// struct sPhysicsObjectVelocityCreationState *pVPData;
	// struct sCarCreationData nCData;
	// struct sPhysicsObjectPositionCreationState nPPData;
	// struct sPhysicsObjectVelocityCreationState nVPData;
	const sVehicleDataHeader *hdr = (const sVehicleDataHeader *)pData;
	const uint8_t *pCData = (hdr->handlingoffset == 0xffff) ? nullptr : (const uint8_t *)pData + hdr->handlingoffset;
	const uint8_t *pPPData = pCData + pCData[1];
	const uint8_t *pVPData = pPPData + pPPData[1];
	sCarCreationData nCData;
	sPhysicsObjectPositionCreationState nPPData;
	sPhysicsObjectVelocityCreationState nVPData;
	memset(&nCData, 0, sizeof(nCData));
	memset(&nPPData, 0, sizeof(nPPData));
	memset(&nVPData, 0, sizeof(nVPData));
	nCData.version = 1;
	nCData.size = 0x24;
	nCData.hasvelocity = 0;
	nCData.pad16 = 0;
	for (int i = 0; i < 8; i++) nCData.wheels[i].suspension = 0.0f;
	nVPData.version = 1;
	nVPData.size = 0x24;
	nPPData.version = 1;
	nPPData.size = 0x24;
	nPPData.position[0] = 0.0f;
	nPPData.position[1] = 0.0f;
	nPPData.position[2] = 0.0f;
	nPPData.position[3] = 1.0f;
	nPPData.orientation[0] = 0.0f;
	nPPData.orientation[1] = 0.0f;
	nPPData.orientation[2] = 0.0f;
	nPPData.orientation[3] = 1.0f;
	for (int i = 0; i < 4; i++) {
		nVPData.velocity[i] = 0.0f;
		nVPData.angvel[i] = 0.0f;
	}
	// serialized blocks: byte 1 of each block is its PS2 size (0x24 max copied)
	memcpy(&nCData, pCData, pCData[1] < 0x25 ? pCData[1] : 0x24);
	memcpy(&nPPData, pPPData, pPPData[1] < 0x25 ? pPPData[1] : 0x24);
	if (nCData.hasvelocity != 0) {
		memcpy(&nVPData, pVPData, pVPData[1] < 0x25 ? pVPData[1] : 0x24);
	}
	return this->CoreInitialise(nCData, nPPData, nVPData, piSpecification);
}

// 0x2d65b0 CCarHandling::SendManipulationPacket
void CCarHandling::SendManipulationPacket(struct SVehicleManipulationPacket &rPacket) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *pParams;
	// float fBurnout;
	// float faltthrust;
	// bool bForceHandbrake;
	// float fThrust;
	// float fPower;
	// float nitroramp;
	// MAreal damage;
	// MAreal fAutoBurnout;
	// float fsteer;
	// struct MAv3 cv;
	// struct MAv3 dummy;
	// MAreal result;
	// float fulltuningF;
	// struct sReturnJoinedVehicleWithoutCrashingCamera msg;
	// MAreal x;
	// MAreal fRWspeed;
	// MAreal y;
	// float SR;
	// float result;
	// int128_t vec1;
	// int exp;
	// float f;
	// MAreal decaybegin;
	// MAreal decayend;
	// MAreal diff;
	// struct cVehicleProperties *pProps;
	// float STF;
	// MAreal avg;
	// uint count;
	CAR_DATA_D3P &hd = this->m_handlingData;
	if (hd.m_sunk) {
		this->m_fBurnout = 0.0f;
		hd.acceleration = 0.0f;
		hd.wheelAngle = 0.0f;
		hd.handbrake = 0;
		return;
	}
	cVehicleProperties *pParams = this->GetHandlingProperties();
	bool reversing = false;
	if (this->GetSpeed() < 0.0f) { // virtual (vtable slot 7)
		if (hd.m_thrustInput2 < 0.0f || this->m_bReversing) {
			reversing = this->FrontWheelsOnGround();
		}
	}
	float burnout = 0.0f;
	if (!reversing) burnout = rPacket.fBurnout;
	float thrust = 0.0f;
	bool forceHandbrake = false;
	if (this->m_piSpecification.m_pPointer->VehicleCannotBurnout()) {
		burnout = 0.0f;
		thrust = rPacket.fBurnout;
	}
	if (rPacket.fThrust != 0.0f || rPacket.fSteerValue != 0.0f || 0.0f < rPacket.fBurnout) {
		this->m_Boredom = 0.0f;
		this->GoToSleep(false);
	}
	else if ((int)this->m_PhysicsState < 2) {
		for (int i = 0; i < 8; i++) {
			HAwheel *w = hd.pwheel[i];
			if (w == nullptr) continue;
			if (!(w->ispresent == 1 && w->isdetached == 1)) continue;
			MAv3 cv;
			memset(&cv, 0, sizeof(cv));
			phObjectGetVelocity(hd.body, &cv);
			const float *c = AP_F4(cv.m_Vector);
			float sq = c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
			if (sq <= 0.0225f) forceHandbrake = true;
			break;
		}
	}
	if (rPacket.fThrust != 0.0f) thrust = rPacket.fThrust;
	if (-1e-05f <= thrust) {
		hd.m_accel_normal = (1e-05f < thrust) ? 1.0f : 0.0f;
	}
	else {
		hd.m_accel_normal = -1.0f;
	}
	if (IsAIPriority(hd.mypri)) {
		hd.brakesLocking = thrust <= -1.0f;
	}
	else {
		hd.brakesLocking = false;
		hd.brakeLock = false;
	}
	float t = rPacket.fThrust;
	hd.m_thrustInput2 = t;
	hd.m_thrustInput = t;
	if (rPacket.bBrakeIsPressed && !(t < 0.0f)) t = -1.0f;
	hd.m_thrustInput2 = t;
	if (0.5f < this->m_BrakeToReverseDelay) thrust = ps2_maxf(thrust, 0.0f);
	if (0.0f < burnout) {
		float inv = 1.0f - burnout;
		float cube = inv * inv;
		cube = cube * inv;
		hd.m_thrustInput = (1.0f - cube) * 0.7f + 0.3f;
	}
	char aggressive = 0;
	if (hd.bcheat && this->m_TrainingWheels != eSuperCar) {
		aggressive = 1;
	}
	else if (thrust < -TweakF(pParams, 0xa6)) {
		if (!hd.brakeLock && (uint8_t)pParams->m_TweakVals[0xef].data != 0) aggressive = 1;
	}
	hd.aggressiveBraking = aggressive;
	if (!hd.nitro && rPacket.bNitro) this->m_NitroRampTime = 1.0f;
	hd.nitro = rPacket.bNitro;
	float power = TweakF(pParams, 0x12);
	if (hd.mypri == eVehicleControlRaceAI) {
		float k = KPPEcoefficients[1][0] * KPPEcoefficients[2][0];
		k = k * KPPEcoefficients[3][0];
		power = power * k;
	}
	IVehicle *veh = this->m_piVehicleInternal.m_pPointer;
	if (veh != nullptr) {
		sReturnJoinedVehicleWithoutCrashingCamera msg;
		memset(&msg, 0, sizeof(msg));
		msg.ret.m_pPointer = nullptr;
		msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
		veh->SendVehicleMessage(msg);
		if (msg.ret.m_pPointer != nullptr) power = power * TweakF(pParams, 0x10e);
	}
	if (thrust < 0.0f) thrust = thrust * (-TweakF(pParams, 0x13) / power);
	{
		float f = 1.0f - fabsf(hd.speed) * 0.018641999f;
		f = ps2_maxf(f, 0.0f);
		f = f * 0.75f;
		float ramp = this->m_NitroRampTime * f + 1.0f;
		if (hd.nitro) thrust = (thrust * 1.15f) * ramp;
	}
	float damage = 0.0f;
	veh = this->m_piVehicleInternal.m_pPointer;
	if (veh != nullptr) damage = veh->QueryVehicleDamageInternal();
	if (!(damage < TweakF(pParams, 0xfe))) {
		float scale;
		if (damage < TweakF(pParams, 0xff)) scale = TweakF(pParams, 0x101);
		else if (damage < TweakF(pParams, 0x100)) scale = TweakF(pParams, 0x102);
		else scale = TweakF(pParams, 0x103);
		thrust = thrust * scale;
	}
	float fAutoBurnout = 0.0f;
	// dpl.h limit: PS2 VehicleCannotBurnout returns the raw tweak byte 0xca (lbu) and this site tests it with xori 1
	// (asm 0x2d6ba4: "!= 1"); the bool return here makes a byte >= 2 mean "cannot burnout" instead of "can".
	if (IsAIPriority(hd.mypri) && fabsf(burnout) < 1e-05f && !this->m_piSpecification.m_pPointer->VehicleCannotBurnout()) {
		bool rev = false;
		if (this->GetSpeed() < 0.0f) { // virtual (vtable slot 7)
			if (hd.m_thrustInput2 < 0.0f || this->m_bReversing) {
				rev = this->FrontWheelsOnGround();
			}
		}
		if (!rev) {
			MAreal fRWspeed = (hd.pwheel[3]->contactspeed + hd.pwheel[1]->contactspeed) * 0.5f;
			float clamped = ps2_maxf(ps2_minf(thrust, 1.0f), -1.0f);
			float spin = ComputeWheelspin(clamped, fRWspeed, hd.speed, fAutoBurnout);
			thrust = thrust * fabsf(spin);
		}
	}
	if (IsAIPriority(hd.mypri) && fabsf(burnout) < 1e-05f) burnout = fAutoBurnout;
	float accel;
	HAwheel *w3 = hd.pwheel[3];
	HAwheel *w1 = hd.pwheel[1];
	if (IsAIPriority(hd.mypri) && w3 != nullptr && w1 != nullptr) {
		float rws = (w3->contactspeed + w1->contactspeed) * 0.5f;
		if (1e-05f < fabsf(rws)) {
			float x = rws - burnout * (rws - TweakF(pParams, 0xb));
			x = x / rws;
			x = x - 1.0f;
			x = x / TweakF(pParams, 0x108);
			x = ps2_minf(x, 1.0f);
			x = ps2_maxf(x, 0.0f);
			x = 1.0f - x;
			x = x * x;
			x = 1.0f - x;
			float angle = (1.0f - x) * 3.1415927f;
			float c = vu0_cos(angle);
			float s = c * 0.5f;
			s = s + 0.5f;
			s = ps2_maxf(s, 0.0f);
			float k = (1.0f - TweakF(pParams, 0x107)) * s;
			thrust = thrust * (1.0f - k);
		}
	}
	accel = thrust * power;
	hd.acceleration = accel;
	float steer = rPacket.fSteerValue;
	if (IsAIPriority(hd.mypri)) {
		float fl = floorf(TweakF(pParams, 0x112));
		int n = (int)fl;
		float a = fabsf(rPacket.fSteerValue);
		a = ps2_minf(a, 1.0f);
		a = ps2_maxf(a, 0.0f);
		for (; n > 1; n--) steer = steer * a;
		steer = ps2_minf(steer, 1.0f);
		steer = ps2_maxf(steer, -1.0f);
	}
	hd.wheelAngle = (steer * TweakF(pParams, 0xbe)) * 11.377778f;
	hd.handbrake = (forceHandbrake || rPacket.bHandbrake) ? 1 : 0;
	if (1e-05f < burnout) {
		float maxSpeed = TweakF(pParams, 0xf6) * 0.44701928f;
		float minSpeed = TweakF(pParams, 0xf5) * 0.44701928f;
		float sand = GetSandTrapFactor(pmRailtrack);
		float sum = 0.0f;
		unsigned int count = 0;
		for (int i = 0; i < 8; i++) {
			HAwheel *w = hd.pwheel[i];
			if (w != nullptr && w->isforcing != 0 && w->surfaceType == 0x1f) {
				sum = sum + sand;
				count++;
			}
			if (count != 0) {
				// PS2 quirk: averaged and applied on every iteration after the first hit
				sum = sum / (float)count;
				minSpeed = minSpeed * sum;
				maxSpeed = maxSpeed * sum;
			}
		}
		float range = maxSpeed - minSpeed;
		if (fabsf(range) < 1e-05f) {
			burnout = 0.0f;
		}
		else {
			float ws = fabsf(hd.wheelSpeedF);
			if (!(ws < maxSpeed)) burnout = 0.0f;
			else if (minSpeed <= ws) burnout = burnout * (1.0f - (ws - minSpeed) / range);
		}
	}
	this->m_fBurnout = burnout;
	hd.forceautobrake = hd.wheelAngle;
	if (this->m_piSpecification.m_pPointer->VehicleAutobrakesButDoesNotSteer()) hd.wheelAngle = 0.0f;
}

// 0x2d7040 CCarHandling::Step
void CCarHandling::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bNewWheelPositions;
	// struct MAv3 oldLV;
	// MAreal speed;
	// MAreal forwardspeed;
	// MAreal oldforwardspeed;
	// struct MAv3 LV;
	// struct MAv3 AV;
	// float gotosleep;
	// uint32 i;
	// struct cVehicleProperties *pParams;
	// float deptht;
	// uint i;
	// struct MAv3 cv;
	// struct MAv3 dummy;
	// MAreal result;
	// struct IVehicle *p;
	// struct IVehicle *from;
	// struct CAutoPtr_ICharacter_int_ piDriver;
	// struct CAutoPtr_ICharacter_int_ pPassengers[6];
	// uint nPassenger;
	// struct MAv4 pos;
	// struct MAv3 tLV;
	// bool bsplash;
	// MAreal dummy;
	// CVSfxSplash *pSplash;
	// MAreal bumpyride;
	// MAreal y;
	// struct sReturnJoinedVehicleWithoutCrashingCamera msg;
	// struct MAv4 carY;
	// bool bGoingNowhereFast;
	// struct MAv4 cdir;
	// struct MAv4 wsv;
	// float wvdotfd;
	// float wspeedreal;
	// float frwshack;
	// float rearheatlinear;
	// float rearheatcubic;
	// struct MAv3 sposs[8];
	// bool bskidding[8];
	// bool bNotInWater[8];
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// struct HAwheel *pwheel;
	// struct sPWheel *pPwheel;
	// MAreal smokealpha;
	// bool bSmoking;
	// eWheelIndex i;
	// float alpha;
	// float fParticlesStartColorA;
	// float fPositionX;
	// float fPositionY;
	// float fPositionZ;
	// bool bDust;
	// bool bMud;
	// bool bGrass;
	// struct MAm4 m4Transform;
	// bool bSkidding;
	// float fskidalpha;
	// MAreal alpha;
	// int material;
	// int i;
	// bool bExhaust;
	// float exhaustalpha;
	// uint index;
	// struct IVehicleDamagePart *pDPexh;
	// struct MAv4 dir;
	// struct MAv4 &v0;
	// struct STerrainInformation *pResult;
	// float f1;
	// float f;
	// struct MAv3 vel;
	// float vy;
	CAR_DATA_D3P &hd = this->m_handlingData;
	if (this->m_piVehicleInternal.m_pPointer == nullptr) return;
	auto copyPrev = [&]() {
		this->m_handlingPrev.wheelangle = hd.wheelAngle;
		this->m_handlingPrev.wheelspeedR = hd.wheelSpeedR;
		this->m_handlingPrev.wheelspeedF = hd.wheelSpeedF;
		for (int i = 0; i < 8; i++) {
			sPWheel *pw = this->m_handlingPrev.pPwheel[i];
			if (pw == nullptr) continue;
			HAwheel *w = hd.pwheel[i];
			if (w == nullptr) continue;
			pw->suscompress = w->susCompression;
			pw->m_contactFrame = w->m_contactFrame;
			pw->m_pointVelocity = w->m_pointVelocity;
			pw->skiddingAmount = w->skiddingAmount;
			pw->skiddingVelocity = w->skiddingVelocity;
		}
	};
	
	this->m_m4PreviousMatrix = CCarHandling::GetUninterpolatedMatrix();
	const float *pc0 = (const float *)&this->m_m4PreviousMatrix.m_Matrix.col[0];
	const float *pc1 = (const float *)&this->m_m4PreviousMatrix.m_Matrix.col[1];
	const float *pc2 = (const float *)&this->m_m4PreviousMatrix.m_Matrix.col[2];
	const float *pc3 = (const float *)&this->m_m4PreviousMatrix.m_Matrix.col[3];
	eVehiclePriority pri = ((IVehicleInteractions *)this->m_piVehicleInternal.m_pPointer)->GetPhysicsPriority();
	hd.mypri = pri;
	MAv3 oldLV;
	memset(&oldLV, 0, sizeof(oldLV));
	phObjectGetVelocity(hd.body, &oldLV);
	bool bNewWheelPositions = false;
	if (CCarHandling::TimeToUpdate()) {
		if (!this->m_bTeleported) {
			copyPrev();
		}
		CCarHandling::ProcessPad();
		if (this->m_piVehicleInternal.m_pPointer->GetCustomCarData() != nullptr) {
			cVehicleProperties *pP = CCarHandling::GetHandlingProperties();
			float ms = TweakF(pP, 0x12);
			ms = ms + ms;
			hd.m_gearBox.SetMaxSpeed(ms / TweakF(pP, 0xd));
		}
		// jump table at 0x44bc50 on (pri - 1)
		int flag;
		switch ((int)pri) {
		case 1: flag = 0x8001; break;
		case 3: case 4: case 6: case 7: case 8: flag = 1; break;
		case 5: flag = 0x20; break;
		default: flag = 0x100; break;
		}
		hd.m_iSuspensionCheckFlag = flag;
		if ((int)this->m_PhysicsState < 2) {
			for (unsigned int i = 0; i < 8; i++) {
				if (hd.pwheel[i] == nullptr) continue;
				bool shot = this->m_piVehicleInternal.m_pPointer->IsWheelShot((eWheelIndex)i);
				hd.pwheel[i]->isshot = shot ? 1 : 0;
				bool det = this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)i);
				hd.pwheel[i]->isdetached = det ? 1 : 0;
			}
			if (this->m_piVehicleInternal.m_pPointer->GetDriver().m_pPointer == nullptr) {
				for (int i = 0; i < 8; i++) {
					HAwheel *w = hd.pwheel[i];
					if (w == nullptr) continue;
					if (!(w->ispresent == 1 && w->isdetached == 1)) continue;
					MAv3 cv;
					memset(&cv, 0, sizeof(cv));
					phObjectGetVelocity(hd.body, &cv);
					const float *c = AP_F4(cv.m_Vector);
					float sq = c[0] * c[0] + c[1] * c[1];
					sq = sq + c[2] * c[2];
					if (sq <= 0.0225f) hd.handbrake = 1;
					break;
				}
			}
			float deptht = hd.m_sinking.MaxDepth();
			cVehicleProperties *pParams = CCarHandling::GetHandlingProperties();
			bool supplied = this->m_bThankyougodblessyousir;
			CAutoPtr_const_IVehicle_int_ piVeh;
			piVeh.m_pPointer = this->m_piVehicleInternal.m_pPointer;
			haAddTyreForces(&hd, pParams, this->m_piSpecification, piVeh, this->m_bDPWS, false,
				supplied ? this->m_SusSupplied : nullptr,
				supplied ? this->m_SusNSupplied : nullptr,
				supplied ? this->m_SusSurfSupplied : nullptr);
			for (int i = 0; i < 8; i++) {
				HAwheel *w = hd.pwheel[i];
				if (w == nullptr || !w->hitdynamic) continue;
				this->m_Boredom = 0.0f;
				if (this->m_PhysicsState == eSleep) {
					phObjectWakeUp((PHbaseObj *)hd.body);
					this->m_PhysicsState = ePhysicsState__eNormal;
				}
				break;
			}
			if (hd.m_sunk) {
				ICharacter *driver = this->m_piVehicleInternal.m_pPointer->GetDriver().m_pPointer;
				if (driver != nullptr && !driver->IsDead()) {
					ECharacterType t = driver->GetCharacterType();
					if (t != ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->GetPlayerAvatar()) driver->SetHealth(0.0f);
				}
				CAutoPtr_ICharacter_int_ pPassengers[6];
				memset(pPassengers, 0, sizeof(pPassengers));
				unsigned int nPassenger = this->m_piVehicleInternal.m_pPointer->GetPassengers(pPassengers, 6);
				for (unsigned int k = 0; k < nPassenger; k++) {
					ICharacter *p = pPassengers[k].m_pPointer;
					if (p->IsDead()) continue;
					ECharacterType t = p->GetCharacterType();
					if (t != ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->GetPlayerAvatar()) p->SetHealth(0.0f);
				}
			}
			if (0.5f <= hd.m_sinking.MaxDepth() && deptht < 0.5f) {
				float pos[4];
				for (int k = 0; k < 4; k++) pos[k] = pc3[k];
				MAv3 tLV;
				memset(&tLV, 0, sizeof(tLV));
				phObjectGetVelocity(hd.body, &tLV);
				float *t = AP_F4(tLV.m_Vector);
				float lsq = t[0] * t[0] + t[1] * t[1];
				lsq = lsq + t[2] * t[2];
				if (!(lsq < BITCAST(float, 0x2edbe6feu))) {
					float q = 1.0f / sqrtf(lsq); // VU0 vrsqrt
					for (int k = 0; k < 4; k++) t[k] = t[k] * q;
				}
				float dir[4];
				for (int k = 0; k < 3; k++) dir[k] = t[k] * 1.0f;
				dir[3] = 0.0f;
				MAreal radius = ((IMovingObject *)this->m_piVehicleInternal.m_pPointer)->GetBoundingRadius();
				float carZ[4];
				for (int k = 0; k < 3; k++) carZ[k] = 0.0f + pc2[k];
				carZ[3] = 0.0f;
				float d = t[0] * carZ[0] + t[1] * carZ[1];
				d = d + t[2] * carZ[2];
				float s = fabsf(d) * 0.5f + 0.5f;
				s = radius * s;
				for (int k = 0; k < 4; k++) pos[k] = pos[k] + dir[k] * s;
				CVSfxSplash *pSplash = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetSplashFX();
				if (pSplash != nullptr) pSplash->Booom(pos[0], pos[1], pos[2]);
				this->m_bSplashSound = true;
			}
		}
		bNewWheelPositions = true;
		hd.bcollisionclamp = false;
		if (hd.wheelAngle != this->m_handlingPrev.wheelangle) this->drawwheelangle = 0.0f;
		this->m_bThankyougodblessyousir = false;
		if (this->m_bTeleported) {
			copyPrev();
		}
		this->m_bTeleported = false;
	}
	// reversing state
	{
		bool rev = false;
		if (this->GetSpeed() < 0.0f) { // virtual (vtable slot 7)
			if (hd.m_thrustInput2 < 0.0f || this->m_bReversing) rev = CCarHandling::FrontWheelsOnGround();
		}
		if (rev) {
			this->m_bReversing = true;
			this->m_ReversingTime = this->m_ReversingTime + 0.008333334f;
		}
		else {
			this->m_bReversing = false;
			this->m_ReversingTime = 0.0f;
		}
	}
	MAv3 LV;
	MAv3 AV;
	memset(&LV, 0, sizeof(LV));
	memset(&AV, 0, sizeof(AV));
	phObjectGetVelocity(hd.body, &LV);
	phObjectGetAngularVelocity(hd.body, &AV);
	const float *lv = AP_F4(LV.m_Vector);
	const float *olv = AP_F4(oldLV.m_Vector);
	float carZ[4];
	for (int k = 0; k < 3; k++) carZ[k] = 0.0f + pc2[k];
	carZ[3] = 0.0f;
	float speed;
	{
		float sq = lv[0] * lv[0] + lv[1] * lv[1];
		sq = sq + lv[2] * lv[2];
		speed = sqrtf(sq);
	}
	float forwardspeed = lv[0] * carZ[0] + lv[1] * carZ[1];
	forwardspeed = forwardspeed + lv[2] * carZ[2];
	float oldforwardspeed = olv[0] * carZ[0] + olv[1] * carZ[1];
	oldforwardspeed = oldforwardspeed + olv[2] * carZ[2];
	hd.speed = speed;
	if (IsAIPriority(pri)) {
		float d = this->m_BrakeToReverseDelay;
		if (0.0f < d) {
			d = d - 0.008333334f;
			this->m_BrakeToReverseDelay = d;
			if (d <= 0.0f) this->m_BrakeToReverseDelay = 0.0f;
		}
		else if (bNewWheelPositions) {
			if (hd.m_thrustInput2 < 0.0f && forwardspeed < 0.15f && 0.15f < oldforwardspeed) this->m_BrakeToReverseDelay = 0.875f;
			else this->m_BrakeToReverseDelay = 0.0f;
		}
	}
	{
		float n = this->m_NitroRampTime;
		if (0.0f < n) {
			n = n - 0.008333334f;
			this->m_NitroRampTime = n;
			if (n <= 0.0f) this->m_NitroRampTime = 0.0f;
		}
	}
	if (IsAIPriority(hd.mypri)) {
		float bumpy = 0.0f;
		for (int i = 0; i < 8; i++) {
			HAwheel *w = hd.pwheel[i];
			if (w == nullptr || w->isdetached) continue;
			if (w->surfaceType == -1) continue;
			if (0.001f < w->susCompression) bumpy = ps2_maxf(g_PhysicsMaterial[w->surfaceType].bumpiness, bumpy);
		}
		float r = speed * BITCAST(float, 0x3d18b71bu);
		r = ps2_minf(r, 1.0f);
		nVehicleRumbleStubs__BumpySurfaceRumble(bumpy * r);
	}
	hd.brakeLock = false;
	if (IsAIPriority(hd.mypri)) {
		if (0.0f < forwardspeed && hd.brakesLocking) {
			float d = hd.brakeLockDelay - 0.008333334f;
			hd.brakeLockDelay = d;
			if (d <= 0.0f) {
				hd.brakeLockDelay = 0.0f;
				hd.brakeLock = true;
			}
		}
		else {
			hd.brakesLocking = false;
			hd.brakeLockDelay = 0.25f;
		}
	}
	{
		bool lockNow = hd.brakeLock;
		bool ok = false;
		bool rev = false;
		if (this->GetSpeed() < 0.0f) { // virtual (vtable slot 7)
			if (hd.m_thrustInput2 < 0.0f || this->m_bReversing) rev = CCarHandling::FrontWheelsOnGround();
		}
		if (!rev && 0.25f < forwardspeed) ok = true;
		hd.brakeLock = lockNow && ok;
	}
	this->m_Boredom = this->m_Boredom + 0.008333334f;
	{
		bool moving = this->m_Rockabye.IsMoving(ColV4(this->m_m4PreviousMatrix, 3), ColV4(this->m_m4PreviousMatrix, 0));
		bool wake = moving;
		if (!moving && this->m_PhysicsState != eSleep && phObjectMotionType(hd.body) != 0x78) wake = true;
		if (wake) {
			this->m_Boredom = 0.0f;
			if (this->m_PhysicsState == eSleep) {
				phObjectWakeUp((PHbaseObj *)hd.body);
				this->m_PhysicsState = ePhysicsState__eNormal;
			}
		}
	}
	{
		float limit = 2.0f;
		if (this->m_piVehicleInternal.m_pPointer->GetMulti() != nullptr) {
			sReturnJoinedVehicleWithoutCrashingCamera msg;
			memset(&msg, 0, sizeof(msg));
			msg.ret.m_pPointer = nullptr;
			msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
			limit = 3.0f;
			this->m_piVehicleInternal.m_pPointer->SendVehicleMessage(msg);
			if (msg.ret.m_pPointer != nullptr) this->m_Boredom = 0.0f;
		}
		if (limit < this->m_Boredom && this->m_PhysicsState == ePhysicsState__eNormal) {
			// GoToSleep(true) inlined
			IVehicle *veh = this->m_piVehicleInternal.m_pPointer;
			bool ok = true;
			if (veh != nullptr && veh->GetMulti() != nullptr) ok = this->m_piVehicleInternal.m_pPointer->DissolveMulti(false);
			if (ok) {
				phObjectMakeSleeping(hd.body);
				hd.wheelSpeedF = 0.0f;
				this->m_PhysicsState = eSleep;
				hd.wheelSpeedR = 0.0f;
			}
		}
	}
	MAv4 carY = ColV4(this->m_m4PreviousMatrix, 1);
	const float *cy = AP_F4(carY.m_Vector);
	if (cy[1] < BITCAST(float, 0x3e31d14eu)) this->m_HeadOverHeelsTime = this->m_HeadOverHeelsTime + 0.008333334f;
	else this->m_HeadOverHeelsTime = 0.0f;
	{
		bool bGoingNowhereFast = hd.wheelsincontact == 0;
		if (!bGoingNowhereFast && pri != 9) {
			bGoingNowhereFast = true;
			for (int i = 0; i < 8; i++) {
				HAwheel *w = hd.pwheel[i];
				if (w == nullptr) continue;
				if (!(w->ispresent == 1 && w->isdetached == 0 && w->isforcing == 1 && w->driving == 1)) continue;
				if (!(0.001f < w->susCompression)) continue;
				if (BITCAST(float, 0x3e31d14eu) <= cy[1]) {
					bGoingNowhereFast = false;
					break;
				}
			}
		}
		if (bGoingNowhereFast && speed <= 1.0f) {
			this->m_MaybeGoingSomewhereTime = 0.0f;
			this->m_GoingNowhereFastTime = this->m_GoingNowhereFastTime + 0.008333334f;
		}
		else {
			float t = this->m_MaybeGoingSomewhereTime + 0.008333334f;
			this->m_MaybeGoingSomewhereTime = t;
			if (3.0f < t) {
				this->m_GoingNowhereFastTime = 0.0f;
				this->m_MaybeGoingSomewhereTime = 0.0f;
			}
		}
	}
	{
		float a = this->drawwheelangle + 0.016666668f;
		this->drawwheelangle = a;
		if (1.0f <= a) this->drawwheelangle = 1.0f;
	}
	CISFXServer *sfx = (CISFXServer *)_7hamster_g_aSingletons[0x6c];
	CAutoPtr_IObjectGetSFX_int_ objSfx;
	objSfx.m_pPointer = nullptr;
	if (CCarHandling::TimeToUpdateSFX()) {
		if ((int)this->m_PhysicsState >= 2) goto decay;
		{
			// cdir = 0 - carZ (all lanes), w -= 1
			float cdir[4];
			for (int k = 0; k < 4; k++) cdir[k] = 0.0f - pc2[k];
			cdir[3] = cdir[3] - 1.0f;
			IVehicle *veh = this->m_piVehicleInternal.m_pPointer;
			bool release = false;
			if ((unsigned int)((IVehicleInteractions *)veh)->GetRenderingPriority() >= 9u) {
				if ((unsigned int)((IVehicleInteractions *)this->m_piVehicleInternal.m_pPointer)->GetPhysicsPriority() >= 9u) release = true;
			}
			if (release) {
				for (int i = 0; i < 8; i++) {
					CCarHandling__sWheelSFX &e = this->m_WSFX[i];
					if (e.pWheelSmoke == nullptr && e.pWheelDust == nullptr && e.pWheelSkids == nullptr && e.pLeaves == nullptr) continue;
					if (e.pWheelSmoke != nullptr) e.pWheelSmoke->m_Wheel->m_bEmitterIsEmitting = false;
					if (e.pWheelDust != nullptr) {
						e.pWheelDust->m_Dust->m_bEmitterIsEmitting = false;
						e.pWheelDust->m_Mud->m_bEmitterIsEmitting = false;
						e.pWheelDust->m_Grass->m_bEmitterIsEmitting = false;
					}
					if (e.pWheelSkids != nullptr) e.pWheelSkids->StopMarking(true);
					if (e.pLeaves != nullptr) e.pLeaves->m_pDust->m_bEmitterIsEmitting = false;
					if (e.pWheelSmoke != nullptr) sfx->ReleaseWheelSmokeFX(e.pWheelSmoke);
					if (e.pWheelDust != nullptr) sfx->ReleaseDustFX(e.pWheelDust);
					if (e.pWheelSkids != nullptr) sfx->ReleaseSkidmarkFX(e.pWheelSkids);
					if (e.pLeaves != nullptr) sfx->ReleaseLeavesFX(e.pLeaves);
				}
			}
			else {
				HAwheel *p1 = hd.pwheel[1];
				HAwheel *p3 = hd.pwheel[3];
				float wsv[4];
				if (p1 != nullptr && p3 != nullptr) {
					const float *a = AP_F4(p1->m_pointVelocity);
					const float *b = AP_F4(p3->m_pointVelocity);
					for (int k = 0; k < 4; k++) wsv[k] = (a[k] + b[k]) * 0.5f;
				}
				else {
					for (int k = 0; k < 4; k++) wsv[k] = 0.0f;
				}
				wsv[3] = 0.0f;
				float frwshack;
				if (0.1f <= speed) frwshack = fabsf(forwardspeed) / speed;
				else frwshack = 1.0f;
				float lsq = wsv[0] * wsv[0] + wsv[1] * wsv[1];
				lsq = lsq + wsv[2] * wsv[2];
				lsq = lsq + wsv[3] * wsv[3];
				float wspeedreal = 0.0f;
				if (!(lsq < 9.9999994e-11f)) wspeedreal = sqrtf(lsq);
				if (1e-5f < wspeedreal) wspeedreal = wspeedreal * (2.0f - fabsf(frwshack * frwshack));
				else wspeedreal = 1e-5f;
				float rearspeed = 1e-5f;
				if (!hd.brakeLock) {
					bool use = false;
					if (p1 != nullptr && !p1->locked) use = true;
					else if (p3 != nullptr && !p3->locked) use = true;
					if (use) {
						rearspeed = hd.wheelSpeedR;
						if (1e-5f < fabsf(rearspeed)) rearspeed = rearspeed * fabsf(frwshack * frwshack);
						else rearspeed = 1e-5f;
					}
				}
				float rearheatlinear = fabsf(fabsf(wspeedreal) - fabsf(rearspeed));
				rearheatlinear = ps2_maxf(rearheatlinear - 5.0f, 0.0f) * 0.04f;
				rearheatlinear = ps2_maxf(ps2_minf(rearheatlinear, 1.0f), 0.0f);
				float rearheatcubic = 1.0f - rearheatlinear;
				rearheatcubic = 1.0f - rearheatcubic * rearheatcubic * rearheatcubic;
				float sposs[8][4];
				memset(sposs, 0, sizeof(sposs));
				for (int i = 0; i < 8; i++) {
					HAwheel *w = hd.pwheel[i];
					if (w == nullptr) continue;
					sPWheel *pw = this->m_handlingPrev.pPwheel[i];
					if (pw == nullptr || !w->ispresent) continue;
					const float *cur = AP_F4(w->m_contactFrame.m_Matrix.col[3]);
					const float *prv = AP_F4(pw->m_contactFrame.m_Matrix.col[3]);
					float frac = CCarHandling::UpdateDrawFraction();
					float inv = 1.0f - frac;
					for (int k = 0; k < 3; k++) sposs[i][k] = cur[k] * frac + prv[k] * inv;
					sposs[i][3] = 0.0f;
				}
				bool bskid[8];
				bool bNotInWater[8];
				for (int i = 0; i < 8; i++) bskid[i] = false;
				for (int i = 0; i < 8; i++) bNotInWater[i] = hd.m_sinking.Depth((eWheelIndex)i) <= 0.2f;
				if (!hd.m_sunk) {
					// wheel smoke
					for (int i = 0; i < 8; i++) {
						HAwheel *w = hd.pwheel[i];
						if (w == nullptr || !w->ispresent) continue;
						float alpha = 0.1875f;
						bool smoke = false;
						if (0.0f < rearheatlinear) {
							alpha = rearheatcubic * 0.1875f;
							smoke = true;
						}
						bool t = false;
						if (0.001f < w->susCompression) t = smoke;
						if (w->isdetached || w->isshot) t = false;
						smoke = t && bNotInWater[i];
						smoke = (i == 1 || i == 3) && smoke;
						if ((i == 0 || i == 2) && hd.brakeLock) {
							smoke = true;
							alpha = ps2_maxf(ps2_minf(fabsf(forwardspeed) * BITCAST(float, 0x3c82e618u), 1.0f), 0.0f);
						}
						int surf = w->surfaceType;
						bool sok = surf == 0x15 || surf == 1 || surf == 5 || surf == 0 || surf == 8 || surf == 7 || surf == 0x10;
						smoke = smoke && sok;
						bskid[i] = bskid[i] || smoke;
						CCarHandling__sWheelSFX &e = this->m_WSFX[i];
						if (smoke && e.pWheelSmoke == nullptr) {
							objSfx.m_pPointer = static_cast<IObjectGetSFX *>(this->m_piVehicleInternal.m_pPointer);
							sfx->GetWheelSmokeFX(objSfx, e.pWheelSmoke);
						}
						if (e.pWheelSmoke == nullptr) continue;
						e.pWheelSmoke->m_Wheel->m_bEmitterIsEmitting = false;
						if (smoke) {
							e.pWheelSmoke->m_Wheel->m_fParticlesStartColorA = (tParticlesColourType)(int)(alpha * 255.0f);
							e.pWheelSmoke->StartEmittingSmoke();
						}
						tParticlesVector &ep = e.pWheelSmoke->m_Wheel->m_vEmitterPosition[0];
						ep.fX = sposs[i][0];
						ep.fZ = sposs[i][2];
						ep.fY = sposs[i][1];
					}
					// dust / mud / grass / leaves
					for (int i = 0; i < 8; i++) {
						HAwheel *w = hd.pwheel[i];
						if (w == nullptr || !w->ispresent) continue;
						bool bDust = false, bMud = false, bGrass = false;
						int surf = w->surfaceType;
						bool front = (i == 0 || i == 2);
						bool rear = (i == 1 || i == 3);
						if (surf == 3 || surf == 0x1b || surf == 4 || surf == 2 || surf == 0x1c || surf == 7 || surf == 0x1d) {
							if ((w->driving && 0.0f < hd.fwheelspin) || (front && hd.brakeLock && BITCAST(float, 0x408f0bd2u) < speed)) {
								bDust = true;
								bMud = true;
								bGrass = (surf == 3 || surf == 0x1b);
							}
							else if (surf == 4 || surf == 2 || surf == 0x1c || surf == 0x1d) {
								if (10.0f < speed) bDust = true;
								else bDust = 1.0f < fabsf(w->LF);
							}
							else if (10.0f < speed) {
								if (w->locked) bDust = true;
								else if (!w->driving) bDust = 4.0f < fabsf(w->LF);
								else if (hd.brakeLock) bDust = true;
								else bDust = 1.0f < fabsf(w->LF);
							}
							else {
								if (w->driving) bDust = 1.0f < fabsf(w->LF);
								else bDust = 4.0f < fabsf(w->LF);
							}
						}
						bool onSus = 0.001f < w->susCompression;
						bDust = onSus && bDust;
						bMud = onSus && bMud;
						bGrass = onSus && bGrass;
						if (w->isdetached) {
							bDust = false;
							bMud = false;
							bGrass = false;
						}
						bskid[i] = bskid[i] || bDust || bMud || bGrass;
						bool sel = rear || (front && hd.brakeLock);
						bDust = bDust && sel;
						bMud = bMud && sel;
						bGrass = bGrass && sel;
						bGrass = bGrass && bNotInWater[i];
						bDust = bDust && bNotInWater[i];
						bMud = bMud && bNotInWater[i];
						CCarHandling__sWheelSFX &e = this->m_WSFX[i];
						if ((bGrass || bMud || bDust) && e.pWheelDust == nullptr) {
							objSfx.m_pPointer = static_cast<IObjectGetSFX *>(this->m_piVehicleInternal.m_pPointer);
							sfx->GetDustFX(objSfx, e.pWheelDust);
						}
						if (e.pWheelDust != nullptr) {
							e.pWheelDust->m_Dust->m_bEmitterIsEmitting = false;
							e.pWheelDust->m_Mud->m_bEmitterIsEmitting = false;
							e.pWheelDust->m_Grass->m_bEmitterIsEmitting = false;
							if (bDust) e.pWheelDust->StartEmittingDust();
							if (bMud) e.pWheelDust->StartEmittingMud();
							if (bGrass) e.pWheelDust->StartEmittingGrass();
							int s2 = w->surfaceType;
							e.pWheelDust->SetColor((tWheelDustColor)((s2 == 2 || s2 == 0x1c) ? 1 : 0));
							e.pWheelDust->SetMudDirection(cdir[0], cdir[1], cdir[2], hd.wheelSpeedR * 0.03125f);
							e.pWheelDust->SetWheelPosition(sposs[i][0], sposs[i][1], sposs[i][2]);
						}
						if (e.pLeaves != nullptr) e.pLeaves->m_pDust->m_bEmitterIsEmitting = false;
						int s3 = w->surfaceType;
						if (!(s3 == 3 || s3 == 0x1b)) continue;
						if (!(0.001f < w->susCompression)) continue;
						if (w->isdetached) continue;
						if (rear) continue;
						if (!bNotInWater[i]) continue;
						if (e.pLeaves == nullptr) {
							objSfx.m_pPointer = static_cast<IObjectGetSFX *>(this->m_piVehicleInternal.m_pPointer);
							sfx->GetLeavesFX(objSfx, e.pLeaves);
							if (e.pLeaves == nullptr) continue;
						}
						MAm4 m4Transform = this->GetMatrix(); // virtual (vtable slot 2)
						MAv4 vel = this->GetVelocity(); // virtual (vtable slot 8)
						e.pLeaves->SetVelocity(vel);
						e.pLeaves->SetDirection(ColV4(m4Transform, 2));
						e.pLeaves->SetWheelPosition(sposs[i][0], sposs[i][1], sposs[i][2]);
						e.pLeaves->StartEmittingLeaves();
					}
				}
				if (!hd.m_sunk) {
					// skid marks
					for (unsigned int i = 0; i < 8; i++) {
						HAwheel *w = hd.pwheel[i];
						if (w == nullptr || !w->ispresent) continue;
						bool skid = false;
						bool chk = true;
						if ((unsigned int)((IVehicleInteractions *)this->m_piVehicleInternal.m_pPointer)->GetRenderingPriority() >= 8u) {
							if ((unsigned int)((IVehicleInteractions *)this->m_piVehicleInternal.m_pPointer)->GetPhysicsPriority() >= 8u) chk = false;
						}
						if (chk) {
							if (!this->m_piVehicleInternal.m_pPointer->IsWheelShot((eWheelIndex)i)) {
								if (!this->m_piVehicleInternal.m_pPointer->IsWheelDetached((eWheelIndex)i)) skid = bskid[i];
							}
						}
						bool t = false;
						if (0.001f < w->susCompression) t = skid;
						if (w->hitdynamic || w->isdetached) t = false;
						skid = t && (i == 3 || i == 1);
						CCarHandling__sWheelSFX &e = this->m_WSFX[i];
						if (skid) {
							if (e.pWheelSkids == nullptr) {
								objSfx.m_pPointer = static_cast<IObjectGetSFX *>(this->m_piVehicleInternal.m_pPointer);
								sfx->GetSkidmarkFX(objSfx, e.pWheelSkids);
							}
							if (e.pWheelSkids == nullptr) continue;
							e.pWheelSkids->m_skid_width = this->m_piSpecification.m_pPointer->m_WheelWidth[i];
						}
						if (e.pWheelSkids == nullptr) continue;
						if (0.0f < hd.fwheelspin) e.pWheelSkids->m_skid_alpha = BITCAST(float, 0x3f666666u) * rearheatlinear;
						else e.pWheelSkids->m_skid_alpha = 0.75f * rearheatlinear;
						e.pWheelSkids->SimulationStep(0.016666668f);
						if (skid) e.pWheelSkids->StartMarking();
						else e.pWheelSkids->StopMarking(true);
					}
				}
			}
			// kick sparks (0x2d8e94)
			if (!release && 5.0f < speed && !hd.m_sunk) {
				for (int i = 0; i < 8; i++) {
					HAwheel *w = hd.pwheel[i];
					if (w == nullptr || !w->ispresent) continue;
					if (!(w->isshot && !w->isdetached)) continue;
					if (!(0.001f < w->susCompression)) continue;
					int s = w->surfaceType;
					bool inset = (unsigned int)(s - 2) < 3u || s == 0x11 || s == 6 || s == 0x27 || s == 0xf || s == 0x30 || s == 0xa ||
						s == 0x2b || s == 0x12 || s == 0x33 || s == 0xc || s == 0x2d || s == 0x1b || s == 0x1c || s == 0x1d;
					if (!inset) this->m_WSFX[i].bKickSparks = true;
				}
			}
			// exhaust (0x2d9144)
			bool bAlive = false;
			if (this->m_piVehicleInternal.m_pPointer->QueryVehicleDeathState() != eVDSBlownUp) {
				if (!hd.m_sunk) bAlive = true;
			}
			else if (this->m_piSpecification.m_pPointer->VehicleChassisDoesNotBreak()) {
				if (!hd.m_sunk) bAlive = true;
			}
			if (bAlive) {
				float exhaustalpha = 0.0f;
				bool bExhaust = false;
				if (hd.m_hasEverHadDriver) {
					if (speed * BITCAST(float, 0x400f2baau) <= 15.0f) {
						if (!this->m_piVehicleInternal.m_pPointer->IsDead()) {
							if (static_cast<ILodHint *>(this->m_piVehicleInternal.m_pPointer)->GetLodHint() != (ELodHint)4) {
								bExhaust = static_cast<ILodHint *>(this->m_piVehicleInternal.m_pPointer)->GetLodHint() != (ELodHint)2;
							}
						}
					}
				}
				if (bExhaust) exhaustalpha = 1.0f - speed * BITCAST(float, 0x3e18b71cu);
				if (bExhaust) {
					for (int k = 0; k < 4; k++) {
						if (!this->m_piSpecification.m_pPointer->m_Exhausts[k].ispresent) continue;
						if (this->m_ExFX.pExhaustSmoke[k] != nullptr) continue;
						objSfx.m_pPointer = static_cast<IObjectGetSFX *>(this->m_piVehicleInternal.m_pPointer);
						sfx->GetExhaustSmokeFX(objSfx, this->m_ExFX.pExhaustSmoke[k]);
						if (this->m_ExFX.pExhaustSmoke[k] == nullptr) continue;
						CAutoPtr_const_IVehicleSpecification_int_ sp = this->m_piVehicleInternal.m_pPointer->GetSpecification();
						this->m_ExFX.pExhaustSmoke[k]->SetScale(TweakF(&sp.m_pPointer->m_HandlingMagicVals, 0x123));
					}
				}
				for (int k = 0; k < 4; k++) {
					if (!this->m_piSpecification.m_pPointer->m_Exhausts[k].ispresent) continue;
					CVSfxExhaustSmoke *ex = this->m_ExFX.pExhaustSmoke[k];
					if (ex == nullptr) continue;
					ex->m_Smoke->m_bEmitterIsEmitting = false;
					int dpid = this->m_piSpecification.m_pPointer->m_Exhausts[k].DPID;
					if (dpid == -1) continue;
					IVehicleDamagePart *pDPexh = this->m_piVehicleInternal.m_pPointer->GetDamagePart(dpid);
					if (bExhaust) {
						if (pDPexh == nullptr || (int)pDPexh->GetState() < 4) {
							if (CCarHandling::IsEngineRunning()) {
								this->m_ExFX.pExhaustSmoke[k]->SetAlphaRatio(exhaustalpha);
								this->m_ExFX.pExhaustSmoke[k]->m_Smoke->m_bEmitterIsEmitting = true;
							}
						}
					}
					const float *cp = AP_F4(this->m_piSpecification.m_pPointer->m_Exhausts[k].pos);
					float p[4];
					for (int l = 0; l < 4; l++) p[l] = pc0[l] * cp[0] + pc1[l] * cp[1] + pc2[l] * cp[2] + pc3[l] * cp[3];
					float d[3] = { pc2[0], pc2[1], pc2[2] };
					tParticlesVector &ep = this->m_ExFX.pExhaustSmoke[k]->m_Smoke->m_vEmitterPosition[0];
					ep.fX = p[0];
					ep.fZ = p[2];
					ep.fY = p[1];
					this->m_ExFX.pExhaustSmoke[k]->SetDirection(-d[0], -d[1], -d[2]);
				}
			}
		}
	}
	if ((int)this->m_PhysicsState < 2) {
		STerrainInformation *pResult = nullptr;
		((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(ColV4(this->m_m4PreviousMatrix, 3), pResult);
		this->m_bOverWater = pResult->fHeight <= pResult->fWaterHeight;
		float vy = pc3[1] - ps2_maxf(pResult->fWaterHeight, pResult->fHeight);
		if (hd.wheelsincontact < 3u && 20.0f < vy && vy < 100.0f) {
			float t = (ps2_minf(vy, 32.0f) - 20.0f) * BITCAST(float, 0x3daaaaabu);
			float k = 1.0f - t * t;
			MAv3 vel;
			memset(&vel, 0, sizeof(vel));
			phObjectGetVelocity(hd.body, &vel);
			float *v = AP_F4(vel.m_Vector);
			float ph = this->m_fDreaPhaseIn;
			float y = v[1];
			v[1] = y * (1.0f - ph) + ps2_minf(y * k, y) * ph;
			phObjectVelocitySet(hd.body, &vel);
			this->m_fDreaPhaseIn = ps2_minf(this->m_fDreaPhaseIn + (2.0f - k) * 0.008333334f, 1.0f);
			return;
		}
		if (100.0f <= vy && hd.wheelsincontact < 3u) {
			if (!this->m_bHaveBounced && IsAIPriority(hd.mypri)) {
				MAv3 vel;
				memset(&vel, 0, sizeof(vel));
				phObjectGetVelocity(hd.body, &vel);
				float *v = AP_F4(vel.m_Vector);
				v[0] = -v[0];
				v[2] = -v[2];
				phObjectVelocitySet(hd.body, &vel);
				this->m_bHaveBounced = true;
			}
		}
		else {
			this->m_bHaveBounced = false;
		}
	}
decay:
	this->m_fDreaPhaseIn = ps2_maxf(this->m_fDreaPhaseIn - 0.008333334f, 0.0f);
}

// 0x2d96d0 CCarHandling::GetCreationDataSize
size_t CCarHandling::GetCreationDataSize() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// struct sPhysicsObjectVelocityCreationState caraux;
	// PHobject *pObj;
	// struct MAv3 V;
	// struct MAv3 AV;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
  OBobject *pObj;
  size_t size;
  MAv3 AV;
  MAv3 V;
  memset(&AV, 0, sizeof(AV));
  memset(&V, 0, sizeof(V));
  
  pObj = (this->m_handlingData).body;
  phObjectGetAngularVelocity(pObj,&AV);
  phObjectGetVelocity(pObj,&V);
  if ((0.015625f <= AP_F4(V.m_Vector)[0] * AP_F4(V.m_Vector)[0] + AP_F4(V.m_Vector)[1] * AP_F4(V.m_Vector)[1] + AP_F4(V.m_Vector)[2] * AP_F4(V.m_Vector)[2] + 0.0f) || (size = 0x48, 0.015625f <= AP_F4(AV.m_Vector)[0] * AP_F4(AV.m_Vector)[0] + AP_F4(AV.m_Vector)[1] * AP_F4(AV.m_Vector)[1] + AP_F4(AV.m_Vector)[2] * AP_F4(AV.m_Vector)[2] + 0.0f)) {
    size = 0x6c;
  }
  return size;
}

// 0x2d9828 CCarHandling::SaveCreationData
void CCarHandling::SaveCreationData(void *pData, struct sVehicleDataHeader &hdr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sPhysicsObjectVelocityCreationState caraux;
	// void *place;
	// PHobject *pObj;
	// struct MAq ori;
	// struct MAv3 pos;
	// struct MAv3 V;
	// struct MAv3 AV;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	memset(pData, 0xcd, 0x24);
	sCarCreationData *cdata = (sCarCreationData *)pData;
	cdata->size = 0x24;
	cdata->version = 1;
	cdata->hasvelocity = 0;
	cdata->pad16 = 0;
	for (int i = 0; i < 8; i++) cdata->wheels[i].suspension = 0.0f;
	for (int i = 0; i < 8; i++) {
		HAwheel *wheel = this->m_handlingData.pwheel[i];
		cdata->wheels[i].suspension = (wheel != nullptr) ? wheel->susCompression : 0.0f;
	}
	sPhysicsObjectPositionCreationState *carcreate = (sPhysicsObjectPositionCreationState *)(cdata + 1);
	carcreate->orientation[3] = 1.0f;
	carcreate->position[3] = 1.0f;
	carcreate->size = 0x24;
	carcreate->version = 1;
	carcreate->position[2] = 0.0f;
	carcreate->position[1] = 0.0f;
	carcreate->position[0] = 0.0f;
	carcreate->orientation[2] = 0.0f;
	carcreate->orientation[1] = 0.0f;
	carcreate->orientation[0] = 0.0f;
	sPhysicsObjectVelocityCreationState caraux;
	memset(&caraux, 0, sizeof(caraux)); // PS2: bytes 2..3 are stack garbage
	caraux.version = 1;
	caraux.size = 0x24;
	PHobject *pObj = this->m_handlingData.body;
	float pos[4];
	float ori[4];
	memcpy(pos, phObjectPosition((PHbaseObj *)pObj), sizeof(pos));
	memcpy(ori, phObjectOrientation(pObj), sizeof(ori));
	carcreate->position[0] = pos[0];
	carcreate->position[1] = pos[1];
	carcreate->position[2] = pos[2];
	carcreate->orientation[0] = ori[0];
	carcreate->orientation[1] = ori[1];
	carcreate->orientation[2] = ori[2];
	carcreate->orientation[3] = ori[3];
	pObj = this->m_handlingData.body;
	MAv3 AV;
	MAv3 V;
	memset(&AV, 0, sizeof(AV));
	memset(&V, 0, sizeof(V));
	phObjectGetAngularVelocity(pObj, &AV);
	phObjectGetVelocity(pObj, &V);
	const float *v = AP_F4(V.m_Vector);
	const float *av = AP_F4(AV.m_Vector);
	caraux.velocity[0] = v[0];
	caraux.velocity[1] = v[1];
	caraux.velocity[2] = v[2];
	caraux.velocity[3] = 0.0f;
	caraux.angvel[0] = av[0];
	caraux.angvel[1] = av[1];
	caraux.angvel[2] = av[2];
	caraux.angvel[3] = 0.0f;
	float vsq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2] + 0.0f;
	bool moving = 0.015625f <= vsq;
	if (!moving) {
		float avsq = av[0] * av[0] + av[1] * av[1] + av[2] * av[2] + 0.0f;
		moving = 0.015625f <= avsq;
	}
	if (moving) {
		cdata->hasvelocity = 1;
		memcpy(carcreate + 1, &caraux, 0x24);
	}
	hdr.mainphysicsoffset = 0x24;
}

// 0x2d9b30 CCarHandling::GetFrontWheelSpeed
MAreal CCarHandling::GetFrontWheelSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal newval;
	// MAreal oldval;
  bool bVar1;
  bool frontWheelsOnGround;
  HAwheel *pHVar3;
  MAreal MVar4;
  MAreal speed;
  float fVar6;
  float fVar7;
  
  fVar7 = (this->m_handlingPrev).wheelspeedF;
  fVar6 = (this->m_handlingData).wheelSpeedF;
  MVar4 = this->UpdateDrawFraction();
  MVar4 = fVar6 * MVar4 + fVar7 * (1.0f - MVar4);
  if ((this->m_handlingData).brakeLock != false) {
    speed = (this)->GetSpeed();
    bVar1 = false;
    if ((speed < 0.0f) && (((this->m_handlingData).m_thrustInput2 < 0.0f || (bVar1 = false, this->m_bReversing != false) ))) {
      frontWheelsOnGround = this->FrontWheelsOnGround();
      bVar1 = true;
      if (!frontWheelsOnGround) {
        bVar1 = false;
      }
    }
    if (!bVar1) {
      return 0.0f;
    }
  }
  pHVar3 = (this->m_handlingData).pwheel[2];
  if (pHVar3 == nullptr) {
    pHVar3 = (this->m_handlingData).pwheel[0];
  }
  else {
    if (pHVar3->locked != 0) {
      return 0.0f;
    }
    pHVar3 = (this->m_handlingData).pwheel[0];
  }
  if (pHVar3 == nullptr) {
    return MVar4;
  }
  if (pHVar3->locked == 0) {
    return MVar4;
  }
  return 0.0f;
}

// 0x2d9c50 CCarHandling::IsSkidding
MAreal CCarHandling::IsSkidding(bool leftWheel) {
	// locals in the PS2 build (incl. inlined callees):
	// float skidding;
	// struct cVehicleProperties *pHparams;
	// struct HAwheel *pwheel;
	// struct MAv3 LV;
	// struct MAv3 dummy;
	// MAreal result;
  bool bVar1;
  bool bVar2;
  char cVar3;
  cVehicleProperties *pHparams;
  HAwheel *pHVar5;
  PHobject *pPVar6;
  eVehiclePriority eVar7;
  float fVar8;
  float fVar9;
  MAreal MVar10;
  float fVar11;
  float fVar12;
  MAv3 LV;
  
  fVar8 = 0.0f;
  fVar11 = 0.0f;
  fVar12 = 0.0f;
  pHparams = this->GetHandlingProperties();
  MVar10 = 0.0f;
  bVar1 = false;
  if (((0.0f < this->m_fBurnout) && (fVar9 = (this->m_handlingData).speed, fVar9 + 1.0f < (this->m_handlingData).wheelSpeedR)) && (fVar9 < BITCAST(float,pHparams->m_TweakVals[0x15].data))) {
    bVar1 = true;
  }
  if (bVar1) {
    pHVar5 = (this->m_handlingData).pwheel[3];
    bVar1 = false;
    if (pHVar5 == nullptr) {
LAB_002d9d08:
      pHVar5 = (this->m_handlingData).pwheel[1];
    }
    else {
      if (pHVar5->ispresent != 0) {
        if (0.0f < pHVar5->susCompression) {
          bVar1 = true;
        }
        goto LAB_002d9d08;
      }
      pHVar5 = (this->m_handlingData).pwheel[1];
    }
    bVar2 = false;
    if (((pHVar5 != nullptr) && (pHVar5->ispresent != 0)) && (0.0f < pHVar5->susCompression))
    {
      bVar2 = true;
    }
    if (leftWheel) {
      MVar10 = 0.0f;
      if (bVar1) {
        MVar10 = (this->m_handlingData).m_thrustInput;
LAB_002d9dbc:
        cVar3 = (this->m_handlingData).brakeLock;
      }
      else {
        cVar3 = (this->m_handlingData).brakeLock;
      }
    }
    else {
      MVar10 = 0.0f;
      if (bVar2) {
        MVar10 = (this->m_handlingData).m_thrustInput;
        goto LAB_002d9dbc;
      }
      cVar3 = (this->m_handlingData).brakeLock;
    }
  }
  else {
    if (leftWheel) {
      pHVar5 = (this->m_handlingData).pwheel[3];
    }
    else {
      pHVar5 = (this->m_handlingData).pwheel[1];
    }
    if (pHVar5 == nullptr) {
      cVar3 = (this->m_handlingData).brakeLock;
    }
    else {
      if (pHVar5->ispresent != 0) {
        if (0.0f < pHVar5->susCompression) {
          MVar10 = pHVar5->skiddingAmount;
        }
        goto LAB_002d9dbc;
      }
      cVar3 = (this->m_handlingData).brakeLock;
    }
  }
  if (cVar3 == '\0') {
    eVar7 = (this->m_handlingData).mypri;
    goto LAB_002d9ea8;
  }
  pHVar5 = (this->m_handlingData).pwheel[2];
  if (pHVar5 == nullptr) {
    pHVar5 = (this->m_handlingData).pwheel[0];
LAB_002d9e0c:
    if (pHVar5 == nullptr) {
      eVar7 = (this->m_handlingData).mypri;
      goto LAB_002d9ea8;
    }
    if (pHVar5->ispresent == 0) {
      eVar7 = (this->m_handlingData).mypri;
      goto LAB_002d9ea8;
    }
    if (pHVar5->susCompression <= 0.0f) {
      eVar7 = (this->m_handlingData).mypri;
      goto LAB_002d9ea8;
    }
    pPVar6 = (this->m_handlingData).body;
  }
  else {
    if (pHVar5->ispresent == 0) {
      pHVar5 = (this->m_handlingData).pwheel[0];
      goto LAB_002d9e0c;
    }
    if (pHVar5->susCompression <= 0.0f) {
      pHVar5 = (this->m_handlingData).pwheel[0];
      goto LAB_002d9e0c;
    }
    pPVar6 = (this->m_handlingData).body;
  }
  phObjectGetVelocity(pPVar6,&LV);
  fVar8 = ABS(AP_F4(LV.m_Vector)[0] * (fVar8 + AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[2])[0]) + AP_F4(LV.m_Vector)[1] * (fVar11 + AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[2])[1]) + AP_F4(LV.m_Vector)[2] * (fVar12 + AP_F4((this->m_m4PreviousMatrix).m_Matrix.col[2])[2])) *
          0.015978858f;
  fVar8 = BITCAST(float,BITCAST(int,fVar8) * (uint)(fVar8 < 1.0f) | (uint)(fVar8 >= 1.0f) * 0x3f800000 );
  MVar10 = BITCAST(MAreal,BITCAST(int,fVar8) * (uint)(MVar10 < fVar8) | BITCAST(int,MVar10) * (uint)(MVar10 >= fVar8));
  eVar7 = (this->m_handlingData).mypri;
LAB_002d9ea8:
  if ((uint)eVar7 < 3 && eVar7 != eVehicleControlHighestPriority) {
    MVar10 = MVar10 + MVar10;
    if (0.0f < MVar10) {
      MVar10 = MVar10 + 0.4f;
    }
  }
  else if (MVar10 < 0.5f) {
    MVar10 = MVar10 * (MVar10 + MVar10) * (MVar10 + MVar10);
  }
  if (0.9f < MVar10) {
    MVar10 = 0.9f;
  }
  return MVar10;
}

// 0x2d9f60 CCarHandling::GetSoundData
void CCarHandling::GetSoundData(struct VEHICLE_SOUND_DATA2 &soundData) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *pParams;
	// MAreal result;
	MAm4 mat = this->CCarHandling::GetUninterpolatedMatrix();
	soundData.v4Position = AP_VEC<MAv4>(mat.m_Matrix.col[3]);
	float *vel = phObjectVelocity(this->m_handlingData.body);
	AP_SET4(soundData.v4Velocity.m_Vector, vel[0] * 1.0f, vel[1] * 1.0f, vel[2] * 1.0f, 0.0f);
	cVehicleProperties *pParams = this->GetHandlingProperties();
	MAreal rpm = this->GetRPM(); // virtual (vtable slot 10)
	soundData.bEngineRunning = BITCAST(float, pParams->m_TweakVals[0x28].data) * 0.2f < rpm;
	soundData.fRPM = this->m_handlingData.m_gearBox.GetRPM();
	soundData.fLoad = this->m_handlingData.m_gearBox.GetEngineLoad();
	soundData.bReversing = this->CCarHandling::IsReversing();
	int braking = 0;
	if (this->m_handlingData.m_thrustInput2 < 0.0f) {
		MAreal speed = this->GetSpeed(); // virtual (vtable slot 7)
		if (0.0f < speed) braking = 1;
		else if (!this->FrontWheelsOnGround()) braking = 1;
	}
	soundData.fBraking = (float)braking;
	soundData.fSpeed = this->m_handlingData.wheelSpeedF;
	soundData.fSkidding[0] = this->CCarHandling::IsSkidding(false);
	soundData.fSkidding[1] = this->CCarHandling::IsSkidding(true);
	if (this->m_handlingData.m_wheelsInWaterCount <= 0) {
		soundData.fWake = 0.0f;
	}
	else {
		MAv4 v = this->GetVelocity(); // virtual (vtable slot 8)
		const float *f = AP_F4(v.m_Vector);
		float sq = f[0] * f[0] + f[1] * f[1] + f[2] * f[2] + f[3] * f[3];
		soundData.fWake = sqrtf(sq) * 0.022222223f;
	}
	soundData.fWaterImpact = this->m_bSplashSound ? 1.0f : 0.0f;
	this->m_bSplashSound = false;
	for (int i = 0; i < 8; i++) {
		int32 surf = -1;
		if (this->m_piSpecification.m_pPointer->m_bWheelIsValid[i] != 0) {
			HAwheel *w = this->m_handlingData.pwheel[i];
			if (w != nullptr && 0.0001f < w->susCompression) surf = w->surfaceType;
		}
		soundData.iSurfaceTypes[i] = surf;
	}
	for (int i = 0; i < 8; i++) {
		HAwheel *w = this->m_handlingData.pwheel[i];
		if (w == nullptr || w->ispresent == 0) soundData.fSuspensionCompressions[i] = 0.0f;
		else soundData.fSuspensionCompressions[i] = w->susCompression;
	}
}

// 0x2da218 CCarHandling::CoreInitialise
bool CCarHandling::CoreInitialise(struct sCarCreationData &data, struct sPhysicsObjectPositionCreationState &PPdata, struct sPhysicsObjectVelocityCreationState &VPdata, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// eWheelIndex i;
	// uint j;
	// struct sWheelPair *pWheels;
	// eWheelIndex k;
	// eWheelIndex pst;
	// uint32 i;
	CAR_DATA_D3P &hd = this->m_handlingData;
	this->m_piVehicleInternal.m_pPointer = nullptr;
	this->m_piSpecification = piSpecification;
	this->m_fBurnout = 0.0f;
	this->m_TrainingWheels = eNone;
	this->m_bThankyougodblessyousir = false;
	this->m_bReversing = false;
	this->m_bDPWS = false;
	this->m_WheelForcesHackTime = 0;
	this->m_PhysicsState = ePhysicsState__eNormal;
	this->m_Boredom = 0.0f;
	this->m_BrakeToReverseDelay = 0.0f;
	this->m_NitroRampTime = 0.0f;
	this->m_ReversingTime = 0.0f;
	for (unsigned int i = 0; i < 4; i++) this->m_WheelPairs[i] = nullptr;
	for (int i = 0; i < 8; i++) {
		hd.pwheel[i] = nullptr;
		this->m_handlingPrev.pPwheel[i] = nullptr;
	}
	// partner wheel on the other side (jump table at 0x44bc80)
	static const unsigned int kPartner[8] = { 2, 3, 0, 1, 5, 4, 7, 6 };
	IVehicleSpecification *spec = piSpecification.m_pPointer;
	for (unsigned int i = 0; i < 8; i++) {
		if (hd.pwheel[i] != nullptr) continue;
		if (spec->m_bWheelIsValid[i] == 0) continue;
		unsigned int j = 0;
		while (j < 4 && this->m_WheelPairs[j] != nullptr) j++;
		if (j >= 4) continue;
		sWheelPair *pWheels = ((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetWheelPair();
		this->m_WheelPairs[j] = pWheels;
		if (pWheels == nullptr) {
			if (i == eWheelFR || i == eWheelFL) return false;
			if (i == eWheelBR || i == eWheelBL) return false;
			continue;
		}
		unsigned int other = kPartner[i];
		hd.pwheel[i] = &pWheels->wheel[0];
		hd.pwheel[other] = &pWheels->wheel[1];
		this->m_handlingPrev.pPwheel[i] = &pWheels->Pwheel[0];
		this->m_handlingPrev.pPwheel[other] = &pWheels->Pwheel[1];
	}
	PHcollisionModel *pColModel = spec->GetCollisionModel();
	if (!haInitCar(&hd, piSpecification, PPdata, VPdata, pColModel, g_physics_engine)) return false;
	hd.numwheels = 0;
	hd.handbrake = 1;
	for (int i = 0; i < 8; i++) {
		this->m_SusSupplied[i] = 0.0f;
		HAwheel *w = hd.pwheel[i];
		if (w == nullptr) continue;
		if (spec->m_bWheelIsValid[i] != 0) {
			w->ispresent = 1;
			hd.numwheels = hd.numwheels + 1;
		}
		float sus = data.wheels[i].suspension;
		if (sus != 0.0f) w->susCompression = sus;
		w->isshot = 0;
		w->isdetached = 0;
	}
	eWheelIndex rear;
	if (hd.pwheel[1] != nullptr && hd.pwheel[1]->ispresent) rear = eWheelBR;
	else if (hd.pwheel[3] != nullptr && hd.pwheel[3]->ispresent) rear = eWheelBL;
	else if (hd.pwheel[4] != nullptr && hd.pwheel[4]->ispresent) rear = eWheelMR;
	else rear = eWheelML;
	this->m_RearWheelLookup = rear;
	HAwheel *rw = hd.pwheel[this->m_RearWheelLookup];
	this->m_bRearWheelsPresent = (rw != nullptr) ? (rw->ispresent != 0) : false;
	if (hd.pwheel[2] != nullptr) {
		hd.pwheel[2]->isforcing = 1;
		hd.pwheel[2]->steering = 1;
	}
	if (hd.pwheel[0] != nullptr) {
		hd.pwheel[0]->isforcing = 1;
		hd.pwheel[0]->steering = 1;
	}
	if (hd.pwheel[3] != nullptr) {
		hd.pwheel[3]->isforcing = 1;
		hd.pwheel[3]->driving = 1;
		hd.pwheel[3]->hblocks = 1;
	}
	if (hd.pwheel[1] != nullptr) {
		hd.pwheel[1]->isforcing = 1;
		hd.pwheel[1]->driving = 1;
		hd.pwheel[1]->hblocks = 1;
	}
	if (hd.pwheel[5] != nullptr) {
		if ((hd.pwheel[2] != nullptr && !hd.pwheel[2]->ispresent) || (hd.pwheel[3] != nullptr && !hd.pwheel[3]->ispresent)) {
			hd.pwheel[5]->isforcing = 1;
		}
	}
	if (hd.pwheel[4] != nullptr) {
		if ((hd.pwheel[0] != nullptr && !hd.pwheel[0]->ispresent) || (hd.pwheel[1] != nullptr && !hd.pwheel[1]->ispresent)) {
			hd.pwheel[4]->isforcing = 1;
		}
	}
	this->m_fTimeSinceLastUpdate = 0.0f;
	this->m_fTimeSinceLastSFXUpdate = 0.0f;
	MAm4 mat = this->GetUninterpolatedMatrix();
	float wheelAngle = hd.wheelAngle;
	float wheelSpeedR = hd.wheelSpeedR;
	float wheelSpeedF = hd.wheelSpeedF;
	this->m_m4PreviousMatrix = mat;
	this->m_handlingPrev.wheelangle = wheelAngle;
	this->m_handlingPrev.wheelspeedR = wheelSpeedR;
	this->m_handlingPrev.wheelspeedF = wheelSpeedF;
	for (unsigned int i = 0; i < 8; i++) {
		sPWheel *pw = this->m_handlingPrev.pPwheel[i];
		if (pw == nullptr) continue;
		HAwheel *w = hd.pwheel[i];
		if (w == nullptr) continue;
		pw->suscompress = w->susCompression;
		pw->m_contactFrame = w->m_contactFrame;
		pw->m_pointVelocity = w->m_pointVelocity;
		pw->skiddingAmount = w->skiddingAmount;
		pw->skiddingVelocity = w->skiddingVelocity;
	}
	hd.m_iSuspensionCheckFlag = 1;
	hd.TractionTweak = 1.0f;
	this->m_fDreaPhaseIn = 0.0f;
	this->drawwheelangle = 1.0f;
	hd.m_hasDriver = false;
	hd.m_hasEverHadDriver = false;
	hd.bcollisionclamp = false;
	hd.EngineTweak = 1.0f;
	hd.bcheat = false;
	hd.wheelsincontact = 0;
	this->m_HeadOverHeelsTime = 0.0f;
	this->m_MaybeGoingSomewhereTime = 0.0f;
	this->m_GoingNowhereFastTime = 0.0f;
	this->m_bSplashSound = false;
	this->m_bOverWater = false;
	this->m_bHaveBounced = false;
	this->m_bTeleported = false;
	this->m_Rockabye.refaxis = AP_VEC<MAv4>(hd.where.m_Matrix.col[0]);
	this->m_Rockabye.refpos = AP_VEC<MAv4>(hd.where.m_Matrix.col[3]);
	return true;
}

// 0x2da940 CCarHandling::MakeDynamic
bool CCarHandling::MakeDynamic() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	// bool bOKToMakeBallistic;
  IVehicle *pIVar1;
  OBobject *pObj;
  bool bOKToMakeBallistic;
  PHmulti *pPVar5;
  
  bOKToMakeBallistic = true;
  pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  pObj = (this->m_handlingData).body;
  if ((pIVar1 != (IVehicle *)0x0) && (pPVar5 = (pIVar1)->GetMulti(), pPVar5 != (PHmulti *)0x0)) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    bOKToMakeBallistic = (pIVar1)->DissolveMulti(false);
  }
  if (bOKToMakeBallistic != false) {
    phObjectMakeBallistic(pObj);
    this->m_PhysicsState = (ePhysicsState)(eNormal);
  }
  return bOKToMakeBallistic;
}

// 0x2da9d0 CCarHandling::GetHandlingProperties
struct cVehicleProperties *CCarHandling::GetHandlingProperties() {
  IVehicle *pIVar1;
  eVehicleType type;
  cVehicleProperties *pcVar2;
  
  switch(this->m_TrainingWheels) {
  default:
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    if (pIVar1 != nullptr) {
      pcVar2 = (pIVar1)->GetVehicleProperties();
      return pcVar2;
    }
    pcVar2 = &((this->m_piSpecification).m_pPointer)->m_HandlingMagicVals;
    break;
  case eD3Default:
    pcVar2 = &_25nVehicleHardcodedDefaults_TomsSpecialHandling;
    break;
  case eD4Default:
    pcVar2 = CVehicleSpecification::GetDefaultCarBaseHandlingCharacteristics();
    break;
  case eTypeDefault:
    type = (((CVehicleSpecification *)(this->m_piSpecification).m_pPointer))->CVehicleSpecification::GetVehicleClass();
    pcVar2 = CVehicleSpecification::GetBaseHandlingCharacteristics(type);
    break;
  case eSuperCar:
    pcVar2 = CVehicleSpecification::GetSuperCarHandling();
  }
  return pcVar2;
}

// 0x2daa80 ComputeWheelspin
float ComputeWheelspin(float fthrust, float &wheelSpeed, float &speed, float &wheelspin) {
	// locals in the PS2 build (incl. inlined callees):
	// float analogAcceleration;
	// float wsBase;
	// float wsFatness;
	// float spincut;
	// float spin;
	// MAreal y;
	// float alpha;
	// MAreal x;
	auto *wheelSpeed__p = &wheelSpeed;
	auto *speed__p = &speed;
	auto *wheelspin__p = &wheelspin;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = BITCAST(float,BITCAST(int,fthrust) * (uint)(0.0f < fthrust)) * 128.0f;
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 126.0f) | (uint)(fVar1 >= 126.0f) * 0x42fc0000);
  if (0.0f < fVar1) {
    fVar1 = fVar1 * 0.007936508f;
    fVar1 = (fVar1 - fVar1 * (1.0f - fVar1) * 0.4f) * 126.0f;
    fVar2 = *wheelSpeed__p;
  }
  else {
    fVar2 = *wheelSpeed__p;
  }
  fVar4 = fthrust * 3.3333335f;
  fVar1 = (fVar1 * 0.78125f - (BITCAST(float,BITCAST(int,fVar2 * 2.2371364f) * (uint)(0.0f < fVar2 * 2.2371364f)) * 0.4f + 60.0f)) / 30.0f;
  fVar3 = 1.0f - ABS(*speed__p) / 31.289999f;
  fVar2 = BITCAST(float,(uint)(1.0f < fVar4) * 0x3f800000 | BITCAST(int,fVar4) * (uint)(1.0f >= fVar4) );
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000 );
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(0.0f < fVar1)) *
          BITCAST(float,BITCAST(int,fVar3) * (uint)(0.0f < fVar3)) * 1.009375f;
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000 );
  *wheelspin__p = BITCAST(float,BITCAST(int,fVar1) * (uint)(0.0f < fVar1));
  return BITCAST(float,BITCAST(int,fVar2) * (uint)(-1.0f < fVar2) | (uint)(-1.0f >= fVar2) * -0x40800000);
}

// 0x2dabf0 CreateInPlace_CCarHandling
void CreateInPlace_CCarHandling(void *pmemory) {
  new ((void *)(pmemory)) CCarHandling();
  return;
}

// 0x2dac10 GetNitroBoost
MAreal GetNitroBoost() {
  return 1.15f;
}

// 0x2dac28 CCarHandling::GetMatrix
struct MAm4 CCarHandling::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  __ret = this->GetUninterpolatedMatrix();
  return __ret;
}

// 0x2dac50 CCarHandling::GetMatrix
struct MAm4 CCarHandling::GetMatrix(float t) {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  MAm4 MStack_70;
  
  MStack_70 = this->GetUninterpolatedMatrix();
  __ret = LinearInterpolate(this->m_m4PreviousMatrix, MStack_70, t, 1, 2);
  return __ret;
}

// 0x2dacb8 CCarHandling::GoToSleep
void CCarHandling::GoToSleep(bool sleep) {
	if (sleep) {
		if (this->m_PhysicsState != ePhysicsState__eNormal) return;
		IVehicle *veh = this->m_piVehicleInternal.m_pPointer;
		if (veh != nullptr && veh->GetMulti() != nullptr) {
			if (!this->m_piVehicleInternal.m_pPointer->DissolveMulti(false)) return;
		}
		phObjectMakeSleeping(this->m_handlingData.body);
		this->m_handlingData.wheelSpeedF = 0.0f;
		this->m_PhysicsState = eSleep;
		this->m_handlingData.wheelSpeedR = 0.0f;
	}
	else if (this->m_PhysicsState == eSleep) {
		phObjectWakeUp((PHbaseObj *)this->m_handlingData.body);
		this->m_PhysicsState = ePhysicsState__eNormal;
	}
}

// 0x2dad78 CCarHandling::GetPosition
struct MAv4 CCarHandling::GetPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 transform;
	float *transform = phObjectTransform((PHbaseObj *)this->m_handlingData.body);
	MAv4 result;
	for (int i = 0; i < 4; i++) AP_F4(result.m_Vector)[i] = transform[12 + i];
	return result;
}

// 0x2dadb8 CCarHandling::GetOrientation
struct MAq CCarHandling::GetOrientation() {
	float *orientation = phObjectOrientation(this->m_handlingData.body);
	MAq result;
	for (int i = 0; i < 4; i++) {
		AP_F4(result.m_Quaternion)[i] = orientation[i];
	}
	return result;
}

// 0x2dadd8 CCarHandling::GetHeading
MAreal CCarHandling::GetHeading() {
  MAreal haHeading2;
  
  haHeading2 = haHeading(&this->m_handlingData);
  return haHeading2;
}

// 0x2dadf8 CCarHandling::GetSpeed
MAreal CCarHandling::GetSpeed() {
  return (this->m_handlingData).wheelSpeedF;
}

// 0x2dae00 CCarHandling::GetVelocity
struct MAv4 CCarHandling::GetVelocity() {
  float *pfVar1;
  MAv4 MVar2;
  float fVar3;
  
  fVar3 = 1.0f;
  pfVar1 = (float *)phObjectVelocity((this->m_handlingData).body);
  AP_F4(MVar2.m_Vector)[0] = *pfVar1 * fVar3;
  AP_F4(MVar2.m_Vector)[1] = pfVar1[1] * fVar3;
  AP_F4(MVar2.m_Vector)[2] = pfVar1[2] * fVar3;
  AP_F4(MVar2.m_Vector)[3] = fVar3 - fVar3;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x2dae38 CCarHandling::GetHandbrakeState
bool CCarHandling::GetHandbrakeState() {
  return (this->m_handlingData).handbrake != 0;
}

// 0x2dae48 CCarHandling::GetWheelDrawAngle
MAreal CCarHandling::GetWheelDrawAngle() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal newval;
	// MAreal oldval;
  MAreal updateDrawFraction;
  float fVar2;
  float fVar3;
  
  fVar3 = (this->m_handlingData).wheelAngle;
  fVar2 = (this->m_handlingPrev).wheelangle;
  updateDrawFraction = this->UpdateDrawFraction();
  return (fVar3 * updateDrawFraction + fVar2 * (1.0f - updateDrawFraction)) * 0.0015339808f;
}

// 0x2daea8 CCarHandling::GetRearWheelSpeed
MAreal CCarHandling::GetRearWheelSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// float test;
	// MAreal newval;
	// MAreal oldval;
  MAreal MVar1;
  float fVar2;
  float fVar3;
  
  if ((this->m_bRearWheelsPresent == false) || ((this->m_handlingData).pwheel[this->m_RearWheelLookup]->locked != 0)) {
    MVar1 = 0.0f;
  }
  else {
    fVar2 = (this->m_handlingData).wheelSpeedR;
    fVar3 = (this->m_handlingPrev).wheelspeedR;
    MVar1 = this->UpdateDrawFraction();
    MVar1 = fVar2 * MVar1 + fVar3 * (1.0f - MVar1);
  }
  return MVar1;
}

// 0x2daf30 CCarHandling::GetWheelDrawOffsets
void CCarHandling::GetWheelDrawOffsets(float *afCompressions) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal frac;
  float *pfVar1;
  sPWheel **ppsVar2;
  float *pfVar3;
  MAreal updateDrawFraction;
  float frac;
  
  updateDrawFraction = this->UpdateDrawFraction();
  (this)->GetWheelSuspensionCompressions(afCompressions);
  pfVar3 = afCompressions + 8;
  ppsVar2 = (this->m_handlingPrev).pPwheel;
  pfVar1 = afCompressions;
  do {
    afCompressions = afCompressions + 1;
    if (*ppsVar2 != nullptr) {
      frac = (this->m_handlingData).RHdiff;
      *pfVar1 = (*pfVar1 - frac) * updateDrawFraction + ((*ppsVar2)->suscompress - frac) * (1.0f - updateDrawFraction);
    }
    pfVar1 = pfVar1 + 1;
    ppsVar2 = ppsVar2 + 1;
  } while (afCompressions < pfVar3);
  return;
}

// 0x2dafe0 CCarHandling::GetWheelSuspensionCompressions
void CCarHandling::GetWheelSuspensionCompressions(float *afCompressions) {
  HAwheel *pHVar1;
  HAwheel **ppHVar2;
  float *pfVar3;
  float *pfVar4;
  
  ppHVar2 = (this->m_handlingData).pwheel;
  pfVar4 = afCompressions + 8;
  pfVar3 = afCompressions;
  do {
    pHVar1 = *ppHVar2;
    if (pHVar1 == nullptr) {
      *pfVar3 = 0.0f;
    }
    else if (pHVar1->ispresent == 0) {
      *pfVar3 = 0.0f;
    }
    else {
      *pfVar3 = pHVar1->susCompression;
    }
    afCompressions = afCompressions + 1;
    pfVar3 = pfVar3 + 1;
    ppHVar2 = ppHVar2 + 1;
  } while (afCompressions < pfVar4);
  return;
}

// 0x2db038 CCarHandling::GetWheelContactFrame
bool CCarHandling::GetWheelContactFrame(eWheelIndex wi, struct MAm4 &frame, float fStepFraction, bool dointerp) {
	// locals in the PS2 build (incl. inlined callees):
	// float frac;
	auto *frame__p = &frame;
  HAwheel *to;
  bool bVar1;
  MAreal MVar2;
  MAm4 MStack_80;
  
  MVar2 = this->UpdateDrawFraction();
  to = (this->m_handlingData).pwheel[wi];
  if (to == (HAwheel *)0x0) {
    bVar1 = false;
  }
  else {
    bVar1 = false;
    if ((to->ispresent == 1 && to->isdetached == 0) && (bVar1 = false, to->surfaceType != -1)) {
      if (dointerp) {
        MStack_80 = LinearInterpolate((this->m_handlingPrev).pPwheel[wi]->m_contactFrame, to->m_contactFrame, MVar2 + fStepFraction * 0.04f, 1, 2);
      }
      else {
        AP_F4(MStack_80.m_Matrix.col[0])[0] = AP_F4((to->m_contactFrame).m_Matrix.col[0])[0];
        AP_F4(MStack_80.m_Matrix.col[0])[1] = AP_F4((to->m_contactFrame).m_Matrix.col[0])[1];
        AP_F4(MStack_80.m_Matrix.col[0])[2] = AP_F4((to->m_contactFrame).m_Matrix.col[0])[2];
        AP_F4(MStack_80.m_Matrix.col[0])[3] = AP_F4((to->m_contactFrame).m_Matrix.col[0])[3];
        AP_F4(MStack_80.m_Matrix.col[1])[0] = AP_F4((to->m_contactFrame).m_Matrix.col[1])[0];
        AP_F4(MStack_80.m_Matrix.col[1])[1] = AP_F4((to->m_contactFrame).m_Matrix.col[1])[1];
        AP_F4(MStack_80.m_Matrix.col[1])[2] = AP_F4((to->m_contactFrame).m_Matrix.col[1])[2];
        AP_F4(MStack_80.m_Matrix.col[1])[3] = AP_F4((to->m_contactFrame).m_Matrix.col[1])[3];
        AP_F4(MStack_80.m_Matrix.col[2])[0] = AP_F4((to->m_contactFrame).m_Matrix.col[2])[0];
        AP_F4(MStack_80.m_Matrix.col[2])[1] = AP_F4((to->m_contactFrame).m_Matrix.col[2])[1];
        AP_F4(MStack_80.m_Matrix.col[2])[2] = AP_F4((to->m_contactFrame).m_Matrix.col[2])[2];
        AP_F4(MStack_80.m_Matrix.col[2])[3] = AP_F4((to->m_contactFrame).m_Matrix.col[2])[3];
        AP_F4(MStack_80.m_Matrix.col[3])[0] = AP_F4((to->m_contactFrame).m_Matrix.col[3])[0];
        AP_F4(MStack_80.m_Matrix.col[3])[1] = AP_F4((to->m_contactFrame).m_Matrix.col[3])[1];
        AP_F4(MStack_80.m_Matrix.col[3])[2] = AP_F4((to->m_contactFrame).m_Matrix.col[3])[2];
        AP_F4(MStack_80.m_Matrix.col[3])[3] = AP_F4((to->m_contactFrame).m_Matrix.col[3])[3];
      }
      bVar1 = true;
      AP_F4((frame__p->m_Matrix).col[0])[0] = AP_F4(MStack_80.m_Matrix.col[0])[0];
      AP_F4((frame__p->m_Matrix).col[0])[1] = AP_F4(MStack_80.m_Matrix.col[0])[1];
      AP_F4((frame__p->m_Matrix).col[0])[2] = AP_F4(MStack_80.m_Matrix.col[0])[2];
      AP_F4((frame__p->m_Matrix).col[0])[3] = AP_F4(MStack_80.m_Matrix.col[0])[3];
      AP_F4((frame__p->m_Matrix).col[3])[0] = AP_F4(MStack_80.m_Matrix.col[3])[0];
      AP_F4((frame__p->m_Matrix).col[3])[1] = AP_F4(MStack_80.m_Matrix.col[3])[1];
      AP_F4((frame__p->m_Matrix).col[3])[2] = AP_F4(MStack_80.m_Matrix.col[3])[2];
      AP_F4((frame__p->m_Matrix).col[3])[3] = AP_F4(MStack_80.m_Matrix.col[3])[3];
      AP_F4((frame__p->m_Matrix).col[1])[0] = AP_F4(MStack_80.m_Matrix.col[1])[0];
      AP_F4((frame__p->m_Matrix).col[1])[1] = AP_F4(MStack_80.m_Matrix.col[1])[1];
      AP_F4((frame__p->m_Matrix).col[1])[2] = AP_F4(MStack_80.m_Matrix.col[1])[2];
      AP_F4((frame__p->m_Matrix).col[1])[3] = AP_F4(MStack_80.m_Matrix.col[1])[3];
      AP_F4((frame__p->m_Matrix).col[2])[0] = AP_F4(MStack_80.m_Matrix.col[2])[0];
      AP_F4((frame__p->m_Matrix).col[2])[1] = AP_F4(MStack_80.m_Matrix.col[2])[1];
      AP_F4((frame__p->m_Matrix).col[2])[2] = AP_F4(MStack_80.m_Matrix.col[2])[2];
      AP_F4((frame__p->m_Matrix).col[2])[3] = AP_F4(MStack_80.m_Matrix.col[2])[3];
    }
  }
  return bVar1;
}

// 0x2db150 CCarHandling::GetAllWheelContactFrames
void CCarHandling::GetAllWheelContactFrames(struct MAm4 *frame, bool *valid, float fStepFraction, bool dointerp) {
	// locals in the PS2 build (incl. inlined callees):
	// float fStepFraction;
	// bool dointerp;
	// float frac;
	for (int i = 0; i < 8; i++) {
		MAreal drawFrac = this->UpdateDrawFraction();
		float frac = drawFrac + fStepFraction * 0.04f;
		HAwheel *to = this->m_handlingData.pwheel[i];
		bool ok = false;
		if (to != nullptr && to->ispresent == 1 && to->isdetached == 0 && to->surfaceType != -1) {
			MAm4 tmp;
			if (dointerp) {
				tmp = LinearInterpolate(this->m_handlingPrev.pPwheel[i]->m_contactFrame, to->m_contactFrame, frac, 1, 2);
			}
			else {
				tmp = to->m_contactFrame;
			}
			frame[i] = tmp;
			ok = true;
		}
		valid[i] = ok;
	}
}

// 0x2db2c0 CCarHandling::GetRPM
MAreal CCarHandling::GetRPM() {
  MAreal rPM;
  
  rPM = ((CEngineAndGearBox *)(&(this->m_handlingData).m_gearBox))->GetRPM();
  return rPM;
}

// 0x2db2e0 CCarHandling::GetEngineLoad
MAreal CCarHandling::GetEngineLoad() {
  MAreal engineLoad;
  
  engineLoad = ((CEngineAndGearBox *)(&(this->m_handlingData).m_gearBox))->GetEngineLoad();
  return engineLoad;
}

// 0x2db300 CCarHandling::IsEngineRunning
bool CCarHandling::IsEngineRunning() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *pParams;
  cVehicleProperties *pParams;
  MAreal rPM;
  
  pParams = this->GetHandlingProperties();
  rPM = (this)->GetRPM();
  return BITCAST(float,pParams->m_TweakVals[0x28].data) * 0.2f < rPM;
}

// 0x2db370 CCarHandling::GetSurfaceUnderWheel
int32 CCarHandling::GetSurfaceUnderWheel(eWheelIndex wheel) {
  HAwheel *pHVar1;
  
  if (((((this->m_piSpecification).m_pPointer)->m_bWheelIsValid[wheel] != 0) && (pHVar1 = (this->m_handlingData).pwheel[wheel], pHVar1 != nullptr)) && (0.0001f < pHVar1->susCompression)) {
    return pHVar1->surfaceType;
  }
  return -1;
}

// 0x2db3d0 CCarHandling::ProcessPad
void CCarHandling::ProcessPad() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *pHparams;
  cVehicleProperties *pHparams;
  bool bVar2;
  float fBurnout;
  
  pHparams = this->GetHandlingProperties();
  fBurnout = this->m_fBurnout;
  bVar2 = false;
  (this->m_handlingData).fwheelspin = fBurnout;
  if ((0.0f < fBurnout) && ((this->m_handlingData).speed < BITCAST(float,pHparams->m_TweakVals[0x15].data))) {
    bVar2 = true;
  }
  (this->m_handlingData).m_burnOutInput = bVar2;
  return;
}

// 0x2db430 CCarHandling::GetUninterpolatedMatrix
struct MAm4 CCarHandling::GetUninterpolatedMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  pfVar1 = (float *)phObjectTransform((PHbaseObj *)(this->m_handlingData).body);
  fVar2 = pfVar1[1];
  fVar3 = pfVar1[2];
  fVar4 = pfVar1[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], *pfVar1, fVar2, fVar3, fVar4);
  fVar2 = pfVar1[5];
  fVar3 = pfVar1[6];
  fVar4 = pfVar1[7];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], pfVar1[4], fVar2, fVar3, fVar4);
  fVar2 = pfVar1[9];
  fVar3 = pfVar1[10];
  fVar4 = pfVar1[0xb];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], pfVar1[8], fVar2, fVar3, fVar4);
  fVar2 = pfVar1[0xd];
  fVar3 = pfVar1[0xe];
  fVar4 = pfVar1[0xf];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], pfVar1[0xc], fVar2, fVar3, fVar4);
  return __ret;
}

// 0x2db480 CCarHandling::TimeToUpdate
bool CCarHandling::TimeToUpdate() {
  float fVar1;
  
  fVar1 = this->m_fTimeSinceLastUpdate + 0.008333334f;
  this->m_fTimeSinceLastUpdate = fVar1;
  if (0.04f < fVar1) {
    this->m_fTimeSinceLastUpdate = fVar1 - 0.04f;
    return true;
  }
  return false;
}

// 0x2db4c8 CCarHandling::UpdateDrawFraction
MAreal CCarHandling::UpdateDrawFraction() {
  return this->m_fTimeSinceLastUpdate * 25.0f;
}

// 0x2db4e0 CCarHandling::TimeToUpdateSFX
bool CCarHandling::TimeToUpdateSFX() {
  float fVar1;
  
  fVar1 = this->m_fTimeSinceLastSFXUpdate + 0.008333334f;
  this->m_fTimeSinceLastSFXUpdate = fVar1;
  if (0.016666668f < fVar1) {
    this->m_fTimeSinceLastSFXUpdate = fVar1 - 0.016666668f;
    return true;
  }
  return false;
}

// 0x2db528 CCarHandling::DonateWheelSuspensionCompressions
void CCarHandling::DonateWheelSuspensionCompressions(float *alms, struct MAv4 *norms, int *surfs) {
	this->m_bThankyougodblessyousir = true;
	for (int i = 0; i < 8; i++) {
		this->m_SusSupplied[i] = alms[i];
		this->m_SusNSupplied[i] = norms[i];
		this->m_SusSurfSupplied[i] = surfs[i];
	}
}

// 0x2db580 CCarHandling::FrontWheelsOnGround
bool CCarHandling::FrontWheelsOnGround() {
  bool bVar1;
  HAwheel *pHVar2;
  
  pHVar2 = (this->m_handlingData).pwheel[0];
  if (pHVar2 == nullptr) {
    pHVar2 = (this->m_handlingData).pwheel[2];
  }
  else {
    if (pHVar2->ispresent != 0) {
      if (pHVar2->susCompression <= 0.001f) {
        return false;
      }
      return true;
    }
    pHVar2 = (this->m_handlingData).pwheel[2];
  }
  bVar1 = false;
  if (((pHVar2 != nullptr) && (bVar1 = false, pHVar2->ispresent != 0)) && (bVar1 = true, pHVar2->susCompression <= 0.001f)) {
    bVar1 = false;
  }
  return bVar1;
}

// 0x2db620 CCarHandling::IsImmobilised
bool CCarHandling::IsImmobilised() {
  if (5.0f < this->m_GoingNowhereFastTime) {
    return true;
  }
  if (7.5f < this->m_HeadOverHeelsTime) {
    return true;
  }
  return (this->m_handlingData).m_sunk != false;
}

// 0x2db678 CCarHandling::MakeStatic
bool CCarHandling::MakeStatic() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	// bool bOKToMakeStatic;
  IVehicle *pIVar1;
  OBobject *pObj;
  bool bOKToMakeStatic;
  PHmulti *pPVar5;
  
  bOKToMakeStatic = true;
  pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  pObj = (this->m_handlingData).body;
  if ((pIVar1 != (IVehicle *)0x0) && (pPVar5 = (pIVar1)->GetMulti(), pPVar5 != (PHmulti *)0x0)) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    bOKToMakeStatic = (pIVar1)->DissolveMulti(false);
  }
  if (bOKToMakeStatic != false) {
    (this->m_handlingData).wheelSpeedF = 0.0f;
    (this->m_handlingData).wheelSpeedR = 0.0f;
    (this->m_handlingData).speed = 0.0f;
    phObjectMakeStatic(pObj);
    this->m_PhysicsState = (ePhysicsState)(eStatic);
  }
  return bOKToMakeStatic;
}

// 0x2db718 CCarHandling::MakeInfiniteMass
bool CCarHandling::MakeInfiniteMass() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	// bool bOKToMakeHackHeavy;
  IVehicle *pIVar1;
  OBobject *pObj;
  bool bOKToMakeHackHeavy;
  PHmulti *pPVar5;
  
  bOKToMakeHackHeavy = true;
  pIVar1 = (this->m_piVehicleInternal).m_pPointer;
  pObj = (this->m_handlingData).body;
  if ((pIVar1 != nullptr) && (pPVar5 = (pIVar1)->GetMulti(), pPVar5 != nullptr)) {
    pIVar1 = (this->m_piVehicleInternal).m_pPointer;
    bOKToMakeHackHeavy = (pIVar1)->DissolveMulti(false);
  }
  if (bOKToMakeHackHeavy != false) {
    phObjectMakeHackHeavyCar(pObj);
    this->m_PhysicsState = eMobileInfiniteMass;
  }
  return bOKToMakeHackHeavy;
}

// 0x2db7b0 sSedatePhysicsObject::IsMoving
bool sSedatePhysicsObject::IsMoving(MAv4ref pos, MAv4ref axis) {
	// locals in the PS2 build (incl. inlined callees):
	// bool ret;
	// struct MAv4 &rhs;
	// MAreal result;
  bool bVar1;
  bool bVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar3 = AP_F4(pos.m_Vector)[0] - AP_F4((this->refpos).m_Vector)[0];
  fVar4 = AP_F4(pos.m_Vector)[1] - AP_F4((this->refpos).m_Vector)[1];
  fVar5 = AP_F4(pos.m_Vector)[2] - AP_F4((this->refpos).m_Vector)[2];
  fVar6 = AP_F4(pos.m_Vector)[3] - AP_F4((this->refpos).m_Vector)[3];
  bVar1 = 0.010000001f < fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6;
  if (bVar1) {
    *&(this->refpos).m_Vector = pos.m_Vector;
    fVar3 = AP_F4((this->refaxis).m_Vector)[0];
    fVar4 = AP_F4((this->refaxis).m_Vector)[1];
    fVar5 = AP_F4((this->refaxis).m_Vector)[2];
    fVar6 = AP_F4((this->refaxis).m_Vector)[3];
  }
  else {
    fVar3 = AP_F4((this->refaxis).m_Vector)[0];
    fVar4 = AP_F4((this->refaxis).m_Vector)[1];
    fVar5 = AP_F4((this->refaxis).m_Vector)[2];
    fVar6 = AP_F4((this->refaxis).m_Vector)[3];
  }
  bVar2 = fVar3 * AP_F4(axis.m_Vector)[0] + fVar4 * AP_F4(axis.m_Vector)[1] + fVar5 * AP_F4(axis.m_Vector)[2] +
          fVar6 * AP_F4(axis.m_Vector)[3] < 0.986f;
  if (bVar2) {
    *&(this->refaxis).m_Vector = axis.m_Vector;
  }
  return bVar2 || bVar1;
}

// 0x3d1478 CCarHandling::GetLodHint
ELodHint CCarHandling::GetLodHint() {
  return ELodHint_Whatever;
}

// 0x3d1480 CCarHandling::SetLodHint
void CCarHandling::SetLodHint(ELodHint eLodHint) {
  if ((eLodHint == ELodHint_DontDraw) || (eLodHint == ELodHint_DrawShadowOnly)) {
    ((CCarHandling__sEngineExhaustFX *)(&this->m_ExFX))->Stop();
  }
  return;
}

// 0x3d14b0 CCarHandling::GetReplaySnapshotSizeAndAlignment
struct SSizeAndAlignment CCarHandling::GetReplaySnapshotSizeAndAlignment() {
	SSizeAndAlignment result;
	result.nSize = 0x60; // PS2 sizeof(sCarReplaySnapshotData)
	result.nAlignment = 0x10;
	return result;
}

// 0x3d14c8 CCarHandling::SaveReplaySnapshot
void CCarHandling::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCarReplaySnapshotData *pData;
	// int i;
	sCarReplaySnapshotData *pData = (sCarReplaySnapshotData *)pBuffer;
	pData->physics.Get(this->m_handlingData.body);
	for (int i = 0; i < 8; i++) {
		HAwheel *wheel = this->m_handlingData.pwheel[i];
		if (wheel == nullptr) pData->wheels[i].suspension = 0.0f;
		else pData->wheels[i].suspension = wheel->susCompression;
	}
}

// 0x3d1530 CCarHandling::RestoreReplaySnapshot
void CCarHandling::RestoreReplaySnapshot(void *pBuffer1, void *pBuffer2, float frac) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCarReplaySnapshotData interm;
	// struct sCarReplaySnapshotData *pData;
	// struct sCarReplaySnapshotData &data1;
	// struct sCarReplaySnapshotData &data2;
	// float frac;
	// float ifrac;
	// PHobject *pObj;
	sCarReplaySnapshotData interm;
	memset(&interm, 0, sizeof(interm));
	for (int i = 0; i < 8; i++) interm.wheels[i].suspension = 0.0f;
	sCarReplaySnapshotData *pData;
	if (pBuffer2 == nullptr) {
		pData = (sCarReplaySnapshotData *)pBuffer1;
	}
	else {
		sCarReplaySnapshotData &data1 = *(sCarReplaySnapshotData *)pBuffer1;
		sCarReplaySnapshotData &data2 = *(sCarReplaySnapshotData *)pBuffer2;
		interm.physics.LinearInterpolate(data1.physics, data2.physics, frac);
		float ifrac = 1.0f - frac;
		for (int i = 0; i < 8; i++) {
			// PS2 quirk: both terms are scaled by (1 - frac)
			interm.wheels[i].suspension = data1.wheels[i].suspension * ifrac + data2.wheels[i].suspension * ifrac;
		}
		pData = &interm;
	}
	PHobject *pObj = this->m_handlingData.body;
	phObjectPositionAndOrientationSet((PHbaseObj *)pObj, &pData->physics.position, &pData->physics.orientation);
	phObjectVelocitySet(pObj, &pData->physics.velocity);
	phObjectAngularMomentumSet(pObj, &pData->physics.AM);
	for (int i = 0; i < 8; i++) {
		HAwheel *wheel = this->m_handlingData.pwheel[i];
		if (wheel != nullptr) wheel->susCompression = pData->wheels[i].suspension;
	}
}

// 0x3d1680 CCarHandling::ApplyPhysicsState
void CCarHandling::ApplyPhysicsState(struct IOverridePhysics__cMaskedSnapshot *pState) {
  bool bVar1;
  float fVar2;
  
  this->m_Boredom = 0.0f;
  this->GoToSleep(false);
  pState->Apply((this->m_handlingData).body);
  bVar1 = pState->UseSteer();
  if (bVar1) {
    fVar2 = pState->GetSteer();
    (this->m_handlingData).wheelAngle = fVar2 * 651.8986f;
  }
  bVar1 = pState->UseFWSpeed();
  if (bVar1) {
    fVar2 = pState->GetFWSpeed();
    (this->m_handlingData).wheelSpeedF = fVar2;
  }
  bVar1 = pState->UseRWSpeed();
  if (bVar1) {
    fVar2 = pState->GetRWSpeed();
    (this->m_handlingData).wheelSpeedR = fVar2;
  }
  bVar1 = pState->ShortHop();
  this->NotifyTeleport(bVar1);
  return;
}

// 0x3d1740 CCarHandling::SetVehicle
void CCarHandling::SetVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
  (this->m_piVehicleInternal).m_pPointer = piVehicle.m_pPointer;
  return;
}

// 0x3d1748 CCarHandling::UnSetVehicle
void CCarHandling::UnSetVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	this->m_piVehicleInternal.m_pPointer = nullptr;
	CAutoPtr_ISFXServer_int_ piMgr;
	piMgr.m_pPointer = (ISFXServer *)_7hamster_g_aSingletons[0x6c];
	for (unsigned int i = 0; i < 8; i++) {
		this->m_WSFX[i].Shutdown(piMgr);
	}
	this->m_ExFX.Shutdown(piMgr);
}

// 0x3d17c0 CCarHandling::MsgBikeGetOn
void CCarHandling::MsgBikeGetOn(bool fromLeft, float duration) {
  return;
}

// 0x3d17c8 CCarHandling::MsgBikeGetOff
void CCarHandling::MsgBikeGetOff(bool fromLeft, float duration) {
  return;
}

// 0x3d17d0 CCarHandling::MsgBikePickUp
void CCarHandling::MsgBikePickUp(bool fromLeft, float duration) {
  return;
}

// 0x3d17d8 CCarHandling::MsgBikeSetLeanSide
void CCarHandling::MsgBikeSetLeanSide(bool left, float duration) {
  return;
}

// 0x3d17e0 CCarHandling::MsgBikeRiderBailed
void CCarHandling::MsgBikeRiderBailed() {
  return;
}

// 0x3d17e8 CCarHandling::MsgDriverInVehicle
void CCarHandling::MsgDriverInVehicle(bool inVehicle) {
  (this->m_handlingData).m_hasDriver = inVehicle;
  (this->m_handlingData).m_hasEverHadDriver =
       (this->m_handlingData).m_hasEverHadDriver != false || inVehicle;
  if (inVehicle) {
    ((CEngineAndGearBox *)(&(this->m_handlingData).m_gearBox))->Reset();
    this->GoToSleep(false);
    this->m_Boredom = 0.0f;
  }
  return;
}

// 0x3d1840 CCarHandling::MsgEngineOnAlready
void CCarHandling::MsgEngineOnAlready() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 forwardVel;
	// uint justincase;
	// MAreal result;
	// struct MAv3 dummy;
  bool isEngineRunning;
  int justincase;
  MAv3 forwardVel;
  
  justincase = 5;
  phObjectGetVelocity((this->m_handlingData).body,&forwardVel);
  do {
    ((CEngineAndGearBox *)(&(this->m_handlingData).m_gearBox))->Step(SQRT(AP_F4(forwardVel.m_Vector)[0] * AP_F4(forwardVel.m_Vector)[0] + AP_F4(forwardVel.m_Vector)[1] * AP_F4(forwardVel.m_Vector)[1] + AP_F4(forwardVel.m_Vector)[2] * AP_F4(forwardVel.m_Vector)[2]), 0.5f, false, false, true);
    isEngineRunning = this->IsEngineRunning();
    justincase = justincase + -1;
    if (isEngineRunning) {
      return;
    }
  } while (justincase != 0);
  return;
}

// 0x3d18d0 CCarHandling::ResetWheels
void CCarHandling::ResetWheels() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// uint128_t t2;
	// uint128_t t1;
	for (unsigned int i = 0; i < 8; i++) {
		if (this->m_handlingData.pwheel[i] == nullptr) continue;
		this->m_handlingData.pwheel[i]->Reset();
		sPWheel *pw = this->m_handlingPrev.pPwheel[i];
		// identity contact frame (VU0 vmr32 rotations of vf0)
		AP_SET4(pw->m_contactFrame.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(pw->m_contactFrame.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(pw->m_contactFrame.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		AP_SET4(pw->m_contactFrame.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(pw->m_pointVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		pw->skiddingVelocity = 0.0f;
		pw->suscompress = 0.0f;
		pw->skiddingAmount = 0.0f;
		IVehicleSpecification *spec = this->m_piSpecification.m_pPointer;
		float rest = BITCAST(float, spec->m_HandlingMagicVals.m_TweakVals[0x19].data) * BITCAST(float, spec->m_HandlingMagicVals.m_TweakVals[3].data);
		this->m_handlingPrev.pPwheel[i]->suscompress = rest;
		this->m_handlingData.pwheel[i]->susCompression = rest;
	}
}

// 0x3d19c8 CCarHandling::Teleport
void CCarHandling::Teleport(struct MAv4 position, struct MAq orientation, struct MAv4 velocity) {
  MAv3 MStack_40;
  MAv3 MStack_30;
  MAq MStack_20;
  
  AP_COPY4(MStack_40.m_Vector, velocity.m_Vector);
  AP_COPY4(MStack_20.m_Quaternion, orientation.m_Quaternion);
  AP_COPY4(MStack_30.m_Vector, position.m_Vector);
  phObjectVelocitySet((this->m_handlingData).body,&MStack_40);
  phObjectPositionAndOrientationSet((PHbaseObj *)(this->m_handlingData).body,&MStack_30,&MStack_20);
  (this)->NotifyTeleport(false);
  return;
}

// 0x3d1a28 CCarHandling::NotifyTeleport
void CCarHandling::NotifyTeleport(bool shorthop) {
  MAm4 MStack_50;
  
  if (!shorthop) {
    MStack_50 = this->GetUninterpolatedMatrix();
    AP_SET4((this->m_m4PreviousMatrix).m_Matrix.col[0], AP_F4(MStack_50.m_Matrix.col[0])[0], AP_F4(MStack_50.m_Matrix.col[0])[1], AP_F4(MStack_50.m_Matrix.col[0])[2], AP_F4(MStack_50.m_Matrix.col[0])[3]);
    AP_SET4((this->m_m4PreviousMatrix).m_Matrix.col[3], AP_F4(MStack_50.m_Matrix.col[3])[0], AP_F4(MStack_50.m_Matrix.col[3])[1], AP_F4(MStack_50.m_Matrix.col[3])[2], AP_F4(MStack_50.m_Matrix.col[3])[3]);
    AP_SET4((this->m_m4PreviousMatrix).m_Matrix.col[1], AP_F4(MStack_50.m_Matrix.col[1])[0], AP_F4(MStack_50.m_Matrix.col[1])[1], AP_F4(MStack_50.m_Matrix.col[1])[2], AP_F4(MStack_50.m_Matrix.col[1])[3]);
    AP_SET4((this->m_m4PreviousMatrix).m_Matrix.col[2], AP_F4(MStack_50.m_Matrix.col[2])[0], AP_F4(MStack_50.m_Matrix.col[2])[1], AP_F4(MStack_50.m_Matrix.col[2])[2], AP_F4(MStack_50.m_Matrix.col[2])[3]);
  }
  return;
}

// 0x3d1a78 CCarHandling::GetCreationDataVersion
uint32 CCarHandling::GetCreationDataVersion() {
  return 1;
}

// 0x3d1a80 CCarHandling::GetPhysicsState
ePhysicsState CCarHandling::GetPhysicsState() {
  return this->m_PhysicsState;
}

// 0x3d1a88 CCarHandling::GetWheelAngle
MAreal CCarHandling::GetWheelAngle() {
  return (this->m_handlingData).wheelAngle * 0.0015339808f;
}

// 0x3d1aa0 CCarHandling::IsStopped
bool CCarHandling::IsStopped() {
  MAreal speed;
  
  speed = (this)->GetSpeed();
  return ABS(speed) < 0.1f;
}

// 0x3d1af0 CCarHandling::BikeGetState
eBikeState CCarHandling::BikeGetState() {
  return eBikeError;
}

// 0x3d1af8 CCarHandling::BikeGetMovementState
eBikeMovementState CCarHandling::BikeGetMovementState() {
  return eBikeError2;
}

// 0x3d1b00 CCarHandling::GetBikeRiderData
bool CCarHandling::GetBikeRiderData(struct sBikeRiderData &unused0) {
	auto *param_2 = &unused0;
  return false;
}

// 0x3d1b08 CCarHandling::ActivateDirectPositioningWithSuspensionMode
void CCarHandling::ActivateDirectPositioningWithSuspensionMode(bool y) {
  this->m_bDPWS = y;
  return;
}

// 0x3d1b10 CCarHandling::IsLeftDoorOpen
bool CCarHandling::IsLeftDoorOpen() {
  return false;
}

// 0x3d1b18 CCarHandling::IsRightDoorOpen
bool CCarHandling::IsRightDoorOpen() {
  return false;
}

// 0x3d1b20 CCarHandling::IsBraking
bool CCarHandling::IsBraking() {
  bool bVar1;
  MAreal speed;
  
  bVar1 = false;
  if ((this->m_handlingData).m_thrustInput2 < 0.0f) {
    speed = (this)->GetSpeed();
    if (speed <= 0.0f) {
      bVar1 = this->FrontWheelsOnGround();
      if (bVar1) {
        return false;
      }
      bVar1 = true;
    }
    else {
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x3d1bb0 CCarHandling::IsReversing
bool CCarHandling::IsReversing() {
  eVehiclePriority eVar1;
  bool bVar2;
  bool frontWheelsOnGround;
  bool bVar4;
  MAreal speed;
  
  bVar4 = false;
  speed = (this)->GetSpeed();
  bVar2 = false;
  if ((speed < 0.0f) && (((this->m_handlingData).m_thrustInput2 < 0.0f || (bVar2 = false, this->m_bReversing != false))) ) {
    frontWheelsOnGround = this->FrontWheelsOnGround();
    bVar2 = true;
    if (!frontWheelsOnGround) {
      bVar2 = false;
    }
  }
  if (bVar2) {
    if (this->m_ReversingTime < _12CCarHandling_m_fREVERSING_GRACE_TIME) {
      return false;
    }
    eVar1 = (this->m_handlingData).mypri;
    if ((uint)eVar1 < 3 && eVar1 != eVehicleControlHighestPriority) {
      if (0.5f < this->m_BrakeToReverseDelay) {
        return false;
      }
      bVar4 = true;
    }
    else {
      bVar4 = true;
    }
  }
  return bVar4;
}

// 0x3d1cb0 CCarHandling::IsSunk
bool CCarHandling::IsSunk() {
  return (this->m_handlingData).m_sunk;
}

// 0x3d1cb8 CCarHandling::GetPhysicsObject
PHobject *CCarHandling::GetPhysicsObject() {
  return (this->m_handlingData).body;
}

// 0x3d1cc0 CCarHandling::UseAIOverrideHandling
void CCarHandling::UseAIOverrideHandling(eCheatSettings setting) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal RSC;
	// struct HAwheel *pwheel;
	if (this->m_TrainingWheels == setting) return;
	this->m_TrainingWheels = setting;
	this->m_handlingData.bcheat = setting != eNone;
	this->UpdatePhysicsValues();
	cVehicleProperties *pParams = this->GetHandlingProperties();
	MAreal RSC = GetRestSuspensionCompression(pParams);
	for (int i = 0; i < 8; i++) {
		HAwheel *pwheel = this->m_handlingData.pwheel[i];
		if (pwheel != nullptr) {
			pwheel->susCompression = RSC;
			this->m_handlingPrev.pPwheel[i]->suscompress = RSC;
		}
	}
}

// 0x3d1d40 CCarHandling::UseRecordedVehiclePhysics
void CCarHandling::UseRecordedVehiclePhysics(bool onoff) {
  return;
}

// 0x3d1d48 CCarHandling::SetEngineTweak
void CCarHandling::SetEngineTweak(float f) {
  (this->m_handlingData).EngineTweak = f;
  return;
}

// 0x3d1d50 CCarHandling::SetTractionTweak
void CCarHandling::SetTractionTweak(float f) {
  (this->m_handlingData).TractionTweak = f;
  return;
}

// 0x3d1d58 CCarHandling::GetUpdateFraction
float CCarHandling::GetUpdateFraction() {
  MAreal updateDrawFraction;
  
  updateDrawFraction = this->UpdateDrawFraction();
  return updateDrawFraction;
}

// 0x3d1d78 CCarHandling::GetUpdateRate
float CCarHandling::GetUpdateRate() {
  return 0.008333334f / _12CCarHandling_m_fUpdateInterval;
}

// 0x3d1d98 CCarHandling::ActivateCollisionClamp
void CCarHandling::ActivateCollisionClamp() {
  (this->m_handlingData).bcollisionclamp = true;
  return;
}

// 0x3d1da8 CCarHandling::IsOverWater
bool CCarHandling::IsOverWater() {
  return this->m_bOverWater;
}

// 0x3d1dc0 CCarHandling::UpdatePhysicsValues
void CCarHandling::UpdatePhysicsValues() {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *pParams;
	// struct MAv3 massTensor;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	IVehicle *veh = this->m_piVehicleInternal.m_pPointer;
	if (veh != nullptr && veh->GetMulti() != nullptr) {
		if (!this->m_piVehicleInternal.m_pPointer->DissolveMulti(false)) return;
	}
	cVehicleProperties *pParams = this->GetHandlingProperties();
	float scale = BITCAST(float, pParams->m_TweakVals[0x1a].data);
	MAv3 massTensor;
	// asm 0x3d1e38-0x3d1e64: vf1 = qmtc2 of $5 after mfc1 (scale) replaced only its low 64 bits; its upper
	// 64 bits still hold pextlw lanes 2-3 = {sext(T[0xf]) hi word, sext(T[0x10]) hi word}. vmulx.xyz keeps
	// vf1.w, so the stored w is the sign word of T[0x10]: 0xffffffff if its bit 31 is set, else 0.
	uint32 wBits = (uint32)((int32)pParams->m_TweakVals[0x10].data >> 31);
	AP_SET4(massTensor.m_Vector,
		BITCAST(float, pParams->m_TweakVals[0xf].data) * scale,
		BITCAST(float, pParams->m_TweakVals[0x10].data) * scale,
		BITCAST(float, pParams->m_TweakVals[0x11].data) * scale,
		BITCAST(float, wBits));
	phObjectMassSet(this->m_handlingData.body, BITCAST(float, pParams->m_TweakVals[0].data));
	phObjectMassTensorSet(this->m_handlingData.body, &massTensor);
}

// 0x3d1e90 CCarHandling::Draw
void CCarHandling::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAm4 &m4VehicleMatrix) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 LV;
	// uint i;
	// struct HAwheel *pwheel;
	// struct sPWheel *pPwheel;
	// struct MAv4 skpos;
	// MAreal dummy;
	// eWheelIndex i;
	// struct MAv4 result;
	// struct STerrainInformation *pResult;
	// MAreal x;
	// MAreal y;
	// CVSfxSparks *pSparks;
	// struct MAv4 sppos;
	// struct MAv4 dir;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	if (this->m_piVehicleInternal.m_pPointer == nullptr) return;
	const MAm4 &m = m4VehicleMatrix;
	const float *c0 = AP_F4(m.m_Matrix.col[0]);
	const float *c1 = AP_F4(m.m_Matrix.col[1]);
	const float *c2 = AP_F4(m.m_Matrix.col[2]);
	const float *c3 = AP_F4(m.m_Matrix.col[3]);
	for (unsigned int i = 0; i < 8; i++) {
		HAwheel *w = this->m_handlingData.pwheel[i];
		if (w == nullptr) continue;
		sPWheel *pw = this->m_handlingPrev.pPwheel[i];
		if (pw == nullptr) continue;
		if (!w->ispresent) continue;
		CVSkidmark *skid = this->m_WSFX[i].pWheelSkids;
		if (skid == nullptr) continue;
		if (w->susCompression <= 0.001f || w->surfaceType == -1) {
			skid->StopMarking(true);
			continue;
		}
		const float *fc1 = AP_F4(w->m_contactFrame.m_Matrix.col[1]);
		const float *fc2 = AP_F4(w->m_contactFrame.m_Matrix.col[2]);
		float normal[4];
		for (int k = 0; k < 3; k++) normal[k] = 0.0f + (0.0f - fc2[k]);
		normal[3] = 0.0f;
		float up[4];
		for (int k = 0; k < 3; k++) up[k] = 0.0f + fc1[k];
		up[3] = 0.0f;
		float width = this->m_piSpecification.m_pPointer->m_WheelWidth[i];
		float side[4];
		for (int k = 0; k < 4; k++) side[k] = (c0[k] * -1.0f) * width;
		MAv4 contact = this->m_piVehicleInternal.m_pPointer->GetWheelContactPosition((eWheelIndex)i);
		float rh = this->m_handlingData.RHdiff;
		float prevC = pw->suscompress - rh;
		float curC = w->susCompression - rh;
		float frac = this->UpdateDrawFraction();
		float comp = curC * frac + prevC * (1.0f - frac);
		cVehicleProperties *pProps = this->GetHandlingProperties();
		MAreal adj = CVehicleSpecification::GetAdjustedSuspensionCompression(comp, EFactoryType_Car_Handling, pProps, true);
		float *p = AP_F4(contact.m_Vector);
		p[1] = p[1] + adj;
		float pos[4];
		for (int k = 0; k < 4; k++) pos[k] = c0[k] * p[0] + c1[k] * p[1] + c2[k] * p[2] + c3[k] * p[3];
		bool isLeft = (i == eWheelBL || i == eWheelML || i == eWheelFL || i == eWheelML2);
		if (!isLeft) {
			side[0] = 0.0f - side[0];
			side[1] = 0.0f - side[1];
			side[2] = 0.0f - side[2];
			side[3] = (1.0f - side[3]) - 1.0f;
		}
		MAv4 skpos;
		float *sk = AP_F4(skpos.m_Vector);
		for (int k = 0; k < 4; k++) sk[k] = pos[k] + side[k];
		if (0.97f <= c1[1]) {
			STerrainInformation *pResult = nullptr;
			((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(skpos, pResult);
			sk[1] = ps2_maxf(pResult->fHeight, sk[1]);
		}
		else {
			for (int k = 0; k < 4; k++) sk[k] = sk[k] + c1[k] * 0.03f;
		}
		MAv4 vnormal;
		MAv4 vup;
		float *vn = AP_F4(vnormal.m_Vector);
		float *vu = AP_F4(vup.m_Vector);
		for (int k = 0; k < 3; k++) {
			vn[k] = normal[k] * 1.0f;
			vu[k] = up[k] * 1.0f;
		}
		vn[3] = 0.0f;
		vu[3] = 0.0f;
		skid->Step(skpos, vnormal, vup, w->m_pointVelocity);
	}
	IVehicle *veh = this->m_piVehicleInternal.m_pPointer;
	if (((ILodHint *)veh)->GetLodHint() == ELodHint_DrawTimeUpdatesOnly) return;
	MAv3 LV;
	memset(&LV, 0, sizeof(LV));
	phObjectGetVelocity(this->m_handlingData.body, &LV);
	const float *lv = AP_F4(LV.m_Vector);
	for (unsigned int i = 0; i < 8; i++) {
		HAwheel *w = this->m_handlingData.pwheel[i];
		if (w == nullptr) continue;
		sPWheel *pw = this->m_handlingPrev.pPwheel[i];
		if (pw == nullptr) continue;
		if (!this->m_WSFX[i].bKickSparks) continue;
		this->m_WSFX[i].bKickSparks = false;
		CVSfxSparks *sparks = ((CISFXServer *)_7hamster_g_aSingletons[0x6c])->GetSparksFX();
		if (sparks == nullptr) continue;
		MAv4 sppos = this->m_piVehicleInternal.m_pPointer->GetWheelContactPosition((eWheelIndex)i);
		float rh = this->m_handlingData.RHdiff;
		float curC = w->susCompression - rh;
		float prevC = pw->suscompress - rh;
		float frac = this->UpdateDrawFraction();
		float comp = curC * frac + prevC * (1.0f - frac);
		cVehicleProperties *pProps = this->GetHandlingProperties();
		MAreal adj = CVehicleSpecification::GetAdjustedSuspensionCompression(comp, EFactoryType_Car_Handling, pProps, true);
		float *sp = AP_F4(sppos.m_Vector);
		sp[1] = sp[1] + adj;
		float base[4];
		for (int k = 0; k < 3; k++) base[k] = (lv[k] * -0.0625f) * 1.0f;
		base[3] = 0.0f;
		float pos[4];
		for (int k = 0; k < 4; k++) pos[k] = c0[k] * sp[0] + c1[k] * sp[1] + c2[k] * sp[2] + c3[k] * sp[3];
		for (int k = 0; k < 4; k++) sp[k] = pos[k];
		bool isLeft = (i == eWheelBL || i == eWheelML || i == eWheelFL || i == eWheelML2);
		float sign = isLeft ? 1.0f : -1.0f;
		float dir[4];
		for (int k = 0; k < 4; k++) dir[k] = base[k] + c0[k] * sign;
		dir[3] = 0.0f;
		dir[1] = dir[1] + 2.0f;
		float lsq = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2] + dir[3] * dir[3];
		if (lsq < BITCAST(float, 0x2edbe6feu)) {
			dir[0] = 0.0f;
			dir[1] = 1.0f;
			dir[2] = 0.0f;
			dir[3] = 0.0f;
		}
		else {
			float q = 1.0f / sqrtf(lsq); // VU0 vrsqrt
			for (int k = 0; k < 4; k++) dir[k] = dir[k] * q;
		}
		((CSfxSparks *)sparks)->Scrape(sp[0], sp[1] + 0.15f, sp[2], dir[0], fabsf(dir[1]), dir[2], 1.0f);
	}
}

// 0x3d25b8 CCarHandling::CCarHandling
CCarHandling::CCarHandling() {
  int iVar1;
  CCarHandling__sWheelSFX *psVar2;

  for (iVar1 = 6; iVar1 != -1; iVar1 = iVar1 + -1) {
  }
  ((CCarHandling__sEngineExhaustFX *)(&this->m_ExFX))->Reset();
  iVar1 = 7;
  psVar2 = this->m_WSFX;
  do {
    psVar2->pWheelSmoke = nullptr;
    iVar1 = iVar1 + -1;
    psVar2->pWheelSkids = nullptr;
    psVar2->pWheelDust = nullptr;
    psVar2->pLeaves = nullptr;
    psVar2->bKickSparks = false;
    psVar2 = psVar2 + 1;
  } while (iVar1 != -1);
}

// 0x3d2680 CCarHandling::sEngineExhaustFX::Stop
void CCarHandling__sEngineExhaustFX::Stop() {
	for (int k = 0; k < 4; k++) {
		if (this->pExhaustSmoke[k] != nullptr) this->pExhaustSmoke[k]->m_Smoke->m_bEmitterIsEmitting = false;
	}
}

// 0x3d26b0 CCarHandling::sEngineExhaustFX::Shutdown
void CCarHandling__sEngineExhaustFX::Shutdown(struct CAutoPtr_ISFXServer_int_ piMgr) {
  CCarHandling__sEngineExhaustFX *this_l = this;
  CVSfxExhaustSmoke **ppCVar1;
  CCarHandling__sEngineExhaustFX *psVar2;
  
  psVar2 = this_l + 1;
  ppCVar1 = this_l->pExhaustSmoke;
  do {
    if (*ppCVar1 != (CVSfxExhaustSmoke *)0x0) {
      ((CISFXServer *)((CISFXServer *)piMgr.m_pPointer))->CISFXServer::ReleaseExhaustSmokeFX((this_l->pExhaustSmoke)[0]);
    }
    this_l = ((CCarHandling__sEngineExhaustFX *)&this_l->pExhaustSmoke[1]);
    ppCVar1 = ppCVar1 + 1;
  } while (this_l < psVar2);
  return;
}

// 0x3d2718 CCarHandling::sWheelSFX::Shutdown
void CCarHandling__sWheelSFX::Shutdown(struct CAutoPtr_ISFXServer_int_ piMgr) {
  if (this->pWheelSmoke != (CVSfxWheelSmoke *)0x0) {
    ((CISFXServer *)((CISFXServer *)piMgr.m_pPointer))->CISFXServer::ReleaseWheelSmokeFX(this->pWheelSmoke);
  }
  if (this->pWheelDust != (CVSfxDust *)0x0) {
    ((CISFXServer *)((CISFXServer *)piMgr.m_pPointer))->CISFXServer::ReleaseDustFX(this->pWheelDust);
  }
  if (this->pWheelSkids != (CVSkidmark *)0x0) {
    ((CISFXServer *)((CISFXServer *)piMgr.m_pPointer))->CISFXServer::ReleaseSkidmarkFX(this->pWheelSkids);
  }
  if (this->pLeaves != (CSfxLeaves *)0x0) {
    ((CISFXServer *)((CISFXServer *)piMgr.m_pPointer))->CISFXServer::ReleaseLeavesFX(this->pLeaves);
  }
  return;
}

// 0x3d28a0 CCarHandling::sEngineExhaustFX::Reset
void CCarHandling__sEngineExhaustFX::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  int i;
  CVSfxExhaustSmoke **ppCVar2;
  
  ppCVar2 = this->pExhaustSmoke + 3;
  i = 3;
  do {
    *ppCVar2 = nullptr;
    i = i + -1;
    ppCVar2 = ppCVar2 + -1;
  } while (-1 < i);
  return;
}

