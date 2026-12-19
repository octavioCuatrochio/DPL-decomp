// STATUS: PORTED untested: 0x109248 0x1094b8 0x112c28 0x112d68 0x112da0 0x112df8 0x112e50 0x112ea0 0x112ee8 0x112f18 0x112f70 0x112ff8 0x113058 0x113080 0x1130b8 0x113110 0x113190 0x113210 0x113258 0x1132a0 0x1132f0 0x113330 0x113ab8(PS2 crashes on gp-relative read 0xffff8021 every trial) 0x109880 0x109cd8 0x10f798 0x111200(PS2 null crash every trial at 200; step PASS 9/2000) 0x1115b8 0x111998 0x111c48(tester: PC node storage/stride, PC ctor member call, stack args read as 0) 0x10ad48(tester: global AIManagerVirtualVehicleDrawOrderList mapped 4 bytes off, port passes &global as the asm) | asm-reviewed line by line 2026-12-12: all untested above, and 0x109cd8 step (vadd -0 fix)
// note: AIManagerParkedCivilianPingInVirtual differs on 2 garbage trials (random m_next_free inside the vehicle node array: PC node stride differs, so the slot written differs); matches asm
// bucket: manual   PS2 file: Projects/Driver4/Ai/Manager/AIManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Manager/AIManager.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

// inlined fuz::fixed_list<AIVehicleClass,32>::push_back(AIVehicleClass(seed, tint))
static void AIManagerVehicleListPushBack(fixed_list_AIVehicleClass_32_ri__fuz_container_failure_policy_ &vehicleList, int AIVehicleRandomSeed, int tint) {
	AIVehicleClass temporaryVehicle(AIVehicleRandomSeed, tint);
	using VehicleNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
	fixed_list_node_pointers *newNode = vehicleList.m_allocator.m_next_free;
	VehicleNode *newVehicleNode = static_cast<VehicleNode *>(newNode);
	if (vehicleList.m_allocator.m_num_freed == 0) {
		new (&newVehicleNode->value) AIVehicleClass(temporaryVehicle);
		vehicleList.m_allocator.m_next_free = newVehicleNode + 1;
	}
	else {
		fixed_list_node_pointers *nextFree = newNode->prev;
		new (&newVehicleNode->value) AIVehicleClass(temporaryVehicle);
		vehicleList.m_allocator.m_next_free = nextFree;
		vehicleList.m_allocator.m_num_freed = vehicleList.m_allocator.m_num_freed - 1;
	}
	fixed_list_node_pointers *last = vehicleList.m_end.prev;
	vehicleList.m_allocator.m_size = vehicleList.m_allocator.m_size + 1;
	newNode->prev = last;
	newNode->next = &vehicleList.m_end;
	vehicleList.m_end.prev->next = newNode;
	vehicleList.m_end.prev = newNode;
}

static AIVehicleClass *AIManagerVehicleListBack(fixed_list_AIVehicleClass_32_ri__fuz_container_failure_policy_ &vehicleList) {
	return &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(vehicleList.m_end.prev)->value;
}

// Inlined HamsterRandomClass::asInt32 (lagged Fibonacci, 17 words).
static int AIManagerRandomInt32(HamsterRandomClass &random) {
	int index = random.m_index;
	int newIndex = 16;
	if (index != 0) {
		newIndex = index - 1;
	}
	random.m_index = newIndex;
	random.m_state[newIndex] = random.m_state[newIndex] + random.m_state[(newIndex + 5) % 17];
	return random.m_state[random.m_index];
}

static void AIManagerSetV4(MAv4 &v, float x, float y, float z, float w) {
	AP_F4(v.m_Vector)[0] = x;
	AP_F4(v.m_Vector)[1] = y;
	AP_F4(v.m_Vector)[2] = z;
	AP_F4(v.m_Vector)[3] = w;
}

// VU0: vmul.xyzw, vaddy.x, vaddz.x, vrsqrt Q = 1 / sqrt(x), vmulq.xyzw
static void AIManagerNormalise4(const float in[4], float out[4]) {
	float lengthSquared = vu0_add(vu0_add(vu0_mul(in[0], in[0]), vu0_mul(in[1], in[1])), vu0_mul(in[2], in[2]));
	float q = vu0_rsqrt(1.0f, lengthSquared);
	for (int lane = 0; lane < 4; lane++) {
		out[lane] = vu0_mul(in[lane], q);
	}
}

static void AIManagerNormaliseV4(MAv4 &v) {
	float in[4];
	for (int lane = 0; lane < 4; lane++) {
		in[lane] = AP_F4(v.m_Vector)[lane];
	}
	AIManagerNormalise4(in, AP_F4(v.m_Vector));
}

// VU0: vsub.xyzw vf0 - v, then vsub.w w - 1 (vf0 = {0, 0, 0, 1})
static void AIManagerNegateV4(MAv4 &out, const MAv4 &in) {
	const float *v = AP_F4(in.m_Vector);
	AIManagerSetV4(out, vu0_sub(0.0f, v[0]), vu0_sub(0.0f, v[1]), vu0_sub(0.0f, v[2]), vu0_sub(vu0_sub(1.0f, v[3]), 1.0f));
}

// VU0: vsub.xyzw a - b, vmul.xyzw, vaddy.x, vaddz.x, vaddw.x
static float AIManagerDistanceSquared4(const MAv4 &a, const MAv4 &b) {
	float d[4];
	for (int lane = 0; lane < 4; lane++) {
		d[lane] = vu0_sub(AP_F4(a.m_Vector)[lane], AP_F4(b.m_Vector)[lane]);
	}
	return vu0_add(vu0_add(vu0_add(vu0_mul(d[0], d[0]), vu0_mul(d[1], d[1])), vu0_mul(d[2], d[2])), vu0_mul(d[3], d[3]));
}

static AIVector3FloatClass AIManagerV3(const MAv4 &v) {
	AIVector3FloatClass result;
	result.m_x = AP_F4(v.m_Vector)[0];
	result.m_y = AP_F4(v.m_Vector)[1];
	result.m_z = AP_F4(v.m_Vector)[2];
	return result;
}

// Weighted random pick of a vehicle specification (inlined in maximisePopulationOfAIVehicles).
// A specification with weight <= 0 is the "rare" vehicle: it is picked whenever no rare vehicle exists.
static int32 AIManagerSelectVehicleSpecification(VehicleSpecificationAutoPtrVectorClass &vector, bool lookForRare, bool &rareSelected, HamsterRandomClass &random) {
	int32 index = (int32)vector.m_size;
	if (lookForRare) {
		for (index = index - 1; index != -1; index--) {
			if (vector.m_array[index].m_rWeight <= 0.0f) {
				rareSelected = true;
				break;
			}
		}
	}
	if (!rareSelected) {
		float x = (float)(uint32_t)AIManagerRandomInt32(random) * 2.3283064e-10f;
		for (index = (int32)vector.m_size - 1; index != -1; index--) {
			x = x - vector.m_array[index].m_rWeight;
			if (x <= 0.0f) {
				break;
			}
		}
	}
	if (!(-1 < index)) {
		index = 0;
	}
	return index;
}

// attractor::AccessorObject<attractor::pred::AlwaysTrue>: dpl.h gives it a reference member and no
// constructor, so it cannot be built on the PC. Same behaviour: forward every result to the collector.
struct AIManagerAlwaysTrueAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	explicit AIManagerAlwaysTrueAccessor(ICollector &collector) : m_collector(collector) {
		__vtable = nullptr;
	}
	void AddResult(struct attractor__Base &attractor, float distSq) override {
		m_collector.AddResult(attractor, distSq);
	}
};

extern "C" int atexit(void (*function)(void));

// 0x109248 AIManagerClass::AIManagerClass
AIManagerClass::AIManagerClass() {
	m_hamsterRandom.seed(0x1e22b);
	m_virtualiseDevirtualiseAIVehiclesFilter = 0x1e;
	m_malarkeyFilter = 0x28;
	m_deleteStrandedVehiclesFilter = 0x78;
	m_realVehiclePingInRadius = 200.0f;
	m_reciprocalRealVehiclePingInRadius = 0.005f;
	m_realVehiclePingOutRadius = 210.0f;
	m_reciprocalRealVehiclePingOutRadius = 0.004761905f;
	m_pedestrianPingInRadius = 130.0f;
	m_reciprocalPedestrianPingInRadius = 0.0076923077f;
	m_pedestrianPingOutRadius = 135.0f;
	m_reciprocalPedestrianPingOutRadius = 0.0074074073f;
	m_AICivilianRoadMapAutoPtr = nullptr;
	m_AICivilianCarManagerAutoPtr = nullptr;
	m_maximisePopulationOfAIVehiclesFilter = 0x1e;
	m_characterFilter = 0x28;
	m_characterHoldingWeaponFilter = 0x28;
	for (int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
		auto &list = m_AIVehicleList[vehicleTypeIndex];
		list.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(&list);
		list.m_allocator.m_num_freed = 0;
		list.m_allocator.m_size = 0;
		list.m_end.next = &list.m_end;
		list.m_end.prev = &list.m_end;
	}
	m_AIManagerCharacterList.m_allocator.m_num_freed = 0;
	m_AIManagerCharacterList.m_end.prev = &m_AIManagerCharacterList.m_end;
	m_AIManagerCharacterList.m_end.next = &m_AIManagerCharacterList.m_end;
	m_AIManagerCharacterList.m_allocator.m_size = 0;
	m_AIManagerCharacterList.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(&m_AIManagerCharacterList);
	m_residentAreaChangedEvent = true;
	m_characterHoldingWeapon = false;
	AP_F4(m_characterHoldingWeaponPosition.m_Vector)[0] = 0.0f;
	AP_F4(m_characterHoldingWeaponPosition.m_Vector)[1] = 0.0f;
	AP_F4(m_characterHoldingWeaponPosition.m_Vector)[2] = 0.0f;
	AP_F4(m_characterHoldingWeaponPosition.m_Vector)[3] = 1.0f;
	m_malarkey = false;
	AP_F4(m_malarkeyPosition.m_Vector)[0] = 0.0f;
	AP_F4(m_malarkeyPosition.m_Vector)[1] = 0.0f;
	AP_F4(m_malarkeyPosition.m_Vector)[2] = 0.0f;
	AP_F4(m_malarkeyPosition.m_Vector)[3] = 1.0f;
	m_failedHijackTime = 0.0f;
	AP_F4(m_failedHijackPosition.m_Vector)[0] = 0.0f;
	AP_F4(m_failedHijackPosition.m_Vector)[1] = 0.0f;
	AP_F4(m_failedHijackPosition.m_Vector)[2] = 0.0f;
	AP_F4(m_failedHijackPosition.m_Vector)[3] = 1.0f;
	m_externalAIVehicleList.m_end.prev = &m_externalAIVehicleList.m_end;
	m_externalAIVehicleList.m_allocator.m_num_freed = 0;
	m_externalAIVehicleList.m_allocator.m_size = 0;
	m_externalAIVehicleList.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(&m_externalAIVehicleList);
	m_externalAIVehicleList.m_end.next = &m_externalAIVehicleList.m_end;
	m_rClusterFactor = 0.0f;
	m_AIManagerCharacterSetGroundInfoAIVehiclePtr = nullptr;
	m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
	m_pTheRareVehicle = nullptr;
	AIManagerNumberOfAttractorPtrs[0] = 0;
	AIManagerNumberOfAttractorPtrs[1] = 0;
	AIManagerSingletonExists = true;
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = static_cast<IUserCommand *>(this);
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->RegisterCommand(userCommand);
	for (unsigned int vehicleType = Civilian; vehicleType < NumberOf; vehicleType++) {
		AIManagerSetMaximumNumberOfAIVehicles((Enum)vehicleType, 0);
	}
}

// 0x1094b8 AIManagerClass::AIManagerInitialise
void AIManagerClass::AIManagerInitialise(int hamsterRandomSeed, struct AI__Atlas__Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles, float realVehiclePingInRadius, float realVehiclePingOutRadius, float pedestrianPingInRadius, float pedestrianPingOutRadius) {
	AIManagerNumberOfAttractorPtrs[0] = 0;
	unsigned int seed = hamsterRandomSeed | 1;
	AIManagerNumberOfAttractorPtrs[1] = 0;
	AIManagerSingletonExists = true;
	m_hamsterRandom.m_index = 0;
	for (int i = 0; i < 17; i++) {
		m_hamsterRandom.m_state[i] = seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0; i < 20; i++) {
		m_hamsterRandom.asInt32();
	}
	for (int i = 0; i < 9; i++) {
		m_recprocalVehicleDensityArray[i] = 0.0f;
		m_allowVehiclePingArray[i] = false;
	}
	m_allowVehiclePingArray[1] = true;
	m_recprocalVehicleDensityArray[1] = 2.0f;
	m_recprocalVehicleDensityArray[0] = 2.0f;
	m_allowVehiclePingArray[0] = true;
	AIManagerSetMaximumNumberOfAIVehicles(Civilian, maximumNumberOfAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParked, maximumNumberOfParkedAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedCar, maximumNumberOfParkedAttractedCarAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedBus, maximumNumberOfParkedAttractedBusAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedBoat, maximumNumberOfParkedAttractedBoatAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedBike, maximumNumberOfParkedAttractedBikeAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedLorry, maximumNumberOfParkedAttractedLorryAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedTaxi, maximumNumberOfParkedAttractedTaxiAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedGoKart, maximumNumberOfParkedAttractedGoKartAIVehicles);
	m_AICivilianRoadMapAutoPtr = AICivilianRoadMapNew(realVehiclePingInRadius, pedestrianPingInRadius, atlas);
	m_realVehiclePingInRadius = realVehiclePingInRadius;
	m_reciprocalRealVehiclePingInRadius = (1e-05f < fabsf(realVehiclePingInRadius)) ? 1.0f / realVehiclePingInRadius : 0.0f;
	if (m_AICivilianRoadMapAutoPtr != nullptr) {
		m_AICivilianRoadMapAutoPtr->setMaximumRadius(AICivilianRoadMapAIPingTypeCivilianCar, realVehiclePingInRadius);
	}
	m_realVehiclePingOutRadius = realVehiclePingOutRadius;
	m_reciprocalRealVehiclePingOutRadius = (1e-05f < fabsf(realVehiclePingOutRadius)) ? 1.0f / realVehiclePingOutRadius : 0.0f;
	m_pedestrianPingInRadius = pedestrianPingInRadius;
	m_reciprocalPedestrianPingInRadius = (1e-05f < fabsf(pedestrianPingInRadius)) ? 1.0f / pedestrianPingInRadius : 0.0f;
	if (m_AICivilianRoadMapAutoPtr != nullptr) {
		m_AICivilianRoadMapAutoPtr->setMaximumRadius(AICivilianRoadMapAIPingTypePedestrian, pedestrianPingInRadius);
	}
	m_pedestrianPingOutRadius = pedestrianPingOutRadius;
	m_reciprocalPedestrianPingOutRadius = (1e-05f < fabsf(pedestrianPingOutRadius)) ? 1.0f / pedestrianPingOutRadius : 0.0f;
	residentAreaGetSingleton()->residentAreaAddResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(m_AICivilianRoadMapAutoPtr));
	residentAreaGetSingleton()->residentAreaAddResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(this));
	m_AICivilianCarManagerAutoPtr = AICivilianCarManagerNew();
}

// 0x109880 AIManagerClass::~AIManagerClass
AIManagerClass::~AIManagerClass() {
	AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(true, true);
	AICivilianCarManagerDelete(m_AICivilianCarManagerAutoPtr);
	m_AICivilianCarManagerAutoPtr = nullptr;
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(this));
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(m_AICivilianRoadMapAutoPtr));
	AICivilianRoadMapDelete(m_AICivilianRoadMapAutoPtr);
	m_AICivilianRoadMapAutoPtr = nullptr;
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = static_cast<IUserCommand *>(this);
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->UnregisterCommand(userCommand);
	AIManagerSingletonExists = false;
	for (fixed_list_node_pointers *node = m_externalAIVehicleList.m_end.next; node != &m_externalAIVehicleList.m_end;) {
		fixed_list_node_pointers *next = node->next;
		static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.~AIVehicleClass();
		node = next;
	}
	for (fixed_list_node_pointers *node = m_AIManagerCharacterList.m_end.next; node != &m_AIManagerCharacterList.m_end;) {
		fixed_list_node_pointers *next = node->next;
		static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value.~AIManagerCharacterClass();
		node = next;
	}
	for (int vehicleTypeIndex = 8; vehicleTypeIndex >= 0; vehicleTypeIndex--) {
		fixed_list_node_pointers &end = m_AIVehicleList[vehicleTypeIndex].m_end;
		for (fixed_list_node_pointers *node = end.next; node != &end;) {
			fixed_list_node_pointers *next = node->next;
			static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.~AIVehicleClass();
			node = next;
		}
	}
}

// 0x109aa8 civilianVehiclePingOutAble
bool civilianVehiclePingOutAble(struct AIVehicleClass &AIVehicle, struct MAv4 &gameCameraPosition, struct MAv4 &gameCameraDirection) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &rhs;
	// MAreal result;
  float gameCameraPosition_y;
  float gameCameraPosition_z;
  float gameCameraPosition_w;
  bool bVar4;
  bool bVar5;
  MAv4 position2;
  float fVar7;
  
  bVar4 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleDriverIsDead();
  if ((((!bVar4) && (bVar4 = ((AIVehicleClass *)((&AIVehicle)))->GetDriver(), bVar4)) && (bVar4 = ((AIVehicleClass *)((&AIVehicle)))->awayFromJourney(), !bVar4)) && (fVar7 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared(), fVar7 <= 2.5e+07f)) {
    return false;
  }
  bVar4 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleGetIsBorrowed();
  bVar5 = false;
  if (!bVar4) {
    bVar4 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleGetHasEverBeenBorrowed();
    bVar5 = false;
    if (!bVar4) {
      position2 = ((AIVehicleClass *)((&AIVehicle)))->position();
      fVar7 = AP_F4(position2.m_Vector)[0] - AP_F4(gameCameraPosition.m_Vector)[0];
      gameCameraPosition_y = AP_F4(position2.m_Vector)[1] - AP_F4(gameCameraPosition.m_Vector)[1];
      gameCameraPosition_z = AP_F4(position2.m_Vector)[2] - AP_F4(gameCameraPosition.m_Vector)[2];
      gameCameraPosition_w = AP_F4(position2.m_Vector)[3] - AP_F4(gameCameraPosition.m_Vector)[3];
      bVar5 = false;
      if ((AP_F4(gameCameraDirection.m_Vector)[0] * fVar7 + AP_F4(gameCameraDirection.m_Vector)[1] * gameCameraPosition_y + AP_F4(gameCameraDirection.m_Vector)[2] * gameCameraPosition_z + AP_F4(gameCameraDirection.m_Vector)[3] * gameCameraPosition_w <= 0.0f) && (bVar5 = true, fVar7 * fVar7 + gameCameraPosition_y * gameCameraPosition_y + gameCameraPosition_z * gameCameraPosition_z + gameCameraPosition_w * gameCameraPosition_w < 900.0f)) {
        bVar5 = false;
      }
    }
  }
  return bVar5;
}

// 0x109bd0 parkedCivilianVehiclePingOutAble
bool parkedCivilianVehiclePingOutAble(struct AIVehicleClass &AIVehicle, struct MAv4 &gameCameraPosition, struct MAv4 &gameCameraDirection) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 &rhs;
	// MAreal result;
  float gameCameraPosition_y;
  float gameCameraPosition_z;
  float gameCameraPosition_w;
  bool bVar4;
  bool bVar5;
  MAv4 position2;
  float fVar7;
  
  bVar4 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleGetHasEverBeenBorrowed();
  if ((!bVar4) && (fVar7 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared(), fVar7 <= 2.5e+07f)) {
    return false;
  }
  bVar4 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleGetHasEverBeenBorrowed();
  bVar5 = false;
  if (!bVar4) {
    bVar4 = ((AIVehicleClass *)((&AIVehicle)))->AIVehicleGetIsBorrowed();
    bVar5 = false;
    if (!bVar4) {
      position2 = ((AIVehicleClass *)((&AIVehicle)))->position();
      fVar7 = AP_F4(position2.m_Vector)[0] - AP_F4(gameCameraPosition.m_Vector)[0];
      gameCameraPosition_y = AP_F4(position2.m_Vector)[1] - AP_F4(gameCameraPosition.m_Vector)[1];
      gameCameraPosition_z = AP_F4(position2.m_Vector)[2] - AP_F4(gameCameraPosition.m_Vector)[2];
      gameCameraPosition_w = AP_F4(position2.m_Vector)[3] - AP_F4(gameCameraPosition.m_Vector)[3];
      bVar5 = false;
      if ((AP_F4(gameCameraDirection.m_Vector)[0] * fVar7 + AP_F4(gameCameraDirection.m_Vector)[1] * gameCameraPosition_y + AP_F4(gameCameraDirection.m_Vector)[2] * gameCameraPosition_z + AP_F4(gameCameraDirection.m_Vector)[3] * gameCameraPosition_w <= 0.0f) && (bVar5 = true, fVar7 * fVar7 + gameCameraPosition_y * gameCameraPosition_y + gameCameraPosition_z * gameCameraPosition_z + gameCameraPosition_w * gameCameraPosition_w < 900.0f)) {
        bVar5 = false;
      }
    }
  }
  return bVar5;
}

