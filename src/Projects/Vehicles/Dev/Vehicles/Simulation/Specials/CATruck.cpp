// STATUS: PORTED fails: 0x2e0e08/0x2e17f0(dpl.h: ~IVehicle not virtual, PS2 calls m_piVehicle vtable[1] dtor flag 2 -> no call on PC) 0x3d5750/0x2e2378/0x3d3960(tester: trvel written by mocked phObjectGetVelocity, port uninitialised local) 0x3d5918(tester: garbage m_pMAltCol pointer, port 0xffffffff) 0x2e2490(tester: void* buffer compared as PS2 bytes vs PC object) untested: FindHookPoint CoreInitialise FindOddsAndSods CreateInPlace_CATrailer Initialise x4 (PS2 null/oob crashes, hand-reviewed)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: dpl.h ~IVehicle not virtual (CATruck/CATrailer dtors call m_piVehicle vtable[1] dtor); other FAILs are tester gaps (see STATUS)
// note (retest 2026-12-14, classified): CATruck/CATrailer::GetPassengers 0x3d3810 / 0x3d4df8 = random passenger stack pointer (PS2 8-byte / PC 16-byte elements)
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Specials/CATruck.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Specials/CATruck.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>

// 0x2e0c08 nTrailerMissionSpecial::VehicleBIsInsideVehicleA2
bool nTrailerMissionSpecial__VehicleBIsInsideVehicleA2(PHobject *pObjT, struct PHcollisionModel *pColT, struct CAutoPtr_const_IVehicle_int_ piVehicleB) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObjV;
	// struct PHprimitive *pPrimT;
	// struct MAm4 toTlocal;
	// struct MAm4 toTBBlocal;
	// struct MAv3 szT;
	// struct MAv4 posV;
	// Hand-written from the asm (0x2e0c08).
	if (pColT == nullptr)
		return false;
	PHobject *pObjB = static_cast<IHandlingInternal *>(piVehicleB.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	if (pObjT == nullptr || pObjB == nullptr)
		return false;
	struct PHprimitive *prim = phCMGetPrimitive(pColT, 0);
	alignas(16) struct MAm4 toTlocal;
	toTlocal.invertRotateTranslate(*(struct MAm4 *)phObjectTransform((PHbaseObj *)pObjT));
	alignas(16) struct MAm4 toTBBlocal;
	phCMPrimitiveGetTransform(prim, &toTBBlocal);
	alignas(16) struct MAm4 copy = toTBBlocal;
	toTBBlocal.invertRotateTranslate(copy);
	toTlocal = toTBBlocal * toTlocal;
	alignas(16) struct MAv3 szT;
	phCMPrimitiveGetBox(prim, &szT);
	const float *pos = phObjectPosition((PHbaseObj *)pObjB);
	float p[4] = {pos[0] * 1.0f, pos[1] * 1.0f, pos[2] * 1.0f, 1.0f};
	const float *c0 = AP_F4(toTlocal.m_Matrix.col[0]), *c1 = AP_F4(toTlocal.m_Matrix.col[1]);
	const float *c2 = AP_F4(toTlocal.m_Matrix.col[2]), *c3 = AP_F4(toTlocal.m_Matrix.col[3]);
	float local[4];
	for (int l = 0; l < 4; l++)
		local[l] = ((c0[l] * p[0] + c1[l] * p[1]) + c2[l] * p[2]) + c3[l] * p[3];
	const float *sz = AP_F4(szT.m_Vector);
	for (int l = 0; l < 3; l++) {
		if (!(local[l] <= sz[l]))
			return false;
		if (!(-sz[l] <= local[l]))
			return false;
	}
	return true;
}

// 0x2e0e08 CATruck::~CATruck
CATruck::~CATruck() {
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

// 0x2e0f08 CATruck::SendManipulationPacket
void CATruck::SendManipulationPacket(struct SVehicleManipulationPacket &rPkt) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleManipulationPacket rPacket;
	// bool unhookenable;
	// bool unhook;
	// struct SVehicleManipulationPacket pkt;
	// struct MAm4 vmat;
	// struct MAv3 vvel;
	// MAreal result;
	// Hand-written from the asm (0x2e0f08).
	if (this->m_piVehicle.m_pPointer->GetNetworkWrapper() != nullptr)
		this->m_piVehicle.m_pPointer->GetNetworkWrapper()->NotifyControls(rPkt);
	struct SVehicleManipulationPacket rPacket = rPkt;
	if (this->m_piPartner.m_pPointer != nullptr)
		this->m_piPartner.m_pPointer->TrailerVetManipulationPacket(rPacket);
	bool bCanDisconnect = !((IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->RigTruckCannotDisconnect();
	if (this->m_piPartner.m_pPointer != nullptr) {
		struct CAutoPtr_const_IVehicleSpecification_int_ spec = this->m_piPartner.m_pPointer->GetSpecification();
		if (!static_cast<CVehicleSpecification *>(spec.m_pPointer)->VehicleIsUnhookableTrailer())
			bCanDisconnect = false;
	}
	bool bUnhook = false;
	if (bCanDisconnect) {
		bUnhook = 0.0f < rPacket.fBurnout;
		rPacket.fBurnout = 0.0f;
	}
	struct SVehicleManipulationPacket pkt = rPacket;
	pkt.fBurnout = 0.0f;
	if (this->Hooked()) {
		struct cVehicleProperties *props = this->m_piVehicle.m_pPointer->GetVehicleProperties();
		float tweak = BITCAST(float, props->m_TweakVals[0x10e].data);
		PHobject *trailerPhys = static_cast<IHandlingInternal *>(this->m_piPartner.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
		float mass = phObjectMass((OBobject *)trailerPhys);
		float ratio = mass / BITCAST(float, _25nVehicleHardcodedDefaults_TrailerHandling.m_TweakVals[0].data);
		pkt.fThrust = pkt.fThrust * (tweak * ratio);
	}
	this->m_piVehicle.m_pPointer->SendManipulationPacketInternal(pkt);
	if (this->m_piPartner.m_pPointer != nullptr) {
		pkt.fThrust = 0.0f;
		pkt.fSteerValue = 0.0f;
		pkt.fBurnout = 0.0f;
		pkt.fHornVolume = 0.0f;
		pkt.fLeanFB = 0.0f;
		pkt.bHandbrake = rPacket.bHandbrake;
		pkt.bNitro = false;
		pkt.bAction1 = false;
		pkt.bBrakeIsPressed = false;
		struct MAm4 vmat = this->m_piPartner.m_pPointer->GetMatrix();
		PHobject *truckPhys = static_cast<IHandlingInternal *>(this->m_piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
		struct MAv3 vvel;
		phObjectGetVelocity((OBobject *)truckPhys, &vvel);
		if (rPacket.fThrust < 0.0f) {
			const float *v = AP_F4(vvel.m_Vector);
			const float *z = AP_F4(vmat.m_Matrix.col[2]);
			float d = ((v[0] * z[0] + v[1] * z[1]) + v[2] * z[2]) + 0.0f * z[3];
			if (0.0f < d)
				pkt.fThrust = rPacket.fThrust;
		}
		if (!bCanDisconnect)
			pkt.fBurnout = rPacket.fBurnout;
		pkt.fSteerValue = rPacket.fSteerValue;
		this->m_piPartner.m_pPointer->TruckSendVehicleManipulationPacket(pkt);
	}
	if ((rPkt.bAction1 && this->Hooked()) || bUnhook)
		this->TruckUnHook();
}

// 0x2e12a8 CATruck::FindHookPoint
void CATruck::FindHookPoint(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CNewVehicleHierarchyWalker walker;
	// uint128_t t1;
	// uint128_t t2;
	// struct SNewVehicleHierarchyMarkerPoint *pMarkers;
	// uint skip;
  int iVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  char *pcVar5;
  uint32 uVar6;
  SNewVehicleHierarchyMarkerPoint *pMarkers;
  uint uVar8;
  CNewVehicleHierarchyWalker walker;
  
  walker.m_pCurrentPart =
       (SNewVehicleHierarchyPart *)((piSpecification.m_pPointer)->m_pNewHeader + 1);
  uVar6 = (piSpecification.m_pPointer)->m_pNewHeader[1].m_uiVersion;
  pcVar5 = ((SNewVehicleHierarchyHeader *)walker.m_pCurrentPart)->m_sFileType;
  AP_F4((this->m_vHookPos).m_Vector)[0] = 0.0f;
  AP_F4((this->m_vHookPos).m_Vector)[1] = 0.0f;
  AP_F4((this->m_vHookPos).m_Vector)[2] = 0.0f;
  AP_F4((this->m_vHookPos).m_Vector)[3] = 1.0f;
  do {
    AP_LNSET<0,2>(iVar1, (walker.m_pCurrentPart)->m_eType);
    AP_LNSET<2,2>(iVar1, (walker.m_pCurrentPart)->m_eSubType);
    if (iVar1 == 0x220003) {
      pMarkers = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetMarkerPoints();
      if (((walker.m_pCurrentPart)->m_MarkerPointRef != -1) && (pMarkers != (SNewVehicleHierarchyMarkerPoint *)0x0)) {
        pMarkers = pMarkers + (short)(walker.m_pCurrentPart)->m_MarkerPointRef;
        fVar2 = AP_F4((pMarkers->m_Pos).m_Vector)[1];
        fVar3 = AP_F4((pMarkers->m_Pos).m_Vector)[2];
        fVar4 = AP_F4((pMarkers->m_Pos).m_Vector)[3];
        AP_F4((this->m_vHookPos).m_Vector)[0] = AP_F4((pMarkers->m_Pos).m_Vector)[0];
        AP_F4((this->m_vHookPos).m_Vector)[1] = fVar2;
        AP_F4((this->m_vHookPos).m_Vector)[2] = fVar3;
        AP_F4((this->m_vHookPos).m_Vector)[3] = fVar4;
        return;
      }
    }
    uVar8 = 1;
    if (((walker.m_pCurrentPart)->m_ChildTypes & 3) == 0) {
      uVar8 = (uint)(ushort)(walker.m_pCurrentPart)->m_nskip;
    }
    walker.m_pCurrentPart = walker.m_pCurrentPart + uVar8;
  } while (walker.m_pCurrentPart < (SNewVehicleHierarchyPart *)(pcVar5 + (uint)(ushort)uVar6 * 0x20) );
  return;
}

// 0x2e13b8 CATruck::CoreInitialise
void CATruck::CoreInitialise(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pPhys;
	// struct CATruck *rhs;
	// struct CATruck *from;
	// struct CATruck *p;
	this->m_piPartner.m_pPointer = nullptr;
	this->m_CBHandle.piVehicle.m_pPointer = static_cast<IPostCollisionCallBack *>(this);
	PHobject *pPhys = static_cast<IHandlingInternal *>(this->m_piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	this->m_CBHandle.pChain = (sVehicleCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData((PHbaseObj *)pPhys);
	phObjectPostCollisionCallBackDataSet((PHbaseObj *)pPhys, &this->m_CBHandle);
	this->FindHookPoint(piSpecification);
}

// 0x2e1450 CATruck::PostCollisionCallBack
void CATruck::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
	// locals in the PS2 build (incl. inlined callees):
	// MAint ud;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct sSimpleYesNoQuestion_eMsgAreYouATrailer_false_ msg;
	// MAreal result;
	// struct MAm4 mymat;
	// struct MAm4 yourmat;
	// Hand-written from the asm (0x2e1450).
	while (this->m_piPartner.m_pPointer == nullptr && collidedObject != nullptr) {
		IPostCollisionCallbackHandle *handle = (IPostCollisionCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData(collidedObject);
		if (handle == nullptr)
			break;
		struct CAutoPtr_IVehicle_int_ pTo = handle->postCollisionCallbackHandleVehicleAutoPtr();
		if (pTo.m_pPointer == nullptr)
			break;
		sSimpleYesNoQuestion_eMsgAreYouATrailer_false_ msg;
		msg.ret = false;
		msg.msgid = eMsgAreYouATrailer;
		pTo.m_pPointer->SendVehicleMessage(msg);
		if (!msg.ret)
			break;
		pTo.m_pPointer->TruckContact();
		if (pTo.m_pPointer->Hooked())
			break;
		if (!pTo.m_pPointer->CanHook())
			break;
		float m[4][4], h[4], p1[4], p2[4];
		{
			struct MAm4 mymat = static_cast<IMovingObject *>(this)->GetMatrix();
			memcpy(m, &mymat, 64);
			memcpy(h, &this->m_vHookPos, 16);
			for (int k = 0; k < 4; k++)
				p1[k] = ((m[0][k] * h[0] + m[1][k] * h[1]) + m[2][k] * h[2]) + m[3][k] * h[3];
		}
		{
			struct MAm4 yourmat = static_cast<IMovingObject *>(pTo.m_pPointer)->GetMatrix();
			memcpy(m, &yourmat, 64);
			struct MAv4 hook = pTo.m_pPointer->GetHookPos();
			memcpy(h, &hook, 16);
			for (int k = 0; k < 4; k++)
				p2[k] = ((m[0][k] * h[0] + m[1][k] * h[1]) + m[2][k] * h[2]) + m[3][k] * h[3];
		}
		float d[4];
		for (int k = 0; k < 4; k++)
			d[k] = p1[k] - p2[k];
		if (!((((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]) <= 1.0f))
			break;
		float v1[4];
		{
			struct MAv4 v = static_cast<IMovingObject *>(this)->GetVelocity();
			memcpy(v1, &v, 16);
		}
		v1[3] = 0.0f;
		if (!((((v1[0] * v1[0] + v1[1] * v1[1]) + v1[2] * v1[2]) + v1[3] * v1[3]) <= 25.0f))
			break;
		float a[4][4], b[4][4];
		{
			struct MAm4 mymat = static_cast<IMovingObject *>(this)->GetMatrix();
			memcpy(a, &mymat, 64);
			struct MAm4 yourmat = static_cast<IMovingObject *>(pTo.m_pPointer)->GetMatrix();
			memcpy(b, &yourmat, 64);
		}
		const float cosLimit = BITCAST(float, 0x3f7f06a3u);   // 0.996195
		bool aligned = true;
		for (int c = 0; c < 3 && aligned; c++) {
			float dot = ((a[c][0] * b[c][0] + a[c][1] * b[c][1]) + a[c][2] * b[c][2]) + a[c][3] * b[c][3];
			if (!(cosLimit <= fabsf(dot)))
				aligned = false;
		}
		if (aligned)
			this->TruckHookup(pTo);
		break;
	}
	static_cast<IPostCollisionCallBack *>(this->m_piVehicle.m_pPointer)->PostCollisionCallBack(object, collidedObject, collisionFrameInfo, impulse);
}

// 0x2e17f0 CATrailer::~CATrailer
CATrailer::~CATrailer() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piPartner).m_pPointer;

  if (pIVar1 != nullptr) {
    (pIVar1)->TruckUnHook();
  }
  ReleaseVehicleFactoryObjectFromBuffer((this->m_piVehicle).m_pPointer);
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->~IVehicle();
  (this->m_piVehicle).m_pPointer = nullptr;

  return;
}

// 0x2e1908 CATrailer::Draw
void CATrailer::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// ELodHint lodhint;
  IVehicle *pIVar1;
  bool bVar4;
  ELodHint EVar5;
  
  if (this->m_CCState == eCCOn) {
    pIVar1 = (this->m_piVehicle).m_pPointer;
    EVar5 = (pIVar1)->GetLodHint();
    bVar4 = false;
    if ((EVar5 != ELodHint_DontDraw) && (EVar5 != ELodHint_DrawShadowOnly)) {
      bVar4 = EVar5 != ELodHint_DrawTimeUpdatesOnly;
    }
    if (bVar4) {
      pIVar1 = (this->m_piVehicle).m_pPointer;
      (pIVar1)->SetLodHint(ELodHint_PanelDrawingLodsOnly);
    }
  }
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->Draw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport.m_pPointer)});
  return;
}

// 0x2e19c0 CATrailer::FindOddsAndSods
void CATrailer::FindOddsAndSods(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 *pDSLUT;
	// struct SNewVehicleHierarchyPart *pParts;
	// int32 attach1;
	// int32 attach2;
	// int32 attach3;
	// uint128_t t1;
	// uint128_t t2;
  SNewVehicleHierarchyHeader *pSVar1;
  int32 iVar2;
  PHmodelList *pPVar3;
  PHcollisionModel *pPVar4;
  
  AP_F4((this->m_vHookPos).m_Vector)[0] = 0.0f;
  AP_F4((this->m_vHookPos).m_Vector)[1] = 0.0f;
  AP_F4((this->m_vHookPos).m_Vector)[2] = 0.0f;
  AP_F4((this->m_vHookPos).m_Vector)[3] = 1.0f;
  pSVar1 = (piSpecification.m_pPointer)->m_pNewHeader;
  ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetMarkerPosition(this->m_vHookPos, PT_COSMETIC, PST_RWING);
  iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, PST_KICKSTAND);
  this->m_FPDSID[0] = iVar2;
  iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, PST_CARGOCRATE);
  this->m_FPDSID[1] = iVar2;
  iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, PST_COLLISIONATTACH2);
  if ((iVar2 != -1) || ((iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetPartIndex(PT_PANEL, PST_CARGOCRATE), iVar2 == -1 && (iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, PST_KICKSTAND), iVar2 != -1)))) {
    pPVar3 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetModelList();
    pPVar4 = (PHcollisionModel *)
             phGetModel(pPVar3,(uint)(ushort)pSVar1[1].pad [(piSpecification.m_pPointer)->m_DamagePartLUT[iVar2] * 8 + -2]);
    this->m_pAltCol[0][1] = pPVar4;
  }
  iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, PST_COLLISIONATTACH3);
  if (iVar2 != -1) {
    pPVar3 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetModelList();
    pPVar4 = (PHcollisionModel *)
             phGetModel(pPVar3,(uint)(ushort)pSVar1[1].pad [(piSpecification.m_pPointer)->m_DamagePartLUT[iVar2] * 8 + -2]);
    this->m_pAltCol[1][0] = pPVar4;
  }
  iVar2 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetDamagingPartIndex(PT_PANEL, PST_COLLISIONATTACH1);
  if (iVar2 == -1) {
    pPVar4 = this->m_pAltCol[0][1];
  }
  else {
    pPVar3 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetModelList();
    pPVar4 = (PHcollisionModel *)
             phGetModel(pPVar3,(uint)(ushort)pSVar1[1].pad [(piSpecification.m_pPointer)->m_DamagePartLUT[iVar2] * 8 + -2]);
    this->m_pAltCol[0][0] = pPVar4;
    pPVar4 = this->m_pAltCol[0][1];
  }
  if (pPVar4 == (PHcollisionModel *)0x0) {
    this->m_pAltCol[0][1] = this->m_pAltCol[1][1];
    pPVar4 = this->m_pAltCol[1][0];
  }
  else {
    pPVar4 = this->m_pAltCol[1][0];
  }
  if (pPVar4 == (PHcollisionModel *)0x0) {
    this->m_pAltCol[1][0] = this->m_pAltCol[1][1];
    pPVar4 = this->m_pAltCol[0][0];
  }
  else {
    pPVar4 = this->m_pAltCol[0][0];
  }
  if (pPVar4 == (PHcollisionModel *)0x0) {
    this->m_pAltCol[0][0] = this->m_pAltCol[1][1];
    pPVar4 = this->m_pAltCol[0][1];
  }
  else {
    pPVar4 = this->m_pAltCol[0][1];
  }
  this->m_pMAltCol[1][1] = (cMutableCollisionShape *)0x0;
  this->m_pMAltCol[0][1] = (cMutableCollisionShape *)0x0;
  this->m_pMAltCol[1][0] = (cMutableCollisionShape *)0x0;
  this->m_pMAltCol[0][0] = (cMutableCollisionShape *)0x0;
  if (pPVar4 != (PHcollisionModel *)0x0) {
    ((cMutableCollisionShape *)(&this->m_MAltCol3))->cMutableCollisionShape::InitialiseBaseShape(pPVar4);
    this->m_pMAltCol[0][1] = &this->m_MAltCol3;
  }
  return;
}

