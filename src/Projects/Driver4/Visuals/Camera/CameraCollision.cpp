// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Visuals/Camera/CameraCollision.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Visuals/Camera/CameraCollision.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2988a8 LineTest
bool LineTest(struct MAv4 &vecIntersect, MAv4ref vecFrom, MAv4ref vecTo, PHobject *phobjIgnore, struct PHLineCollisionResult **pp_result, bool bConsiderDynamics) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// struct PHLineCollisionParameters params;
	// MAreal dummy;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float vecFrom_x;
  float vecFrom_y;
  float vecFrom_z;
  float fVar8;
  PHLineCollisionParameters params;
  
  vecFrom_x = AP_F4(vecFrom.m_Vector)[0];
  vecFrom_y = AP_F4(vecFrom.m_Vector)[1];
  vecFrom_z = AP_F4(vecFrom.m_Vector)[2];
  fVar1 = AP_F4(vecTo.m_Vector)[0] - vecFrom_x;
  fVar2 = AP_F4(vecTo.m_Vector)[1] - vecFrom_y;
  fVar3 = AP_F4(vecTo.m_Vector)[2] - vecFrom_z;
  fVar4 = AP_F4(vecTo.m_Vector)[3] - AP_F4(vecFrom.m_Vector)[3];
  params.length = SQRT(fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4);
  if (1e-05f < params.length) {
    fVar8 = 1.0f / params.length;
    AP_SET4(params.direction.m_Vector, fVar1 * fVar8 + 0.0f, fVar2 * fVar8 + 0.0f, fVar3 * fVar8 + 0.0f, 0.0f);
    params.lineCheck = 2;
    if (bConsiderDynamics) {
      params.lineCheck = 0xcf;
    }
    AP_SET4(params.point.m_Vector, vecFrom_x + 0.0f, vecFrom_y + 0.0f, vecFrom_z + 0.0f, 0.0f);
    params.exclude = phobjIgnore;
    phLineCollision(g_physics_engine,&params,&collision_result,6,g_fCamColObjectExpansion, (BPStaticOverlaps *)0x0,(BPStaticOverlaps *)0x0,4);
    if (collision_result.result == 2) {
      fVar2 = fVar2 * fVar8 * collision_result.intercept;
      fVar3 = fVar3 * fVar8 * collision_result.intercept;
      fVar4 = fVar4 * fVar8 * collision_result.intercept;
      AP_SET4(vecIntersect.m_Vector, vecFrom_x + fVar1 * fVar8 * collision_result.intercept, vecFrom_y + fVar2, vecFrom_z + fVar3, AP_F4(vecFrom.m_Vector)[3] + fVar4);
      if (pp_result != nullptr) {
        *pp_result = &collision_result;
      }
      return true;
    }
  }
  AP_COPY4(vecIntersect.m_Vector, vecTo.m_Vector);
  return false;
}

