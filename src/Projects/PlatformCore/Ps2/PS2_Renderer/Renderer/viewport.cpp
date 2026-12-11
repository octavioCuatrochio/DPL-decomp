// STATUS: PORTED untested: 0x31fee8(tester gives a single MAv4 for the 8-corner box; PC reads past it)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/viewport.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/viewport.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// cvt.w.s: float -> int32, saturating, truncating toward zero (PS2 FPU)
static int32_t vpCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000;
	return (int32_t)f;
}

// unsigned int -> float the way the PS2 compiler does it (cvt.s.w; values >= 2^31 are halved, low bit kept, doubled)
static float vpU2F(unsigned int v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	float half = (float)(int32_t)((v >> 1) | (v & 1));
	return half + half;
}

// 0x31f990 PS2Viewport::PS2Viewport
PS2Viewport::PS2Viewport(struct PS2Renderer *renderer, unsigned int index, DrawFunction drawFunction, void *drawFunctionData) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  bool bVar1;
  int iVar3;
  
                    /* end of inlined section */
  iVar3 = 3;
  do {
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
                    /* end of inlined section */
                    /* end of inlined section */
  iVar3 = 1;
  do {
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
                    /* end of inlined section */
  iVar3 = 1;
  do {
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
                    /* end of inlined section */
  this->renderer_m = renderer;
  this->drawFunction_m = drawFunction;
  this->drawFunctionData_m = drawFunctionData;
  this->index_m = index;
  this->setViewportSize(1.0f, 1.0f);
  this->setViewportPosition(0.0f, 0.0f);
  this->setFieldOfView(1.0f);
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  { unsigned __int128 ap_v = (ZEXT816(0x3f800000)); memcpy((void *)&((this->worldToCamera_m).m_Matrix.col[0]), &ap_v, 16); }
                    /* end of inlined section */
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
  this->aspectRatio_m = 1.3333334f;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  AP_F4(this->lightDirections_m[0].m_Vector)[0] = 0.577f;
  AP_F4(this->lightDirections_m[0].m_Vector)[1] = 0.577f;
  AP_F4(this->lightDirections_m[0].m_Vector)[2] = 0.577f;
  AP_F4(this->lightDirections_m[0].m_Vector)[3] = 0.0f;
  AP_F4(this->lightDirections_m[2].m_Vector)[0] = 0.5f;
  AP_F4(this->lightDirections_m[2].m_Vector)[1] = 0.8f;
  AP_F4(this->lightDirections_m[2].m_Vector)[2] = 0.3f;
  AP_F4(this->lightDirections_m[2].m_Vector)[3] = 0.0f;
  AP_F4((this->ambientColour_m).m_Vector)[0] = 0.4f;
  AP_F4((this->ambientColour_m).m_Vector)[1] = 0.4f;
  AP_F4((this->ambientColour_m).m_Vector)[2] = 0.4f;
  AP_F4((this->ambientColour_m).m_Vector)[3] = 0.0f;
  AP_F4((this->shadowDirection_m).m_Vector)[0] = 0.408f;
  AP_F4((this->shadowDirection_m).m_Vector)[1] = 0.816f;
  AP_F4((this->shadowDirection_m).m_Vector)[2] = 0.408f;
  AP_F4((this->shadowDirection_m).m_Vector)[3] = 0.0f;
  AP_F4(this->lightColours_m[0].m_Vector)[0] = 1.1f;
  AP_F4(this->lightColours_m[0].m_Vector)[1] = 1.1f;
  AP_F4(this->lightColours_m[0].m_Vector)[2] = 1.1f;
  AP_F4(this->lightColours_m[0].m_Vector)[3] = 0.0f;
  AP_F4(this->lightColours_m[2].m_Vector)[0] = 0.0f;
  AP_F4(this->lightColours_m[2].m_Vector)[1] = 0.0f;
  AP_F4(this->lightColours_m[2].m_Vector)[2] = 0.0f;
  AP_F4(this->lightColours_m[2].m_Vector)[3] = 0.0f;
  this->fogNearDistance_m = 4.63f;
  this->fogFarDistance_m = 36.78f;
  this->fogFarValue_m = 80.0f;
  this->DOFWidth_m = 0x280;
  this->DOFHeight_m = 0x200;
  this->DOFIntensity_m = 0x50;
  AP_F4((this->fogColour_m).m_Vector)[0] = 0.5f;
  AP_F4((this->fogColour_m).m_Vector)[1] = 0.5f;
  AP_F4((this->fogColour_m).m_Vector)[2] = 0.6f;
  AP_F4((this->fogColour_m).m_Vector)[3] = 0.0f;
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  this->brightness_m = 1.0f;
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  AP_F4((this->worldToCamera_m).m_Matrix.col[3])[0] = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[3])[1] = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[3])[2] = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[3])[3] = 1.0f;
                    /* end of inlined section */
  this->motionBlur_m = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[1])[0] = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[1])[1] = 1.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[1])[2] = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[1])[3] = 0.0f;
                    /* end of inlined section */
  AP_F4(this->lightDirections_m[1].m_Vector)[0] = 0.5f;
  AP_F4(this->lightDirections_m[1].m_Vector)[1] = 0.8f;
  AP_F4(this->lightDirections_m[1].m_Vector)[2] = 0.3f;
  AP_F4(this->lightDirections_m[1].m_Vector)[3] = 0.0f;
  AP_F4(this->lightColours_m[1].m_Vector)[0] = 0.0f;
  AP_F4(this->lightColours_m[1].m_Vector)[1] = 0.0f;
  AP_F4(this->lightColours_m[1].m_Vector)[2] = 0.0f;
  AP_F4(this->lightColours_m[1].m_Vector)[3] = 0.0f;
  this->fogParametersChanged_m = true;
  this->DOFNbPixBlur_m = 2;
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  AP_F4((this->worldToCamera_m).m_Matrix.col[2])[0] = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[2])[1] = 0.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[2])[2] = 1.0f;
  AP_F4((this->worldToCamera_m).m_Matrix.col[2])[3] = 0.0f;
                    /* end of inlined section */
  this->numOccluders_m = 0;
  this->occluders_m = (CFrustrum *)0x0;
  this->fogNearValue_m = 0.0f;
  this->worldToCameraLocked_m = false;
  this->DOFBPP_m = 0;
  this->DOFNbPass_m = 4;
  this->BlurType_m = 0;
  this->BlurIntensity_m = 0;
  this->GlowLightONOFF_m = false;
  this->dofParametersChanged_m = true;
  this->GlowLightIntensity_m = 0xff;
  this->GlowLightNbPixelBlur_m = 2;
  initSpecular(this,this->index_m);
}

// 0x31fc58 PS2Viewport::displayModeChanged
void PS2Viewport::displayModeChanged() {
	// locals in the PS2 build (incl. inlined callees):
	// int viewportHeight;
	// int viewportWidth;
	// int viewportXPosition;
	// int viewportYPosition;
	// struct Rect screenRect;
  unsigned int uVar1;
  Rect screenRect;
  
  uVar1 = BITCAST(unsigned int,this->width_m * (float)screenWidth_g);
  screenRect.x0 = BITCAST(unsigned int,this->xPosition_m * (float)screenWidth_g);
  screenRect.y0 = BITCAST(unsigned int,this->yPosition_m * (float)screenHeight_g);
  if (uVar1 == screenWidth_g) {
    screenRect.x1 = screenRect.x0 + uVar1;
    screenRect.y1 = screenRect.y0 + (int)(this->height_m * (float)screenHeight_g);
    initZoomBlur(this->index_m, screenRect);
    initMotionBlur(this->index_m, screenRect, 0.0f);
    initFullScreenGlow(this->index_m, screenRect, 0.0f);
    initSpecular(this,this->index_m);
    this->fogParametersChanged_m = true;
  }
  return;
}

// 0x31fe18 PS2Viewport::setAmbientLight
void PS2Viewport::setAmbientLight(struct MAv4 colour) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  float dummy;
  
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  AP_SCALE4((this->ambientColour_m).m_Vector, colour.m_Vector, 2.0f);
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  AP_F4((this->ambientColour_m).m_Vector)[0] = AP_F4(ambientTint.m_Vector)[0] * AP_F4(colour.m_Vector)[0];
  AP_F4((this->ambientColour_m).m_Vector)[1] = AP_F4(ambientTint.m_Vector)[1] * AP_F4(colour.m_Vector)[1];
  dummy = AP_F4(ambientTint.m_Vector)[2];
  AP_F4((this->ambientColour_m).m_Vector)[3] = AP_F4(colour.m_Vector)[3];
  AP_F4((this->ambientColour_m).m_Vector)[2] = dummy * AP_F4(colour.m_Vector)[2];
  return;
}

// 0x31fe88 PS2Viewport::setDirectionalLight
void PS2Viewport::setDirectionalLight(unsigned int which, struct MAv4 direction, struct MAv4 colour) {
  AP_COPY4(this->lightDirections_m[(int32_t)which].m_Vector, direction.m_Vector);
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  AP_SET4(this->lightColours_m[(int32_t)which].m_Vector, AP_F4(sunTint.m_Vector)[0] * AP_F4(colour.m_Vector)[0], AP_F4(sunTint.m_Vector)[1] * AP_F4(colour.m_Vector)[1], AP_F4(sunTint.m_Vector)[2] * AP_F4(colour.m_Vector)[2], AP_F4(colour.m_Vector)[3]);
  return;
}

