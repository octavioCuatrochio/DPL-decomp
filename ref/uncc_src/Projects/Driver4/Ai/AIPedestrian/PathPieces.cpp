// STATUS: NOT STARTED

#include "PathPieces.h"

__vtbl_ptr_type StraightSection virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StraightSection::closestParameter,
		/* .__delta2 = */ -28680
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StraightSection::tangentDirectionUnit,
		/* .__delta2 = */ -28224
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StraightSection::normalDirectionUnit,
		/* .__delta2 = */ -28216
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StraightSection::position,
		/* .__delta2 = */ -28152
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StraightSection::position,
		/* .__delta2 = */ -28096
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StraightSection::length,
		/* .__delta2 = */ -28240
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &StraightSection::reciprocalLength,
		/* .__delta2 = */ -28232
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ChamferArc virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ChamferArc::closestParameter,
		/* .__delta2 = */ -29888
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ChamferArc::tangentDirectionUnit,
		/* .__delta2 = */ -28480
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ChamferArc::normalDirectionUnit,
		/* .__delta2 = */ -29272
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ChamferArc::position,
		/* .__delta2 = */ -28384
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ChamferArc::position,
		/* .__delta2 = */ -28360
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ChamferArc::length,
		/* .__delta2 = */ -28496
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ChamferArc::reciprocalLength,
		/* .__delta2 = */ -28488
	},
	/* [8] = */ {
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

bool ChamferArc::initialise(TurnDirectionEnum eInTurnDirection, MAreal rInRadius, MAv4 v4InStartPosition, MAv4 v4InEndPosition, MAv4 v4InTurnFulcrum) {
	MAreal rInAngle;
	MAreal rOutAngle;
	MAreal rArcRads;
	uint64_t result64;
	uint128_t resultI;
}

MAreal ChamferArc::closestParameter(MAv4 INCurrentPosition, MAreal &DistanceSquared, MAv4 &ClosestNextLanePosition) {
	MAv4 CurrentPosition;
	MAv4 v4CentreToPositionUnit;
	MAreal rPositionAngle;
	MAv4 v4CentreToStart;
	MAreal rStartAngle;
	MAv4 v4CentreToEnd;
	MAreal rEndAngle;
	uint64_t result64;
	uint128_t resultI;
	MAreal dummy;
	MAv4 &rhs;
	MAv4 &rhs;
	MAreal result;
}

MAv4 ChamferArc::normalDirectionUnit(MAreal parameter) {
	MAv4 v4CentreToStart;
	MAreal rStartAngle;
	MAv4 v4CentreToEnd;
	MAreal rEndAngle;
	MAreal rAngleCovered;
	MAreal rFinalParameterAngle;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
}

bool StraightSection::initialise(MAv4 v4Start, MAv4 v4End) {
	uint64_t result64;
	uint128_t resultI;
	MAreal result;
	MAreal dummy;
}

MAreal StraightSection::closestParameter(MAv4 CurrentPosition, MAreal &DistanceSquared, MAv4 &ClosestNextLanePosition) {
	MAreal difference;
	MAreal rReturnParameter;
	MAreal result;
	MAreal result;
	MAreal dummy;
}

ChamferArc* ChamferArc::ChamferArc() {
	PavementPiece *this;
	uint128_t t1;
	uint128_t t2;
}

StraightSection* StraightSection::StraightSection() {
	PavementPiece *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

MAreal ChamferArc::length() {}

MAreal ChamferArc::reciprocalLength() {}

MAv4 ChamferArc::tangentDirectionUnit(MAreal parameter) {
	MAv4 normal;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

MAv4 ChamferArc::position(AIExtremityEnum eExtremity) {}

MAv4 ChamferArc::position(MAreal parameter) {
	MAv4 v4Normal;
	MAreal dummy;
	MAreal dummy;
}

MAreal StraightSection::length() {}

MAreal StraightSection::reciprocalLength() {}

MAv4 StraightSection::tangentDirectionUnit(MAreal parameter) {}

MAv4 StraightSection::normalDirectionUnit(MAreal parameter) {
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

MAv4 StraightSection::position(AIExtremityEnum eExtremity) {
	MAreal dummy;
}

MAv4 StraightSection::position(MAreal parameter) {
	MAreal dummy;
}

void GenericPavementWrapper::initialise(GenericPavementWrapper_WrappedType INeRoadSegmentType, CAutoPtr<const PavementPiece,int> INpPavementSegment, CAutoPtr<const AI::Road::PavementLane::Class,int> INpPavementLane, bool INbDirectionWith, MAreal INrStartParameter) {
	CAutoPtr<const PavementPiece,int> *this;
}

void GenericPavementWrapper::release() {
	CAutoPtr<const PavementPiece,int> *this;
	CAutoPtr<const PavementPiece,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<const PavementPiece,int> &r;
	CAutoPtr<const PavementPiece,int> *this;
}

MAreal GenericPavementWrapper::closestParameter(MAv4 CurrentPosition, MAreal &DistanceSquared, MAv4 &ClosestNextLanePosition) {
	CAutoPtr<const PavementPiece,int> *this;
}

MAv4 GenericPavementWrapper::tangentDirectionUnit(AIExtremityEnum eExtremity) {}

MAv4 GenericPavementWrapper::normalDirectionUnit(AIExtremityEnum eExtremity) {}

MAv4 GenericPavementWrapper::tangentDirectionUnit(MAreal parameter) {
	CAutoPtr<const PavementPiece,int> *this;
}

MAv4 GenericPavementWrapper::normalDirectionUnit(MAreal parameter) {
	CAutoPtr<const PavementPiece,int> *this;
}

MAv4 GenericPavementWrapper::position(AIExtremityEnum eExtremity) {
	CAutoPtr<const PavementPiece,int> *this;
}

MAv4 GenericPavementWrapper::position(MAreal parameter) {
	CAutoPtr<const PavementPiece,int> *this;
}

MAreal GenericPavementWrapper::length() {
	CAutoPtr<const PavementPiece,int> *this;
}

MAreal GenericPavementWrapper::reciprocalLength() {
	CAutoPtr<const PavementPiece,int> *this;
}

AIExtremityEnum GenericPavementWrapper::TravelAlignedSegmentExtremity() {}

MAv4 GenericPavementWrapper::TravelAlignedTangent(AIExtremityEnum eExtremity) {
	MAreal rParameter;
}

MAv4 GenericPavementWrapper::TravelAlignedTangent(MAreal rParameter) {
	GenericPavementWrapper *this;
	MAreal parameter;
	CAutoPtr<const PavementPiece,int> *this;
}

MAv4 GenericPavementWrapper::TravelAlignedNormal(AIExtremityEnum eExtremity) {
	MAreal rParameter;
}

MAv4 GenericPavementWrapper::TravelAlignedNormal(MAreal rParameter) {
	GenericPavementWrapper *this;
	MAreal parameter;
	CAutoPtr<const PavementPiece,int> *this;
}

void GenericPavementWrapper::addBlockage(MAreal rStartBlock, MAreal rEndBlock, MAreal rCurrentPedestrianParameter, bool directionWith) {}

void GenericPavementWrapper::clearBlockages() {}

void void hamster::SHamsterDelete::operator()<PavementPiece>(PavementPiece *pPointer) {
	ECageType eCage;
	PavementPiece *ptr;
	ECageType eCage;
}