// 0x2e1be8 CATrailer::CoreInitialise
void CATrailer::CoreInitialise(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pPhys;
	// struct CATrailer *rhs;
	// struct CATrailer *from;
	// struct CATrailer *p;
	// uint i;
	// uint j;
	// struct CATrailer *pToCopy;
	// struct IVehicle *from;
	// Hand-written from the asm (0x2e1be8).
	this->m_CCState = eCCOff;
	this->m_CBHandle.piVehicle.m_pPointer = static_cast<IPostCollisionCallBack *>(this);
	this->m_piCallbackHandler.m_pPointer = nullptr;
	this->m_piPartner.m_pPointer = nullptr;
	this->m_DisconnectTimer = 0.0f;
	this->m_KSState = eKSDown;
	for (unsigned int i = 0; i < 2; i++) {
		for (unsigned int j = 0; j < 2; j++) {
			this->m_pAltCol[i][j] = nullptr;
			this->m_pMAltCol[i][j] = nullptr;
		}
	}
	PHobject *pPhys = static_cast<IHandlingInternal *>(this->m_piVehicle.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	this->m_CBHandle.pChain = (sVehicleCallbackHandle *)(intptr_t)phObjectPostCollisionCallBackData((PHbaseObj *)pPhys);
	phObjectPostCollisionCallBackDataSet((PHbaseObj *)pPhys, &this->m_CBHandle);
	this->m_pAltCol[1][1] = phObjectModelGet((OBobject *)pPhys);
	this->FindOddsAndSods(piSpecification);
	struct cMutableCollisionShape *shape = this->m_pMAltCol[this->m_KSState][this->m_CCState];
	if (shape != nullptr)
		this->m_piVehicle.m_pPointer->SwapCollisionShape(shape);
	else
		this->m_piVehicle.m_pPointer->ResetCollisionShape();
	this->m_CCState = eCCOn;
	this->LoadCargoCrate(false);
	this->m_piVehicle.m_pPointer->SetOverrideIVehicle(CAutoPtr_IVehicle_int_{static_cast<IVehicle *>(this)});
}

// 0x2e1d98 CATrailer::GetCargoCrateWorldMatrix
void CATrailer::GetCargoCrateWorldMatrix(struct MAm4 &out) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 phystransI;
	out = static_cast<IMovingObject *>(this)->GetMatrix();
	if (this->m_FPDSID[1] == -1)
		return;
	struct CAutoPtr_const_IVehicleSpecification_int_ spec = this->m_piVehicle.m_pPointer->GetSpecification();
	struct SNewVehicleHierarchyDamagingPart *parts = static_cast<CVehicleSpecification *>(spec.m_pPointer)->GetDamagingParts();
	alignas(16) struct MAm4 phystransI;
	phystransI.invertRotateTranslate(parts[this->m_FPDSID[1]].m_PhysTrans);
	out = out * phystransI;
}

// 0x2e1e78 CATrailer::LoadCargoCrate
void CATrailer::LoadCargoCrate(bool onoff) {
	// locals in the PS2 build (incl. inlined callees):
	// eCargoCrateState newstate;
	// struct sDisappearPanelInstruction msg;
	// bool ion;
  int iVar1;
  IVehicle *pIVar2;
  cMutableCollisionShape *pcVar4;
  CAutoPtr_IHandling_int_ CVar5;
  sDisappearPanelInstruction msg;
  
  if ((uint)!onoff != this->m_CCState) {
    iVar1 = this->m_FPDSID[1];
    this->m_CCState = (eCargoCrateState)((uint)!onoff);
    if (iVar1 != -1) {
      msg.data.panelid = (uint16)this->m_FPDSID[1];
      msg.msgid = eMsgDisappearPanel;
      msg.data.onoff = (uint16)onoff;
      pIVar2 = (this->m_piVehicle).m_pPointer;
      (pIVar2)->SendVehicleMessage(*((IVehicleMessage *)&msg));
    }
    pIVar2 = (this->m_piVehicle).m_pPointer;
    CVar5 = (pIVar2)->GetHandling();
    ((IHandlingInternal *)(CVar5.m_pPointer))->GetPhysicsObject();
    pcVar4 = this->m_pMAltCol[this->m_KSState][this->m_CCState];
    if (pcVar4 == (cMutableCollisionShape *)0x0) {
      pIVar2 = (this->m_piVehicle).m_pPointer;
      (pIVar2)->ResetCollisionShape();
    }
    else {
      pIVar2 = (this->m_piVehicle).m_pPointer;
      (pIVar2)->SwapCollisionShape(pcVar4);
    }
  }
  return;
}

