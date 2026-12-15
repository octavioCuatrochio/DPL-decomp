// STATUS: PORTED untested: 0x2cb838 0x2cb8a8(PS2 null crash on every input; reviewed) tester gaps: CreateInPlace (raw buffer compares PS2 vtable words), ~CTowTruck (virtual dtor of tester-typed m_piVehicle runs only on PS2), CoreInitialise (int-typed callback-data arg holds a truncated 64-bit pointer)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: CreateInPlace_CTowTruck port crash 11 (SIGSEGV) on placement-new into the tester's raw arg0 buffer (PS2-size buffer, 64-bit object larger; 18/20 trials); all other funcs PASS/UNTESTED; port matches asm
// note (retest 2026-12-14, classified): GetPassengers 0x3cd388 = random passenger stack pointer (PS2 8-byte / PC 16-byte elements); SetCustomCarData 0x3cc590 m_pParams = PC offset
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Specials/CTowTruck.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Specials/CTowTruck.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <new>

// 0x2c8c78 CreateInPlace_CTowTruck
void CreateInPlace_CTowTruck(void *pmemory) {
	// locals in the PS2 build (incl. inlined callees):
	// void *place;
	// PS2: IVehicle ctor, vtable stores (incl. m_CBHandle's), then m_CBHandle.pChain cleared.
	CTowTruck *p = new (pmemory) CTowTruck;
	p->m_CBHandle.pChain = nullptr;
}

// 0x2c8d30 CTowTruck::~CTowTruck
CTowTruck::~CTowTruck() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piPartner).m_pPointer;

  if (pIVar1 != nullptr) {
    this->TruckUnHook();
  }
  ReleaseVehicleFactoryObjectFromBuffer((this->m_piVehicle).m_pPointer);
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->~IVehicle();
  (this->m_piVehicle).m_pPointer = nullptr;

  return;
}

// 0x2c8e30 CTowTruck::SendManipulationPacket
void CTowTruck::SendManipulationPacket(struct SVehicleManipulationPacket &pkt) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleManipulationPacket npkt;
	auto *pkt__p = &pkt;
  char cVar1;
  bool bVar3;
  cNetworkVehicleTransmitterWrapper *pcVar4;
  IVehicle *pIVar5;
  SVehicleManipulationPacket npkt;
  
  pIVar5 = (this->m_piVehicle).m_pPointer;
  pcVar4 = (pIVar5)->GetNetworkWrapper();
  if (pcVar4 == (cNetworkVehicleTransmitterWrapper *)0x0) {
    cVar1 = pkt__p->bAction1;
  }
  else {
    pIVar5 = (this->m_piVehicle).m_pPointer;
    pcVar4 = (pIVar5)->GetNetworkWrapper();
    ((cNetworkVehicleTransmitterWrapper *)(pcVar4))->cNetworkVehicleTransmitterWrapper::NotifyControls(*(pkt__p));
    cVar1 = pkt__p->bAction1;
  }
  if (cVar1 == '\0') {
    pIVar5 = (this->m_piVehicle).m_pPointer;
  }
  else {
    bVar3 = (this)->Hooked()
    ;
    if (bVar3) {
      (this)->TruckUnHook();
      pIVar5 = (this->m_piVehicle).m_pPointer;
    }
    else {
      pIVar5 = (this->m_piVehicle).m_pPointer;
    }
  }
  npkt.fThrust = pkt__p->fThrust;
  npkt.fSteerValue = pkt__p->fSteerValue;
  npkt.fBurnout = pkt__p->fBurnout;
  npkt.fHornVolume = pkt__p->fHornVolume;
  npkt.fLeanFB = pkt__p->fLeanFB;
  npkt.bHandbrake = pkt__p->bHandbrake;
  npkt.bNitro = pkt__p->bNitro;
  npkt.bAction1 = pkt__p->bAction1;
  npkt.bBrakeIsPressed = pkt__p->bBrakeIsPressed;
  (pIVar5)->SendManipulationPacketInternal(npkt);
  return;
}

