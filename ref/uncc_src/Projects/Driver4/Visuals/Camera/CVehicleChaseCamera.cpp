// STATUS: NOT STARTED

#include "CVehicleChaseCamera.h"

__vtbl_ptr_type CVehicleChaseCamera virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleChaseCamera::~CVehicleChaseCamera,
		/* .__delta2 = */ -3840
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVehicleChaseCamera::Notify,
		/* .__delta2 = */ -3664
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CVehicleChaseCamera* CVehicleChaseCamera::CVehicleChaseCamera(CAutoPtr<IVehicle,int> piInterest) {
	IVehicleObserver *this;
	IInterface *this;
	CChaseCamera *this;
	MAm4 *this;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	CVehicleChaseCamera *pToCopy;
	CVehicleChaseCamera *from;
	CVehicleChaseCamera *p;
	IVehicleObserver *from;
}

void CVehicleChaseCamera::Step() {
	MAv4 new_pos;
	MAreal new_speed;
	MAreal new_accel;
	float t;
	SChaseCameraSettings blendedSettings;
	float result;
	int128_t vec1;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal speed;
	MAreal result;
	MAreal x;
}

void CVehicleChaseCamera::UpdatePreviousVelocity() {
	MAv4 vel;
	MAreal result;
}

SChaseCameraSettings Temporary_CChaseCameraSettings::GetSettings(CAutoPtr<IVehicle,int> piVehicle) {
	CAutoPtr<const IVehicleSpecification,int> piSpecification;
	MAv4 v4Position;
	MAv4 v4Focus;
	MAreal fIgnore;
	sReturnJoinedVehicleWithoutCrashingCamera msg;
	float fDistance;
	SChaseCameraSettings toReturn;
	MAreal z;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	CAutoPtr<const IVehicleSpecification,int> piOtherSpecification;
	MAv4 otherpos;
	MAreal z;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	MAreal result;
}

float CVehicleChaseCamera::GetInterestDistance() {
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

CAutoPtr<const IVehicle,int> CVehicleChaseCamera::GetInterest() {}

CAutoPtr<IVehicle,int> CVehicleChaseCamera::GetNonConstInterest() {}

SChaseCameraSettings CVehicleChaseCamera::GetSettings() {}

void CVehicleChaseCamera::~CVehicleChaseCamera(int __in_chrg) {
	CVehicleChaseCamera *pToCopy;
	CVehicleChaseCamera *from;
	CVehicleChaseCamera *p;
	IVehicleObserver *from;
	IVehicleObserver *this;
	IInterface *this;
}

MAreal CVehicleChaseCamera::GetPOIAdjust() {}

MAreal CVehicleChaseCamera::GetFOVAdjust() {}

void CVehicleChaseCamera::SetHeading(MAv4ref heading) {
	MAreal x;
}

MAm4& CVehicleChaseCamera::GetMatrix() {}

void CVehicleChaseCamera::Notify() {}
