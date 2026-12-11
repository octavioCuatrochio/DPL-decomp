// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/AI/AIVirtualVehicle/AIVirtualVehicle.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/AIVirtualVehicle/AIVirtualVehicle.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38b7a8 AIVirtualVehicleClass::~AIVirtualVehicleClass
AIVirtualVehicleClass::~AIVirtualVehicleClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVirtualVehicleClass *pToCopy;
	// struct AIVirtualVehicleClass *from;
	// struct AIVirtualVehicleClass *p;
	// int __in_chrg;

  ((CVehicleSoundManager *)(_7hamster_g_aSingletons[0x5f]))->CVehicleSoundManager::RemoveVirtualVehicle(CAutoPtr_const_AIVirtualVehicleClass_int_{(decltype(CAutoPtr_const_AIVirtualVehicleClass_int_::m_pPointer))(this)});

  return;
}

// 0x38b810 AIVirtualVehicleClass::AIVirtualVehicleInitialise
void AIVirtualVehicleClass::AIVirtualVehicleInitialise(struct CAutoPtr_const_IVehicleSpecification_int_ inVehicleSpecification, int32 inTint, MAv3ref inSize, MAv4ref inPosition, MAv4ref inTangent, MAv4ref inNormal, MAv4ref inBinormal, MAv4ref inVelocity) {
  uint32 uVar1;
  float inPosition_x;
  float inPosition_y;
  float inPosition_z;
  float inPosition_w;
  float inTangent_x;
  float inTangent_y;
  float inTangent_z;
  float inTangent_w;
  float inNormal_x;
  float inNormal_y;
  float inNormal_z;
  float inNormal_w;
  float inBinormal_x;
  float inBinormal_y;
  float inBinormal_z;
  float inBinormal_w;
  
  inBinormal_x = AP_F4(inBinormal.m_Vector)[0];
  inBinormal_y = AP_F4(inBinormal.m_Vector)[1];
  inBinormal_z = AP_F4(inBinormal.m_Vector)[2];
  inBinormal_w = AP_F4(inBinormal.m_Vector)[3];
  inNormal_x = AP_F4(inNormal.m_Vector)[0];
  inNormal_y = AP_F4(inNormal.m_Vector)[1];
  inNormal_z = AP_F4(inNormal.m_Vector)[2];
  inNormal_w = AP_F4(inNormal.m_Vector)[3];
  inTangent_x = AP_F4(inTangent.m_Vector)[0];
  inTangent_y = AP_F4(inTangent.m_Vector)[1];
  inTangent_z = AP_F4(inTangent.m_Vector)[2];
  inTangent_w = AP_F4(inTangent.m_Vector)[3];
  inPosition_x = AP_F4(inPosition.m_Vector)[0];
  inPosition_y = AP_F4(inPosition.m_Vector)[1];
  inPosition_z = AP_F4(inPosition.m_Vector)[2];
  inPosition_w = AP_F4(inPosition.m_Vector)[3];
  (this->m_piVehicleSpecification).m_pPointer = inVehicleSpecification.m_pPointer;
  this->m_i32Tint = inTint;
  AP_COPY4((this->m_v3Size).m_Vector, inSize.m_Vector);
  AP_COPY4((this->m_v4Velocity).m_Vector, inVelocity.m_Vector);
  AP_SET4((this->m_v4Position).m_Vector, inPosition_x, inPosition_y, inPosition_z, inPosition_w);
  AP_SET4((this->m_v4Normal).m_Vector, inNormal_x, inNormal_y, inNormal_z, inNormal_w);
  AP_SET4((this->m_v4Binormal).m_Vector, inBinormal_x, inBinormal_y, inBinormal_z, inBinormal_w);
  uVar1 = (*(uint32 *)&((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame);
  AP_SET4((this->m_mam4OldTransformationMatrix).m_Matrix.col[0], inNormal_x, inNormal_y, inNormal_z, inNormal_w);
  this->m_ui32StepGameFrame = uVar1;
  AP_SET4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1], inBinormal_x, inBinormal_y, inBinormal_z, inBinormal_w);
  AP_SET4((this->m_mam4OldTransformationMatrix).m_Matrix.col[2], inTangent_x, inTangent_y, inTangent_z, inTangent_w);
  AP_SET4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3], inPosition_x, inPosition_y, inPosition_z, inPosition_w);
  this->m_bRightIndicatorOn = false;
  this->m_rNewJourneyParameter = 0.0f;
  this->m_rOldJourneyParameter = 0.0f;
  this->m_rLastCalculatedJourneyParameter = 0.0f;
  AP_SET4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0], inNormal_x, inNormal_y, inNormal_z, inNormal_w);
  AP_SET4((this->m_mam4NewTransformationMatrix).m_Matrix.col[0], inNormal_x, inNormal_y, inNormal_z, inNormal_w);
  AP_SET4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1], inBinormal_x, inBinormal_y, inBinormal_z, inBinormal_w);
  AP_SET4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1], inBinormal_x, inBinormal_y, inBinormal_z, inBinormal_w);
  AP_SET4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2], inTangent_x, inTangent_y, inTangent_z, inTangent_w);
  AP_SET4((this->m_mam4NewTransformationMatrix).m_Matrix.col[2], inTangent_x, inTangent_y, inTangent_z, inTangent_w);
  AP_SET4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3], inPosition_x, inPosition_y, inPosition_z, inPosition_w);
  AP_SET4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3], inPosition_x, inPosition_y, inPosition_z, inPosition_w);
  this->m_bNightlightsOn = false;
  this->m_bBrakeLightsOn = false;
  this->m_bLeftIndicatorOn = false;
  return;
}

