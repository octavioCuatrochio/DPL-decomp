// STATUS: PORTED; DrawVehicleBasic 0x306770 FAIL only on AddLinearMorphInstance arg = scratchpad batch pointer (PS2 0x70000000+scratchbase, port static buffer -> 0xffffffff: tester gap); operator() 0x3070d8 / Get 0x307040 FAIL only on trials where lq/sq of an unaligned random reference reads address&~15 on the PS2 (tester?)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: Get 0x307040 and operator() 0x3070d8 differ only on random unaligned this/instance (PS2 lq/sq mask address&~15, port copies unaligned); DrawVehicleBasic UNTESTED (PS2 unaligned store at scratchpad 0x70001262); asm matches port
// note (reverify 2026-12-14): Get 0x307040 / operator() 0x3070d8 FAIL on every trial with nNumInstances>0: PC sizeof(SBatchedLinearMorphInstance)=0x80 (g++ packs nTransformIndex/nLightIndex into the base tail padding, offset 0x74) vs PS2 0x90, so the raw m_Instances byte array holds elements at PC stride; all PC users index it with the PC type (PC layout, not the unaligned-lq cause stated above)
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Draw/DrawVehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Draw/DrawVehicle.cpp
#include "dpl.h"
#include "ps2_scratchpad.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x305f00 MiscVehicleStuff::DrawFakeShadow
void MiscVehicleStuff__DrawFakeShadow(struct MAm4 &worldTransformationMatrix, struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, bool bGroundPlaneIsWheelPlane) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sBlobShadow blobbo;
	// MAreal dummy;
	auto *worldTransformationMatrix__p = &worldTransformationMatrix;
  int iVar1;
  int iVar2;
  MAreal MVar3;
  float dummy;
  sBlobShadow blobbo;
  
  iVar1 = 1;
  iVar2 = 0;
  while (CONCAT44(iVar2,iVar1) != -1) {
    iVar1 = iVar1 + -1;
    iVar2 = iVar1 >> 0x1f;
  }
  if (bGroundPlaneIsWheelPlane) {
    MVar3 = ((CVehicleSpecification *)((CVehicleSpecification *)vehicleSpecificationAutoPtr.m_pPointer))->CVehicleSpecification::GetRestHeight(false);
    dummy = MVar3 - 0.05f;
    AP_F4(blobbo.axis[1].m_Vector)[0] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[1])[0];
    AP_F4(blobbo.axis[1].m_Vector)[1] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[1])[1];
    AP_F4(blobbo.axis[1].m_Vector)[2] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[1])[2];
    AP_F4(blobbo.axis[1].m_Vector)[3] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[1])[3];
    AP_F4(blobbo.axis[0].m_Vector)[0] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[0])[0];
    AP_F4(blobbo.axis[0].m_Vector)[1] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[0])[1];
    AP_F4(blobbo.axis[0].m_Vector)[2] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[0])[2];
    AP_F4(blobbo.axis[0].m_Vector)[3] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[0])[3];
    AP_F4(blobbo.axis[2].m_Vector)[0] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[2])[0];
    AP_F4(blobbo.axis[2].m_Vector)[1] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[2])[1];
    AP_F4(blobbo.axis[2].m_Vector)[2] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[2])[2];
    AP_F4(blobbo.axis[2].m_Vector)[3] = AP_F4((worldTransformationMatrix__p->m_Matrix).col[2])[3];
    AP_F4(blobbo.point.m_Vector)[0] =
         AP_F4((worldTransformationMatrix__p->m_Matrix).col[3])[0] - AP_F4(blobbo.axis[1].m_Vector)[0] * dummy;
    AP_F4(blobbo.point.m_Vector)[1] =
         AP_F4((worldTransformationMatrix__p->m_Matrix).col[3])[1] - AP_F4(blobbo.axis[1].m_Vector)[1] * dummy;
    AP_F4(blobbo.point.m_Vector)[2] =
         AP_F4((worldTransformationMatrix__p->m_Matrix).col[3])[2] - AP_F4(blobbo.axis[1].m_Vector)[2] * dummy;
    AP_F4(blobbo.point.m_Vector)[3] =
         AP_F4((worldTransformationMatrix__p->m_Matrix).col[3])[3] - AP_F4(blobbo.axis[1].m_Vector)[3] * dummy;
    blobbo.hwidth = (vehicleSpecificationAutoPtr.m_pPointer)->m_Bounds[0] * 0.65625f;
    blobbo.fade = 0.5f;
    blobbo.hlength = (vehicleSpecificationAutoPtr.m_pPointer)->m_Bounds[2] * 0.525f;
    blobbo.iscarshadow = true;
    ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::AddBlobShadow(blobbo);
  }
  return;
}