// 0x31fee8 extrudeBox
void extrudeBox(struct MAv4 *box, struct MAv4 direction, float length) {
	// locals in the PS2 build (incl. inlined callees):
	// float dots[8];
	// float dot;
	// unsigned int closestIndex;
	// float closestDot;
	// float nearPlaneW;
	// float directionY;
	// float oneOnDirectionY;
	// struct MAv4 a;
	// struct MAv4 maxXZ;
	// struct MAv4 minXZ;
	// struct MAv4 result;
	// MAreal dummy;
	// unsigned int i;
	// struct MAv4 &rhs;
	// float result;
	// MAreal s;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  uint uVar5;
  MAv4 *pMVar6;
  MAv4 *pMVar7;
  float *pfVar8;
  float *pfVar9;
  uint uVar10;
  uint uVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float result2;
  float result3;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float dots [8];
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  float fStack_2c;
  float fStack_28;
  float fStack_24;
  MAv4 a;
  MAv4 minXZ;
  
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
  fVar2 = AP_F4(direction.m_Vector)[0] + 0.0f;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
  fVar4 = 0.0f - AP_F4(direction.m_Vector)[2];
  fVar3 = AP_F4(direction.m_Vector)[1] + 0.0f;
                    /* end of inlined section */
  dots[0] = (AP_F4(box->m_Vector)[1] * fVar3 + AP_F4(box->m_Vector)[0] * fVar2) - fVar4 * AP_F4(box->m_Vector)[2];
  fStack_30 = AP_F4(direction.m_Vector)[0];
  fStack_2c = AP_F4(direction.m_Vector)[1];
  fStack_28 = AP_F4(direction.m_Vector)[2];
  fStack_24 = AP_F4(direction.m_Vector)[3];
  // the corner furthest along the (swizzled) direction: closestDot is kept apart from dots[0]
  float closestDot = dots[0];
  uVar11 = 0;
  for (uVar10 = 1; uVar10 < 8; uVar10++) {
    pMVar6 = box + uVar10;
    result3 = (AP_F4(pMVar6->m_Vector)[1] * fVar3 + AP_F4(pMVar6->m_Vector)[0] * fVar2) - fVar4 * AP_F4(pMVar6->m_Vector)[2];
    dots[uVar10] = result3;
    if (closestDot < result3) {
      closestDot = result3;
      uVar11 = uVar10;
    }
  }
  pMVar6 = box + (uVar11 ^ 1);
  fVar18 = 1.0f / fStack_2c;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  fVar17 = -closestDot;
  uVar10 = 2;
  AP_COPY4(a.m_Vector, pMVar6->m_Vector);
  fVar14 = closestDot - dots[uVar11 ^ 1];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
  result3 = AP_F4(pMVar6->m_Vector)[0] + fStack_30 * fVar14;
  fVar13 = AP_F4(pMVar6->m_Vector)[1] + fStack_2c * fVar14;
  fVar20 = AP_F4(pMVar6->m_Vector)[2] + fStack_28 * fVar14;
  fVar14 = AP_F4(pMVar6->m_Vector)[3] + fStack_24 * fVar14;
                    /* end of inlined section */
  AP_SET4(minXZ.m_Vector, result3, fVar13, fVar20, fVar14);
  do {
    uVar5 = uVar11 ^ uVar10;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    uVar10 = uVar10 + 1;
    pMVar6 = box + uVar5;
    AP_COPY4(a.m_Vector, pMVar6->m_Vector);
    result2 = closestDot - dots[uVar5];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
    fVar12 = AP_F4(pMVar6->m_Vector)[0] + fStack_30 * result2;
    fVar19 = AP_F4(pMVar6->m_Vector)[1] + fStack_2c * result2;
    fVar1 = AP_F4(pMVar6->m_Vector)[2] + fStack_28 * result2;
    result2 = AP_F4(pMVar6->m_Vector)[3] + fStack_24 * result2;
    result3 = BITCAST(float,fmaxf(result3,fVar12));
    fVar13 = BITCAST(float,fmaxf(fVar13,fVar19));
    fVar20 = BITCAST(float,fmaxf(fVar20,fVar1));
    fVar14 = BITCAST(float,fmaxf(fVar14,result2));
    AP_SET4(minXZ.m_Vector, BITCAST(float,fminf(AP_F4(minXZ.m_Vector)[0],fVar12)), BITCAST(float,fminf(AP_F4(minXZ.m_Vector)[1],fVar19)), BITCAST(float,fminf(AP_F4(minXZ.m_Vector)[2],fVar1)), BITCAST(float,fminf(AP_F4(minXZ.m_Vector)[3],result2)));
    fStack_40 = AP_F4(minXZ.m_Vector)[0];
    fStack_3c = AP_F4(minXZ.m_Vector)[1];
    fStack_38 = AP_F4(minXZ.m_Vector)[2];
    fStack_34 = AP_F4(minXZ.m_Vector)[3];
                    /* end of inlined section */
                    /* end of inlined section */
  } while (uVar10 < 7);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
  pMVar7 = box + uVar11;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
  pMVar6 = box + (uVar11 ^ 7);
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
  fVar12 = fVar13 - (((fVar13 * fVar3 + result3 * fVar2) - fVar4 * fVar20) + fVar17) * fVar18;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
  fVar19 = length + (((AP_F4(pMVar7->m_Vector)[1] - AP_F4(pMVar6->m_Vector)[1]) * fVar3 + (AP_F4(pMVar7->m_Vector)[0] - AP_F4(pMVar6->m_Vector)[0]) * fVar2) - fVar4 * (AP_F4(pMVar7->m_Vector)[2] - AP_F4(pMVar6->m_Vector)[2]));
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  AP_SET4(box[4].m_Vector, result3 - fStack_30 * fVar19, fVar12 - fStack_2c * fVar19, fVar20 - fStack_28 * fVar19, fVar14 - fStack_24 * fVar19);
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
  AP_SET4(box->m_Vector, result3, fVar12, fVar20, fVar14);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
  fVar12 = fVar13 - (((fVar13 * fVar3 + result3 * fVar2) - fVar4 * AP_F4(minXZ.m_Vector)[2]) + fVar17) *
                    fVar18;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  AP_SET4(box[1].m_Vector, result3, fVar12, AP_F4(minXZ.m_Vector)[2], fVar14);
  AP_SET4(box[5].m_Vector, result3 - fStack_30 * fVar19, fVar12 - fStack_2c * fVar19, AP_F4(minXZ.m_Vector)[2] - fStack_28 * fVar19, fVar14 - fStack_24 * fVar19);
  result3 = AP_F4(minXZ.m_Vector)[1] -
           (((AP_F4(minXZ.m_Vector)[1] * fVar3 + AP_F4(minXZ.m_Vector)[0] * fVar2) - fVar4 * AP_F4(minXZ.m_Vector)[2]) + fVar17) * fVar18;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/asm.h */
                    /* end of inlined section */
  AP_SET4(box[6].m_Vector, AP_F4(minXZ.m_Vector)[0] - fStack_30 * fVar19, result3 - fStack_2c * fVar19, AP_F4(minXZ.m_Vector)[2] - fStack_28 * fVar19, AP_F4(minXZ.m_Vector)[3] - fStack_24 * fVar19);
  AP_SET4(box[2].m_Vector, AP_F4(minXZ.m_Vector)[0], result3, AP_F4(minXZ.m_Vector)[2], AP_F4(minXZ.m_Vector)[3]);
  fVar13 = fVar13 - (((fVar13 * fVar3 + AP_F4(minXZ.m_Vector)[0] * fVar2) - fVar4 * fVar20) + fVar17) *
                    fVar18;
  AP_SET4(box[3].m_Vector, AP_F4(minXZ.m_Vector)[0], fVar13, fVar20, fVar14);
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  AP_SET4(box[7].m_Vector, AP_F4(minXZ.m_Vector)[0] - fStack_30 * fVar19, fVar13 - fStack_2c * fVar19, fVar20 - fStack_28 * fVar19, fVar14 - fStack_24 * fVar19);
  return;
}

// 0x3201f0 PS2Viewport::shadowVolumeVisible
bool PS2Viewport::shadowVolumeVisible(struct Model *model, struct MAm4 &instanceToWorld, struct CFrustrum *occluderFrusta, ELodType lod, float extrusionLength) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 worldToInstance;
	// unsigned __int128 boundingBoxData[8];
	// struct MAv4 *boundingBox;
	// struct MAv4 *points;
	(void)extrusionLength; // unused: the PS2 recomputes the extrusion length
	if (((int)lod & 0x20) == 0) return false; // LT_SHADOW
	if (renderer_g->moodSettings_m.enableHeadLights) return false;
	struct MAv4 camera = cameraPosition_m;
	struct MAm4 worldToInstance;
	worldToInstance.invertRotateTranslate(instanceToWorld);
	struct MAv4 position;
	{
		const float *c = AP_F4(camera.m_Vector);
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(position.m_Vector)[lane] = AP_F4(worldToInstance.m_Matrix.col[0])[lane] * c[0] + AP_F4(worldToInstance.m_Matrix.col[1])[lane] * c[1]
				+ AP_F4(worldToInstance.m_Matrix.col[2])[lane] * c[2] + AP_F4(worldToInstance.m_Matrix.col[3])[lane] * c[3];
		}
	}
	if (model->pointInBoundingBox(position)) return true;
	struct MAv4 box[8];
	model->getBoundingBox(box);
	for (int i = 0; i < 8; i++) {
		float v[4];
		memcpy(v, AP_F4(box[i].m_Vector), sizeof v);
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(box[i].m_Vector)[lane] = AP_F4(instanceToWorld.m_Matrix.col[0])[lane] * v[0] + AP_F4(instanceToWorld.m_Matrix.col[1])[lane] * v[1]
				+ AP_F4(instanceToWorld.m_Matrix.col[2])[lane] * v[2] + AP_F4(instanceToWorld.m_Matrix.col[3])[lane] * v[3];
		}
	}
	struct MAv4 instancePosition;
	memcpy(&instancePosition, &instanceToWorld.m_Matrix.col[3], sizeof instancePosition);
	float length = model->getShadowExtrusionLength(shadowDirection_m, instancePosition);
	extrudeBox(box, shadowDirection_m, length);
	if (occluderFrusta == nullptr) return true;
	if (!occluderFrusta->IsBoxInFrustrum(box)) return false;
	return !occluderFrusta->IsBoxOccluded(box);
}