// 0x38b890 AIVirtualVehicleClass::GetPosition
struct MAv4 AIVirtualVehicleClass::GetPosition() {
  return AP_VEC<MAv4>((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3]);
}

// 0x38b898 AIVirtualVehicleClass::GetHeading
MAreal AIVirtualVehicleClass::GetHeading() {
  MAreal MVar1;
  
  MVar1 = maATan2(AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[0], AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[2]);
  return MVar1;
}

// 0x38b8c8 AIVirtualVehicleClass::GetVelocity
struct MAv4 AIVirtualVehicleClass::GetVelocity() {
  return AP_VEC<MAv4>(*&(this->m_v4Velocity).m_Vector);
}

// 0x38b8d0 AIVirtualVehicleClass::GetSpeed
MAreal AIVirtualVehicleClass::GetSpeed() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
  float v4Velocity_x;
  float v4Velocity_y;
  float v4Velocity_z;
  float v4Velocity_w;
  
  v4Velocity_x = AP_F4((this->m_v4Velocity).m_Vector)[0];
  v4Velocity_y = AP_F4((this->m_v4Velocity).m_Vector)[1];
  v4Velocity_z = AP_F4((this->m_v4Velocity).m_Vector)[2];
  v4Velocity_w = AP_F4((this->m_v4Velocity).m_Vector)[3];
  return SQRT(v4Velocity_x * v4Velocity_x + v4Velocity_y * v4Velocity_y + v4Velocity_z * v4Velocity_z + v4Velocity_w * v4Velocity_w);
}

// 0x38b900 AIVirtualVehicleClass::GetHeadingVector
struct MAv4 AIVirtualVehicleClass::GetHeadingVector() {
  return AP_VEC<MAv4>((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2]);
}

// 0x38b908 AIVirtualVehicleClass::GetMatrix
struct MAm4 AIVirtualVehicleClass::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] =
       AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = fVar2;
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = fVar3;
  fVar1 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] =
       AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = fVar2;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = fVar3;
  fVar1 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] =
       AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = fVar2;
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = fVar3;
  fVar1 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] =
       AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = fVar1;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = fVar2;
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = fVar3;
  return __ret;
}

// 0x38b930 AIVirtualVehicleClass::movingObjectWidth
float AIVirtualVehicleClass::movingObjectWidth() {
  return AP_F4((this->m_v3Size).m_Vector)[0];
}

// 0x38b938 AIVirtualVehicleClass::movingObjectLength
float AIVirtualVehicleClass::movingObjectLength() {
  return AP_F4((this->m_v3Size).m_Vector)[2];
}

// 0x38b940 AIVirtualVehicleClass::movingObjectHeight
float AIVirtualVehicleClass::movingObjectHeight() {
  return AP_F4((this->m_v3Size).m_Vector)[1];
}

// 0x38b948 AIVirtualVehicleClass::GetBoundingRadius
MAreal AIVirtualVehicleClass::GetBoundingRadius() {
  return ((this->m_piVehicleSpecification).m_pPointer)->m_BoundingRadius;
}

// 0x38bba8 AIVirtualVehicleClass::AIVirtualVehicleClass
AIVirtualVehicleClass::AIVirtualVehicleClass() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;

  AP_SET4((this->m_v3Size).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_v4Velocity).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_rLastCalculatedJourneyParameter = 0.0f;
  this->m_bDriver = true;
  (this->m_piVehicleSpecification).m_pPointer = nullptr;
  this->m_i32Tint = 0;
  AP_SET4((this->m_v4Position).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_v4Normal).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_v4Binormal).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_ui32StepGameFrame = 0;
  this->m_rNewJourneyParameter = 0.0f;
  this->m_rOldJourneyParameter = 0.0f;
  this->m_bNightlightsOn = false;
  this->m_bBrakeLightsOn = false;
  this->m_bLeftIndicatorOn = false;
  this->m_bRightIndicatorOn = false;
}