// 0x2c8f28 CTowTruck::CoreInitialise
void CTowTruck::CoreInitialise(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pPhys;
	// struct CTowTruck *rhs;
	// struct CTowTruck *from;
	// struct CTowTruck *p;
	this->m_piPartner.m_pPointer = nullptr;
	this->m_pBead[1] = nullptr;
	this->m_CBHandle.piVehicle.m_pPointer = static_cast<IPostCollisionCallBack *>(this);
	this->m_pBead[0] = nullptr;
	PHobject *pPhys = static_cast<IHandlingInternal *>(this->m_piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	this->m_CBHandle.pChain = (sVehicleCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData((PHbaseObj *)pPhys);
	phObjectPostCollisionCallBackDataSet((PHbaseObj *)pPhys, &this->m_CBHandle);
}

// 0x2c8fb0 CTowTruck::TruckHookup
void CTowTruck::TruckHookup(struct CAutoPtr_IVehicle_int_ pTo) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 myM;
	// PHobject *myphys;
	// PHobject *trphys;
	// struct MAv3 ljp;
	// struct MAv3 laxis;
	// struct MAv3 lzero;
	// struct MAv3 pjp;
	// struct MAv3 paxis1;
	// struct MAv3 paxis3;
	// struct MAv3 pzero1;
	// struct MAv3 pzero2;
	// struct MAv3 tempv;
	// struct MAq tempq;
	// struct MAv4 bwp;
	// struct MAv4 pljp;
	// MAreal bwpy;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// struct MAm4 parent;
	// struct MAm4 child;
	// MAreal result;
	// MAreal sine;
	// MAreal fResult;
	// MAreal cosine;
	// struct CTowTruck *pToCopy;
	// struct CTowTruck *from;
	// struct CTowTruck *p;
	// struct IVehicle *from;
	// Hand-written from the asm (0x2c8fb0).
	if (this->m_piPartner.m_pPointer != nullptr) return;
	IHandling *myHandling = this->m_piVehicle.m_pPointer->GetHandling().m_pPointer;
	if (!this->IncPhysicalChildren()) return;
	if (this->m_piVehicle.m_pPointer->GetMulti() == nullptr) {
		this->DecPhysicalChildren();
		return;
	}
	if (!pTo.m_pPointer->DissolveMulti(false)) return;
	if (!pTo.m_pPointer->MakeDynamic()) return;
	this->m_piPartner.m_pPointer = pTo.m_pPointer;
	alignas(16) struct MAm4 myM = static_cast<IMovingObject *>(this->m_piVehicle.m_pPointer)->GetMatrix();
	PHobject *pPhys = static_cast<IHandlingInternal *>(myHandling)->GetPhysicsObject();
	PHobject *pPartnerPhys = static_cast<IHandlingInternal *>(this->m_piPartner.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	alignas(16) struct MAv3 paxis1, pzero1, paxis3, pzero2, pjp, ljp, laxis, lzero, tempv;
	alignas(16) struct MAq tempq;
	auto set4 = [](struct MAv3 &v, float a, float b, float c, float d) {
		float t[4] = {a, b, c, d};
		memcpy(&v, t, 16);
	};
	set4(paxis1, 0.0f, 1.0f, 0.0f, 0.0f);
	set4(pzero1, 1.0f, 0.0f, 0.0f, 0.0f);
	set4(paxis3, 1.0f, 0.0f, 0.0f, 0.0f);
	set4(pzero2, 0.0f, 0.0f, 1.0f, 0.0f);
	float hook[4];
	{
		struct MAv4 h = this->GetHookPos();
		memcpy(hook, &h, 16);
		set4(pjp, 0.0f + hook[0], 0.0f + hook[1], 0.0f + hook[2], 0.0f);
	}
	{
		struct MAv4 h = this->m_piPartner.m_pPointer->GetHookPos();
		float t[4];
		memcpy(t, &h, 16);
		set4(ljp, 0.0f + t[0], 0.0f + t[1], 0.0f + t[2], 0.0f);
	}
	float m[4][4];
	memcpy(m, &myM, 64);
	set4(tempv, 0.0f + m[3][0], 0.0f + m[3][1], 0.0f + m[3][2], 0.0f);
	memcpy(&laxis, &paxis3, 16);
	memcpy(&lzero, &pzero2, 16);
	{
		struct MAq q = MAq::construct(myM);
		memcpy(&tempq, &q, 16);
	}
	phObjectCreate(g_physics_engine, nullptr, &tempv, &tempq, &this->m_pBead[0]);
	phObjectMakeJoint(this->m_pBead[0], &pjp, &paxis1, &pzero1, pPhys, &pjp, &paxis1, &pzero1, 1);
	phObjectSetSpring(this->m_pBead[0], 0.0f);
	phObjectSetDamping(this->m_pBead[0], 0.5f);
	phObjectSetLowLimit(this->m_pBead[0], -1.3744469f);
	phObjectSetHighLimit(this->m_pBead[0], 1.3744469f);
	phObjectSetJointPos(this->m_pBead[0], 0.0f);
	phObjectSetAirResistance(this->m_pBead[0], 0.0f);
	phObjectSetLimitRestitution(this->m_pBead[0], 0.0f);
	phObjectMakeJoint(pPartnerPhys, &ljp, &laxis, &lzero, this->m_pBead[0], &pjp, &paxis3, &pzero2, 1);
	phObjectSetSpring(pPartnerPhys, 0.0f);
	phObjectSetDamping(pPartnerPhys, 0.0f);
	phObjectSetLowLimit(pPartnerPhys, -0.7853982f);
	phObjectSetHighLimit(pPartnerPhys, 0.7853982f);
	phObjectSetAirResistance(pPartnerPhys, 0.0f);
	phObjectSetLimitRestitution(pPartnerPhys, 0.0f);
	float bl[4], br[4], bwp[4];
	{
		struct MAv4 v = this->m_piPartner.m_pPointer->GetWheelContactPosition((eWheelIndex)3);
		memcpy(bl, &v, 16);
		v = this->m_piPartner.m_pPointer->GetWheelContactPosition((eWheelIndex)1);
		memcpy(br, &v, 16);
	}
	for (int k = 0; k < 4; k++) bwp[k] = (bl[k] + br[k]) * 0.5f;
	alignas(16) struct MAm4 parent = static_cast<IMovingObject *>(this)->GetMatrix();
	alignas(16) struct MAm4 partnerM = static_cast<IMovingObject *>(this->m_piPartner.m_pPointer)->GetMatrix();
	alignas(16) struct MAm4 child;
	child.invertRotateTranslate(partnerM);
	float pljp[4];
	{
		float pj[4];
		memcpy(pj, &pjp, 16);
		float pt[4] = {0.0f + pj[0], 0.0f + pj[1], 0.0f + pj[2], 1.0f};
		float pm[4][4], cm[4][4], w[4];
		memcpy(pm, &parent, 64);
		memcpy(cm, &child, 64);
		for (int k = 0; k < 4; k++) w[k] = ((pm[0][k] * pt[0] + pm[1][k] * pt[1]) + pm[2][k] * pt[2]) + pm[3][k] * pt[3];
		float q[4] = {0.0f + w[0] * 1.0f, 0.0f + w[1] * 1.0f, 0.0f + w[2] * 1.0f, 1.0f};
		for (int k = 0; k < 4; k++) pljp[k] = ((cm[0][k] * q[0] + cm[1][k] * q[1]) + cm[2][k] * q[2]) + cm[3][k] * q[3];
		for (int k = 0; k < 3; k++) pljp[k] = pljp[k] * 1.0f;
		pljp[3] = 0.0f;
	}
	float d[4];
	for (int k = 0; k < 3; k++) d[k] = pljp[k] - bwp[k];
	d[3] = 0.0f;
	// PS2 FPU: sqrt.s of a negative gives sqrt(|x|)
	float len = sqrtf(fabsf(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]));
	float y = d[1];
	if (1e-05f < fabsf(len)) y = y / len;
	float angle;
	if (y < 0.0f) {
		float t = -y;
		angle = (((t * -0.0187293f + 0.074261f) * t - 0.2121144f) * t + 1.5707288f) * sqrtf(fabsf(1.0f - t)) - 1.5707964f;
	} else {
		angle = 1.5707964f - (((y * -0.0187293f + 0.074261f) * y - 0.2121144f) * y + 1.5707288f) * sqrtf(fabsf(1.0f - y));
	}
	phObjectSetJointPos(pPartnerPhys, -angle);
	this->m_piPartner.m_pPointer->TrailerHookup(CAutoPtr_IVehicle_int_{static_cast<IVehicle *>(this)});
}

// 0x2c9640 CTowTruck::TruckUnHook
void CTowTruck::TruckUnHook() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ handling;
  OBobject *physicsObject;
  
  pIVar1 = (this->m_piPartner).m_pPointer;
  if (pIVar1 != nullptr) {
    (pIVar1)->TrailerUnHook();
    pIVar1 = (this->m_piPartner).m_pPointer;
    handling = (pIVar1)->GetHandling();
    physicsObject = (OBobject *)((IHandlingInternal *)(handling.m_pPointer))->GetPhysicsObject();
    phObjectBreakJoint(physicsObject);
    phObjectBreakJoint(this->m_pBead[0]);
    phObjectKill((PHbaseObj *)this->m_pBead[0]);
    this->m_pBead[1] = nullptr;
    this->m_pBead[0] = nullptr;
    (this->m_piPartner).m_pPointer = nullptr;
    (this)->DecPhysicalChildren();
  }
  return;
}