// 0x298a10 CCameraCollision::CCameraCollision
CCameraCollision::CCameraCollision(struct MAm4 &rmatCamera, float fInterestDist) {
	auto *rmatCamera__p = &rmatCamera;
  float (*pafVar1) [4];
  MAv4ref pos;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  
  fVar3 = AP_F4((rmatCamera__p->m_Matrix).col[0])[1];
  fVar5 = AP_F4((rmatCamera__p->m_Matrix).col[0])[2];
  fVar7 = AP_F4((rmatCamera__p->m_Matrix).col[0])[3];
  AP_F4((this->m_matAdjusted).m_Matrix.col[0])[0] = AP_F4((rmatCamera__p->m_Matrix).col[0])[0];
  AP_F4((this->m_matAdjusted).m_Matrix.col[0])[1] = fVar3;
  AP_F4((this->m_matAdjusted).m_Matrix.col[0])[2] = fVar5;
  AP_F4((this->m_matAdjusted).m_Matrix.col[0])[3] = fVar7;
  fVar3 = AP_F4((rmatCamera__p->m_Matrix).col[1])[1];
  fVar5 = AP_F4((rmatCamera__p->m_Matrix).col[1])[2];
  fVar7 = AP_F4((rmatCamera__p->m_Matrix).col[1])[3];
  AP_F4((this->m_matAdjusted).m_Matrix.col[1])[0] = AP_F4((rmatCamera__p->m_Matrix).col[1])[0];
  AP_F4((this->m_matAdjusted).m_Matrix.col[1])[1] = fVar3;
  AP_F4((this->m_matAdjusted).m_Matrix.col[1])[2] = fVar5;
  AP_F4((this->m_matAdjusted).m_Matrix.col[1])[3] = fVar7;
  fVar3 = AP_F4((rmatCamera__p->m_Matrix).col[2])[1];
  fVar5 = AP_F4((rmatCamera__p->m_Matrix).col[2])[2];
  fVar7 = AP_F4((rmatCamera__p->m_Matrix).col[2])[3];
  AP_F4((this->m_matAdjusted).m_Matrix.col[2])[0] = AP_F4((rmatCamera__p->m_Matrix).col[2])[0];
  AP_F4((this->m_matAdjusted).m_Matrix.col[2])[1] = fVar3;
  AP_F4((this->m_matAdjusted).m_Matrix.col[2])[2] = fVar5;
  AP_F4((this->m_matAdjusted).m_Matrix.col[2])[3] = fVar7;
  pafVar1 = (float (*)[4])((rmatCamera__p->m_Matrix).col + 3);
  fVar3 = AP_F4((rmatCamera__p->m_Matrix).col[3])[1];
  fVar5 = AP_F4((rmatCamera__p->m_Matrix).col[3])[2];
  fVar7 = AP_F4((rmatCamera__p->m_Matrix).col[3])[3];
  pos.m_Vector = (long128)(*pafVar1);
  AP_F4((this->m_matAdjusted).m_Matrix.col[3])[0] = (*pafVar1)[0];
  AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1] = fVar3;
  AP_F4((this->m_matAdjusted).m_Matrix.col[3])[2] = fVar5;
  AP_F4((this->m_matAdjusted).m_Matrix.col[3])[3] = fVar7;
  fVar3 = camera__UnderwaterTest(pos);
  AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1] = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1] + fVar3;
  this->m_nRetestCollisionCounter = 4;
  fVar4 = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[1];
  fVar6 = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[2];
  fVar8 = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[3];
  fVar9 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[0];
  fVar10 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[1];
  fVar11 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[2];
  fVar12 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[3];
  fVar13 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[0];
  fVar14 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1];
  fVar15 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[2];
  fVar16 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[3];
  fVar3 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[0];
  fVar5 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[1];
  fVar7 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[2];
  fVar2 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[3];
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[1])[0] = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[0];
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[1])[1] = fVar4;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[1])[2] = fVar6;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[1])[3] = fVar8;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[2])[0] = fVar9;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[2])[1] = fVar10;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[2])[2] = fVar11;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[2])[3] = fVar12;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[0] = fVar13;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[1] = fVar14;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[2] = fVar15;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[3] = fVar16;
  this->m_iCollisionCounter = 0x78;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[0])[0] = fVar3;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[0])[1] = fVar5;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[0])[2] = fVar7;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[0])[3] = fVar2;
  this->Step(*(rmatCamera__p), fInterestDist, (PHobject *)0x0, 0.0f, (MAreal *)0x0, (MAv4 *)0x0, false);
  this->Step(*(rmatCamera__p), fInterestDist, (PHobject *)0x0, 0.0f, (MAreal *)0x0, (MAv4 *)0x0, false);
}

