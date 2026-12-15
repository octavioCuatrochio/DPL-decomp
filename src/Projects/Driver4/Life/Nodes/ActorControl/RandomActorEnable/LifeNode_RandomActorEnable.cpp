// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/RandomActorEnable/LifeNode_RandomActorEnable.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/RandomActorEnable/LifeNode_RandomActorEnable.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>


// PS2 div (signed): remainder; division by zero gives HI = rs, INT_MIN / -1 gives 0
static int32_t ps2_rem(int32_t rs, int32_t rt) {
	if (rt == 0) return rs;
	if (rt == -1) return 0;
	return rs % rt;
}

// 0x1c7e60 CLifeNode_RandomActorEnable::OnInitialise
void CLifeNode_RandomActorEnable::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ lifeActor;
	// struct ILifeActor *p;
	// struct CAutoPtr_const_QueryGameInterface_IGetPosition__int_ piGetPosition;
	// struct QueryGameInterface_IGetPosition_ *result;
	m_creationRadius = 0.1f;
	m_lifeActor_targetCharacterPtr.m_pPointer = nullptr;
	m_lifeActor_targetVehiclePtr.m_pPointer = nullptr;
	m_piZone.m_pPointer = nullptr;
	CAutoPtr_ILifeActor_int_ lifeActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	lifeActor.m_pPointer = nullptr;
	propertiesStream.m_pPointer->GetActor((char *)"Actor", lifeActor);
	m_newHeading = 0.0f;
	if (lifeActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Character) {
		m_lifeActor_targetVehiclePtr.m_pPointer = nullptr;
		m_lifeActor_targetCharacterPtr.m_pPointer = static_cast<CLifeActor_Character *>(lifeActor.m_pPointer);
	}
	if (lifeActor.m_pPointer->hamsterFactoryType() == EFactoryType_LifeActor_Vehicle) {
		m_lifeActor_targetCharacterPtr.m_pPointer = nullptr;
		m_lifeActor_targetVehiclePtr.m_pPointer = static_cast<CLifeActor_Vehicle *>(lifeActor.m_pPointer);
	}
	if (propertiesStream.m_pPointer->GetActor((char *)"Creation Volume", lifeActor)) {
		// PS2 stores the QueryInterface result as returned (no base-to-derived adjustment)
		m_piZone.m_pPointer = reinterpret_cast<IZone *>(lifeActor.m_pPointer->QueryInterface(EActorInterface_Zone).m_pPointer);
		CAutoPtr_IQueryActorInterface_int_ qPos = lifeActor.m_pPointer->QueryInterface(EActorInterface_GetPosition);
		QueryGameInterface_IGetPosition_ *piGetPosition = static_cast<QueryGameInterface_IGetPosition_ *>(qPos.m_pPointer);
		m_volumePosition = static_cast<IGetPosition *>(piGetPosition)->GetPosition();
	} else {
		m_piZone.m_pPointer = nullptr;
		propertiesStream.m_pPointer->GetScalar((char *)"Creation Radius", m_creationRadius);
	}
}

