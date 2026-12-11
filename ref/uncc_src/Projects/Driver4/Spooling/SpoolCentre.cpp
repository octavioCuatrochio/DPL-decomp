// STATUS: NOT STARTED

#include "SpoolCentre.h"

struct SHamsterObject_OnHeap<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre> {
	SHamsterObject_OnHeap<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre>,hamster::SHamsterObject_InCage<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre,ECageType_End> > : SHamsterObject_OnHeap<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre> {
};

struct CHamsterObject<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre>,hamster::SHamsterObject_InCage<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre,ECageType_End> > {
};

struct CFactory<SpoolCentre,ESingletonType_SpoolCentre,ECageType_End> : CHamsterObject<SpoolCentre,hamster::EFactoryType,ESingletonType_SpoolCentre,SpoolCentre,ECageType_End> {
};

bool g_bLoadIvr = true;
int gnrx;
int gnrz;
CFactory<SpoolCentre,ESingletonType_SpoolCentre,ECageType_End> singleton_SpoolCentre;
MAv2 bazaarentrance;
MAv2 bazaarcorners[4];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool insideConvexPoly(MAv2ref pt, MAv2 *corners, int nPts) {
	int i;
	MAv2ref a;
	MAv2ref b;
	MAv2ref c;
	MAv2 result;
	MAv2 result;
	MAv2ref a;
	MAv2ref b;
	MAv2ref c;
	MAv2 result;
	MAv2 result;
	MAv2ref a;
	MAv2ref b;
	MAv2ref c;
	MAv2 result;
	MAv2 result;
}

void SpoolCentre::UpdatePositionAndTimeUntilActive() {
	MAv2 centre;
	MAv2 distance;
	MAv2 result;
	MAv2 fpos;
	int cx;
	int cz;
	MAv2ref in;
	MAv2 temp;
	MAv2 result;
	int rx;
	int rz;
	int index;
}

static float distToSquare(MAv2ref corner, MAv2ref point) {
	static MAv2 zero;
	MAv2 vAbs;
	MAv2 delta;
	MAv2 result;
	MAv2 *this;
	MAv2 result;
	MAv2 &rhs;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
}

void SpoolCentre::VisitNearbySpoolableEntitiesCalling(TSpoolableEntityVisitor visit, bool computeDistance) {
	float interiorOuterRadius;
	int numInteriors;
	float regionResidentRadius;
	float expectedVel;
	MAv2 fpos;
	int cx;
	int cz;
	SpoolCentre *this;
	int interiorIndex;
	float *interiorMap;
	MAv2 interiorCentre;
	MAv2 delta;
	float timeUntilNeeded;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv2 result;
	SpoolCentre *this;
	MAv2ref in;
	MAv2 temp;
	MAv2 result;
	int rx;
	int rz;
	float paramR;
	float paramSR;
	MAv2 tileCorner;
	float distanceToThisTile;
	MAv2 result;
	int index;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
	MAv2 result;
}

SpoolCentre* SpoolCentre::SpoolCentre() {}

void SpoolCentre::~SpoolCentre(int __in_chrg) {}

void SpoolCentre::Initialise(MAv2ref initialPos, float validFrom, float validTo, float velocityHint, bool primarySpoolCentre) {}

void SpoolCentre::Release() {}

void SpoolCentre::SetSpoolCentre(MAv2ref requestedCentre) {}

void SpoolCentre::SetSpoolRadius(float requestedRadius) {}

void SpoolCentre::SetValidFrom() {}

void SpoolCentre::SetValidUntil() {}

void SpoolCentre::SetVelocityHint() {}

MAv2 SpoolCentre::GetSpoolCentre() {}

float SpoolCentre::GetPrivateSpoolRadius() {}

float SpoolCentre::GetSpoolRadius() {
	SpoolCentre *this;
}

float SpoolCentre::GetMaxVelocity() {}

bool ccw(MAv2ref a, MAv2ref b, MAv2ref c) {
	MAv2 *this;
	MAv2 &rhs;
	MAv2 result;
	MAv2 *this;
	MAv2 &rhs;
	MAv2 result;
}

creator_function_return_type hamster::CHamsterObjectCreator<SpoolCentre, SpoolCentre>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolCentre.cppTsaaaa() {}
