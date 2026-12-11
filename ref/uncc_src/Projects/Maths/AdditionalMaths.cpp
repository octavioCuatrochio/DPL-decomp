// STATUS: NOT STARTED

#include "AdditionalMaths.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void ConvertVectorToForceAndRotation(MAv4ref v4Forward, MAv4ref v4Change, MAreal &fForce, MAreal &fRotation) {
	MAv4 v4F;
	MAv4 v4C;
	MAreal dot;
	MAreal result;
	MAreal angle;
	MAreal cosine;
	MAreal cosine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
}

MAm4 CreateLookAtMatrix(MAv4ref from, MAv4ref to, MAv4ref normal) {
	MAm4 result;
}

void Reorthonormalise(MAm4 &mat, int nPrimaryAxis, int nSecondaryAxis) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void Reorthonormalise(MAm3 &mat, int nPrimaryAxis, int nSecondaryAxis) {
	int nTertiaryAxis;
	MAm3 *this;
	MAint colIndex;
	MAm3 *this;
	MAint colIndex;
	MAm3 *this;
	MAint colIndex;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAint colIndex;
	MAm3 *this;
	MAm3 *this;
}

MAm4 LinearInterpolate(MAm4 &from, MAm4 &to, MAreal ratio, int nPrimaryAxis, int nSecondaryAxis) {
	MAm4 m4Result;
	MAm4 *this;
	MAm4 *this;
	MAreal t;
	MAint dummy;
	MAm4 *this;
	MAm4 *this;
	MAreal t;
	MAm4 *this;
	MAm4 *this;
	MAreal t;
}

uint32_t CompressQuat32(MAq orientation) {
	int largest1;
	int largest2;
	int the_big_one;
	uint32_t compressed_quat;
	int shift;
	int i;
	MAq *this;
	MAint i;
	MAreal x;
	MAint i;
	MAreal x;
	MAint i;
	int i;
	MAq *this;
	MAint i;
	MAreal x;
	MAint i;
	MAreal x;
	MAint i;
	int i;
	int compressed_value;
	MAint i;
}

MAq DecompressQuat32(uint32_t compressed_orientation) {
	int largest1;
	int largest2;
	MAq orientation;
	int shift;
	float sq_sum;
	MAint i;
	MAint i;
	MAint i;
	int i;
	MAint i;
	MAint i;
	MAint i;
	MAint i;
}

uint16_t CompressNormal16_1(MAv4ref normal) {
	int sign_bits;
	float y;
	float z;
	float sum;
	int iy;
	int MaxXZDiv;
	int ixz;
	int index;
	MAreal result;
	MAreal result;
	MAreal result;
}

MAv4 DecompressNormal16_1(uint16_t packed_normal) {
	int sign_bits;
	int index;
	int iy;
	int ixz;
	float xz_scale;
	float x;
	float y;
	float z;
	float xz_ratio;
	uint128_t t1;
	uint128_t t2;
}

bool MAm4::approxEqual(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
	MAm4 *this;
	MAm4 *this;
	uint64_t result64;
	uint128_t resultI;
}

MAreal LinearInterpolate(MAreal lhs, MAreal rhs, MAreal t) {}

MAreal LinearInterpolateAngles(MAreal lhs, MAreal rhs, MAreal t) {}

uint32_t CompressNormal32_1(MAv4ref normal) {
	uint32_t x;
	uint32_t y;
	uint32_t z;
	MAreal result;
	MAreal result;
	MAreal result;
}

MAv4 DecompressNormal32_1(uint32_t packed_normal) {
	uint128_t t2;
	uint128_t t1;
}