// 0x320360 PS2Viewport::addStaticInstance
void PS2Viewport::addStaticInstance(struct SStaticInstance *instance, bool localLights) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Model *model;
	// bool visible;
	// int whichShadow;
	// float extrusionLength;
	// struct MAm4 &matrix;
	// ELodType lhs;
	// int which;
	if (renderer_m->dmaIsFull(5)) return;
	struct Model *model = getModel(instance->hModel);
	if (model == nullptr) return;
	bool visible = modelIsVisible(this, model, instance->mtxWorldTransform, occluders_m, instance->eLOD, instance->roomMask);
	if (visible) model->addModel(displayList_m, instance, index_m, localLights, instance->eLOD);
	unsigned int which = model->whichShadow(instance->eLOD, visible, (ELodType)4);
	struct MAv4 instancePosition;
	memcpy(&instancePosition, &instance->mtxWorldTransform.m_Matrix.col[3], sizeof instancePosition);
	float extrusionLength = model->getShadowExtrusionLength(shadowDirection_m, instancePosition);
	if (((int)instance->eLOD & 0x20) == 0) return; // LT_SHADOW
	if (renderer_g->moodSettings_m.enableHeadLights) return;
	struct ShadowModel *shadow = dpl_ptr32<struct ShadowModel>(model->_anon44.shadowModel_m);
	if (shadow == nullptr || shadow->shadowModels_m[(int32_t)which].rawGeometry.rawGeometryOffset_m == 0) return;
	if (!visible && !shadowVolumeVisible(model, instance->mtxWorldTransform, occluders_m, instance->eLOD, extrusionLength)) return;
	model->addShadow(displayList_m, instance, index_m, which, extrusionLength);
}

// 0x3204f0 PS2Viewport::addStaticInstances
unsigned int PS2Viewport::addStaticInstances(struct SStaticInstance *instances, int n) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int result;
	// struct Model **model;
	// int *shadowToDraw;
	// bool *visible;
	// int i;
	// struct SStaticInstance *instance;
	// int whichShadow;
	// float extrusionLength;
	// int which;
	// struct MAm4 &matrix;
	if (renderer_m->dmaIsFull(5)) return 0;
	unsigned int result = 0;
	// The PS2 keeps its scratch arrays in the caller's memory right after the instance array (one instance
	// past the end): models[n+1], then shadowToDraw[n+1] (-1 = no shadow), then visible[n]. Same layout here,
	// with PC pointer width.
	struct Model **models = (struct Model **)(void *)(instances + n + 1);
	int *shadowToDraw = (int *)(void *)(models + n + 1);
	bool *visible = (bool *)(void *)(shadowToDraw + n + 1);
	for (int i = 0; i < n; i++) models[i] = getModel(instances[i].hModel);
	for (int i = 0; i < n; i++) {
		if (models[i] != nullptr)
			visible[i] = modelIsVisible(this, models[i], instances[i].mtxWorldTransform, occluders_m, instances[i].eLOD, instances[i].roomMask);
	}
	for (int i = 0; i < n; i++) {
		struct Model *model = models[i];
		if (model == nullptr) { shadowToDraw[i] = -1; continue; }
		unsigned int which = model->whichShadow(instances[i].eLOD, visible[i], (ELodType)4);
		shadowToDraw[i] = (int)which;
		struct MAv4 instancePosition;
		memcpy(&instancePosition, &instances[i].mtxWorldTransform.m_Matrix.col[3], sizeof instancePosition);
		float extrusionLength = model->getShadowExtrusionLength(shadowDirection_m, instancePosition);
		struct ShadowModel *shadow = dpl_ptr32<struct ShadowModel>(model->_anon44.shadowModel_m);
		bool hasShadow = shadow != nullptr && shadow->shadowModels_m[(int32_t)which].rawGeometry.rawGeometryOffset_m != 0;
		if (!hasShadow) { shadowToDraw[i] = -1; continue; }
		if (!visible[i] && !shadowVolumeVisible(models[i], instances[i].mtxWorldTransform, occluders_m, instances[i].eLOD, extrusionLength + 20.0f))
			shadowToDraw[i] = -1;
	}
	for (int i = 0; i < n; i++) {
		if (models[i] == nullptr || !visible[i]) continue;
		if (renderer_m->dmaIsFull(5)) return result;
		result = result + 1;
		models[i]->addModel(displayList_m, &instances[i], index_m, false, instances[i].eLOD);
	}
	for (int i = 0; i < n; i++) {
		if (renderer_g->moodSettings_m.enableHeadLights || shadowToDraw[i] == -1) continue;
		struct MAv4 instancePosition;
		memcpy(&instancePosition, &instances[i].mtxWorldTransform.m_Matrix.col[3], sizeof instancePosition);
		float extrusionLength = models[i]->getShadowExtrusionLength(shadowDirection_m, instancePosition);
		models[i]->addShadow(displayList_m, &instances[i], index_m, (unsigned int)shadowToDraw[i], extrusionLength);
	}
	return result;
}

// 0x320858 PS2Viewport::addCarInstance
bool PS2Viewport::addCarInstance(struct SLinearMorphInstance *instance, bool localLights) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 cameraToWorld;
	// float cameraToSunDot;
	// struct Model *model;
	// float extrusionLength;
	// struct MAm4 &matrix;
	// ELodType lhs;
	if (renderer_g->dmaIsFull(5)) return false;
	// viewDirection_g = row 2 of worldToCamera (the VU0 transpose adds 0.0f to x and y, multiplies w by 1.0f)
	float view[4];
	view[0] = 0.0f + AP_F4(worldToCamera_m.m_Matrix.col[0])[2];
	view[1] = 0.0f + AP_F4(worldToCamera_m.m_Matrix.col[1])[2];
	view[2] = AP_F4(worldToCamera_m.m_Matrix.col[2])[2];
	view[3] = 1.0f * AP_F4(worldToCamera_m.m_Matrix.col[3])[2];
	memcpy(&viewDirection_g, view, sizeof view);
	const float *light = AP_F4(lightDirections_m[0].m_Vector);
	float dot = view[0] * light[0] + view[1] * light[1];
	dot = dot + view[2] * light[2];
	dot = dot + view[3] * light[3];
	float towardSun = 1.0f - (dot + 1.0f) * 0.5f;
	if (instance->bDisableShininess) {
		carEnvMapAlpha_g = 0;
	} else {
		float toSun = renderer_g->moodSettings_m.carSpecularIntensityToSun;
		float awaySun = renderer_g->moodSettings_m.carSpecularIntensityAwaySun;
		carEnvMapAlpha_g = (unsigned int)vpCvtW((toSun + towardSun * (awaySun - toSun)) * 128.0f);
	}
	struct Model *model = getModel(instance->hModel);
	if (model == nullptr) return true;
	if (modelIsVisible(this, model, instance->mtxWorldTransform, occluders_m, instance->eLOD, instance->roomMask))
		model->addModel(displayList_m, instance, index_m, localLights, instance->eLOD);
	struct MAv4 instancePosition;
	memcpy(&instancePosition, &instance->mtxWorldTransform.m_Matrix.col[3], sizeof instancePosition);
	float extrusionLength = model->getShadowExtrusionLength(shadowDirection_m, instancePosition);
	if (((int)instance->eLOD & 0x20) == 0) return true; // LT_SHADOW
	if (renderer_g->moodSettings_m.enableHeadLights) return true;
	struct ShadowModel *shadow = dpl_ptr32<struct ShadowModel>(model->_anon44.shadowModel_m);
	if (shadow == nullptr || shadow->shadowModels_m[1].rawGeometry.rawGeometryOffset_m == 0) return true;
	if (shadowVolumeVisible(model, instance->mtxWorldTransform, occluders_m, instance->eLOD, extrusionLength))
		model->addShadow(displayList_m, instance, index_m, 1, extrusionLength);
	return true;
}

// 0x320ae0 PS2Viewport::addPedInstance
void PS2Viewport::addPedInstance(struct SPS2SimpleBonedInstance *instance, bool localLights) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Model *model;
	// bool visible;
	// int whichShadow;
	// float extrusionLength;
	// struct MAm4 &matrix;
	// ELodType lhs;
	// int which;
	if (renderer_g->dmaIsFull(5)) return;
	struct Model *model = getModel(instance->hModel);
	if (model == nullptr) return;
	bool visible = modelIsVisible(this, model, instance->mtxWorldTransform, occluders_m, instance->eLOD, instance->roomMask);
	if (visible) model->addModel(displayList_m, instance, index_m, localLights, instance->eLOD);
	unsigned int which = model->whichShadow(instance->eLOD, visible, (ELodType)0x10);
	struct MAv4 instancePosition;
	memcpy(&instancePosition, &instance->mtxWorldTransform.m_Matrix.col[3], sizeof instancePosition);
	float extrusionLength = model->getShadowExtrusionLength(shadowDirection_m, instancePosition);
	if (((int)instance->eLOD & 0x20) == 0) return; // LT_SHADOW
	if (renderer_g->moodSettings_m.enableHeadLights) return;
	struct ShadowModel *shadow = dpl_ptr32<struct ShadowModel>(model->_anon44.shadowModel_m);
	if (shadow == nullptr || shadow->shadowModels_m[(int32_t)which].rawGeometry.rawGeometryOffset_m == 0) return;
	if (shadowVolumeVisible(model, instance->mtxWorldTransform, occluders_m, instance->eLOD, extrusionLength))
		model->addShadow(displayList_m, instance, index_m, which, extrusionLength);
}