// 0x2c96e8 CTowTruck::PostCollisionCallBack
void CTowTruck::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// MAint ud;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct sSimpleYesNoQuestion_eMsgCanYouBeTowed_false_ msg;
	// MAreal result;
	// struct MAv4 vel;
	// struct MAm4 mymat;
	// struct MAm4 yourmat;
	// Hand-written from the asm (0x2c96e8).
	while (this->m_piPartner.m_pPointer == nullptr && collidedObject != nullptr) {
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData(collidedObject);
		if (handle == nullptr) break;
		struct CAutoPtr_IVehicle_int_ pTo = handle->postCollisionCallbackHandleVehicleAutoPtr();
		if (pTo.m_pPointer == nullptr) break;
		sSimpleYesNoQuestion_eMsgCanYouBeTowed_false_ msg;
		msg.msgid = eMsgCanYouBeTowed;
		msg.ret = false;
		pTo.m_pPointer->SendVehicleMessage(msg);
		if (!msg.ret) break;
		pTo.m_pPointer->TruckContact();
		if (!pTo.m_pPointer->CanHook()) break;
		float m[4][4], h[4], p1[4], p2[4];
		{
			struct MAm4 mymat = static_cast<IMovingObject *>(this)->GetMatrix();
			memcpy(m, &mymat, 64);
			struct MAv4 hook = this->GetHookPos();
			memcpy(h, &hook, 16);
			for (int k = 0; k < 4; k++) p1[k] = ((m[0][k] * h[0] + m[1][k] * h[1]) + m[2][k] * h[2]) + m[3][k] * h[3];
		}
		{
			struct MAm4 yourmat = static_cast<IMovingObject *>(pTo.m_pPointer)->GetMatrix();
			memcpy(m, &yourmat, 64);
			struct MAv4 hook = pTo.m_pPointer->GetHookPos();
			memcpy(h, &hook, 16);
			for (int k = 0; k < 4; k++) p2[k] = ((m[0][k] * h[0] + m[1][k] * h[1]) + m[2][k] * h[2]) + m[3][k] * h[3];
		}
		float d[4];
		for (int k = 0; k < 4; k++) d[k] = p1[k] - p2[k];
		if (!((((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]) <= 1.0f)) break;
		float v1[4], v2[4];
		{
			struct MAv4 v = static_cast<IMovingObject *>(this)->GetVelocity();
			memcpy(v1, &v, 16);
			v = static_cast<IMovingObject *>(pTo.m_pPointer)->GetVelocity();
			memcpy(v2, &v, 16);
		}
		v1[3] = 0.0f;
		v2[3] = 0.0f;
		if (!((((v1[0] * v1[0] + v1[1] * v1[1]) + v1[2] * v1[2]) + v1[3] * v1[3]) <= 25.0f)) break;
		for (int k = 0; k < 4; k++) d[k] = v2[k] - v1[k];
		if (!((((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]) <= 25.0f)) break;
		float a[4][4], b[4][4];
		{
			struct MAm4 mymat = static_cast<IMovingObject *>(this)->GetMatrix();
			memcpy(a, &mymat, 64);
			struct MAm4 yourmat = static_cast<IMovingObject *>(pTo.m_pPointer)->GetMatrix();
			memcpy(b, &yourmat, 64);
		}
		bool aligned = true;
		for (int c = 0; c < 3 && aligned; c++) {
			float dot = ((a[c][0] * b[c][0] + a[c][1] * b[c][1]) + a[c][2] * b[c][2]) + a[c][3] * b[c][3];
			if (!(0.996195f <= fabsf(dot))) aligned = false;
		}
		if (aligned) this->TruckHookup(pTo);
		break;
	}
	static_cast<IPostCollisionCallBack *>(this->m_piVehicle.m_pPointer)->PostCollisionCallBack(object, collidedObject, collisionFrameInfo, impulse);
}

// 0x2cb838 CTowTruck::Initialise
void CTowTruck::Initialise(struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise(piSpecification);
  return;
}

// 0x2cb8a8 CTowTruck::Initialise
void CTowTruck::Initialise(void *pData, struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(pData, CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise(piSpecification);
  return;
}

// 0x2cb928 CTowTruck::Step
void CTowTruck::Step(uint i) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->Step(i);
  return;
}

// 0x2cb958 CTowTruck::SaveCreationDataInternal
void CTowTruck::SaveCreationDataInternal(void *ptr) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationDataInternal(ptr);
  return;
}

