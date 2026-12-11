// STATUS: NOT STARTED

#include "AIVehicle.h"

struct sSimpleInstruction<eMsgRollingStartEngine> : sVehicleMessage {
};

bool USE_CIV_VV_FOR_JOURNEY;

__vtbl_ptr_type AIVehicleClass::IPostCollisionCallBack virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehicleClass::~AIVehicleClass,
		/* .__delta2 = */ 4544
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehicleClass::PostCollisionCallBack,
		/* .__delta2 = */ 5024
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIVehicleClass virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehicleClass::~AIVehicleClass,
		/* .__delta2 = */ 4544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehicleClass::residentAreaDependantPosition,
		/* .__delta2 = */ 4912
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehicleClass::residentAreaDependantRadius,
		/* .__delta2 = */ 7168
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIVehiclePostCollisionCallbackHandleClass virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehiclePostCollisionCallbackHandleClass::~AIVehiclePostCollisionCallbackHandleClass,
		/* .__delta2 = */ -18088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehiclePostCollisionCallbackHandleClass::HandleObject,
		/* .__delta2 = */ 7104
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleCallbackHandlePtr,
		/* .__delta2 = */ 7120
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleAutoPtr,
		/* .__delta2 = */ 7128
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIVirtualVehicleClass virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::~AIVirtualVehicleClass,
		/* .__delta2 = */ -18520
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetPosition,
		/* .__delta2 = */ -18288
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetMatrix,
		/* .__delta2 = */ -18168
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetHeading,
		/* .__delta2 = */ -18280
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetHeadingVector,
		/* .__delta2 = */ -18176
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetSpeed,
		/* .__delta2 = */ -18224
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetVelocity,
		/* .__delta2 = */ -18232
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::GetBoundingRadius,
		/* .__delta2 = */ -18104
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::movingObjectWidth,
		/* .__delta2 = */ -18128
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::movingObjectLength,
		/* .__delta2 = */ -18120
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIVirtualVehicleClass::movingObjectHeight,
		/* .__delta2 = */ -18112
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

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

bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CAutoPtr<IVehicle,int> AIVehicleInitialiseCreateVehicle(CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, bool snapToTerrain, int tint) {
	float heading;
	CAutoPtr<IVehicle,int> driver3VehicleAutoPtr;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	ICreateVehicle *result;
	cMaskedSnapshot snap;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	MAm3 result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAq result;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	sSimpleInstruction<eMsgRollingStartEngine> msg;
}

