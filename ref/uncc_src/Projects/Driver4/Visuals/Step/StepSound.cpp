// STATUS: NOT STARTED

#include "StepSound.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void visuals_step::StepSound() {
	GameCamera *pGameCam;
	CAutoPtr<IMovingObject,int> piInterest;
	MAm4 matrix;
	MAv4 velocity;
	static MAv4 last;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}
