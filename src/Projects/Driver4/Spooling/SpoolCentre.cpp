// STATUS: PORTED untested: 0x290120(PS2 loops forever on random inputs; reviewed twice against asm)
// bucket: manual   PS2 file: Projects/Driver4/Spooling/SpoolCentre.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/SpoolCentre.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>
#include <string.h>

// PS2 cvt.w.s: truncate, saturating.
static int sc_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}
static int sc_clamp_cell(int v) {
	if (v < 2) return 2;
	if (v > 12) return 12;
	return v;
}
static float sc_max(float a, float b) {
	return a > b ? a : b;
}

// 0x28fda8 SpoolCentre::UpdatePositionAndTimeUntilActive
void SpoolCentre::UpdatePositionAndTimeUntilActive() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 centre;
	// struct MAv2 distance;
	// struct MAv2 result;
	// struct MAv2 fpos;
	// int cx;
	// int cz;
	// MAv2ref in;
	// struct MAv2 temp;
	// int rx;
	// int rz;
	// int index;
	MAv2 centre = this->m_requestedCentre;
	float dx = this->m_centre.m_Vector.v[0] - centre.m_Vector.v[0];
	float dy = this->m_centre.m_Vector.v[1] - centre.m_Vector.v[1];
	this->m_timeUntilActive = 0.0f;
	if (543.0f < sqrtf(dx * dx + dy * dy)) {
		MAv2 temp = this->m_centre;
		SpoolManager *mgr = this->m_pSpoolManager.m_pPointer;
		float fx = (temp.m_Vector.v[0] - mgr->m_mapCorner.m_Vector.v[0]) * 0.0013020834f;
		float fz = -(temp.m_Vector.v[1] - mgr->m_mapCorner.m_Vector.v[1]) * 0.0013020834f;
		int rx = sc_clamp_cell(sc_f2i(floorf(fx)));
		int rz = sc_clamp_cell(sc_f2i(floorf(fz)));
		for (int x = rx - 2; x < rx + 3; x++) {
			for (int z = rz - 2; z < rz + 3; z++) {
				SpoolableEntity *entity = &this->m_pSpoolManager.m_pPointer->m_regionSEmap[x][z];
				if (entity->GetChunkID() != -1) {
					entity->ResetTTN();
				}
				SpoolManager *m2 = this->m_pSpoolManager.m_pPointer;
				signed char sr = m2->m_superRegionIndex[x][z];
				if (sr != 0) {
					m2->m_superRegionSE[sr].ResetTTN();
				}
			}
		}
	}
	this->m_centre = centre;
	this->m_residentRadius = this->m_requestedRadius;}

// 0x28fff0 distToSquare
float distToSquare(MAv2ref corner, MAv2ref point) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 zero;
	// struct MAv2 vAbs;
	// struct MAv2 delta;
	// struct MAv2 result;
	// struct MAv2 &rhs;
	if (distToSquare__zero__guard == 0) {
		distToSquare__zero__guard = 1;
		distToSquare__zero.m_Vector.v[0] = 0.0f;
		distToSquare__zero.m_Vector.v[1] = 0.0f;
	}
	float d0 = fabsf((corner.m_Vector.v[0] + 0.5f) - point.m_Vector.v[0]) - 0.5f;
	float d1 = fabsf((corner.m_Vector.v[1] + 0.5f) - point.m_Vector.v[1]) - 0.5f;
	d0 = sc_max(d0, distToSquare__zero.m_Vector.v[0]);
	d1 = sc_max(d1, distToSquare__zero.m_Vector.v[1]);
	return sqrtf(d0 * d0 + d1 * d1);}