// 0x109cd8 AIManagerClass::step
void AIManagerClass::step(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked, struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 malarkeyPosition;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIManagerCharacterListIterator;
	// struct CAutoPtr_ICharacter_int_ characterAutoPtr;
	// unsigned int vehicleTypeIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIVehicleListIterator;
	// struct fixed_list_node_pointers *ptrs;
	// struct AIVirtualVehicleClass &AIVehicleAIVirtualVehicle;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIVehicleListIterator;
	// struct MAm4 gameCameraMatrix;
	// struct MAv4 gameCameraPosition;
	// struct MAv4 gameCameraDirection;
	// AIVehicleAutoPtrClass AIVehicleAutoPtr;
	// struct CAutoPtr_IVehicle_int_ vehicleAutoPtr;
	// Enum vehicleType;
	// bool beingDriven;
	// unsigned int numberOfAICivilianCars;
	// unsigned int AICivilianCarIndex;
	// AIDirectionEnum atlasClosestRoadNormalLaneDirection;
	// float atlasClosestRoadNormalLaneParameter;
	// float atlasClosestRoadNormalLaneDistanceSquared;
	// struct MAv4 atlasClosestRoadNormalLanePosition;
	// uint128_t t1;
	// uint128_t t2;
	// bool getOut;
	// MAreal result;
	// float result;
	// int128_t vec1;
	// unsigned int characterRoleIndex;
	// struct fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &characterManagerCharacterContainer;
	// struct CAutoPtr_ICharacter_int_ *characterManagerCharacterContainerIterator;
	// size_t index;
	// float smallestAICopCarAIToAIChaseTargetDirectionLengthSquared;
	// unsigned int theAIChaseManagerIndex;
	// struct AIChaseManagerClass *AIChaseManagerPtr;
	// unsigned int chasePursuerIndex;
	// struct CAutoPtr_AICopCarAIClass_int_ AICopCarAIAutoPtr;
	// struct CAutoPtr_AIChaseTargetClass_int_ AIChaseTargetAutoPtr;
	// struct MAv3 AICopCarAIPositionMAv3;
	using CharacterNode = fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_;
	using VehicleNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
	fixed_list_node_pointers *characterListEnd = &m_AIManagerCharacterList.m_end;
	// drop the AI vehicle link of characters that are neither in nor entering a vehicle
	for (fixed_list_node_pointers *node = characterListEnd->next; node != characterListEnd; node = node->next) {
		AIManagerCharacterClass &AIManagerCharacter = static_cast<CharacterNode *>(node)->value;
		if (AIManagerCharacter.GetAIVehicleAutoPtr().m_pPointer == nullptr) {
			continue;
		}
		CAutoPtr_ICharacter_int_ characterAutoPtr = AIManagerCharacter.AIManagerCharacterCharacterAutoPtr();
		if (characterAutoPtr.m_pPointer == nullptr) {
			continue;
		}
		bool notInVehicle = false;
		if (characterAutoPtr.m_pPointer->GetVehicle().m_pPointer == nullptr) {
			notInVehicle = characterAutoPtr.m_pPointer->GetEnteringVehicle().m_pPointer == nullptr;
		}
		if (notInVehicle) {
			CAutoPtr_AIVehicleClass_int_ noAIVehicle;
			noAIVehicle.m_pPointer = nullptr;
			AIManagerCharacter.SetAIVehicleAutoPtr(noAIVehicle);
		}
	}
	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[0x25];
	if (gameTime->m_nGameFrame % 0x78 == 0) {
		m_AICivilianRoadMapAutoPtr->residentAreaChangedEvent();
	}
	if (0.0f < m_failedHijackTime) {
		m_failedHijackTime = m_failedHijackTime - 0.008333334f;
	}
	for (unsigned int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleTypeIndex].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &AIVehicle = static_cast<VehicleNode *>(node)->value;
			if (!AIVehicle.AIVehicleGetIsBorrowed() && !AIVehicle.AIVehicleGetHasEverBeenBorrowed()
				&& AIVehicle.vehiclePhysicsPriority() == eVehicleControlCivAICruising) {
				if (AIVehicle.AIVehiclePostCollisionCallBacked() || AIVehicle.AIVehicleDriverIsDead()) {
					AIVehicle.vehicleSetPhysicsPriority(eVehicleControlCivAIBeached);
					AIVehicle.vehicleSetRenderingPriority(eVehicleControlCivAIBeached);
				}
				else {
					AIVehicle.vehicleSetPhysicsPriority(eVehicleControlCivAICruising);
					AIVehicle.vehicleSetRenderingPriority(eVehicleControlCivAICruising);
				}
			}
			CAutoPtr_IVehicle_int_ vehicleAutoPtr = AIVehicle.vehicleAutoPtr();
			if (vehicleAutoPtr.m_pPointer != nullptr) {
				AIVirtualVehicleClass *AIVehicleAIVirtualVehicle = AIVehicle.GetVirtualVehiclePtr();
				if (vehicleAutoPtr.m_pPointer->GetDriver().m_pPointer == nullptr) {
					AIVehicleAIVirtualVehicle->m_bDriver = false;
				}
				else {
					AIVehicleAIVirtualVehicle->m_bDriver = true;
				}
			}
		}
	}
	{
		fixed_list_node_pointers *listEnd = &m_externalAIVehicleList.m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &AIVehicle = static_cast<VehicleNode *>(node)->value;
			if (AIVehicle.AIVehiclePostCollisionCallBacked() || AIVehicle.AIVehicleDriverIsDead()) {
				AIVehicle.vehicleSetPhysicsPriority(eVehicleControlCivAIBeached);
				AIVehicle.vehicleSetRenderingPriority(eVehicleControlCivAIBeached);
			}
			else {
				AIVehicle.vehicleSetPhysicsPriority(eVehicleControlCivAICruising);
				AIVehicle.vehicleSetRenderingPriority(eVehicleControlCivAICruising);
			}
		}
	}
	if (m_deleteStrandedVehiclesFilter == 0x78) {
		m_deleteStrandedVehiclesFilter = 0;
		GameCamera *gameCamera = GameCamera::GetInstance();
		if (gameCamera != nullptr) {
			MAm4 gameCameraMatrix = gameCamera->GetCameraMatrix();
			MAv4 gameCameraPosition;
			MAv4 gameCameraDirection;
			for (int lane = 0; lane < 4; lane++) {
				AP_F4(gameCameraPosition.m_Vector)[lane] = AP_F4(gameCameraMatrix.m_Matrix.col[3])[lane];
			}
			// vsub.xyzw vf0 - col2, then vsub.w w - 1
			AP_F4(gameCameraDirection.m_Vector)[0] = vu0_sub(0.0f, AP_F4(gameCameraMatrix.m_Matrix.col[2])[0]);
			AP_F4(gameCameraDirection.m_Vector)[1] = vu0_sub(0.0f, AP_F4(gameCameraMatrix.m_Matrix.col[2])[1]);
			AP_F4(gameCameraDirection.m_Vector)[2] = vu0_sub(0.0f, AP_F4(gameCameraMatrix.m_Matrix.col[2])[2]);
			AP_F4(gameCameraDirection.m_Vector)[3] = vu0_sub(vu0_sub(1.0f, AP_F4(gameCameraMatrix.m_Matrix.col[2])[3]), 1.0f);
			for (unsigned int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
				fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleTypeIndex].m_end;
				fixed_list_node_pointers *node = listEnd->next;
				while (node != listEnd) {
					AIVehicleClass &AIVehicle = static_cast<VehicleNode *>(node)->value;
					bool pingOut;
					if (vehicleTypeIndex == 0) {
						pingOut = civilianVehiclePingOutAble(AIVehicle, gameCameraPosition, gameCameraDirection);
					}
					else {
						pingOut = parkedCivilianVehiclePingOutAble(AIVehicle, gameCameraPosition, gameCameraDirection);
					}
					if (!pingOut) {
						node = node->next;
						continue;
					}
					AIVehicleAutoPtrClass AIVehicleAutoPtr = &AIVehicle;
					node = node->next;
					AIManagerAIVehicleDelete(AIVehicleAutoPtr, (Enum)vehicleTypeIndex);
				}
			}
		}
	}
	else {
		m_deleteStrandedVehiclesFilter = m_deleteStrandedVehiclesFilter + 1;
	}
	m_maximisePopulationOfAIVehiclesFilter = m_maximisePopulationOfAIVehiclesFilter + 1;
	if (0x1d < m_maximisePopulationOfAIVehiclesFilter) {
		maximisePopulationOfAIVehicles(vehicleSpecificationAutoPtrVectorDriving, vehicleSpecificationAutoPtrVectorParked);
		m_maximisePopulationOfAIVehiclesFilter = 0;
	}
	m_virtualiseDevirtualiseAIVehiclesFilter = m_virtualiseDevirtualiseAIVehiclesFilter + 1;
	if (0x1d < m_virtualiseDevirtualiseAIVehiclesFilter) {
		VirtualiseDevirtualisePopulationOfAIVehicles();
		m_virtualiseDevirtualiseAIVehiclesFilter = 0;
	}
	m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAICivilianCarUpdateClosestAIJourneyParameterInSyncWithHandling(true);
	MAv4 malarkeyPosition;
	if (m_characterHoldingWeapon) {
		malarkeyPosition = m_characterHoldingWeaponPosition;
	}
	else {
		malarkeyPosition = m_malarkeyPosition;
		if (0.0f < m_failedHijackTime) {
			malarkeyPosition = m_failedHijackPosition;
		}
	}
	bool malarkey = false;
	if (m_characterHoldingWeapon || m_malarkey || 0.0f < m_failedHijackTime) {
		malarkey = true;
	}
	m_AICivilianCarManagerAutoPtr->AICivilianCarManagerManipulateCars(0.008333334f, m_AICivilianRoadMapAutoPtr, malarkey, malarkeyPosition, m_rClusterFactor);
	m_characterFilter = m_characterFilter + 1;
	if (0x27 < m_characterFilter) {
		for (fixed_list_node_pointers *node = characterListEnd->next; node != characterListEnd; node = node->next) {
			AIManagerCharacterClass &AIManagerCharacter = static_cast<CharacterNode *>(node)->value;
			CAutoPtr_ICharacter_int_ characterAutoPtr = AIManagerCharacter.AIManagerCharacterCharacterAutoPtr();
			if (characterAutoPtr.m_pPointer == nullptr) {
				continue;
			}
			CAutoPtr_IVehicle_int_ vehicleAutoPtr = characterAutoPtr.m_pPointer->GetVehicle();
			if (vehicleAutoPtr.m_pPointer == nullptr) {
				continue;
			}
			Enum vehicleType = (Enum)0;
			AIVehicleAutoPtrClass AIVehicleAutoPtr = AIManagerAIVehicle(vehicleAutoPtr, vehicleType);
			if (AIVehicleAutoPtr == nullptr) {
				continue;
			}
			if (AIVehicleAutoPtr == m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr) {
				bool beingDriven = false;
				unsigned int numberOfAICivilianCars = m_AICivilianCarManagerAutoPtr->AICivilianCarManagerNumberOfAICivilianCars();
				if (numberOfAICivilianCars != 0) {
					unsigned int AICivilianCarIndex = 0;
					do {
						AICivilianCarAutoPtrClass civilianCar = m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAICivilianCar(AICivilianCarIndex);
						AICivilianCarIndex = AICivilianCarIndex + 1;
						if (civilianCar->isAIVehicle(AIVehicleAutoPtr)) {
							beingDriven = true;
						}
					} while (AICivilianCarIndex < numberOfAICivilianCars && !beingDriven);
				}
				if (beingDriven) {
					m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
				}
				else if (characterAutoPtr.m_pPointer->GetEmbarkationState() == EDriverEmbarkationState_Driving) {
					AIDirectionEnum atlasClosestRoadNormalLaneDirection = AIDirectionNumberOf;
					MAv4 atlasClosestRoadNormalLanePosition;
					AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[0] = 0.0f;
					AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[1] = 0.0f;
					AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[2] = 0.0f;
					AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[3] = 1.0f;
					float atlasClosestRoadNormalLaneParameter = 0.0f;
					float atlasClosestRoadNormalLaneDistanceSquared = 0.0f;
					MAv4 AIVehiclePosition = AIVehicleAutoPtr->position();
					AI__Road__Class *lanePtr = atlas.closestRoadNormalLanePtr(AIVehiclePosition, atlasClosestRoadNormalLaneDirection, atlasClosestRoadNormalLaneParameter, atlasClosestRoadNormalLaneDistanceSquared, atlasClosestRoadNormalLanePosition);
					if (lanePtr != nullptr) {
						m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAddAIVehicle(AIVehicleAutoPtr, reinterpret_cast<AI__Road__NormalLane__Class *>(lanePtr), (AIExtremityEnum)(atlasClosestRoadNormalLaneDirection == 0), true, true);
					}
					AIVehicleAutoPtr->setFailedHijack();
					m_failedHijackTime = 5.0f;
					m_failedHijackPosition = AIVehicleAutoPtr->position();
					m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
				}
			}
			if (2.25e8f < AIVehicleAutoPtr->AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared()
				&& AIManagerCharacter.AIManagerCharacterCharacterAutoPtr().m_pPointer != nullptr) {
				CAutoPtr_ICharacter_int_ noCharacter;
				noCharacter.m_pPointer = nullptr;
				AIManagerCharacter.AIManagerCharacterCharacterAutoPtr().m_pPointer->TakeDamage(1.0f, nullptr, nullptr, false, noCharacter);
			}
			if (AIManagerCharacter.AIManagerCharacterCharacterAutoPtr().m_pPointer != nullptr) {
				if (AIManagerCharacter.AIManagerCharacterCharacterAutoPtr().m_pPointer->IsDead()) {
					AIVehicleAutoPtr->AIVehicleSetDriverIsDead();
				}
				else {
					AIVehicleAutoPtr->AIVehicleClearDriverIsDead();
				}
			}
			if (AIVehicleAutoPtr->AIVehicleDriverIsDead()) {
				continue;
			}
			if (!characterAutoPtr.m_pPointer->IsDriving()) {
				continue;
			}
			bool getOut = false;
			float speed = __builtin_fabsf(AIVehicleAutoPtr->speed());
			bool climbingAndSlow = false;
			if (AIVehicleAutoPtr->climbingCharacter().m_pPointer != nullptr && speed < 1.0f) {
				climbingAndSlow = true;
			}
			if (climbingAndSlow) {
				if (AIManagerCharacter.AIManagerCharacterTimeToGetOut() <= 0.0f) {
					getOut = true;
					AIVehicleAutoPtr->climbingCharacter();
				}
				else {
					AIManagerCharacter.AIManagerCharacterDecrementTimeToGetOut(0.33333334f);
				}
			}
			if (AIVehicleAutoPtr->weaponDischargedTowards() && speed < 1.0f) {
				getOut = true;
			}
			if (m_characterHoldingWeapon && AIManagerCharacter.AIManagerCharacterGoingToGetOut() && speed < 1.0f) {
				MAv4 AIVehiclePosition = AIVehicleAutoPtr->position();
				float difference[4];
				for (int lane = 0; lane < 4; lane++) {
					difference[lane] = vu0_sub(AP_F4(m_characterHoldingWeaponPosition.m_Vector)[lane], AP_F4(AIVehiclePosition.m_Vector)[lane]);
				}
				float distanceSquared = vu0_add(vu0_add(vu0_mul(difference[0], difference[0]), vu0_mul(difference[1], difference[1])), vu0_mul(difference[2], difference[2]));
				if (distanceSquared < 1600.0f && !(distanceSquared < 9.0f)) {
					float heading = AIVehicleAutoPtr->heading();
					float headingSin = vu0_sin(heading);
					float headingCos = vu0_cos(heading);
					float dot = vu0_add(vu0_add(vu0_mul(difference[0], headingSin), vu0_mul(difference[1], 0.0f)), vu0_mul(difference[2], headingCos));
					if (0.0f < dot) {
						getOut = true;
					}
				}
			}
			bool checkGetOut = AIVehicleAutoPtr->awayFromJourney();
			if (!checkGetOut) {
				checkGetOut = 2.5e7f < AIVehicleAutoPtr->AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared();
			}
			if (checkGetOut && AIManagerCharacter.AIManagerCharacterGoingToGetOut() && speed < 0.3f) {
				if (AIManagerCharacter.AIManagerCharacterTimeToGetOut() <= 0.0f) {
					getOut = true;
				}
				else {
					AIManagerCharacter.AIManagerCharacterDecrementTimeToGetOut(0.33333334f);
				}
			}
			if (getOut) {
				characterAutoPtr.m_pPointer->ExitVehicle(eChangeVehicle_OnOwnAccord);
				m_AICivilianCarManagerAutoPtr->AICivilianCarManagerRemoveAIVehicle(AIVehicleAutoPtr, m_AICivilianRoadMapAutoPtr);
			}
		}
		m_characterFilter = 0;
	}
	m_characterHoldingWeaponFilter = m_characterHoldingWeaponFilter + 1;
	if (0x27 < m_characterHoldingWeaponFilter) {
		m_characterHoldingWeapon = false;
		CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
		unsigned int characterRoleIndex = 0;
		do {
			fixed_vector_hamster__CAutoPtr_ICharacter_int__32_ri__fuz_container_failure_policy_ &characterManagerCharacterContainer = characterManager->GetCharacters((ECharacterRoles)characterRoleIndex);
			characterRoleIndex = characterRoleIndex + 1;
			if (characterManagerCharacterContainer.m_size != 0 && !m_characterHoldingWeapon) {
				size_t index = 0;
				do {
					ICharacter *character = characterManagerCharacterContainer.m_array[index].m_pPointer;
					if (character->IsCharacterHoldingWeapon()) {
						m_characterHoldingWeapon = true;
						m_characterHoldingWeaponPosition = static_cast<IMovingObject *>(characterManagerCharacterContainer.m_array[index].m_pPointer)->GetPosition();
					}
					index = index + 1;
				} while (index != characterManagerCharacterContainer.m_size && !m_characterHoldingWeapon);
			}
		} while (characterRoleIndex < 6 && !m_characterHoldingWeapon);
		m_characterHoldingWeaponFilter = 0;
	}
	m_malarkeyFilter = m_malarkeyFilter + 1;
	if (0x27 < m_malarkeyFilter) {
		m_malarkey = false;
		AP_F4(m_malarkeyPosition.m_Vector)[0] = 0.0f;
		AP_F4(m_malarkeyPosition.m_Vector)[1] = 0.0f;
		AP_F4(m_malarkeyPosition.m_Vector)[2] = 0.0f;
		AP_F4(m_malarkeyPosition.m_Vector)[3] = 1.0f;
		float smallestAICopCarAIToAIChaseTargetDirectionLengthSquared = BITCAST(float, 0x7f7fffffu);
		for (unsigned int theAIChaseManagerIndex = 0; theAIChaseManagerIndex < 3; theAIChaseManagerIndex++) {
			// PS2 re-reads the singleton on every iteration (asm 0x10a854)
			ICopCarAIManager *copCarAIManager = (ICopCarAIManager *)_7hamster_g_aSingletons[0x2a];
			AIChaseManagerClass *AIChaseManagerPtr = copCarAIManager->AIChaseManagerPtr(theAIChaseManagerIndex);
			if (AIChaseManagerPtr == nullptr) {
				continue;
			}
			unsigned int numberOfChaseCars = AIChaseManagerPtr->m_theChaseCarAIMap.m_list.m_allocator.m_size;
			for (unsigned int chasePursuerIndex = 0; chasePursuerIndex < numberOfChaseCars; chasePursuerIndex++) {
				CAutoPtr_AICopCarAIClass_int_ AICopCarAIAutoPtr = AIChaseManagerPtr->GetChaseCarAIPtr((uint32)chasePursuerIndex);
				if (AICopCarAIAutoPtr.m_pPointer == nullptr) {
					continue;
				}
				CAutoPtr_AIChaseTargetClass_int_ AIChaseTargetAutoPtr = AICopCarAIAutoPtr.m_pPointer->GetChaseTargetPtr();
				if (AIChaseTargetAutoPtr.m_pPointer == nullptr) {
					continue;
				}
				MAv4 pursuerPosition = AICopCarAIAutoPtr.m_pPointer->m_piPursuer.m_pPointer->GetPursuerPosition();
				MAv4 AICopCarAIPosition;
				// vadd.xyz vf1, vf0, vf2: 0 + p (turns -0.0 into +0.0)
				AP_F4(AICopCarAIPosition.m_Vector)[0] = vu0_add(0.0f, AP_F4(pursuerPosition.m_Vector)[0]);
				AP_F4(AICopCarAIPosition.m_Vector)[1] = vu0_add(0.0f, AP_F4(pursuerPosition.m_Vector)[1]);
				AP_F4(AICopCarAIPosition.m_Vector)[2] = vu0_add(0.0f, AP_F4(pursuerPosition.m_Vector)[2]);
				AP_F4(AICopCarAIPosition.m_Vector)[3] = 1.0f;
				MAv4 targetPosition = AIChaseTargetAutoPtr.m_pPointer->GetTargetPosition();
				float difference[3];
				for (int lane = 0; lane < 3; lane++) {
					difference[lane] = vu0_sub(AP_F4(targetPosition.m_Vector)[lane], AP_F4(AICopCarAIPosition.m_Vector)[lane]);
				}
				float distanceSquared = vu0_add(vu0_add(vu0_mul(difference[0], difference[0]), vu0_mul(difference[1], difference[1])), vu0_mul(difference[2], difference[2]));
				if (distanceSquared < smallestAICopCarAIToAIChaseTargetDirectionLengthSquared) {
					m_malarkeyPosition = AICopCarAIPosition;
					m_malarkey = true;
					smallestAICopCarAIToAIChaseTargetDirectionLengthSquared = distanceSquared;
				}
			}
		}
		m_malarkeyFilter = 0;
	}
}

// 0x10a9d0 AIVirtualVehicleDraw
void AIVirtualVehicleDraw(struct AIVehicleClass &AIVehicle, struct fuz__fixed_list_AIManagerCharacterClass__32__ri__fuz_container_failure_policy_ &characterList, struct CAutoPtr_IViewport_Draw_int_ viewportDrawAutoPtr, bool actuallyDraw) {
	AIVirtualVehicleClass *virtualVehicle = AIVehicle.GetVirtualVehiclePtr();
	if (virtualVehicle == nullptr) {
		return;
	}
	ePartSubType lights[10];
	int lightsArrayIndex = 0;
	if (virtualVehicle->m_bNightlightsOn != false) {
		lights[0] = PST_LHEADLIGHT;
		lights[1] = PST_RHEADLIGHT;
		lights[2] = PST_LSIDELIGHT;
		lights[3] = PST_RSIDELIGHT;
		lightsArrayIndex = 4;
	}
	if (virtualVehicle->m_bBrakeLightsOn != false) {
		lights[lightsArrayIndex] = PST_LBRAKELIGHT;
		lights[lightsArrayIndex + 1] = PST_RBRAKELIGHT;
		lightsArrayIndex = lightsArrayIndex + 2;
	}
	if (virtualVehicle->m_bLeftIndicatorOn != false) {
		lights[lightsArrayIndex] = PST_FLINDICATOR;
		lights[lightsArrayIndex + 1] = PST_BLINDICATOR;
		lightsArrayIndex = lightsArrayIndex + 2;
	}
	else if (virtualVehicle->m_bRightIndicatorOn != false) {
		lights[lightsArrayIndex] = PST_FRINDICATOR;
		lights[lightsArrayIndex + 1] = PST_BRINDICATOR;
		lightsArrayIndex = lightsArrayIndex + 2;
	}
	lights[lightsArrayIndex] = PST_INVALID;

	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[0x25];
	// asm 0x10aaf0: the frame difference is converted as unsigned
	MAreal ratio = ((float)(uint32_t)(gameTime->m_nGameFrame - virtualVehicle->m_ui32StepGameFrame) + gameTime->m_fStepFraction)
		* AIVehicle.m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
	if (1.0f < ratio) {
		ratio = 1.0f;
	}
	MAm4 oldTransformationMatrix = virtualVehicle->m_mam4OldTransformationMatrix;
	MAm4 newTransformationMatrix = virtualVehicle->m_mam4NewTransformationMatrix;
	MAm4 lerpedTransformationMatrix = LinearInterpolate(oldTransformationMatrix, newTransformationMatrix, ratio, 1, 2);
	virtualVehicle->m_mam4CurrentTransformationMatrix = lerpedTransformationMatrix;
	if (actuallyDraw) {
		VirtualVehicle__draw(viewportDrawAutoPtr, lerpedTransformationMatrix, virtualVehicle->m_piVehicleSpecification,
			virtualVehicle->m_i32Tint, lights, 0, nullptr);
	}
	eVehicleType vehicleClass = ((CVehicleSpecification *)virtualVehicle->m_piVehicleSpecification.m_pPointer)->GetVehicleClass();
	bool isBike = vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
	if (!(isBike && virtualVehicle->m_bDriver != false)) {
		return;
	}
	ECharacterType characterType = (ECharacterType)0x1d;
	bool driverFound = false;
	for (fixed_list_node_pointers *node = characterList.m_end.next; node != &characterList.m_end; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (character.GetAIVehicleAutoPtr().m_pPointer == &AIVehicle) {
			characterType = character.m_VirtualCharacter.m_eCharacterType;
			driverFound = true;
		}
	}
	if (!driverFound) {
		return;
	}
	MAv4 offset;
	GetSeatedOffset(virtualVehicle->m_piVehicleSpecification, lerpedTransformationMatrix, EVehicleDoor_FrontLeft, offset);
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[0] = AP_F4(offset.m_Vector)[0];
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[1] = AP_F4(offset.m_Vector)[1];
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[2] = AP_F4(offset.m_Vector)[2];
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[3] = AP_F4(offset.m_Vector)[3];
	ECheapAnim cheapAnim = ECheapAnim_None;
	long driveType = virtualVehicle->m_piVehicleSpecification.m_pPointer->GetDriveType();
	if (driveType == 0xc) {
		cheapAnim = ECheapAnim_Bike_MCross;
	}
	else if (driveType == 6) {
		cheapAnim = ECheapAnim_Bike_Sports;
	}
	else if (driveType == 0xd) {
		cheapAnim = ECheapAnim_Bike_Chopper;
	}
	CCharacterRendering::Static_VeryCheapDraw(viewportDrawAutoPtr, lerpedTransformationMatrix, characterType,
		cheapAnim, virtualVehicle->m_i32Tint, 1.0f);
}

// 0x10ad48 AIManagerClass::draw
void AIManagerClass::draw(struct CAutoPtr_IViewport_Draw_int_ viewportDrawAutoPtr) {
	using DrawNode = fixed_list_node_AIManagerVirtualVehicleDrawOrderClass_;
	AIManagerVirtualVehicleDrawOrderList.clear();
	GameCamera *gameCamera = GameCamera::GetInstance();
	if (gameCamera == nullptr) {
		return;
	}
	MAm4 gameCameraMatrix = gameCamera->GetCameraMatrix();
	for (unsigned int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleTypeIndex].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			if (aiVehicle.vehicleAutoPtr__c().m_pPointer != nullptr) {
				continue;
			}
			MAv4 vehiclePosition = aiVehicle.position();
			float radius = aiVehicle.residentAreaDependantRadius();
			float *camForward = AP_F4(gameCameraMatrix.m_Matrix.col[2]);
			float *camPosition = AP_F4(gameCameraMatrix.m_Matrix.col[3]);
			float dx = AP_F4(vehiclePosition.m_Vector)[0] - camPosition[0];
			float dy = AP_F4(vehiclePosition.m_Vector)[1] - camPosition[1];
			float dz = AP_F4(vehiclePosition.m_Vector)[2] - camPosition[2];
			float dw = AP_F4(vehiclePosition.m_Vector)[3] - camPosition[3];
			float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
			auto &drawList = AIManagerVirtualVehicleDrawOrderList;
			if (!(drawList.m_allocator.m_size < 0x80)) {
				continue;
			}
			fixed_list_node_pointers *insertBefore = drawList.m_end.next;
			while (insertBefore != &drawList.m_end) {
				if (reinterpret_cast<DrawNode *>(insertBefore)->value.m_gameCameraToVehicleDistanceSquared < distanceSquared) {
					break;
				}
				insertBefore = insertBefore->next;
			}
			bool actuallyDraw = false;
			if (0.0f < (0.0f - camForward[0]) * dx + (0.0f - camForward[1]) * dy + (0.0f - camForward[2]) * dz
					+ ((1.0f - camForward[3]) - 1.0f) * dw
				|| distanceSquared < radius * radius) {
				actuallyDraw = true;
			}
			fixed_list_node_pointers *newNode = drawList.m_allocator.m_next_free;
			DrawNode *newDrawNode = reinterpret_cast<DrawNode *>(newNode);
			newDrawNode->value.m_vehiclePtr = &aiVehicle;
			newDrawNode->value.m_gameCameraToVehicleDistanceSquared = distanceSquared;
			newDrawNode->value.m_actuallyDraw = actuallyDraw;
			if (drawList.m_allocator.m_num_freed == 0) {
				drawList.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(newDrawNode + 1);
			}
			else {
				drawList.m_allocator.m_num_freed = drawList.m_allocator.m_num_freed - 1;
				drawList.m_allocator.m_next_free = newNode->prev;
			}
			drawList.m_allocator.m_size = drawList.m_allocator.m_size + 1;
			fixed_list_node_pointers *before = insertBefore->prev;
			newNode->next = insertBefore;
			newNode->prev = before;
			insertBefore->prev = newNode;
			before->next = newNode;
		}
	}
	CAutoPtr_IViewport_int_ viewportAutoPtr;
	viewportAutoPtr.m_pPointer = viewportDrawAutoPtr.m_pPointer;
	VirtualVehicle__BeginDrawingVVs(viewportAutoPtr);
	for (fixed_list_node_pointers *node = AIManagerVirtualVehicleDrawOrderList.m_end.next; node != &AIManagerVirtualVehicleDrawOrderList.m_end; node = node->next) {
		DrawNode *drawNode = reinterpret_cast<DrawNode *>(node);
		AIVirtualVehicleDraw(*drawNode->value.m_vehiclePtr, m_AIManagerCharacterList, viewportDrawAutoPtr, drawNode->value.m_actuallyDraw);
	}
	VirtualVehicle__EndDrawingVVs();
}