// 0x2e1f70 CATruck::TruckHookup
void CATruck::TruckHookup(struct CAutoPtr_IVehicle_int_ pTo) {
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
	// struct MAm4 trMI;
	// struct MAm4 parentchild;
	// struct MAv3 tempv;
	// struct MAq tempq;
	// uint128_t t1;
	// uint128_t t2;
	// struct CATruck *pToCopy;
	// struct CATruck *from;
	// struct CATruck *p;
	// struct IVehicle *from;
	// Hand-written from the asm (0x2e1f70).
	if (this->m_piPartner.m_pPointer != nullptr)
		return;
	IHandling *myHandling = this->m_piVehicle.m_pPointer->GetHandling().m_pPointer;
	if (!this->IncPhysicalChildren())
		return;
	if (this->m_piVehicle.m_pPointer->GetMulti() == nullptr) {
		this->DecPhysicalChildren();
		return;
	}
	if (!pTo.m_pPointer->DissolveMulti(false))
		return;
	if (!pTo.m_pPointer->MakeDynamic())
		return;
	this->m_piPartner.m_pPointer = pTo.m_pPointer;
	alignas(16) struct MAm4 myM = static_cast<IMovingObject *>(this->m_piVehicle.m_pPointer)->GetMatrix();
	PHobject *myphys = static_cast<IHandlingInternal *>(myHandling)->GetPhysicsObject();
	PHobject *trphys = static_cast<IHandlingInternal *>(this->m_piPartner.m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
	{
		alignas(16) struct MAm4 trM = static_cast<IMovingObject *>(this->m_piPartner.m_pPointer)->GetMatrix();
		alignas(16) struct MAm4 trMI;
		trMI.invertRotateTranslate(trM);
		AP_SET4(trMI.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		alignas(16) struct MAm4 parentchild = trMI * myM;   // result unused on the PS2
		(void)parentchild;
	}
	alignas(16) struct MAv3 pjp, paxis1, pzero1, ljp, laxis, lzero, paxis3, pzero2, tempv;
	alignas(16) struct MAq tempq;
	auto set4 = [](struct MAv3 &v, float a, float b, float c, float d) {
		float t[4] = {a, b, c, d};
		memcpy(&v, t, 16);
	};
	{
		const float *h = AP_F4(this->m_vHookPos.m_Vector);
		set4(pjp, 0.0f + h[0], 0.0f + h[1], 0.0f + h[2], 0.0f);
	}
	set4(pzero1, 1.0f, 0.0f, 0.0f, 0.0f);
	set4(paxis3, 1.0f, 0.0f, 0.0f, 0.0f);
	set4(paxis1, 0.0f, 1.0f, 0.0f, 0.0f);
	set4(pzero2, 0.0f, 0.0f, 1.0f, 0.0f);
	{
		struct MAv4 h = this->m_piPartner.m_pPointer->GetHookPos();
		const float *t = AP_F4(h.m_Vector);
		set4(ljp, 0.0f + t[0], 0.0f + t[1], 0.0f + t[2], 0.0f);
	}
	{
		const float *t = AP_F4(myM.m_Matrix.col[3]);
		set4(tempv, 0.0f + t[0], 0.0f + t[1], 0.0f + t[2], 0.0f);
	}
	memcpy(&lzero, &pzero2, 16);
	memcpy(&laxis, &paxis3, 16);
	{
		struct MAq q = MAq::construct(myM);
		memcpy(&tempq, &q, 16);
	}
	phObjectCreate(g_physics_engine, nullptr, &tempv, &tempq, &this->m_pBead[0]);
	phObjectMakeJoint(this->m_pBead[0], &pjp, &paxis1, &pzero1, myphys, &pjp, &paxis1, &pzero1, 1);
	phObjectSetSpring(this->m_pBead[0], 0.0f);
	phObjectSetDamping(this->m_pBead[0], 0.0f);
	phObjectSetLowLimit(this->m_pBead[0], BITCAST(float, 0xc016cbe4u));    // -3pi/4
	phObjectSetHighLimit(this->m_pBead[0], BITCAST(float, 0x4016cbe4u));   // 3pi/4
	phObjectSetJointPos(this->m_pBead[0], 0.0f);
	phObjectSetAirResistance(this->m_pBead[0], 0.0f);
	phObjectSetLimitRestitution(this->m_pBead[0], 0.0f);
	phObjectMakeJoint(trphys, &ljp, &laxis, &lzero, this->m_pBead[0], &pjp, &paxis3, &pzero2, 1);
	phObjectSetSpring(trphys, 0.0f);
	phObjectSetDamping(trphys, 0.0f);
	phObjectSetLowLimit(trphys, BITCAST(float, 0xbea0d97cu));    // -pi/10
	phObjectSetHighLimit(trphys, BITCAST(float, 0x3ea0d97cu));   // pi/10
	phObjectSetJointPos(trphys, 0.0f);
	phObjectSetAirResistance(trphys, 0.0f);
	phObjectSetLimitRestitution(trphys, 0.0f);
	this->m_piPartner.m_pPointer->TrailerHookup(CAutoPtr_IVehicle_int_{static_cast<IVehicle *>(this)});
}

// 0x2e2378 CATruck::TruckUnHook
void CATruck::TruckUnHook() {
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

// 0x2e2490 CreateInPlace_CATruck
void CreateInPlace_CATruck(void *pmemory) {
  new ((void *)(pmemory)) CATruck();
  return;
}

// 0x2e24b0 CreateInPlace_CATrailer
void CreateInPlace_CATrailer(void *pmemory) {
  new ((void *)(pmemory)) CATrailer();
  return;
}

// 0x2e24d0 CATruck::Initialise
void CATruck::Initialise(struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise(piSpecification);
  return;
}

// 0x2e2540 CATruck::Initialise
void CATruck::Initialise(void *pData, struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(pData, CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise(piSpecification);
  return;
}

// 0x2e25c0 CATruck::SaveCreationDataInternal
void CATruck::SaveCreationDataInternal(void *ptr) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationDataInternal(ptr);
  return;
}

// 0x2e25f0 CATruck::GetHeading
MAreal CATruck::GetHeading() {
  IVehicle *pIVar1;
  MAreal heading;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  heading = (pIVar1)->GetHeading();
  return heading;
}

// 0x2e2620 CATruck::GetSpeed
MAreal CATruck::GetSpeed() {
  IVehicle *pIVar1;
  MAreal speed;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  speed = (pIVar1)->GetSpeed();
  return speed;
}

// 0x2e2650 CATruck::GetVelocity
struct MAv4 CATruck::GetVelocity() {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVelocity()
  ;
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x2e2680 CATruck::GetBoundingRadius
MAreal CATruck::GetBoundingRadius() {
  IVehicle *pIVar1;
  MAreal boundingRadius;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  boundingRadius = (pIVar1)->GetBoundingRadius();
  return boundingRadius;
}

// 0x2e26b0 CATruck::GetTopSpeed
MAreal CATruck::GetTopSpeed() {
  IVehicle *pIVar1;
  MAreal MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetTopSpeed()
  ;
  return MVar3;
}

// 0x2e26e0 CATruck::GetMatrix
struct MAm4 CATruck::GetMatrix() {
	return this->m_piVehicle.m_pPointer->GetMatrix();
}

// 0x2e2720 CATruck::Step
void CATruck::Step(uint i) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->Step(i);
  return;
}

// 0x2e2750 CATruck::Draw
void CATruck::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->Draw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piViewport.m_pPointer)});
  return;
}

// 0x2e2780 CATruck::SendVehicleMessage
void CATruck::SendVehicleMessage(IVehicleMessage &msg) {
	switch ((int)msg.msgid) {
	case eMsgAreYouATruckCab:
		static_cast<sSimpleYesNoQuestion_eMsgAreYouATruckCab_false_ &>(msg).ret = true;
		break;
	case eMsgUnhook:
		if (this->m_piPartner.m_pPointer != nullptr)
			this->TruckUnHook();
		break;
	case eMsgReturnJoinedVehicle:
	case eMsgReturnJoinedVehicleWithoutCrashingCamera:
		static_cast<sReturnJoinedVehicle &>(msg).ret.m_pPointer = this->m_piPartner.m_pPointer;
		break;
	case eMsgCanYouBeTowed:
		static_cast<sSimpleYesNoQuestion_eMsgCanYouBeTowed_false_ &>(msg).ret = false;
		break;
	default:
		this->m_piVehicle.m_pPointer->SendVehicleMessage(msg);
		break;
	}
}

// 0x2e2828 CATrailer::Initialise
void CATrailer::Initialise(struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise(piSpecification);
  return;
}

// 0x2e2898 CATrailer::Initialise
void CATrailer::Initialise(void *pData, struct CAutoPtr_IHandling_int_ piHandling, struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  IVehicle *pIVar1;
  
  pIVar1 = (IVehicle *)(MakeVehicleFactoryObjectFromBuffer(EFactoryType_Vehicle));
  (this->m_piVehicle).m_pPointer = pIVar1;
  (pIVar1)->Initialise(pData, CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(piHandling.m_pPointer)}, CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(piSpecification.m_pPointer)});
  this->CoreInitialise(piSpecification);
  return;
}

// 0x2e2918 CATrailer::RegisterCallback
void CATrailer::RegisterCallback(struct CAutoPtr_IHookupCallbackHandler_int_ pHandler) {
  (this->m_piCallbackHandler).m_pPointer = pHandler.m_pPointer;
  return;
}

// 0x2e2920 CATrailer::UnregisterCallback
void CATrailer::UnregisterCallback() {
  (this->m_piCallbackHandler).m_pPointer = nullptr;
  return;
}

// 0x2e2928 CATrailer::SaveCreationDataInternal
void CATrailer::SaveCreationDataInternal(void *ptr) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationDataInternal(ptr);
  return;
}

// 0x2e2958 CATrailer::GetHeading
MAreal CATrailer::GetHeading() {
  IVehicle *pIVar1;
  MAreal heading;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  heading = (pIVar1)->GetHeading();
  return heading;
}

// 0x2e2988 CATrailer::GetSpeed
MAreal CATrailer::GetSpeed() {
  IVehicle *pIVar1;
  MAreal speed;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  speed = (pIVar1)->GetSpeed();
  return speed;
}

// 0x2e29b8 CATrailer::GetVelocity
struct MAv4 CATrailer::GetVelocity() {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVelocity()
  ;
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x2e29e8 CATrailer::GetBoundingRadius
MAreal CATrailer::GetBoundingRadius() {
  IVehicle *pIVar1;
  MAreal boundingRadius;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  boundingRadius = (pIVar1)->GetBoundingRadius();
  return boundingRadius;
}

// 0x2e2a18 CATrailer::GetTopSpeed
MAreal CATrailer::GetTopSpeed() {
  IVehicle *pIVar1;
  MAreal MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetTopSpeed()
  ;
  return MVar3;
}

// 0x2e2a48 CATrailer::GetMatrix
struct MAm4 CATrailer::GetMatrix() {
	return this->m_piVehicle.m_pPointer->GetMatrix();
}

// 0x2e2a88 CATrailer::Step
void CATrailer::Step(uint i) {
  IVehicle *pIVar1;
  float fVar2;
  
  if (0.0f < this->m_DisconnectTimer) {
    fVar2 = this->m_DisconnectTimer - 0.008333334f;
    this->m_DisconnectTimer = fVar2;
    if (fVar2 <= 0.0f) {
      this->m_DisconnectTimer = 0.0f;
    }
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  else {
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  (pIVar1)->Step(i);
  return;
}

// 0x2e2af8 CATrailer::SetCargoCrateTint
void CATrailer::SetCargoCrateTint(struct MAv4 &rgba) {
  return;
}

// 0x2e2b00 CATrailer::PostCollisionCallBack
void CATrailer::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, struct MAv3 *impulse) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->PostCollisionCallBack(object, collidedObject, collisionFrameInfo, impulse);
  return;
}

// 0x2e2b30 CATrailer::SendVehicleMessage
void CATrailer::SendVehicleMessage(IVehicleMessage &msg) {
	switch ((int)msg.msgid) {
	case eMsgAreYouATrailer:
		static_cast<sSimpleYesNoQuestion_eMsgAreYouATrailer_false_ &>(msg).ret = true;
		break;
	case eMsgUnhook:
		if (this->m_piPartner.m_pPointer != nullptr)
			this->m_piPartner.m_pPointer->TruckUnHook();
		break;
	case eMsgReturnJoinedVehicle:
	case eMsgReturnJoinedVehicleWithoutCrashingCamera:
		static_cast<sReturnJoinedVehicle &>(msg).ret.m_pPointer = this->m_piPartner.m_pPointer;
		break;
	case eMsgCanYouBeTowed:
		static_cast<sSimpleYesNoQuestion_eMsgCanYouBeTowed_false_ &>(msg).ret = false;
		break;
	case eMsgResetDisconnectTimer:
		this->m_DisconnectTimer = 0.0f;
		break;
	default:
		this->m_piVehicle.m_pPointer->SendVehicleMessage(msg);
		break;
	}
}

// 0x3d28e8 CATruck::CATruck
CATruck::CATruck() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;