// 0x320c70 PS2Viewport::addRuntimeModelInstance
void PS2Viewport::addRuntimeModelInstance(struct SRunTimeModelInstance *instance, bool localLights) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStaticInstance *staticInstance;
	// struct SLitStaticInstance instance;
	// uint128_t t2;
	// uint128_t t1;
	// struct SStaticInstance instance;
  SStaticInstance SStack_d0;
  float fStack_60;
  float fStack_5c;
  float fStack_58;
  float fStack_54;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  float fStack_40;
  float fStack_3c;
  float fStack_38;
  float fStack_34;
  float fStack_30;
  
  if (localLights) {
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    SStack_d0.whichSubstance = instance->whichSubstance;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    SStack_d0.hModel.handle_m = (instance->hModel).handle_m;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[3];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[3];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[3];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[3];
    fStack_30 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[3])[0];
    fStack_60 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[0])[0];
    fStack_5c = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[0])[1];
    fStack_58 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[0])[2];
    fStack_54 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[0])[3];
    fStack_50 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[1])[0];
    fStack_4c = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[1])[1];
    fStack_48 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[1])[2];
    fStack_44 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[1])[3];
    fStack_40 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[2])[0];
    fStack_3c = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[2])[1];
    fStack_38 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[2])[2];
    fStack_34 = AP_F4(instance[1].mtxWorldTransform.m_Matrix.col[2])[3];
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
                    /* end of inlined section */
                    /* end of inlined section */
  }
  else {
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    SStack_d0.whichSubstance = instance->whichSubstance;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    SStack_d0.hModel.handle_m = (instance->hModel).handle_m;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[0])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[0])[3];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[1])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[1])[3];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[2])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[2])[3];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[0] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[0];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[1] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[1];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[2] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[2];
    AP_F4(SStack_d0.mtxWorldTransform.m_Matrix.col[3])[3] =
         AP_F4((instance->mtxWorldTransform).m_Matrix.col[3])[3];
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
                    /* end of inlined section */
  }
  SStack_d0.fAlpha = 0.0f;
  SStack_d0.eLOD = LT_HIGH;
  SStack_d0.roomMask = 1;
  AP_SET4(SStack_d0.colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
  SStack_d0.distanceFromCamera = 0.0f;
                    /* end of inlined section */
  this->addStaticInstance(&SStack_d0, localLights);
  return;
}

// 0x320dc0 PS2Viewport::addAntiShadowConeInstance
void PS2Viewport::addAntiShadowConeInstance(struct SAntiShadowConeInstance *instance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ShadowModel *model;
	// struct SStaticInstance staticInstance;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
  bool dmaIsFull2;
  ShadowModel *model;
  float dummy;
  SStaticInstance staticInstance;
  
  dmaIsFull2 = ((PS2Renderer *)(renderer_g))->dmaIsFull(5);
  if (!dmaIsFull2) {
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
    model = getHeadLightModel(instance->angle,instance->length);
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[0])[0] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[0])[0];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[0])[1] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[0])[1];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[0])[2] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[0])[2];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[0])[3] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[0])[3];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[1])[0] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[1])[0];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[1])[1] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[1])[1];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[1])[2] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[1])[2];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[1])[3] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[1])[3];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[0] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[2])[0];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[1] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[2])[1];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[2] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[2])[2];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[3] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[2])[3];
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* end of inlined section */
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[0] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[3])[0];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[1] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[3])[1];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[2] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[3])[2];
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[3] =
         AP_F4((instance->mtxObjectToWorld).m_Matrix.col[3])[3];
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
                    /* end of inlined section */
                    /* inlined from z:/projects/shared-all/include/rihandle.h */
    staticInstance.hModel.handle_m = 0xcccccccc;
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
    staticInstance.roomMask = 1;
                    /* end of inlined section */
                    /* inlined from z:/projects/hamster/02.28_D4/Hamster/Renderer/InstanceStructs.h
                        */
    AP_SET4(staticInstance.colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
    staticInstance.whichSubstance = 0;
                    /* end of inlined section */
    staticInstance.distanceFromCamera = 0.0f;
    dummy = getHeadLightTruncationLength(instance->length);
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[0] =
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[0] -
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[0] * dummy;
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[1] =
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[1] -
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[1] * dummy;
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[2] =
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[2] -
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[2] * dummy;
    AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[3] =
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[3])[3] -
         AP_F4(staticInstance.mtxWorldTransform.m_Matrix.col[2])[3] * dummy;
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    model->addModel(this->displayList_m, &staticInstance, 0, this->index_m, 0, 1.0f, 0.0f, 0.0f)
    ;
  }
  return;
}

// 0x320ec8 PS2Viewport::buildCameraToScreenMatrix
void PS2Viewport::buildCameraToScreenMatrix() {
	// locals in the PS2 build (incl. inlined callees):
	// float screenWidth;
	// float screenHeight;
	// float dist;
	// float cx;
	// float cz;
	// float az;
	// MAreal col2_0;
	// MAreal col2_2;
	// MAreal col3_2;
	// struct MAm4 result;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal x;
	// MAreal z;
  float fVar1;
  MAreal maSin2;
  MAreal maCos2;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  if ((int)screenWidth_g < 0) {
    fVar1 = this->width_m;
  }
  else {
    fVar1 = this->width_m;
  }
  fVar1 = (float)screenWidth_g * fVar1;
  if ((int)screenHeight_g < 0) {
    fVar5 = this->fieldOfView_m;
  }
  else {
    fVar5 = this->fieldOfView_m;
  }
  fVar7 = (float)screenHeight_g * this->height_m;
                    /* inlined from z:/projects/maths/mascalar.h */
  maSin2 = maSin(fVar5 * 0.5f);
  maCos2 = maCos(fVar5 * 0.5f);
  fVar5 = orthogonalScale_g;
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
  fVar4 = 0.3157895f / this->fieldOfView_m;
                    /* end of inlined section */
  fVar6 = (fVar1 * 0.5f) / (maSin2 / maCos2);
  if (perspective_g == false) {
    fVar4 = this->aspectRatio_m;
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
    fVar6 = -orthogonalScale_g;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[0], fVar6, 0.0f, 0.0f, 0.0f);
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[2], 0.0f, 0.0f, fVar5, 0.0f);
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[1], 0.0f, -((fVar7 * fVar4) / fVar1) * fVar5, 0.0f, 0.0f);
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
  }
  else {
    fVar5 = this->aspectRatio_m;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[0], -fVar6, 0.0f, 0.0f, 0.0f);
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[3], 0.0f, 0.0f, (fVar4 * 1.9922897e+10f) / (20000.0f - fVar4), 0.0f);
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[2], 2048.0f, 2048.0f, (fVar4 * -996145.3f + 10000.0f) / (20000.0f - fVar4), 1.0f);
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
    AP_SET4((this->cameraToScreen_m).m_Matrix.col[1], 0.0f, -((fVar7 * fVar5) / fVar1) * fVar6, 0.0f, 0.0f);
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
                    /* end of inlined section */
  }
                    /* end of inlined section */
  return;
}

