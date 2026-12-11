// STATUS: NOT STARTED

#include "animJoint.h"

CJointState AnimLib::CJointState::operator+(CJointState &other) {
	MAq *this;
	CJointState *this;
	CRotatedJointState *this;
	MAq *this;
}

bool AnimLib::CAnimJoint::GetTranslation(MAv4 &translation, MAreal animAlpha) {
	size_t prev;
	size_t next;
	MAreal ratio;
	CAnimJoint *this;
	CAnimJoint *this;
	CAnimJoint *this;
	CAnimJoint *this;
	CompressedRotationKey *rk_ptr;
	CompressedTimeStamp *ts_ptr;
	CAnimJoint *this;
	MAreal t;
	size_t &prev;
	size_t &next;
	MAreal &ratio;
	MAreal _t;
	int32 midkey;
	int32 botkey;
	int32 topkey;
	CAnimJoint *this;
	uint32 index;
	CompressedPositionKey *pk_ptr;
	CompressedRotationKey *rk_ptr;
	CompressedTimeStamp *ts_ptr;
	CAnimJoint *this;
	uint32 index;
	CompressedPositionKey *pk_ptr;
	CompressedRotationKey *rk_ptr;
	CompressedTimeStamp *ts_ptr;
	MAint dummy;
	CAnimJoint *this;
	CompressedPositionKey *pk_ptr;
	CompressedRotationKey *rk_ptr;
	CompressedTimeStamp *ts_ptr;
}

bool AnimLib::CAnimJoint::GetRotation(MAq &rotation, MAreal animAlpha) {
	size_t prev;
	size_t next;
	MAreal ratio;
	CAnimJoint *this;
	CAnimJoint *this;
	CAnimJoint *this;
	CAnimJoint *this;
	CAnimJoint *this;
	MAreal t;
	size_t &prev;
	size_t &next;
	MAreal &ratio;
	MAreal _t;
	int32 midkey;
	int32 botkey;
	int32 topkey;
	CAnimJoint *this;
	uint32 index;
	CompressedRotationKey *rk_ptr;
	CAnimJoint *this;
	uint32 index;
	CompressedRotationKey *rk_ptr;
	CAnimJoint *this;
}

MAq AnimLib::nLerp(MAq &lhs, MAq &rhs, MAreal by) {
	MAq result;
	MAreal normR;
	MAreal result;
	MAreal dummy;
	MAreal t;
	MAreal dummy;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal s;
	MAreal s;
	MAreal dummy;
}

CRotatedJointState* AnimLib::CRotatedJointState::CRotatedJointState() {}

CRotatedJointState* AnimLib::CRotatedJointState::CRotatedJointState(MAq &rot) {
	MAq *this;
}

void AnimLib::CRotatedJointState::Blend(CRotatedJointState &otherJoint, MAreal by) {}

MAm4 AnimLib::CRotatedJointState::GetMatrix() {
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 result;
}

void AnimLib::CRotatedJointState::SetMatrix(MAm4 &mat) {
	MAq result;
}

void AnimLib::CRotatedJointState::SetId() {
	MAq *this;
}

CRotatedJointState AnimLib::CRotatedJointState::operator+(CRotatedJointState &other) {}

CJointState* AnimLib::CJointState::CJointState() {}

CJointState* AnimLib::CJointState::CJointState(MAv4 &pos, MAq &rot) {
	CRotatedJointState *this;
	MAq *this;
}

void AnimLib::CJointState::Blend(CJointState &otherJoint, MAreal by) {
	CRotatedJointState *this;
	CRotatedJointState &otherJoint;
	MAreal by;
	MAreal t;
	MAint dummy;
}

void AnimLib::CJointState::Blend(CRotatedJointState &otherJoint, MAreal by) {
	CRotatedJointState *this;
}

MAm4 AnimLib::CJointState::GetMatrix() {
	MAm4 *this;
	MAq &q;
	MAq &q;
	MAm4 result;
}

void AnimLib::CJointState::SetMatrix(MAm4 &mat) {
	MAm4 &m;
	MAq result;
	MAm4 *this;
}

void AnimLib::CJointState::SetId() {
	MAq *this;
}

CRotatedJointState AnimLib::CJointState::operator+(CRotatedJointState &other) {}

CAnimJoint* AnimLib::CAnimJoint::CAnimJoint() {}

size_t AnimLib::CAnimJoint::GetJointSize() {}

size_t AnimLib::CAnimJoint::GetJointSize(uint32 pos_key_count, uint32 rot_key_count) {}

size_t AnimLib::CAnimJoint::GetPositionKeyCount() {}

size_t AnimLib::CAnimJoint::GetRotationKeyCount() {}

MAreal AnimLib::CAnimJoint::GetEndTime() {
	CAnimJoint *this;
	CAnimJoint *this;
	CAnimJoint *this;
	CAnimJoint *this;
}

MAreal AnimLib::CAnimJoint::GetRotationKeyTimeStamp(uint32 index) {
	CompressedTimeStamp *ts_ptr;
}

MAq AnimLib::CAnimJoint::GetRotationKey(uint32 index) {
	CompressedTimeStamp *ts_ptr;
	CompressedRotationKey *rk_ptr;
}

MAreal AnimLib::CAnimJoint::GetPositionKeyTimeStamp(uint32 index) {
	CompressedTimeStamp *ts_ptr;
	CompressedRotationKey *rk_ptr;
}

MAv4 AnimLib::CAnimJoint::GetPositionKey(uint32 index) {
	CompressedTimeStamp *ts_ptr;
	CompressedRotationKey *rk_ptr;
	CompressedPositionKey *pk_ptr;
}

CompressedTimeStamp* AnimLib::CAnimJoint::GetRotationKeyTimeStampArray() {}

CompressedTimeStamp* AnimLib::CAnimJoint::GetPositionKeyTimeStampArray() {
	CompressedTimeStamp *ts_ptr;
	CompressedRotationKey *rk_ptr;
}

void AnimLib::CAnimJoint::GetInterpolationParams(MAreal t, size_t array_size, CompressedTimeStamp *timestamp_array, size_t &prev, size_t &next, MAreal &ratio) {
	MAreal _t;
	int32 topkey;
	int32 botkey;
	int32 midkey;
}

uint32 AnimLib::CAnimJoint::GetState(CRotatedJointState &state, MAreal animAlpha) {}

uint32 AnimLib::CAnimJoint::GetState(CJointState &state, MAreal animAlpha) {
	uint32 result;
}

void AnimLib::CAnimJoint::~CAnimJoint(int __in_chrg) {}

MAm3 MAm3::construct(MAm4 &m) {
	MAm3 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq& MAq::operator=(MAm3 m) {
	MAreal trace;
	MAreal s;
	MAq result;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAq *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	int i;
	int j;
	int k;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAq *this;
	MAint i;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
}