// 0x2cb988 CTowTruck::Explode
void CTowTruck::Explode() {
  IVehicle *pIVar1;
  
  if ((this->m_piPartner).m_pPointer == nullptr) {
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  else {
    (this)->TruckUnHook();
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  (pIVar1)->Explode();
  return;
}

// 0x2cb9e0 CTowTruck::GetPhysicsObjects
uint CTowTruck::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {
  IVehicle *pIVar1;
  uint physicsObjects;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsObjects = (pIVar1)->GetPhysicsObjects(list, maxreturn);
  return physicsObjects;
}

// 0x3cc4b0 CTowTruck::GetReplaySnapshotSizeAndAlignment
struct SSizeAndAlignment CTowTruck::GetReplaySnapshotSizeAndAlignment() {
	return static_cast<ISaveRestoreSnapshot *>(this->m_piVehicle.m_pPointer)->GetReplaySnapshotSizeAndAlignment();
}

// 0x3cc4f0 CTowTruck::SaveReplaySnapshot
void CTowTruck::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveReplaySnapshot(pBuffer, nSize);
  return;
}

// 0x3cc520 CTowTruck::RestoreReplaySnapshot
void CTowTruck::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreReplaySnapshot(pData, pData2, frac);
  return;
}

// 0x3cc550 CTowTruck::SetNetworkWrapper
void CTowTruck::SetNetworkWrapper(struct cNetworkVehicleTransmitterWrapper *pWrap) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetNetworkWrapper(pWrap);
  return;
}

// 0x3cc580 CTowTruck::SetNetworkHandle
void CTowTruck::SetNetworkHandle(unsigned int handle) {
  return;
}

// 0x3cc588 CTowTruck::GetNetworkHandle
unsigned int CTowTruck::GetNetworkHandle() {
  return 0;
}

// 0x3cc590 CTowTruck::SetCustomCarData
void CTowTruck::SetCustomCarData(struct sCustomCar *pChav, struct cVehicleProperties *pProps, void *pBuffer) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCustomCarData(pChav, pProps, pBuffer);
  return;
}

// 0x3cc5c0 CTowTruck::GetCustomCarData
struct sCustomCar *CTowTruck::GetCustomCarData() {
  IVehicle *pIVar1;
  sCustomCar *customCarData;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  customCarData = (pIVar1)->GetCustomCarData();
  return customCarData;
}

// 0x3cc5f0 CTowTruck::GetVehicleProperties
struct cVehicleProperties *CTowTruck::GetVehicleProperties() {
  IVehicle *pIVar1;
  cVehicleProperties *vehicleProperties;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleProperties = (pIVar1)->GetVehicleProperties();
  return vehicleProperties;
}

// 0x3cc620 CTowTruck::RestoreDamage
void CTowTruck::RestoreDamage(void *creationdata) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreDamage(creationdata);
  return;
}

// 0x3cc650 CTowTruck::ResetDamage
void CTowTruck::ResetDamage() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetDamage();
  return;
}

// 0x3cc680 CTowTruck::SetTint
void CTowTruck::SetTint(uint32 colour) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTint(colour);
  return;
}

// 0x3cc6b0 CTowTruck::GetTint
uint32 CTowTruck::GetTint() {
  IVehicle *pIVar1;
  uint32 tint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  tint = (pIVar1)->GetTint();
  return tint;
}

// 0x3cc6e0 CTowTruck::SetIValue
void CTowTruck::SetIValue(eIValue val, float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetIValue(val, f);
  return;
}

// 0x3cc710 CTowTruck::ApplyImpulseAtCOG
void CTowTruck::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtCOG(impulse, torque);
  return;
}

// 0x3cc740 CTowTruck::ApplyImpulseAtPoint
void CTowTruck::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtPoint(impulse, point);
  return;
}

// 0x3cc770 CTowTruck::ApplyPhysicsState
void CTowTruck::ApplyPhysicsState(struct IOverridePhysics__cMaskedSnapshot *pState) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyPhysicsState(pState);
  return;
}

// 0x3cc7a0 CTowTruck::IsUnderForcedControls
bool CTowTruck::IsUnderForcedControls() {
	return static_cast<ISendVehicleManipulationPacket *>(this->m_piVehicle.m_pPointer)->IsUnderForcedControls();
}

// 0x3cc7d0 CTowTruck::ForceControls
void CTowTruck::ForceControls(bool onoff, struct SVehicleManipulationPacket *ppkt) {
	static_cast<ISendVehicleManipulationPacket *>(this->m_piVehicle.m_pPointer)->ForceControls(onoff, ppkt);
}

// 0x3cc800 CTowTruck::GetHornVolume
MAreal CTowTruck::GetHornVolume() {
	return static_cast<ISendVehicleManipulationPacket *>(this->m_piVehicle.m_pPointer)->GetHornVolume();
}

// 0x3cc830 CTowTruck::PostPhysicsStep
void CTowTruck::PostPhysicsStep() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->PostPhysicsStep();
  return;
}

// 0x3cc860 CTowTruck::Draw
void CTowTruck::Draw(struct CAutoPtr_IViewport_Draw_int_ piVP) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->Draw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piVP.m_pPointer)});
  return;
}

// 0x3cc890 CTowTruck::SetLodHint
void CTowTruck::SetLodHint(ELodHint eLodHint) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetLodHint(eLodHint);
  return;
}

// 0x3cc8c0 CTowTruck::GetLodHint
ELodHint CTowTruck::GetLodHint() {
  IVehicle *pIVar1;
  ELodHint lodHint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  lodHint = (pIVar1)->GetLodHint();
  return lodHint;
}

// 0x3cc8f0 CTowTruck::HowWereYouDrawn
ELodType CTowTruck::HowWereYouDrawn() {
  IVehicle *pIVar1;
  ELodType howWereYouDrawn;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  howWereYouDrawn = (pIVar1)->HowWereYouDrawn();
  return howWereYouDrawn;
}

// 0x3cc920 CTowTruck::SetPhysicsState
bool CTowTruck::SetPhysicsState(eVehicleMainPhysicsState in) {
  IVehicle *pIVar1;
  bool setPhysicsState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  setPhysicsState = (pIVar1)->SetPhysicsState(in);
  return setPhysicsState;
}