// 0x3211a8 PS2Viewport::buildClipPlanes
void PS2Viewport::buildClipPlanes() {
	// locals in the PS2 build (incl. inlined callees):
	// float screenWidth;
	// float screenHeight;
	// struct MAm4 planeToWorld;
	// float d;
	// float width;
	// float height;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
  bool bVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  ulong uVar9;
  PS2Renderer *pPVar10;
  unsigned int uVar11;
  float fVar12;
  float result2;
  MAreal maCos2;
  MAreal MVar15;
  float fVar16;
  float result3;
  float fVar18;
  float fVar19;
  float fVar20;
  float worldToCamera_m_x;
  float worldToCamera_m_z;
  float worldToCamera_m_y;
  float worldToCamera_m_w;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  
  uVar11 = screenWidth_g;
  fVar28 = 1.0f;
  fVar27 = 0.0f;
  fVar26 = 0.0f;
  fVar25 = 0.0f;
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* end of inlined section */
  bVar1 = (int)screenWidth_g < 0;
  (renderer_g->moodSettings_m).hyperlowDistance = 261.6f / this->fieldOfView_m;
  if (bVar1) {
    fVar12 = this->width_m;
  }
  else {
    fVar12 = this->width_m;
  }
  if ((int)screenHeight_g < 0) {
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
    result2 = this->fieldOfView_m;
  }
  else {
    result2 = this->fieldOfView_m;
  }
  uVar9 = (ulong)screenHeight_g;
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
  result3 = 0.5f;
  fVar20 = this->height_m;
  MVar15 = result2 * 0.5f;
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* inlined from z:/projects/maths/mascalar.h */
  fVar18 = (float)uVar11 * fVar12 * 0.5f;
  maSin(MVar15);
  maCos(MVar15);
  pPVar10 = renderer_g;
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
  worldToCamera_m_x = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[0];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  worldToCamera_m_w = AP_F4((this->worldToCamera_m).m_Matrix.col[3])[3];
                    /* end of inlined section */
  fVar16 = -(0.3157895f / result2);
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  worldToCamera_m_y = AP_F4((this->worldToCamera_m).m_Matrix.col[1])[1];
  worldToCamera_m_z = AP_F4((this->worldToCamera_m).m_Matrix.col[2])[2];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  result2 = fVar25 + AP_F4((this->worldToCamera_m).m_Matrix.col[0])[3];
  fVar3 = fVar26 + AP_F4((this->worldToCamera_m).m_Matrix.col[1])[0];
  fVar2 = fVar25 + AP_F4((this->worldToCamera_m).m_Matrix.col[0])[1];
  fVar25 = fVar25 + AP_F4((this->worldToCamera_m).m_Matrix.col[0])[2];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  fVar4 = fVar26 + AP_F4((this->worldToCamera_m).m_Matrix.col[1])[3];
  fVar26 = fVar26 + AP_F4((this->worldToCamera_m).m_Matrix.col[1])[2];
  fVar5 = fVar27 + AP_F4((this->worldToCamera_m).m_Matrix.col[2])[0];
  fVar6 = fVar27 + AP_F4((this->worldToCamera_m).m_Matrix.col[2])[1];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  fVar27 = fVar27 + AP_F4((this->worldToCamera_m).m_Matrix.col[2])[3];
  fVar7 = fVar28 * AP_F4((this->worldToCamera_m).m_Matrix.col[3])[2];
  fVar8 = fVar28 * AP_F4((this->worldToCamera_m).m_Matrix.col[3])[0];
  fVar28 = fVar28 * AP_F4((this->worldToCamera_m).m_Matrix.col[3])[1];
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  AP_SET4(this->clipPlanes_m[0].m_Vector, worldToCamera_m_x * 0.0f + fVar2 * 0.0f + fVar25 * 1.0f + result2 * fVar16, fVar3 * 0.0f + worldToCamera_m_y * 0.0f + fVar26 * 1.0f + fVar4 * fVar16, fVar5 * 0.0f + fVar6 * 0.0f + worldToCamera_m_z * 1.0f + fVar27 * fVar16, fVar8 * 0.0f + fVar28 * 0.0f + fVar7 * 1.0f + worldToCamera_m_w * fVar16);
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  fVar16 = -(pPVar10->moodSettings_m).hyperlowDistance;
  result3 = this->fieldOfView_m * result3;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  AP_F4((this->hyperlowNearPlane_m).m_Vector)[0] =
       worldToCamera_m_x * 0.0f + fVar2 * 0.0f + fVar25 * 1.0f + result2 * fVar16;
  AP_F4((this->hyperlowNearPlane_m).m_Vector)[1] =
       fVar3 * 0.0f + worldToCamera_m_y * 0.0f + fVar26 * 1.0f + fVar4 * fVar16;
  AP_F4((this->hyperlowNearPlane_m).m_Vector)[2] =
       fVar5 * 0.0f + fVar6 * 0.0f + worldToCamera_m_z * 1.0f + fVar27 * fVar16;
  AP_F4((this->hyperlowNearPlane_m).m_Vector)[3] =
       fVar8 * 0.0f + fVar28 * 0.0f + fVar7 * 1.0f + worldToCamera_m_w * fVar16;
                    /* inlined from z:/projects/maths/mascalar.h */
  MVar15 = maSin(result3);
  maCos2 = maCos(result3);
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  fVar18 = fVar18 / (MVar15 / maCos2);
  fVar19 = 800.0f / fVar18;
  fVar16 = 800.0f / ((((float)uVar9 * fVar20 * this->aspectRatio_m) / ((float)uVar11 * fVar12)) * fVar18);
                    /* inlined from z:/projects/maths/mascalar.h */
  fVar12 = 1.0f / SQRT(fVar19 * fVar19 + 1.0f);
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mascalar.h */
  fVar18 = 1.0f / SQRT(fVar16 * fVar16 + 1.0f);
                    /* end of inlined section */
  fVar19 = fVar19 * fVar12;
  fVar16 = fVar16 * fVar18;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  result3 = -fVar12;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  fVar20 = -fVar18;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  AP_F4(this->clipPlanes_m[4].m_Vector)[0] = worldToCamera_m_x * 0.0f + fVar2 * fVar18 + fVar25 * fVar16 + result2 * 0.0f
  ;
  AP_F4(this->clipPlanes_m[4].m_Vector)[1] = fVar3 * 0.0f + worldToCamera_m_y * fVar18 + fVar26 * fVar16 + fVar4 * 0.0f;
  AP_F4(this->clipPlanes_m[4].m_Vector)[2] = fVar5 * 0.0f + fVar6 * fVar18 + worldToCamera_m_z * fVar16 + fVar27 * 0.0f;
  AP_F4(this->clipPlanes_m[4].m_Vector)[3] = fVar8 * 0.0f + fVar28 * fVar18 + fVar7 * fVar16 + worldToCamera_m_w * 0.0f;
  AP_F4(this->clipPlanes_m[1].m_Vector)[0] = worldToCamera_m_x * fVar12 + fVar2 * 0.0f + fVar25 * fVar19 + result2 * 0.0f
  ;
  AP_F4(this->clipPlanes_m[1].m_Vector)[1] = fVar3 * fVar12 + worldToCamera_m_y * 0.0f + fVar26 * fVar19 + fVar4 * 0.0f;
  AP_F4(this->clipPlanes_m[1].m_Vector)[2] = fVar5 * fVar12 + fVar6 * 0.0f + worldToCamera_m_z * fVar19 + fVar27 * 0.0f;
  AP_F4(this->clipPlanes_m[1].m_Vector)[3] = fVar8 * fVar12 + fVar28 * 0.0f + fVar7 * fVar19 + worldToCamera_m_w * 0.0f;
  AP_F4(this->clipPlanes_m[2].m_Vector)[0] = worldToCamera_m_x * result3 + fVar2 * 0.0f + fVar25 * fVar19 + result2 * 0.0f
  ;
  AP_F4(this->clipPlanes_m[2].m_Vector)[1] = fVar3 * result3 + worldToCamera_m_y * 0.0f + fVar26 * fVar19 + fVar4 * 0.0f;
  AP_F4(this->clipPlanes_m[2].m_Vector)[2] = fVar5 * result3 + fVar6 * 0.0f + worldToCamera_m_z * fVar19 + fVar27 * 0.0f;
  AP_F4(this->clipPlanes_m[2].m_Vector)[3] = fVar8 * result3 + fVar28 * 0.0f + fVar7 * fVar19 + worldToCamera_m_w * 0.0f;
  AP_F4(this->clipPlanes_m[3].m_Vector)[0] = worldToCamera_m_x * 0.0f + fVar2 * fVar20 + fVar25 * fVar16 + result2 * 0.0f
  ;
  AP_F4(this->clipPlanes_m[3].m_Vector)[1] = fVar3 * 0.0f + worldToCamera_m_y * fVar20 + fVar26 * fVar16 + fVar4 * 0.0f;
  AP_F4(this->clipPlanes_m[3].m_Vector)[2] = fVar5 * 0.0f + fVar6 * fVar20 + worldToCamera_m_z * fVar16 + fVar27 * 0.0f;
  AP_F4(this->clipPlanes_m[3].m_Vector)[3] = fVar8 * 0.0f + fVar28 * fVar20 + fVar7 * fVar16 + worldToCamera_m_w * 0.0f;
  return;
}

// 0x321568 PS2Viewport::Render
void PS2Viewport::Render() {
	// locals in the PS2 build (incl. inlined callees):
	// float log2_s;
	if (drawFunctionData_m == nullptr) return;
	if (index_m == 1) drawEnvMap(worldToCamera_m, lightDirections_m[0]);
	worldToCamera_g = &worldToCamera_m;
	numDrawnInstances_m = 0;
	totalNumInstances_m = 0;
	memcpy(&cameraPosition_g[(int32_t)index_m], &cameraPosition_m, 16);
	numOccluders_m = 0;
	float halfFov = fieldOfView_m * 0.5f;
	float tanHalfFov = maSin(halfFov) / maCos(halfFov);
	const float thirtyDegrees = 0.5235984f; // 0x3f060a8b
	float tanRef = maSin(thirtyDegrees) / maCos(thirtyDegrees);
	distanceMultiplier_m = tanHalfFov / tanRef;
	// function-local static of the PS2 source (log2_s, initialised once)
	static int log2Initialised = 0;
	static float log2_s;
	if (log2Initialised == 0) {
		log2Initialised = 1;
		log2_s = logf(2.0f);
	}
	k_bias_g = vpCvtW((logf(distanceMultiplier_m) * 16.0f) / log2_s);
	drawFunction_m(drawFunctionData_m);
	displayList_m->geometryChain_m.setViewportFrameData(this);
}