// 0x298b10 CCameraCollision::Step
bool CCameraCollision::Step(struct MAm4 &rmatCamera, float fInterestDistance, PHobject *phobjIgnore, float fIgnoreRadius, MAreal *p_fDist, struct MAv4 *p_norm, bool bConsiderDynamics) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bCollide;
	// float fWaterAdjustment;
	// MAreal dummy;
	// struct MAv4 coll_pos;
	// struct PHLineCollisionResult *p_result;
	// bool hit;
	// int32 iPrim;
	// int32 iType;
	// struct PHprimitive *prim;
	// struct MAm4 matTrans;
	// struct MAv4 vecSizeTransformed;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// PHuint pccbdat;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct sReturnJoinedVehicleWithoutCrashingCamera msg;
	// MAreal result;
	bool bCollide = false;
	// previous = adjusted
	for (int c = 0; c < 4; c++) {
		AP_COPY4(this->m_matPreviousAdjusted.m_Matrix.col[c], this->m_matAdjusted.m_Matrix.col[c]);
	}
	float camPos[4], vecFrom[4];
	for (int i = 0; i < 4; i++) {
		camPos[i] = AP_F4(rmatCamera.m_Matrix.col[3])[i];
	}
	for (int i = 0; i < 4; i++) {
		// vf3 = col2 * distance
		vecFrom[i] = camPos[i] - AP_F4(rmatCamera.m_Matrix.col[2])[i] * fInterestDistance;
	}
	AP_COPY4(this->m_matAdjusted.m_Matrix.col[3], rmatCamera.m_Matrix.col[3]);
	int counter = this->m_iCollisionCounter - 1;
	this->m_iCollisionCounter = counter;
	if (counter < 0) {
		this->m_iCollisionCounter = 0;
	}
	bool doTest = true;
	if (this->m_iCollisionCounter < 1) {
		int retest = this->m_nRetestCollisionCounter - 1;
		this->m_nRetestCollisionCounter = retest;
		if (retest != 0) {
			doTest = false;
		}
	}
	if (doTest) {
		MAv4 coll_pos;
		PHLineCollisionResult *p_result = nullptr;
		MAv4 vFrom;
		AP_SET4(vFrom.m_Vector, vecFrom[0], vecFrom[1], vecFrom[2], vecFrom[3]);
		MAv4ref refFrom;
		refFrom.m_Vector = vFrom.m_Vector;
		MAv4ref refTo;
		refTo.m_Vector = this->m_matAdjusted.m_Matrix.col[3];
		bool bHit = LineTest(coll_pos, refFrom, refTo, phobjIgnore, &p_result, bConsiderDynamics);
		if (bHit) {
			if (p_result != nullptr) {
				if (p_result->model != nullptr) {
					PHprimitive *prim = dpl_ptr32<struct PHprimitive>(p_result->model->primitives) + p_result->imodelPrimitive;
					unsigned char flag = (unsigned char)prim->flag;
					if (flag == 1) {
						if (prim->as.primitivebox.boxSize[0] < 0.0f) {
							bHit = false;
						}
					} else if (flag == 0) {
						float bx = prim->as.primitivebox.boxSize[0];
						float by = prim->as.primitivebox.boxSize[1];
						float bz = prim->as.primitivebox.boxSize[2];
						float *c0 = AP_F4(prim->transform.m_Matrix.col[0]);
						float *c1 = AP_F4(prim->transform.m_Matrix.col[1]);
						float *c2 = AP_F4(prim->transform.m_Matrix.col[2]);
						float sx = c0[0] * bx + c1[0] * by + c2[0] * bz + 0.0f * 1.0f;
						float sz = c0[2] * bx + c1[2] * by + c2[2] * bz + 0.0f * 1.0f;
						if (fabsf(sx) <= 0.0f) {
							if (fabsf(sz) <= 0.0f) {
								bHit = false;
							}
						}
					}
				}
				if (p_result->hitObj != nullptr) {
					IPostCollisionCallbackHandle *data =
					    (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)p_result->hitObj);
					if (data != nullptr) {
						IVehicle *piVehicle = data->postCollisionCallbackHandleVehicleAutoPtr().m_pPointer;
						if (piVehicle != nullptr) {
							sReturnJoinedVehicleWithoutCrashingCamera msg;
							msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
							msg.ret.m_pPointer = nullptr;
							piVehicle->SendVehicleMessage(msg);
							if (msg.ret.m_pPointer != nullptr) {
								IHandling *handling = msg.ret.m_pPointer->GetHandling().m_pPointer;
								if (static_cast<IHandlingInternal *>(handling)->GetPhysicsObject() == phobjIgnore) {
									bHit = false;
								}
							}
						}
					}
				}
			}
			if (bHit) {
				float d0 = AP_F4(coll_pos.m_Vector)[0] - vecFrom[0];
				float d1 = AP_F4(coll_pos.m_Vector)[1] - vecFrom[1];
				float d2 = AP_F4(coll_pos.m_Vector)[2] - vecFrom[2];
				float d3 = AP_F4(coll_pos.m_Vector)[3] - vecFrom[3];
				if (0.01f < SQRT(d0 * d0 + d1 * d1 + d2 * d2 + d3 * d3)) {
					AP_COPY4(this->m_matAdjusted.m_Matrix.col[3], coll_pos.m_Vector);
					this->m_iCollisionCounter = 0x78;
					bCollide = true;
					if (p_norm != nullptr) {
						float *n = AP_F4(p_result->normal.m_Vector);
						AP_SET4(p_norm->m_Vector, n[0] * 1.0f, n[1] * 1.0f, n[2] * 1.0f, 0.0f);
					}
				}
			}
		}
		this->m_nRetestCollisionCounter = 4;
	}
	if (!bCollide) {
		AP_COPY4(this->m_matAdjusted.m_Matrix.col[3], rmatCamera.m_Matrix.col[3]);
	}
	MAv4 vTo;
	AP_SET4(vTo.m_Vector, vecFrom[0], vecFrom[1], vecFrom[2], vecFrom[3]);
	MAv4ref refTo2;
	refTo2.m_Vector = vTo.m_Vector;
	MAv4ref refFrom2;
	refFrom2.m_Vector = this->m_matAdjusted.m_Matrix.col[3];
	MAv4ref up;
	{
		MAv4 upv;
		AP_SET4(upv.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		up.m_Vector = upv.m_Vector;
	}
	MAm4 look = CreateLookAtMatrix(refFrom2, refTo2, up);
	for (int c = 0; c < 4; c++) {
		AP_COPY4(this->m_matAdjusted.m_Matrix.col[c], look.m_Matrix.col[c]);
	}
	float delta[4];
	for (int i = 0; i < 4; i++) {
		delta[i] = AP_F4(this->m_matAdjusted.m_Matrix.col[3])[i] - vecFrom[i];
	}
	MAv4ref posRef;
	posRef.m_Vector = this->m_matAdjusted.m_Matrix.col[3];
	float under = camera__UnderwaterTest(posRef);
	if (under < 2.5f) {
		AP_F4(this->m_matAdjusted.m_Matrix.col[3])[1] = AP_F4(this->m_matAdjusted.m_Matrix.col[3])[1] + under;
	}
	if (p_fDist != nullptr) {
		*p_fDist = SQRT(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] + delta[3] * delta[3]);
	}
	return bCollide;
}

