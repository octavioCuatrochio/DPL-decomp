// STATUS: NOT STARTED

#include "LifeActor_Path.h"

struct SHamsterObject_InCage<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor,ECageType_LifeSystemActors_Medium> {
	SHamsterObject_InCage<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor,ECageType_LifeSystemActors_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor>,hamster::SHamsterObject_InCage<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor,ECageType_LifeSystemActors_Medium> > : SHamsterObject_InCage<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor,ECageType_LifeSystemActors_Medium> {
};

struct CHamsterObject<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor,ECageType_LifeSystemActors_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor>,hamster::SHamsterObject_InCage<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor,ECageType_LifeSystemActors_Medium> > {
};

struct CFactory<Life::Actor::Path::Class,EFactoryType_LifeActor_Path,ECageType_LifeSystemActors_Medium> : CHamsterObject<Life::Actor::Path::Class,hamster::EFactoryType,EFactoryType_LifeActor_Path,ILifeActor,ECageType_LifeSystemActors_Medium> {
};

__vtbl_ptr_type Life::Actor::Path::Class virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::~Class,
		/* .__delta2 = */ 7536
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::Initialise,
		/* .__delta2 = */ 24016
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::GetUID,
		/* .__delta2 = */ 7592
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ILifeActor::CreateInstance,
		/* .__delta2 = */ 7160
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::Create,
		/* .__delta2 = */ 24888
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::Delete,
		/* .__delta2 = */ 24944
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::hamsterFactoryType,
		/* .__delta2 = */ 7584
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::QueryInterface,
		/* .__delta2 = */ 25000
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Actor::Path::Class::QueryInterface,
		/* .__delta2 = */ 25008
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<Life::Actor::Path::Class,EFactoryType_LifeActor_Path,ECageType_LifeSystemActors_Medium> Life::Actor::Path::factory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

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

CAutoPtr<ILifeActor,int> Life::Actor::Path::Class::Initialise(CAutoPtr<CLifePropertyStream,int> lifePropertyStreamPtr, uint64 UID, SLifeDataObjects *lifeDataObjectsPtr) {
	SPathData pathData;
	uint128_t t1;
	uint128_t t2;
	unsigned char AISplineLineIndex;
	MAv4 startPointPosition;
	MAv4 endPointPosition;
	MAv4 direction;
	float lengthSquared;
	float length;
	float reciprocalLength;
	MAv4 tangentDirectionUnit;
	MAv4 normalDirectionUnit;
	MAv4 binormalDirectionUnit;
	MAm4 orientationMatrix;
	MAq orientation;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	MAv4 *this;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	MAq *this;
	Class *pToCopy;
	Class *from;
	Class *p;
	ILifeActor *from;
	size_t size;
}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

creator_function_return_type hamster::CCagedObjectCreator<Life::Actor::Path::Class, ILifeActor, 31>::Create() {
	uint128_t t1;
	uint128_t t2;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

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

CAutoPtr<ISpoolableMissionObject,int> ILifeActor::CreateInstance() {}

LineClass* AI::Spline::LineClass::LineClass(MAq &orientation, float length) {
	MAq *this;
	MAreal result;
	MAq *this;
	MAreal result;
	MAq *this;
	MAreal result;
	MAq *this;
	MAreal result;
}

void Life::Actor::Path::Class::~Class(int __in_chrg) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

EFactoryType Life::Actor::Path::Class::hamsterFactoryType() {}

uint64 Life::Actor::Path::Class::GetUID() {}

MAv4& Life::Actor::Path::Class::startPosition() {}

unsigned char Life::Actor::Path::Class::AISplineLineArraySize() {}

LineClass* Life::Actor::Path::Class::AISplineLineArray() {}

LineClass& Life::Actor::Path::Class::AISplineLine(unsigned char index) {}

float Life::Actor::Path::Class::length() {}

float Life::Actor::Path::Class::reciprocalLength() {}

Class* Life::Actor::Path::Class::Class() {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
	uint128_t t1;
	uint128_t t2;
}

Class* Life::Actor::Path::Class::Class(uint64 UID, MAv4 &startPosition, unsigned char AISplineLineArraySize, LineClass *AISplineLineArray, float length, float reciprocalLength) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
	unsigned char AISplineLineIndex;
}

CAutoPtr<ILifeInstance,int> Life::Actor::Path::Class::CreateInstance() {}

bool Life::Actor::Path::Class::Create() {}

void Life::Actor::Path::Class::Delete() {}

CAutoPtr<IQueryActorInterface,int> Life::Actor::Path::Class::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> Life::Actor::Path::Class::QueryInterface() {}

MAv4 Life::Actor::Path::Class::position(float parameter) {}

MAv4 Life::Actor::Path::Class::position(AIExtremityEnum extremity) {
	Class *this;
}

MAv4 Life::Actor::Path::Class::tangentDirectionUnit(float parameter) {
	Class *this;
}

MAv4 Life::Actor::Path::Class::tangentDirectionUnit(AIExtremityEnum extremity) {}

MAv4 Life::Actor::Path::Class::normalDirectionUnit(float parameter) {
	Class *this;
}

MAv4 Life::Actor::Path::Class::normalDirectionUnit(AIExtremityEnum extremity) {}

MAv4 Life::Actor::Path::Class::binormalDirectionUnit(float parameter) {
	Class *this;
}

MAv4 Life::Actor::Path::Class::binormalDirectionUnit(AIExtremityEnum extremity) {}

void Life::Actor::Path::Class::coordinateFrame(float parameter, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	Class *this;
}

void Life::Actor::Path::Class::coordinateFrame(AIExtremityEnum extremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {}

float Life::Actor::Path::Class::closestParameter(MAv4 &position, float &returnClosestDistanceSquared, MAv4 &returnClosestPosition, unsigned char &returnClosestAISplineLineIndex, float &returnClosestAISplineLineParameter, MAv4 &returnClosestAISplineLineStartPosition) {}

float Life::Actor::Path::Class::farthestParameter(MAv4 &position, float &returnFarthestDistanceSquared, MAv4 &returnFarthestPosition, unsigned char &returnFarthestAISplineLineIndex, float &returnFarthestAISplineLineParameter, MAv4 &returnFarthestAISplineLineStartPosition) {}

unsigned int Life::Actor::Path::Class::intersectHorizontalCircle(MAv2 &position, float radiusSquared, float *intersectionParameterArray, MAv4 *intersectionPositionArray, unsigned int intersectionArraySize) {
	Class *this;
	Class *this;
}

unsigned char Life::Actor::Path::Class::AISplineLineIndex(float parameter, float &returnAISplineLineParameter, MAv4 &returnAISplineLineStartPosition) {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Path_LifeActor_Path.cppSIaaaa() {}