// 0x3cc950 CTowTruck::MakeStatic
bool CTowTruck::MakeStatic() {
  IVehicle *pIVar1;
  bool makeStatic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeStatic = (pIVar1)->MakeStatic();
  return makeStatic;
}

// 0x3cc980 CTowTruck::MakeDynamic
bool CTowTruck::MakeDynamic() {
  IVehicle *pIVar1;
  bool makeDynamic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeDynamic = (pIVar1)->MakeDynamic();
  return makeDynamic;
}

// 0x3cc9b0 CTowTruck::MakeInfiniteMass
bool CTowTruck::MakeInfiniteMass() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->MakeInfiniteMass()
  ;
  return bVar3;
}

// 0x3cc9e0 CTowTruck::GetCreationDataSizeAndAlignment
struct SSizeAndAlignment CTowTruck::GetCreationDataSizeAndAlignment(uint32 flags) {
	return static_cast<ISaveCreationData *>(this->m_piVehicle.m_pPointer)->GetCreationDataSizeAndAlignment(flags);
}

// 0x3cca20 CTowTruck::SaveCreationData
void CTowTruck::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationData(pBuffer, nSize, flags);
  return;
}

// 0x3cca50 CTowTruck::GetCreationDataSize
size_t CTowTruck::GetCreationDataSize() {
  IVehicle *pIVar1;
  size_t creationDataSize;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataSize = (pIVar1)->GetCreationDataSize();
  return creationDataSize;
}

// 0x3cca80 CTowTruck::GetCreationDataVersion
uint32 CTowTruck::GetCreationDataVersion() {
  IVehicle *pIVar1;
  uint32 creationDataVersion;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataVersion = (pIVar1)->GetCreationDataVersion();
  return creationDataVersion;
}

// 0x3ccab0 CTowTruck::QueryVehicleDamage
MAreal CTowTruck::QueryVehicleDamage(bool undriveablefull) {
  IVehicle *pIVar1;
  MAreal queryVehicleDamage;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamage = (pIVar1)->QueryVehicleDamage(undriveablefull);
  return queryVehicleDamage;
}

// 0x3ccae0 CTowTruck::QueryVehicleDamageInternal
MAreal CTowTruck::QueryVehicleDamageInternal() {
  IVehicle *pIVar1;
  MAreal queryVehicleDamageInternal;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamageInternal = (pIVar1)->QueryVehicleDamageInternal();
  return queryVehicleDamageInternal;
}

// 0x3ccb10 CTowTruck::QueryVehicleDeathState
eVehicleDeathState CTowTruck::QueryVehicleDeathState() {
  IVehicle *pIVar1;
  eVehicleDeathState queryVehicleDeathState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDeathState = (pIVar1)->QueryVehicleDeathState();
  return queryVehicleDeathState;
}

// 0x3ccb40 CTowTruck::ForceBreakdown
void CTowTruck::ForceBreakdown() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceBreakdown();
  return;
}

// 0x3ccb70 CTowTruck::GetDamagePart
struct IVehicleDamagePart *CTowTruck::GetDamagePart(int32 index) {
  IVehicle *pIVar1;
  IVehicleDamagePart *damagePart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  damagePart = (pIVar1)->GetDamagePart(index);
  return damagePart;
}

// 0x3ccba0 CTowTruck::GetMovingPart
struct IVehicleMovingPart *CTowTruck::GetMovingPart(int32 index) {
  IVehicle *pIVar1;
  IVehicleMovingPart *movingPart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingPart = (pIVar1)->GetMovingPart(index);
  return movingPart;
}

// 0x3ccbd0 CTowTruck::IsWheelShot
bool CTowTruck::IsWheelShot(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelShot;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelShot = (pIVar1)->IsWheelShot(i);
  return isWheelShot;
}

// 0x3ccc00 CTowTruck::IsWheelDetached
bool CTowTruck::IsWheelDetached(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelDetached;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelDetached = (pIVar1)->IsWheelDetached(i);
  return isWheelDetached;
}

// 0x3ccc30 CTowTruck::GetWheelContactPosition
struct MAv4 CTowTruck::GetWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3ccc60 CTowTruck::GetWheelCentrePosition
struct MAv4 CTowTruck::GetWheelCentrePosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelCentrePosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3ccc90 CTowTruck::GetDamageWheelContactPosition
struct MAv4 CTowTruck::GetDamageWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetDamageWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3cccc0 CTowTruck::MoveAMovingPart
void CTowTruck::MoveAMovingPart(int32 index, struct MAm4 &T, bool bOverride, bool bID) {
	auto *T__p = &T;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->MoveAMovingPart(index, *(T__p), bOverride, bID);
  return;
}

// 0x3cccf0 CTowTruck::ForceDPStateChange
void CTowTruck::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceDPStateChange(dpid, newstate, pLinkMeInstead, nofragments);
  return;
}

// 0x3ccd20 CTowTruck::GetFlattenedPartTransform
void CTowTruck::GetFlattenedPartTransform(int32 partindex, struct MAm4 &out) {
	auto *out__p = &out;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetFlattenedPartTransform(partindex, *(out__p));
  return;
}

// 0x3ccd50 CTowTruck::GetDoorOpenPosition
float CTowTruck::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, struct sDoorAnimationState *pDoorAnimationState) {
	auto *isheoff__p = &isheoff;
  IVehicle *pIVar1;
  float fVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  fVar3 = (pIVar1)->GetDoorOpenPosition(partID, partST, *(isheoff__p), pDoorAnimationState);
  return fVar3;
}

// 0x3ccd80 CTowTruck::IsDoorBlocked
bool CTowTruck::IsDoorBlocked(ePartSubType stype, float atposition) {
  IVehicle *pIVar1;
  bool isDoorBlocked;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDoorBlocked = (pIVar1)->IsDoorBlocked(stype, atposition);
  return isDoorBlocked;
}