// 0x298f30 CCameraCollision::ForceCameraMatrix
void CCameraCollision::ForceCameraMatrix(MAm4ref rmatCamera, struct MAv4 vecTarget) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 camera_to_target;
	// float fWaterAdjustment;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
  float fWaterAdjustment;
  MAv4ref MVar2;
  MAm4 MStack_60;
  MAv4 camera_to_target;
  
  MVar2.m_Vector = (rmatCamera.m_Matrix).col[3];
  AP_F4(camera_to_target.m_Vector)[0] = AP_F4(MVar2.m_Vector)[0] - AP_F4(vecTarget.m_Vector)[0];
  AP_F4(camera_to_target.m_Vector)[2] = AP_F4(MVar2.m_Vector)[2] - AP_F4(vecTarget.m_Vector)[2];
  AP_F4(camera_to_target.m_Vector)[3] = AP_F4(MVar2.m_Vector)[3] - AP_F4(vecTarget.m_Vector)[3];
  AP_F4(camera_to_target.m_Vector)[1] = 0.0f;
  if (9.9999994e-11f <= AP_F4(camera_to_target.m_Vector)[0] * AP_F4(camera_to_target.m_Vector)[0] + 0.0f + AP_F4(camera_to_target.m_Vector)[2] * AP_F4(camera_to_target.m_Vector)[2] + AP_F4(camera_to_target.m_Vector)[3] * AP_F4(camera_to_target.m_Vector)[3]) {
    MStack_60 = CreateLookAtMatrix(MVar2, AP_VEC<MAv4ref>(vecTarget.m_Vector), AP_VEC<MAv4ref>(ZEXT816(0x3f80000000000000)));
    AP_F4((this->m_matAdjusted).m_Matrix.col[0])[0] = AP_F4(MStack_60.m_Matrix.col[0])[0];
    AP_F4((this->m_matAdjusted).m_Matrix.col[0])[1] = AP_F4(MStack_60.m_Matrix.col[0])[1];
    AP_F4((this->m_matAdjusted).m_Matrix.col[0])[2] = AP_F4(MStack_60.m_Matrix.col[0])[2];
    AP_F4((this->m_matAdjusted).m_Matrix.col[0])[3] = AP_F4(MStack_60.m_Matrix.col[0])[3];
    AP_F4((this->m_matAdjusted).m_Matrix.col[1])[0] = AP_F4(MStack_60.m_Matrix.col[1])[0];
    AP_F4((this->m_matAdjusted).m_Matrix.col[1])[1] = AP_F4(MStack_60.m_Matrix.col[1])[1];
    AP_F4((this->m_matAdjusted).m_Matrix.col[1])[2] = AP_F4(MStack_60.m_Matrix.col[1])[2];
    AP_F4((this->m_matAdjusted).m_Matrix.col[1])[3] = AP_F4(MStack_60.m_Matrix.col[1])[3];
    AP_F4((this->m_matAdjusted).m_Matrix.col[2])[0] = AP_F4(MStack_60.m_Matrix.col[2])[0];
    AP_F4((this->m_matAdjusted).m_Matrix.col[2])[1] = AP_F4(MStack_60.m_Matrix.col[2])[1];
    AP_F4((this->m_matAdjusted).m_Matrix.col[2])[2] = AP_F4(MStack_60.m_Matrix.col[2])[2];
    AP_F4((this->m_matAdjusted).m_Matrix.col[2])[3] = AP_F4(MStack_60.m_Matrix.col[2])[3];
    AP_F4((this->m_matAdjusted).m_Matrix.col[3])[0] = AP_F4(MStack_60.m_Matrix.col[3])[0];
    AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1] = AP_F4(MStack_60.m_Matrix.col[3])[1];
    AP_F4((this->m_matAdjusted).m_Matrix.col[3])[2] = AP_F4(MStack_60.m_Matrix.col[3])[2];
    AP_F4((this->m_matAdjusted).m_Matrix.col[3])[3] = AP_F4(MStack_60.m_Matrix.col[3])[3];
    MVar2.m_Vector = (this->m_matAdjusted).m_Matrix.col[3];
  }
  else {
    MVar2.m_Vector = (this->m_matAdjusted).m_Matrix.col[3];
  }
  fWaterAdjustment = camera__UnderwaterTest(MVar2);
  if (fWaterAdjustment < 2.5f) {
    AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1] = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1] + fWaterAdjustment;
  }
  return;
}