// 0x38e6a8 AIVirtualVehicleClass::ChangeRestHeight
void AIVirtualVehicleClass::ChangeRestHeight(MAreal inRestHeightAdjustment) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal dummy;
  float mam4CurrentTransformationMatrix_x;
  float mam4CurrentTransformationMatrix_x2;
  float mam4CurrentTransformationMatrix_y;
  float mam4CurrentTransformationMatrix_y2;
  float mam4CurrentTransformationMatrix_z;
  float mam4CurrentTransformationMatrix_z2;
  float mam4CurrentTransformationMatrix_w;
  float mam4CurrentTransformationMatrix_w2;
  float mam4NewTransformationMatrix_x;
  float mam4NewTransformationMatrix_y;
  float mam4OldTransformationMatrix_y;
  float mam4NewTransformationMatrix_z;
  float mam4OldTransformationMatrix_z;
  float mam4NewTransformationMatrix_w;
  float mam4OldTransformationMatrix_w;
  float mam4NewTransformationMatrix_x2;
  float mam4OldTransformationMatrix_y2;
  float mam4NewTransformationMatrix_y2;
  float mam4OldTransformationMatrix_z2;
  float mam4NewTransformationMatrix_z2;
  float mam4OldTransformationMatrix_w2;
  float mam4NewTransformationMatrix_w2;
  
  mam4OldTransformationMatrix_y2 = AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[1];
  mam4OldTransformationMatrix_z2 = AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[2];
  mam4OldTransformationMatrix_w2 = AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[3];
  mam4NewTransformationMatrix_x = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[0];
  mam4NewTransformationMatrix_y = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[1];
  mam4NewTransformationMatrix_z = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[2];
  mam4NewTransformationMatrix_w = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[3];
  mam4CurrentTransformationMatrix_x = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[0];
  mam4CurrentTransformationMatrix_y = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[1];
  mam4CurrentTransformationMatrix_z = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[2];
  mam4CurrentTransformationMatrix_w = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[3];
  mam4OldTransformationMatrix_y = AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[1];
  mam4OldTransformationMatrix_z = AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[2];
  mam4OldTransformationMatrix_w = AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[3];
  mam4NewTransformationMatrix_x2 = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[0];
  mam4NewTransformationMatrix_y2 = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[1];
  mam4NewTransformationMatrix_z2 = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[2];
  mam4NewTransformationMatrix_w2 = AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[3];
  mam4CurrentTransformationMatrix_x2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[0];
  mam4CurrentTransformationMatrix_y2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[1];
  mam4CurrentTransformationMatrix_z2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[2];
  mam4CurrentTransformationMatrix_w2 = AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[3];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[0] =
       AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[0] +
       AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[0] * inRestHeightAdjustment;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[1] =
       mam4OldTransformationMatrix_y + mam4OldTransformationMatrix_y2 * inRestHeightAdjustment;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[2] =
       mam4OldTransformationMatrix_z + mam4OldTransformationMatrix_z2 * inRestHeightAdjustment;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[3] =
       mam4OldTransformationMatrix_w + mam4OldTransformationMatrix_w2 * inRestHeightAdjustment;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[0] =
       mam4CurrentTransformationMatrix_x2 + mam4CurrentTransformationMatrix_x * inRestHeightAdjustment;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[1] =
       mam4CurrentTransformationMatrix_y2 + mam4CurrentTransformationMatrix_y * inRestHeightAdjustment;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[2] =
       mam4CurrentTransformationMatrix_z2 + mam4CurrentTransformationMatrix_z * inRestHeightAdjustment;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[3] =
       mam4CurrentTransformationMatrix_w2 + mam4CurrentTransformationMatrix_w * inRestHeightAdjustment;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[0] = mam4NewTransformationMatrix_x2 + mam4NewTransformationMatrix_x * inRestHeightAdjustment
  ;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[1] =
       mam4NewTransformationMatrix_y2 + mam4NewTransformationMatrix_y * inRestHeightAdjustment;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[2] =
       mam4NewTransformationMatrix_z2 + mam4NewTransformationMatrix_z * inRestHeightAdjustment;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[3] =
       mam4NewTransformationMatrix_w2 + mam4NewTransformationMatrix_w * inRestHeightAdjustment;
  return;
}