// 0x10b038 AIManagerClass::maximisePopulationOfAIVehicles
void AIManagerClass::maximisePopulationOfAIVehicles(VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorDriving, VehicleSpecificationAutoPtrVectorClass &vehicleSpecificationAutoPtrVectorParked) {
	// locals in the PS2 build (incl. inlined callees):
	// bool didNotPingDueToNoVehicles;
	// unsigned int AIManagerAttractorTypeIndex;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct CAutoPtr_SpoolCentre_int_ primarySpoolCentreAutoPtr;
	// struct MAv2 spoolCentrePositionMAv2;
	// struct MAv3 spoolCentrePositionMAv3;
	// unsigned int previousAttractorPtrArrayIndex;
	// uint128_t t1;
	// uint128_t t2;
	// struct Search search;
	// struct attractor__ArrayInserter_SAttractorAntiParking_ attractorInserter;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// struct attractor__ArrayInserter_SAttractorParkedVehicle_ attractorInserter;
	// struct SAttractorParkedVehicle **array;
	// unsigned int attractorPtrIndex;
	// bool newAttractor;
	// unsigned int previousAttractorPtrIndex;
	// struct fixed_node_const_SAttractorParkedVehicle___fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_const_SAttractorParkedVehicle___fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// unsigned int vehicleTypeIndex;
	// unsigned int numberToPing;
	// VehicleSpecificationAutoPtrVectorClass attractorVehicleSpecificationAutoPtrVector;
	// bool possibleToPing;
	// unsigned int failedAttemptCount;
	// unsigned int attractorVehicleSpecificationAutoPtrIndex;
	// size_t size;
	// struct vehicleSpecificationWithWeight *vehicleSpecificationAutoPtrVectorIterator;
	// size_t index;
	// struct vehicleSpecificationWithWeight &val;
	// struct vehicleSpecificationWithWeight &from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_const_SAttractorParkedVehicle___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIManagerAttractorPtrListIterator;
	// struct MAv4 attractorDirectionUnit;
	// bool typesToConciderArray[4];
	// struct fixed_list_iterator_fuz__fixed_node_allocator_const_SAttractorParkedVehicle___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// unsigned int __n;
	// struct fixed_list_node_pointers *ptrs;
	// struct AIVector3FloatClass normalDirectionUnit;
	// struct AIVector3FloatClass binormalDirectionUnit;
	// float x;
	// float thisLength;
	// MAreal result;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// unsigned int numberOfTypeAIVehicles;
	// unsigned int maximumNumberOfTypeAIVehicles;
	// unsigned int pingLocationNoGoodCount;
	// bool rareSelected;
	// int32 index;
	// struct MAv4 position;
	// struct MAv4 tangentDirectionUnit;
	// struct MAv4 normalDirectionUnit;
	// struct MAv4 binormalDirectionUnit;
	// bool gotLocation;
	// struct AI__Road__Class *roadPtr;
	// AIDirectionEnum laneAIDirection;
	// struct AI__Road__Lane__Class *roadLanePtr;
	// struct AI__Road__NormalLane__Class *roadNormalLanePtr;
	// struct AI__Road__PavementLane__Class *roadPavementLanePtr;
	// struct AI__Road__Class *roadParkingLanePtr;
	// float parameter;
	// MAreal randomSelecta;
	// struct MAv2 roadLaneOffsetPosition;
	// struct MAv4 AILanePosition;
	// struct MAv4 AIRoadTangentDirectionUnit;
	// struct MAv4 AIRoadNormalDirectionUnit;
	// struct MAv4 AIRoadBinormalDirectionUnit;
	// bool antiParkingAttractorCollisionAvoided;
	// MAreal dummy;
	// uint32 antiParkingAttracterIndex;
	// MAreal minimumDistance;
	// MAreal minimumDistanceSquared;
	// bool notTooClose;
	// MAreal tooCloseDistanceSquared;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ vehicleIterator;
	// bool typesToConsiderArray[4];
	// struct AIVector3FloatClass v3Position;
	// struct AIVector3FloatClass v3TangentDirectionUnit;
	// struct AIVector3FloatClass v3NormalDirectionUnit;
	// struct AIVector3FloatClass v3BinormalDirectionUnit;
	// struct MAv4 locationPosition;
	// struct MAv4 locationTangentDirectionUnit;
	// struct MAv4 locationNormalDirectionUnit;
	// struct MAv4 locationBinormalDirectionUnit;
	// float initialSpeed;
	// float movingObjectManagerLocationOccupiedTime;
	// float AILaneAICurveLength;
	// float minimumParameter;
	// float parameterRange;
	// Enum__6_12975 AILaneAICurveAISplineCurvature;
	// MAreal s;
	// struct MAv4 result;
	// bool tooClose;
	// uint32 numCopChasers;
	// uint32 numGoonChasers;
	// uint32 numMissionChasers;
	// uint32 uiIncludeCategories;
	// tVSCTEntry *pVSCT;
	// ECharacterType characterType;
	using AttractorNode = fixed_node_const_SAttractorParkedVehicle___fuz__fixed_list_node_pointers_;
	using VehicleNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
	AIMAnagerNumberOfNewAttractorPtrs = 0;
	for (unsigned int attractorTypeIndex = 0; attractorTypeIndex < 7; attractorTypeIndex++) {
		// inlined fixed_list::clear(): pop_back m_size times (elements are plain pointers)
		auto &attractorList = AIManagerAttractorPtrListArray[attractorTypeIndex];
		for (size_t s = attractorList.m_allocator.m_size; s != 0; s--) {
			fixed_list_node_pointers *p = attractorList.m_end.prev;
			fixed_list_node_pointers *new_back = p->prev;
			p->prev = attractorList.m_allocator.m_next_free;
			attractorList.m_allocator.m_next_free = p;
			attractorList.m_allocator.m_num_freed = attractorList.m_allocator.m_num_freed + 1;
			attractorList.m_allocator.m_size = attractorList.m_allocator.m_size - 1;
			new_back->next = &attractorList.m_end;
			attractorList.m_end.prev = new_back;
		}
	}
	if (m_residentAreaChangedEvent && vehicleSpecificationAutoPtrVectorDriving.m_size != 0) {
		CAutoPtr_SpoolCentre_int_ primarySpoolCentreAutoPtr = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
		if (primarySpoolCentreAutoPtr.m_pPointer != nullptr) {
			MAv2 spoolCentrePositionMAv2 = primarySpoolCentreAutoPtr.m_pPointer->GetSpoolCentre();
			MAv4 spoolCentrePositionMAv3;
			AP_F4(spoolCentrePositionMAv3.m_Vector)[0] = spoolCentrePositionMAv2.m_Vector.v[0];
			AP_F4(spoolCentrePositionMAv3.m_Vector)[1] = 0.0f;
			AP_F4(spoolCentrePositionMAv3.m_Vector)[2] = spoolCentrePositionMAv2.m_Vector.v[1];
			AP_F4(spoolCentrePositionMAv3.m_Vector)[3] = 0.0f;
			// anti-parking attractors around the spool centre
			Search search;
			AP_F4(search.m_where.m_Vector)[0] = AP_F4(spoolCentrePositionMAv3.m_Vector)[0];
			AP_F4(search.m_where.m_Vector)[1] = 0.0f;
			AP_F4(search.m_where.m_Vector)[2] = AP_F4(spoolCentrePositionMAv3.m_Vector)[2];
			AP_F4(search.m_where.m_Vector)[3] = 1.0f;
			search.m_type = (EAttractorType)2;
			search.m_radius = 200.0f;
			search.m_search_static_structures = true;
			search.m_search_runtime_structures = false;
			{
				// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
				alignas(attractor__ArrayInserter_SAttractorAntiParking_) unsigned char attractorInserterStorage[sizeof(attractor__ArrayInserter_SAttractorAntiParking_)];
				attractor__ArrayInserter_SAttractorAntiParking_ &attractorInserter = *new (attractorInserterStorage) attractor__ArrayInserter_SAttractorAntiParking_();
				attractorInserter.m_array = antiParkingAttractorPtrArray;
				attractorInserter.m_num_elements = 0;
				attractorInserter.m_max_elements = 0x40;
				AIManagerAlwaysTrueAccessor accessor(attractorInserter);
				((AttractorManager *)_7hamster_g_aSingletons[0x30])->FindAttractors(search, accessor);
				numberOfAntiParkingAttractors = attractorInserter.m_num_elements;
			}
			unsigned int previousAttractorPtrArrayIndex;
			if (AIManagerCurrentAttractorPtrArrayIndex == 0) {
				AIManagerCurrentAttractorPtrArrayIndex = 1;
				previousAttractorPtrArrayIndex = 0;
			}
			else {
				AIManagerCurrentAttractorPtrArrayIndex = 0;
				previousAttractorPtrArrayIndex = 1;
			}
			// parked vehicle attractors around the spool centre
			AP_F4(search.m_where.m_Vector)[0] = AP_F4(spoolCentrePositionMAv3.m_Vector)[0];
			AP_F4(search.m_where.m_Vector)[1] = 0.0f;
			AP_F4(search.m_where.m_Vector)[2] = AP_F4(spoolCentrePositionMAv3.m_Vector)[2];
			AP_F4(search.m_where.m_Vector)[3] = 1.0f;
			search.m_type = (EAttractorType)1;
			search.m_radius = 160.0f;
			search.m_search_static_structures = true;
			search.m_search_runtime_structures = false;
			unsigned int numberOfAttractorPtrs;
			{
				// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
				alignas(attractor__ArrayInserter_SAttractorParkedVehicle_) unsigned char attractorInserterStorage[sizeof(attractor__ArrayInserter_SAttractorParkedVehicle_)];
				attractor__ArrayInserter_SAttractorParkedVehicle_ &attractorInserter = *new (attractorInserterStorage) attractor__ArrayInserter_SAttractorParkedVehicle_();
				attractorInserter.m_array = AIManagerAttractorPtrArray[AIManagerCurrentAttractorPtrArrayIndex];
				attractorInserter.m_num_elements = 0;
				attractorInserter.m_max_elements = 0x40;
				AIManagerAlwaysTrueAccessor accessor(attractorInserter);
				((AttractorManager *)_7hamster_g_aSingletons[0x30])->FindAttractors(search, accessor);
				numberOfAttractorPtrs = attractorInserter.m_num_elements;
			}
			AIManagerNumberOfAttractorPtrs[AIManagerCurrentAttractorPtrArrayIndex] = numberOfAttractorPtrs;
			if (numberOfAttractorPtrs != 0) {
				unsigned int attractorPtrIndex = 0;
				do {
					SAttractorParkedVehicle *attractorPtr = AIManagerAttractorPtrArray[AIManagerCurrentAttractorPtrArrayIndex][attractorPtrIndex];
					attractorPtrIndex = attractorPtrIndex + 1;
					bool newAttractor = true;
					unsigned int numberOfPreviousAttractorPtrs = AIManagerNumberOfAttractorPtrs[previousAttractorPtrArrayIndex];
					if (numberOfPreviousAttractorPtrs != 0) {
						unsigned int previousAttractorPtrIndex = 0;
						do {
							if (attractorPtr == AIManagerAttractorPtrArray[previousAttractorPtrArrayIndex][previousAttractorPtrIndex]) {
								newAttractor = false;
							}
							previousAttractorPtrIndex = previousAttractorPtrIndex + 1;
						} while (previousAttractorPtrIndex < numberOfPreviousAttractorPtrs && newAttractor);
					}
					if (newAttractor) {
						unsigned int newIndex = AIMAnagerNumberOfNewAttractorPtrs;
						AIMAnagerNumberOfNewAttractorPtrs = newIndex + 1;
						AIManagerNewAttractorPtrArray[newIndex] = attractorPtr;
						EAttractorSubType subType = attractorPtr->m_base.GetSubType();
						unsigned int attractorTypeIndex = 0;
						while (attractorTypeIndex < 7 && subType != AIManagerAttractorTypeArray[attractorTypeIndex]) {
							attractorTypeIndex = attractorTypeIndex + 1;
						}
						if (attractorTypeIndex < 7 && AIManagerAttractorPtrListArray[attractorTypeIndex].m_allocator.m_size < 0x20) {
							// inlined fixed_list::push_back
							auto &attractorList = AIManagerAttractorPtrListArray[attractorTypeIndex];
							fixed_list_node_pointers *newNode = attractorList.m_allocator.m_next_free;
							AttractorNode *newAttractorNode = static_cast<AttractorNode *>(newNode);
							if (attractorList.m_allocator.m_num_freed == 0) {
								newAttractorNode->value = attractorPtr;
								attractorList.m_allocator.m_next_free = newAttractorNode + 1;
							}
							else {
								newAttractorNode->value = attractorPtr;
								attractorList.m_allocator.m_next_free = newNode->prev;
								attractorList.m_allocator.m_num_freed = attractorList.m_allocator.m_num_freed - 1;
							}
							attractorList.m_allocator.m_size = attractorList.m_allocator.m_size + 1;
							newNode->prev = attractorList.m_end.prev;
							newNode->next = &attractorList.m_end;
							attractorList.m_end.prev->next = newNode;
							attractorList.m_end.prev = newNode;
						}
					}
				} while (attractorPtrIndex < AIManagerNumberOfAttractorPtrs[AIManagerCurrentAttractorPtrArrayIndex]);
			}
		}
		m_residentAreaChangedEvent = false;
	}
	if (m_allowVehiclePingArray[1]) {
		VehicleSpecificationAutoPtrVectorClass &attractorVehicleSpecificationAutoPtrVector = AIManagerClass__maximisePopulationOfAIVehicles__attractorVehicleSpecificationAutoPtrVector;
		for (unsigned int AIManagerAttractorTypeIndex = 0; AIManagerAttractorTypeIndex < 7; AIManagerAttractorTypeIndex++) {
			unsigned int vehicleTypeIndex = AIManagerAttractorTypeIndex + 2;
			auto &attractorList = AIManagerAttractorPtrListArray[AIManagerAttractorTypeIndex];
			unsigned int numberOfAttractors = attractorList.m_allocator.m_size;
			if (numberOfAttractors == 0) {
				continue;
			}
			unsigned int numberToPing = 0x10 - AIManagerNumberOfAIVehicles((Enum)vehicleTypeIndex);
			if (numberOfAttractors < numberToPing) {
				numberToPing = numberOfAttractors;
			}
			if (AIManagerClass__maximisePopulationOfAIVehicles__attractorVehicleSpecificationAutoPtrVector__guard == 0) {
				AIManagerClass__maximisePopulationOfAIVehicles__attractorVehicleSpecificationAutoPtrVector__guard = 1;
				attractorVehicleSpecificationAutoPtrVector.m_size = 0;
				atexit(__tcf_0);
			}
			// inlined fixed_vector::clear() (trivial elements)
			attractorVehicleSpecificationAutoPtrVector.m_size = 0;
			for (size_t index = 0; index != vehicleSpecificationAutoPtrVectorDriving.m_size; index++) {
				vehicleSpecificationWithWeight &val = vehicleSpecificationAutoPtrVectorDriving.m_array[index];
				int vehicleClass = (int)val.m_pVehicleSpec.m_pPointer->GetDriveType();
				EAttractorSubType vehicleAttractorType = AIManagerVehicleClassTypeAttractorTypeArray[vehicleClass];
				if (vehicleAttractorType != AIManagerAttractorTypeArray[AIManagerAttractorTypeIndex] || !(0.0f < val.m_rWeight)) {
					continue;
				}
				if (vehicleAttractorType == (EAttractorSubType)0x65) {
					CVSCTManager *VSCTManager = (CVSCTManager *)_7hamster_g_aSingletons[0xc3];
					tVSCTEntry *VSCTEntry = VSCTManager->GetVSCTEntry(val.m_pVehicleSpec.m_pPointer->GetVehicleType());
					if (VSCTEntry == nullptr || (VSCTEntry->vehicleFlags & 0x10) != 0) {
						continue;
					}
				}
				attractorVehicleSpecificationAutoPtrVector.m_array[attractorVehicleSpecificationAutoPtrVector.m_size] = val;
				attractorVehicleSpecificationAutoPtrVector.m_size = attractorVehicleSpecificationAutoPtrVector.m_size + 1;
			}
			unsigned int failedAttemptCount = 0;
			size_t attractorVehicleSpecificationAutoPtrIndex = 0;
			bool possibleToPing = attractorVehicleSpecificationAutoPtrVector.m_size != 0;
			if (numberToPing == 0 || !possibleToPing || attractorList.m_allocator.m_size == 0) {
				continue;
			}
			do {
				fixed_list_node_pointers *attractorNode = attractorList.m_end.next;
				unsigned int attractorIndex = (unsigned int)AIManagerRandomInt32(m_hamsterRandom) % attractorList.m_allocator.m_size;
				for (unsigned int n = attractorIndex; n != 0; n--) {
					attractorNode = attractorNode->next;
				}
				IVehicleSpecification *vehicleSpecification = attractorVehicleSpecificationAutoPtrVector.m_array[attractorVehicleSpecificationAutoPtrIndex].m_pVehicleSpec.m_pPointer;
				attractorVehicleSpecificationAutoPtrIndex = attractorVehicleSpecificationAutoPtrIndex + 1;
				if (attractorVehicleSpecificationAutoPtrIndex == attractorVehicleSpecificationAutoPtrVector.m_size) {
					attractorVehicleSpecificationAutoPtrIndex = 0;
				}
				SAttractorParkedVehicle *attractorPtr = static_cast<AttractorNode *>(attractorNode)->value;
				MAv4 attractorPosition = attractorPtr->m_base.GetPosition();
				float restHeight = vehicleSpecification->GetRestHeight(true);
				bool flip = AIManagerRandomInt32(m_hamsterRandom) < 0;
				MAv4 position;
				AP_F4(position.m_Vector)[0] = vu0_add(AP_F4(attractorPosition.m_Vector)[0], 0.0f);
				AP_F4(position.m_Vector)[1] = vu0_add(AP_F4(attractorPosition.m_Vector)[1], restHeight);
				AP_F4(position.m_Vector)[2] = vu0_add(AP_F4(attractorPosition.m_Vector)[2], 0.0f);
				AP_F4(position.m_Vector)[3] = vu0_add(AP_F4(attractorPosition.m_Vector)[3], 0.0f);
				MAv4 direction = attractorPtr->m_direction.GetDirection();
				float attractorDirection[4];
				if (flip) {
					attractorDirection[0] = vu0_sub(0.0f, AP_F4(direction.m_Vector)[0]);
					attractorDirection[1] = vu0_sub(0.0f, AP_F4(direction.m_Vector)[1]);
					attractorDirection[2] = vu0_sub(0.0f, AP_F4(direction.m_Vector)[2]);
					attractorDirection[3] = vu0_sub(vu0_sub(1.0f, AP_F4(direction.m_Vector)[3]), 1.0f);
				}
				else {
					for (int lane = 0; lane < 4; lane++) {
						attractorDirection[lane] = AP_F4(direction.m_Vector)[lane];
					}
				}
				MAv4 attractorDirectionUnit;
				AIManagerNormalise4(attractorDirection, AP_F4(attractorDirectionUnit.m_Vector));
				if (AP_F4(attractorDirectionUnit.m_Vector)[0] == 0.0f && AP_F4(attractorDirectionUnit.m_Vector)[2] == 0.0f) {
					AP_F4(attractorDirectionUnit.m_Vector)[0] = 0.0f;
					AP_F4(attractorDirectionUnit.m_Vector)[1] = 0.0f;
					AP_F4(attractorDirectionUnit.m_Vector)[2] = 1.0f;
					AP_F4(attractorDirectionUnit.m_Vector)[3] = 0.0f;
				}
				bool typesToConciderArray[4] = {true, true, true, true};
				if (((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->locationOccupied(position, attractorDirectionUnit, 0.0f, 0.2f, 1.0f, 2.0f, typesToConciderArray)) {
					failedAttemptCount = failedAttemptCount + 1;
				}
				else {
					const float *adu = AP_F4(attractorDirectionUnit.m_Vector);
					AIVector3FloatClass x;
					x.m_x = adu[2];
					x.m_y = 0.0f;
					x.m_z = -adu[0];
					AIVector3FloatClass normalDirectionUnit;
					float thisLength = x.length();
					if (thisLength == 0.0f) {
						normalDirectionUnit.m_x = 0.0f;
						normalDirectionUnit.m_y = 0.0f;
						normalDirectionUnit.m_z = 0.0f;
					}
					else {
						float result = 1.0f / thisLength;
						normalDirectionUnit.m_x = x.m_x * result;
						normalDirectionUnit.m_y = x.m_y * result;
						normalDirectionUnit.m_z = x.m_z * result;
					}
					AIVector3FloatClass y;
					y.m_x = -adu[1] * adu[0];
					y.m_y = adu[0] * adu[0] + adu[2] * adu[2];
					y.m_z = -adu[2] * adu[1];
					AIVector3FloatClass binormalDirectionUnit;
					thisLength = y.length();
					if (thisLength == 0.0f) {
						binormalDirectionUnit.m_x = 0.0f;
						binormalDirectionUnit.m_y = 0.0f;
						binormalDirectionUnit.m_z = 0.0f;
					}
					else {
						float result = 1.0f / thisLength;
						binormalDirectionUnit.m_x = y.m_x * result;
						binormalDirectionUnit.m_y = y.m_y * result;
						binormalDirectionUnit.m_z = y.m_z * result;
					}
					int AIVehicleRandomSeed = AIManagerRandomInt32(m_hamsterRandom);
					int tint = AIManagerRandomInt32(m_hamsterRandom);
					AIVector3FloatClass v3Position;
					v3Position.m_x = AP_F4(position.m_Vector)[0];
					v3Position.m_y = AP_F4(position.m_Vector)[1];
					v3Position.m_z = AP_F4(position.m_Vector)[2];
					AIVector3FloatClass v3TangentDirectionUnit;
					v3TangentDirectionUnit.m_x = adu[0];
					v3TangentDirectionUnit.m_y = adu[1];
					v3TangentDirectionUnit.m_z = adu[2];
					CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr;
					vehicleSpecificationAutoPtr.m_pPointer = vehicleSpecification;
					if (AIManagerParkedCivilianPingInReal(AIVehicleRandomSeed, v3Position, v3TangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, vehicleSpecificationAutoPtr, (Enum)vehicleTypeIndex, tint, true)) {
						numberToPing = numberToPing - 1;
						VirtualiseAIVehicle(&static_cast<VehicleNode *>(m_AIVehicleList[vehicleTypeIndex].m_end.prev)->value);
					}
					else {
						possibleToPing = false;
					}
				}
				// inlined fixed_list::erase(attractorNode)
				fixed_list_node_pointers *prev = attractorNode->prev;
				fixed_list_node_pointers *next = attractorNode->next;
				prev->next = next;
				next->prev = prev;
				attractorNode->prev = attractorList.m_allocator.m_next_free;
				attractorList.m_allocator.m_next_free = attractorNode;
				attractorList.m_allocator.m_num_freed = attractorList.m_allocator.m_num_freed + 1;
				attractorList.m_allocator.m_size = attractorList.m_allocator.m_size - 1;
			} while (numberToPing != 0 && possibleToPing && failedAttemptCount < 8 && attractorList.m_allocator.m_size != 0);
		}
	}
	bool didNotPingDueToNoVehicles = false;
	unsigned int vehicleTypeIndex = 0;
	do {
		unsigned int numberOfTypeAIVehicles = AIManagerNumberOfAIVehicles((Enum)vehicleTypeIndex);
		unsigned int maximumNumberOfTypeAIVehicles = m_maximumNumberOfTypeAIVehiclesArray[vehicleTypeIndex];
		if (!(numberOfTypeAIVehicles < maximumNumberOfTypeAIVehicles)) {
			vehicleTypeIndex = vehicleTypeIndex + 1;
			continue;
		}
		if (vehicleTypeIndex == 1) {
			// parked civilian vehicles on parking lanes
			if (!m_allowVehiclePingArray[1]) {
				vehicleTypeIndex = vehicleTypeIndex + 1;
				continue;
			}
			bool possibleToPing = true;
			unsigned int pingLocationNoGoodCount = 0;
			MAreal totalLength = m_AICivilianRoadMapAutoPtr->totalLengthOfPingRanges((AICivilianRoadMapAIPingTypeEnum)0);
			unsigned int numberOfAttempts = (unsigned int)((int)(totalLength * totalLength) / 0x140);
			if (numberOfAttempts == 0) {
				vehicleTypeIndex = vehicleTypeIndex + 1;
				continue;
			}
			do {
				size_t size = vehicleSpecificationAutoPtrVectorParked.m_size;
				if (size < 2) {
					possibleToPing = false;
				}
				else {
					bool rareSelected = false;
					int32 index = AIManagerSelectVehicleSpecification(vehicleSpecificationAutoPtrVectorParked, m_pTheRareVehicle == nullptr, rareSelected, m_hamsterRandom);
					IVehicleSpecification *vehicleSpecification = vehicleSpecificationAutoPtrVectorParked.m_array[index].m_pVehicleSpec.m_pPointer;
					MAv4 position;
					AIManagerSetV4(position, 0.0f, 0.0f, 0.0f, 0.0f);
					MAv4 tangentDirectionUnit;
					MAv4 normalDirectionUnit;
					MAv4 binormalDirectionUnit;
					AIManagerSetV4(tangentDirectionUnit, 0.0f, 0.0f, 1.0f, 0.0f);
					AIManagerSetV4(normalDirectionUnit, 1.0f, 0.0f, 0.0f, 0.0f);
					AIManagerSetV4(binormalDirectionUnit, 0.0f, 1.0f, 0.0f, 0.0f);
					bool gotLocation = false;
					AI__Road__Class *roadPtr = nullptr;
					AI__Road__Lane__Class *roadLanePtr = nullptr;
					AI__Road__NormalLane__Class *roadNormalLanePtr = nullptr;
					AI__Road__PavementLane__Class *roadPavementLanePtr = nullptr;
					AI__Road__Class *roadParkingLanePtr = nullptr;
					AIDirectionEnum laneAIDirection = AIDirectionNumberOf;
					float parameter = 0.5f;
					if (AIManagerGenerateDiscPingLocation((AICivilianRoadMapAIPingTypeEnum)0, (AICivilianRoadMapLaneEnum)2, roadPtr, roadLanePtr, roadNormalLanePtr, roadPavementLanePtr, roadParkingLanePtr, laneAIDirection, parameter, &m_hamsterRandom)
						&& roadPtr->reciprocalLength() * 10.0f < parameter
						&& roadPtr->reciprocalLength() * 10.0f < 1.0f - parameter) {
						MAv2 offsetPosition = roadLanePtr->offsetPosition();
						AI__Road__Class *laneRoadPtr = roadLanePtr->roadPtr();
						MAv4 lanePosition = roadLanePtr->position(parameter);
						position = lanePosition;
						MAv4 AIRoadTangentDirectionUnit = tangentDirectionUnit;
						MAv4 AIRoadNormalDirectionUnit = normalDirectionUnit;
						MAv4 AIRoadBinormalDirectionUnit = binormalDirectionUnit;
						laneRoadPtr->coordinateFrame(parameter, AIRoadTangentDirectionUnit, AIRoadNormalDirectionUnit, AIRoadBinormalDirectionUnit);
						AIManagerNormaliseV4(AIRoadNormalDirectionUnit);
						AIManagerNormaliseV4(AIRoadBinormalDirectionUnit);
						eVehicleType vehicleClass = static_cast<CVehicleSpecification *>(vehicleSpecification)->GetVehicleClass();
						bool isBike = false;
						if (vehicleClass == (eVehicleType)3 || vehicleClass == (eVehicleType)9 || vehicleClass == (eVehicleType)10) {
							isBike = true;
						}
						if (isBike) {
							// bikes park 1.1m towards the kerb
							for (int lane = 0; lane < 4; lane++) {
								float offset = vu0_mul(AP_F4(AIRoadNormalDirectionUnit.m_Vector)[lane], 1.1f);
								if (0.0f < offsetPosition.m_Vector.v[0]) {
									AP_F4(position.m_Vector)[lane] = vu0_add(AP_F4(lanePosition.m_Vector)[lane], offset);
								}
								else {
									AP_F4(position.m_Vector)[lane] = vu0_sub(AP_F4(lanePosition.m_Vector)[lane], offset);
								}
							}
						}
						bool clearOfAntiParking = true;
						for (unsigned int antiParkingIndex = 0; antiParkingIndex < numberOfAntiParkingAttractors; antiParkingIndex++) {
							MAv4 antiParkingPosition = antiParkingAttractorPtrArray[antiParkingIndex]->m_base.GetPosition();
							float distanceSquared = AIManagerDistanceSquared4(antiParkingPosition, position);
							float radius = vehicleSpecification->m_BoundingRadius + 4.0f;
							if (distanceSquared < radius * radius) {
								clearOfAntiParking = false;
								break;
							}
						}
						if (clearOfAntiParking) {
							bool flip;
							if (laneRoadPtr->m_normalLaneArraySizeArray[0] == 0) {
								// no lanes "with": flip when there are lanes "against", else by kerb side
								flip = laneRoadPtr->m_normalLaneArraySizeArray[1] != 0 || 0.0f < offsetPosition.m_Vector.v[0];
							}
							else if (laneRoadPtr->m_normalLaneArraySizeArray[1] == 0) {
								flip = false;
							}
							else {
								flip = 0.0f < offsetPosition.m_Vector.v[0];
							}
							if (flip) {
								AIManagerNegateV4(tangentDirectionUnit, AIRoadTangentDirectionUnit);
								AIManagerNegateV4(normalDirectionUnit, AIRoadNormalDirectionUnit);
							}
							else {
								tangentDirectionUnit = AIRoadTangentDirectionUnit;
								normalDirectionUnit = AIRoadNormalDirectionUnit;
							}
							binormalDirectionUnit = AIRoadBinormalDirectionUnit;
							gotLocation = true;
						}
					}
					if (!gotLocation) {
						pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
					}
					else {
						bool clearOfParkedVehicles = true;
						float density = m_recprocalVehicleDensityArray[1];
						float minimumDistanceSquared = density * (density * 25.0f);
						fixed_list_node_pointers *listEnd = &m_AIVehicleList[1].m_end;
						for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
							MAv4 parkedPosition = static_cast<VehicleNode *>(node)->value.position();
							if (AIManagerDistanceSquared4(parkedPosition, position) < minimumDistanceSquared) {
								clearOfParkedVehicles = false;
								break;
							}
						}
						if (!clearOfParkedVehicles) {
							pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
						}
						else {
							bool typesToConciderArray[4] = {true, true, true, true};
							if (((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->locationOccupied(position, tangentDirectionUnit, 0.0f, vehicleSpecification->m_BoundingRadius * 1.5f, 1.0f, 2.0f, typesToConciderArray)) {
								pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
							}
							else {
								int AIVehicleRandomSeed = AIManagerRandomInt32(m_hamsterRandom);
								pingLocationNoGoodCount = 0;
								int tint = AIManagerRandomInt32(m_hamsterRandom);
								float restHeight = vehicleSpecification->GetRestHeight(true);
								AIVector3FloatClass v3Position;
								v3Position.m_x = vu0_add(AP_F4(position.m_Vector)[0], vu0_mul(AP_F4(binormalDirectionUnit.m_Vector)[0], restHeight));
								v3Position.m_y = vu0_add(AP_F4(position.m_Vector)[1], vu0_mul(AP_F4(binormalDirectionUnit.m_Vector)[1], restHeight));
								v3Position.m_z = vu0_add(AP_F4(position.m_Vector)[2], vu0_mul(AP_F4(binormalDirectionUnit.m_Vector)[2], restHeight));
								AIVector3FloatClass v3TangentDirectionUnit = AIManagerV3(tangentDirectionUnit);
								AIVector3FloatClass v3NormalDirectionUnit = AIManagerV3(normalDirectionUnit);
								AIVector3FloatClass v3BinormalDirectionUnit = AIManagerV3(binormalDirectionUnit);
								CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr;
								vehicleSpecificationAutoPtr.m_pPointer = vehicleSpecification;
								if (AIManagerParkedCivilianPingInVirtual(AIVehicleRandomSeed, v3Position, v3TangentDirectionUnit, v3NormalDirectionUnit, v3BinormalDirectionUnit, vehicleSpecificationAutoPtr, (Enum)1, tint, false)) {
									if (rareSelected) {
										m_pTheRareVehicle = &static_cast<VehicleNode *>(m_AIVehicleList[1].m_end.prev)->value;
									}
									numberOfTypeAIVehicles = numberOfTypeAIVehicles + 1;
								}
								else {
									possibleToPing = false;
								}
							}
						}
					}
				}
			} while (numberOfTypeAIVehicles < maximumNumberOfTypeAIVehicles && possibleToPing && pingLocationNoGoodCount < numberOfAttempts);
			vehicleTypeIndex = vehicleTypeIndex + 1;
			continue;
		}
		if (vehicleTypeIndex != 0) {
			vehicleTypeIndex = vehicleTypeIndex + 1;
			continue;
		}
		// civilian vehicles driving on normal lanes
		vehicleTypeIndex = vehicleTypeIndex + 1;
		if (!m_allowVehiclePingArray[0]) {
			continue;
		}
		bool possibleToPing = true;
		unsigned int pingLocationNoGoodCount = 0;
		do {
			size_t size = vehicleSpecificationAutoPtrVectorDriving.m_size;
			if (size < 2) {
				possibleToPing = false;
				didNotPingDueToNoVehicles = true;
				continue;
			}
			bool rareSelected = false;
			int32 index = AIManagerSelectVehicleSpecification(vehicleSpecificationAutoPtrVectorDriving, m_pTheRareVehicle == nullptr, rareSelected, m_hamsterRandom);
			IVehicleSpecification *vehicleSpecification = vehicleSpecificationAutoPtrVectorDriving.m_array[index].m_pVehicleSpec.m_pPointer;
			AI__Road__Class *roadPtr = nullptr;
			AI__Road__Lane__Class *roadLanePtr = nullptr;
			AI__Road__NormalLane__Class *roadNormalLanePtr = nullptr;
			AI__Road__PavementLane__Class *roadPavementLanePtr = nullptr;
			AI__Road__Class *roadParkingLanePtr = nullptr;
			AIDirectionEnum laneAIDirection = AIDirectionNumberOf;
			float parameter = 0.5f;
			if (!AIManagerGenerateDiscPingLocation((AICivilianRoadMapAIPingTypeEnum)0, (AICivilianRoadMapLaneEnum)0, roadPtr, roadLanePtr, roadNormalLanePtr, roadPavementLanePtr, roadParkingLanePtr, laneAIDirection, parameter, &m_hamsterRandom)) {
				pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
				continue;
			}
			AIExtremityEnum AIExtremity = (AIExtremityEnum)(laneAIDirection == 0);
			if (!(100.0f <= roadPtr->m_length) && m_AICivilianRoadMapAutoPtr->blocked(*reinterpret_cast<AI__Road__Class *>(roadNormalLanePtr))) {
				pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
				continue;
			}
			if (roadNormalLanePtr->culDeSac()) {
				pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
				continue;
			}
			AI__Road__Lane__Class *normalLaneAsLane = static_cast<AI__Road__Lane__Class *>(roadNormalLanePtr);
			MAv4 position = normalLaneAsLane->position(parameter);
			float speed = 0.0f;
			MAv4 locationTangentDirectionUnit;
			MAv4 locationNormalDirectionUnit;
			MAv4 locationBinormalDirectionUnit;
			AIManagerSetV4(locationTangentDirectionUnit, 0.0f, 0.0f, 1.0f, 0.0f);
			AIManagerSetV4(locationNormalDirectionUnit, 1.0f, 0.0f, 0.0f, 0.0f);
			AIManagerSetV4(locationBinormalDirectionUnit, 0.0f, 1.0f, 0.0f, 0.0f);
			normalLaneAsLane->coordinateFrame(parameter, locationTangentDirectionUnit, locationNormalDirectionUnit, locationBinormalDirectionUnit);
			AIManagerNormaliseV4(locationNormalDirectionUnit);
			AIManagerNormaliseV4(locationBinormalDirectionUnit);
			if (!m_AICivilianRoadMapAutoPtr->m_bPreviousSpoolDataIsValid) {
				float laneLength = normalLaneAsLane->length();
				float distanceToEnd = laneLength * (laneAIDirection == 0 ? 1.0f - parameter : parameter);
				if (distanceToEnd < 30.0f) {
					speed = distanceToEnd * 0.16666667f;
				}
				else {
					int curvature = (int)normalLaneAsLane->splineCurvature();
					if (curvature < 3) {
						if (0 < curvature) {
							speed = 14.0f;
						}
						else if (curvature == 0) {
							speed = 18.9f;
						}
					}
					else if (curvature == 3) {
						speed = 18.9f;
					}
				}
			}
			MAv4 tangentDirectionUnit;
			MAv4 normalDirectionUnit;
			if (laneAIDirection != 0) {
				AIManagerNegateV4(tangentDirectionUnit, locationTangentDirectionUnit);
				AIManagerNegateV4(normalDirectionUnit, locationNormalDirectionUnit);
			}
			else {
				tangentDirectionUnit = locationTangentDirectionUnit;
				normalDirectionUnit = locationNormalDirectionUnit;
			}
			MAv4 binormalDirectionUnit = locationBinormalDirectionUnit;
			MAv4 velocity;
			for (int lane = 0; lane < 4; lane++) {
				AP_F4(velocity.m_Vector)[lane] = vu0_mul(AP_F4(tangentDirectionUnit.m_Vector)[lane], speed);
			}
			float occupiedTime = AIManagerMinimumMovingObjectManagerLocationOccupiedTime
				+ (float)(uint32_t)AIManagerRandomInt32(m_hamsterRandom) * 2.3283064e-10f * AIManagerMovingObjectManagerLocationOccupiedTimeRange;
			if (!m_AICivilianCarManagerAutoPtr->IsSuitablePingLocation(roadNormalLanePtr, parameter, speed, vehicleSpecification->m_BoundingRadius, m_recprocalVehicleDensityArray[0] * 5.0f)) {
				pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
				continue;
			}
			bool typesToConciderArray[4] = {true, true, true, true};
			if (((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->locationOccupied(position, tangentDirectionUnit, speed, vehicleSpecification->m_BoundingRadius * PINGRADIUSTOLERANCE, 1.0f, occupiedTime, typesToConciderArray)) {
				pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
				continue;
			}
			bool nearChasePursuer = false;
			if (!m_AICivilianRoadMapAutoPtr->m_bPreviousSpoolDataIsValid) {
				ICopCarAIManager *copCarAIManager = (ICopCarAIManager *)_7hamster_g_aSingletons[0x2a];
				for (unsigned int chaseCarType = 0; chaseCarType < 3 && !nearChasePursuer; chaseCarType++) {
					uint32 numberOfChasePursuers = copCarAIManager->GetNumChasePursuers((AIFelonySystemChaseCarTypeEnum)chaseCarType);
					for (uint32 chasePursuerIndex = numberOfChasePursuers - 1; chasePursuerIndex != 0xffffffffu; chasePursuerIndex--) {
						CAutoPtr_AIChasePursuerClass_int_ pursuer = copCarAIManager->GetChasePursuerPtr(chasePursuerIndex, (AIFelonySystemChaseCarTypeEnum)chaseCarType);
						MAv4 pursuerPosition = pursuer.m_pPointer->GetPursuerPosition();
						if (AIManagerDistanceSquared4(pursuerPosition, position) < 225.0f) {
							nearChasePursuer = true;
							break;
						}
					}
				}
			}
			if (nearChasePursuer) {
				pingLocationNoGoodCount = pingLocationNoGoodCount + 1;
				continue;
			}
			int AIVehicleRandomSeed = AIManagerRandomInt32(m_hamsterRandom);
			pingLocationNoGoodCount = 0;
			int tint = AIManagerRandomInt32(m_hamsterRandom);
			CVSCTManager *VSCTManager = (CVSCTManager *)_7hamster_g_aSingletons[0xc3];
			CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
			uint32 uiIncludeCategories = 0x800;
			tVSCTEntry *VSCTEntry = VSCTManager->GetVSCTEntry(static_cast<CVehicleSpecification *>(vehicleSpecification)->GetVehicleType());
			if (VSCTEntry != nullptr) {
				switch (VSCTEntry->vehicleGroup) {
				case 0:
				case 1:
					uiIncludeCategories = 0x850;
					break;
				case 2:
				case 5:
				case 7:
					uiIncludeCategories = 0x830;
					break;
				case 6:
					uiIncludeCategories = 0x890;
					break;
				default:
					uiIncludeCategories = 0x810;
					break;
				}
			}
			ECharacterType characterType = characterManager->GetCharacterTypeFromCategory((uint32)AIManagerRandomInt32(m_hamsterRandom), uiIncludeCategories, 0, false, true);
			bool characterGoingToGetOut = 0.35f <= (float)(uint32_t)AIManagerRandomInt32(m_hamsterRandom) * 2.3283064e-10f;
			float characterTimeToGetOut = (float)(uint32_t)AIManagerRandomInt32(m_hamsterRandom) * 2.3283064e-10f * 3.2f + 0.8f;
			float restHeight = vehicleSpecification->GetRestHeight(true);
			AIVector3FloatClass v3Position;
			v3Position.m_x = vu0_add(AP_F4(position.m_Vector)[0], vu0_mul(AP_F4(binormalDirectionUnit.m_Vector)[0], restHeight));
			v3Position.m_y = vu0_add(AP_F4(position.m_Vector)[1], vu0_mul(AP_F4(binormalDirectionUnit.m_Vector)[1], restHeight));
			v3Position.m_z = vu0_add(AP_F4(position.m_Vector)[2], vu0_mul(AP_F4(binormalDirectionUnit.m_Vector)[2], restHeight));
			AIVector3FloatClass v3TangentDirectionUnit = AIManagerV3(tangentDirectionUnit);
			AIVector3FloatClass v3NormalDirectionUnit = AIManagerV3(normalDirectionUnit);
			AIVector3FloatClass v3BinormalDirectionUnit = AIManagerV3(binormalDirectionUnit);
			AIVector3FloatClass v3Velocity = AIManagerV3(velocity);
			CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr;
			vehicleSpecificationAutoPtr.m_pPointer = vehicleSpecification;
			if (AIManagerCivilianPingInVirtual(AIVehicleRandomSeed, v3Position, v3TangentDirectionUnit, v3NormalDirectionUnit, v3BinormalDirectionUnit, v3Velocity, vehicleSpecificationAutoPtr, *roadNormalLanePtr, AIExtremity, characterType, characterGoingToGetOut, characterTimeToGetOut, tint, false)) {
				if (rareSelected) {
					m_pTheRareVehicle = &static_cast<VehicleNode *>(m_AIVehicleList[0].m_end.prev)->value;
				}
				numberOfTypeAIVehicles = numberOfTypeAIVehicles + 1;
			}
			else {
				possibleToPing = false;
			}
		} while (numberOfTypeAIVehicles < maximumNumberOfTypeAIVehicles && possibleToPing && pingLocationNoGoodCount < 0x14);
	} while (vehicleTypeIndex < 9);
	if (!m_AICivilianRoadMapAutoPtr->m_bPreviousSpoolDataIsValid && !didNotPingDueToNoVehicles) {
		m_AICivilianRoadMapAutoPtr->m_bPreviousSpoolDataIsValid = true;
		m_AICivilianRoadMapAutoPtr->residentAreaChangedEvent();
	}
}

// 0x10d490 AIManagerClass::VirtualiseDevirtualisePopulationOfAIVehicles
void AIManagerClass::VirtualiseDevirtualisePopulationOfAIVehicles() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sDevirtBubble devirtBubblesArray[64];
	// uint8 numBubbles;
	// uint8 firstNonPlayerBubbleIndex;
	// uint8 cameraBubbleIndex;
	// struct GameCamera *pCameraInstance;
	// uint32 numCopChasers;
	// uint32 numGoonChasers;
	// uint32 numMissionChasers;
	// uint8 iFirstTrianBubbleIndex;
	// uint8 iLastTrianBubbleIndex;
	// bool bIsTrain;
	// struct DevirtObject devirt_object;
	// struct DevirtObjContext devirt_object_context;
	// bool deletionMade;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ postDeletionIterator;
	// struct MAm4 m4CameraMatrix;
	// MAreal dummy;
	// struct CAutoPtr_AIChasePursuerClass_int_ copPursuer;
	// struct CAutoPtr_AIChasePursuerClass_int_ goonPursuer;
	// struct CAutoPtr_AIChasePursuerClass_int_ missionPursuer;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_const_CLifeActor_Train___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ trainPtrListIterator;
	// struct CLifeActor_Train *pTrain;
	// unsigned int vehicleTypeIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIVehicleListIterator;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct MAv4 velocity;
	// struct fixed_list_node_pointers *ptrs;
	// MAreal result;
	// bool isCloseEnoughToAnyPlayerToDevirt;
	// bool isInsideAnyDevirtBubble;
	// bool isOutsideAllVirtBubble;
	// MAreal nearestBubbleDistanceSquared;
	// struct MAv4 v4CivVehiclePosition;
	// uint8 bubbleIndex;
	// MAreal bubbleCenterToCivVehiclePositionDistanceSquared;
	// struct MAv4 &rhs;
	// tVehicleModelUID currentVehicleType;
	// uint currentVehicleTint;
	// tVehicleModelUID newType;
	// uint newTint;
	// struct CAutoPtr_const_IVehicleSpecification_int_ piNewVehicleSpec;
	// MAreal restHeightDifference;
	// int32 inTint;
	// AIVehicleAutoPtrClass pVehicle;
	// MAreal dotTest;
	// MAreal inNearestLODSpikeDistanceSquared;
	// bool bDoVirtualise;
	sDevirtBubble devirtBubblesArray[64];
	memset(devirtBubblesArray, 0, sizeof(devirtBubblesArray));
	uint8 numBubbles = 0;
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player != nullptr) {
		numBubbles = 1;
		devirtBubblesArray[0].m_v4BubbleCenter = player->GetPosition();
		devirtBubblesArray[0].m_v4BubbleVelocity = player->GetVelocity();
		devirtBubblesArray[0].m_rBubbleVirtualiseRadiusSquared = 625.0f;
		devirtBubblesArray[0].m_rBubbleDevirtualiseRadiusSquared = 400.0f;
		devirtBubblesArray[0].m_bBubbleIsAI = false;
	}
	GameCamera *pCameraInstance = GameCamera::GetInstance();
	uint8 firstNonPlayerBubbleIndex = numBubbles;
	uint8 cameraBubbleIndex = numBubbles;
	if (pCameraInstance != nullptr) {
		MAm4 m4CameraMatrix = pCameraInstance->GetCameraMatrix();
		sDevirtBubble &cameraBubble = devirtBubblesArray[numBubbles];
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(cameraBubble.m_v4BubbleCenter.m_Vector)[lane] = AP_F4(m4CameraMatrix.m_Matrix.col[3])[lane] + AP_F4(m4CameraMatrix.m_Matrix.col[2])[lane] * 5.0f;
			AP_F4(cameraBubble.m_v4BubbleVelocity.m_Vector)[lane] = AP_F4(m4CameraMatrix.m_Matrix.col[2])[lane] * -50.0f;
		}
		numBubbles = (uint8)(numBubbles + 1);
		cameraBubble.m_rBubbleVirtualiseRadiusSquared = 625.0f;
		cameraBubble.m_rBubbleDevirtualiseRadiusSquared = 400.0f;
		cameraBubble.m_bBubbleIsAI = false;
	}
	// chase pursuers driven by characters (cops, goons, mission chasers)
	ICopCarAIManager *copCarAIManager = (ICopCarAIManager *)_7hamster_g_aSingletons[0x2a];
	for (int chaseCarType = 0; chaseCarType < 3; chaseCarType++) {
		uint32 numChasers = copCarAIManager->GetNumChasePursuers((AIFelonySystemChaseCarTypeEnum)chaseCarType);
		if (numChasers == 0 || 0x3f < numBubbles) {
			continue;
		}
		uint32 chasePursuerIndex = numChasers - 1;
		do {
			CAutoPtr_AIChasePursuerClass_int_ pursuer = copCarAIManager->GetChasePursuerPtr(chasePursuerIndex, (AIFelonySystemChaseCarTypeEnum)chaseCarType);
			if (pursuer.m_pPointer->ePursuerType == E_PURSUERTYPE_CHARACTER && pursuer.m_pPointer->m_ui8StepsSinceDevirtualisationCountdown == 0) {
				AIChaseManagerClass *chaseManager = copCarAIManager->AIChaseManagerPtr((unsigned int)chaseCarType);
				if (chaseManager->GetChaseCarAIPtr(pursuer).m_pPointer != nullptr) {
					sDevirtBubble &bubble = devirtBubblesArray[numBubbles];
					bubble.m_v4BubbleCenter = pursuer.m_pPointer->GetPursuerPosition();
					bubble.m_v4BubbleVelocity = pursuer.m_pPointer->GetPursuerVelocity();
					bubble.m_bBubbleIsAI = true;
					numBubbles = (uint8)(numBubbles + 1);
					bubble.m_rBubbleVirtualiseRadiusSquared = 625.0f;
					bubble.m_rBubbleDevirtualiseRadiusSquared = 400.0f;
				}
			}
			chasePursuerIndex = chasePursuerIndex - 1;
		} while (chasePursuerIndex != 0xffffffffu && numBubbles < 0x40);
	}
	// trains
	uint8 iFirstTrianBubbleIndex = numBubbles;
	uint8 iLastTrianBubbleIndex = numBubbles;
	bool bIsTrain = false;
	if (CLifeActor_TrainPtrList.m_allocator.m_size != 0) {
		bIsTrain = true;
		for (fixed_list_node_pointers *trainNode = CLifeActor_TrainPtrList.m_end.next; trainNode != &CLifeActor_TrainPtrList.m_end && numBubbles < 0x40; trainNode = trainNode->next) {
			CLifeActor_Train *pTrain = reinterpret_cast<fixed_list_node_const_CLifeActor_Train___ *>(trainNode)->value;
			if (pTrain == nullptr) {
				continue;
			}
			sDevirtBubble &bubble = devirtBubblesArray[numBubbles];
			bubble.m_v4BubbleCenter = static_cast<QueryGameInterface_IGetPosition_ *>(pTrain)->GetPosition();
			bubble.m_v4BubbleVelocity = static_cast<QueryGameInterface_IMovingObject_ *>(pTrain)->GetVelocity();
			bubble.m_bBubbleIsAI = false;
			numBubbles = (uint8)(numBubbles + 1);
			bubble.m_rBubbleVirtualiseRadiusSquared = 5000.0f;
			bubble.m_rBubbleDevirtualiseRadiusSquared = 3200.0f;
		}
		iLastTrianBubbleIndex = (uint8)(numBubbles - 1);
	}
	// fast, recently hit real vehicles
	if (numBubbles < 0x40) {
		unsigned int vehicleTypeIndex = 0;
		do {
			fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleTypeIndex].m_end;
			for (fixed_list_node_pointers *node = listEnd->next; node != listEnd && numBubbles < 0x40; node = node->next) {
				AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
				CAutoPtr_IVehicle_int_ piVehicle = aiVehicle.vehicleAutoPtr();
				if (piVehicle.m_pPointer == nullptr) {
					continue;
				}
				MAv4 velocity = piVehicle.m_pPointer->GetVelocity();
				if (!(4e+06f < aiVehicle.AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared())) {
					continue;
				}
				const float *v = AP_F4(velocity.m_Vector);
				float speedSquared = v[0] * v[0] + v[1] * v[1];
				speedSquared = speedSquared + v[2] * v[2];
				speedSquared = speedSquared + v[3] * v[3];
				if (!(1.0f < speedSquared)) {
					continue;
				}
				sDevirtBubble &bubble = devirtBubblesArray[numBubbles];
				bubble.m_v4BubbleCenter = piVehicle.m_pPointer->GetPosition();
				bubble.m_v4BubbleVelocity = piVehicle.m_pPointer->GetVelocity();
				bubble.m_bBubbleIsAI = false;
				numBubbles = (uint8)(numBubbles + 1);
				bubble.m_rBubbleVirtualiseRadiusSquared = 625.0f;
				bubble.m_rBubbleDevirtualiseRadiusSquared = 400.0f;
			}
			vehicleTypeIndex = vehicleTypeIndex + 1;
		} while (vehicleTypeIndex < 9 && numBubbles < 0x40);
	}
	// fragments (grenades, rockets)
	void_FragmentManager *fragmentManager = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	DevirtObject devirt_object;
	DevirtObjContext devirt_object_context;
	memset(&devirt_object, 0, sizeof(devirt_object));
	memset(&devirt_object_context, 0, sizeof(devirt_object_context));
	devirt_object_context.m_first = true;
	while (fragmentManager->DevirtualisingObject(devirt_object, devirt_object_context) && numBubbles < 0x40) {
		sDevirtBubble &bubble = devirtBubblesArray[numBubbles];
		numBubbles = (uint8)(numBubbles + 1);
		bubble.m_v4BubbleCenter = devirt_object.m_position;
		bubble.m_bBubbleIsAI = false;
		bubble.m_v4BubbleVelocity = devirt_object.m_velocity;
		bubble.m_rBubbleVirtualiseRadiusSquared = 625.0f;
		bubble.m_rBubbleDevirtualiseRadiusSquared = 400.0f;
	}
	bool anyBubbles = numBubbles != 0;
	bool deletionMade = false;
	fixed_list_node_pointers *postDeletionIterator = nullptr;
	for (unsigned int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleTypeIndex].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			if (deletionMade) {
				if (postDeletionIterator == listEnd) {
					break;
				}
				deletionMade = false;
			}
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			aiVehicle.m_bReactToChaseAIInFront = false;
			bool isCloseEnoughToAnyPlayerToDevirt = false;
			bool isInsideAnyDevirtBubble = false;
			bool isOutsideAllVirtBubble = true;
			aiVehicle.m_bReactToChaseAIBehind = false;
			MAreal nearestBubbleDistanceSquared = 999999.0f;
			MAv4 v4CivVehiclePosition = aiVehicle.position();
			if (anyBubbles) {
				uint8 bubbleIndex = 0;
				do {
					sDevirtBubble &bubble = devirtBubblesArray[bubbleIndex];
					float d[4];
					for (int lane = 0; lane < 4; lane++) {
						d[lane] = AP_F4(v4CivVehiclePosition.m_Vector)[lane] - AP_F4(bubble.m_v4BubbleCenter.m_Vector)[lane];
					}
					const float *bv = AP_F4(bubble.m_v4BubbleVelocity.m_Vector);
					MAreal bubbleCenterToCivVehiclePositionDistanceSquared = d[0] * d[0] + d[1] * d[1];
					bubbleCenterToCivVehiclePositionDistanceSquared = bubbleCenterToCivVehiclePositionDistanceSquared + d[2] * d[2];
					bubbleCenterToCivVehiclePositionDistanceSquared = bubbleCenterToCivVehiclePositionDistanceSquared + d[3] * d[3];
					const MAreal distanceSquared = bubbleCenterToCivVehiclePositionDistanceSquared;
					float dotTest = d[0] * bv[0] + d[1] * bv[1];
					dotTest = dotTest + d[2] * bv[2];
					dotTest = dotTest + d[3] * bv[3];
					if (bubbleIndex == cameraBubbleIndex && aiVehicle.vehicleAutoPtr().m_pPointer == nullptr) {
						// hot-swap deprecated virtual vehicles that are out of the camera's view
						tVehicleModelUID currentVehicleType = ((CVehicleSpecification *)aiVehicle.GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer)->GetVehicleType();
						if (((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->IsDeprecated(currentVehicleType)) {
							uint currentVehicleTint = (uint)aiVehicle.GetVirtualVehiclePtr()->m_i32Tint;
							if (10000.0f < distanceSquared || dotTest < 0.0f) {
								tVehicleModelUID newType = FindBestSwapMatchBySize(currentVehicleType);
								if (newType == tVehicleModelUID_Invalid) {
									deletionMade = true;
									AIVehicleAutoPtrClass pVehicle = &aiVehicle;
									postDeletionIterator = node->next;
									AIManagerAIVehicleDelete(pVehicle, (Enum)vehicleTypeIndex);
									// the PS2 code goes on with the (now deleted) node below
									goto storeNearest;
								}
								uint newTint = FindMatchingTint(currentVehicleType, currentVehicleTint, newType);
								CAutoPtr_const_IVehicleSpecification_int_ piNewVehicleSpec = ((IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1])->GetVehicleSpecification(newType);
								MAreal newRestHeight = ((CVehicleSpecification *)piNewVehicleSpec.m_pPointer)->GetRestHeight(true);
								MAreal restHeightDifference = newRestHeight - ((CVehicleSpecification *)aiVehicle.GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer)->GetRestHeight(true);
								aiVehicle.GetVirtualVehiclePtr()->m_piVehicleSpecification = piNewVehicleSpec;
								aiVehicle.GetVirtualVehiclePtr()->m_i32Tint = (int32)newTint;
								aiVehicle.GetVirtualVehiclePtr()->ChangeRestHeight(restHeightDifference);
							}
						}
					}
					if (bubbleIndex < firstNonPlayerBubbleIndex) {
						if (distanceSquared < 22500.0f) {
							isCloseEnoughToAnyPlayerToDevirt = true;
						}
						if (distanceSquared < 10000.0f) {
							m_rClusterFactor = m_rClusterFactor + (10000.0f - distanceSquared) * 0.0001f;
						}
					}
					else if (!isCloseEnoughToAnyPlayerToDevirt) {
						break;
					}
					if (bIsTrain && iFirstTrianBubbleIndex <= bubbleIndex && bubbleIndex <= iLastTrianBubbleIndex) {
						if (distanceSquared < bubble.m_rBubbleDevirtualiseRadiusSquared) {
							isOutsideAllVirtBubble = false;
							isInsideAnyDevirtBubble = true;
							break;
						}
						if (distanceSquared < bubble.m_rBubbleVirtualiseRadiusSquared) {
							isOutsideAllVirtBubble = false;
						}
					}
					else {
						if (distanceSquared < bubble.m_rBubbleDevirtualiseRadiusSquared && 0.0f < dotTest) {
							isOutsideAllVirtBubble = false;
							isInsideAnyDevirtBubble = true;
							break;
						}
						if (distanceSquared < bubble.m_rBubbleVirtualiseRadiusSquared && 0.0f < dotTest) {
							isOutsideAllVirtBubble = false;
						}
					}
					if (distanceSquared < nearestBubbleDistanceSquared) {
						nearestBubbleDistanceSquared = distanceSquared;
					}
					if (aiVehicle.m_bReactToChaseAIBehind == false && bubble.m_bBubbleIsAI != false) {
						float bubbleSpeedSquared = bv[0] * bv[0] + bv[1] * bv[1];
						bubbleSpeedSquared = bubbleSpeedSquared + bv[2] * bv[2];
						bubbleSpeedSquared = bubbleSpeedSquared + bv[3] * bv[3];
						if (distanceSquared < bubbleSpeedSquared * 9.0f) {
							float velocityScale = 1.0f / sqrtf(bubbleSpeedSquared);
							float deltaScale = 1.0f / sqrtf(distanceSquared);
							float velocityUnit[4];
							float deltaUnit[4];
							for (int lane = 0; lane < 4; lane++) {
								velocityUnit[lane] = bv[lane] * velocityScale;
								deltaUnit[lane] = d[lane] * deltaScale;
							}
							float approach = velocityUnit[0] * deltaUnit[0] + velocityUnit[1] * deltaUnit[1];
							approach = approach + velocityUnit[2] * deltaUnit[2];
							approach = approach + velocityUnit[3] * deltaUnit[3];
							if (0.70710677f < approach) {
								MAm4 vehicleMatrix = aiVehicle.matrix();
								const float *forward = AP_F4(vehicleMatrix.m_Matrix.col[2]);
								float facing = forward[0] * deltaUnit[0] + forward[1] * deltaUnit[1];
								facing = facing + forward[2] * deltaUnit[2];
								facing = facing + forward[3] * deltaUnit[3];
								if (facing < -0.70710677f) {
									aiVehicle.m_bReactToChaseAIInFront = true;
								}
								else if (0.70710677f < facing) {
									aiVehicle.m_bReactToChaseAIBehind = true;
								}
							}
						}
					}
					bubbleIndex = (uint8)(bubbleIndex + 1);
				} while (bubbleIndex < numBubbles);
			}
storeNearest:
			aiVehicle.m_rNearestLODSpikeDistanceSquared = nearestBubbleDistanceSquared;
			if (aiVehicle.vehicleAutoPtr().m_pPointer == nullptr) {
				if (isInsideAnyDevirtBubble) {
					DevirtualiseAIVehicle(&aiVehicle);
				}
				continue;
			}
			if (!isOutsideAllVirtBubble || aiVehicle.AIVehicleGetHasEverBeenBorrowed() || aiVehicle.AIVehiclePostCollisionCallBacked()
				|| aiVehicle.awayFromJourney() || aiVehicle.AIVehicleDriverIsDead()) {
				continue;
			}
			if (!(aiVehicle.vehicleAutoPtr().m_pPointer->QueryVehicleDamage(true) <= 0.0f)) {
				continue;
			}
			CAutoPtr_ICharacter_int_ driver;
			driver.m_pPointer = nullptr;
			if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
				driver = aiVehicle.vehicleAutoPtr().m_pPointer->GetDriver();
			}
			CAutoPtr_ICharacter_int_ passenger;
			passenger.m_pPointer = nullptr;
			if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
				passenger = aiVehicle.vehicleAutoPtr().m_pPointer->GetPassenger(EVehicleDoor_FrontRight);
			}
			bool bDoVirtualise = true;
			if (driver.m_pPointer != nullptr) {
				bDoVirtualise = driver.m_pPointer->GetEnteringVehicle().m_pPointer == nullptr;
			}
			if (passenger.m_pPointer != nullptr && passenger.m_pPointer->GetEnteringVehicle().m_pPointer != nullptr) {
				bDoVirtualise = false;
			}
			if (bDoVirtualise) {
				VirtualiseAIVehicle(&aiVehicle);
			}
		}
	}
}