// 0x1c7fc0 CLifeNode_RandomActorEnable::OnEnable
void CLifeNode_RandomActorEnable::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// float heading;
	// struct MAv4 point;
	// float radius;
	// int radiusInt;
	// int radiusIntDoubled;
	// int randNumX;
	// int randNumZ;
	// struct MAv4 direction;
	// uint32 t;
	// int seed;
	// int i;
	// uint128_t t1;
	// uint128_t t2;
	// float pavementParameter;
	// float pavementDistanceSquared;
	// struct MAv4 pavementPosition;
	if (IsEnabled()) {
		return;
	}
	float radius;
	float point[4];
	m_newHeading = 0.0f;
	if (m_piZone.m_pPointer == nullptr) {
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
		radius = m_creationRadius;
		MAv4 playerPosition = player->GetPosition();
		memcpy(point, &playerPosition, 16);
	} else {
		radius = m_piZone.m_pPointer->GetBoundingRadius();
		memcpy(point, &m_volumePosition, 16);
	}
	// seed the node's HamsterRandomClass from the cycle counter
	unsigned int count = AP_COP0_COUNT();
	m_hamsterRandom.m_index = 0;
	float seedF = vu0_mul(vu0_mul((float)(int32_t)(count - (unsigned int)m_time.time_), vu0_from_bits(0x31690453)), vu0_from_bits(0x4640e400));
	int32_t seedI;
	if (seedF >= 2147483648.0f) seedI = 0x7fffffff;
	else if (seedF <= -2147483648.0f) seedI = (int32_t)0x80000000;
	else seedI = (int32_t)seedF;
	uint32_t seedV = (uint32_t)seedI | 1u;
	for (int i = 0; i < 17; i++) {
		m_hamsterRandom.m_state[i] = (int)seedV;
		seedV = seedV * 0x1e0f3u + 0x23ec4eu;
	}
	for (int i = 0; i < 20; i++) {
		m_hamsterRandom.asInt32();
	}
	// two inlined HamsterRandomClass::asInt32 draws, abs() then % (2 * (int)radius), minus (int)radius
	int32_t radiusI = (int32_t)radius;
	int32_t range = (int32_t)((uint32_t)radiusI << 1);
	int idx1 = m_hamsterRandom.m_index != 0 ? m_hamsterRandom.m_index - 1 : 16;
	m_hamsterRandom.m_index = idx1;
	m_hamsterRandom.m_state[idx1] = m_hamsterRandom.m_state[idx1] + m_hamsterRandom.m_state[(idx1 + 5) % 17];
	int32_t draw1 = m_hamsterRandom.m_state[idx1];
	int idx2 = m_hamsterRandom.m_index != 0 ? m_hamsterRandom.m_index - 1 : 16;
	m_hamsterRandom.m_index = idx2;
	if (draw1 < 0) draw1 = (int32_t)(0u - (uint32_t)draw1);
	m_hamsterRandom.m_state[idx2] = m_hamsterRandom.m_state[idx2] + m_hamsterRandom.m_state[(idx2 + 5) % 17];
	float offX = (float)(int32_t)((uint32_t)ps2_rem(draw1, range) - (uint32_t)radiusI);
	int32_t draw2 = m_hamsterRandom.m_state[m_hamsterRandom.m_index];
	if (draw2 < 0) draw2 = (int32_t)(0u - (uint32_t)draw2);
	float offZ = (float)(int32_t)((uint32_t)ps2_rem(draw2, range) - (uint32_t)radiusI);
	point[0] = vu0_add(point[0], offX);
	point[1] = vu0_add(point[1], 0.0f);
	point[2] = vu0_add(point[2], offZ);
	point[3] = 1.0f;
	MAv4 direction;
	if (m_lifeActor_targetVehiclePtr.m_pPointer == nullptr) {
		float pavementPosition[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		float pavementParameter = 0.0f;
		float pavementDistanceSquared = 0.0f;
		MAv4 pointV;
		memcpy(&pointV, point, 16);
		MAv4 pavementPositionV;
		memcpy(&pavementPositionV, pavementPosition, 16);
		AI__Road__Class *lane = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPavementLanePtr(pointV, pavementParameter, pavementDistanceSquared, pavementPositionV);
		direction = ((AI__Road__Lane__Class *)lane)->tangentDirectionUnit(pavementParameter);
		memcpy(point, &pavementPositionV, 16);
	} else {
		float parkingPosition[4] = {0.0f, 0.0f, 0.0f, 1.0f};
		float parkingParameter = 0.0f;
		float parkingDistanceSquared = 0.0f;
		MAv4 pointV;
		memcpy(&pointV, point, 16);
		MAv4 parkingPositionV;
		memcpy(&parkingPositionV, parkingPosition, 16);
		AI__Road__Class *lane = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadParkingLanePtr(pointV, parkingParameter, parkingDistanceSquared, parkingPositionV);
		direction = ((AI__Road__Lane__Class *)lane)->tangentDirectionUnit(parkingParameter);
		memcpy(point, &parkingPositionV, 16);
	}
	float dirF[4];
	memcpy(dirF, &direction, 16);
	float heading = maATan2(dirF[0], dirF[2]);
	m_newHeading = heading;
	wireToFire = eWire_None;
	enabled = true;
	memcpy(&NewLocation, point, 16);
	MAv4 pointV;
	memcpy(&pointV, point, 16);
	if (m_lifeActor_targetCharacterPtr.m_pPointer != nullptr) {
		m_lifeActor_targetCharacterPtr.m_pPointer->RequestSpooledCharacterAtNewLocation(pointV, heading);
		if (m_lifeActor_targetCharacterPtr.m_pPointer->CreateAtSafePositionNearPoint(pointV, heading)) {
			enabled = false;
			wireToFire = eWire_Success;
		}
	}
	if (m_lifeActor_targetVehiclePtr.m_pPointer != nullptr) {
		m_lifeActor_targetVehiclePtr.m_pPointer->RequestSpooledCharacterAtNewLocation(pointV, heading);
		if (m_lifeActor_targetVehiclePtr.m_pPointer->CreateAtSafePositionNearPoint(pointV, heading)) {
			enabled = false;
			wireToFire = eWire_Success;
		}
	}
}

// 0x1c83e0 CLifeNode_RandomActorEnable::OnDisable
void CLifeNode_RandomActorEnable::OnDisable() {
  return;
}

// 0x1c83e8 CLifeNode_RandomActorEnable::OnUpdate
int CLifeNode_RandomActorEnable::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  CLifeActor_Vehicle *this_00;
  bool bVar1;
  CLifeActor_Character *this_01;
  
  *enabled__p = true;
  *wireToFire__p = eWire_None;
  this_00 = (this->m_lifeActor_targetVehiclePtr).m_pPointer;
  if (this_00 == (CLifeActor_Vehicle *)0x0) {
    this_01 = (this->m_lifeActor_targetCharacterPtr).m_pPointer;
  }
  else {
    bVar1 = ((CLifeActor_Vehicle *)(this_00))->CLifeActor_Vehicle::CreateAtSafePositionNearPoint(AP_VEC<MAv4>(*&(this->NewLocation).m_Vector), 0.0f);
    if (bVar1) {
      *enabled__p = false;
      *wireToFire__p = eWire_Success;
      this_01 = (this->m_lifeActor_targetCharacterPtr).m_pPointer;
    }
    else {
      this_01 = (this->m_lifeActor_targetCharacterPtr).m_pPointer;
    }
  }
  if ((this_01 != (CLifeActor_Character *)0x0) && (bVar1 = ((CLifeActor_Character *)(this_01))->CLifeActor_Character::CreateAtSafePositionNearPoint(AP_VEC<MAv4>(*&(this->NewLocation).m_Vector), 0.0f), bVar1)) {
    *enabled__p = false;
    *wireToFire__p = eWire_Success;
  }
  return 0x1e;
}