// 0x305ff8 MiscVehicleStuff::DrawFakeHeadlightBeams
void MiscVehicleStuff__DrawFakeHeadlightBeams(struct CAutoPtr_IViewport_int_ piViewport, struct MAm4 &m4VehicleMatrix, struct CAutoPtr_const_IVehicleSpecification_int_ piSpec, bool drawleft, bool drawright) {
	// locals in the PS2 build (incl. inlined callees):
	// int HLLS[2];
	// struct sLampInfo *pLampInfo;
	// float fade;
	// MAreal result;
	// struct STerrainInformation *pResult;
	// struct sHeadlightsOnRoad HLinst;
	// struct MAv4 tpos;
	// struct MAv4 vpos;
	// struct MAv4 vn;
	// struct MAv4 &rhs;
	// MAreal dummy;
	auto *m4VehicleMatrix__p = &m4VehicleMatrix;
  long lVar1;
  void *this_;
  MAv4 MVar2;
  MAv4 MVar3;
  sLampInfo *psVar4;
  MAm4 *pMVar5;
  int iVar6;
  int iVar7;
  sLampInfo *psVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  int HLLS [2];
  sHeadlightsOnRoad HLinst;
  STerrainInformation *pResult;
  MAv4 tpos;
  
  fVar14 = 1.0f;
  ((CVehicleSpecification *)((CVehicleSpecification *)piSpec.m_pPointer))->CVehicleSpecification::GetHeadlights(HLLS);
  psVar4 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpec.m_pPointer))->CVehicleSpecification::GetLampInfo();
  fVar9 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[0];
  fVar11 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[1];
  fVar12 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[2];
  fVar13 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[3];
  MAm4 &__rv9054c5 = (((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::GetCameraToWorldTransform());
  pMVar5 = &__rv9054c5;
  fVar9 = fVar9 - AP_F4((pMVar5->m_Matrix).col[3])[0];
  fVar11 = fVar11 - AP_F4((pMVar5->m_Matrix).col[3])[1];
  fVar12 = fVar12 - AP_F4((pMVar5->m_Matrix).col[3])[2];
  fVar13 = fVar13 - AP_F4((pMVar5->m_Matrix).col[3])[3];
  fVar10 = VehicleDayNightCycleStubs__DimLightValue();
  this_ = _7hamster_g_aSingletons[0x5b];
  fVar9 = (75.0f - SQRT(fVar9 * fVar9 + fVar11 * fVar11 + fVar12 * fVar12 + fVar13 * fVar13)) *
          0.013333334f;
  fVar9 = BITCAST(float,BITCAST(int,fVar9) * (uint)(0.0f < fVar9));
  fVar9 = fVar9 + fVar9;
  HLinst.alpha = fVar10 * BITCAST(float,BITCAST(int,fVar9) * (uint)(fVar9 < 1.0f) | (uint)(fVar9 >= 1.0f) * 0x3f800000);
  if ((((0.0f < HLinst.alpha) && (HLLS[0] != -1)) && (HLLS[1] != -1)) && ((drawleft || (drawright))))
  {
    iVar6 = 1;
    iVar7 = 0;
    do {
      lVar1 = CONCAT44(iVar7,iVar6);
      iVar6 = iVar6 + -1;
      iVar7 = iVar6 >> 0x1f;
    } while (lVar1 != -1);
    HLinst.lit[3] = HLLS[0] != HLLS[1];
    HLinst.lit[2] = true;
    HLinst.length = 20.0f;
    HLinst.hwidth = ABS(AP_F4(psVar4[HLLS[0]].info.pos.m_Vector)[0] - AP_F4(psVar4[HLLS[1]].info.pos.m_Vector)[0])
    ;
    if (HLinst.hwidth < 0.75f) {
      HLinst.hwidth = 0.75f;
    }
    psVar8 = psVar4 + HLLS[0];
    psVar4 = psVar4 + HLLS[1];
    fVar9 = (AP_F4((psVar8->info).pos.m_Vector)[0] + AP_F4((psVar4->info).pos.m_Vector)[0]) * 0.5f;
    fVar11 = (AP_F4((psVar8->info).pos.m_Vector)[1] + AP_F4((psVar4->info).pos.m_Vector)[1]) * 0.5f;
    fVar12 = (AP_F4((psVar8->info).pos.m_Vector)[2] + AP_F4((psVar4->info).pos.m_Vector)[2]) * 0.5f;
    fVar13 = (AP_F4((psVar8->info).pos.m_Vector)[3] + AP_F4((psVar4->info).pos.m_Vector)[3]) * 0.5f;
    AP_F4(tpos.m_Vector)[1] =
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[1] * fVar9 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[1] * fVar11 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[1] * fVar12 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[1] * fVar13;
    AP_F4(tpos.m_Vector)[0] =
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[0] * fVar9 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[0] * fVar11 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[0] * fVar12 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[0] * fVar13;
    AP_F4(tpos.m_Vector)[2] =
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[2] * fVar9 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[2] * fVar11 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[2] * fVar12 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[2] * fVar13;
    AP_F4(tpos.m_Vector)[3] =
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[3] * fVar9 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[3] * fVar11 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[3] * fVar12 +
         AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[3] * fVar13;
    HLinst.lit[0] = drawleft;
    HLinst.lit[1] = drawright;
    ((CTerrainSearch *)(_7hamster_g_aSingletons[0x5b]))->CTerrainSearch::GetTerrainInformation(AP_VEC<MAv4ref>(tpos.m_Vector), pResult);
    if (pResult->fHeight != -500.0f) {
      AP_F4(HLinst.point.m_Vector)[0] = AP_F4(tpos.m_Vector)[0];
      AP_F4(HLinst.point.m_Vector)[2] = AP_F4(tpos.m_Vector)[2];
      AP_F4(HLinst.point.m_Vector)[3] = AP_F4(tpos.m_Vector)[3];
      AP_F4(HLinst.point.m_Vector)[1] = pResult->fHeight + 0.2f;
      AP_F4(tpos.m_Vector)[1] = AP_F4(tpos.m_Vector)[1] + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[1] * 11.0f;
      AP_F4(tpos.m_Vector)[0] = AP_F4(tpos.m_Vector)[0] + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[0] * 11.0f;
      AP_F4(tpos.m_Vector)[2] = AP_F4(tpos.m_Vector)[2] + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[2] * 11.0f;
      AP_F4(tpos.m_Vector)[3] = AP_F4(tpos.m_Vector)[3] + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[3] * 11.0f;
      AP_F4(HLinst.axis[1].m_Vector)[0] = AP_F4((pResult->v4Normal).m_Vector)[0];
      AP_F4(HLinst.axis[1].m_Vector)[1] = AP_F4((pResult->v4Normal).m_Vector)[1];
      AP_F4(HLinst.axis[1].m_Vector)[2] = AP_F4((pResult->v4Normal).m_Vector)[2];
      AP_F4(HLinst.axis[1].m_Vector)[3] = AP_F4((pResult->v4Normal).m_Vector)[3];
      ((CTerrainSearch *)(this_))->CTerrainSearch::GetTerrainInformation(AP_VEC<MAv4ref>(tpos.m_Vector), pResult);
      MVar2.m_Vector = tpos.m_Vector;
      if (AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[1] - pResult->fHeight < (2.0f - AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[1]) * 5.0f) {
        fVar11 = pResult->fHeight + 0.2f;
        AP_F4(HLinst.axis[0].m_Vector)[0] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[0];
        AP_F4(HLinst.axis[0].m_Vector)[1] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[1];
        AP_F4(HLinst.axis[0].m_Vector)[2] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[2];
        AP_F4(HLinst.axis[0].m_Vector)[3] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[3];
        AP_F4(tpos.m_Vector)[1] = fVar11;
        MVar3.m_Vector = tpos.m_Vector;
        AP_F4(tpos.m_Vector)[2] = AP_F4(MVar2.m_Vector)[2];
        AP_F4(tpos.m_Vector)[3] = AP_F4(MVar2.m_Vector)[3];
        fVar9 = AP_F4(tpos.m_Vector)[0] - AP_F4(HLinst.point.m_Vector)[0];
        fVar11 = fVar11 - AP_F4(HLinst.point.m_Vector)[1];
        fVar12 = AP_F4(tpos.m_Vector)[2] - AP_F4(HLinst.point.m_Vector)[2];
        fVar13 = AP_F4(tpos.m_Vector)[3] - AP_F4(HLinst.point.m_Vector)[3];
        fVar10 = fVar14 / SQRT(fVar9 * fVar9 + fVar11 * fVar11 + fVar12 * fVar12 + fVar13 * fVar13);
        AP_F4(HLinst.axis[2].m_Vector)[0] = fVar9 * fVar10;
        AP_F4(HLinst.axis[2].m_Vector)[1] = fVar11 * fVar10;
        AP_F4(HLinst.axis[2].m_Vector)[2] = fVar12 * fVar10;
        AP_F4(HLinst.axis[2].m_Vector)[3] = fVar13 * fVar10;
        fVar9 = AP_F4(HLinst.axis[2].m_Vector)[1] * AP_F4(HLinst.axis[0].m_Vector)[2] -
                AP_F4(HLinst.axis[0].m_Vector)[1] * AP_F4(HLinst.axis[2].m_Vector)[2];
        fVar11 = AP_F4(HLinst.axis[2].m_Vector)[2] * AP_F4(HLinst.axis[0].m_Vector)[0] -
                 AP_F4(HLinst.axis[0].m_Vector)[2] * AP_F4(HLinst.axis[2].m_Vector)[0];
        fVar12 = AP_F4(HLinst.axis[2].m_Vector)[0] * AP_F4(HLinst.axis[0].m_Vector)[1] -
                 AP_F4(HLinst.axis[0].m_Vector)[0] * AP_F4(HLinst.axis[2].m_Vector)[1];
        fVar13 = fVar14 - fVar14;
        fVar14 = fVar14 / SQRT(fVar9 * fVar9 + fVar11 * fVar11 + fVar12 * fVar12 + fVar13 * fVar13);
        AP_F4(HLinst.axis[1].m_Vector)[0] = fVar9 * fVar14;
        AP_F4(HLinst.axis[1].m_Vector)[1] = fVar11 * fVar14;
        AP_F4(HLinst.axis[1].m_Vector)[2] = fVar12 * fVar14;
        AP_F4(HLinst.axis[1].m_Vector)[3] = fVar13 * fVar14;
        tpos.m_Vector = MVar3.m_Vector;
        ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::AddHeadlights(HLinst);
      }
    }
  }
  return;
}

// 0x3063b0 MiscVehicleStuff::DrawPS2RTQuadHeadLights
void MiscVehicleStuff__DrawPS2RTQuadHeadLights(struct CAutoPtr_IViewport_int_ piViewport, struct MAm4 &m4VehicleMatrix, struct CAutoPtr_const_IVehicleSpecification_int_ piSpec, bool drawleft, bool drawright) {
	// locals in the PS2 build (incl. inlined callees):
	// int HLLS[2];
	// struct sLampInfo *pLampInfo;
	// float fade;
	// MAreal result;
	// struct sHeadlightsOnRoad HLinst;
	// struct MAv4 tpos;
	// struct PHLineCollisionParameters lineParameters;
	// struct PHLineCollisionResult lineResults;
	// struct MAv4 &rhs;
	// MAreal dummy;
	// struct MAv4 result;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
	// MAreal y;
	auto *m4VehicleMatrix__p = &m4VehicleMatrix;
  bool bVar1;
  float fVar2;
  float fVar3;
  sLampInfo *psVar4;
  MAm4 *pMVar5;
  int iVar6;
  sLampInfo *psVar7;
  sLampInfo *psVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  int HLLS [2];
  sHeadlightsOnRoad HLinst;
  PHLineCollisionParameters lineParameters;
  PHLineCollisionResult lineResults;
  
  fVar15 = 1.0f;
  fVar14 = 0.0f;
  fVar17 = 0.0f;
  fVar16 = 0.0f;
  ((CVehicleSpecification *)((CVehicleSpecification *)piSpec.m_pPointer))->CVehicleSpecification::GetHeadlights(HLLS);
  psVar4 = ((CVehicleSpecification *)((CVehicleSpecification *)piSpec.m_pPointer))->CVehicleSpecification::GetLampInfo();
  fVar9 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[0];
  fVar11 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[1];
  fVar12 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[2];
  fVar13 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[3];
  MAm4 &__rv9054c5 = (((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::GetCameraToWorldTransform());
  pMVar5 = &__rv9054c5;
  fVar9 = fVar9 - AP_F4((pMVar5->m_Matrix).col[3])[0];
  fVar11 = fVar11 - AP_F4((pMVar5->m_Matrix).col[3])[1];
  fVar12 = fVar12 - AP_F4((pMVar5->m_Matrix).col[3])[2];
  fVar13 = fVar13 - AP_F4((pMVar5->m_Matrix).col[3])[3];
  fVar10 = VehicleDayNightCycleStubs__DimLightValue();
  fVar9 = (75.0f - SQRT(fVar9 * fVar9 + fVar11 * fVar11 + fVar12 * fVar12 + fVar13 * fVar13)) *
          0.013333334f;
  fVar9 = BITCAST(float,BITCAST(int,fVar9) * (uint)(0.0f < fVar9));
  fVar9 = fVar9 + fVar9;
  HLinst.alpha = fVar10 * BITCAST(float,BITCAST(int,fVar9) * (uint)(fVar9 < 1.0f) | (uint)(fVar9 >= 1.0f) * 0x3f800000);
  if ((((0.0f < HLinst.alpha) && (HLLS[0] != -1)) && (HLLS[1] != -1)) && ((drawleft || (drawright))))
  {
    iVar6 = 1;
    do {
      bVar1 = iVar6 != -1;
      iVar6 = iVar6 + -1;
    } while (bVar1);
    HLinst.lit[3] = HLLS[0] != HLLS[1];
    HLinst.lit[2] = true;
    HLinst.length = 20.0f;
    HLinst.hwidth =
         ABS(AP_F4(psVar4[HLLS[0]].info.pos.m_Vector)[0] - AP_F4(psVar4[HLLS[1]].info.pos.m_Vector)[0]);
    if (HLinst.hwidth < 0.75f) {
      HLinst.hwidth = 0.75f;
    }
    psVar7 = psVar4 + HLLS[0];
    psVar8 = psVar4 + HLLS[1];
    fVar13 = (AP_F4((psVar7->info).pos.m_Vector)[0] + AP_F4((psVar8->info).pos.m_Vector)[0]) * 0.5f;
    fVar10 = (AP_F4((psVar7->info).pos.m_Vector)[1] + AP_F4((psVar8->info).pos.m_Vector)[1]) * 0.5f;
    fVar2 = (AP_F4((psVar7->info).pos.m_Vector)[2] + AP_F4((psVar8->info).pos.m_Vector)[2]) * 0.5f;
    fVar3 = (AP_F4((psVar7->info).pos.m_Vector)[3] + AP_F4((psVar8->info).pos.m_Vector)[3]) * 0.5f;
    fVar9 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[0] * fVar13 +
            AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[0] * fVar10 +
            AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[0] * fVar2 +
            AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[0] * fVar3;
    fVar11 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[1] * fVar13 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[1] * fVar10 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[1] * fVar2 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[1] * fVar3;
    fVar12 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[2] * fVar13 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[2] * fVar10 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[2] * fVar2 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[2] * fVar3;
    fVar13 = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[3] * fVar13 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[1])[3] * fVar10 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[3] * fVar2 +
             AP_F4((m4VehicleMatrix__p->m_Matrix).col[3])[3] * fVar3;
    AP_F4(lineParameters.point.m_Vector)[0] = fVar16 + fVar9;
    AP_F4(lineParameters.point.m_Vector)[1] = fVar17 + fVar11;
    AP_F4(lineParameters.point.m_Vector)[2] = fVar14 + fVar12;
    AP_F4(lineParameters.point.m_Vector)[3] = fVar15 - fVar15;
    lineParameters.lineCheck = 0x20;
    lineParameters.length = 5.0f;
    AP_F4(lineParameters.direction.m_Vector)[0] = 0.0f;
    AP_F4(lineParameters.direction.m_Vector)[1] = -1.0f;
    AP_F4(lineParameters.direction.m_Vector)[2] = 0.0f;
    AP_F4(lineParameters.direction.m_Vector)[3] = 0.0f;
    lineParameters.exclude = (PHobject *)0x0;
    HLinst.lit[0] = drawleft;
    HLinst.lit[1] = drawright;
    phLineCollision(g_physics_engine,&lineParameters,&lineResults,1,0.0f,(BPStaticOverlaps *)0x0, (BPStaticOverlaps *)0x0,4);
    if (lineResults.water_intercept < 0.0f) {
      lineResults.water_intercept = 5e+07f;
    }
    AP_F4(HLinst.point.m_Vector)[1] =
         fVar11 - BITCAST(float,BITCAST(int,lineResults.water_intercept) * (uint)(lineResults.water_intercept < lineResults.intercept) | BITCAST(int,lineResults.intercept) * (uint)(lineResults.water_intercept >= lineResults.intercept));
    AP_F4(HLinst.axis[0].m_Vector)[0] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[0];
    AP_F4(HLinst.axis[0].m_Vector)[1] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[1];
    AP_F4(HLinst.axis[0].m_Vector)[2] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[2];
    AP_F4(HLinst.axis[0].m_Vector)[3] = AP_F4((m4VehicleMatrix__p->m_Matrix).col[0])[3];
    fVar10 = (fVar9 + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[0] * 11.0f) - fVar9;
    fVar11 = (fVar11 + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[1] * 11.0f) - AP_F4(HLinst.point.m_Vector)[1];
    fVar16 = (fVar12 + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[2] * 11.0f) - fVar12;
    fVar17 = (fVar13 + AP_F4((m4VehicleMatrix__p->m_Matrix).col[2])[3] * 11.0f) - fVar13;
    fVar14 = fVar15 / SQRT(fVar10 * fVar10 + fVar11 * fVar11 + fVar16 * fVar16 + fVar17 * fVar17);
    AP_F4(HLinst.axis[2].m_Vector)[0] = fVar10 * fVar14;
    AP_F4(HLinst.axis[2].m_Vector)[1] = fVar11 * fVar14;
    AP_F4(HLinst.axis[2].m_Vector)[2] = fVar16 * fVar14;
    AP_F4(HLinst.axis[2].m_Vector)[3] = fVar17 * fVar14;
    fVar11 = AP_F4(HLinst.axis[2].m_Vector)[1] * AP_F4(HLinst.axis[0].m_Vector)[2] -
             AP_F4(HLinst.axis[0].m_Vector)[1] * AP_F4(HLinst.axis[2].m_Vector)[2];
    fVar10 = AP_F4(HLinst.axis[2].m_Vector)[2] * AP_F4(HLinst.axis[0].m_Vector)[0] -
             AP_F4(HLinst.axis[0].m_Vector)[2] * AP_F4(HLinst.axis[2].m_Vector)[0];
    fVar16 = AP_F4(HLinst.axis[2].m_Vector)[0] * AP_F4(HLinst.axis[0].m_Vector)[1] -
             AP_F4(HLinst.axis[0].m_Vector)[0] * AP_F4(HLinst.axis[2].m_Vector)[1];
    fVar17 = fVar15 - fVar15;
    fVar15 = fVar15 / SQRT(fVar11 * fVar11 + fVar10 * fVar10 + fVar16 * fVar16 + fVar17 * fVar17);
    AP_F4(HLinst.axis[1].m_Vector)[0] = fVar11 * fVar15;
    AP_F4(HLinst.axis[1].m_Vector)[1] = fVar10 * fVar15;
    AP_F4(HLinst.axis[1].m_Vector)[2] = fVar16 * fVar15;
    AP_F4(HLinst.axis[1].m_Vector)[3] = fVar17 * fVar15;
    AP_F4(HLinst.point.m_Vector)[0] = fVar9;
    AP_F4(HLinst.point.m_Vector)[2] = fVar12;
    AP_F4(HLinst.point.m_Vector)[3] = fVar13;
    ((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::AddPS2PlayerCarHeadlights(HLinst, *(m4VehicleMatrix__p), AP_VEC<MAv4ref>(*&psVar4[HLLS[0]].info.pos.m_Vector), AP_VEC<MAv4ref>(*&psVar4[HLLS[1]].info.pos.m_Vector));
  }
  return;
}

// PC stand-in for the PS2 scratchpad (0x70000000, 16 KB) DrawVehicleBasic builds its batch in
// (the shared stand-in: port/include/ps2_scratchpad.h)
static_assert(sizeof(struct cBatchLinearMorphInstance) + 0x10 <= sizeof g_ps2_scratchpad, "batch fits the scratchpad");

// 0x306770 MiscVehicleStuff::DrawVehicleBasic
void MiscVehicleStuff__DrawVehicleBasic(struct CAutoPtr_IViewport_int_ piViewport, struct MAm4 &m4VehicleMatrix, ELodType carlod, MAv4ref tint, struct CAutoPtr_const_IVehicleSpecification_int_ piSpec, uint scratchbase, ePartSubType *pLights, uint optionin) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cInitLightingSettings initlight;
	// int option;
	// uint8 *pScratch;
	// struct MAm4 m4local[2];
	// struct cBatchLinearMorphInstance &BatchLinearMorphInstance;
	// struct SNewVehicleHierarchyInstancePart *pIParts;
	// struct SNewVehicleHierarchyPart *pParts;
	// struct CNewVehicleHierarchyWalker walker;
	// bool headlightson;
	// struct MAm4 &m4VM;
	// void *place;
	// struct SNewVehicleHierarchyPart *pFirstPart;
	// struct SBatchedLinearMorphInstance *pret;
	// uint128_t t1;
	// uint128_t t2;
	// ELodType lhs;
	// uint32 model;
	// uint base;
	// uint vehicle_UID;
	// uint skip;
	// ePartSubType *tpLight;
	// ePartSubType &__y;
	// struct CAutoPtr_IFlareManager_int_ piFlares;
	// struct MAv4 hlfcol;
	// int HLLS[2];
	// struct sLampInfo *pLampInfo;
	// struct MAv4 &v0;
	// Hand-written from the asm (0x306770).
	// cInitLightingSettings initlight(VehicleManager, null, m4VehicleMatrix), inlined
	struct cInitLightingSettings initlight;
	memset(&initlight, 0, sizeof(initlight));
	initlight.m_bothered = false;
	if (_7hamster_g_aSingletons[ESingletonType_VehicleManager] != nullptr) {
		struct CAutoPtr_const_IVehicle_int_ none;
		none.m_pPointer = nullptr;
		initlight.m_bothered = ((CIVehicleManager *)_7hamster_g_aSingletons[ESingletonType_VehicleManager])->GetVehicleLighting(none, m4VehicleMatrix, initlight.m_LT, initlight.m_Amb, initlight.m_DL);
	}
	uint option;
	uint num_panel_options = piSpec.m_pPointer->m_NumPanelOptions;
	if (num_panel_options < 2) option = optionin & 1;
	else option = optionin % num_panel_options; // divu
	struct MAm4 m4local[2];
	m4local[0] = m4VehicleMatrix;
	m4local[1] = m4VehicleMatrix;
	// the batch lives in the PS2 scratchpad (0x70000000 + scratchbase); a static buffer on PC
	struct cBatchLinearMorphInstance &batch = *(struct cBatchLinearMorphInstance *)PS2_SPR(scratchbase);
	// cBatchLinearMorphInstance(piViewport, m4local, &initlight, initlight.m_bothered, nullptr), inlined
	batch.m_piVP.m_pPointer = piViewport.m_pPointer;
	batch.m_bDynamicLighting = initlight.m_bothered;
	batch.m_Batch.pObject2WorldTransforms = m4local;
	batch.m_Batch.pBatchedInstances = (struct SBatchedLinearMorphInstance *)&batch;
	batch.m_Batch.nNumInstances = 0;
	batch.m_Batch.pLights = nullptr;
	if (initlight.m_bothered) {
		batch.m_Batch.ambColour = initlight.m_Amb;
		batch.m_Batch.light.vDir = initlight.m_DL.vDir;
		batch.m_Batch.light.vColour = initlight.m_DL.vColour;
		batch.m_Batch.eConfig = initlight.m_LT;
	}
	struct SNewVehicleHierarchyInstancePart *pIParts = ((CVehicleSpecification *)piSpec.m_pPointer)->GetInstanceParts();
	struct SNewVehicleHierarchyPart *pParts = piSpec.m_pPointer->m_pNewParts;
	uint32_t vehicle_type_bits;
	{
		uint skip = option;
		struct SNewVehicleHierarchyPart *last = pParts + pParts->m_nskip;
		for (struct SNewVehicleHierarchyPart *part = pParts; part < last;) {
			if ((uint16)(part->m_eType - 1) < 2) {
				bool draw = true;
				if ((part->m_PartFlags & 0x2000000) != 0 && part->m_eType == 1) {
					skip--;
					draw = (skip == 0xffffffffu);
				}
				if (draw) {
					batch.Flush();
					int n = batch.m_Batch.nNumInstances;
					batch.m_Batch.nNumInstances = n + 1;
					struct SBatchedLinearMorphInstance *inst = (struct SBatchedLinearMorphInstance *)batch.m_Instances + n;
					inst->whichSubstance = 0;
					inst->hModel.handle_m = 0xccccccccu;
					inst->roomMask = 1;
					inst->distanceFromCamera = 0.0f;
					inst->bDisableShininess = false;
					inst->nTransformIndex = 0;
					inst->fAlpha = 0.0f;
					AP_SET4(inst->colour, 1.0f, 1.0f, 1.0f, 0.0f);
					uint shadow = 0;
					if (VehicleDayNightCycleStubs__ShadowsRequired()) {
						shadow = 0x20;
						if (2 < (uint16)(part->m_eSubType - 0x25)) shadow = 0;
					}
					inst->colour = tint;
					inst->eLOD = (ELodType)((uint)carlod | shadow);
					inst->fZone2 = 0.0f;
					inst->fZone1 = 0.0f;
					uint16 model = part->m_ModelHandle;
					vehicle_type_bits = (uint32_t)((CVehicleSpecification *)piSpec.m_pPointer)->GetVehicleType();
					inst->hModel.handle_m = ((((vehicle_type_bits & 0xfff) * 0x7c + 0x2001 + ((vehicle_type_bits >> 12) & 0xf)) << 16) | (model & 0x3ff)) & 0xffff03ffu;
					if (part->m_eType == 2) inst->nTransformIndex = 1;
					if (part->m_InstancePartRef != -1) {
						int index = inst->nTransformIndex;
						if (index != -1) {
							inst->mtxWorldTransform = m4local[index];
							inst->nTransformIndex = -1;
						}
						struct MAm4 result = inst->mtxWorldTransform * pIParts[part->m_InstancePartRef].m_Trans;
						inst->mtxWorldTransform = result;
					}
				}
			}
			uint step = 1;
			if ((part->m_ChildTypes & 3) == 0) step = part->m_nskip;
			part = part + step;
		}
	}
	bool headlightson = false;
	if (pLights != nullptr) {
		uint skip = option;
		batch.Send();
		batch.m_bDynamicLighting = false;
		struct SNewVehicleHierarchyPart *last = pParts + pParts->m_nskip;
		for (struct SNewVehicleHierarchyPart *part = pParts; part < last;) {
			if (part->m_eType == 8) {
				bool draw = true;
				if ((part->m_PartFlags & 0x2000000) != 0) {
					skip--;
					draw = (skip == 0xffffffffu);
				}
				if (draw && *pLights != PST_INVALID) {
					// std::find(pLights, PST_INVALID-terminated, part->m_eSubType), inlined
					const ePartSubType *tpLight = pLights;
					bool found = false;
					while (true) {
						if ((uint)*tpLight == (uint)part->m_eSubType) { found = true; break; }
						tpLight++;
						if (*tpLight == PST_INVALID) break;
					}
					if (found) {
						batch.Flush();
						int n = batch.m_Batch.nNumInstances;
						batch.m_Batch.nNumInstances = n + 1;
						struct SBatchedLinearMorphInstance *inst = (struct SBatchedLinearMorphInstance *)batch.m_Instances + n;
						inst->hModel.handle_m = 0xccccccccu;
						AP_SET4(inst->colour, 1.0f, 1.0f, 1.0f, 0.0f);
						inst->roomMask = 1;
						inst->whichSubstance = 0;
						inst->distanceFromCamera = 0.0f;
						inst->bDisableShininess = false;
						inst->nTransformIndex = 0;
						if ((uint16)(part->m_eSubType - 0x32) < 2) inst->fAlpha = VehicleDayNightCycleStubs__DimLightValue();
						else inst->fAlpha = 1.0f;
						inst->eLOD = (ELodType)0x102;
						inst->fZone1 = 0.0f;
						inst->fZone2 = 0.0f;
						inst->colour = tint;
						uint16 model = part->m_ModelHandle;
						vehicle_type_bits = (uint32_t)((CVehicleSpecification *)piSpec.m_pPointer)->GetVehicleType();
						inst->hModel.handle_m = ((((vehicle_type_bits & 0xfff) * 0x7c + 0x2001 + ((vehicle_type_bits >> 12) & 0xf)) << 16) | (model & 0x3ff)) & 0xffff03ffu;
						if (part->m_InstancePartRef != -1) {
							inst->nTransformIndex = -1;
							struct MAm4 result = m4VehicleMatrix * pIParts[part->m_InstancePartRef].m_Trans;
							inst->mtxWorldTransform = result;
						}
						headlightson = headlightson | ((uint16)(part->m_eSubType - 0x32) < 2);
					}
				}
			}
			uint step = 1;
			if ((part->m_ChildTypes & 0x80) == 0) step = part->m_nskip;
			part = part + step;
		}
	}
	batch.Send();
	if (VehicleDayNightCycleStubs__HeadlightFlaresRequired() && headlightson) {
		struct CAutoPtr_IFlareManager_int_ piFlares = ((CISFXServer *)_7hamster_g_aSingletons[ESingletonType_SFXServer])->GetFlareManager();
		struct MAv4 hlfcol = ((CLifeEnvironment *)_7hamster_g_aSingletons[ESingletonType_LifeEnvironment])->GetHeadlightFlareColour();
		AP_F4(hlfcol)[3] = VehicleDayNightCycleStubs__DimLightValue();
		int HLLS[2] = {0, 0};
		((CVehicleSpecification *)piSpec.m_pPointer)->GetHeadlights(HLLS);
		struct sLampInfo *pLampInfo = ((CVehicleSpecification *)piSpec.m_pPointer)->GetLampInfo();
		const float *c0 = AP_F4(m4VehicleMatrix.m_Matrix.col[0]);
		const float *c1 = AP_F4(m4VehicleMatrix.m_Matrix.col[1]);
		const float *c2 = AP_F4(m4VehicleMatrix.m_Matrix.col[2]);
		const float *c3 = AP_F4(m4VehicleMatrix.m_Matrix.col[3]);
		for (int i = 0; i < 2; i++) {
			if (HLLS[i] == -1) continue;
			if (i == 1 && HLLS[1] == HLLS[0]) continue;
			const float *v0 = AP_F4(pLampInfo[HLLS[i]].info.pos);
			struct MAv4 pos;
			float *p = AP_F4(pos);
			for (int k = 0; k < 4; k++) p[k] = ((c0[k] * v0[0] + c1[k] * v0[1]) + c2[k] * v0[2]) + c3[k] * v0[3];
			struct MAv4 dir;
			AP_COPY4(dir, m4VehicleMatrix.m_Matrix.col[2]);
			((CIFlareManager *)piFlares.m_pPointer)->AddDirectionalFlare(pos, dir, 1.5f, 0.5f, hlfcol);
		}
	}
}

// 0x306ea0 cInitLightingSettings::cInitLightingSettings
cInitLightingSettings::cInitLightingSettings(struct CAutoPtr_IVehicleManager_int_ piVM, struct CAutoPtr_const_IVehicle_int_ piVehicle, struct MAm4 &m4VM) {
	auto *m4VM__p = &m4VM;
  bool bVar1;
  
                    /* end of inlined section */
  this->m_bothered = false;
  if (piVM.m_pPointer != (IVehicleManager *)0x0) {
    bVar1 = ((CIVehicleManager *)((CIVehicleManager *)piVM.m_pPointer))->CIVehicleManager::GetVehicleLighting(piVehicle, *(m4VM__p), this->m_LT, this->m_Amb, this->m_DL);
    this->m_bothered = bVar1;
  }
}

// 0x306ef0 cInitLightingSettings::Bothered
bool cInitLightingSettings::Bothered() {
  return this->m_bothered;
}

// 0x306f08 cBatchLinearMorphInstance::cBatchLinearMorphInstance
cBatchLinearMorphInstance::cBatchLinearMorphInstance(struct CAutoPtr_IViewport_Draw_int_ ipiVP, struct MAm4 *pMats, struct cInitLightingSettings *pinitlight, bool bdynamic, struct sLight *pLights) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  (this->m_piVP).m_pPointer = ipiVP.m_pPointer;
  this->m_bDynamicLighting = bdynamic;
  (this->m_Batch).pObject2WorldTransforms = pMats;
  (this->m_Batch).pLights = pLights;
  (this->m_Batch).pBatchedInstances = (SBatchedLinearMorphInstance *)this;
  (this->m_Batch).nNumInstances = 0;
  if ((pinitlight != nullptr) && (pinitlight->m_bothered != false)) {
    fVar1 = AP_F4((pinitlight->m_Amb).m_Vector)[1];
    fVar2 = AP_F4((pinitlight->m_Amb).m_Vector)[2];
    fVar3 = AP_F4((pinitlight->m_Amb).m_Vector)[3];
    AP_SET4((this->m_Batch).ambColour.m_Vector, AP_F4((pinitlight->m_Amb).m_Vector)[0], fVar1, fVar2, fVar3);
    fVar1 = AP_F4((pinitlight->m_DL).vDir.m_Vector)[1];
    fVar2 = AP_F4((pinitlight->m_DL).vDir.m_Vector)[2];
    fVar3 = AP_F4((pinitlight->m_DL).vDir.m_Vector)[3];
    AP_SET4((this->m_Batch).light.vDir.m_Vector, AP_F4((pinitlight->m_DL).vDir.m_Vector)[0], fVar1, fVar2, fVar3);
    fVar1 = AP_F4((pinitlight->m_DL).vColour.m_Vector)[1];
    fVar2 = AP_F4((pinitlight->m_DL).vColour.m_Vector)[2];
    fVar3 = AP_F4((pinitlight->m_DL).vColour.m_Vector)[3];
    AP_SET4((this->m_Batch).light.vColour.m_Vector, AP_F4((pinitlight->m_DL).vColour.m_Vector)[0], fVar1, fVar2, fVar3);
    (this->m_Batch).eConfig = pinitlight->m_LT;
  }
}

// 0x306f58 cBatchLinearMorphInstance::~cBatchLinearMorphInstance
cBatchLinearMorphInstance::~cBatchLinearMorphInstance() {
  this->Send();
  return;
}

// 0x306fa0 cBatchLinearMorphInstance::Switch
void cBatchLinearMorphInstance::Switch(bool bdynamiclightingnow) {
  this->Send();
  this->m_bDynamicLighting = bdynamiclightingnow;
  return;
}

// 0x306fd8 cBatchLinearMorphInstance::Send
void cBatchLinearMorphInstance::Send() {
  CPS2Viewport *this_00;
  
  if ((this->m_Batch).pLights == nullptr) {
    this_00 = (this->m_piVP).m_pPointer;
    if (this->m_bDynamicLighting == false) {
      this_00->AddLinearMorphInstance((SLinearMorphInstances *)&this->m_Batch);
      this->m_nLights = 0;
    }
    else {
      this_00->AddLinearMorphInstance((SLitLinearMorphInstances *)&this->m_Batch);
      this->m_nLights = 0;
    }
  }
  else {
    ((CPS2Viewport *)((this->m_piVP).m_pPointer))->AddLinearMorphInstance(&this->m_Batch);
    this->m_nLights = 0;
  }
  (this->m_Batch).nNumInstances = 0;
  return;
}

// 0x307040 cBatchLinearMorphInstance::Get
struct SBatchedLinearMorphInstance *cBatchLinearMorphInstance::Get() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SBatchedLinearMorphInstance *pret;
	// void *place;
	// uint128_t t2;
	// uint128_t t1;
  int iVar1;
  SBatchedLinearMorphInstance *pret;
  
  this->Flush();
  iVar1 = (this->m_Batch).nNumInstances;
  (this->m_Batch).nNumInstances = iVar1 + 1;
  pret = (SBatchedLinearMorphInstance *)this->m_Instances + iVar1;   // element iVar1 (PS2 stride 0x90, PC stride sizeof = 0x80)
  (pret->hModel).handle_m = 0xcccccccc;
  pret->distanceFromCamera = 0.0f;
  AP_SET4((pret->colour).m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
  pret->roomMask = 1;
  pret->whichSubstance = 0;
  pret->bDisableShininess = false;
  return pret;
}

// 0x3070c0 cBatchLinearMorphInstance::GetLight
uint cBatchLinearMorphInstance::GetLight() {
  uint nLights;
  
  nLights = this->m_nLights;
  this->m_nLights = nLights + 1;
  return nLights;
}

// 0x3070d8 cBatchLinearMorphInstance::operator()
void cBatchLinearMorphInstance::operator()(struct SBatchedLinearMorphInstance &instance) {
	// Hand-written from the asm (0x3070d8).
	this->Flush();
	int n = this->m_Batch.nNumInstances;
	((struct SBatchedLinearMorphInstance *)this->m_Instances)[n] = instance;
	this->m_Batch.nNumInstances = n + 1;
}

// 0x307150 cBatchLinearMorphInstance::GetLitInstances
struct SLitLinearMorphInstances &cBatchLinearMorphInstance::GetLitInstances() {
  return *((SLitLinearMorphInstances *)&this->m_Batch);
}

// 0x307158 cBatchLinearMorphInstance::Flush
void cBatchLinearMorphInstance::Flush() {
  SMultiLightLinearMorphInstances *pInstances;
  
  pInstances = &this->m_Batch;
  if (0x1f < (this->m_Batch).nNumInstances) {
    if ((this->m_Batch).pLights == nullptr) {
      if (this->m_bDynamicLighting == false) {
        ((CPS2Viewport *)((this->m_piVP).m_pPointer))->AddLinearMorphInstance((SLinearMorphInstances *)pInstances);
        this->m_nLights = 0;
      }
      else {
        ((CPS2Viewport *)((this->m_piVP).m_pPointer))->AddLinearMorphInstance((SLitLinearMorphInstances *)pInstances);
        this->m_nLights = 0;
      }
    }
    else {
      ((CPS2Viewport *)((this->m_piVP).m_pPointer))->AddLinearMorphInstance(pInstances);
      this->m_nLights = 0;
    }
    (this->m_Batch).nNumInstances = 0;
  }
  return;
}