// 0x10e3b8 AIManagerClass::AIManagerAIVehicleDelete
void AIManagerClass::AIManagerAIVehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr, Enum vehicleType) {
	AIVehicleClass *aiVehicle = AIVehicleAutoPtr;
	fixed_list_node_pointers *characterListEnd = &m_AIManagerCharacterList.m_end;
	fixed_list_node_pointers *foundCharacterNode = characterListEnd;
	for (fixed_list_node_pointers *node = characterListEnd->next; node != characterListEnd; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (character.GetAIVehicleAutoPtr().m_pPointer == aiVehicle) {
			foundCharacterNode = node;
			break;
		}
		bool driverIsInVehicle = false;
		CAutoPtr_ICharacter_int_ driver = character.AIManagerCharacterCharacterAutoPtr();
		if (driver.m_pPointer != nullptr) {
			if (driver.m_pPointer->GetVehicle().m_pPointer != nullptr) {
				driverIsInVehicle = driver.m_pPointer->GetVehicle().m_pPointer == aiVehicle->vehicleAutoPtr().m_pPointer;
			}
		}
		if (driverIsInVehicle) {
			foundCharacterNode = node;
			break;
		}
	}
	if (foundCharacterNode != characterListEnd) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(foundCharacterNode)->value;
		CAutoPtr_ICharacter_int_ characterAutoPtr = character.AIManagerCharacterCharacterAutoPtr();
		if (characterAutoPtr.m_pPointer != nullptr) {
			CAutoPtr_const_ICharacter_int_ felon;
			felon.m_pPointer = character.AIManagerCharacterCharacterAutoPtr().m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->RemoveFelonySuspect(felon);
		}
		residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(&character), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
		CAutoPtr_CCharacter_int_ pedestrian;
		pedestrian.m_pPointer = static_cast<CCharacter *>(character.AIManagerCharacterCharacterAutoPtr().m_pPointer);
		if (pedestrian.m_pPointer != nullptr) {
			MovingObjectManagerElementClass element;
			element.m_type = MovingObjectManagerTypeCharacter;
			element.m_ptr.m_pPointer = static_cast<IMovingObject *>(pedestrian.m_pPointer);
			((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->removeMovingObject(element);
			CAutoPtr_CCharacter_int_ unregisterCharacter = pedestrian;
			((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->unregisterCharacter(unregisterCharacter);
			character.release();
		}
		fixed_list_node_pointers *previous = foundCharacterNode->prev;
		fixed_list_node_pointers *next = foundCharacterNode->next;
		previous->next = next;
		next->prev = previous;
		character.~AIManagerCharacterClass();
		foundCharacterNode->prev = m_AIManagerCharacterList.m_allocator.m_next_free;
		m_AIManagerCharacterList.m_allocator.m_next_free = foundCharacterNode;
		size_t size = m_AIManagerCharacterList.m_allocator.m_size;
		m_AIManagerCharacterList.m_allocator.m_num_freed = m_AIManagerCharacterList.m_allocator.m_num_freed + 1;
		m_AIManagerCharacterList.m_allocator.m_size = size - 1;
	}
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass vehicleElement;
	if (aiVehicle->vehicleAutoPtr().m_pPointer == nullptr) {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(aiVehicle->GetVirtualVehiclePtr());
	}
	else {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(aiVehicle->vehicleAutoPtr().m_pPointer);
	}
	vehicleElement.m_type = MovingObjectManagerTypeVehicle;
	movingObjectManager->removeMovingObject(vehicleElement);
	m_AICivilianCarManagerAutoPtr->AICivilianCarManagerRemoveAIVehicle(aiVehicle, m_AICivilianRoadMapAutoPtr);
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(aiVehicle), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
	fixed_list_node_pointers *vehicleListEnd = &m_AIVehicleList[vehicleType].m_end;
	fixed_list_node_pointers *vehicleNode = vehicleListEnd->next;
	while (true) {
		if (vehicleNode == vehicleListEnd) {
			return;
		}
		if (&static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(vehicleNode)->value == aiVehicle) {
			break;
		}
		vehicleNode = vehicleNode->next;
	}
	AIVehicleClass *listedVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(vehicleNode)->value;
	if (m_AIManagerCharacterSetGroundInfoAIVehiclePtr == listedVehicle) {
		m_AIManagerCharacterSetGroundInfoAIVehiclePtr = nullptr;
	}
	if (m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr == listedVehicle) {
		m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
	}
	if (m_pTheRareVehicle == listedVehicle) {
		m_pTheRareVehicle = nullptr;
	}
	listedVehicle->release();
	fixed_list_node_pointers *previous = vehicleNode->prev;
	fixed_list_node_pointers *next = vehicleNode->next;
	next->prev = previous;
	previous->next = next;
	listedVehicle->~AIVehicleClass();
	vehicleNode->prev = m_AIVehicleList[vehicleType].m_allocator.m_next_free;
	m_AIVehicleList[vehicleType].m_allocator.m_next_free = vehicleNode;
	size_t vehicleListSize = m_AIVehicleList[vehicleType].m_allocator.m_size;
	m_AIVehicleList[vehicleType].m_allocator.m_num_freed = m_AIVehicleList[vehicleType].m_allocator.m_num_freed + 1;
	m_AIVehicleList[vehicleType].m_allocator.m_size = vehicleListSize - 1;
}

// 0x10e748 AIManagerClass::AIManagerAIVehicleDeleteAll
void AIManagerClass::AIManagerAIVehicleDeleteAll(tVehicleModelUID vehicleTypeID) {
	for (int vehicleType = Civilian; vehicleType < NumberOf; vehicleType++) {
		bool deleted;
		do {
			deleted = false;
			unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles((Enum)vehicleType);
			for (unsigned int index = 0; index < numberOfVehicles; index++) {
				AIVehicleAutoPtrClass aiVehicle = AIManagerAIVehicle((Enum)vehicleType, index);
				CAutoPtr_IVehicle_int_ vehicleAutoPtr = aiVehicle->vehicleAutoPtr();
				CAutoPtr_const_IVehicleSpecification_int_ specification;
				if (vehicleAutoPtr.m_pPointer == nullptr) {
					specification.m_pPointer = aiVehicle->GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer;
				}
				else {
					specification = vehicleAutoPtr.m_pPointer->GetSpecification();
				}
				if (vehicleTypeID == ((CVehicleSpecification *)specification.m_pPointer)->GetVehicleType()) {
					deleted = true;
					AIManagerAIVehicleDelete(aiVehicle, (Enum)vehicleType);
					break;
				}
			}
		} while (deleted);
	}
}

// 0x10e870 AIManagerClass::AIManagerAIVehicleHotSwapAll
bool AIManagerClass::AIManagerAIVehicleHotSwapAll(tVehicleModelUID vehicleTypeID, Enum vehicleType) {
	tVehicleModelUID swapType = FindBestSwapMatchBySize(vehicleTypeID);
	if (swapType == tVehicleModelUID_Invalid) {
		return false;
	}
	CVehicleSpecificationManager_Proper *specificationManager = (CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1];
	unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles(vehicleType);
	for (unsigned int index = 0; index < numberOfVehicles; index++) {
		AIVehicleAutoPtrClass aiVehicle = AIManagerAIVehicle(vehicleType, index);
		CAutoPtr_IVehicle_int_ vehicleAutoPtr = aiVehicle->vehicleAutoPtr();
		bool match;
		if (vehicleAutoPtr.m_pPointer == nullptr) {
			tVehicleModelUID currentType = ((CVehicleSpecification *)aiVehicle->GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer)->GetVehicleType();
			match = vehicleTypeID == currentType;
		}
		else {
			// asm 0x10e908: vehicleAutoPtr() is called a second time for the specification
			CAutoPtr_const_IVehicleSpecification_int_ specification = aiVehicle->vehicleAutoPtr().m_pPointer->GetSpecification();
			tVehicleModelUID currentType = ((CVehicleSpecification *)specification.m_pPointer)->GetVehicleType();
			match = false;
			if (vehicleTypeID == currentType) {
				VirtualiseAIVehicle(AIVehicleClass___boost__get_pointer_AIVehicleClass_(aiVehicle));
				match = true;
			}
		}
		if (match) {
			unsigned int newTint = FindMatchingTint(vehicleTypeID, aiVehicle->GetVirtualVehiclePtr()->m_i32Tint, swapType);
			CVehicleSpecification *newSpecification = (CVehicleSpecification *)specificationManager->GetVehicleSpecification(swapType).m_pPointer;
			MAreal newRestHeight = newSpecification->GetRestHeight(true);
			MAreal oldRestHeight = ((CVehicleSpecification *)aiVehicle->GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer)->GetRestHeight(true);
			AIVirtualVehicleClass *virtualVehicle = aiVehicle->GetVirtualVehiclePtr();
			virtualVehicle->m_piVehicleSpecification.m_pPointer = (IVehicleSpecification *)specificationManager->GetVehicleSpecification(swapType).m_pPointer;
			aiVehicle->GetVirtualVehiclePtr()->m_i32Tint = newTint;
			aiVehicle->GetVirtualVehiclePtr()->ChangeRestHeight(newRestHeight - oldRestHeight);
		}
	}
	return true;
}

// 0x10ea80 AIManagerClass::AIManagerDeleteLeastSignificantVehicle
bool AIManagerClass::AIManagerDeleteLeastSignificantVehicle(bool considerRealsOnly) {
	Enum vehicleType = NumberOf;
	AIVehicleAutoPtrClass leastSignificantVehicleAIVehicleAutoPtr = nullptr;
	CAutoPtr_SpoolCentre_int_ spoolCentre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
	if (spoolCentre.m_pPointer == nullptr) {
		// The PS2 code steps the vehicle type by two here, so only every other list is searched.
		for (int type = Civilian; type < NumberOf && leastSignificantVehicleAIVehicleAutoPtr == nullptr; type += 2) {
			fixed_list_node_pointers *listEnd = &m_AIVehicleList[type].m_end;
			for (fixed_list_node_pointers *node = listEnd->next; node != listEnd && leastSignificantVehicleAIVehicleAutoPtr == nullptr; node = node->next) {
				AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
				bool eligible;
				if (considerRealsOnly && aiVehicle.vehicleAutoPtr().m_pPointer == nullptr) {
					eligible = false;
				}
				else {
					eligible = !aiVehicle.AIVehicleGetIsBorrowed();
				}
				if (eligible) {
					leastSignificantVehicleAIVehicleAutoPtr = &aiVehicle;
					vehicleType = (Enum)type;
				}
			}
		}
	}
	else {
		MAv2 spoolCentrePosition = spoolCentre.m_pPointer->GetSpoolCentre();
		float centreX = spoolCentrePosition.m_Vector.v[0];
		float centreY = 0.0f;
		float centreZ = spoolCentrePosition.m_Vector.v[1];
		float largestDistanceSquared = 0.0f;
		for (int type = Civilian; type < NumberOf; type++) {
			fixed_list_node_pointers *listEnd = &m_AIVehicleList[type].m_end;
			for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
				AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
				bool eligible;
				if (considerRealsOnly && aiVehicle.vehicleAutoPtr().m_pPointer == nullptr) {
					eligible = false;
				}
				else {
					eligible = !aiVehicle.AIVehicleGetIsBorrowed();
				}
				if (eligible) {
					MAv4 position = aiVehicle.position();
					float dx = AP_F4(position.m_Vector)[0] - centreX;
					float dy = AP_F4(position.m_Vector)[1] - centreY;
					float dz = AP_F4(position.m_Vector)[2] - centreZ;
					float distanceSquared = dx * dx + dy * dy + dz * dz;
					if (largestDistanceSquared < distanceSquared) {
						leastSignificantVehicleAIVehicleAutoPtr = &aiVehicle;
						largestDistanceSquared = distanceSquared;
						vehicleType = (Enum)type;
					}
				}
			}
		}
		if (leastSignificantVehicleAIVehicleAutoPtr == nullptr) {
			return false;
		}
	}
	if (leastSignificantVehicleAIVehicleAutoPtr == nullptr) {
		return false;
	}
	AIManagerAIVehicleDelete(leastSignificantVehicleAIVehicleAutoPtr, vehicleType);
	return true;
}

// 0x10ed00 AIManagerClass::AIManagerAICivilianCarManagerAddVehicle
AICivilianCarAutoPtrClass AIManagerClass::AIManagerAICivilianCarManagerAddVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, struct AI__Road__NormalLane__Class &roadNormalLane, AIExtremityEnum AILaneExitAIExtremity, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn) {
	if (m_AICivilianCarManagerAutoPtr == nullptr || 7 < m_externalAIVehicleList.m_allocator.m_size
		|| 0x1f < m_AICivilianCarManagerAutoPtr->m_AICivilianCarList.m_allocator.m_size) {
		return nullptr;
	}
	{
		AIVehicleClass temporaryVehicle(AIVehicleRandomSeed, 0);
		fixed_list_node_pointers *newNode = m_externalAIVehicleList.m_allocator.m_next_free;
		using ExternalNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
		ExternalNode *newExternalNode = static_cast<ExternalNode *>(newNode);
		if (m_externalAIVehicleList.m_allocator.m_num_freed == 0) {
			new (&newExternalNode->value) AIVehicleClass(temporaryVehicle);
			m_externalAIVehicleList.m_allocator.m_next_free = newExternalNode + 1;
		}
		else {
			fixed_list_node_pointers *nextFree = newNode->prev;
			new (&newExternalNode->value) AIVehicleClass(temporaryVehicle);
			size_t numberFreed = m_externalAIVehicleList.m_allocator.m_num_freed;
			m_externalAIVehicleList.m_allocator.m_next_free = nextFree;
			m_externalAIVehicleList.m_allocator.m_num_freed = numberFreed - 1;
		}
		fixed_list_node_pointers *last = m_externalAIVehicleList.m_end.prev;
		m_externalAIVehicleList.m_allocator.m_size = m_externalAIVehicleList.m_allocator.m_size + 1;
		newNode->next = &m_externalAIVehicleList.m_end;
		newNode->prev = last;
		m_externalAIVehicleList.m_end.prev->next = newNode;
		m_externalAIVehicleList.m_end.prev = newNode;
	}
	AIVehicleClass *externalVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(m_externalAIVehicleList.m_end.prev)->value;
	CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr = vehicleAutoPtr.m_pPointer->GetSpecification();
	MAv4 vehiclePosition = vehicleAutoPtr.m_pPointer->GetPosition();
	MAm4 vehicleMatrix = vehicleAutoPtr.m_pPointer->GetMatrix();
	MAv4 vehicleVelocity = vehicleAutoPtr.m_pPointer->GetVelocity();
	uint32 tint = vehicleAutoPtr.m_pPointer->GetTint();
	AIVector3FloatClass position = {AP_F4(vehiclePosition.m_Vector)[0], AP_F4(vehiclePosition.m_Vector)[1], AP_F4(vehiclePosition.m_Vector)[2]};
	AIVector3FloatClass tangentDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[2])[0], AP_F4(vehicleMatrix.m_Matrix.col[2])[1], AP_F4(vehicleMatrix.m_Matrix.col[2])[2]};
	AIVector3FloatClass normalDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[0])[0], AP_F4(vehicleMatrix.m_Matrix.col[0])[1], AP_F4(vehicleMatrix.m_Matrix.col[0])[2]};
	AIVector3FloatClass binormalDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[1])[0], AP_F4(vehicleMatrix.m_Matrix.col[1])[1], AP_F4(vehicleMatrix.m_Matrix.col[1])[2]};
	AIVector3FloatClass velocity = {AP_F4(vehicleVelocity.m_Vector)[0], AP_F4(vehicleVelocity.m_Vector)[1], AP_F4(vehicleVelocity.m_Vector)[2]};
	externalVehicle->AIVehicleInitialise(vehicleAutoPtr, vehicleSpecificationAutoPtr, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, tint, false, false, false);
	return m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAddAIVehicle(externalVehicle, &roadNormalLane, AILaneExitAIExtremity, approximateWheelGroundHeight, useHorn);
}

