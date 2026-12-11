// STATUS: NOT STARTED

#include "LookAt.h"

MAreal CLookAt::s_fForever;
MAreal CLookAt::s_fNever = -3.40282347e+38f;
MAreal CLookAt::s_fZero = 1.1920929e-07f;
MAreal CLookAt::s_fDefaultStepTime;
MAreal CLookAt::s_fDefaultFromTime = 0.275f;
MAreal CLookAt::s_fDefaultToTime = 0.25f;
MAreal CLookAt::s_fDefaultBound = 3.14159274f;
CTarget CLookAt::s_cNoTarget;
MAq CLookAt::s_qDefault;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLookAt::Initialise(CAutoPtr<CTarget,int> p_target, MAqref lookFrom, MAqref lookIdle, MAreal duration, bool bound, MAreal boundAng) {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
}

void CLookAt::Initialise(MAv4ref position, MAqref lookFrom, MAqref lookIdle, MAreal duration, bool bound, MAreal boundAng) {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
}

void CLookAt::Release() {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	float result;
	int128_t vec1;
}

void CLookAt::Step(MAv4ref facing, MAv4ref up, MAreal dt) {
	CLookAt *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CLookAt *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
}

MAv4 CLookAt::LookAt(MAm4ref m, MAv4ref off, MAqref ori, MAqref animOri) {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	MAv4 vTarget;
	MAm4 m4WorldToLook;
	CAutoPtr<CTarget,int> *this;
	MAreal result;
	MAreal fRLen;
	MAreal s;
	MAv4 vLook;
	MAq to;
	MAreal fAxisSinTheta;
	MAreal fAxisTheta;
	MAq targetTo;
	MAq lookTo;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal sine;
	MAreal fResult;
	MAreal cosine;
	MAreal fResult;
	MAreal s;
	MAreal dummy;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAv4 &rhs;
	MAreal result;
	MAreal result;
	MAreal fAng;
	MAq qCross;
	MAreal theta;
	MAreal theta;
	MAreal theta;
	MAreal halfTheta;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal x;
	int128_t vec1;
	float result;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAq qRot;
	MAv4 vTarget;
	MAreal result;
	MAq from;
	MAq to;
	MAreal s;
	MAq fromLook;
}

MAm4 CLookAt::Looking(MAm4ref m, MAv4ref off, MAqref ori, MAqref anim) {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	MAv4 vLookAt;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 result;
	MAq looking;
	MAreal s;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 result;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAm4 result;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	long int dummy;
}

MAv3 MAv3::rotate(MAq &q) {}

MAv4 MAv4::rotate(MAq &q) {}

MAq MAq::slerp(MAq &end, MAreal t) {
	MAq to1;
	MAq result;
	MAreal omega;
	MAreal cosom;
	MAreal sinom;
	MAreal scale0;
	MAreal scale1;
	MAreal dummy;
	MAreal &out1;
	MAreal &out2;
	MAreal &out3;
	MAreal &out4;
	MAreal in1;
	long128 vec1;
	MAreal in1;
	MAreal dummy;
	long128 dummyVec;
	long128 result;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAq *this;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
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

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

CLookAt* CLookAt::CLookAt() {
	CAutoPtr<CTarget,int> *this;
}

void CLookAt::~CLookAt(int __in_chrg) {}

void CLookAt::Reset(bool bFull) {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
}

bool CLookAt::IsValid(bool bReset) {
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
	CAutoPtr<CTarget,int> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_LookAt.cppRGaaaa() {}