// 0x299040 CCameraCollision::Draw
void CCameraCollision::Draw(struct SCameraDrawData &rDrawData) {
	auto *rDrawData__p = &rDrawData;
  MAm4 MStack_50;
  
  MStack_50 = LinearInterpolate(this->m_matPreviousAdjusted, this->m_matAdjusted, *(MAreal *)_7hamster_g_aSingletons[0x25], 1, 2);
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[0] = AP_F4(MStack_50.m_Matrix.col[0])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[1] = AP_F4(MStack_50.m_Matrix.col[0])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[2] = AP_F4(MStack_50.m_Matrix.col[0])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[0])[3] = AP_F4(MStack_50.m_Matrix.col[0])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[0] = AP_F4(MStack_50.m_Matrix.col[3])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[1] = AP_F4(MStack_50.m_Matrix.col[3])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[2] = AP_F4(MStack_50.m_Matrix.col[3])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[3])[3] = AP_F4(MStack_50.m_Matrix.col[3])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[0] = AP_F4(MStack_50.m_Matrix.col[1])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[1] = AP_F4(MStack_50.m_Matrix.col[1])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[2] = AP_F4(MStack_50.m_Matrix.col[1])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[1])[3] = AP_F4(MStack_50.m_Matrix.col[1])[3];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[0] = AP_F4(MStack_50.m_Matrix.col[2])[0];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[1] = AP_F4(MStack_50.m_Matrix.col[2])[1];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[2] = AP_F4(MStack_50.m_Matrix.col[2])[2];
  AP_F4((rDrawData__p->matrix).m_Matrix.col[2])[3] = AP_F4(MStack_50.m_Matrix.col[2])[3];
  return;
}