// 0x10f090 AIManagerClass::AIManagerAICivilianCarManagerAddVehicle
AICivilianCarAutoPtrClass AIManagerClass::AIManagerAICivilianCarManagerAddVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, struct AI__Civilian__Journey__Class &civilianJourney, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	if (m_AICivilianCarManagerAutoPtr == nullptr || 7 < m_externalAIVehicleList.m_allocator.m_size
		|| 0x1f < m_AICivilianCarManagerAutoPtr->m_AICivilianCarList.m_allocator.m_size) {
		return nullptr;
	}
	{
		AIVehicleClass temporaryVehicle(AIVehicleRandomSeed, 0);
		fixed_list_node_pointers *newNode = m_externalAIVehicleList.m_allocator.m_next_free;
		using ExternalNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
		ExternalNode *newExternalNode = static_cast<ExternalNode *>(newNode);
		if (m_externalAIVehicleList.m_allocator.m_num_freed == 0) {
			new (&newExternalNode->value) AIVehicleClass(temporaryVehicle);
			m_externalAIVehicleList.m_allocator.m_next_free = newExternalNode + 1;
		}
		else {
			fixed_list_node_pointers *nextFree = newNode->prev;
			new (&newExternalNode->value) AIVehicleClass(temporaryVehicle);
			size_t numberFreed = m_externalAIVehicleList.m_allocator.m_num_freed;
			m_externalAIVehicleList.m_allocator.m_next_free = nextFree;
			m_externalAIVehicleList.m_allocator.m_num_freed = numberFreed - 1;
		}
		fixed_list_node_pointers *last = m_externalAIVehicleList.m_end.prev;
		m_externalAIVehicleList.m_allocator.m_size = m_externalAIVehicleList.m_allocator.m_size + 1;
		newNode->next = &m_externalAIVehicleList.m_end;
		newNode->prev = last;
		m_externalAIVehicleList.m_end.prev->next = newNode;
		m_externalAIVehicleList.m_end.prev = newNode;
	}
	AIVehicleClass *externalVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(m_externalAIVehicleList.m_end.prev)->value;
	CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr = vehicleAutoPtr.m_pPointer->GetSpecification();
	MAv4 vehiclePosition = vehicleAutoPtr.m_pPointer->GetPosition();
	MAm4 vehicleMatrix = vehicleAutoPtr.m_pPointer->GetMatrix();
	MAv4 vehicleVelocity = vehicleAutoPtr.m_pPointer->GetVelocity();
	uint32 tint = vehicleAutoPtr.m_pPointer->GetTint();
	AIVector3FloatClass position = {AP_F4(vehiclePosition.m_Vector)[0], AP_F4(vehiclePosition.m_Vector)[1], AP_F4(vehiclePosition.m_Vector)[2]};
	AIVector3FloatClass tangentDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[2])[0], AP_F4(vehicleMatrix.m_Matrix.col[2])[1], AP_F4(vehicleMatrix.m_Matrix.col[2])[2]};
	AIVector3FloatClass normalDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[0])[0], AP_F4(vehicleMatrix.m_Matrix.col[0])[1], AP_F4(vehicleMatrix.m_Matrix.col[0])[2]};
	AIVector3FloatClass binormalDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[1])[0], AP_F4(vehicleMatrix.m_Matrix.col[1])[1], AP_F4(vehicleMatrix.m_Matrix.col[1])[2]};
	AIVector3FloatClass velocity = {AP_F4(vehicleVelocity.m_Vector)[0], AP_F4(vehicleVelocity.m_Vector)[1], AP_F4(vehicleVelocity.m_Vector)[2]};
	externalVehicle->AIVehicleInitialise(vehicleAutoPtr, vehicleSpecificationAutoPtr, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, tint, false, false, false);
	return m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAddAIVehicle(externalVehicle, civilianJourney, approximateWheelGroundHeight, useHorn, journeyUpdatesAreRequired);
}

// 0x10f420 AIManagerClass::AIManagerAICivilianCarManagerRemoveVehicle
void AIManagerClass::AIManagerAICivilianCarManagerRemoveVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// bool found;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ externalAIVehicleAutoPtrListIterator;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  size_t sVar3;
  bool bVar4;
  bool bVar5;
  fixed_list_node_pointers *pfVar6;
  fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___
  externalAIVehicleAutoPtrListIterator;
  
  bVar4 = false;
  pfVar6 = (this->m_externalAIVehicleList).m_end.next;
  while( true ) {
    bVar5 = false;
    if (pfVar6 != &(this->m_externalAIVehicleList).m_end) {
      bVar5 = (bool)(bVar4 ^ 1);
    }
    if (!bVar5) break;
    bVar5 = (&static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(pfVar6)->value)->AIVehicleClass::isVehicle(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(vehicleAutoPtr.m_pPointer)});
    if (bVar5) {
      bVar4 = true;
    }
    else {
      pfVar6 = pfVar6->next;
    }
  }
  if (bVar4) {
    ((AICivilianCarManagerClass *)(this->m_AICivilianCarManagerAutoPtr))->AICivilianCarManagerClass::AICivilianCarManagerRemoveAIVehicle((&static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(pfVar6)->value), this->m_AICivilianRoadMapAutoPtr);
    pfVar1 = pfVar6->prev;
    pfVar2 = pfVar6->next;
    pfVar1->next = pfVar2;
    pfVar2->prev = pfVar1;
    (&static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(pfVar6)->value)->~AIVehicleClass();
    pfVar6->prev = (this->m_externalAIVehicleList).m_allocator.m_next_free;
    (this->m_externalAIVehicleList).m_allocator.m_next_free = pfVar6;
    sVar3 = (this->m_externalAIVehicleList).m_allocator.m_size;
    (this->m_externalAIVehicleList).m_allocator.m_num_freed =
         (this->m_externalAIVehicleList).m_allocator.m_num_freed + 1;
    (this->m_externalAIVehicleList).m_allocator.m_size = sVar3 - 1;
  }
  return;
}

// 0x10f520 AIManagerClass::AIManagerAIVehicle
AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(unsigned int index) {
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		auto &vehicleList = m_AIVehicleList[vehicleType];
		if (index < vehicleList.m_allocator.m_size) {
			fixed_list_node_pointers *node = vehicleList.m_end.next;
			for (unsigned int skip = index; skip != 0; skip--) {
				node = node->next;
			}
			return &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		}
		index = index - vehicleList.m_allocator.m_size;
	}
	return nullptr;
}

// 0x10f5a8 AIManagerClass::AIManagerAIVehicle
AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(Enum vehicleType, struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIVehicleListIterator;
	// struct fixed_list_node_pointers *ptrs;
  bool bVar1;
  fixed_list_node_pointers *ptrs;
  fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___
  AIVehicleListIterator;
  
  if (vehicleAutoPtr.m_pPointer != (IVehicle *)0x0) {
                    /* end of inlined section */
    for (ptrs = this->m_AIVehicleList[vehicleType].m_end.next; ptrs != &this->m_AIVehicleList[vehicleType].m_end; ptrs = ptrs->next) {
      bVar1 = (&static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(ptrs)->value)->AIVehicleClass::isVehicle(CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(vehicleAutoPtr.m_pPointer)});
      if (bVar1) {
        return (&static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(ptrs)->value);
      }
    }
  }
  return (AIVehicleAutoPtrClass)0x0;
}

// 0x10f628 AIManagerClass::AIManagerNumberOfAIVehicles
unsigned int AIManagerClass::AIManagerNumberOfAIVehicles(tVehicleModelUID vehicleTypeID) {
	unsigned int count = 0;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			CAutoPtr_IVehicle_int_ vehicleAutoPtr = aiVehicle.vehicleAutoPtr();
			CAutoPtr_const_IVehicleSpecification_int_ specification;
			if (vehicleAutoPtr.m_pPointer == nullptr) {
				specification.m_pPointer = aiVehicle.GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer;
			}
			else {
				specification = vehicleAutoPtr.m_pPointer->GetSpecification();
			}
			if (vehicleTypeID == ((CVehicleSpecification *)specification.m_pPointer)->GetVehicleType()) {
				count = count + 1;
			}
		}
	}
	return count;
}