MAv4 AIVehicleFrontWheelPosition(CAutoPtr<const IVehicle,int> vehicleAutoPtr) {
	MAv4 vehiclePosition;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

void AIVehicleClass::AIVehicleInitialise(CAutoPtr<IVehicle,int> driver3VehicleAutoPtr, CAutoPtr<const IVehicleSpecification,int> vehicleSpecificationAutoPtr, AIVector3FloatClass position, AIVector3FloatClass tangentDirectionUnit, AIVector3FloatClass normalDirectionUnit, AIVector3FloatClass binormalDirectionUnit, AIVector3FloatClass velocity, int tint, bool borrowed, bool driverIsDead, bool responsibleForDriver3Vehicle) {
	MAv3 v3Size;
	PHcollisionModel *pModel;
	AIVehiclePostCollisionCallbackHandleClass *this;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	uint128_t t1;
	uint128_t t2;
	MAv3 *this;
	uint128_t t1;
	uint128_t t2;
	PHprimitive *pPrim;
	MAm4 ICR;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

void AIVehicleClass::~AIVehicleClass(int __in_chrg) {
	PHobject *handlingInternalPHobjectPtr;
	ICreateVehicle *result;
	CAutoPtr<const IVehicle,int> piToDelete1;
	IVehicle *p;
	IVehicle *from;
	ResidentAreaDependantInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

MAv2 AIVehicleClass::residentAreaDependantPosition() {
	MAv4 position;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

void AIVehicleClass::PostCollisionCallBack(PHbaseObj *object, PHbaseObj *collidedObject, PHcollisionFrameInfo *collisionFrameInfo, MAv3 *impulse) {
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	CAutoPtr<IPostCollisionCallBack,int> postCollisionCallBackAutoPtr;
}

MAv4 AIVehicleClass::frontWheelPosition() {
	MAv4 vehiclePosition;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
}

float AIVehicleClass::speed() {
	AIVehicleClass *this;
	MAreal result;
}

MAv4 AIVehicleClass::vehicleGetWheelContactPosition(eWheelIndex wheelIndex) {
	eWheelIndex i;
	MAreal y;
	MAreal y;
	uint128_t t2;
	uint128_t t1;
}

bool AIVehicleClass::isBike() {}

void AIVehicleClass::Virtualise(Class *journey, MAreal desiredWithinLaneOffset) {
	MAm4 realVehicleTransformationMatrix;
	PHobject *handlingInternalPHobjectPtr;
	MAv4 closestPosition;
	MAreal distSquared;
	MAreal journeyParameter;
	MAreal newJourneyParameter;
	MAv4 tangent;
	MAv4 normal;
	MAv4 binormal;
	MAm4 newTransformationMatrix;
	uint128_t t1;
	uint128_t t2;
	MAreal inLastCalculatedJourneyParameter;
	Class *this;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	Class *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	MAreal oldHeading;
	MAreal diffHeading;
	MAv4 normalProjection;
	MAreal threshold;
	MAreal result;
	MAreal dummy;
	MAv4 result;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal x;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	ICreateVehicle *result;
	CAutoPtr<const IVehicle,int> piToDelete1;
	IVehicle *p;
	IVehicle *from;
}

void AIVehicleClass::Devirtualise(CAutoPtr<IVehicle,int> driver3VehicleAutoPtr) {
	AIVehiclePostCollisionCallbackHandleClass *this;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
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

MAv4 IGetPosition::GetPosition() {}

MAreal IMovingObject::GetTopSpeed() {}

void AIVirtualVehicleClass::~AIVirtualVehicleClass(int __in_chrg) {
	AIVirtualVehicleClass *pToCopy;
	AIVirtualVehicleClass *from;
	AIVirtualVehicleClass *p;
	AIVirtualVehicleClass *from;
	IMovingObject *this;
	int __in_chrg;
	int __in_chrg;
	IGetMatrix *this;
	IGetPosition *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void AIVirtualVehicleClass::AIVirtualVehicleInitialise(CAutoPtr<const IVehicleSpecification,int> inVehicleSpecification, int32 inTint, MAv3ref inSize, MAv4ref inPosition, MAv4ref inTangent, MAv4ref inNormal, MAv4ref inBinormal, MAv4ref inVelocity) {}

MAv4 AIVirtualVehicleClass::GetPosition() {}

MAreal AIVirtualVehicleClass::GetHeading() {}

MAv4 AIVirtualVehicleClass::GetVelocity() {}

MAreal AIVirtualVehicleClass::GetSpeed() {
	MAreal result;
}

MAv4 AIVirtualVehicleClass::GetHeadingVector() {}

MAm4 AIVirtualVehicleClass::GetMatrix() {}

float AIVirtualVehicleClass::movingObjectWidth() {}

float AIVirtualVehicleClass::movingObjectLength() {}

float AIVirtualVehicleClass::movingObjectHeight() {}

MAreal AIVirtualVehicleClass::GetBoundingRadius() {}

void AIVehiclePostCollisionCallbackHandleClass::~AIVehiclePostCollisionCallbackHandleClass(int __in_chrg) {
	IPostCollisionCallbackHandle *this;
	IInterface *this;
}

AIVehicleClass* AIVehicleClass::AIVehicleClass(int hamsterRandomSeed, int tint) {
	ResidentAreaDependantInterface *this;
	IInterface *this;
	HamsterRandomClass *this;
	int seed;
	int i;
}

bool AIVehicleClass::AIVehicleRandomAsBool() {}

unsigned int AIVehicleClass::AIVehicleRandomAsUnsignedInt() {}

unsigned int AIVehicleClass::AIVehicleRandomAsInt() {}

float AIVehicleClass::AIVehicleRandomAsFloat() {}

int AIVehicleClass::tint() {}

void AIVehicleClass::SetReactToChaseAIInFront(bool inReactToChaseAIInFront) {}

bool AIVehicleClass::GetReactToChaseAIInFront() {}

void AIVehicleClass::SetReactToChaseAIBehind(bool inReactToChaseAIBehind) {}

bool AIVehicleClass::GetReactToChaseAIBehind() {}

void AIVehicleClass::SetNearestLODSpikeDistanceSquared(MAreal inNearestLODSpikeDistanceSquared) {}

MAreal AIVehicleClass::GetNearestLODSpikeDistanceSquared() {}

AIVehiclePostCollisionCallbackHandleClass* AIVehiclePostCollisionCallbackHandleClass::AIVehiclePostCollisionCallbackHandleClass() {
	IPostCollisionCallbackHandle *this;
	IInterface *this;
}

AIVehiclePostCollisionCallbackHandleClass* AIVehiclePostCollisionCallbackHandleClass::AIVehiclePostCollisionCallbackHandleClass(AIVehicleAutoPtrClass AIVehicleAutoPtr, CAutoPtr<IVehicle,int> vehicleAutoPtr, IPostCollisionCallbackHandle *driver3VehiclePostCollisionCallbackHandlePtr) {
	IPostCollisionCallbackHandle *this;
	IInterface *this;
}

void AIVehiclePostCollisionCallbackHandleClass::SetAIVehicleAutoPtr(AIVehicleAutoPtrClass AIVehicleAutoPtr) {}

void AIVehiclePostCollisionCallbackHandleClass::SetVehicleAutoPtr(CAutoPtr<IVehicle,int> vehicleAutoPtr) {}

void AIVehiclePostCollisionCallbackHandleClass::SetDriver3VehiclePostCollisionCallbackHandlePtr(IPostCollisionCallbackHandle *driver3VehiclePostCollisionCallbackHandlePtr) {}

IPostCollisionCallbackHandle* AIVehiclePostCollisionCallbackHandleClass::Driver3VehiclePostCollisionCallbackHandlePtr() {}

CAutoPtr<IPostCollisionCallBack,int> AIVehiclePostCollisionCallbackHandleClass::HandleObject() {
	AIVehicleClass *pToCopy;
	AIVehicleClass *from;
	AIVehicleClass *p;
}

sVehicleCallbackHandle* AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleCallbackHandlePtr() {}

CAutoPtr<IVehicle,int> AIVehiclePostCollisionCallbackHandleClass::postCollisionCallbackHandleVehicleAutoPtr() {}

void AIVehicleClass::release() {}

float AIVehicleClass::residentAreaDependantRadius() {}

void AIVehicleClass::AIVehicleSetIsBorrowed(bool inIsBorrowed) {}

bool AIVehicleClass::AIVehicleGetIsBorrowed() {}

bool AIVehicleClass::AIVehicleGetHasEverBeenBorrowed() {}

bool AIVehicleClass::AIVehiclePostCollisionCallBacked() {}

float AIVehicleClass::AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared() {}

void AIVehicleClass::AIVehicleSetDriverIsDead() {}

void AIVehicleClass::AIVehicleClearDriverIsDead() {}

bool AIVehicleClass::AIVehicleDriverIsDead() {}

CAutoPtr<ICharacter,int> AIVehicleClass::climbingCharacter() {}

void AIVehicleClass::setClimbingCharacter(CAutoPtr<ICharacter,int> characterAutoPtr) {}

bool AIVehicleClass::weaponDischargedTowards() {}

void AIVehicleClass::setWeaponDischargedTowards() {}

bool AIVehicleClass::failedHijack() {}

void AIVehicleClass::setFailedHijack() {}

void AIVehicleClass::setAwayFromJourney() {}

void AIVehicleClass::clearAwayFromJourney() {}

bool AIVehicleClass::awayFromJourney() {}

void AIVehicleClass::vehicleSetCollisionGroup(uint32 index) {}

void AIVehicleClass::vehicleActivateLamp(ePartSubType type, bool b, bool override) {
	bool inNightlightsOn;
	bool inBrakeLightsOn;
	bool inLeftIndicatorOn;
	bool inRightIndicatorOn;
}

void AIVehicleClass::vehicleDisableBrakeSound(bool b) {}

void AIVehicleClass::vehicleSpecificationGetMarkerPosition(MAv4 &position, ePartType partType, ePartSubType partSubType) {}

CAutoPtr<const IGetMatrix,int> AIVehicleClass::vehicleGetMatrixAutoPtr() {}

bool AIVehicleClass::isPhysicsObject(PHobject *physicsObjectPtr) {}

bool AIVehicleClass::isVehicle(CAutoPtr<const IVehicle,int> vehicleAutoPtr) {}

MAv4 AIVehicleClass::position() {}

MAv4 AIVehicleClass::velocity() {}

float AIVehicleClass::heading() {}

float AIVehicleClass::width() {}

float AIVehicleClass::length() {}

float AIVehicleClass::height() {}

float AIVehicleClass::radius() {}

CAutoPtr<const IVehicleSpecification,int> AIVehicleClass::vehicleSpecificationAutoPtr() {}

eVehicleControl AIVehicleClass::vehiclePhysicsPriority() {}

void AIVehicleClass::vehicleSetPhysicsPriority(eVehicleControl vehicleControl) {}

eVehicleControl AIVehicleClass::vehicleRenderingPriority() {}

void AIVehicleClass::vehicleSetRenderingPriority(eVehicleControl vehicleControl) {}

float AIVehicleClass::vehicleHandlingGetUpdateFraction() {}

float AIVehicleClass::vehicleHandlingGetUpdateRate() {}

bool AIVehicleClass::vehicleIsWheelPresent(eWheelIndex wheelIndex) {
	eWheelIndex i;
	eWheelIndex i;
}

MAm4 AIVehicleClass::matrix() {}

PHobject* AIVehicleClass::vehiclePhysicsObjectPtr() {}

bool AIVehicleClass::vehicleIsMovingObject(CAutoPtr<const IMovingObject,int> movingObjectPtr) {
	AIVirtualVehicleClass *pToCopy;
	AIVirtualVehicleClass *from;
	AIVirtualVehicleClass *p;
	IMovingObject *from;
}

void AIVehicleClass::vehicleHandlingDonateWheelSuspensionCompressions(float *alm, MAv4 *norm, int *surf) {}

void AIVehicleClass::vehicleSendManipulationPacket(SVehicleManipulationPacket &vehicleManipulationPacket) {}

CAutoPtr<IVehicle,int> AIVehicleClass::vehicleAutoPtr() {}

CAutoPtr<const IVehicle,int> AIVehicleClass::vehicleAutoPtr() {}

AIVirtualVehicleClass* AIVehicleClass::GetVirtualVehiclePtr() {}

AIVirtualVehicleClass* AIVehicleClass::GetVirtualVehiclePtr() {}

bool AIVehicleClass::vehicleHandlingGetHandbrakeState() {}

eBikeState AIVehicleClass::vehicleHandlingBikeGetState() {}

bool AIVehicleClass::GetDriver() {}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

AIVirtualVehicleClass* AIVirtualVehicleClass::AIVirtualVehicleClass() {
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}