// 0x3ccdb0 CTowTruck::ExpandedBoundingBoxCheck
uint CTowTruck::ExpandedBoundingBoxCheck(float scale, struct PHWorlCollisionResult *resultlist, MAint maxresults) {
  IVehicle *pIVar1;
  uint expandedBoundingBoxCheck;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  expandedBoundingBoxCheck = (pIVar1)->ExpandedBoundingBoxCheck(scale, resultlist, maxresults);
  return expandedBoundingBoxCheck;
}

// 0x3ccde0 CTowTruck::IsImmobilised
bool CTowTruck::IsImmobilised() {
  IVehicle *pIVar1;
  bool isImmobilised;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isImmobilised = (pIVar1)->IsImmobilised();
  return isImmobilised;
}

// 0x3cce10 CTowTruck::IsDead
bool CTowTruck::IsDead() {
  IVehicle *pIVar1;
  bool isDead;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDead = (pIVar1)->IsDead();
  return isDead;
}

// 0x3cce40 CTowTruck::GetVehicleWidth
float CTowTruck::GetVehicleWidth() {
  IVehicle *pIVar1;
  float vehicleWidth;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleWidth = (pIVar1)->GetVehicleWidth();
  return vehicleWidth;
}

// 0x3cce70 CTowTruck::GetVehicleSize
struct MAv3 CTowTruck::GetVehicleSize() {
  IVehicle *pIVar1;
  MAv3 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVehicleSize();
  return AP_VEC<MAv3>(MVar3.m_Vector);
}

// 0x3ccea0 CTowTruck::GetVehicleChassisBaseHeight
float CTowTruck::GetVehicleChassisBaseHeight() {
  IVehicle *pIVar1;
  float vehicleChassisBaseHeight;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleChassisBaseHeight = (pIVar1)->GetVehicleChassisBaseHeight();
  return vehicleChassisBaseHeight;
}

// 0x3cced0 CTowTruck::SendVehicleMessage
void CTowTruck::SendVehicleMessage(IVehicleMessage &msg) {
	// Hand-written from the asm (0x3cced0).
	switch (msg.msgid) {
	case eMsgCanYouBeTowed:
		((sSimpleYesNoQuestion_eMsgCanYouBeTowed_false_ &)msg).ret = false;
		return;
	case eMsgUnhook:
		if (this->m_piPartner.m_pPointer != nullptr) this->TruckUnHook();
		return;
	case eMsgReturnJoinedVehicleWithoutCrashingCamera:
		((sReturnJoinedVehicle &)msg).ret.m_pPointer = this->m_piPartner.m_pPointer;
		return;
	default:
		this->m_piVehicle.m_pPointer->SendVehicleMessage(msg);
		return;
	}
}

// 0x3ccf70 CTowTruck::RegisterBulletHit
bool CTowTruck::RegisterBulletHit(struct MAv4 &hitpoint, struct MAv4 &hitnorm, float distance, float d1, float d2, float d3) {
	auto *hitpoint__p = &hitpoint;
	auto *hitnorm__p = &hitnorm;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RegisterBulletHit(*(hitpoint__p), *(hitnorm__p), distance, d1, d2, d3);
  return bVar3;
}

// 0x3ccfa0 CTowTruck::Kaboom
void CTowTruck::Kaboom() {
  IVehicle *pIVar1;
  
  if ((this->m_piPartner).m_pPointer == nullptr) {
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  else {
    (this)->TruckUnHook();
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  (pIVar1)->Kaboom();
  return;
}

// 0x3ccff8 CTowTruck::ReleaseRTModel
bool CTowTruck::ReleaseRTModel(struct MAv4 &refpos) {
	auto *refpos__p = &refpos;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseRTModel(*(refpos__p));
  return bVar3;
}

// 0x3cd028 CTowTruck::NumRTModelsHeld
uint CTowTruck::NumRTModelsHeld() {
  IVehicle *pIVar1;
  uint numRTModelsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  numRTModelsHeld = (pIVar1)->NumRTModelsHeld();
  return numRTModelsHeld;
}

// 0x3cd058 CTowTruck::BulletHolder
void *CTowTruck::BulletHolder() {
  IVehicle *pIVar1;
  void *bulletHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletHolder = (pIVar1)->BulletHolder();
  return bulletHolder;
}

// 0x3cd088 CTowTruck::BulletsHeld
uint CTowTruck::BulletsHeld() {
  IVehicle *pIVar1;
  uint bulletsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletsHeld = (pIVar1)->BulletsHeld();
  return bulletsHeld;
}

// 0x3cd0b8 CTowTruck::ReleaseBulletHolder
void CTowTruck::ReleaseBulletHolder() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ReleaseBulletHolder();
  return;
}

// 0x3cd0e8 CTowTruck::ReleaseDamageSectionHolder
bool CTowTruck::ReleaseDamageSectionHolder() {
  IVehicle *pIVar1;
  bool releaseDamageSectionHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseDamageSectionHolder = (pIVar1)->ReleaseDamageSectionHolder();
  return releaseDamageSectionHolder;
}

// 0x3cd118 CTowTruck::ReleaseMovingPartHolder
bool CTowTruck::ReleaseMovingPartHolder() {
  IVehicle *pIVar1;
  bool releaseMovingPartHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseMovingPartHolder = (pIVar1)->ReleaseMovingPartHolder();
  return releaseMovingPartHolder;
}

// 0x3cd148 CTowTruck::ReleaseAnimatingPanelManager
bool CTowTruck::ReleaseAnimatingPanelManager() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseAnimatingPanelManager()
  ;
  return bVar3;
}

// 0x3cd178 CTowTruck::ReleaseCollisionShape
bool CTowTruck::ReleaseCollisionShape() {
  IVehicle *pIVar1;
  bool releaseCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseCollisionShape = (pIVar1)->ReleaseCollisionShape();
  return releaseCollisionShape;
}

// 0x3cd1a8 CTowTruck::ActivateLamp
void CTowTruck::ActivateLamp(ePartSubType type, bool b, bool o) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ActivateLamp(type, b, o);
  return;
}

