// STATUS: NOT STARTED

#ifndef PROJECTS_MATHS_ADDITIONALMATHS_H
#define PROJECTS_MATHS_ADDITIONALMATHS_H

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void ConvertVectorToForceAndRotation(MAv4ref v4Forward, MAv4ref v4Change, MAreal &fForce, MAreal &fRotation);
MAm4 CreateLookAtMatrix(MAv4ref from, MAv4ref to, MAv4ref normal);
void Reorthonormalise(MAm4 &mat, int nPrimaryAxis, int nSecondaryAxis);
void Reorthonormalise(MAm3 &mat, int nPrimaryAxis, int nSecondaryAxis);
MAm4 LinearInterpolate(MAm4 &from, MAm4 &to, MAreal ratio, int nPrimaryAxis, int nSecondaryAxis);
uint32_t CompressQuat32(MAq orientation);
MAq DecompressQuat32(uint32_t compressed_orientation);
uint16_t CompressNormal16_1(MAv4ref normal);
MAv4 DecompressNormal16_1(uint16_t packed_normal);
MAreal LinearInterpolate(MAreal lhs, MAreal rhs, MAreal t);
MAreal LinearInterpolateAngles(MAreal lhs, MAreal rhs, MAreal t);
uint32_t CompressNormal32_1(MAv4ref normal);
MAv4 DecompressNormal32_1(uint32_t packed_normal);

#endif // PROJECTS_MATHS_ADDITIONALMATHS_H