// 0x2990a8 CCameraCollision::AdjustMatrix
void CCameraCollision::AdjustMatrix(struct MAm4 &rmatToAdjust) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[3];
  AP_SET4((rmatToAdjust.m_Matrix).col[0], AP_F4((this->m_matAdjusted).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[3];
  AP_SET4((rmatToAdjust.m_Matrix).col[1], AP_F4((this->m_matAdjusted).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[3];
  AP_SET4((rmatToAdjust.m_Matrix).col[2], AP_F4((this->m_matAdjusted).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[3];
  AP_SET4((rmatToAdjust.m_Matrix).col[3], AP_F4((this->m_matAdjusted).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return;
}

// 0x2990d0 CCameraCollision::ResetPrevious
void CCameraCollision::ResetPrevious(MAv4ref v4InterestVelocity) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  float matAdjusted_x;
  float matAdjusted_y;
  float matAdjusted_z;
  float matAdjusted_w;
  float matAdjusted_x2;
  float matAdjusted_y2;
  float matAdjusted_z2;
  float matAdjusted_w2;
  float matAdjusted_x3;
  float matAdjusted_y3;
  float matAdjusted_z3;
  float matAdjusted_w3;
  float matAdjusted_y4;
  float matAdjusted_z4;
  float matAdjusted_w4;
  
  matAdjusted_y4 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[1];
  matAdjusted_z4 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[2];
  matAdjusted_w4 = AP_F4((this->m_matAdjusted).m_Matrix.col[3])[3];
  matAdjusted_x3 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[0];
  matAdjusted_y3 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[1];
  matAdjusted_z3 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[2];
  matAdjusted_w3 = AP_F4((this->m_matAdjusted).m_Matrix.col[0])[3];
  matAdjusted_x = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[0];
  matAdjusted_y = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[1];
  matAdjusted_z = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[2];
  matAdjusted_w = AP_F4((this->m_matAdjusted).m_Matrix.col[1])[3];
  matAdjusted_x2 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[0];
  matAdjusted_y2 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[1];
  matAdjusted_z2 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[2];
  matAdjusted_w2 = AP_F4((this->m_matAdjusted).m_Matrix.col[2])[3];
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[0] =
       AP_F4((this->m_matAdjusted).m_Matrix.col[3])[0] - AP_F4(v4InterestVelocity.m_Vector)[0] * 0.008333334f;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[1] =
       matAdjusted_y4 - AP_F4(v4InterestVelocity.m_Vector)[1] * 0.008333334f;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[2] =
       matAdjusted_z4 - AP_F4(v4InterestVelocity.m_Vector)[2] * 0.008333334f;
  AP_F4((this->m_matPreviousAdjusted).m_Matrix.col[3])[3] =
       matAdjusted_w4 - AP_F4(v4InterestVelocity.m_Vector)[3] * 0.008333334f;
  AP_SET4((this->m_matPreviousAdjusted).m_Matrix.col[0], matAdjusted_x3, matAdjusted_y3, matAdjusted_z3, matAdjusted_w3);
  AP_SET4((this->m_matPreviousAdjusted).m_Matrix.col[1], matAdjusted_x, matAdjusted_y, matAdjusted_z, matAdjusted_w);
  AP_SET4((this->m_matPreviousAdjusted).m_Matrix.col[2], matAdjusted_x2, matAdjusted_y2, matAdjusted_z2, matAdjusted_w2);
  return;
}