// 0x3216e0 PS2Viewport::getWorldToScreen
struct MAm4 &PS2Viewport::getWorldToScreen() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t m3;
	// uint128_t m2;
	// uint128_t m1;
	// uint128_t m0;
  float fVar1;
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
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float fVar32;
  
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  fVar5 = AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[0];
  fVar6 = AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[1];
  fVar7 = AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[2];
  fVar8 = AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[3];
  fVar13 = AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[0];
  fVar14 = AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[1];
  fVar15 = AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[2];
  fVar16 = AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[3];
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  fVar9 = AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[0];
  fVar10 = AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[1];
  fVar11 = AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[2];
  fVar12 = AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[3];
  fVar1 = AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[0];
  fVar2 = AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[1];
  fVar3 = AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[2];
  fVar4 = AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[3];
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
  fVar25 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[0];
  fVar26 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[1];
  fVar27 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[2];
  fVar28 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[3];
  fVar29 = AP_F4((this->worldToCamera_m).m_Matrix.col[1])[0];
  fVar30 = AP_F4((this->worldToCamera_m).m_Matrix.col[1])[1];
  fVar31 = AP_F4((this->worldToCamera_m).m_Matrix.col[1])[2];
  fVar32 = AP_F4((this->worldToCamera_m).m_Matrix.col[1])[3];
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
  fVar21 = AP_F4((this->worldToCamera_m).m_Matrix.col[2])[0];
  fVar22 = AP_F4((this->worldToCamera_m).m_Matrix.col[2])[1];
  fVar23 = AP_F4((this->worldToCamera_m).m_Matrix.col[2])[2];
  fVar24 = AP_F4((this->worldToCamera_m).m_Matrix.col[2])[3];
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/mamatricesFirst.h */
  fVar17 = AP_F4((this->worldToCamera_m).m_Matrix.col[3])[0];
  fVar18 = AP_F4((this->worldToCamera_m).m_Matrix.col[3])[1];
  fVar19 = AP_F4((this->worldToCamera_m).m_Matrix.col[3])[2];
  fVar20 = AP_F4((this->worldToCamera_m).m_Matrix.col[3])[3];
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  AP_F4((this->worldToScreen_m).m_Matrix.col[0])[0] =
       fVar5 * fVar25 + fVar13 * fVar26 + fVar9 * fVar27 + fVar1 * fVar28;
  AP_F4((this->worldToScreen_m).m_Matrix.col[0])[1] =
       fVar6 * fVar25 + fVar14 * fVar26 + fVar10 * fVar27 + fVar2 * fVar28;
  AP_F4((this->worldToScreen_m).m_Matrix.col[0])[2] =
       fVar7 * fVar25 + fVar15 * fVar26 + fVar11 * fVar27 + fVar3 * fVar28;
  AP_F4((this->worldToScreen_m).m_Matrix.col[0])[3] =
       fVar8 * fVar25 + fVar16 * fVar26 + fVar12 * fVar27 + fVar4 * fVar28;
  AP_F4((this->worldToScreen_m).m_Matrix.col[1])[0] =
       fVar5 * fVar29 + fVar13 * fVar30 + fVar9 * fVar31 + fVar1 * fVar32;
  AP_F4((this->worldToScreen_m).m_Matrix.col[1])[1] =
       fVar6 * fVar29 + fVar14 * fVar30 + fVar10 * fVar31 + fVar2 * fVar32;
  AP_F4((this->worldToScreen_m).m_Matrix.col[1])[2] =
       fVar7 * fVar29 + fVar15 * fVar30 + fVar11 * fVar31 + fVar3 * fVar32;
  AP_F4((this->worldToScreen_m).m_Matrix.col[1])[3] =
       fVar8 * fVar29 + fVar16 * fVar30 + fVar12 * fVar31 + fVar4 * fVar32;
  AP_F4((this->worldToScreen_m).m_Matrix.col[2])[0] =
       fVar5 * fVar21 + fVar13 * fVar22 + fVar9 * fVar23 + fVar1 * fVar24;
  AP_F4((this->worldToScreen_m).m_Matrix.col[2])[1] =
       fVar6 * fVar21 + fVar14 * fVar22 + fVar10 * fVar23 + fVar2 * fVar24;
  AP_F4((this->worldToScreen_m).m_Matrix.col[2])[2] =
       fVar7 * fVar21 + fVar15 * fVar22 + fVar11 * fVar23 + fVar3 * fVar24;
  AP_F4((this->worldToScreen_m).m_Matrix.col[2])[3] =
       fVar8 * fVar21 + fVar16 * fVar22 + fVar12 * fVar23 + fVar4 * fVar24;
  AP_F4((this->worldToScreen_m).m_Matrix.col[3])[0] =
       fVar5 * fVar17 + fVar13 * fVar18 + fVar9 * fVar19 + fVar1 * fVar20;
  AP_F4((this->worldToScreen_m).m_Matrix.col[3])[1] =
       fVar6 * fVar17 + fVar14 * fVar18 + fVar10 * fVar19 + fVar2 * fVar20;
  AP_F4((this->worldToScreen_m).m_Matrix.col[3])[2] =
       fVar7 * fVar17 + fVar15 * fVar18 + fVar11 * fVar19 + fVar3 * fVar20;
  AP_F4((this->worldToScreen_m).m_Matrix.col[3])[3] =
       fVar8 * fVar17 + fVar16 * fVar18 + fVar12 * fVar19 + fVar4 * fVar20;
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  return this->worldToScreen_m;
}

// 0x321770 PS2Viewport::addOccluders
void PS2Viewport::addOccluders(struct CFrustrum *occluders) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 cameraToWorld;
	// float xNear;
	// float yNear;
	// MAreal y;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal x;
  CFrustrum *pCVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  MAreal MVar6;
  MAreal MVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  MAv4 topLeft;
  MAv4 bottomLeft;
  MAv4 topRight;
  MAv4 bottomRight;
  MAm4 cameraToWorld;
  
  fVar5 = 1.0f;
  fVar4 = 0.0f;
  fVar3 = 0.0f;
  fVar2 = 0.0f;
  this->occluders_m = occluders;
  if (occluders != (CFrustrum *)0x0) {
                    /* end of inlined section */
    ((MAm4 *)(&cameraToWorld))->MAm4::invertRotateTranslate(this->worldToCamera_m);
    fVar10 = 0.5f;
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
    AP_F4(cameraToWorld.m_Matrix.col[0])[0] = fVar2 - AP_F4(cameraToWorld.m_Matrix.col[0])[0];
    AP_F4(cameraToWorld.m_Matrix.col[0])[1] = fVar3 - AP_F4(cameraToWorld.m_Matrix.col[0])[1];
    AP_F4(cameraToWorld.m_Matrix.col[0])[2] = fVar4 - AP_F4(cameraToWorld.m_Matrix.col[0])[2];
                    /* end of inlined section */
    fVar9 = this->fieldOfView_m * 0.5f;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
    AP_F4(cameraToWorld.m_Matrix.col[2])[0] = fVar2 - AP_F4(cameraToWorld.m_Matrix.col[2])[0];
    AP_F4(cameraToWorld.m_Matrix.col[2])[1] = fVar3 - AP_F4(cameraToWorld.m_Matrix.col[2])[1];
    AP_F4(cameraToWorld.m_Matrix.col[2])[2] = fVar4 - AP_F4(cameraToWorld.m_Matrix.col[2])[2];
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
    AP_F4(cameraToWorld.m_Matrix.col[0])[3] = (fVar5 - AP_F4(cameraToWorld.m_Matrix.col[0])[3]) - fVar5;
    AP_F4(cameraToWorld.m_Matrix.col[2])[3] = (fVar5 - AP_F4(cameraToWorld.m_Matrix.col[2])[3]) - fVar5;
                    /* end of inlined section */
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
    fVar8 = 0.3157895f / this->fieldOfView_m;
                    /* inlined from z:/projects/maths/mascalar.h */
    MVar6 = maSin(fVar9);
    MVar7 = maCos(fVar9);
                    /* end of inlined section */
    fVar10 = this->fieldOfView_m * fVar10;
                    /* inlined from z:/projects/maths/mascalar.h */
    fVar11 = fVar8 * (MVar6 / MVar7);
    MVar6 = maSin(fVar10);
    MVar7 = maCos(fVar10);
                    /* end of inlined section */
    fVar10 = -fVar8;
                    /* inlined from
                       z:/projects/hamster/02.28_D4/hamster/Renderer/Common/CFrustrum_new.h */
    pCVar1 = this->occluders_m;
                    /* end of inlined section */
    fVar9 = -fVar11;
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
    fVar2 = AP_F4((this->cameraPosition_m).m_Vector)[0];
    fVar3 = AP_F4((this->cameraPosition_m).m_Vector)[1];
    fVar4 = AP_F4((this->cameraPosition_m).m_Vector)[2];
    fVar5 = AP_F4((this->cameraPosition_m).m_Vector)[3];
                    /* inlined from
                       z:/projects/hamster/02.28_D4/hamster/Renderer/Common/CFrustrum_new.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from
                       z:/projects/hamster/02.28_D4/hamster/Renderer/Common/CFrustrum_new.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
    fVar8 = (fVar8 * (MVar6 / MVar7)) / this->aspectRatio_m;
                    /* inlined from
                       z:/projects/hamster/02.28_D4/hamster/Renderer/Common/CFrustrum_new.h */
    pCVar1->m_currentCameraRoomMask = 0xffffffff;
    AP_F4((pCVar1->m_vecCameraPos).m_Vector)[0] = fVar2;
    AP_F4((pCVar1->m_vecCameraPos).m_Vector)[1] = fVar3;
    AP_F4((pCVar1->m_vecCameraPos).m_Vector)[2] = fVar4;
    AP_F4((pCVar1->m_vecCameraPos).m_Vector)[3] = fVar5;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from
                       z:/projects/hamster/02.28_D4/hamster/Renderer/Common/CFrustrum_new.h */
    pCVar1->m_nNumUsedQuadFrustra = 0;
    pCVar1->m_nFreeListLength = 0;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    fVar2 = -fVar8;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from
                       z:/projects/hamster/02.28_D4/hamster/Renderer/Common/CFrustrum_new.h */
    pCVar1->m_bViewFrustrumPresent = false;
    pCVar1->m_nNumUsedAntiOccluders = 0;
                    /* end of inlined section */
    AP_F4(topLeft.m_Vector)[1] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[1] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[1] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[1] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[1] * 1.0f;
    AP_F4(topLeft.m_Vector)[0] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[0] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[0] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[0] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[0] * 1.0f;
    AP_F4(topLeft.m_Vector)[2] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[2] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[2] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[2] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[2] * 1.0f;
    AP_F4(topLeft.m_Vector)[3] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[3] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[3] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[3] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[3] * 1.0f;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(bottomLeft.m_Vector)[1] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[1] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[1] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[1] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[1] * 1.0f;
    AP_F4(bottomLeft.m_Vector)[0] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[0] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[0] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[0] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[0] * 1.0f;
    AP_F4(bottomLeft.m_Vector)[2] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[2] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[2] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[2] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[2] * 1.0f;
    AP_F4(bottomLeft.m_Vector)[3] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[3] * fVar9 + AP_F4(cameraToWorld.m_Matrix.col[1])[3] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[3] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[3] * 1.0f;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(topRight.m_Vector)[1] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[1] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[1] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[1] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[1] * 1.0f;
    AP_F4(topRight.m_Vector)[0] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[0] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[0] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[0] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[0] * 1.0f;
    AP_F4(topRight.m_Vector)[2] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[2] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[2] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[2] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[2] * 1.0f;
    AP_F4(topRight.m_Vector)[3] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[3] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[3] * fVar8 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[3] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[3] * 1.0f;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(bottomRight.m_Vector)[1] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[1] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[1] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[1] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[1] * 1.0f;
    AP_F4(bottomRight.m_Vector)[0] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[0] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[0] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[0] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[0] * 1.0f;
    AP_F4(bottomRight.m_Vector)[2] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[2] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[2] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[2] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[2] * 1.0f;
    AP_F4(bottomRight.m_Vector)[3] =
         AP_F4(cameraToWorld.m_Matrix.col[0])[3] * fVar11 + AP_F4(cameraToWorld.m_Matrix.col[1])[3] * fVar2 +
         AP_F4(cameraToWorld.m_Matrix.col[2])[3] * fVar10 + AP_F4(cameraToWorld.m_Matrix.col[3])[3] * 1.0f;
    ((CFrustrum *)(this->occluders_m))->CFrustrum::AddQuadOccluder(topLeft, topRight, bottomRight, bottomLeft);
  }
  return;
}