  AP_SET4((this->m_vHookPos).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  (this->m_CBHandle).pChain = nullptr;
  (this->m_piPartner).m_pPointer = nullptr;
  this->m_pBead[1] = nullptr;
  this->m_pBead[0] = nullptr;
}

// 0x3d29d8 CATruck::GetReplaySnapshotSizeAndAlignment
struct SSizeAndAlignment CATruck::GetReplaySnapshotSizeAndAlignment() {
	return this->m_piVehicle.m_pPointer->GetReplaySnapshotSizeAndAlignment();
}

// 0x3d2a18 CATruck::SaveReplaySnapshot
void CATruck::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveReplaySnapshot(pBuffer, nSize);
  return;
}

// 0x3d2a48 CATruck::RestoreReplaySnapshot
void CATruck::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreReplaySnapshot(pData, pData2, frac);
  return;
}

// 0x3d2a78 CATruck::SetNetworkWrapper
void CATruck::SetNetworkWrapper(struct cNetworkVehicleTransmitterWrapper *pWrap) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetNetworkWrapper(pWrap);
  return;
}

// 0x3d2aa8 CATruck::SetNetworkHandle
void CATruck::SetNetworkHandle(unsigned int handle) {
  return;
}

// 0x3d2ab0 CATruck::GetNetworkHandle
unsigned int CATruck::GetNetworkHandle() {
  return 0;
}

// 0x3d2ab8 CATruck::SetCustomCarData
void CATruck::SetCustomCarData(struct sCustomCar *pChav, struct cVehicleProperties *pProps, void *pBuffer) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCustomCarData(pChav, pProps, pBuffer);
  return;
}

// 0x3d2ae8 CATruck::GetCustomCarData
struct sCustomCar *CATruck::GetCustomCarData() {
  IVehicle *pIVar1;
  sCustomCar *customCarData;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  customCarData = (pIVar1)->GetCustomCarData();
  return customCarData;
}

// 0x3d2b18 CATruck::GetVehicleProperties
struct cVehicleProperties *CATruck::GetVehicleProperties() {
  IVehicle *pIVar1;
  cVehicleProperties *vehicleProperties;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleProperties = (pIVar1)->GetVehicleProperties();
  return vehicleProperties;
}

// 0x3d2b48 CATruck::RestoreDamage
void CATruck::RestoreDamage(void *creationdata) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreDamage(creationdata);
  return;
}

// 0x3d2b78 CATruck::ResetDamage
void CATruck::ResetDamage() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetDamage();
  return;
}

// 0x3d2ba8 CATruck::SetTint
void CATruck::SetTint(uint32 colour) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTint(colour);
  return;
}

// 0x3d2bd8 CATruck::GetTint
uint32 CATruck::GetTint() {
  IVehicle *pIVar1;
  uint32 tint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  tint = (pIVar1)->GetTint();
  return tint;
}

// 0x3d2c08 CATruck::SetIValue
void CATruck::SetIValue(eIValue val, float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetIValue(val, f);
  return;
}

// 0x3d2c38 CATruck::ApplyImpulseAtCOG
void CATruck::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtCOG(impulse, torque);
  return;
}

// 0x3d2c68 CATruck::ApplyImpulseAtPoint
void CATruck::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtPoint(impulse, point);
  return;
}

// 0x3d2c98 CATruck::ApplyPhysicsState
void CATruck::ApplyPhysicsState(struct IOverridePhysics__cMaskedSnapshot *pState) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyPhysicsState(pState);
  return;
}

// 0x3d2cc8 CATruck::IsUnderForcedControls
bool CATruck::IsUnderForcedControls() {
  return false;
}

// 0x3d2cd0 CATruck::ForceControls
void CATruck::ForceControls(bool onoff, struct SVehicleManipulationPacket *ppkt) {
	this->m_piVehicle.m_pPointer->ForceControls(onoff, ppkt);
}

// 0x3d2d00 CATruck::GetHornVolume
MAreal CATruck::GetHornVolume() {
	return this->m_piVehicle.m_pPointer->GetHornVolume();
}

// 0x3d2d30 CATruck::PostPhysicsStep
void CATruck::PostPhysicsStep() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->PostPhysicsStep();
  return;
}

// 0x3d2d60 CATruck::SetLodHint
void CATruck::SetLodHint(ELodHint eLodHint) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetLodHint(eLodHint);
  return;
}

// 0x3d2d90 CATruck::GetLodHint
ELodHint CATruck::GetLodHint() {
  IVehicle *pIVar1;
  ELodHint lodHint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  lodHint = (pIVar1)->GetLodHint();
  return lodHint;
}

// 0x3d2dc0 CATruck::HowWereYouDrawn
ELodType CATruck::HowWereYouDrawn() {
  IVehicle *pIVar1;
  ELodType howWereYouDrawn;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  howWereYouDrawn = (pIVar1)->HowWereYouDrawn();
  return howWereYouDrawn;
}

// 0x3d2df0 CATruck::SetPhysicsState
bool CATruck::SetPhysicsState(eVehicleMainPhysicsState in) {
  IVehicle *pIVar1;
  bool setPhysicsState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  setPhysicsState = (pIVar1)->SetPhysicsState(in);
  return setPhysicsState;
}

// 0x3d2e20 CATruck::MakeStatic
bool CATruck::MakeStatic() {
  IVehicle *pIVar1;
  bool makeStatic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeStatic = (pIVar1)->MakeStatic();
  return makeStatic;
}

// 0x3d2e50 CATruck::MakeDynamic
bool CATruck::MakeDynamic() {
  IVehicle *pIVar1;
  bool makeDynamic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeDynamic = (pIVar1)->MakeDynamic();
  return makeDynamic;
}

// 0x3d2e80 CATruck::MakeInfiniteMass
bool CATruck::MakeInfiniteMass() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->MakeInfiniteMass()
  ;
  return bVar3;
}

// 0x3d2eb0 CATruck::GetCreationDataSizeAndAlignment
struct SSizeAndAlignment CATruck::GetCreationDataSizeAndAlignment(uint32 flags) {
	return this->m_piVehicle.m_pPointer->GetCreationDataSizeAndAlignment(flags);
}

// 0x3d2ef0 CATruck::SaveCreationData
void CATruck::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationData(pBuffer, nSize, flags);
  return;
}

// 0x3d2f20 CATruck::GetCreationDataSize
size_t CATruck::GetCreationDataSize() {
  IVehicle *pIVar1;
  size_t creationDataSize;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataSize = (pIVar1)->GetCreationDataSize();
  return creationDataSize;
}

// 0x3d2f50 CATruck::GetCreationDataVersion
uint32 CATruck::GetCreationDataVersion() {
  IVehicle *pIVar1;
  uint32 creationDataVersion;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataVersion = (pIVar1)->GetCreationDataVersion();
  return creationDataVersion;
}

// 0x3d2f80 CATruck::QueryVehicleDamage
MAreal CATruck::QueryVehicleDamage(bool undriveablefull) {
  IVehicle *pIVar1;
  MAreal queryVehicleDamage;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamage = (pIVar1)->QueryVehicleDamage(undriveablefull);
  return queryVehicleDamage;
}

// 0x3d2fb0 CATruck::QueryVehicleDamageInternal
MAreal CATruck::QueryVehicleDamageInternal() {
  IVehicle *pIVar1;
  MAreal queryVehicleDamageInternal;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamageInternal = (pIVar1)->QueryVehicleDamageInternal();
  return queryVehicleDamageInternal;
}

// 0x3d2fe0 CATruck::QueryVehicleDeathState
eVehicleDeathState CATruck::QueryVehicleDeathState() {
  IVehicle *pIVar1;
  eVehicleDeathState queryVehicleDeathState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDeathState = (pIVar1)->QueryVehicleDeathState();
  return queryVehicleDeathState;
}

// 0x3d3010 CATruck::ForceBreakdown
void CATruck::ForceBreakdown() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceBreakdown();
  return;
}

// 0x3d3040 CATruck::GetDamagePart
struct IVehicleDamagePart *CATruck::GetDamagePart(int32 index) {
  IVehicle *pIVar1;
  IVehicleDamagePart *damagePart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  damagePart = (pIVar1)->GetDamagePart(index);
  return damagePart;
}

// 0x3d3070 CATruck::GetMovingPart
struct IVehicleMovingPart *CATruck::GetMovingPart(int32 index) {
  IVehicle *pIVar1;
  IVehicleMovingPart *movingPart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingPart = (pIVar1)->GetMovingPart(index);
  return movingPart;
}

// 0x3d30a0 CATruck::IsWheelShot
bool CATruck::IsWheelShot(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelShot;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelShot = (pIVar1)->IsWheelShot(i);
  return isWheelShot;
}

// 0x3d30d0 CATruck::IsWheelDetached
bool CATruck::IsWheelDetached(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelDetached;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelDetached = (pIVar1)->IsWheelDetached(i);
  return isWheelDetached;
}

// 0x3d3100 CATruck::GetWheelContactPosition
struct MAv4 CATruck::GetWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3d3130 CATruck::GetWheelCentrePosition
struct MAv4 CATruck::GetWheelCentrePosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelCentrePosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3d3160 CATruck::GetDamageWheelContactPosition
struct MAv4 CATruck::GetDamageWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetDamageWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3d3190 CATruck::MoveAMovingPart
void CATruck::MoveAMovingPart(int32 index, struct MAm4 &T, bool bOverride, bool bID) {
	auto *T__p = &T;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->MoveAMovingPart(index, *(T__p), bOverride, bID);
  return;
}

// 0x3d31c0 CATruck::ForceDPStateChange
void CATruck::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceDPStateChange(dpid, newstate, pLinkMeInstead, nofragments);
  return;
}

// 0x3d31f0 CATruck::GetFlattenedPartTransform
void CATruck::GetFlattenedPartTransform(int32 partindex, struct MAm4 &out) {
	auto *out__p = &out;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetFlattenedPartTransform(partindex, *(out__p));
  return;
}

// 0x3d3220 CATruck::GetDoorOpenPosition
float CATruck::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, struct sDoorAnimationState *pDoorAnimationState) {
	auto *isheoff__p = &isheoff;
  IVehicle *pIVar1;
  float fVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  fVar3 = (pIVar1)->GetDoorOpenPosition(partID, partST, *(isheoff__p), pDoorAnimationState);
  return fVar3;
}

// 0x3d3250 CATruck::IsDoorBlocked
bool CATruck::IsDoorBlocked(ePartSubType stype, float atposition) {
  IVehicle *pIVar1;
  bool isDoorBlocked;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDoorBlocked = (pIVar1)->IsDoorBlocked(stype, atposition);
  return isDoorBlocked;
}

// 0x3d3280 CATruck::ExpandedBoundingBoxCheck
uint CATruck::ExpandedBoundingBoxCheck(float scale, struct PHWorlCollisionResult *resultlist, MAint maxresults) {
  IVehicle *pIVar1;
  uint expandedBoundingBoxCheck;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  expandedBoundingBoxCheck = (pIVar1)->ExpandedBoundingBoxCheck(scale, resultlist, maxresults);
  return expandedBoundingBoxCheck;
}

// 0x3d32b0 CATruck::IsImmobilised
bool CATruck::IsImmobilised() {
  IVehicle *pIVar1;
  bool isImmobilised;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isImmobilised = (pIVar1)->IsImmobilised();
  return isImmobilised;
}

// 0x3d32e0 CATruck::IsDead
bool CATruck::IsDead() {
  IVehicle *pIVar1;
  bool isDead;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDead = (pIVar1)->IsDead();
  return isDead;
}

// 0x3d3310 CATruck::GetVehicleWidth
float CATruck::GetVehicleWidth() {
  IVehicle *pIVar1;
  float vehicleWidth;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleWidth = (pIVar1)->GetVehicleWidth();
  return vehicleWidth;
}

// 0x3d3340 CATruck::GetVehicleSize
struct MAv3 CATruck::GetVehicleSize() {
  IVehicle *pIVar1;
  MAv3 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVehicleSize();
  return AP_VEC<MAv3>(MVar3.m_Vector);
}

// 0x3d3370 CATruck::GetVehicleChassisBaseHeight
float CATruck::GetVehicleChassisBaseHeight() {
  IVehicle *pIVar1;
  float vehicleChassisBaseHeight;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleChassisBaseHeight = (pIVar1)->GetVehicleChassisBaseHeight();
  return vehicleChassisBaseHeight;
}

// 0x3d33a0 CATruck::RegisterBulletHit
bool CATruck::RegisterBulletHit(struct MAv4 &hitpoint, struct MAv4 &hitnorm, float distance, float d1, float d2, float d3) {
	auto *hitpoint__p = &hitpoint;
	auto *hitnorm__p = &hitnorm;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RegisterBulletHit(*(hitpoint__p), *(hitnorm__p), distance, d1, d2, d3);
  return bVar3;
}

