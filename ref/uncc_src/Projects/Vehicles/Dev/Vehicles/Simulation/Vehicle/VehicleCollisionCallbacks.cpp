// STATUS: NOT STARTED

#include "VehicleCollisionCallbacks.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

PHstatus PreCollisionCallback_Vehicle(PHbaseObj *object, PHbaseObj *collidingObject, PHcollisionFrameInfo *collisionFrameInfo) {
	PHobject *pVehicleObj[2];
	PHuint pccbdat;
	CAutoPtr<IVehicle,int> piVehicle;
	PHuint pccbdat;
	CAutoPtr<IVehicle,int> piCollidingVehicle;
	uint i;
	PHbaseObj *pObj1;
	PHbaseObj *pObj2;
	PHuint pccbdat;
	CAutoPtr<IVehicle,int> piVehicle;
	cMutableCollisionShape *pMCol;
	MAv4 rpos;
	MAv4 rvel;
	MAv4 ravel;
	MAv3 AV;
	MAm3 *this;
	MAm3 *this;
	MAreal floor;
	MAv3 colpoint;
	MAm4 m4VehicleMatrixI;
	MAv3 &v0;
	MAv3 *this;
	MAv3 nax;
	MAreal y;
	MAv3 *this;
	IPostCollisionCallbackHandle *objectPostCollisionCallbackHandlePtr;
	bool docheck;
	uint j;
	eWheelIndex closest;
	MAreal closeLSQ;
	uint j;
	eWheelIndex i;
	eWheelIndex i;
	MAreal result;
	MAv3 colpoint_world_relative;
	MAv3 pvel;
	MAreal dummy;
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