// 0x321958 PS2Viewport::getViewportPosition
struct MAv4 PS2Viewport::getViewportPosition(struct MAv4 worldPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 result;
	// float x;
	// float y;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// MAreal x;
	// MAreal y;
	// MAreal z;
  float fVar1;
  float fVar2;
  float fVar3;
  unsigned __int128 auVar4;
  MAv4 MVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  
  fVar6 = AP_F4(worldPosition.m_Vector)[0];
  fVar7 = AP_F4(worldPosition.m_Vector)[1];
  fVar8 = AP_F4(worldPosition.m_Vector)[2];
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
  fVar1 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[0] * fVar6 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[1])[0] * fVar7 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[2])[0] * fVar8 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[3])[0] * 1.0f;
  fVar2 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[1] * fVar6 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[1])[1] * fVar7 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[2])[1] * fVar8 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[3])[1] * 1.0f;
  fVar3 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[2] * fVar6 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[1])[2] * fVar7 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[2])[2] * fVar8 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[3])[2] * 1.0f;
  fVar6 = AP_F4((this->worldToCamera_m).m_Matrix.col[0])[3] * fVar6 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[1])[3] * fVar7 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[2])[3] * fVar8 +
          AP_F4((this->worldToCamera_m).m_Matrix.col[3])[3] * 1.0f;
  fVar7 = AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[3] * fVar1 +
          AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[3] * fVar2 +
          AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[3] * fVar3 +
          AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[3] * fVar6;
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  if (fVar7 < 0.01f) {
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
    AP_LNSET<8,8>(auVar4, 0);
    AP_LNSET<0,8>(auVar4, SUB168(ZEXT416(0xbf800000),0) | 0x3f80000000000000);
                    /* end of inlined section */
    MVar5.m_Vector = (long128)(auVar4 << 0x40);
  }
  else {
    fVar7 = 1.0f / fVar7;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    if ((int)screenWidth_g < 0) {
      fVar8 = this->width_m;
    }
    else {
      fVar8 = this->width_m;
    }
    if ((int)screenHeight_g < 0) {
      fVar9 = this->height_m;
    }
    else {
      fVar9 = this->height_m;
    }
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(MVar5.m_Vector)[3] = 1.0f;
    AP_F4(MVar5.m_Vector)[2] =
         (AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[2] * fVar1 + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[2] * fVar2 + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[2] * fVar3 + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[2] * fVar6) * fVar7;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
    AP_F4(MVar5.m_Vector)[1] =
         ((AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[1] * fVar1 + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[1] * fVar2 + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[1] * fVar3 + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[1] * fVar6) * fVar7 - 2048.0f) /
         (fVar9 * (float)screenHeight_g) + 0.5f;
    AP_F4(MVar5.m_Vector)[0] =
         ((AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[0] * fVar1 + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[0] * fVar2 + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[0] * fVar3 + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[0] * fVar6) * fVar7 - 2048.0f) /
         (fVar8 * (float)screenWidth_g) + 0.5f;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
  }
  return AP_VEC<MAv4>(MVar5.m_Vector);
}

// 0x321b30 PS2Viewport::getScissor
uint64 PS2Viewport::getScissor() {
	// locals in the PS2 build (incl. inlined callees):
	// int left;
	// int top;
	// int width;
	// int height;
	// int scax0;
	// int scax1;
	// int scay0;
	// int scay1;
	int left = vpCvtW(xPosition_m * vpU2F(screenWidth_g));
	int top = vpCvtW(yPosition_m * vpU2F(screenHeight_g));
	int width = vpCvtW(width_m * vpU2F(screenWidth_g));
	int height = vpCvtW(height_m * vpU2F(screenHeight_g));
	// each 32-bit value is sign-extended into the 64-bit register before the shifts (dsll)
	return (uint64)(int64_t)left | ((uint64)(int64_t)(int32_t)(left + width - 1) << 16) | ((uint64)(int64_t)top << 32)
		| ((uint64)(int64_t)(int32_t)(top + height - 1) << 48);
}

// 0x321ca0 PS2Viewport::getXYOffset
uint64 PS2Viewport::getXYOffset() {
	// locals in the PS2 build (incl. inlined callees):
	// int left;
	// int top;
	// int width;
	// int height;
	int left = vpCvtW(xPosition_m * vpU2F(screenWidth_g));
	int top = vpCvtW(yPosition_m * vpU2F(screenHeight_g));
	int width = vpCvtW(width_m * vpU2F(screenWidth_g));
	int height = vpCvtW(height_m * vpU2F(screenHeight_g));
	int32_t x = (int32_t)((uint32_t)(0x800 - left - width / 2) << 4);
	int32_t y = (int32_t)((uint32_t)(0x800 - top - height / 2) << 4);
	// low word sign-extended (sll result), high word shifted up 32 (dsll32)
	return (uint64)(int64_t)x | ((uint64)(uint32_t)y << 32);
}

// 0x321e20 PS2Viewport::setFog
void PS2Viewport::setFog(float nearDistance, float nearValue, float farDistance, float farValue, struct MAv4 colour) {
  float fVar1;
  
  if (this->fogNearDistance_m != nearDistance) {
    this->fogNearDistance_m = nearDistance;
    this->fogParametersChanged_m = true;
  }
  if (this->fogFarDistance_m == farDistance) {
    fVar1 = this->fogNearValue_m;
  }
  else {
    this->fogFarDistance_m = farDistance;
    this->fogParametersChanged_m = true;
    fVar1 = this->fogNearValue_m;
  }
  if (fVar1 == nearValue) {
    fVar1 = this->fogFarValue_m;
  }
  else {
    this->fogNearValue_m = nearValue;
    this->fogParametersChanged_m = true;
    fVar1 = this->fogFarValue_m;
  }
  if (fVar1 != farValue) {
    this->fogFarValue_m = farValue;
    this->fogParametersChanged_m = true;
                    /* end of inlined section */
  }
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* end of inlined section */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* end of inlined section */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* end of inlined section */
  if (((0.03125f < ABS(AP_F4(colour.m_Vector)[0] - AP_F4((this->fogColour_m).m_Vector)[0])) || (0.03125f < ABS(AP_F4(colour.m_Vector)[1] - AP_F4((this->fogColour_m).m_Vector)[1]))) || (0.03125f < ABS(AP_F4(colour.m_Vector)[2] - AP_F4((this->fogColour_m).m_Vector)[2]))) {
    this->fogParametersChanged_m = true;
    AP_COPY4((this->fogColour_m).m_Vector, colour.m_Vector);
  }
  return;
}

// 0x321f20 PS2Viewport::getFogNearDistance
unsigned int PS2Viewport::getFogNearDistance() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v;
	// float result;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal y;
  float y;
  
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  y = ((AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[2] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[2] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[2] * this->fogNearDistance_m + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[2] * 1.0f) / (AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[3] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[3] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[3] * this->fogNearDistance_m + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[3] * 1.0f)) * 0.0625f;
                    /* inlined from z:/projects/maths/mascalar.h */
  y = BITCAST(float,BITCAST(int,y) * (uint)(y < 255.0f) | (uint)(y >= 255.0f) * 0x437f0000);
                    /* end of inlined section */
  return (int)(BITCAST(float,BITCAST(int,y) * (uint)(0.0f < y)));
}

// 0x321fb0 PS2Viewport::getFogFarDistance
unsigned int PS2Viewport::getFogFarDistance() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v;
	// float result;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal y;
  float y;
  
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/mascalar.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  y = ((AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[2] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[2] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[2] * this->fogFarDistance_m + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[2] * 1.0f) / (AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[3] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[3] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[3] * this->fogFarDistance_m + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[3] * 1.0f)) * 0.0625f;
                    /* inlined from z:/projects/maths/mascalar.h */
  y = BITCAST(float,BITCAST(int,y) * (uint)(y < 255.0f) | (uint)(y >= 255.0f) * 0x437f0000);
                    /* end of inlined section */
  return (int)(BITCAST(float,BITCAST(int,y) * (uint)(0.0f < y)));
}

// 0x322058 PS2Viewport::setFieldOfView
void PS2Viewport::setFieldOfView(float fieldOfView) {
  float fVar1;
  
                    /* end of inlined section */
  if ((fieldOfView < 0.02f) || (3.0f < fieldOfView)) {
    fieldOfView = 1.0f;
    fVar1 = this->fieldOfView_m;
  }
  else {
    fVar1 = this->fieldOfView_m;
  }
  if (fVar1 != fieldOfView) {
    this->fieldOfView_m = fieldOfView;
    this->fogParametersChanged_m = true;
  }
  return;
}

// 0x3220c0 PS2Viewport::setViewportSize
void PS2Viewport::setViewportSize(float width, float height) {
	// locals in the PS2 build (incl. inlined callees):
	// float prevWidth;
	// float prevHeight;
  float height_m2;
  float width_m2;
  
  width_m2 = this->width_m;
  height_m2 = this->height_m;
  this->width_m = width;
  this->height_m = height;
  if ((width != width_m2) || (height != height_m2)) {
    initSpecular(this,this->index_m);
  }
  return;
}

// 0x322108 PS2Viewport::setViewportPosition
void PS2Viewport::setViewportPosition(float x, float y) {
	// locals in the PS2 build (incl. inlined callees):
	// float prevXPosition;
	// float prevYPosition;
  float yPosition_m2;
  float xPosition_m2;
  
  xPosition_m2 = this->xPosition_m;
  yPosition_m2 = this->yPosition_m;
  this->xPosition_m = x;
  this->yPosition_m = y;
  if ((x != xPosition_m2) || (y != yPosition_m2)) {
    initSpecular(this,this->index_m);
  }
  return;
}

