// STATUS: NOT STARTED

#include "CSinkingVehicleHandling.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

float CSinkingVehicleHandling::Step(MAv3 &impulse, MAv3 &twist, bool doPoolWaterTest, int &wheelsInWaterCount) {
	cVehicleProperties *params;
	MAv4 wheelPos[4];
	int wheelCount;
	MAv4 linearVel;
	MAv4 angularVel;
	float massScale;
	float ooMassScale;
	float maxDepth;
	uint128_t t1;
	uint128_t t2;
	uint32 i;
	eWheelIndex i;
	cVehicleProperties *this;
	cVehicleProperties *this;
	int i;
	MAm4 where;
	MAv4 wheelWorldPos;
	MAv3 waterPos;
	MAv4 *this;
	MAv3 *this;
	float depth;
	float springK;
	float vertVel;
	float springD;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	MAv4 result;
	MAreal s;
	MAreal dummy;
	cVehicleProperties *this;
	cVehicleProperties *this;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAreal s;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
}

bool IsInWater(MAv3 &waterPos, bool doPoolWaterTest, PHobject *ignore) {
	float seaHeight;
	float depth;
	MAv3 *this;
	MAv2 wp;
	float fWaterHeight;
	MAv3 *this;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv3 *this;
	MAv3 point;
	PHLineCollisionParameters stuff;
	PHLineCollisionResult result;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	float posy;
	MAv3 *this;
	MAv3 *this;
}

CSinkingVehicleHandling* CSinkingVehicleHandling::CSinkingVehicleHandling() {}

void CSinkingVehicleHandling::~CSinkingVehicleHandling(int __in_chrg) {}

void CSinkingVehicleHandling::Initialise(PHobject *body, CAutoPtr<const IVehicleSpecification,int> piSpecification) {
	int i;
}

float CSinkingVehicleHandling::MaxDepth() {}

float CSinkingVehicleHandling::Depth(eWheelIndex wi) {
	uint index;
	eWheelIndex i;
	uint i;
	eWheelIndex i;
}