// 0x3d33d0 CATruck::Explode
void CATruck::Explode() {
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

// 0x3d3428 CATruck::Kaboom
void CATruck::Kaboom() {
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

// 0x3d3480 CATruck::ReleaseRTModel
bool CATruck::ReleaseRTModel(struct MAv4 &refpos) {
	auto *refpos__p = &refpos;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseRTModel(*(refpos__p));
  return bVar3;
}

// 0x3d34b0 CATruck::NumRTModelsHeld
uint CATruck::NumRTModelsHeld() {
  IVehicle *pIVar1;
  uint numRTModelsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  numRTModelsHeld = (pIVar1)->NumRTModelsHeld();
  return numRTModelsHeld;
}

// 0x3d34e0 CATruck::BulletHolder
void *CATruck::BulletHolder() {
  IVehicle *pIVar1;
  void *bulletHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletHolder = (pIVar1)->BulletHolder();
  return bulletHolder;
}

// 0x3d3510 CATruck::BulletsHeld
uint CATruck::BulletsHeld() {
  IVehicle *pIVar1;
  uint bulletsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletsHeld = (pIVar1)->BulletsHeld();
  return bulletsHeld;
}

// 0x3d3540 CATruck::ReleaseBulletHolder
void CATruck::ReleaseBulletHolder() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ReleaseBulletHolder();
  return;
}

// 0x3d3570 CATruck::ReleaseDamageSectionHolder
bool CATruck::ReleaseDamageSectionHolder() {
  IVehicle *pIVar1;
  bool releaseDamageSectionHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseDamageSectionHolder = (pIVar1)->ReleaseDamageSectionHolder();
  return releaseDamageSectionHolder;
}

// 0x3d35a0 CATruck::ReleaseMovingPartHolder
bool CATruck::ReleaseMovingPartHolder() {
  IVehicle *pIVar1;
  bool releaseMovingPartHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseMovingPartHolder = (pIVar1)->ReleaseMovingPartHolder();
  return releaseMovingPartHolder;
}

// 0x3d35d0 CATruck::ReleaseAnimatingPanelManager
bool CATruck::ReleaseAnimatingPanelManager() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseAnimatingPanelManager()
  ;
  return bVar3;
}

// 0x3d3600 CATruck::ReleaseCollisionShape
bool CATruck::ReleaseCollisionShape() {
  IVehicle *pIVar1;
  bool releaseCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseCollisionShape = (pIVar1)->ReleaseCollisionShape();
  return releaseCollisionShape;
}

// 0x3d3630 CATruck::ActivateLamp
void CATruck::ActivateLamp(ePartSubType type, bool b, bool o) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ActivateLamp(type, b, o);
  return;
}

// 0x3d3660 CATruck::DisableBrakeSound
void CATruck::DisableBrakeSound(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DisableBrakeSound(b);
  return;
}

// 0x3d3690 CATruck::SetEngineTweak
void CATruck::SetEngineTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetEngineTweak(f);
  return;
}

// 0x3d36c0 CATruck::SetTractionTweak
void CATruck::SetTractionTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTractionTweak(f);
  return;
}

// 0x3d36f0 CATruck::GetHandling
struct CAutoPtr_IHandling_int_ CATruck::GetHandling() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetHandling();
  return CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d3720 CATruck::GetSoundData
void CATruck::GetSoundData(struct VEHICLE_SOUND_DATA2 &soundData) {
	auto *soundData__p = &soundData;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetSoundData(*(soundData__p));
  return;
}

// 0x3d3750 CATruck::SetDriver
void CATruck::SetDriver(struct CAutoPtr_ICharacter_int_ driver, bool bCanBeDetached) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetDriver(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(driver.m_pPointer)}, bCanBeDetached);
  return;
}

// 0x3d3780 CATruck::GetDriver
struct CAutoPtr_ICharacter_int_ CATruck::GetDriver() {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetDriver();
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d37b0 CATruck::AddPassenger
bool CATruck::AddPassenger(struct CAutoPtr_ICharacter_int_ piChar, bool bCanBeDetached) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->AddPassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)}, bCanBeDetached);
  return bVar3;
}

// 0x3d37e0 CATruck::RemovePassenger
bool CATruck::RemovePassenger(struct CAutoPtr_ICharacter_int_ piChar) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RemovePassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)});
  return bVar3;
}

// 0x3d3810 CATruck::GetPassengers
uint CATruck::GetPassengers(struct CAutoPtr_ICharacter_int_ *pCharacters, uint max_) {
  IVehicle *pIVar1;
  uint passengers;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  passengers = (pIVar1)->GetPassengers(pCharacters, max_);
  return passengers;
}

// 0x3d3840 CATruck::GetPassenger
struct CAutoPtr_ICharacter_int_ CATruck::GetPassenger(EVehicleDoor passengerDoor) {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetPassenger(passengerDoor);
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d3870 CATruck::ForcePark
void CATruck::ForcePark(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForcePark(b);
  return;
}

// 0x3d38a0 CATruck::GetSpecification
struct CAutoPtr_const_IVehicleSpecification_int_ CATruck::GetSpecification() {
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetSpecification()
  ;
  return CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d38d0 CATruck::GetPhysicsPriority
eVehiclePriority CATruck::GetPhysicsPriority() {
  IVehicle *pIVar1;
  eVehiclePriority physicsPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsPriority = (pIVar1)->GetPhysicsPriority();
  return physicsPriority;
}

// 0x3d3900 CATruck::GetRenderingPriority
eVehiclePriority CATruck::GetRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority renderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  renderingPriority = (pIVar1)->GetRenderingPriority();
  return renderingPriority;
}

// 0x3d3930 CATruck::SFXRenderingPriority
eVehiclePriority CATruck::SFXRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority sFXRenderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  sFXRenderingPriority = (pIVar1)->SFXRenderingPriority();
  return sFXRenderingPriority;
}

// 0x3d3960 CATruck::DissolveMulti
bool CATruck::DissolveMulti(bool b) {
  IVehicle *pIVar1;
  bool dissolveMulti;
  
  if ((this->m_piPartner).m_pPointer != nullptr) {
    (this)->TruckUnHook();
  }
  pIVar1 = (this->m_piVehicle).m_pPointer;
  dissolveMulti = (pIVar1)->DissolveMulti(b);
  return dissolveMulti;
}

// 0x3d39c8 CATruck::GetMulti
PHmulti *CATruck::GetMulti() {
  IVehicle *pIVar1;
  PHmulti *multi;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  multi = (pIVar1)->GetMulti();
  return multi;
}

// 0x3d39f8 CATruck::GetPhysicsObjects
uint CATruck::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {
  IVehicle *pIVar1;
  uint physicsObjects;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsObjects = (pIVar1)->GetPhysicsObjects(list, maxreturn);
  return physicsObjects;
}

// 0x3d3a28 CATruck::SetOverrideIVehicle
void CATruck::SetOverrideIVehicle(struct CAutoPtr_IVehicle_int_ piProxy) {
	this->m_piVehicle.m_pPointer->SetOverrideIVehicle(piProxy);
}

// 0x3d3a58 CATruck::GetBoundingBoxHack
bool CATruck::GetBoundingBoxHack(struct MAv4 &hack) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  AP_SET4(hack.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  return false;
}

// 0x3d3a78 CATruck::SetPhysicsPriority
void CATruck::SetPhysicsPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetPhysicsPriority(pri);
  return;
}

// 0x3d3aa8 CATruck::SetRenderingPriority
void CATruck::SetRenderingPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetRenderingPriority(pri);
  return;
}

// 0x3d3ad8 CATruck::SetCollisionGroup
void CATruck::SetCollisionGroup(uint32 grp) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionGroup(grp);
  return;
}

// 0x3d3b08 CATruck::SetCollisionLineCheckFlags
void CATruck::SetCollisionLineCheckFlags(uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionLineCheckFlags(flags);
  return;
}

// 0x3d3b38 CATruck::GetCollisionGroup
uint32 CATruck::GetCollisionGroup() {
  IVehicle *pIVar1;
  uint32 collisionGroup;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionGroup = (pIVar1)->GetCollisionGroup();
  return collisionGroup;
}

// 0x3d3b68 CATruck::GetCollisionLineCheckFlags
uint32 CATruck::GetCollisionLineCheckFlags() {
  IVehicle *pIVar1;
  uint32 collisionLineCheckFlags;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionLineCheckFlags = (pIVar1)->GetCollisionLineCheckFlags();
  return collisionLineCheckFlags;
}

// 0x3d3b98 CATruck::UseAIOverrideHandling
void CATruck::UseAIOverrideHandling(eCheatSettings cheat) {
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

// 0x3d3c08 CATruck::UseRecordedVehiclePhysics
void CATruck::UseRecordedVehiclePhysics(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->UseRecordedVehiclePhysics(onoff);
  return;
}

// 0x3d3c38 CATruck::InvincibleTyres
void CATruck::InvincibleTyres(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->InvincibleTyres(onoff);
  return;
}

// 0x3d3c68 CATruck::GetPosition
struct MAv4 CATruck::GetPosition() {
	return this->m_piVehicle.m_pPointer->GetPosition();
}

// 0x3d3c98 CATruck::movingObjectWidth
float CATruck::movingObjectWidth() {
  IVehicle *pIVar1;
  float movingObjectWidth2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectWidth2 = (pIVar1)->movingObjectWidth();
  return movingObjectWidth2;
}

// 0x3d3cc8 CATruck::movingObjectLength
float CATruck::movingObjectLength() {
  IVehicle *pIVar1;
  float movingObjectLength2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectLength2 = (pIVar1)->movingObjectLength();
  return movingObjectLength2;
}

// 0x3d3cf8 CATruck::movingObjectHeight
float CATruck::movingObjectHeight() {
  IVehicle *pIVar1;
  float movingObjectHeight2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectHeight2 = (pIVar1)->movingObjectHeight();
  return movingObjectHeight2;
}

// 0x3d3d28 CATruck::IncPhysicalChildren
bool CATruck::IncPhysicalChildren() {
  IVehicle *pIVar1;
  bool incPhysicalChildren;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  incPhysicalChildren = (pIVar1)->IncPhysicalChildren();
  return incPhysicalChildren;
}

// 0x3d3d58 CATruck::DecPhysicalChildren
void CATruck::DecPhysicalChildren() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DecPhysicalChildren();
  return;
}

// 0x3d3d88 CATruck::GetDefaultMutableCollisionShape
struct cMutableCollisionShape *CATruck::GetDefaultMutableCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *defaultMutableCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  defaultMutableCollisionShape = (pIVar1)->GetDefaultMutableCollisionShape();
  return defaultMutableCollisionShape;
}

// 0x3d3db8 CATruck::SwapCollisionShape
void CATruck::SwapCollisionShape(struct cMutableCollisionShape *pShape) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SwapCollisionShape(pShape);
  return;
}

// 0x3d3de8 CATruck::ResetCollisionShape
void CATruck::ResetCollisionShape() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetCollisionShape();
  return;
}

// 0x3d3e18 CATruck::GetCollisionShape
struct cMutableCollisionShape *CATruck::GetCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *collisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionShape = (pIVar1)->GetCollisionShape();
  return collisionShape;
}

// 0x3d3e48 CATruck::TruckSendVehicleManipulationPacket
void CATruck::TruckSendVehicleManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3d3e50 CATruck::TrailerVetManipulationPacket
void CATruck::TrailerVetManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3d3e58 CATruck::TruckContact
void CATruck::TruckContact() {
  return;
}

// 0x3d3e60 CATruck::CanHook
bool CATruck::CanHook() {
  return false;
}

// 0x3d3e68 CATruck::Hooked
bool CATruck::Hooked() {
  return (this->m_piPartner).m_pPointer != nullptr;
}

// 0x3d3e78 CATruck::TrailerHookup
void CATruck::TrailerHookup(struct CAutoPtr_IVehicle_int_ unused0) {
  return;
}

// 0x3d3e80 CATruck::TrailerUnHook
void CATruck::TrailerUnHook() {
  return;
}

// 0x3d3e88 CATruck::GetHookPos
struct MAv4 CATruck::GetHookPos() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  unsigned __int128 auVar1;
  
  AP_LNSET<8,8>(auVar1, 0);
  AP_LNSET<0,8>(auVar1, SUB168(ZEXT416(0x3f800000),0) << 0x20);
  return AP_VEC<MAv4>((auVar1 << 0x40));
}

// 0x3d3eb0 CATruck::RegisterCallback
void CATruck::RegisterCallback(struct CAutoPtr_IHookupCallbackHandler_int_ unused0) {
  return;
}