// 0x3cd1d8 CTowTruck::DisableBrakeSound
void CTowTruck::DisableBrakeSound(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DisableBrakeSound(b);
  return;
}

// 0x3cd208 CTowTruck::SetEngineTweak
void CTowTruck::SetEngineTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetEngineTweak(f);
  return;
}

// 0x3cd238 CTowTruck::SetTractionTweak
void CTowTruck::SetTractionTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTractionTweak(f);
  return;
}

// 0x3cd268 CTowTruck::GetHandling
struct CAutoPtr_IHandling_int_ CTowTruck::GetHandling() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetHandling();
  return CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3cd298 CTowTruck::GetSoundData
void CTowTruck::GetSoundData(struct VEHICLE_SOUND_DATA2 &soundData) {
	auto *soundData__p = &soundData;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetSoundData(*(soundData__p));
  return;
}

// 0x3cd2c8 CTowTruck::SetDriver
void CTowTruck::SetDriver(struct CAutoPtr_ICharacter_int_ driver, bool bCanBeDetached) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetDriver(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(driver.m_pPointer)}, bCanBeDetached);
  return;
}

// 0x3cd2f8 CTowTruck::GetDriver
struct CAutoPtr_ICharacter_int_ CTowTruck::GetDriver() {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetDriver();
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3cd328 CTowTruck::AddPassenger
bool CTowTruck::AddPassenger(struct CAutoPtr_ICharacter_int_ piChar, bool bCanBeDetached) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->AddPassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)}, bCanBeDetached);
  return bVar3;
}

// 0x3cd358 CTowTruck::RemovePassenger
bool CTowTruck::RemovePassenger(struct CAutoPtr_ICharacter_int_ piChar) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RemovePassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)});
  return bVar3;
}

// 0x3cd388 CTowTruck::GetPassengers
uint CTowTruck::GetPassengers(struct CAutoPtr_ICharacter_int_ *pCharacters, uint max_) {
  IVehicle *pIVar1;
  uint passengers;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  passengers = (pIVar1)->GetPassengers(pCharacters, max_);
  return passengers;
}

// 0x3cd3b8 CTowTruck::GetPassenger
struct CAutoPtr_ICharacter_int_ CTowTruck::GetPassenger(EVehicleDoor passengerDoor) {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetPassenger(passengerDoor);
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3cd3e8 CTowTruck::ForcePark
void CTowTruck::ForcePark(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForcePark(b);
  return;
}

// 0x3cd418 CTowTruck::GetSpecification
struct CAutoPtr_const_IVehicleSpecification_int_ CTowTruck::GetSpecification() {
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetSpecification()
  ;
  return CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3cd448 CTowTruck::GetPhysicsPriority
eVehiclePriority CTowTruck::GetPhysicsPriority() {
  IVehicle *pIVar1;
  eVehiclePriority physicsPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsPriority = (pIVar1)->GetPhysicsPriority();
  return physicsPriority;
}

// 0x3cd478 CTowTruck::GetRenderingPriority
eVehiclePriority CTowTruck::GetRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority renderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  renderingPriority = (pIVar1)->GetRenderingPriority();
  return renderingPriority;
}

// 0x3cd4a8 CTowTruck::SFXRenderingPriority
eVehiclePriority CTowTruck::SFXRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority sFXRenderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  sFXRenderingPriority = (pIVar1)->SFXRenderingPriority();
  return sFXRenderingPriority;
}

// 0x3cd4d8 CTowTruck::DissolveMulti
bool CTowTruck::DissolveMulti(bool b) {
  IVehicle *pIVar1;
  bool dissolveMulti;
  
  if ((this->m_piPartner).m_pPointer != nullptr) {
    (this)->TruckUnHook();
  }
  pIVar1 = (this->m_piVehicle).m_pPointer;
  dissolveMulti = (pIVar1)->DissolveMulti(b);
  return dissolveMulti;
}

// 0x3cd540 CTowTruck::GetMulti
PHmulti *CTowTruck::GetMulti() {
  IVehicle *pIVar1;
  PHmulti *multi;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  multi = (pIVar1)->GetMulti();
  return multi;
}

// 0x3cd570 CTowTruck::SetOverrideIVehicle
void CTowTruck::SetOverrideIVehicle(struct CAutoPtr_IVehicle_int_ piProxy) {
	this->m_piVehicle.m_pPointer->SetOverrideIVehicle(piProxy);
}

// 0x3cd5a0 CTowTruck::GetBoundingBoxHack
bool CTowTruck::GetBoundingBoxHack(struct MAv4 &hack) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  AP_SET4(hack.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  return false;
}

// 0x3cd5c0 CTowTruck::SetPhysicsPriority
void CTowTruck::SetPhysicsPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetPhysicsPriority(pri);
  return;
}

// 0x3cd5f0 CTowTruck::SetRenderingPriority
void CTowTruck::SetRenderingPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetRenderingPriority(pri);
  return;
}

// 0x3cd620 CTowTruck::SetCollisionGroup
void CTowTruck::SetCollisionGroup(uint32 grp) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionGroup(grp);
  return;
}

// 0x3cd650 CTowTruck::SetCollisionLineCheckFlags
void CTowTruck::SetCollisionLineCheckFlags(uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionLineCheckFlags(flags);
  return;
}

// 0x3cd680 CTowTruck::GetCollisionGroup
uint32 CTowTruck::GetCollisionGroup() {
  IVehicle *pIVar1;
  uint32 collisionGroup;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionGroup = (pIVar1)->GetCollisionGroup();
  return collisionGroup;
}

// 0x3cd6b0 CTowTruck::GetCollisionLineCheckFlags
uint32 CTowTruck::GetCollisionLineCheckFlags() {
  IVehicle *pIVar1;
  uint32 collisionLineCheckFlags;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionLineCheckFlags = (pIVar1)->GetCollisionLineCheckFlags();
  return collisionLineCheckFlags;
}