// 0x38f140 AIVirtualVehicleClass::AIVirtualVehicleClass
AIVirtualVehicleClass::AIVirtualVehicleClass(struct AIVirtualVehicleClass &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IMovingObject &_ctor_arg;
	// struct IGetMatrix &_ctor_arg;
	// struct IGetPosition &_ctor_arg;
	// struct IInterface &_ctor_arg;
  float fVar1;
  float fVar2;
  float fVar3;

  (this->m_piVehicleSpecification).m_pPointer = (_ctor_arg.m_piVehicleSpecification).m_pPointer;
  this->m_i32Tint = _ctor_arg.m_i32Tint;
  fVar1 = AP_F4((_ctor_arg.m_v3Size).m_Vector)[1];
  fVar2 = AP_F4((_ctor_arg.m_v3Size).m_Vector)[2];
  fVar3 = AP_F4((_ctor_arg.m_v3Size).m_Vector)[3];
  AP_SET4((this->m_v3Size).m_Vector, AP_F4((_ctor_arg.m_v3Size).m_Vector)[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((_ctor_arg.m_v4Position).m_Vector)[1];
  fVar2 = AP_F4((_ctor_arg.m_v4Position).m_Vector)[2];
  fVar3 = AP_F4((_ctor_arg.m_v4Position).m_Vector)[3];
  AP_SET4((this->m_v4Position).m_Vector, AP_F4((_ctor_arg.m_v4Position).m_Vector)[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((_ctor_arg.m_v4Normal).m_Vector)[1];
  fVar2 = AP_F4((_ctor_arg.m_v4Normal).m_Vector)[2];
  fVar3 = AP_F4((_ctor_arg.m_v4Normal).m_Vector)[3];
  AP_SET4((this->m_v4Normal).m_Vector, AP_F4((_ctor_arg.m_v4Normal).m_Vector)[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((_ctor_arg.m_v4Binormal).m_Vector)[1];
  fVar2 = AP_F4((_ctor_arg.m_v4Binormal).m_Vector)[2];
  fVar3 = AP_F4((_ctor_arg.m_v4Binormal).m_Vector)[3];
  AP_SET4((this->m_v4Binormal).m_Vector, AP_F4((_ctor_arg.m_v4Binormal).m_Vector)[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((_ctor_arg.m_v4Velocity).m_Vector)[1];
  fVar2 = AP_F4((_ctor_arg.m_v4Velocity).m_Vector)[2];
  fVar3 = AP_F4((_ctor_arg.m_v4Velocity).m_Vector)[3];
  AP_SET4((this->m_v4Velocity).m_Vector, AP_F4((_ctor_arg.m_v4Velocity).m_Vector)[0], fVar1, fVar2, fVar3);
  this->m_ui32StepGameFrame = _ctor_arg.m_ui32StepGameFrame;
  this->m_rNewJourneyParameter = _ctor_arg.m_rNewJourneyParameter;
  this->m_rOldJourneyParameter = _ctor_arg.m_rOldJourneyParameter;
  this->m_rLastCalculatedJourneyParameter = _ctor_arg.m_rLastCalculatedJourneyParameter;
  fVar1 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[0])[3];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[0])[0] =
       AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[0])[0];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[1])[3];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[0] =
       AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[1])[0];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[2])[3];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[2])[0] =
       AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[2])[0];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[3])[3];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[0] =
       AP_F4((_ctor_arg.m_mam4OldTransformationMatrix).m_Matrix.col[3])[0];
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->m_mam4OldTransformationMatrix).m_Matrix.col[3])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[0])[3];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[0])[0] =
       AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[0])[0];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[1])[3];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[0] =
       AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[1])[0];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[2])[3];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[2])[0] =
       AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[2])[0];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[3])[3];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[0] =
       AP_F4((_ctor_arg.m_mam4NewTransformationMatrix).m_Matrix.col[3])[0];
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->m_mam4NewTransformationMatrix).m_Matrix.col[3])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[3];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[0] =
       AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[0];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[1] = fVar1;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[2] = fVar2;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[0])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[3];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[0] =
       AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[0];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[1] = fVar1;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[2] = fVar2;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[1])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[3];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[0] =
       AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[0];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[1] = fVar1;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[2] = fVar2;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[2])[3] = fVar3;
  fVar1 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[1];
  fVar2 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[2];
  fVar3 = AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[3];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[0] =
       AP_F4((_ctor_arg.m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[0];
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[1] = fVar1;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[2] = fVar2;
  AP_F4((this->m_mam4CurrentTransformationMatrix).m_Matrix.col[3])[3] = fVar3;
  this->m_bNightlightsOn = _ctor_arg.m_bNightlightsOn;
  this->m_bBrakeLightsOn = _ctor_arg.m_bBrakeLightsOn;
  this->m_bLeftIndicatorOn = _ctor_arg.m_bLeftIndicatorOn;
  this->m_bRightIndicatorOn = _ctor_arg.m_bRightIndicatorOn;
  this->m_bDriver = _ctor_arg.m_bDriver;
}