// 0x322150 PS2Viewport::setWorldToCamera
void PS2Viewport::setWorldToCamera(struct MAm4 &worldToCamera) {
  char cVar1;
  float worldToCamera_w;
  float fVar3;
  float fVar4;
  float fVar5;
  
  if (lockWorldToCamera_g) {
    if (this->worldToCameraLocked_m == false) {
      fVar3 = AP_F4((worldToCamera.m_Matrix).col[0])[1];
      fVar4 = AP_F4((worldToCamera.m_Matrix).col[0])[2];
      fVar5 = AP_F4((worldToCamera.m_Matrix).col[0])[3];
      AP_SET4((this->lockedWorldToCamera_m).m_Matrix.col[0], AP_F4((worldToCamera.m_Matrix).col[0])[0], fVar3, fVar4, fVar5);
      fVar3 = AP_F4((worldToCamera.m_Matrix).col[1])[1];
      fVar4 = AP_F4((worldToCamera.m_Matrix).col[1])[2];
      fVar5 = AP_F4((worldToCamera.m_Matrix).col[1])[3];
      AP_SET4((this->lockedWorldToCamera_m).m_Matrix.col[1], AP_F4((worldToCamera.m_Matrix).col[1])[0], fVar3, fVar4, fVar5);
      fVar3 = AP_F4((worldToCamera.m_Matrix).col[2])[1];
      fVar4 = AP_F4((worldToCamera.m_Matrix).col[2])[2];
      fVar5 = AP_F4((worldToCamera.m_Matrix).col[2])[3];
      AP_SET4((this->lockedWorldToCamera_m).m_Matrix.col[2], AP_F4((worldToCamera.m_Matrix).col[2])[0], fVar3, fVar4, fVar5);
      fVar3 = AP_F4((worldToCamera.m_Matrix).col[3])[0];
      fVar4 = AP_F4((worldToCamera.m_Matrix).col[3])[1];
      fVar5 = AP_F4((worldToCamera.m_Matrix).col[3])[2];
      worldToCamera_w = AP_F4((worldToCamera.m_Matrix).col[3])[3];
      this->worldToCameraLocked_m = true;
      AP_SET4((this->lockedWorldToCamera_m).m_Matrix.col[3], fVar3, fVar4, fVar5, worldToCamera_w);
    }
    if (lockWorldToCamera_g != false) {
      cVar1 = this->worldToCameraLocked_m;
      goto LAB_003221b0;
    }
  }
  this->worldToCameraLocked_m = false;
  cVar1 = this->worldToCameraLocked_m;
LAB_003221b0:
  if (cVar1 == '\0') {
    fVar3 = AP_F4((worldToCamera.m_Matrix).col[0])[1];
    fVar4 = AP_F4((worldToCamera.m_Matrix).col[0])[2];
    fVar5 = AP_F4((worldToCamera.m_Matrix).col[0])[3];
    AP_SET4((this->worldToCamera_m).m_Matrix.col[0], AP_F4((worldToCamera.m_Matrix).col[0])[0], fVar3, fVar4, fVar5);
    fVar3 = AP_F4((worldToCamera.m_Matrix).col[1])[1];
    fVar4 = AP_F4((worldToCamera.m_Matrix).col[1])[2];
    fVar5 = AP_F4((worldToCamera.m_Matrix).col[1])[3];
    AP_SET4((this->worldToCamera_m).m_Matrix.col[1], AP_F4((worldToCamera.m_Matrix).col[1])[0], fVar3, fVar4, fVar5);
    fVar3 = AP_F4((worldToCamera.m_Matrix).col[2])[1];
    fVar4 = AP_F4((worldToCamera.m_Matrix).col[2])[2];
    fVar5 = AP_F4((worldToCamera.m_Matrix).col[2])[3];
    AP_SET4((this->worldToCamera_m).m_Matrix.col[2], AP_F4((worldToCamera.m_Matrix).col[2])[0], fVar3, fVar4, fVar5);
    fVar3 = AP_F4((worldToCamera.m_Matrix).col[3])[1];
    fVar4 = AP_F4((worldToCamera.m_Matrix).col[3])[2];
    fVar5 = AP_F4((worldToCamera.m_Matrix).col[3])[3];
    AP_SET4((this->worldToCamera_m).m_Matrix.col[3], AP_F4((worldToCamera.m_Matrix).col[3])[0], fVar3, fVar4, fVar5);
  }
  this->buildClipPlanes();
  this->buildCameraToScreenMatrix();
  this->calculateCameraPosition();
  return;
}

// 0x322200 PS2Viewport::getCameraScale
struct MAv4 PS2Viewport::getCameraScale() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  
                    /* inlined from z:/projects/maths/mascalar.h */
  fVar3 = ABS(AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[1]);
  fVar2 = ABS(AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[0]);
  AP_F4(MVar1.m_Vector)[3] = fVar3;
  AP_F4(MVar1.m_Vector)[2] = fVar2;
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
  AP_F4(MVar1.m_Vector)[1] = fVar3;
  AP_F4(MVar1.m_Vector)[0] = fVar2;
                    /* end of inlined section */
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x322230 PS2Viewport::modelVisible
bool PS2Viewport::modelVisible(PI_MODEL_HANDLE modelHandle, struct MAm4 &instanceToWorld, float extrusionLength, uint32 roomMask) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Model *model;
	auto *instanceToWorld__p = &instanceToWorld;
  bool bVar1;
  Model *model;
  
  model = getModel(modelHandle);
  if (model == (Model *)0x0) {
    bVar1 = false;
  }
  else {
    bVar1 = modelIsVisible(this, model, *instanceToWorld__p, this->occluders_m, LT_HIGH, roomMask);
    if ((!bVar1) && (bVar1 = this->shadowVolumeVisible(model, *(instanceToWorld__p), this->occluders_m, LT_HIGH, extrusionLength), !bVar1)) {
      return false;
    }
    bVar1 = true;
  }
  return bVar1;
}

// 0x3222e8 PS2Viewport::boxVisible
bool PS2Viewport::boxVisible(struct MAv4 *box, bool bOccluderCheck, bool bAntiOccluderCheck, uint32 roomMask) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 *points;
	// bool doOcclusion;
	// bool doAntiOcclusion;
	// uint32 roomMask;
  CFrustrum *this_00;
  bool bVar1;
  
  this_00 = this->occluders_m;
  if (this_00 == nullptr) {
    bVar1 = true;
  }
  else {
                    /* inlined from
                       z:/projects/hamster/02.28_D4/hamster/Renderer/Common/CFrustrum_new.h */
    bVar1 = this_00->IsBoxInFrustrum(box);
    if (bVar1) {
      if (bOccluderCheck) {
        if ((!bAntiOccluderCheck) || (bVar1 = this_00->IsBoxAntiOccluded(box, roomMask), !bVar1)) {
          bVar1 = this_00->IsBoxOccluded(box);
          bVar1 = !bVar1;
        }
        else {
          bVar1 = false;
        }
      }
      else {
        bVar1 = true;
      }
    }
    else {
      bVar1 = false;
    }
  }
  return bVar1;
}

// 0x322390 PS2Viewport::addParticleInstance
void PS2Viewport::addParticleInstance(struct SParticleGroupInstance *instance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct ParticleModel *model;
	if (renderer_g->dmaIsFull(5)) return;
	numParticles_g = numParticles_g + 1;
	struct Model *model = getModel(instance->hParticleGroup);
	if (model != nullptr) ((struct ParticleModel *)model)->addModel(displayList_m, instance, index_m);
}

// 0x322408 PS2Viewport::addSprites
void PS2Viewport::addSprites(struct SSpriteInstance *sprites) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nContainerID;
	if (renderer_g->dmaIsFull(5)) return;
	// material handle with 0xffff in the high half = no material
	if ((int16_t)(sprites->materialID.handle_m >> 16) == -1) displayList_m->addUntexturedSprites(sprites, this);
	else displayList_m->addSprites(sprites, this);
}

// 0x322480 PS2Viewport::addStrips
void PS2Viewport::addStrips(struct PS2StripInstance *strips) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nContainerID;
	if (renderer_g->dmaIsFull(5)) return;
	if ((int16_t)(strips->materialID.handle_m >> 16) == -1) displayList_m->addUntexturedStrips(strips, this);
	else displayList_m->addStrips(strips, this);
}

// 0x3224f8 PS2Viewport::calculateCameraPosition
void PS2Viewport::calculateCameraPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 cameraToWorld;
  MAm4 cameraToWorld;
  
  ((MAm4 *)(&cameraToWorld))->MAm4::invertRotateTranslate(this->worldToCamera_m);
  AP_F4((this->cameraPosition_m).m_Vector)[0] = AP_F4(cameraToWorld.m_Matrix.col[3])[0];
  AP_F4((this->cameraPosition_m).m_Vector)[1] = AP_F4(cameraToWorld.m_Matrix.col[3])[1];
  AP_F4((this->cameraPosition_m).m_Vector)[2] = AP_F4(cameraToWorld.m_Matrix.col[3])[2];
  AP_F4((this->cameraPosition_m).m_Vector)[3] = AP_F4(cameraToWorld.m_Matrix.col[3])[3];
  return;
}

// 0x322540 PS2Viewport::getHyperlowMaxZ
float PS2Viewport::getHyperlowMaxZ() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 v;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
  float fVar1;
  
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
  fVar1 = (renderer_g->moodSettings_m).hyperlowDistance;
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* inlined from z:/projects/maths/PS2/ma4matrices.h */
                    /* end of inlined section */
  return (AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[2] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[2] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[2] * fVar1 + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[2] * 1.0f) /
         (AP_F4((this->cameraToScreen_m).m_Matrix.col[0])[3] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[1])[3] * 0.0f + AP_F4((this->cameraToScreen_m).m_Matrix.col[2])[3] * fVar1 + AP_F4((this->cameraToScreen_m).m_Matrix.col[3])[3] * 1.0f);
}