// 0x3cd6e0 CTowTruck::UseAIOverrideHandling
void CTowTruck::UseAIOverrideHandling(eCheatSettings cheat) {
  IVehicle *pIVar1;
  CAutoPtr_IVehicle_int_ pTo;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  pTo.m_pPointer = (this->m_piPartner).m_pPointer;
  (pIVar1)->UseAIOverrideHandling(cheat);
  if (((this->m_piPartner).m_pPointer == (IVehicle *)0x0) && (pTo.m_pPointer != (IVehicle *)0x0)) {
    (this)->TruckHookup(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(pTo.m_pPointer)});
  }
  return;
}

// 0x3cd750 CTowTruck::UseRecordedVehiclePhysics
void CTowTruck::UseRecordedVehiclePhysics(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->UseRecordedVehiclePhysics(onoff);
  return;
}

// 0x3cd780 CTowTruck::InvincibleTyres
void CTowTruck::InvincibleTyres(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->InvincibleTyres(onoff);
  return;
}

// 0x3cd7b0 CTowTruck::GetPosition
struct MAv4 CTowTruck::GetPosition() {
	return static_cast<IMovingObject *>(this->m_piVehicle.m_pPointer)->GetPosition();
}

// 0x3cd7e0 CTowTruck::GetHeading
MAreal CTowTruck::GetHeading() {
  IVehicle *pIVar1;
  MAreal heading;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  heading = (pIVar1)->GetHeading();
  return heading;
}

// 0x3cd810 CTowTruck::GetSpeed
MAreal CTowTruck::GetSpeed() {
  IVehicle *pIVar1;
  MAreal speed;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  speed = (pIVar1)->GetSpeed();
  return speed;
}

// 0x3cd840 CTowTruck::GetVelocity
struct MAv4 CTowTruck::GetVelocity() {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVelocity()
  ;
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3cd870 CTowTruck::GetBoundingRadius
MAreal CTowTruck::GetBoundingRadius() {
  IVehicle *pIVar1;
  MAreal boundingRadius;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  boundingRadius = (pIVar1)->GetBoundingRadius();
  return boundingRadius;
}

// 0x3cd8a0 CTowTruck::GetTopSpeed
MAreal CTowTruck::GetTopSpeed() {
  IVehicle *pIVar1;
  MAreal MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetTopSpeed()
  ;
  return MVar3;
}

// 0x3cd8d0 CTowTruck::GetMatrix
struct MAm4 CTowTruck::GetMatrix() {
	return static_cast<IMovingObject *>(this->m_piVehicle.m_pPointer)->GetMatrix();
}

// 0x3cd910 CTowTruck::movingObjectWidth
float CTowTruck::movingObjectWidth() {
  IVehicle *pIVar1;
  float movingObjectWidth2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectWidth2 = (pIVar1)->movingObjectWidth();
  return movingObjectWidth2;
}

// 0x3cd940 CTowTruck::movingObjectLength
float CTowTruck::movingObjectLength() {
  IVehicle *pIVar1;
  float movingObjectLength2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectLength2 = (pIVar1)->movingObjectLength();
  return movingObjectLength2;
}

// 0x3cd970 CTowTruck::movingObjectHeight
float CTowTruck::movingObjectHeight() {
  IVehicle *pIVar1;
  float movingObjectHeight2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectHeight2 = (pIVar1)->movingObjectHeight();
  return movingObjectHeight2;
}

// 0x3cd9a0 CTowTruck::IncPhysicalChildren
bool CTowTruck::IncPhysicalChildren() {
  IVehicle *pIVar1;
  bool incPhysicalChildren;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  incPhysicalChildren = (pIVar1)->IncPhysicalChildren();
  return incPhysicalChildren;
}

// 0x3cd9d0 CTowTruck::DecPhysicalChildren
void CTowTruck::DecPhysicalChildren() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DecPhysicalChildren();
  return;
}

// 0x3cda00 CTowTruck::GetDefaultMutableCollisionShape
struct cMutableCollisionShape *CTowTruck::GetDefaultMutableCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *defaultMutableCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  defaultMutableCollisionShape = (pIVar1)->GetDefaultMutableCollisionShape();
  return defaultMutableCollisionShape;
}

// 0x3cda30 CTowTruck::SwapCollisionShape
void CTowTruck::SwapCollisionShape(struct cMutableCollisionShape *pShape) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SwapCollisionShape(pShape);
  return;
}

// 0x3cda60 CTowTruck::ResetCollisionShape
void CTowTruck::ResetCollisionShape() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetCollisionShape();
  return;
}

// 0x3cda90 CTowTruck::GetCollisionShape
struct cMutableCollisionShape *CTowTruck::GetCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *collisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionShape = (pIVar1)->GetCollisionShape();
  return collisionShape;
}

// 0x3cdac0 CTowTruck::TruckSendVehicleManipulationPacket
void CTowTruck::TruckSendVehicleManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cdac8 CTowTruck::TrailerVetManipulationPacket
void CTowTruck::TrailerVetManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cdad0 CTowTruck::TruckContact
void CTowTruck::TruckContact() {
  return;
}

// 0x3cdad8 CTowTruck::CanHook
bool CTowTruck::CanHook() {
  return false;
}

// 0x3cdae0 CTowTruck::Hooked
bool CTowTruck::Hooked() {
  return (this->m_piPartner).m_pPointer != nullptr;
}

// 0x3cdaf0 CTowTruck::TrailerHookup
void CTowTruck::TrailerHookup(struct CAutoPtr_IVehicle_int_ unused0) {
  return;
}

// 0x3cdaf8 CTowTruck::TrailerUnHook
void CTowTruck::TrailerUnHook() {
  return;
}

// 0x3cdb00 CTowTruck::GetHookPos
struct MAv4 CTowTruck::GetHookPos() {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetHookPos();
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3cdb30 CTowTruck::RegisterCallback
void CTowTruck::RegisterCallback(struct CAutoPtr_IHookupCallbackHandler_int_ unused0) {
  return;
}

// 0x3cdb38 CTowTruck::UnregisterCallback
void CTowTruck::UnregisterCallback() {
  return;
}