// 0x10f798 AIManagerClass::AIManagerLeastSignificantVehicleType
tVehicleModelUID AIManagerClass::AIManagerLeastSignificantVehicleType() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 mav4CameraPosition;
	// struct MAv4 mav4CameraFacingVector;
	// struct GameCamera *pCameraInstance;
	// tVehicleModelUID vehicleModelUIDArray[16];
	// unsigned int numberOfLoadedVehicles;
	// struct fuz__fixed_map_tVehicleModelUID__float__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_ loadedPreferredVehiclesWithSignificanceScore;
	// struct fuz__fixed_map_tVehicleModelUID__bool__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_ loadedPreferredVehiclesWithHotSwappable;
	// MAreal smallestSignificanceScore;
	// tVehicleModelUID leastSignificantCiv;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 m4CameraMatrix;
	// MAreal dummy;
	// uint vehicleModelUIDArrayIndex;
	// tVehicleModelUID newType;
	// unsigned int vehicleTypeIndex;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIVehicleListIterator;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// tVehicleModelUID currentVehiclesUID;
	// struct fixed_list_node_pointers *ptrs;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// MAreal inFrontOfCameraScoringDistance;
	// MAreal significanceScore;
	// MAreal cameraPositionToCivVehiclePositionDistanceSquared;
	// MAreal result;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_bool__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	MAv4 mav4CameraFacingVector;
	AP_F4(mav4CameraFacingVector.m_Vector)[0] = 0.0f;
	AP_F4(mav4CameraFacingVector.m_Vector)[1] = 0.0f;
	AP_F4(mav4CameraFacingVector.m_Vector)[2] = 1.0f;
	AP_F4(mav4CameraFacingVector.m_Vector)[3] = 0.0f;
	MAv4 mav4CameraPosition;
	AP_F4(mav4CameraPosition.m_Vector)[0] = 0.0f;
	AP_F4(mav4CameraPosition.m_Vector)[1] = 0.0f;
	AP_F4(mav4CameraPosition.m_Vector)[2] = 0.0f;
	AP_F4(mav4CameraPosition.m_Vector)[3] = 1.0f;
	GameCamera *pCameraInstance = GameCamera::GetInstance();
	if (pCameraInstance != nullptr) {
		MAm4 m4CameraMatrix = pCameraInstance->GetCameraMatrix();
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(mav4CameraFacingVector.m_Vector)[lane] = AP_F4(m4CameraMatrix.m_Matrix.col[2])[lane] * -1.0f;
			AP_F4(mav4CameraPosition.m_Vector)[lane] = AP_F4(m4CameraMatrix.m_Matrix.col[3])[lane];
		}
	}
	tVehicleModelUID vehicleModelUIDArray[16];
	memset(vehicleModelUIDArray, 0, sizeof(vehicleModelUIDArray));
	// virtual call (vtable slot 9) on the vehicle specification manager singleton
	unsigned int numberOfLoadedVehicles = ((IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1])->GetLoadedVehiclesList(vehicleModelUIDArray, 0x10);
	fuz__fixed_map_tVehicleModelUID__float__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_ loadedPreferredVehiclesWithSignificanceScore;
	fuz__fixed_map_tVehicleModelUID__bool__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_ loadedPreferredVehiclesWithHotSwappable;
	memset(&loadedPreferredVehiclesWithSignificanceScore, 0, sizeof(loadedPreferredVehiclesWithSignificanceScore));
	memset(&loadedPreferredVehiclesWithHotSwappable, 0, sizeof(loadedPreferredVehiclesWithHotSwappable));
	// inlined fixed_map constructors
	fixed_list_node_pointers *scoreEnd = &loadedPreferredVehiclesWithSignificanceScore.m_list.m_end;
	fixed_list_node_pointers *hotSwapEnd = &loadedPreferredVehiclesWithHotSwappable.m_list.m_end;
	loadedPreferredVehiclesWithSignificanceScore.m_list.m_allocator.m_num_freed = 0;
	loadedPreferredVehiclesWithSignificanceScore.m_list.m_allocator.m_size = 0;
	loadedPreferredVehiclesWithSignificanceScore.m_list.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(&loadedPreferredVehiclesWithSignificanceScore.m_list.m_allocator.m_array);
	scoreEnd->next = scoreEnd;
	scoreEnd->prev = scoreEnd;
	loadedPreferredVehiclesWithHotSwappable.m_list.m_allocator.m_num_freed = 0;
	loadedPreferredVehiclesWithHotSwappable.m_list.m_allocator.m_size = 0;
	loadedPreferredVehiclesWithHotSwappable.m_list.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(&loadedPreferredVehiclesWithHotSwappable.m_list.m_allocator.m_array);
	hotSwapEnd->next = hotSwapEnd;
	hotSwapEnd->prev = hotSwapEnd;
	for (unsigned int vehicleModelUIDArrayIndex = 0; vehicleModelUIDArrayIndex < numberOfLoadedVehicles; vehicleModelUIDArrayIndex++) {
		CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
		if (vehicleManager->IsRequired(vehicleModelUIDArray[vehicleModelUIDArrayIndex])) {
			continue;
		}
		if (((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->IsNominated(vehicleModelUIDArray[vehicleModelUIDArrayIndex])) {
			continue;
		}
		loadedPreferredVehiclesWithSignificanceScore[vehicleModelUIDArray[vehicleModelUIDArrayIndex]] = 0.0f;
		tVehicleModelUID newType = FindBestSwapMatchBySize(vehicleModelUIDArray[vehicleModelUIDArrayIndex]);
		loadedPreferredVehiclesWithHotSwappable[vehicleModelUIDArray[vehicleModelUIDArrayIndex]] = newType != tVehicleModelUID_Invalid;
	}
	for (unsigned int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleTypeIndex].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			CAutoPtr_IVehicle_int_ pVehicle = aiVehicle.vehicleAutoPtr();
			CAutoPtr_const_IVehicleSpecification_int_ specification;
			if (pVehicle.m_pPointer == nullptr) {
				specification.m_pPointer = aiVehicle.GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer;
			}
			else {
				specification = pVehicle.m_pPointer->GetSpecification();
			}
			tVehicleModelUID currentVehiclesUID = ((CVehicleSpecification *)specification.m_pPointer)->GetVehicleType();
			auto er = loadedPreferredVehiclesWithSignificanceScore.equal_range(currentVehiclesUID);
			// inlined fixed_map::find: equal_range, empty range -> end()
			fixed_list_node_pointers *found = er.first.debug.ptr;
			if (er.first.debug.ptr == er.second.debug.ptr) {
				found = scoreEnd;
			}
			if (found == scoreEnd) {
				continue;
			}
			MAreal inFrontOfCameraScoringDistance = 400.0f;
			if (loadedPreferredVehiclesWithHotSwappable[currentVehiclesUID] != false) {
				inFrontOfCameraScoringDistance = 200.0f;
			}
			MAv4 vehiclePosition = aiVehicle.position();
			float delta[4];
			for (int lane = 0; lane < 4; lane++) {
				delta[lane] = AP_F4(vehiclePosition.m_Vector)[lane] - AP_F4(mav4CameraPosition.m_Vector)[lane];
			}
			float facing = delta[0] * AP_F4(mav4CameraFacingVector.m_Vector)[0] + delta[1] * AP_F4(mav4CameraFacingVector.m_Vector)[1];
			facing = facing + delta[2] * AP_F4(mav4CameraFacingVector.m_Vector)[2];
			facing = facing + delta[3] * AP_F4(mav4CameraFacingVector.m_Vector)[3];
			MAreal cameraPositionToCivVehiclePositionDistanceSquared = delta[0] * delta[0] + delta[1] * delta[1];
			cameraPositionToCivVehiclePositionDistanceSquared = cameraPositionToCivVehiclePositionDistanceSquared + delta[2] * delta[2];
			cameraPositionToCivVehiclePositionDistanceSquared = cameraPositionToCivVehiclePositionDistanceSquared + delta[3] * delta[3];
			MAreal significanceScore;
			if (0.0f < facing) {
				significanceScore = inFrontOfCameraScoringDistance * inFrontOfCameraScoringDistance - cameraPositionToCivVehiclePositionDistanceSquared;
			}
			else {
				significanceScore = 10000.0f - cameraPositionToCivVehiclePositionDistanceSquared;
			}
			if (significanceScore < 10.0f) {
				significanceScore = 10.0f;
			}
			MAreal &scoreEntry = loadedPreferredVehiclesWithSignificanceScore[currentVehiclesUID];
			scoreEntry = scoreEntry + significanceScore;
		}
	}
	// find the smallest score (first one wins ties)
	fixed_list_node_pointers *first = scoreEnd->next;
	tVehicleModelUID leastSignificantCiv;
	if (first == scoreEnd) {
		// PS2 (asm 0x10fad0): with an empty map it returns the uninitialised stack word after m_end
		// (the empty less<> comparator); no defined value exists, the port returns 0.
		leastSignificantCiv = (tVehicleModelUID)0;
	}
	else {
		auto *firstEntry = reinterpret_cast<fixed_list_node_pair_const_tVehicleModelUID_float__ *>(first);
		leastSignificantCiv = firstEntry->value.first;
		MAreal smallestSignificanceScore = firstEntry->value.second;
		for (fixed_list_node_pointers *iter = first; iter != scoreEnd; iter = iter->next) {
			auto *entry = reinterpret_cast<fixed_list_node_pair_const_tVehicleModelUID_float__ *>(iter);
			if (entry->value.second < smallestSignificanceScore) {
				leastSignificantCiv = entry->value.first;
				smallestSignificanceScore = entry->value.second;
			}
		}
	}
	// the two maps' destructors walk their (trivially destructible) nodes: no effect
	return leastSignificantCiv;
}

// 0x10fba0 AIManagerClass::AIManagerCharacterDelete
void AIManagerClass::AIManagerCharacterDelete(struct AIManagerCharacterClass &AIManagerCharacter) {
	AIVehicleClass *characterVehicle = nullptr;
	bool vehicleFound = false;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			CAutoPtr_ICharacter_int_ character = AIManagerCharacter.AIManagerCharacterCharacterAutoPtr();
			CAutoPtr_IVehicle_int_ vehicle = character.m_pPointer->GetVehicle();
			CAutoPtr_const_IVehicle_int_ constVehicle;
			constVehicle.m_pPointer = vehicle.m_pPointer;
			if (aiVehicle.isVehicle(constVehicle)) {
				vehicleFound = true;
				characterVehicle = &aiVehicle;
			}
		}
	}
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(&AIManagerCharacter), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
	CAutoPtr_CCharacter_int_ pedestrian;
	pedestrian.m_pPointer = static_cast<CCharacter *>(AIManagerCharacter.AIManagerCharacterCharacterAutoPtr().m_pPointer);
	if (pedestrian.m_pPointer != nullptr) {
		MovingObjectManagerElementClass element;
		element.m_type = MovingObjectManagerTypeCharacter;
		element.m_ptr.m_pPointer = static_cast<IMovingObject *>(pedestrian.m_pPointer);
		((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->removeMovingObject(element);
		CAutoPtr_CCharacter_int_ unregisterCharacter = pedestrian;
		((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->unregisterCharacter(unregisterCharacter);
		AIManagerCharacter.release();
	}
	m_AIManagerCharacterList.remove(AIManagerCharacter);
	if (!vehicleFound || characterVehicle->AIVehicleGetIsBorrowed()) {
		return;
	}
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass vehicleElement;
	if (characterVehicle->vehicleAutoPtr().m_pPointer == nullptr) {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(characterVehicle->GetVirtualVehiclePtr());
	}
	else {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(characterVehicle->vehicleAutoPtr().m_pPointer);
	}
	vehicleElement.m_type = MovingObjectManagerTypeVehicle;
	movingObjectManager->removeMovingObject(vehicleElement);
	m_AICivilianCarManagerAutoPtr->AICivilianCarManagerRemoveAIVehicle(characterVehicle, m_AICivilianRoadMapAutoPtr);
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(characterVehicle), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass *listedVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			if (listedVehicle == characterVehicle) {
				if (m_AIManagerCharacterSetGroundInfoAIVehiclePtr == characterVehicle) {
					m_AIManagerCharacterSetGroundInfoAIVehiclePtr = nullptr;
				}
				if (m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr == listedVehicle) {
					m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
				}
				if (m_pTheRareVehicle == listedVehicle) {
					m_pTheRareVehicle = nullptr;
				}
				listedVehicle->release();
				fixed_list_node_pointers *previous = node->prev;
				fixed_list_node_pointers *next = node->next;
				previous->next = next;
				next->prev = previous;
				listedVehicle->~AIVehicleClass();
				auto &vehicleList = m_AIVehicleList[vehicleType];
				node->prev = vehicleList.m_allocator.m_next_free;
				vehicleList.m_allocator.m_next_free = node;
				vehicleList.m_allocator.m_num_freed = vehicleList.m_allocator.m_num_freed + 1;
				vehicleList.m_allocator.m_size = vehicleList.m_allocator.m_size - 1;
				return;
			}
		}
	}
}

// 0x10fef8 AIManagerClass::AIManagerCharacterDelete
void AIManagerClass::AIManagerCharacterDelete(struct ICharacter *&characterAutoPtr) {
	fixed_list_node_pointers *listEnd = &m_AIManagerCharacterList.m_end;
	fixed_list_node_pointers *found = listEnd;
	for (fixed_list_node_pointers *node = listEnd->next; node != listEnd && found == listEnd; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (character.AIManagerCharacterCharacterAutoPtr().m_pPointer == characterAutoPtr) {
			found = node;
		}
	}
	if (found != listEnd) {
		AIManagerCharacterDelete(static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(found)->value);
	}
}

// 0x10ffb0 AIManagerClass::AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll
void AIManagerClass::AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(bool includingBorrowed, bool includingHasEverBorrowed) {
	for (unsigned int listIndex = 0; listIndex < 9; listIndex++) {
		unsigned int position = 0;
		while (position < m_AIVehicleList[listIndex].m_allocator.m_size) {
			fixed_list_node_pointers *node = m_AIVehicleList[listIndex].m_end.next;
			for (unsigned int skip = position; skip != 0; skip--) {
				node = node->next;
			}
			AIVehicleClass *aiVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			bool deleteVehicle = !aiVehicle->AIVehicleGetIsBorrowed() || includingBorrowed;
			if (aiVehicle->AIVehicleGetHasEverBeenBorrowed()) {
				deleteVehicle = includingHasEverBorrowed && deleteVehicle;
			}
			if (deleteVehicle) {
				AIVehicleAutoPtrClass vehicleToDelete = aiVehicle;
				for (unsigned int vehicleType = Civilian; vehicleType < NumberOf; vehicleType++) {
					unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles((Enum)vehicleType);
					bool deleted = false;
					for (unsigned int index = 0; index < numberOfVehicles; index++) {
						AIVehicleAutoPtrClass candidate = AIManagerAIVehicle((Enum)vehicleType, index);
						if (vehicleToDelete == candidate) {
							AIManagerAIVehicleDelete(vehicleToDelete, (Enum)vehicleType);
							vehicleToDelete = nullptr;
							deleted = true;
							break;
						}
					}
					if (deleted) {
						break;
					}
				}
			}
			else {
				position = position + 1;
			}
		}
	}
	while (m_AIManagerCharacterList.m_allocator.m_size != 0) {
		AIManagerCharacterDelete(static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(m_AIManagerCharacterList.m_end.next)->value);
	}
}

// 0x1101a8 AIManagerClass::clearClimbingCharacter
void AIManagerClass::clearClimbingCharacter() {
	CAutoPtr_ICharacter_int_ noCharacter;
	noCharacter.m_pPointer = nullptr;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.setClimbingCharacter(noCharacter);
		}
	}
	fixed_list_node_pointers *externalEnd = &m_externalAIVehicleList.m_end;
	for (fixed_list_node_pointers *node = externalEnd->next; node != externalEnd; node = node->next) {
		static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.setClimbingCharacter(noCharacter);
	}
}

// 0x110280 AIManagerClass::setWeaponDischarged
void AIManagerClass::setWeaponDischarged(MAv4ref position, MAv4ref direction) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIVehicleListIterator;
	// MAreal result;
	// struct MAv4 weaponDischargedPositionToAIVehiclePositionDirectionUnit;
	// MAreal dummy;
  float fVar1;
  float fVar2;
  MAv4 position2;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *end;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float direction_x;
  float direction_y;
  float direction_z;
  float fVar13;
  
  direction_x = AP_F4(direction.m_Vector)[0];
  direction_y = AP_F4(direction.m_Vector)[1];
  direction_z = AP_F4(direction.m_Vector)[2];
  fVar13 = vu0_rsqrt(1.0f, direction_x * direction_x + direction_y * direction_y + direction_z * direction_z);
  end = &this->m_AIVehicleList[0].m_end;
  pfVar4 = this->m_AIVehicleList[0].m_end.next;
  if (pfVar4 != end) {
    fVar1 = 6400.0f;
    fVar2 = 0.70710677f;
    do {
      position2 = ((fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *)(pfVar4))->value.AIVehicleClass::position();
      fVar7 = AP_F4(position2.m_Vector)[0] - AP_F4(position.m_Vector)[0];
      fVar8 = AP_F4(position2.m_Vector)[1] - AP_F4(position.m_Vector)[1];
      fVar9 = AP_F4(position2.m_Vector)[2] - AP_F4(position.m_Vector)[2];
      fVar6 = fVar7 * fVar7 + fVar8 * fVar8 + fVar9 * fVar9;
      if (fVar6 < fVar1) {
        if (1e-05f < fVar6) {
          fVar6 = vu0_rsqrt(1.0f, fVar6);
          fVar7 = fVar7 * fVar6;
          fVar8 = fVar8 * fVar6;
          fVar9 = fVar9 * fVar6;
        }
        else {
          fVar9 = 0.0f;
          fVar7 = 0.0f;
          fVar8 = 1.0f;
        }
        if (fVar2 < direction_x * fVar13 * fVar7 + direction_y * fVar13 * fVar8 + direction_z * fVar13 * fVar9) {
          ((fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *)(pfVar4))->value.AIVehicleClass::setWeaponDischargedTowards();
          pfVar4 = pfVar4->next;
        }
        else {
          pfVar4 = pfVar4->next;
        }
      }
      else {
        pfVar4 = pfVar4->next;
      }
    } while (pfVar4 != end);
  }
  return;
}

// 0x110400 AIManagerClass::AIManagerAIVehiclesInCylinder
unsigned int AIManagerClass::AIManagerAIVehiclesInCylinder(Enum vehicleType, struct AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize) {
	unsigned int numberOfAIVehiclesInCylinder = 0;
	float centreX = position.m_x;
	float centreZ = position.m_z;
	fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
	for (fixed_list_node_pointers *node = listEnd->next;
		node != listEnd && numberOfAIVehiclesInCylinder < inCylinderAIVehicleAutoPtrArraySize;
		node = node->next) {
		AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		MAv4 vehiclePosition = aiVehicle.position();
		if (position.m_y - heightTolerance < AP_F4(vehiclePosition.m_Vector)[1]
			&& AP_F4(vehiclePosition.m_Vector)[1] < position.m_y + heightTolerance) {
			float dx = centreX - AP_F4(vehiclePosition.m_Vector)[0];
			float dz = centreZ - AP_F4(vehiclePosition.m_Vector)[2];
			if (dx * dx + dz * dz < radiusSquared) {
				numberOfAIVehiclesInCylinder = numberOfAIVehiclesInCylinder + 1;
				*inCylinderAIVehicleAutoPtrArray = &aiVehicle;
				inCylinderAIVehicleAutoPtrArray = inCylinderAIVehicleAutoPtrArray + 1;
			}
		}
	}
	return numberOfAIVehiclesInCylinder;
}

// 0x110598 AIManagerClass::acquirableVehicleManagerNumberOfVehicles
unsigned int AIManagerClass::acquirableVehicleManagerNumberOfVehicles() {
	unsigned int numberOfVehicles = 0;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			unsigned int available = 0;
			if (aiVehicle.vehicleAutoPtr__c().m_pPointer != nullptr) {
				available = !aiVehicle.AIVehicleGetIsBorrowed();
			}
			numberOfVehicles = available + numberOfVehicles;
		}
	}
	return numberOfVehicles;
}

// 0x110668 AIManagerClass::acquirableVehicleManagerVehicle
struct CAutoPtr_IVehicle_int_ AIManagerClass::acquirableVehicleManagerVehicle(unsigned int index) {
	unsigned int counter = 0;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			bool available = false;
			if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
				available = !aiVehicle.AIVehicleGetIsBorrowed();
			}
			if (available) {
				bool wanted = index == counter;
				counter = counter + 1;
				if (wanted) {
					return aiVehicle.vehicleAutoPtr();
				}
			}
		}
	}
	CAutoPtr_IVehicle_int_ none;
	none.m_pPointer = nullptr;
	return none;
}

// 0x110758 AIManagerClass::acquirableVehicleManagerReturnVehicle
void AIManagerClass::acquirableVehicleManagerReturnVehicle(struct CAutoPtr_IVehicle_int_ &vehicleAutoPtr) {
	CAutoPtr_IVehicle_int_ vehicle = vehicleAutoPtr;
	Enum vehicleType = NumberOf;
	AIVehicleAutoPtrClass aiVehicle = nullptr;
	if (vehicle.m_pPointer != nullptr) {
		for (unsigned int type = Civilian; type < NumberOf; type++) {
			aiVehicle = AIManagerAIVehicle((Enum)type, vehicle);
			if (aiVehicle != nullptr) {
				vehicleType = (Enum)type;
				break;
			}
		}
	}
	if (aiVehicle == nullptr || !aiVehicle->AIVehicleGetIsBorrowed()) {
		return;
	}
	if (vehicleType == Civilian) {
		m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = aiVehicle;
	}
	aiVehicle->AIVehicleSetIsBorrowed(false);
	SVehicleManipulationPacket vehicleManipulationPacket;
	vehicleManipulationPacket.fBurnout = 0.0f;
	vehicleManipulationPacket.fHornVolume = 0.0f;
	vehicleManipulationPacket.fLeanFB = 0.0f;
	vehicleManipulationPacket.bHandbrake = false;
	vehicleManipulationPacket.bNitro = false;
	vehicleManipulationPacket.bAction1 = false;
	vehicleManipulationPacket.bBrakeIsPressed = false;
	vehicleManipulationPacket.fThrust = 0.0f;
	vehicleManipulationPacket.fSteerValue = 0.0f;
	vehicleManipulationPacket.bHandbrake = aiVehicle->vehicleHandlingGetHandbrakeState();
	vehicleManipulationPacket.fBurnout = 0.0f;
	vehicleManipulationPacket.fHornVolume = 0.0f;
	vehicleManipulationPacket.fLeanFB = 0.0f;
	aiVehicle->vehicleSendManipulationPacket(vehicleManipulationPacket);
	MAv4 position = aiVehicle->position();
	MAv2 position2d;
	position2d.m_Vector.v[0] = AP_F4(position.m_Vector)[0];
	position2d.m_Vector.v[1] = AP_F4(position.m_Vector)[2];
	// asm 0x110888: the singleton is fetched before radius()
	ResidentAreaClass *residentArea = residentAreaGetSingleton();
	float radius = aiVehicle->radius();
	if (residentArea->residentAreaResident(position2d, radius, m_realVehiclePingOutRadius)) {
		return;
	}
	vehicleAutoPtr.m_pPointer = nullptr;
	for (unsigned int type = Civilian; type < NumberOf; type++) {
		unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles((Enum)type);
		for (unsigned int index = 0; index < numberOfVehicles; index++) {
			AIVehicleAutoPtrClass candidate = AIManagerAIVehicle((Enum)type, index);
			if (aiVehicle == candidate) {
				AIManagerAIVehicleDelete(aiVehicle, (Enum)type);
				return;
			}
		}
	}
}

// 0x110958 AIManagerClass::residentAreaDependantEventLeftResidentArea
void AIManagerClass::residentAreaDependantEventLeftResidentArea(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr) {
	using VehicleNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
	for (unsigned int vehicleType = Civilian; vehicleType < NumberOf; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass *aiVehicle = &static_cast<VehicleNode *>(node)->value;
			if (static_cast<ResidentAreaDependantAutoPtrClass>(aiVehicle) != residentAreaDependantAutoPtr) {
				continue;
			}
			if (aiVehicle->AIVehicleGetIsBorrowed()) {
				return;
			}
			CAutoPtr_ICharacter_int_ driver;
			driver.m_pPointer = nullptr;
			if (aiVehicle->vehicleAutoPtr().m_pPointer != nullptr) {
				driver = aiVehicle->vehicleAutoPtr().m_pPointer->GetDriver();
			}
			CAutoPtr_ICharacter_int_ passenger;
			passenger.m_pPointer = nullptr;
			if (aiVehicle->vehicleAutoPtr().m_pPointer != nullptr) {
				passenger = aiVehicle->vehicleAutoPtr().m_pPointer->GetPassenger(EVehicleDoor_FrontRight);
			}
			bool canDelete = true;
			if (driver.m_pPointer != nullptr) {
				canDelete = driver.m_pPointer->GetEnteringVehicle().m_pPointer == nullptr;
			}
			if (passenger.m_pPointer != nullptr && passenger.m_pPointer->GetEnteringVehicle().m_pPointer != nullptr) {
				canDelete = false;
			}
			if (canDelete) {
				AIVehicleAutoPtrClass vehicleToDelete = aiVehicle;
				AIManagerAIVehicleDelete(vehicleToDelete, (Enum)vehicleType);
			}
			return;
		}
	}
	fixed_list_node_pointers *characterListEnd = &m_AIManagerCharacterList.m_end;
	for (fixed_list_node_pointers *node = characterListEnd->next; node != characterListEnd; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (static_cast<ResidentAreaDependantAutoPtrClass>(&character) != residentAreaDependantAutoPtr) {
			continue;
		}
		bool canDelete = true;
		for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
			fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
			for (fixed_list_node_pointers *vehicleNode = listEnd->next; vehicleNode != listEnd; vehicleNode = vehicleNode->next) {
				AIVehicleClass &aiVehicle = static_cast<VehicleNode *>(vehicleNode)->value;
				if (character.AIManagerCharacterCharacterAutoPtr().m_pPointer != nullptr) {
					CAutoPtr_IVehicle_int_ vehicle = character.AIManagerCharacterCharacterAutoPtr().m_pPointer->GetVehicle();
					CAutoPtr_const_IVehicle_int_ constVehicle;
					constVehicle.m_pPointer = vehicle.m_pPointer;
					if (aiVehicle.isVehicle(constVehicle) && aiVehicle.AIVehicleGetIsBorrowed()) {
						canDelete = false;
					}
				}
			}
		}
		if (canDelete) {
			AIManagerCharacterDelete(character);
		}
		return;
	}
}

// 0x110cc0 AIManagerClass::GetNearbyActiveVirtualVehicles
uint32 AIManagerClass::GetNearbyActiveVirtualVehicles(MAv4ref v4Position, struct CAutoPtr_AIVirtualVehicleClass_int_ *virtualVehiclePtrList, uint32 virtualVehiclePtrListSize, MAreal maxRadiusToConsider) {
	struct Entry {
		AIVirtualVehicleClass *virtualVehicle;
		float distanceSquared;
	};
	Entry entries[33];
	unsigned int size = 0;
	float radiusSquared = maxRadiusToConsider * maxRadiusToConsider;
	float zero = 0.0f;
	fixed_list_node_pointers *listEnd = &m_AIVehicleList[0].m_end;
	for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
		AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
			continue;
		}
		MAv4 vehiclePosition = aiVehicle.position();
		float dx = AP_F4(vehiclePosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(vehiclePosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(vehiclePosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(vehiclePosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
		if (!(maxRadiusToConsider == zero || distanceSquared < radiusSquared)) {
			continue;
		}
		Entry candidate;
		candidate.virtualVehicle = aiVehicle.GetVirtualVehiclePtr();
		candidate.distanceSquared = distanceSquared;
		// upper bound: first entry strictly further away than the candidate
		unsigned int at = 0;
		while (at < size && !(candidate.distanceSquared < entries[at].distanceSquared)) {
			at++;
		}
		if (size == virtualVehiclePtrListSize) {
			if (at == size) {
				continue;
			}
			size = size - 1;
		}
		for (unsigned int move = size; move > at; move--) {
			entries[move] = entries[move - 1];
		}
		entries[at] = candidate;
		size = size + 1;
	}
	for (unsigned int i = 0; i < size; i++) {
		virtualVehiclePtrList[i].m_pPointer = entries[i].virtualVehicle;
	}
	return size;
}

// 0x110e70 AIManagerClass::DevirtualiseVVAtRiskOfBeingShot
void AIManagerClass::DevirtualiseVVAtRiskOfBeingShot(MAv4ref shotFiredFromPosition, MAv4ref shotFiredDirection) {
	AIVehicleClass *vehicleAtRisk = nullptr;
	const float closestDistance = 0.0f;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
				continue;
			}
			MAv4 vehiclePosition = aiVehicle.position();
			float *position = AP_F4(vehiclePosition.m_Vector);
			float *from = AP_F4(shotFiredFromPosition.m_Vector);
			float *direction = AP_F4(shotFiredDirection.m_Vector);
			float along0 = (position[0] - from[0]) * direction[0];
			float along1 = (position[1] - from[1]) * direction[1];
			float along2 = (position[2] - from[2]) * direction[2];
			float along3 = (position[3] - from[3]) * direction[3];
			float shotDistance = along0 + along1 + along2 + along3;
			if (shotDistance <= closestDistance) {
				continue;
			}
			float toShot0 = (from[0] + direction[0] * shotDistance) - position[0];
			float toShot1 = (from[1] + direction[1] * shotDistance) - position[1];
			float toShot2 = (from[2] + direction[2] * shotDistance) - position[2];
			float toShot3 = (from[3] + direction[3] * shotDistance) - position[3];
			AIVirtualVehicleClass *virtualVehicle = aiVehicle.GetVirtualVehiclePtr();
			float *axisX = AP_F4(virtualVehicle->m_mam4CurrentTransformationMatrix.m_Matrix.col[0]);
			float *axisY = AP_F4(virtualVehicle->m_mam4CurrentTransformationMatrix.m_Matrix.col[1]);
			float *axisZ = AP_F4(virtualVehicle->m_mam4CurrentTransformationMatrix.m_Matrix.col[2]);
			float *size = AP_F4(virtualVehicle->m_v3Size.m_Vector);
			float projZ = (axisZ[0] * toShot0 + axisZ[1] * toShot1 + axisZ[2] * toShot2 + axisZ[3] * toShot3)
				/ (axisZ[0] * axisZ[0] + axisZ[1] * axisZ[1] + axisZ[2] * axisZ[2] + axisZ[3] * axisZ[3]);
			float projX = (axisX[0] * toShot0 + axisX[1] * toShot1 + axisX[2] * toShot2 + axisX[3] * toShot3)
				/ (axisX[0] * axisX[0] + axisX[1] * axisX[1] + axisX[2] * axisX[2] + axisX[3] * axisX[3]);
			float projY = (axisY[0] * toShot0 + axisY[1] * toShot1 + axisY[2] * toShot2 + axisY[3] * toShot3)
				/ (axisY[0] * axisY[0] + axisY[1] * axisY[1] + axisY[2] * axisY[2] + axisY[3] * axisY[3]);
			float offsetX = axisX[0] * projX * axisX[0] * projX + axisX[1] * projX * axisX[1] * projX
				+ axisX[2] * projX * axisX[2] * projX + axisX[3] * projX * axisX[3] * projX;
			if (size[0] * 0.5f <= fabsf(offsetX)) {
				continue;
			}
			float offsetY = axisY[0] * projY * axisY[0] * projY + axisY[1] * projY * axisY[1] * projY
				+ axisY[2] * projY * axisY[2] * projY + axisY[3] * projY * axisY[3] * projY;
			if (size[1] * 0.5f <= fabsf(offsetY)) {
				continue;
			}
			float offsetZ = axisZ[0] * projZ * axisZ[0] * projZ + axisZ[1] * projZ * axisZ[1] * projZ
				+ axisZ[2] * projZ * axisZ[2] * projZ + axisZ[3] * projZ * axisZ[3] * projZ;
			if (size[2] * 0.5f <= fabsf(offsetZ)) {
				continue;
			}
			if (shotDistance < 1e+09f) {
				vehicleAtRisk = &aiVehicle;
			}
		}
	}
	if (vehicleAtRisk != nullptr) {
		DevirtualiseAIVehicle(vehicleAtRisk);
	}
}