// 0x290120 SpoolCentre::VisitNearbySpoolableEntitiesCalling
void SpoolCentre::VisitNearbySpoolableEntitiesCalling(TSpoolableEntityVisitor visit, bool computeDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// float interiorOuterRadius;
	// int numInteriors;
	// float regionResidentRadius;
	// float expectedVel;
	// struct MAv2 fpos;
	// int cx;
	// int cz;
	// int interiorIndex;
	// float *interiorMap;
	// struct MAv2 interiorCentre;
	// struct MAv2 delta;
	// float timeUntilNeeded;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	// MAv2ref in;
	// struct MAv2 temp;
	// int rx;
	// int rz;
	// float paramR;
	// float paramSR;
	// struct MAv2 tileCorner;
	// float distanceToThisTile;
	// int index;
	typedef void (*Visitor)(SpoolableEntity *, float);
	Visitor pVisit = (Visitor)visit;
	float interiorRadius = this->m_residentRadius;
	if (computeDistance) {
		this->m_radiusAdjustment = 0.0f;
	}
	int numInteriors = (int)this->m_pSpoolManager.m_pPointer->GetNumInteriors();
	for (int i = 0; i < numInteriors; i++) {
		SpoolManager *mgr = this->m_pSpoolManager.m_pPointer;
		if (computeDistance) {
			float *interiorMap = mgr->GetInteriorMap(i);
			float ddx = interiorMap[0] - this->m_centre.m_Vector.v[0];
			float ddy = interiorMap[1] - this->m_centre.m_Vector.v[1];
			float dist = sqrtf(ddx * ddx + ddy * ddy) - interiorMap[2];
			dist = sc_max(dist, 0.0f);
			float extra = sc_max(0.0f, dist - interiorRadius);
			pVisit(&this->m_pSpoolManager.m_pPointer->m_interiorExtSE[i], this->m_timeUntilActive + extra / this->m_maximumVelocity);
			float inner = sc_max(0.0f, dist - 4.0f);
			float timeUntilNeeded = this->m_timeUntilActive + inner / this->m_maximumVelocity;
			bool hasInterior = 0.0f < interiorMap[3];
			if (g_bLoadIvr == false || !hasInterior) {
				{ uint32_t bits = 0x6fa18f08u; memcpy(&timeUntilNeeded, &bits, 4); }
			}
			pVisit(&this->m_pSpoolManager.m_pPointer->m_interiorIntSE[i], timeUntilNeeded);
		} else {
			pVisit(&mgr->m_interiorExtSE[i], 0.0f);
			pVisit(&this->m_pSpoolManager.m_pPointer->m_interiorIntSE[i], 0.0f);
		}
	}
	MAv2 fpos = this->m_centre;
	SpoolManager *mgr = this->m_pSpoolManager.m_pPointer;
	float regionResidentRadius = this->m_residentRadius;
	float expectedVel = this->m_maximumVelocity;
	float px = (fpos.m_Vector.v[0] - mgr->m_mapCorner.m_Vector.v[0]) * 0.0013020834f;
	float pz = -(fpos.m_Vector.v[1] - mgr->m_mapCorner.m_Vector.v[1]) * 0.0013020834f;
	int cx = sc_clamp_cell(sc_f2i(floorf(px)));
	int cz = sc_clamp_cell(sc_f2i(floorf(pz)));
	for (int x = cx - 2; x < cx + 3; x++) {
		for (int z = cz - 2; z < cz + 3; z++) {
			float tRegion = 0.0f;
			float tSuper = 0.0f;
			if (computeDistance) {
				MAv2 corner;
				corner.m_Vector.v[0] = (float)x;
				corner.m_Vector.v[1] = (float)z;
				MAv2 point;
				point.m_Vector.v[0] = px;
				point.m_Vector.v[1] = pz;
				float d = distToSquare(corner, point);
				d = d * 768.0f - regionResidentRadius;
				d = sc_max(0.0f, d);
				tRegion = this->m_timeUntilActive + d / this->m_maximumVelocity;
				tSuper = this->m_timeUntilActive + d / expectedVel;
			}
			SpoolableEntity *entity = &this->m_pSpoolManager.m_pPointer->m_regionSEmap[x][z];
			if (entity->GetChunkID() != -1) {
				pVisit(entity, tRegion);
			}
			SpoolManager *m2 = this->m_pSpoolManager.m_pPointer;
			signed char sr = m2->m_superRegionIndex[x][z];
			if (sr != 0) {
				pVisit(&m2->m_superRegionSE[sr], tSuper);
			}
		}
	}}

// 0x290650 SpoolCentre::~SpoolCentre
SpoolCentre::~SpoolCentre() {
  return;
}

// 0x290678 SpoolCentre::Initialise
void SpoolCentre::Initialise(MAv2ref initialPos, float validFrom, float validTo, float velocityHint, bool primarySpoolCentre) {
  void *this_00;
  uint64_t uVar1;
  
  this_00 = _7hamster_g_aSingletons[0x4b];
  (this->m_pSpoolManager).m_pPointer = (struct SpoolManager *)(_7hamster_g_aSingletons[0x4b]);
  ((SpoolManager *)(this_00))->SpoolManager::AddSpoolCentre(this, primarySpoolCentre);
  this->m_bAttached = true;
  uVar1 = *(uint64_t *)(initialPos.m_Vector).v;
  this->m_maximumVelocity = velocityHint;
  *(uint64_t *)(this->m_requestedCentre).m_Vector.v = uVar1;
  this->m_requestedRadius = 210.0f;
  this->m_radiusAdjustment = 0.0f;
  *(uint64_t *)(this->m_centre).m_Vector.v = uVar1;
  this->m_residentRadius = 210.0f;
  this->m_timeUntilActive = 0.0f;
  return;
}

// 0x2906f8 SpoolCentre::Release
void SpoolCentre::Release() {
  ((SpoolManager *)((this->m_pSpoolManager).m_pPointer))->RemoveSpoolCentre(this);
  this->m_bAttached = false;
  (this->m_pSpoolManager).m_pPointer = nullptr;
  return;
}

// 0x290730 SpoolCentre::SetSpoolCentre
void SpoolCentre::SetSpoolCentre(MAv2ref requestedCentre) {
  *(uint64_t *)(this->m_requestedCentre).m_Vector.v = *(uint64_t *)(requestedCentre.m_Vector).v
  ;
  return;
}

// 0x290740 SpoolCentre::GetSpoolCentre
struct MAv2 SpoolCentre::GetSpoolCentre() {
	return this->m_centre;}

// 0x290750 SpoolCentre::GetSpoolRadius
float SpoolCentre::GetSpoolRadius() {
  return this->m_residentRadius - this->m_radiusAdjustment;
}

// 0x290760 SpoolCentre::GetMaxVelocity
float SpoolCentre::GetMaxVelocity() {
  return this->m_maximumVelocity;
}