// 0x3d3eb8 CATruck::UnregisterCallback
void CATruck::UnregisterCallback() {
  return;
}

// 0x3d3ec0 CATrailer::CATrailer
CATrailer::CATrailer() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;

  (this->m_CBHandle).pChain = nullptr;
  (this->m_piPartner).m_pPointer = nullptr;
  this->m_CCState = eCCOn;

  this->m_KSState = eKSDown;

  this->m_DisconnectTimer = 0.0f;
  AP_SET4((this->m_vHookPos).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
}

// 0x3d3fb8 CATrailer::GetReplaySnapshotSizeAndAlignment
struct SSizeAndAlignment CATrailer::GetReplaySnapshotSizeAndAlignment() {
	return this->m_piVehicle.m_pPointer->GetReplaySnapshotSizeAndAlignment();
}

// 0x3d3ff8 CATrailer::SaveReplaySnapshot
void CATrailer::SaveReplaySnapshot(void *pBuffer, unsigned int nSize) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveReplaySnapshot(pBuffer, nSize);
  return;
}

// 0x3d4028 CATrailer::RestoreReplaySnapshot
void CATrailer::RestoreReplaySnapshot(void *pData, void *pData2, float frac) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreReplaySnapshot(pData, pData2, frac);
  return;
}

// 0x3d4058 CATrailer::SetNetworkWrapper
void CATrailer::SetNetworkWrapper(struct cNetworkVehicleTransmitterWrapper *pWrap) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetNetworkWrapper(pWrap);
  return;
}

// 0x3d4088 CATrailer::SetNetworkHandle
void CATrailer::SetNetworkHandle(unsigned int handle) {
  return;
}

// 0x3d4090 CATrailer::GetNetworkHandle
unsigned int CATrailer::GetNetworkHandle() {
  return 0;
}

// 0x3d4098 CATrailer::SetCustomCarData
void CATrailer::SetCustomCarData(struct sCustomCar *pChav, struct cVehicleProperties *pProps, void *pBuffer) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCustomCarData(pChav, pProps, pBuffer);
  return;
}

// 0x3d40c8 CATrailer::GetCustomCarData
struct sCustomCar *CATrailer::GetCustomCarData() {
  IVehicle *pIVar1;
  sCustomCar *customCarData;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  customCarData = (pIVar1)->GetCustomCarData();
  return customCarData;
}

// 0x3d40f8 CATrailer::GetVehicleProperties
struct cVehicleProperties *CATrailer::GetVehicleProperties() {
  IVehicle *pIVar1;
  cVehicleProperties *vehicleProperties;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleProperties = (pIVar1)->GetVehicleProperties();
  return vehicleProperties;
}

// 0x3d4128 CATrailer::RestoreDamage
void CATrailer::RestoreDamage(void *creationdata) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->RestoreDamage(creationdata);
  return;
}

// 0x3d4158 CATrailer::ResetDamage
void CATrailer::ResetDamage() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetDamage();
  return;
}

// 0x3d4188 CATrailer::SetTint
void CATrailer::SetTint(uint32 colour) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTint(colour);
  return;
}

// 0x3d41b8 CATrailer::GetTint
uint32 CATrailer::GetTint() {
  IVehicle *pIVar1;
  uint32 tint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  tint = (pIVar1)->GetTint();
  return tint;
}

// 0x3d41e8 CATrailer::SetIValue
void CATrailer::SetIValue(eIValue val, float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetIValue(val, f);
  return;
}

// 0x3d4218 CATrailer::ApplyImpulseAtCOG
void CATrailer::ApplyImpulseAtCOG(MAv4ref impulse, MAv4ref torque) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtCOG(impulse, torque);
  return;
}

// 0x3d4248 CATrailer::ApplyImpulseAtPoint
void CATrailer::ApplyImpulseAtPoint(MAv4ref impulse, MAv4ref point) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyImpulseAtPoint(impulse, point);
  return;
}

// 0x3d4278 CATrailer::ApplyPhysicsState
void CATrailer::ApplyPhysicsState(struct IOverridePhysics__cMaskedSnapshot *pState) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ApplyPhysicsState(pState);
  return;
}

// 0x3d42a8 CATrailer::SendManipulationPacket
void CATrailer::SendManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3d42b0 CATrailer::IsUnderForcedControls
bool CATrailer::IsUnderForcedControls() {
  return false;
}

// 0x3d42b8 CATrailer::ForceControls
void CATrailer::ForceControls(bool onoff, struct SVehicleManipulationPacket *ppkt) {
	this->m_piVehicle.m_pPointer->ForceControls(onoff, ppkt);
}

// 0x3d42e8 CATrailer::GetHornVolume
MAreal CATrailer::GetHornVolume() {
	return this->m_piVehicle.m_pPointer->GetHornVolume();
}

// 0x3d4318 CATrailer::PostPhysicsStep
void CATrailer::PostPhysicsStep() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->PostPhysicsStep();
  return;
}

// 0x3d4348 CATrailer::SetLodHint
void CATrailer::SetLodHint(ELodHint eLodHint) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetLodHint(eLodHint);
  return;
}

// 0x3d4378 CATrailer::GetLodHint
ELodHint CATrailer::GetLodHint() {
  IVehicle *pIVar1;
  ELodHint lodHint;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  lodHint = (pIVar1)->GetLodHint();
  return lodHint;
}

// 0x3d43a8 CATrailer::HowWereYouDrawn
ELodType CATrailer::HowWereYouDrawn() {
  IVehicle *pIVar1;
  ELodType howWereYouDrawn;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  howWereYouDrawn = (pIVar1)->HowWereYouDrawn();
  return howWereYouDrawn;
}

// 0x3d43d8 CATrailer::SetPhysicsState
bool CATrailer::SetPhysicsState(eVehicleMainPhysicsState in) {
  IVehicle *pIVar1;
  bool setPhysicsState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  setPhysicsState = (pIVar1)->SetPhysicsState(in);
  return setPhysicsState;
}

// 0x3d4408 CATrailer::MakeStatic
bool CATrailer::MakeStatic() {
  IVehicle *pIVar1;
  bool makeStatic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeStatic = (pIVar1)->MakeStatic();
  return makeStatic;
}

// 0x3d4438 CATrailer::MakeDynamic
bool CATrailer::MakeDynamic() {
  IVehicle *pIVar1;
  bool makeDynamic;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  makeDynamic = (pIVar1)->MakeDynamic();
  return makeDynamic;
}

// 0x3d4468 CATrailer::MakeInfiniteMass
bool CATrailer::MakeInfiniteMass() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->MakeInfiniteMass()
  ;
  return bVar3;
}

// 0x3d4498 CATrailer::GetCreationDataSizeAndAlignment
struct SSizeAndAlignment CATrailer::GetCreationDataSizeAndAlignment(uint32 flags) {
	return this->m_piVehicle.m_pPointer->GetCreationDataSizeAndAlignment(flags);
}

// 0x3d44d8 CATrailer::SaveCreationData
void CATrailer::SaveCreationData(void *pBuffer, unsigned int nSize, uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SaveCreationData(pBuffer, nSize, flags);
  return;
}

// 0x3d4508 CATrailer::GetCreationDataSize
size_t CATrailer::GetCreationDataSize() {
  IVehicle *pIVar1;
  size_t creationDataSize;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataSize = (pIVar1)->GetCreationDataSize();
  return creationDataSize;
}

// 0x3d4538 CATrailer::GetCreationDataVersion
uint32 CATrailer::GetCreationDataVersion() {
  IVehicle *pIVar1;
  uint32 creationDataVersion;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  creationDataVersion = (pIVar1)->GetCreationDataVersion();
  return creationDataVersion;
}

// 0x3d4568 CATrailer::QueryVehicleDamage
MAreal CATrailer::QueryVehicleDamage(bool undriveablefull) {
  IVehicle *pIVar1;
  MAreal queryVehicleDamage;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamage = (pIVar1)->QueryVehicleDamage(undriveablefull);
  return queryVehicleDamage;
}

// 0x3d4598 CATrailer::QueryVehicleDamageInternal
MAreal CATrailer::QueryVehicleDamageInternal() {
  IVehicle *pIVar1;
  MAreal queryVehicleDamageInternal;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDamageInternal = (pIVar1)->QueryVehicleDamageInternal();
  return queryVehicleDamageInternal;
}

// 0x3d45c8 CATrailer::QueryVehicleDeathState
eVehicleDeathState CATrailer::QueryVehicleDeathState() {
  IVehicle *pIVar1;
  eVehicleDeathState queryVehicleDeathState;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  queryVehicleDeathState = (pIVar1)->QueryVehicleDeathState();
  return queryVehicleDeathState;
}

// 0x3d45f8 CATrailer::ForceBreakdown
void CATrailer::ForceBreakdown() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceBreakdown();
  return;
}

// 0x3d4628 CATrailer::GetDamagePart
struct IVehicleDamagePart *CATrailer::GetDamagePart(int32 index) {
  IVehicle *pIVar1;
  IVehicleDamagePart *damagePart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  damagePart = (pIVar1)->GetDamagePart(index);
  return damagePart;
}

// 0x3d4658 CATrailer::GetMovingPart
struct IVehicleMovingPart *CATrailer::GetMovingPart(int32 index) {
  IVehicle *pIVar1;
  IVehicleMovingPart *movingPart;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingPart = (pIVar1)->GetMovingPart(index);
  return movingPart;
}

// 0x3d4688 CATrailer::IsWheelShot
bool CATrailer::IsWheelShot(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelShot;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelShot = (pIVar1)->IsWheelShot(i);
  return isWheelShot;
}

// 0x3d46b8 CATrailer::IsWheelDetached
bool CATrailer::IsWheelDetached(eWheelIndex i) {
  IVehicle *pIVar1;
  bool isWheelDetached;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isWheelDetached = (pIVar1)->IsWheelDetached(i);
  return isWheelDetached;
}

// 0x3d46e8 CATrailer::GetWheelContactPosition
struct MAv4 CATrailer::GetWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3d4718 CATrailer::GetWheelCentrePosition
struct MAv4 CATrailer::GetWheelCentrePosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetWheelCentrePosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3d4748 CATrailer::GetDamageWheelContactPosition
struct MAv4 CATrailer::GetDamageWheelContactPosition(eWheelIndex i) {
  IVehicle *pIVar1;
  MAv4 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetDamageWheelContactPosition(i);
  return AP_VEC<MAv4>(MVar3.m_Vector);
}

// 0x3d4778 CATrailer::MoveAMovingPart
void CATrailer::MoveAMovingPart(int32 index, struct MAm4 &T, bool bOverride, bool bID) {
	auto *T__p = &T;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->MoveAMovingPart(index, *(T__p), bOverride, bID);
  return;
}

// 0x3d47a8 CATrailer::ForceDPStateChange
void CATrailer::ForceDPStateChange(int32 dpid, eState newstate, PHobject *pLinkMeInstead, bool nofragments) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForceDPStateChange(dpid, newstate, pLinkMeInstead, nofragments);
  return;
}

// 0x3d47d8 CATrailer::GetFlattenedPartTransform
void CATrailer::GetFlattenedPartTransform(int32 partindex, struct MAm4 &out) {
	auto *out__p = &out;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetFlattenedPartTransform(partindex, *(out__p));
  return;
}

// 0x3d4808 CATrailer::GetDoorOpenPosition
float CATrailer::GetDoorOpenPosition(int32 partID, ePartSubType partST, bool &isheoff, struct sDoorAnimationState *pDoorAnimationState) {
	auto *isheoff__p = &isheoff;
  IVehicle *pIVar1;
  float fVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  fVar3 = (pIVar1)->GetDoorOpenPosition(partID, partST, *(isheoff__p), pDoorAnimationState);
  return fVar3;
}

// 0x3d4838 CATrailer::IsDoorBlocked
bool CATrailer::IsDoorBlocked(ePartSubType stype, float atposition) {
  IVehicle *pIVar1;
  bool isDoorBlocked;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDoorBlocked = (pIVar1)->IsDoorBlocked(stype, atposition);
  return isDoorBlocked;
}

// 0x3d4868 CATrailer::ExpandedBoundingBoxCheck
uint CATrailer::ExpandedBoundingBoxCheck(float scale, struct PHWorlCollisionResult *resultlist, MAint maxresults) {
  IVehicle *pIVar1;
  uint expandedBoundingBoxCheck;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  expandedBoundingBoxCheck = (pIVar1)->ExpandedBoundingBoxCheck(scale, resultlist, maxresults);
  return expandedBoundingBoxCheck;
}

// 0x3d4898 CATrailer::IsImmobilised
bool CATrailer::IsImmobilised() {
  IVehicle *pIVar1;
  bool isImmobilised;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isImmobilised = (pIVar1)->IsImmobilised();
  return isImmobilised;
}