// 0x111200 AIManagerClass::TeleportUpdate
void AIManagerClass::TeleportUpdate() {
	// locals in the PS2 build (incl. inlined callees):
	// VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorDriving;
	// VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorParked;
	// unsigned int attractorTypeIndex;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// MAreal radiusToUse;
	// size_t size;
	AIManagerCurrentAttractorPtrArrayIndex = 0;
	for (unsigned int i = 0; i < 64; i++) {
		AIManagerAttractorPtrArray[0][i] = nullptr;
		AIManagerAttractorPtrArray[1][i] = nullptr;
		AIManagerNewAttractorPtrArray[i] = nullptr;
	}
	AIManagerNumberOfAttractorPtrs[0] = 0;
	AIManagerNumberOfAttractorPtrs[1] = 0;
	AIMAnagerNumberOfNewAttractorPtrs = 0;
	for (unsigned int attractorTypeIndex = 0; attractorTypeIndex < 7; attractorTypeIndex++) {
		// inlined fixed_list::clear(): pop_back m_size times (elements are plain pointers)
		auto &attractorList = AIManagerAttractorPtrListArray[attractorTypeIndex];
		for (size_t s = attractorList.m_allocator.m_size; s != 0; s--) {
			fixed_list_node_pointers *p = attractorList.m_end.prev;
			fixed_list_node_pointers *new_back = p->prev;
			p->prev = attractorList.m_allocator.m_next_free;
			attractorList.m_allocator.m_next_free = p;
			attractorList.m_allocator.m_num_freed = attractorList.m_allocator.m_num_freed + 1;
			attractorList.m_allocator.m_size = attractorList.m_allocator.m_size - 1;
			new_back->next = &attractorList.m_end;
			attractorList.m_end.prev = new_back;
		}
	}
	m_residentAreaChangedEvent = true;
	AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(false, false);
	m_AICivilianRoadMapAutoPtr->m_bPreviousSpoolDataIsValid = false;
	VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorDriving;
	VehicleSpecificationAutoPtrVectorClass AIManagerVehicleSpecificationAutoPtrVectorParked;
	memset(&AIManagerVehicleSpecificationAutoPtrVectorDriving, 0, sizeof(AIManagerVehicleSpecificationAutoPtrVectorDriving));
	memset(&AIManagerVehicleSpecificationAutoPtrVectorParked, 0, sizeof(AIManagerVehicleSpecificationAutoPtrVectorParked));
	AIManagerVehicleSpecificationAutoPtrVectorDriving.m_size = 0;
	AIManagerVehicleSpecificationAutoPtrVectorParked.m_size = 0;
	((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->generateAIManagerVehicleSpecificationAutoPtrVector(AIManagerVehicleSpecificationAutoPtrVectorDriving, AIManagerVehicleSpecificationAutoPtrVectorParked);
	AIPedestrianManager *pedestrianManager = (AIPedestrianManager *)_7hamster_g_aSingletons[0x26];
	pedestrianManager->RemoveAllPedestrians();
	MAreal radiusToUse = 5.0f;
	do {
		m_AICivilianRoadMapAutoPtr->GenerateSpecialCasePingRanges(radiusToUse);
		((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->MaximisePedestrianPopulation(radiusToUse);
		radiusToUse = radiusToUse * 1.5f;
	} while (radiusToUse < 20.0f);
	radiusToUse = 20.0f;
	do {
		m_AICivilianRoadMapAutoPtr->GenerateSpecialCasePingRanges(radiusToUse);
		maximisePopulationOfAIVehicles(AIManagerVehicleSpecificationAutoPtrVectorDriving, AIManagerVehicleSpecificationAutoPtrVectorParked);
		((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->MaximisePedestrianPopulation(radiusToUse);
		radiusToUse = radiusToUse * 1.1111112f;
	} while (radiusToUse < 200.0f);
	// the two vectors' destructors loop over their (trivially destructible) elements: no effect
}

// 0x1114a0 AIManagerClass::MaximisePedestrianPopulation
bool AIManagerClass::MaximisePedestrianPopulation() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSuccess;
	// MAreal radiusToUse;
  float fVar1;
  bool bVar2;
  bool bVar3;
  float fVar4;
  float radiusToUse2;
  
  bVar3 = false;
  this->m_residentAreaChangedEvent = true;
  this->m_AICivilianRoadMapAutoPtr->m_bPreviousSpoolDataIsValid = false;
  fVar1 = 20.0f;
  radiusToUse2 = 5.0f;
  do {
    ((AICivilianRoadMapClass *)(this->m_AICivilianRoadMapAutoPtr))->GenerateSpecialCasePingRanges(radiusToUse2);
    fVar4 = radiusToUse2 * 1.5f;
    bVar2 = ((AIPedestrianManager *)(_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager]))->MaximisePedestrianPopulation(radiusToUse2);
    if (bVar2) {
      bVar3 = true;
    }
    radiusToUse2 = fVar4;
  } while (fVar4 < fVar1);
  fVar1 = 200.0f;
  radiusToUse2 = 20.0f;
  do {
    ((AICivilianRoadMapClass *)(this->m_AICivilianRoadMapAutoPtr))->GenerateSpecialCasePingRanges(radiusToUse2);
    fVar4 = radiusToUse2 * 1.1111112f;
    bVar2 = ((AIPedestrianManager *)(_7hamster_g_aSingletons[ESingletonType_AIPedestrianManager]))->MaximisePedestrianPopulation(radiusToUse2);
    if (bVar2) {
      bVar3 = true;
    }
    radiusToUse2 = fVar4;
  } while (fVar4 < fVar1);
  return bVar3;
}

// 0x1115b8 AIManagerClass::AIManagerCivilianPingInVirtual
bool AIManagerClass::AIManagerCivilianPingInVirtual(int AIVehicleRandomSeed, struct AIVector3FloatClass position, struct AIVector3FloatClass tangentDirectionUnit, struct AIVector3FloatClass normalDirectionUnit, struct AIVector3FloatClass binormalDirectionUnit, struct AIVector3FloatClass velocity, struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, struct AI__Road__NormalLane__Class &roadNormalLane, AIExtremityEnum AIExtremity, ECharacterType characterType, bool characterGoingToGetOut, float characterTimeToGetOut, int tint, bool snapToTerrain) {
	// locals in the PS2 build (incl. inlined callees):
	// bool characterGoingToGetOut;
	// struct fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct AIVector3FloatClass &rhs;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_node_pointers *new_back;
	auto &vehicleList = m_AIVehicleList[Civilian];
	if (0x1f < vehicleList.m_allocator.m_size) {
		return false;
	}
	CAutoPtr_const_IVehicleSpecification_int_ specification = vehicleSpecificationAutoPtr;
	AIManagerVehicleListPushBack(vehicleList, AIVehicleRandomSeed, tint);
	CAutoPtr_IVehicle_int_ noVehicle;
	noVehicle.m_pPointer = nullptr;
	AIManagerVehicleListBack(vehicleList)->AIVehicleInitialise(noVehicle, specification, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, tint, false, false, true);
	auto &characterList = m_AIManagerCharacterList;
	if (characterList.m_allocator.m_size < 0x20) {
		{
			AIManagerCharacterClass temporaryCharacter;
			fixed_list_node_pointers *newNode = characterList.m_allocator.allocate(temporaryCharacter);
			fixed_list_node_pointers *last = characterList.m_end.prev;
			newNode->next = &characterList.m_end;
			newNode->prev = last;
			characterList.m_end.prev->next = newNode;
			characterList.m_end.prev = newNode;
		}
		AIManagerCharacterClass *newCharacter = &static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(characterList.m_end.prev)->value;
		if (newCharacter->AIManagerCharacterInitialise(AIManagerVehicleListBack(vehicleList), specification, characterGoingToGetOut, characterTimeToGetOut, characterType)) {
			residentAreaGetSingleton()->residentAreaAddResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(AIManagerVehicleListBack(vehicleList)), static_cast<ResidentAreaDependantEventAutoPtrClass>(this), m_realVehiclePingOutRadius, m_realVehiclePingInRadius, true);
			MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
			MovingObjectManagerElementClass element;
			element.m_type = MovingObjectManagerTypeVehicle;
			element.m_ptr.m_pPointer = static_cast<IMovingObject *>(AIVirtualVehicleClass___boost__get_pointer_AIVirtualVehicleClass_(AIManagerVehicleListBack(vehicleList)->GetVirtualVehiclePtr()));
			movingObjectManager->addMovingObject(element);
			m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAddAIVehicle(AIManagerVehicleListBack(vehicleList), &roadNormalLane, AIExtremity, true, true);
			AIManagerCharacterClass *backCharacter = &static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(characterList.m_end.prev)->value;
			residentAreaGetSingleton()->residentAreaAddResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(backCharacter), static_cast<ResidentAreaDependantEventAutoPtrClass>(this), m_realVehiclePingOutRadius, m_realVehiclePingInRadius, true);
			return true;
		}
		// inlined characterList.pop_back()
		fixed_list_node_pointers *p = characterList.m_end.prev;
		fixed_list_node_pointers *new_back = p->prev;
		static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(p)->value.~AIManagerCharacterClass();
		p->prev = characterList.m_allocator.m_next_free;
		characterList.m_allocator.m_next_free = p;
		characterList.m_allocator.m_num_freed = characterList.m_allocator.m_num_freed + 1;
		characterList.m_allocator.m_size = characterList.m_allocator.m_size - 1;
		new_back->next = &characterList.m_end;
		characterList.m_end.prev = new_back;
	}
	if (m_AIManagerCharacterSetGroundInfoAIVehiclePtr == AIManagerVehicleListBack(vehicleList)) {
		m_AIManagerCharacterSetGroundInfoAIVehiclePtr = nullptr;
	}
	if (m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr == AIManagerVehicleListBack(vehicleList)) {
		m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
	}
	if (m_pTheRareVehicle == AIManagerVehicleListBack(vehicleList)) {
		m_pTheRareVehicle = nullptr;
	}
	// inlined vehicleList.pop_back()
	fixed_list_node_pointers *p = vehicleList.m_end.prev;
	fixed_list_node_pointers *new_back = p->prev;
	static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(p)->value.~AIVehicleClass();
	p->prev = vehicleList.m_allocator.m_next_free;
	vehicleList.m_allocator.m_next_free = p;
	vehicleList.m_allocator.m_num_freed = vehicleList.m_allocator.m_num_freed + 1;
	vehicleList.m_allocator.m_size = vehicleList.m_allocator.m_size - 1;
	new_back->next = &vehicleList.m_end;
	vehicleList.m_end.prev = new_back;
	return false;
}

// 0x111998 AIManagerClass::AIManagerParkedCivilianPingInVirtual
bool AIManagerClass::AIManagerParkedCivilianPingInVirtual(int AIVehicleRandomSeed, struct AIVector3FloatClass position, struct AIVector3FloatClass tangentDirectionUnit, struct AIVector3FloatClass normalDirectionUnit, struct AIVector3FloatClass binormalDirectionUnit, struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, Enum vehicleType, int tint, bool snapToTerrain) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct AIVector3FloatClass &rhs;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	auto &vehicleList = m_AIVehicleList[vehicleType];
	if (0x1f < vehicleList.m_allocator.m_size) {
		return false;
	}
	AIManagerVehicleListPushBack(vehicleList, AIVehicleRandomSeed, tint);
	AIVector3FloatClass velocity;
	velocity.m_x = 0.0f;
	velocity.m_y = 0.0f;
	velocity.m_z = 0.0f;
	CAutoPtr_IVehicle_int_ noVehicle;
	noVehicle.m_pPointer = nullptr;
	AIManagerVehicleListBack(vehicleList)->AIVehicleInitialise(noVehicle, vehicleSpecificationAutoPtr, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, tint, false, false, true);
	residentAreaGetSingleton()->residentAreaAddResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(AIManagerVehicleListBack(vehicleList)), static_cast<ResidentAreaDependantEventAutoPtrClass>(this), m_realVehiclePingOutRadius, m_realVehiclePingInRadius, true);
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeVehicle;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(AIVirtualVehicleClass___boost__get_pointer_AIVirtualVehicleClass_(AIManagerVehicleListBack(vehicleList)->GetVirtualVehiclePtr()));
	movingObjectManager->addMovingObject(element);
	return true;
}

// 0x111c48 AIManagerClass::AIManagerParkedCivilianPingInReal
bool AIManagerClass::AIManagerParkedCivilianPingInReal(int AIVehicleRandomSeed, struct AIVector3FloatClass position, struct AIVector3FloatClass tangentDirectionUnit, struct AIVector3FloatClass normalDirectionUnit, struct AIVector3FloatClass binormalDirectionUnit, struct CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr, Enum vehicleType, int tint, bool snapToTerrain) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ vehicleAutoPtr;
	// struct AIVector3FloatClass &rhs;
	// struct fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	auto &vehicleList = m_AIVehicleList[vehicleType];
	if (0x1f < vehicleList.m_allocator.m_size) {
		return false;
	}
	AIVector3FloatClass velocity;
	velocity.m_x = 0.0f;
	velocity.m_y = 0.0f;
	velocity.m_z = 0.0f;
	CAutoPtr_IVehicle_int_ driver3VehicleAutoPtr = AIVehicleInitialiseCreateVehicle(vehicleSpecificationAutoPtr, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, snapToTerrain, tint);
	if (driver3VehicleAutoPtr.m_pPointer == nullptr) {
		return false;
	}
	driver3VehicleAutoPtr.m_pPointer->ForcePark(true);
	AIManagerVehicleListPushBack(vehicleList, AIVehicleRandomSeed, tint);
	AIManagerVehicleListBack(vehicleList)->AIVehicleInitialise(driver3VehicleAutoPtr, vehicleSpecificationAutoPtr, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, tint, false, false, true);
	residentAreaGetSingleton()->residentAreaAddResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(AIManagerVehicleListBack(vehicleList)), static_cast<ResidentAreaDependantEventAutoPtrClass>(this), m_realVehiclePingOutRadius, m_realVehiclePingInRadius, true);
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeVehicle;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(AIManagerVehicleListBack(vehicleList)->vehicleAutoPtr().m_pPointer);
	movingObjectManager->addMovingObject(element);
	AIManagerVehicleListBack(vehicleList)->vehicleSetPhysicsPriority(eVehicleControlCivAICruising);
	AIManagerVehicleListBack(vehicleList)->vehicleSetRenderingPriority(eVehicleControlCivAICruising);
	return true;
}

