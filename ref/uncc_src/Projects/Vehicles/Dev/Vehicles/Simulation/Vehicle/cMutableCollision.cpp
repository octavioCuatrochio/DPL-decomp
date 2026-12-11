// STATUS: NOT STARTED

#include "cMutableCollision.h"

typedef struct {
	PHint count;
	hack_PHprimitive *primitives;
	PHreal boundingRadius;
	PHreal pad;
} hack_PHcollisionModel;

typedef struct {
	union {
		struct {
			float boxSize[4];
		} primitivebox;
		hack_PHcylinder cylinder;
		hack_PHsphere sphere;
	} as;
	PHm4 transform;
	PHuint flag;
	PHreal elasticity;
	PHreal friction;
	PHreal eT;
} hack_PHprimitive;

typedef struct {
	PHreal radius;
	PHreal height;
	PHreal pad1;
	PHreal pad2;
} hack_PHcylinder;

typedef struct {
	PHreal radius;
	PHreal pad1;
	PHreal pad2;
	PHreal pad3;
} hack_PHsphere;

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void cMutableCollisionShape::Update(PHobject *pPhys) {
	hack_PHprimitive *pPrim;
	MAv4 newsize;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	int i;
	MAv4 pbox[8];
	uint128_t t1;
	uint128_t t2;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAv4 *this;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
}

cMutableCollisionShape* cMutableCollisionShape::cMutableCollisionShape() {}

void cMutableCollisionShape::~cMutableCollisionShape(int __in_chrg) {}

void cMutableCollisionShape::InitialiseBaseShape(PHcollisionModel *pCol) {
	hack_PHprimitive *pPrims;
}

void cMutableCollisionShape::ResetExtraPrims() {}

void cMutableCollisionShape::AddPrimitive(PHprimitive *pPrim, MAm4 &trans, MAv4ref vel, MAv4ref avel) {
	hack_PHprimitive *pNewPrim;
	uint mover;
}

PHcollisionModel* cMutableCollisionShape::GetPhysicsModel() {}

bool cMutableCollisionShape::GetRelativeMotion(uint primitive, MAv4 &pos, MAv4 &vel, MAv4 &avel) {
	hack_PHprimitive *pPrim;
	uint index;
}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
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