// 0x3d48c8 CATrailer::IsDead
bool CATrailer::IsDead() {
  IVehicle *pIVar1;
  bool isDead;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  isDead = (pIVar1)->IsDead();
  return isDead;
}

// 0x3d48f8 CATrailer::GetVehicleWidth
float CATrailer::GetVehicleWidth() {
  IVehicle *pIVar1;
  float vehicleWidth;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleWidth = (pIVar1)->GetVehicleWidth();
  return vehicleWidth;
}

// 0x3d4928 CATrailer::GetVehicleSize
struct MAv3 CATrailer::GetVehicleSize() {
  IVehicle *pIVar1;
  MAv3 MVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  MVar3 = (pIVar1)->GetVehicleSize();
  return AP_VEC<MAv3>(MVar3.m_Vector);
}

// 0x3d4958 CATrailer::GetVehicleChassisBaseHeight
float CATrailer::GetVehicleChassisBaseHeight() {
  IVehicle *pIVar1;
  float vehicleChassisBaseHeight;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  vehicleChassisBaseHeight = (pIVar1)->GetVehicleChassisBaseHeight();
  return vehicleChassisBaseHeight;
}

// 0x3d4988 CATrailer::RegisterBulletHit
bool CATrailer::RegisterBulletHit(struct MAv4 &hitpoint, struct MAv4 &hitnorm, float distance, float d1, float d2, float d3) {
	auto *hitpoint__p = &hitpoint;
	auto *hitnorm__p = &hitnorm;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RegisterBulletHit(*(hitpoint__p), *(hitnorm__p), distance, d1, d2, d3);
  return bVar3;
}

// 0x3d49b8 CATrailer::Explode
void CATrailer::Explode() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piPartner).m_pPointer;
  if (pIVar1 == nullptr) {
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  else {
    (pIVar1)->TruckUnHook();
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  (pIVar1)->Explode();
  return;
}

// 0x3d4a10 CATrailer::Kaboom
void CATrailer::Kaboom() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piPartner).m_pPointer;
  if (pIVar1 == nullptr) {
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  else {
    (pIVar1)->TruckUnHook();
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  (pIVar1)->Kaboom();
  return;
}

// 0x3d4a68 CATrailer::ReleaseRTModel
bool CATrailer::ReleaseRTModel(struct MAv4 &refpos) {
	auto *refpos__p = &refpos;
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseRTModel(*(refpos__p));
  return bVar3;
}

// 0x3d4a98 CATrailer::NumRTModelsHeld
uint CATrailer::NumRTModelsHeld() {
  IVehicle *pIVar1;
  uint numRTModelsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  numRTModelsHeld = (pIVar1)->NumRTModelsHeld();
  return numRTModelsHeld;
}

// 0x3d4ac8 CATrailer::BulletHolder
void *CATrailer::BulletHolder() {
  IVehicle *pIVar1;
  void *bulletHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletHolder = (pIVar1)->BulletHolder();
  return bulletHolder;
}

// 0x3d4af8 CATrailer::BulletsHeld
uint CATrailer::BulletsHeld() {
  IVehicle *pIVar1;
  uint bulletsHeld;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bulletsHeld = (pIVar1)->BulletsHeld();
  return bulletsHeld;
}

// 0x3d4b28 CATrailer::ReleaseBulletHolder
void CATrailer::ReleaseBulletHolder() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ReleaseBulletHolder();
  return;
}

// 0x3d4b58 CATrailer::ReleaseDamageSectionHolder
bool CATrailer::ReleaseDamageSectionHolder() {
  IVehicle *pIVar1;
  bool releaseDamageSectionHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseDamageSectionHolder = (pIVar1)->ReleaseDamageSectionHolder();
  return releaseDamageSectionHolder;
}

// 0x3d4b88 CATrailer::ReleaseMovingPartHolder
bool CATrailer::ReleaseMovingPartHolder() {
  IVehicle *pIVar1;
  bool releaseMovingPartHolder;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseMovingPartHolder = (pIVar1)->ReleaseMovingPartHolder();
  return releaseMovingPartHolder;
}

// 0x3d4bb8 CATrailer::ReleaseAnimatingPanelManager
bool CATrailer::ReleaseAnimatingPanelManager() {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->ReleaseAnimatingPanelManager()
  ;
  return bVar3;
}

// 0x3d4be8 CATrailer::ReleaseCollisionShape
bool CATrailer::ReleaseCollisionShape() {
  IVehicle *pIVar1;
  bool releaseCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  releaseCollisionShape = (pIVar1)->ReleaseCollisionShape();
  return releaseCollisionShape;
}

// 0x3d4c18 CATrailer::ActivateLamp
void CATrailer::ActivateLamp(ePartSubType type, bool b, bool o) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ActivateLamp(type, b, o);
  return;
}

// 0x3d4c48 CATrailer::DisableBrakeSound
void CATrailer::DisableBrakeSound(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DisableBrakeSound(b);
  return;
}

// 0x3d4c78 CATrailer::SetEngineTweak
void CATrailer::SetEngineTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetEngineTweak(f);
  return;
}

// 0x3d4ca8 CATrailer::SetTractionTweak
void CATrailer::SetTractionTweak(float f) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetTractionTweak(f);
  return;
}

// 0x3d4cd8 CATrailer::GetHandling
struct CAutoPtr_IHandling_int_ CATrailer::GetHandling() {
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetHandling();
  return CAutoPtr_IHandling_int_{(decltype(CAutoPtr_IHandling_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d4d08 CATrailer::GetSoundData
void CATrailer::GetSoundData(struct VEHICLE_SOUND_DATA2 &soundData) {
	auto *soundData__p = &soundData;
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->GetSoundData(*(soundData__p));
  return;
}

// 0x3d4d38 CATrailer::SetDriver
void CATrailer::SetDriver(struct CAutoPtr_ICharacter_int_ driver, bool bCanBeDetached) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetDriver(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(driver.m_pPointer)}, bCanBeDetached);
  return;
}

// 0x3d4d68 CATrailer::GetDriver
struct CAutoPtr_ICharacter_int_ CATrailer::GetDriver() {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetDriver();
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d4d98 CATrailer::AddPassenger
bool CATrailer::AddPassenger(struct CAutoPtr_ICharacter_int_ piChar, bool bCanBeDetached) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->AddPassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)}, bCanBeDetached);
  return bVar3;
}

// 0x3d4dc8 CATrailer::RemovePassenger
bool CATrailer::RemovePassenger(struct CAutoPtr_ICharacter_int_ piChar) {
  IVehicle *pIVar1;
  bool bVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  bVar3 = (pIVar1)->RemovePassenger(CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(piChar.m_pPointer)});
  return bVar3;
}

// 0x3d4df8 CATrailer::GetPassengers
uint CATrailer::GetPassengers(struct CAutoPtr_ICharacter_int_ *pCharacters, uint max_) {
  IVehicle *pIVar1;
  uint passengers;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  passengers = (pIVar1)->GetPassengers(pCharacters, max_);
  return passengers;
}

// 0x3d4e28 CATrailer::GetPassenger
struct CAutoPtr_ICharacter_int_ CATrailer::GetPassenger(EVehicleDoor passengerDoor) {
  IVehicle *pIVar1;
  CAutoPtr_ICharacter_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetPassenger(passengerDoor);
  return CAutoPtr_ICharacter_int_{(decltype(CAutoPtr_ICharacter_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d4e58 CATrailer::ForcePark
void CATrailer::ForcePark(bool b) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ForcePark(b);
  return;
}

// 0x3d4e88 CATrailer::GetSpecification
struct CAutoPtr_const_IVehicleSpecification_int_ CATrailer::GetSpecification() {
  IVehicle *pIVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar3;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetSpecification()
  ;
  return CAutoPtr_const_IVehicleSpecification_int_{(decltype(CAutoPtr_const_IVehicleSpecification_int_::m_pPointer))(CVar3.m_pPointer)};
}

// 0x3d4eb8 CATrailer::SetPhysicsPriority
void CATrailer::SetPhysicsPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetPhysicsPriority(pri);
  return;
}

// 0x3d4ee8 CATrailer::SetRenderingPriority
void CATrailer::SetRenderingPriority(eVehiclePriority pri) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetRenderingPriority(pri);
  return;
}

// 0x3d4f18 CATrailer::SetCollisionGroup
void CATrailer::SetCollisionGroup(uint32 grp) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionGroup(grp);
  return;
}

// 0x3d4f48 CATrailer::SetCollisionLineCheckFlags
void CATrailer::SetCollisionLineCheckFlags(uint32 flags) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SetCollisionLineCheckFlags(flags);
  return;
}

// 0x3d4f78 CATrailer::GetCollisionGroup
uint32 CATrailer::GetCollisionGroup() {
  IVehicle *pIVar1;
  uint32 collisionGroup;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionGroup = (pIVar1)->GetCollisionGroup();
  return collisionGroup;
}

// 0x3d4fa8 CATrailer::GetCollisionLineCheckFlags
uint32 CATrailer::GetCollisionLineCheckFlags() {
  IVehicle *pIVar1;
  uint32 collisionLineCheckFlags;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionLineCheckFlags = (pIVar1)->GetCollisionLineCheckFlags();
  return collisionLineCheckFlags;
}

// 0x3d4fd8 CATrailer::UseAIOverrideHandling
void CATrailer::UseAIOverrideHandling(eCheatSettings cheat) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->UseAIOverrideHandling(cheat);
  return;
}

// 0x3d5008 CATrailer::UseRecordedVehiclePhysics
void CATrailer::UseRecordedVehiclePhysics(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->UseRecordedVehiclePhysics(onoff);
  return;
}

// 0x3d5038 CATrailer::InvincibleTyres
void CATrailer::InvincibleTyres(bool onoff) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->InvincibleTyres(onoff);
  return;
}

// 0x3d5068 CATrailer::GetPosition
struct MAv4 CATrailer::GetPosition() {
	return this->m_piVehicle.m_pPointer->GetPosition();
}

// 0x3d5098 CATrailer::movingObjectWidth
float CATrailer::movingObjectWidth() {
  IVehicle *pIVar1;
  float movingObjectWidth2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectWidth2 = (pIVar1)->movingObjectWidth();
  return movingObjectWidth2;
}

// 0x3d50c8 CATrailer::movingObjectLength
float CATrailer::movingObjectLength() {
  IVehicle *pIVar1;
  float movingObjectLength2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectLength2 = (pIVar1)->movingObjectLength();
  return movingObjectLength2;
}

// 0x3d50f8 CATrailer::movingObjectHeight
float CATrailer::movingObjectHeight() {
  IVehicle *pIVar1;
  float movingObjectHeight2;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  movingObjectHeight2 = (pIVar1)->movingObjectHeight();
  return movingObjectHeight2;
}

// 0x3d5128 CATrailer::IncPhysicalChildren
bool CATrailer::IncPhysicalChildren() {
  IVehicle *pIVar1;
  bool incPhysicalChildren;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  incPhysicalChildren = (pIVar1)->IncPhysicalChildren();
  return incPhysicalChildren;
}

// 0x3d5158 CATrailer::DecPhysicalChildren
void CATrailer::DecPhysicalChildren() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->DecPhysicalChildren();
  return;
}

// 0x3d5188 CATrailer::GetDefaultMutableCollisionShape
struct cMutableCollisionShape *CATrailer::GetDefaultMutableCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *defaultMutableCollisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  defaultMutableCollisionShape = (pIVar1)->GetDefaultMutableCollisionShape();
  return defaultMutableCollisionShape;
}

// 0x3d51b8 CATrailer::SwapCollisionShape
void CATrailer::SwapCollisionShape(struct cMutableCollisionShape *pShape) {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SwapCollisionShape(pShape);
  return;
}

// 0x3d51e8 CATrailer::ResetCollisionShape
void CATrailer::ResetCollisionShape() {
  IVehicle *pIVar1;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->ResetCollisionShape();
  return;
}

// 0x3d5218 CATrailer::GetCollisionShape
struct cMutableCollisionShape *CATrailer::GetCollisionShape() {
  IVehicle *pIVar1;
  cMutableCollisionShape *collisionShape;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  collisionShape = (pIVar1)->GetCollisionShape();
  return collisionShape;
}

// 0x3d5248 CATrailer::GetPhysicsPriority
eVehiclePriority CATrailer::GetPhysicsPriority() {
  IVehicle *pIVar1;
  eVehiclePriority physicsPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsPriority = (pIVar1)->GetPhysicsPriority();
  return physicsPriority;
}

// 0x3d5278 CATrailer::GetRenderingPriority
eVehiclePriority CATrailer::GetRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority renderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  renderingPriority = (pIVar1)->GetRenderingPriority();
  return renderingPriority;
}