// 0x111fe8 AIManagerClass::VirtualiseAIVehicle
void AIManagerClass::VirtualiseAIVehicle(struct AIVehicleClass *AIVehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// bool foundAIManagerCharacter;
	// struct AIManagerCharacterClass *removeAIManagerCharacterPtr;
	// AICivilianCarAutoPtrClass civilianCarPtr;
	// struct AI__Civilian__Journey__Class *journey;
	// MAreal desiredWithinLaneOffset;
	// unsigned int AIManagerCharacterIndex;
	// unsigned int index;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIManagerCharacterListIterator;
	// unsigned int __n;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// struct fixed_list_node_pointers *ptrs;
	// struct AIVehicleClass *p;
	// struct CAutoPtr_ICharacter_int_ piCharacter;
	// struct CAutoPtr_CCharacter_int_ pCChar;
	// int32 civilianCarIndex;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	bool characterFound = false;
	AIManagerCharacterClass *foundCharacter = nullptr;
	unsigned int numberOfCharacters = m_AIManagerCharacterList.m_allocator.m_size;
	for (unsigned int characterIndex = 0; characterIndex < numberOfCharacters && !characterFound; characterIndex++) {
		fixed_list_node_pointers *node = m_AIManagerCharacterList.m_end.next;
		for (unsigned int skip = characterIndex; skip != 0; skip--) {
			node = node->next;
		}
		AIManagerCharacterClass *AIManagerCharacter = &static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		bool matches;
		if (AIManagerCharacter->GetAIVehicleAutoPtr().m_pPointer == AIVehicleAutoPtr) {
			matches = true;
		}
		else {
			matches = false;
			CAutoPtr_ICharacter_int_ character = AIManagerCharacter->AIManagerCharacterCharacterAutoPtr();
			if (character.m_pPointer != nullptr && character.m_pPointer->GetVehicle().m_pPointer != nullptr) {
				IVehicle *characterVehicle = character.m_pPointer->GetVehicle().m_pPointer;
				matches = characterVehicle == AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer;
			}
		}
		if (matches) {
			foundCharacter = AIManagerCharacter;
			characterFound = true;
		}
	}
	if (characterFound) {
		MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
		MovingObjectManagerElementClass element;
		element.m_type = MovingObjectManagerTypeCharacter;
		element.m_ptr.m_pPointer = static_cast<IMovingObject *>(foundCharacter->AIManagerCharacterCharacterAutoPtr().m_pPointer);
		movingObjectManager->removeMovingObject(element);
		CAutoPtr_CCharacter_int_ pCChar;
		pCChar.m_pPointer = static_cast<CCharacter *>(foundCharacter->AIManagerCharacterCharacterAutoPtr().m_pPointer);
		if (pCChar.m_pPointer != nullptr) {
			((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->unregisterCharacter(pCChar);
			foundCharacter->release();
		}
	}
	AI__Civilian__Journey__Class *journey = nullptr;
	MAreal desiredWithinLaneOffset = 0.0f;
	for (unsigned int index = m_AICivilianCarManagerAutoPtr->AICivilianCarManagerNumberOfAICivilianCars(); index-- != 0;) {
		AICivilianCarAutoPtrClass AICivilianCar = m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAICivilianCar(index);
		if (AICivilianCar->m_AIVehicleAutoPtr == AIVehicleAutoPtr) {
			desiredWithinLaneOffset = AICivilianCar->m_rWithinLaneOffset;
			journey = &AICivilianCar->m_journey;
			break;
		}
	}
	MovingObjectManagerElementClass vehicleElement;
	vehicleElement.m_type = MovingObjectManagerTypeVehicle;
	vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(AIVehicleAutoPtr->vehicleAutoPtr().m_pPointer);
	((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->removeMovingObject(vehicleElement);
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass virtualElement;
	virtualElement.m_type = MovingObjectManagerTypeVehicle;
	virtualElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(AIVirtualVehicleClass___boost__get_pointer_AIVirtualVehicleClass_(AIVehicleAutoPtr->GetVirtualVehiclePtr()));
	movingObjectManager->addMovingObject(virtualElement);
	AIVehicleAutoPtr->Virtualise(journey, desiredWithinLaneOffset);
}

// 0x112278 AIManagerClass::DevirtualiseAIVehicle
bool AIManagerClass::DevirtualiseAIVehicle(struct AIVehicleClass *AIVehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVirtualVehicleClass *pVirtualVehicle;
	// struct MAm4 oldTransformationMatrix;
	// struct MAm4 newTransformationMatrix;
	// struct MAm4 lerpedTransformationMatrix;
	// struct CAutoPtr_IVehicle_int_ vehicleAutoPtr;
	// MAreal result;
	// bool foundAIManagerCharacter;
	// AIManagerCharacterAutoPtrClass AIManagerCharacterAutoPtr;
	// struct IMovingObject &movingObject;
	// struct IMovingObject *pToCopy;
	// struct IMovingObject *from;
	// struct IMovingObject *p;
	// unsigned int AIManagerCharacterIndex;
	// unsigned int index;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIManagerCharacterListIterator;
	// unsigned int __n;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// struct fixed_list_node_pointers *ptrs;
	// struct AIVehicleClass *p;
	// struct CAutoPtr_ICharacter_int_ piDriverCharacter;
	AIVirtualVehicleClass *pVirtualVehicle = AIVehicleAutoPtr->GetVirtualVehiclePtr();
	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[0x25];
	// the frame difference is converted to float as an UNSIGNED int (asm: bltz / srl path); no clamp
	uint32_t stepFrames = (uint32_t)gameTime->m_nGameFrame - pVirtualVehicle->m_ui32StepGameFrame;
	MAreal ratio = ((float)stepFrames + gameTime->m_fStepFraction) * AIVehicleAutoPtr->m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
	MAm4 oldTransformationMatrix = pVirtualVehicle->m_mam4OldTransformationMatrix;
	MAm4 newTransformationMatrix = pVirtualVehicle->m_mam4NewTransformationMatrix;
	MAm4 lerpedTransformationMatrix = LinearInterpolate(oldTransformationMatrix, newTransformationMatrix, ratio, 1, 2);
	const float *lerped = (const float *)&lerpedTransformationMatrix;
	AIVector3FloatClass position;
	AIVector3FloatClass tangentDirectionUnit;
	AIVector3FloatClass normalDirectionUnit;
	AIVector3FloatClass binormalDirectionUnit;
	AIVector3FloatClass velocity;
	// position = column 3, tangent = column 2, normal = column 0, binormal = column 1
	position.m_x = lerped[12]; position.m_y = lerped[13]; position.m_z = lerped[14];
	tangentDirectionUnit.m_x = lerped[8]; tangentDirectionUnit.m_y = lerped[9]; tangentDirectionUnit.m_z = lerped[10];
	normalDirectionUnit.m_x = lerped[0]; normalDirectionUnit.m_y = lerped[1]; normalDirectionUnit.m_z = lerped[2];
	binormalDirectionUnit.m_x = lerped[4]; binormalDirectionUnit.m_y = lerped[5]; binormalDirectionUnit.m_z = lerped[6];
	MAv4 virtualVelocity = pVirtualVehicle->GetVelocity();
	velocity.m_x = AP_F4(virtualVelocity.m_Vector)[0];
	velocity.m_y = AP_F4(virtualVelocity.m_Vector)[1];
	velocity.m_z = AP_F4(virtualVelocity.m_Vector)[2];
	CAutoPtr_IVehicle_int_ vehicleAutoPtr = AIVehicleInitialiseCreateVehicle(pVirtualVehicle->m_piVehicleSpecification, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, false, pVirtualVehicle->m_i32Tint);
	if (vehicleAutoPtr.m_pPointer == nullptr) {
		AIManagerDeleteLeastSignificantVehicle(true);
		position.m_x = lerped[12]; position.m_y = lerped[13]; position.m_z = lerped[14];
		tangentDirectionUnit.m_x = lerped[8]; tangentDirectionUnit.m_y = lerped[9]; tangentDirectionUnit.m_z = lerped[10];
		normalDirectionUnit.m_x = lerped[0]; normalDirectionUnit.m_y = lerped[1]; normalDirectionUnit.m_z = lerped[2];
		AIVector3FloatClass binormalDirectionUnit2;
		binormalDirectionUnit2.m_x = lerped[4]; binormalDirectionUnit2.m_y = lerped[5]; binormalDirectionUnit2.m_z = lerped[6];
		MAv4 virtualVelocity2 = pVirtualVehicle->GetVelocity();
		AIVector3FloatClass velocity2;
		velocity2.m_x = AP_F4(virtualVelocity2.m_Vector)[0];
		velocity2.m_y = AP_F4(virtualVelocity2.m_Vector)[1];
		velocity2.m_z = AP_F4(virtualVelocity2.m_Vector)[2];
		vehicleAutoPtr = AIVehicleInitialiseCreateVehicle(pVirtualVehicle->m_piVehicleSpecification, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit2, velocity2, false, pVirtualVehicle->m_i32Tint);
		if (vehicleAutoPtr.m_pPointer == nullptr) {
			return false;
		}
	}
	IVehicle *vehicle = vehicleAutoPtr.m_pPointer;
	bool nightlights = pVirtualVehicle->m_bNightlightsOn != false;
	vehicle->ActivateLamp(PST_LHEADLIGHT, nightlights, true);
	vehicle->ActivateLamp(PST_RHEADLIGHT, nightlights, true);
	vehicle->ActivateLamp(PST_LSIDELIGHT, nightlights, true);
	vehicle->ActivateLamp(PST_RSIDELIGHT, nightlights, true);
	bool brakeLights = pVirtualVehicle->m_bBrakeLightsOn != false;
	vehicle->ActivateLamp(PST_LBRAKELIGHT, brakeLights, true);
	vehicle->ActivateLamp(PST_RBRAKELIGHT, brakeLights, true);
	if (pVirtualVehicle->m_bLeftIndicatorOn != false || pVirtualVehicle->m_bRightIndicatorOn != false) {
		// the PS2 code switches on all four indicators for either side
		vehicle->ActivateLamp(PST_FLINDICATOR, true, true);
		vehicle->ActivateLamp(PST_FRINDICATOR, true, true);
		vehicle->ActivateLamp(PST_BLINDICATOR, true, true);
		vehicle->ActivateLamp(PST_BRINDICATOR, true, true);
	}
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass element;
	element.m_type = MovingObjectManagerTypeVehicle;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(AIVirtualVehicleClass___boost__get_pointer_AIVirtualVehicleClass_(pVirtualVehicle));
	movingObjectManager->removeMovingObject(element);
	element.m_type = MovingObjectManagerTypeVehicle;
	element.m_ptr.m_pPointer = static_cast<IMovingObject *>(vehicle);
	((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->addMovingObject(element);
	AIVehicleAutoPtr->Devirtualise(vehicleAutoPtr);
	bool foundAIManagerCharacter = false;
	AIManagerCharacterClass *AIManagerCharacterAutoPtr = nullptr;
	unsigned int numberOfCharacters = m_AIManagerCharacterList.m_allocator.m_size;
	for (unsigned int AIManagerCharacterIndex = 0; AIManagerCharacterIndex < numberOfCharacters && !foundAIManagerCharacter; AIManagerCharacterIndex++) {
		fixed_list_node_pointers *node = m_AIManagerCharacterList.m_end.next;
		for (unsigned int skip = AIManagerCharacterIndex; skip != 0; skip--) {
			node = node->next;
		}
		AIManagerCharacterClass *AIManagerCharacter = &static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (AIManagerCharacter->GetAIVehicleAutoPtr().m_pPointer == AIVehicleAutoPtr) {
			AIManagerCharacterAutoPtr = AIManagerCharacter;
			foundAIManagerCharacter = true;
			AIManagerCharacter->Devirtualise();
		}
	}
	if (!foundAIManagerCharacter) {
		vehicle->ForcePark(true);
		return true;
	}
	CAutoPtr_ICharacter_int_ piDriverCharacter = AIManagerCharacterAutoPtr->AIManagerCharacterCharacterAutoPtr();
	if (piDriverCharacter.m_pPointer != nullptr) {
		static_cast<CCharacter *>(piDriverCharacter.m_pPointer)->m_data.m_materialSubstance = pVirtualVehicle->m_i32Tint;
		AIVehicleAutoPtr->vehicleSetPhysicsPriority(eVehicleControlCivAICruising);
		AIVehicleAutoPtr->vehicleSetRenderingPriority(eVehicleControlCivAICruising);
	}
	return true;
}

// 0x112c28 AIManagerNew
AIManagerAutoPtrClass AIManagerNew(int hamsterRandomSeed, struct AI__Atlas__Class &atlas, unsigned int maximumNumberOfAIVehicles, unsigned int maximumNumberOfParkedAIVehicles, unsigned int maximumNumberOfParkedAttractedCarAIVehicles, unsigned int maximumNumberOfParkedAttractedBusAIVehicles, unsigned int maximumNumberOfParkedAttractedBoatAIVehicles, unsigned int maximumNumberOfParkedAttractedBikeAIVehicles, unsigned int maximumNumberOfParkedAttractedLorryAIVehicles, unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles, unsigned int maximumNumberOfParkedAttractedGoKartAIVehicles, float realVehiclePingInRadius, float realVehiclePingOutRadius, float pedestrianPingInRadius, float pedestrianPingOutRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int maximumNumberOfParkedAttractedLorryAIVehicles;
	// unsigned int maximumNumberOfParkedAttractedTaxiAIVehicles;
	// creator_function_return_type p;
	auto *atlas__p = &atlas;
  AIManagerClass *this_;
  
                    /* end of inlined section */
  this_ = (AIManagerClass *)(hamster__CreateObject(ESingletonType_AIManager));
  _7hamster_g_aSingletons[0x29] = this_;
  ((AIManagerClass *)(this_))->AIManagerClass::AIManagerInitialise(hamsterRandomSeed, *(atlas__p), maximumNumberOfAIVehicles, maximumNumberOfParkedAIVehicles, maximumNumberOfParkedAttractedCarAIVehicles, maximumNumberOfParkedAttractedBusAIVehicles, maximumNumberOfParkedAttractedBoatAIVehicles, maximumNumberOfParkedAttractedBikeAIVehicles, maximumNumberOfParkedAttractedLorryAIVehicles, maximumNumberOfParkedAttractedTaxiAIVehicles, maximumNumberOfParkedAttractedGoKartAIVehicles, realVehiclePingInRadius, realVehiclePingOutRadius, pedestrianPingInRadius, pedestrianPingOutRadius);
  return this_;
}

// 0x112d40 AIManagerDelete
void AIManagerDelete(AIManagerAutoPtrClass &autoPtr) {
  autoPtr = (AIManagerAutoPtrClass)0x0;
  void_hamster__DeleteSingletonObjectVar_AIManagerClass_(ESingletonType_AIManager);
  return;
}

// 0x112d68 AIManagerDeleteLeastSignificantVehicle
bool AIManagerDeleteLeastSignificantVehicle(bool considerRealsOnly) {
  bool bVar1;
  
  if (AIManagerSingletonExists) {
    bVar1 = ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->AIManagerDeleteLeastSignificantVehicle(considerRealsOnly);
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x112da0 AIManagerAICivilianCarManagerAddVehicle
AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, struct AI__Road__NormalLane__Class &roadNormalLane, AIExtremityEnum AILaneExitAIExtremity, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn) {
	if (AIManagerSingletonExists) {
		return ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAICivilianCarManagerAddVehicle(vehicleAutoPtr, roadNormalLane, AILaneExitAIExtremity, AIVehicleRandomSeed, approximateWheelGroundHeight, useHorn);
	}
	return nullptr;
}

// 0x112df8 AIManagerAICivilianCarManagerAddVehicle
AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, struct AI__Civilian__Journey__Class &civilianJourney, int AIVehicleRandomSeed, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	if (AIManagerSingletonExists) {
		return ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAICivilianCarManagerAddVehicle(vehicleAutoPtr, civilianJourney, AIVehicleRandomSeed, approximateWheelGroundHeight, useHorn, journeyUpdatesAreRequired);
	}
	return nullptr;
}

// 0x112e50 AIManagerAICivilianCarManagerAddVehicle
AICivilianCarAutoPtrClass AIManagerAICivilianCarManagerAddVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, int AIVehicleRandomSeed, bool useHorn, bool journeyUpdatesAreRequired, struct AI__Atlas__Class &atlas) {
	if (AIManagerSingletonExists) {
		return ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAICivilianCarManagerAddVehicle(vehicleAutoPtr, AIVehicleRandomSeed, useHorn, journeyUpdatesAreRequired, atlas);
	}
	return nullptr;
}

// 0x112ea0 AIManagerAICivilianCarManagerRemoveVehicle
void AIManagerAICivilianCarManagerRemoveVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
  if (AIManagerSingletonExists) {
    ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->AIManagerAICivilianCarManagerRemoveVehicle(vehicleAutoPtr);
  }
  return;
}

// 0x112ee8 AIManagerCharacterDelete
void AIManagerCharacterDelete(struct ICharacter *&characterAutoPtr) {
	auto *characterAutoPtr__p = &characterAutoPtr;
  if (AIManagerSingletonExists) {
    ((AIManagerClass *)(_7hamster_g_aSingletons[0x29]))->AIManagerClass::AIManagerCharacterDelete(*characterAutoPtr__p);
  }
  return;
}

// 0x112f18 AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll
void AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(bool includingBorrowed, bool includingHasEverBorrowed) {
  if (AIManagerSingletonExists) {
    ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(includingBorrowed, includingHasEverBorrowed);
  }
  return;
}

// 0x112f70 AIManagerSetPedestrianPingInRadius
void AIManagerSetPedestrianPingInRadius(float pedestrianPingInRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// float pedestrianPingInRadius;
	// MAreal x;
	if (AIManagerSingletonExists) {
		AIManagerClass *manager = (AIManagerClass *)_7hamster_g_aSingletons[0x29];
		manager->m_pedestrianPingInRadius = pedestrianPingInRadius;
		if (1e-05f < fabsf(pedestrianPingInRadius)) {
			manager->m_reciprocalPedestrianPingInRadius = 1.0f / pedestrianPingInRadius;
		}
		else {
			manager->m_reciprocalPedestrianPingInRadius = 0.0f;
		}
		if (manager->m_AICivilianRoadMapAutoPtr != nullptr) {
			manager->m_AICivilianRoadMapAutoPtr->setMaximumRadius(AICivilianRoadMapAIPingTypePedestrian, pedestrianPingInRadius);
		}
	}
}

// 0x112ff8 AIManagerSetPedestrianPingOutRadius
void AIManagerSetPedestrianPingOutRadius(float pedestrianPingOutRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// float pedestrianPingOutRadius;
	// MAreal x;
  float *pfVar1;
  
  if (AIManagerSingletonExists) {
    pfVar1 = ((float *)&((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->m_reciprocalPedestrianPingOutRadius);
    ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->m_pedestrianPingOutRadius = pedestrianPingOutRadius;
    if (1e-05f < ABS(pedestrianPingOutRadius)) {
      *pfVar1 = 1.0f / pedestrianPingOutRadius;
      return;
    }
    *pfVar1 = 0.0f;
  }
  return;
}

// 0x113058 AIManagerClearClimbingCharacter
void AIManagerClearClimbingCharacter() {
  if (AIManagerSingletonExists) {
    ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->clearClimbingCharacter();
  }
  return;
}

// 0x113080 AIManagerSetWeaponDischarged
void AIManagerSetWeaponDischarged(MAv4ref position, MAv4ref direction) {
  if (AIManagerSingletonExists) {
    ((AIManagerClass *)(_7hamster_g_aSingletons[ESingletonType_AIManager]))->setWeaponDischarged(position, direction);
  }
  return;
}

// 0x1130b8 AIManagerAIVehiclesInCylinder
unsigned int AIManagerAIVehiclesInCylinder(struct AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AIVector3FloatClass &rhs;
	if (!AIManagerSingletonExists) {
		return 0;
	}
	AIVector3FloatClass positionCopy;
	positionCopy.m_x = position.m_x;
	positionCopy.m_y = position.m_y;
	positionCopy.m_z = position.m_z;
	return ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerAIVehiclesInCylinder(positionCopy, radiusSquared, heightTolerance, inCylinderAIVehicleAutoPtrArray, inCylinderAIVehicleAutoPtrArraySize);
}

// 0x113110 AIManagerGenerateDiscPingLocation
bool AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Lane__Class *&returnRoadLanePtr, struct AI__Road__NormalLane__Class *&returnRoadNormalLanePtr, struct AI__Road__PavementLane__Class *&returnRoadPavementLanePtr, struct AI__Road__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// float &returnLaneParameter;
	// struct HamsterRandomClass *hamsterRandomAutoPtr;
	auto *returnRoadPtr__p = &returnRoadPtr;
	auto *returnRoadLanePtr__p = &returnRoadLanePtr;
	auto *returnRoadNormalLanePtr__p = &returnRoadNormalLanePtr;
	auto *returnRoadPavementLanePtr__p = &returnRoadPavementLanePtr;
	auto *returnRoadParkingLanePtr__p = &returnRoadParkingLanePtr;
	auto *returnLaneDirection__p = &returnLaneDirection;
	auto *returnLaneParameter__p = &returnLaneParameter;
  bool bVar1;
  
  if (AIManagerSingletonExists) {
    bVar1 = ((AIManagerClass *)(_7hamster_g_aSingletons[0x29]))->AIManagerClass::AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingType, AICivilianRoadMapLane, *(returnRoadPtr__p), *(returnRoadLanePtr__p), *(returnRoadNormalLanePtr__p), *(returnRoadPavementLanePtr__p), *(returnRoadParkingLanePtr__p), *(returnLaneDirection__p), *(returnLaneParameter__p), hamsterRandomAutoPtr);
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x113190 AIManagerGenerateDoughnutPingLocation
bool AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Lane__Class *&returnRoadLanePtr, struct AI__Road__NormalLane__Class *&returnRoadNormalLanePtr, struct AI__Road__PavementLane__Class *&returnRoadPavementLanePtr, struct AI__Road__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// float &returnLaneParameter;
	// struct HamsterRandomClass *hamsterRandomAutoPtr;
	auto *returnRoadPtr__p = &returnRoadPtr;
	auto *returnRoadLanePtr__p = &returnRoadLanePtr;
	auto *returnRoadNormalLanePtr__p = &returnRoadNormalLanePtr;
	auto *returnRoadPavementLanePtr__p = &returnRoadPavementLanePtr;
	auto *returnRoadParkingLanePtr__p = &returnRoadParkingLanePtr;
	auto *returnLaneDirection__p = &returnLaneDirection;
	auto *returnLaneParameter__p = &returnLaneParameter;
  bool bVar1;
  
  if (AIManagerSingletonExists) {
    bVar1 = ((AIManagerClass *)(_7hamster_g_aSingletons[0x29]))->AIManagerClass::AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingType, AICivilianRoadMapLane, *(returnRoadPtr__p), *(returnRoadLanePtr__p), *(returnRoadNormalLanePtr__p), *(returnRoadPavementLanePtr__p), *(returnRoadParkingLanePtr__p), *(returnLaneDirection__p), *(returnLaneParameter__p), hamsterRandomAutoPtr);
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

// 0x113210 AIManagerAcquirableVehicleManagerNumberOfVehicles
unsigned int AIManagerAcquirableVehicleManagerNumberOfVehicles() {
	if (!AIManagerSingletonExists) {
		return 0;
	}
	// virtual call through the AcquirableVehicleManagerInterface base (vtable slot 4)
	return static_cast<AcquirableVehicleManagerInterface *>((AIManagerClass *)_7hamster_g_aSingletons[0x29])->acquirableVehicleManagerNumberOfVehicles();
}

// 0x113258 AIManagerAcquirableVehicleManagerVehicle
struct CAutoPtr_IVehicle_int_ AIManagerAcquirableVehicleManagerVehicle(unsigned int index) {
	if (!AIManagerSingletonExists) {
		CAutoPtr_IVehicle_int_ none;
		none.m_pPointer = nullptr;
		return none;
	}
	// virtual call through the AcquirableVehicleManagerInterface base (vtable slot 5)
	return static_cast<AcquirableVehicleManagerInterface *>((AIManagerClass *)_7hamster_g_aSingletons[0x29])->acquirableVehicleManagerVehicle(index);
}

// 0x1132a0 AIManagerAcquirableVehicleManagerMaximumDistance
float AIManagerAcquirableVehicleManagerMaximumDistance() {
	if (!AIManagerSingletonExists) {
		return AcquirableVehicleManager__defaultMaximumDistance();
	}
	// virtual call through the AcquirableVehicleManagerInterface base (vtable slot 3)
	return static_cast<AcquirableVehicleManagerInterface *>((AIManagerClass *)_7hamster_g_aSingletons[0x29])->acquirableVehicleManagerMaximumDistance();
}

// 0x1132f0 AIManagerAcquirableVehicleManagerBorrowVehicle
void AIManagerAcquirableVehicleManagerBorrowVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
	if (AIManagerSingletonExists) {
		// virtual call through the AcquirableVehicleManagerInterface base (vtable slot 7)
		static_cast<AcquirableVehicleManagerInterface *>((AIManagerClass *)_7hamster_g_aSingletons[0x29])->acquirableVehicleManagerBorrowVehicle(vehicleAutoPtr);
	}
}

// 0x113330 AIManagerAcquirableVehicleManagerReturnVehicle
void AIManagerAcquirableVehicleManagerReturnVehicle(struct CAutoPtr_IVehicle_int_ &vehicleAutoPtr) {
	if (AIManagerSingletonExists) {
		// virtual call through the AcquirableVehicleManagerInterface base (vtable slot 8)
		static_cast<AcquirableVehicleManagerInterface *>((AIManagerClass *)_7hamster_g_aSingletons[0x29])->acquirableVehicleManagerReturnVehicle(vehicleAutoPtr);
	}
}

// 0x113370 __tcf_0
void __tcf_0() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// static destructor of maximisePopulationOfAIVehicles' attractorVehicleSpecificationAutoPtrVector:
	// the elements have trivial destructors, so the PS2 loop (size-1 .. 0) does nothing.
	size_t size = AIManagerClass__maximisePopulationOfAIVehicles__attractorVehicleSpecificationAutoPtrVector.m_size;
	(void)size;
}

// 0x1133b8 AIManagerClass::AIManagerVehicleDelete
void AIManagerClass::AIManagerVehicleDelete(struct CAutoPtr_IVehicle_int_ &vehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// Enum vehicleType;
	// AIVehicleAutoPtrClass AIVehicleAutoPtr;
	Enum vehicleType = Civilian;
	AIVehicleAutoPtrClass AIVehicleAutoPtr = AIManagerAIVehicle(vehicleAutoPtr, vehicleType);
	if (AIVehicleAutoPtr != nullptr) {
		vehicleAutoPtr.m_pPointer = nullptr;
		AIManagerAIVehicleDelete(AIVehicleAutoPtr, vehicleType);
	}
}

// 0x113418 AIManagerClass::AIManagerAIVehicleHotSwapAll
bool AIManagerClass::AIManagerAIVehicleHotSwapAll(tVehicleModelUID vehicleTypeID) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int vehicleTypeIndex;
  bool bVar1;
  Enum vehicleType;
  
  vehicleType = Civilian;
  do {
    bVar1 = this->AIManagerAIVehicleHotSwapAll(vehicleTypeID, vehicleType);
    vehicleType = (Enum)(vehicleType + CivilianParked);
    if (!bVar1) {
      return false;
    }
  } while (vehicleType < NumberOf);
  return true;
}

// 0x113488 AIManagerClass::AIManagerAICivilianCarManagerAddVehicle
AICivilianCarAutoPtrClass AIManagerClass::AIManagerAICivilianCarManagerAddVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, int AIVehicleRandomSeed, bool useHorn, bool journeyUpdatesAreRequired, struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 vehiclePosition;
	// AIDirectionEnum atlasClosestRoadNormalLaneDirection;
	// float atlasClosestRoadNormalLaneParameter;
	// float atlasClosestRoadNormalLaneDistanceSquared;
	// struct MAv4 atlasClosestRoadNormalLanePosition;
	// struct AI__Road__NormalLane__Class *AICivilianRoadMapClosestLanePtr;
	// uint128_t t1;
	// uint128_t t2;
	MAv4 vehiclePosition = vehicleAutoPtr.m_pPointer->GetPosition();
	AIDirectionEnum atlasClosestRoadNormalLaneDirection = AIDirectionNumberOf;
	float atlasClosestRoadNormalLaneParameter = 0.0f;
	float atlasClosestRoadNormalLaneDistanceSquared = 0.0f;
	MAv4 atlasClosestRoadNormalLanePosition;
	AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[0] = 0.0f;
	AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[1] = 0.0f;
	AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[2] = 0.0f;
	AP_F4(atlasClosestRoadNormalLanePosition.m_Vector)[3] = 1.0f;
	AI__Road__Class *AICivilianRoadMapClosestLanePtr = atlas.closestRoadNormalLanePtr(vehiclePosition, atlasClosestRoadNormalLaneDirection, atlasClosestRoadNormalLaneParameter, atlasClosestRoadNormalLaneDistanceSquared, atlasClosestRoadNormalLanePosition);
	if (AICivilianRoadMapClosestLanePtr == nullptr) {
		return nullptr;
	}
	return AIManagerAICivilianCarManagerAddVehicle(vehicleAutoPtr, *reinterpret_cast<AI__Road__NormalLane__Class *>(AICivilianRoadMapClosestLanePtr), (AIExtremityEnum)(atlasClosestRoadNormalLaneDirection == 0), AIVehicleRandomSeed, false, useHorn);
}

// 0x113578 AIManagerClass::SetVehicleDensity
void AIManagerClass::SetVehicleDensity(Enum vehicleType, MAreal vehicleDensity) {
  this->m_recprocalVehicleDensityArray[vehicleType] = 1.0f / vehicleDensity;
  return;
}

// 0x113598 AIManagerClass::SetVehiclePingAllowed
void AIManagerClass::SetVehiclePingAllowed(Enum vehicleType, bool pingAllowed) {
  this->m_allowVehiclePingArray[vehicleType] = pingAllowed;
  return;
}

// 0x1135b0 AIManagerClass::AIManagerSetMaximumNumberOfAIVehicles
void AIManagerClass::AIManagerSetMaximumNumberOfAIVehicles(Enum vehicleType, unsigned int maximumNumberOfAIVehicles) {
  unsigned int uVar1;
  
  uVar1 = 0x20;
  if (maximumNumberOfAIVehicles < 0x21) {
    uVar1 = maximumNumberOfAIVehicles;
  }
  this->m_maximumNumberOfTypeAIVehiclesArray[vehicleType] = uVar1;
  return;
}

// 0x1135d0 AIManagerClass::AIManagerNumberOfAIVehicles
unsigned int AIManagerClass::AIManagerNumberOfAIVehicles(Enum vehicleType) {
  return this->m_AIVehicleList[vehicleType].m_allocator.m_size;
}

// 0x1135e8 AIManagerClass::AIManagerAIVehicle
AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(Enum vehicleType, unsigned int index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIVehicleListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIVehicleClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// unsigned int __n;
	// struct fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *node = m_AIVehicleList[vehicleType].m_end.next;
	for (unsigned int skip = index; skip != 0; skip--) {
		node = node->next;
	}
	return &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
}

// 0x113640 AIManagerClass::AIManagerNumberOfAIVehicles
unsigned int AIManagerClass::AIManagerNumberOfAIVehicles() {
	unsigned int returnValue = 0;
	for (unsigned int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
		returnValue = returnValue + (unsigned int)m_AIVehicleList[vehicleTypeIndex].m_allocator.m_size;
	}
	return returnValue;
}

// 0x113670 AIManagerClass::AIManagerAIVehicle
AIVehicleAutoPtrClass AIManagerClass::AIManagerAIVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, Enum &vehicleType) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int vehicleTypeIndex;
	// AIVehicleAutoPtrClass AIVehicleAutoPtr;
	auto *vehicleType__p = &vehicleType;
  AIVehicleAutoPtrClass AIVehicleAutoPtr;
  Enum vehicleType_00;
  
  if (vehicleAutoPtr.m_pPointer != (IVehicle *)0x0) {
    vehicleType_00 = Civilian;
    do {
      AIVehicleAutoPtr = this->AIManagerAIVehicle(vehicleType_00, vehicleAutoPtr);
      if (AIVehicleAutoPtr != (AIVehicleAutoPtrClass)0x0) {
        *vehicleType__p = vehicleType_00;
        return AIVehicleAutoPtr;
      }
      vehicleType_00 = (Enum)(vehicleType_00 + CivilianParked);
    } while (vehicleType_00 < NumberOf);
  }
  return (AIVehicleAutoPtrClass)0x0;
}

// 0x1136e8 AIManagerClass::numberOfAIManagerCharacters
unsigned int AIManagerClass::numberOfAIManagerCharacters() {
                    /* end of inlined section */
  return (this->m_AIManagerCharacterList).m_allocator.m_size;
}

// 0x113700 AIManagerClass::AIManagerCharacterPtr
struct AIManagerCharacterClass *AIManagerClass::AIManagerCharacterPtr(unsigned int index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AIManagerCharacterListIterator;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &__i;
	// unsigned int __n;
	// struct fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *node = m_AIManagerCharacterList.m_end.next;
	for (unsigned int skip = index; skip != 0; skip--) {
		node = node->next;
	}
	return &static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
}

// 0x113758 AIManagerClass::AIManagerAIVehiclesInCylinder
unsigned int AIManagerClass::AIManagerAIVehiclesInCylinder(struct AIVector3FloatClass position, float radiusSquared, float heightTolerance, AIVehicleAutoPtrClass *inCylinderAIVehicleAutoPtrArray, unsigned int inCylinderAIVehicleAutoPtrArraySize) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numberOfAIVehiclesInCylinder;
	// unsigned int vehicleTypeIndex;
	// struct AIVector3FloatClass &rhs;
	unsigned int numberOfAIVehiclesInCylinder = 0;
	for (unsigned int vehicleTypeIndex = 0; vehicleTypeIndex < 9; vehicleTypeIndex++) {
		AIVector3FloatClass positionCopy;
		positionCopy.m_x = position.m_x;
		positionCopy.m_y = position.m_y;
		positionCopy.m_z = position.m_z;
		numberOfAIVehiclesInCylinder += AIManagerAIVehiclesInCylinder((Enum)vehicleTypeIndex, positionCopy, radiusSquared, heightTolerance, inCylinderAIVehicleAutoPtrArray + numberOfAIVehiclesInCylinder, inCylinderAIVehicleAutoPtrArraySize - numberOfAIVehiclesInCylinder);
	}
	return numberOfAIVehiclesInCylinder;
}

// 0x113828 AIManagerClass::AIManagerGenerateDiscPingLocation
bool AIManagerClass::AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Lane__Class *&returnRoadLanePtr, struct AI__Road__NormalLane__Class *&returnRoadNormalLanePtr, struct AI__Road__PavementLane__Class *&returnRoadPavementLanePtr, struct AI__Road__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIDirectionEnum &returnLaneDirection;
	// float &returnLaneParameter;
	// struct HamsterRandomClass *hamsterRandomAutoPtr;
	if (m_AICivilianRoadMapAutoPtr == nullptr) {
		return false;
	}
	// the road map takes every lane out-param as a generic road-lane pointer reference (same pointer bits)
	return m_AICivilianRoadMapAutoPtr->generateDiscPingLocation(AICivilianRoadMapAIPingType, AICivilianRoadMapLane, returnRoadPtr, reinterpret_cast<AI__Road__Class *&>(returnRoadLanePtr), reinterpret_cast<AI__Road__Class *&>(returnRoadNormalLanePtr), reinterpret_cast<AI__Road__Class *&>(returnRoadPavementLanePtr), returnRoadParkingLanePtr, returnLaneDirection, returnLaneParameter, hamsterRandomAutoPtr);
}

// 0x113868 AIManagerClass::AIManagerGenerateDoughnutPingLocation
bool AIManagerClass::AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum AICivilianRoadMapAIPingType, AICivilianRoadMapLaneEnum AICivilianRoadMapLane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Lane__Class *&returnRoadLanePtr, struct AI__Road__NormalLane__Class *&returnRoadNormalLanePtr, struct AI__Road__PavementLane__Class *&returnRoadPavementLanePtr, struct AI__Road__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIDirectionEnum &returnLaneDirection;
	// float &returnLaneParameter;
	// struct HamsterRandomClass *hamsterRandomAutoPtr;
	if (m_AICivilianRoadMapAutoPtr == nullptr) {
		return false;
	}
	// the road map takes every lane out-param as a generic road-lane pointer reference (same pointer bits)
	return m_AICivilianRoadMapAutoPtr->generateDoughnutPingLocation(AICivilianRoadMapAIPingType, AICivilianRoadMapLane, returnRoadPtr, reinterpret_cast<AI__Road__Class *&>(returnRoadLanePtr), reinterpret_cast<AI__Road__Class *&>(returnRoadNormalLanePtr), reinterpret_cast<AI__Road__Class *&>(returnRoadPavementLanePtr), returnRoadParkingLanePtr, returnLaneDirection, returnLaneParameter, hamsterRandomAutoPtr);
}

// 0x1138a8 AIManagerClass::acquirableVehicleManagerMaximumHeight
float AIManagerClass::acquirableVehicleManagerMaximumHeight() {
  float fVar1;
  
  fVar1 = AcquirableVehicleManager__defaultMaximumHeight();
  return fVar1;
}

// 0x1138c8 AIManagerClass::acquirableVehicleManagerMaximumDistance
float AIManagerClass::acquirableVehicleManagerMaximumDistance() {
  float fVar1;
  
  fVar1 = AcquirableVehicleManager__defaultMaximumDistance();
  return fVar1;
}

// 0x1138e8 AIManagerClass::acquirableVehicleManagerClosestVehicle
struct CAutoPtr_IVehicle_int_ AIManagerClass::acquirableVehicleManagerClosestVehicle(struct CAutoPtr_const_ICharacter_int_ piCharacter, float maximumDistance, float maximumSpeed) {
  CAutoPtr_IVehicle_int_ CVar1;
  float maximumHeight;
  
  maximumHeight =
       (this)->acquirableVehicleManagerMaximumHeight();
  CVar1 = AcquirableVehicleManager__closestVehicle(*((AcquirableVehicleManagerInterface *)this), piCharacter, maximumDistance, maximumSpeed, maximumHeight);
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x113960 AIManagerClass::acquirableVehicleManagerBorrowVehicle
void AIManagerClass::acquirableVehicleManagerBorrowVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// Enum vehicleType;
	// AIVehicleAutoPtrClass AIVehicleAutoPtr;
	// Enum &vehicleType;
	// unsigned int vehicleTypeIndex;
  AIVehicleAutoPtrClass AIVehicleAutoPtr;
  Enum vehicleType_00;
  
  if (vehicleAutoPtr.m_pPointer != (IVehicle *)0x0) {
    vehicleType_00 = Civilian;
    do {
      AIVehicleAutoPtr = this->AIManagerAIVehicle(vehicleType_00, vehicleAutoPtr);
      if (AIVehicleAutoPtr != (AIVehicleAutoPtrClass)0x0) goto LAB_001139c8;
      vehicleType_00 = (Enum)(vehicleType_00 + CivilianParked);
    } while (vehicleType_00 < NumberOf);
  }
  AIVehicleAutoPtr = (AIVehicleAutoPtrClass)0x0;
LAB_001139c8:
  if (AIVehicleAutoPtr != (AIVehicleAutoPtrClass)0x0) {
    ((AICivilianCarManagerClass *)(this->m_AICivilianCarManagerAutoPtr))->AICivilianCarManagerClass::AICivilianCarManagerRemoveAIVehicle(AIVehicleAutoPtr, this->m_AICivilianRoadMapAutoPtr);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::AIVehicleSetIsBorrowed(true);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::vehicleActivateLamp(PST_LBRAKELIGHT, false, false);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::vehicleActivateLamp(PST_RBRAKELIGHT, false, false);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::vehicleActivateLamp(PST_FLINDICATOR, false, false);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::vehicleActivateLamp(PST_FRINDICATOR, false, false);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::vehicleActivateLamp(PST_BLINDICATOR, false, false);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::vehicleActivateLamp(PST_BRINDICATOR, false, false);
    ((AIVehicleClass *)(AIVehicleAutoPtr))->AIVehicleClass::vehicleDisableBrakeSound(false);
  }
  return;
}

// 0x113a90 AIManagerClass::residentAreaDependantEventEnteredResidentArea
void AIManagerClass::residentAreaDependantEventEnteredResidentArea(struct ResidentAreaDependantInterface *unused0) {
  return;
}

// 0x113a98 AIManagerClass::residentAreaChangedEvent
void AIManagerClass::residentAreaChangedEvent() {
  this->m_residentAreaChangedEvent = true;
  return;
}

// 0x113ab0 AIManagerClass::ProcessCommand
void AIManagerClass::ProcessCommand(char *unused0, char *unused1) {
  return;
}

// 0x113ab8 AI::Manager::vehicleDelete
void AI__Manager__vehicleDelete(AIVehicleAutoPtrClass &AIVehicleAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIVehicleAutoPtrClass &AIVehicleAutoPtr;
	// unsigned int vehicleTypeIndex;
	// unsigned int numberOfAIVehicles;
	// unsigned int AIVehicleIndex;
	auto *AIVehicleAutoPtr__p = &AIVehicleAutoPtr;
  void *this_;
  unsigned int uVar1;
  AIVehicleAutoPtrClass pAVar2;
  unsigned int index;
  Enum vehicleType;
  
  this_ = _7hamster_g_aSingletons[0x29];
                    /* end of inlined section */
  if (AIManagerSingletonExists) {
    vehicleType = Civilian;
    do {
      uVar1 = ((AIManagerClass *)(this_))->AIManagerClass::AIManagerNumberOfAIVehicles(vehicleType);
      index = 0;
      if (uVar1 != 0) {
        do {
          pAVar2 = ((AIManagerClass *)(this_))->AIManagerClass::AIManagerAIVehicle(vehicleType, index);
          index = index + 1;
          if (*AIVehicleAutoPtr__p == pAVar2) {
            ((AIManagerClass *)(this_))->AIManagerClass::AIManagerAIVehicleDelete(*(AIVehicleAutoPtr__p), vehicleType);
            return;
          }
        } while (index < uVar1);
      }
      vehicleType = (Enum)(vehicleType + CivilianParked);
    } while (vehicleType < NumberOf);
  }
  return;
}

