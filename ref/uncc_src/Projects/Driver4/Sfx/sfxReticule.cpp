// STATUS: NOT STARTED

#include "sfxReticule.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CSfxReticule::Initialise() {}

void CSfxReticule::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	SStripVertexPNTC *pVertexList;
	MAm4 matCameraToworld;
	MAm4 matCameraToworldI;
	MAv4 vecZ;
	unsigned int uiNumVertsSet;
	CAutoPtr<IRuntimeModelModule,int> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	int iReticule;
	EReticuleState &__x;
	MAv4 vecCentre;
	float fScale;
	float fRadius;
	float fAngle;
	float fAlpha;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal s;
	MAreal dummy;
	int i;
	MAv4 a_vecVerts[4];
	MAv4 a_vecVertsLocal[4];
	MAm4 matRotX;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAv4 *this;
	MAm4 matIdent;
	CAutoPtr<IRuntimeModelModule,int> *this;
	CAutoPtr<IRuntimeModelModule,int> *this;
}

void CSfxReticule::Step() {
	float fT;
	int i;
}

void CSfxReticule::NewTarget(CAutoPtr<CTarget,int> p_target) {}

void MAm4::setZRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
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

CSfxReticule* CSfxReticule::CSfxReticule() {
	CAutoPtr<IRuntimeModelModule,int> *this;
}

void CSfxReticule::~CSfxReticule(int __in_chrg) {}

void CSfxReticule::Shutdown() {}

void CSfxReticule::Invalidate() {}

void CSfxReticule::SetOptionalTargets(CAutoPtr<CTarget,int> p_targetLeft, CAutoPtr<CTarget,int> p_targetRight) {}

void CSfxReticule::SetAccuracy(float fAccuracy) {}

void CSfxReticule::SetSaturation(float fSaturation) {}