// 0x3d52a8 CATrailer::SFXRenderingPriority
eVehiclePriority CATrailer::SFXRenderingPriority() {
  IVehicle *pIVar1;
  eVehiclePriority sFXRenderingPriority;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  sFXRenderingPriority = (pIVar1)->SFXRenderingPriority();
  return sFXRenderingPriority;
}

// 0x3d52d8 CATrailer::DissolveMulti
bool CATrailer::DissolveMulti(bool b) {
  IVehicle *pIVar1;
  bool dissolveMulti;
  
  pIVar1 = (this->m_piPartner).m_pPointer;
  if (pIVar1 == nullptr) {
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  else {
    (pIVar1)->TruckUnHook();
    pIVar1 = (this->m_piVehicle).m_pPointer;
  }
  dissolveMulti = (pIVar1)->DissolveMulti(b);
  return dissolveMulti;
}

// 0x3d5340 CATrailer::GetMulti
PHmulti *CATrailer::GetMulti() {
  IVehicle *pIVar1;
  PHmulti *multi;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  multi = (pIVar1)->GetMulti();
  return multi;
}

// 0x3d5370 CATrailer::GetPhysicsObjects
uint CATrailer::GetPhysicsObjects(PHbaseObj **list, uint maxreturn) {
  IVehicle *pIVar1;
  uint physicsObjects;
  
  pIVar1 = (this->m_piVehicle).m_pPointer;
  physicsObjects = (pIVar1)->GetPhysicsObjects(list, maxreturn);
  return physicsObjects;
}

// 0x3d53a0 CATrailer::SetOverrideIVehicle
void CATrailer::SetOverrideIVehicle(struct CAutoPtr_IVehicle_int_ piProxy) {
	this->m_piVehicle.m_pPointer->SetOverrideIVehicle(piProxy);
}

// 0x3d53d0 CATrailer::GetBoundingBoxHack
bool CATrailer::GetBoundingBoxHack(struct MAv4 &hack) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  AP_SET4(hack.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  return false;
}

// 0x3d53f0 CATrailer::TruckSendVehicleManipulationPacket
void CATrailer::TruckSendVehicleManipulationPacket(struct SVehicleManipulationPacket &pkt) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleManipulationPacket pkt2;
	auto *pkt__p = &pkt;
  IVehicle *pIVar1;
  ulong uVar3;
  SVehicleManipulationPacket pkt2;
  
  pkt2.fThrust = pkt__p->fThrust;
  pkt2.fSteerValue = pkt__p->fSteerValue;
  AP_LNSET<0,4>(uVar3, pkt__p->fBurnout);
  AP_LNSET<4,4>(uVar3, pkt__p->fHornVolume);
  pkt2.fLeanFB = pkt__p->fLeanFB;
  pkt2.bHandbrake = pkt__p->bHandbrake;
  pkt2.bNitro = pkt__p->bNitro;
  pkt2.bAction1 = pkt__p->bAction1;
  pkt2.bBrakeIsPressed = pkt__p->bBrakeIsPressed;
  AP_LNSET<8,8>(pkt2, uVar3 & 0xffffffff00000000);
  pIVar1 = (this->m_piVehicle).m_pPointer;
  (pIVar1)->SendManipulationPacketInternal(pkt2)
  ;
  return;
}

// 0x3d5458 CATrailer::TrailerVetManipulationPacket
void CATrailer::TrailerVetManipulationPacket(struct SVehicleManipulationPacket &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3d5460 CATrailer::VehicleIsInsideTrailer
bool CATrailer::VehicleIsInsideTrailer(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CATrailer *pToCopy;
	// struct CATrailer *from;
	// struct CATrailer *p;
	// struct IVehicle *from;
	// PHobject *pObjT;
	// struct PHcollisionModel *pColT;
	PHobject *pObj = static_cast<IHandlingInternal *>(this->GetHandling().m_pPointer)->GetPhysicsObject();
	if (pObj == nullptr)
		return false;
	struct PHcollisionModel *pCol = phObjectModelGet((OBobject *)pObj);
	if (pCol == nullptr)
		return false;
	return nTrailerMissionSpecial__VehicleBIsInsideVehicleA2(pObj, pCol, piVehicle);
}

// 0x3d54e8 CATrailer::GetCargoBayDoorsOpenFraction
MAreal CATrailer::GetCargoBayDoorsOpenFraction() {
  return 0.0f;
}

// 0x3d54f8 CATrailer::GetSlidingDoorsOpenFraction
MAreal CATrailer::GetSlidingDoorsOpenFraction() {
  return 0.0f;
}

// 0x3d5508 CATrailer::TruckContact
void CATrailer::TruckContact() {
  if (0.0f < this->m_DisconnectTimer) {
    this->m_DisconnectTimer = 2.5f;
  }
  return;
}

// 0x3d5538 CATrailer::CanHook
bool CATrailer::CanHook() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_KSState != eKSUp) && (this->m_DisconnectTimer == 0.0f)) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x3d5568 CATrailer::Hooked
bool CATrailer::Hooked() {
  return (this->m_piPartner).m_pPointer != nullptr;
}

// 0x3d5578 CATrailer::TrailerHookup
void CATrailer::TrailerHookup(struct CAutoPtr_IVehicle_int_ pTo) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	// struct cVehicleProperties *pParams;
	// struct sSimpleInstruction_eMsgDisallowMulti_ msg;
	// struct sPanelFlagInstruction_eMsgPanelNoLoose_ msg2;
	// struct sPanelFlagInstruction_eMsgPanelNoDetach_ msg3;
	// struct sDisappearPanelInstruction msg;
	// struct MAv3 newMOI;
	// uint128_t t1;
	// uint128_t t2;
	// struct CATrailer *pToCopy;
	// struct CATrailer *from;
	// struct CATrailer *p;
	// struct IVehicle *from;
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar3;
  OBobject *pObj;
  cVehicleProperties *pParams;
  PHmulti *pPVar6;
  float fVar7;
  float fVar8;
  sPanelFlagInstruction_eMsgPanelNoLoose_ msg2;
  sPanelFlagInstruction_eMsgPanelNoDetach_ msg3;
  sDisappearPanelInstruction msg;
  MAv3 newMOI;
  IVehicleMessage aIStack_30 [4];
  
  (this->m_piPartner).m_pPointer = pTo.m_pPointer;
  this->m_KSState = eKSUp;
  if (this->m_FPDSID[0] != -1) {
    msg2.data.panelid = PST_KICKSTAND;
    msg2.msgid = eMsgPanelNoLoose;
    msg2.data.onoff = true;
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&msg2));
    msg3.data.panelid = PST_KICKSTAND;
    msg3.msgid = eMsgPanelNoDetach;
    msg3.data.onoff = true;
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&msg3));
    msg.data.panelid = (uint16)this->m_FPDSID[0];
    msg.msgid = eMsgDisappearPanel;
    msg.data.onoff = 0;
    pIVar1 = (this->m_piVehicle).m_pPointer;
    (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&msg));
  }
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetHandling();
  pObj = (OBobject *)((IHandlingInternal *)(CVar3.m_pPointer))->GetPhysicsObject();
  this->SetCollisionModel(pObj);
  pIVar1 = (this->m_piVehicle).m_pPointer;
  pParams = (pIVar1)->GetVehicleProperties();
  pIVar1 = (this->m_piVehicle).m_pPointer;
  pPVar6 = (pIVar1)->GetMulti();
  if (pPVar6 == (PHmulti *)0x0) {
    fVar8 = BITCAST(float,pParams->m_TweakVals[0x1c].data);
    fVar7 = BITCAST(float,pParams->m_TweakVals[0x1a].data);
    AP_F4(newMOI.m_Vector)[2] = BITCAST(float,pParams->m_TweakVals[0x11].data) * fVar8 * fVar7;
    AP_F4(newMOI.m_Vector)[0] = BITCAST(float,pParams->m_TweakVals[0xf].data) * fVar8 * fVar7;
    AP_F4(newMOI.m_Vector)[1] = BITCAST(float,pParams->m_TweakVals[0x10].data) * fVar8 * fVar7;
    AP_F4(newMOI.m_Vector)[3] = 0.0f;
    phObjectMassTensorSet(pObj,&newMOI);
  }
  ((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::HookUp(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(this)});
  pIVar1 = (this->m_piVehicle).m_pPointer;
  aIStack_30[0].msgid = eMsgDisallowMulti;
  (pIVar1)->SendVehicleMessage((aIStack_30)[0]);
  return;
}

// 0x3d5750 CATrailer::TrailerUnHook
void CATrailer::TrailerUnHook() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObj;
	// struct MAv3 trvel;
	// struct cVehicleProperties *pParams;
	// struct sSimpleInstruction_eMsgAllowMulti_ msg;
	// struct MAv3 dummy;
	// MAreal result;
	// struct sDisappearPanelInstruction msg;
	// struct MAv3 newMOI;
	// uint128_t t1;
	// uint128_t t2;
	// struct CATrailer *pToCopy;
	// struct CATrailer *from;
	// struct CATrailer *p;
	// struct IVehicle *from;
  IVehicle *pIVar1;
  CAutoPtr_IHandling_int_ CVar3;
  OBobject *pObj;
  cVehicleProperties *pParams;
  PHmulti *pPVar6;
  float fVar7;
  sDisappearPanelInstruction msg;
  MAv3 trvel;
  MAv3 newMOI;
  IVehicleMessage aIStack_30 [4];
  
  (this->m_piPartner).m_pPointer = (IVehicle *)0x0;
  pIVar1 = (this->m_piVehicle).m_pPointer;
  CVar3 = (pIVar1)->GetHandling();
  pObj = (OBobject *)((IHandlingInternal *)(CVar3.m_pPointer))->GetPhysicsObject();
  phObjectGetVelocity(pObj,&trvel);
  if (AP_F4(trvel.m_Vector)[0] * AP_F4(trvel.m_Vector)[0] + AP_F4(trvel.m_Vector)[1] * AP_F4(trvel.m_Vector)[1] + AP_F4(trvel.m_Vector)[2] * AP_F4(trvel.m_Vector)[2] <= 40000.0f) {
    if (this->m_FPDSID[0] != -1) {
      msg.data.panelid = (uint16)this->m_FPDSID[0];
      msg.data.onoff = 1;
      msg.msgid = eMsgDisappearPanel;
      pIVar1 = (this->m_piVehicle).m_pPointer;
      (pIVar1)->SendVehicleMessage(*((IVehicleMessage *)&msg));
    }
    this->m_KSState = eKSDown;
    this->SetCollisionModel(pObj);
    this->m_DisconnectTimer = 2.5f;
  }
  pIVar1 = (this->m_piVehicle).m_pPointer;
  pParams = (pIVar1)->GetVehicleProperties();
  pIVar1 = (this->m_piVehicle).m_pPointer;
  pPVar6 = (pIVar1)->GetMulti();
  if (pPVar6 == (PHmulti *)0x0) {
    fVar7 = BITCAST(float,pParams->m_TweakVals[0x1a].data);
    AP_F4(newMOI.m_Vector)[2] = BITCAST(float,pParams->m_TweakVals[0x11].data) * fVar7;
    AP_F4(newMOI.m_Vector)[0] = BITCAST(float,pParams->m_TweakVals[0xf].data) * fVar7;
    AP_F4(newMOI.m_Vector)[1] = BITCAST(float,pParams->m_TweakVals[0x10].data) * fVar7;
    AP_F4(newMOI.m_Vector)[3] = 0.0f;
    phObjectMassTensorSet(pObj,&newMOI);
  }
  ((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::UnHook(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(this)});
  pIVar1 = (this->m_piVehicle).m_pPointer;
  aIStack_30[0].msgid = eMsgAllowMulti;
  (pIVar1)->SendVehicleMessage((aIStack_30)[0]);
  return;
}

// 0x3d5910 CATrailer::GetHookPos
struct MAv4 CATrailer::GetHookPos() {
  return AP_VEC<MAv4>(*&(this->m_vHookPos).m_Vector);
}

// 0x3d5918 CATrailer::SetCollisionModel
void CATrailer::SetCollisionModel(OBobject *unused0) {
  cMutableCollisionShape *pcVar1;
  IVehicle *pIVar2;
  
  pcVar1 = this->m_pMAltCol[this->m_KSState][this->m_CCState];
  if (pcVar1 == nullptr) {
    pIVar2 = (this->m_piVehicle).m_pPointer;
    (pIVar2)->ResetCollisionShape();
  }
  else {
    pIVar2 = (this->m_piVehicle).m_pPointer;
    (pIVar2)->SwapCollisionShape(pcVar1);
  }
  return;
}

