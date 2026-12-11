// STATUS: NOT STARTED

#include "ThrillCam.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

ICamera* camera::CreateThrillCam(CAutoPtr<const IVehicle,int> piVehicle, float fZoom, float fBlur, float fSpeedMultiplier, float fVerticalOffset) {
	CAutoPtr<const IVehicleSpecification,int> piVehicleSpecification;
	float fDistance;
	MAv4 pos;
	MAreal z;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
	creator_function_return_type p;
}

ICamera* camera::CreateCharacterThrillCam(CAutoPtr<const ICharacter,int> piCharacter, float fZoom, float fBlur, float fSpeedMultiplier, float fVerticalOffset) {
	MAv4 pos;
	uint128_t t1;
	uint128_t t2;
	creator_function_return_type p;
}
