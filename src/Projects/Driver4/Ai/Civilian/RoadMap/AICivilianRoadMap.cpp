// STATUS: PORTED untested: 0x109118(PS2 crashes on garbage); 0x1089e8/0x108ba0 FAIL only on predicate function-pointer arg (port 0xffffffff, tester gap); 0x108f80/0x108f90/0x109018 FAIL on garbage pingType index (out-of-range array, unchanged/straightforward code) | untested asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Ai/Civilian/RoadMap/AICivilianRoadMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Civilian/RoadMap/AICivilianRoadMap.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x108868 AICivilianRoadMapClass::AICivilianRoadMapClass
AICivilianRoadMapClass::AICivilianRoadMapClass() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 result;
	m_atlasPtr = nullptr;
	for (int a = 0; a < 2; a++) {
		for (int i = 0; i < 64; i++) {
			AIPingRoadDoughnutIntersectionClass &d = m_pingRoadDoughnutIntersectionArrayArray[a][i];
			d.m_roadPtr = nullptr;
			d.m_pingSpacePosition = MAv2();
			memset(&d.m_pingSpacePosition, 0, sizeof(MAv2));
			memset(&d.m_pingSpaceDirectionUnit, 0, sizeof(MAv2));
			d.m_pingSpaceDirectionUnit.m_Vector.v[1] = 1.0f;
			d.m_parameter = 0.0f;
		}
	}
	for (int a = 0; a < 2; a++) {
		for (int i = 0; i < 64; i++) {
			AIPingRoadDiscIntersectionRangeClass &d = m_pingRoadDiscIntersectionRangeArrayArray[a][i];
			d.m_roadPtr = nullptr;
			d.m_minimumParameter = 0.0f;
			d.m_parameterRange = 0.0f;
		}
	}
	fuz_inline::init(m_blockageList);
	m_bPreviousSpoolDataIsValid = false;
	for (int i = 0; i < 2; i++) {
		m_maximumRadiusArray[i] = 200.0f;
		m_reciprocalMaximumRadiusArray[i] = 0.005f;
		m_numberOfPingRoadDoughnutIntersectionsArray[i] = 0;
		m_numberOfPingRoadDiscIntersectionRangesArray[i] = 0;
		m_rTotalLengthOfPingRanges[i] = 0.0f;
	}
}

// 0x1089e8 AICivilianRoadMapClass::residentAreaChangedEvent
void AICivilianRoadMapClass::residentAreaChangedEvent() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_SpoolCentre_int_ primarySpoolCentreAutoPtr;
	// unsigned int pingTypeIndex;
	// struct MAv2 spoolCentrePositionMAv2;
	for (unsigned int i = 0; i < 2; i++) {
		m_numberOfPingRoadDoughnutIntersectionsArray[i] = 0;
		m_numberOfPingRoadDiscIntersectionRangesArray[i] = 0;
		m_rTotalLengthOfPingRanges[i] = 0.0f;
	}
	CAutoPtr_SpoolCentre_int_ primarySpoolCentreAutoPtr = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SpoolManager::spoolManagerPrimarySpoolCentre();
	if (primarySpoolCentreAutoPtr.m_pPointer != nullptr) {
		MAv2 spoolCentrePositionMAv2 = primarySpoolCentreAutoPtr.m_pPointer->SpoolCentre::GetSpoolCentre();
		for (unsigned int i = 0; i < 2; i++) {
			MAv2 positionNew = spoolCentrePositionMAv2;
			MAv2 positionOld = previousSpoolCentrePosition;
			bool (*pred)(struct AI__Road__Class &) = (i == 1) ? AI__Atlas__roadWithRoadPavementLane : AI__Atlas__roadWithRoadNormalLaneAndRoadParkingLane;
			float radiusOld = m_bPreviousSpoolDataIsValid ? m_maximumRadiusArray[i] * 0.9f : 0.0f;
			GenerateInitialPingRangesAndSubsequentPingLocations(*m_atlasPtr, pred, positionNew, m_maximumRadiusArray[i], positionOld, radiusOld, m_pingRoadDiscIntersectionRangeArrayArray[i], 0x40, m_numberOfPingRoadDiscIntersectionRangesArray[i], m_rTotalLengthOfPingRanges[i], m_pingRoadDoughnutIntersectionArrayArray[i], 0x40, m_numberOfPingRoadDoughnutIntersectionsArray[i]);
		}
		previousSpoolCentrePosition = spoolCentrePositionMAv2;
	}
}

// 0x108ba0 AICivilianRoadMapClass::GenerateSpecialCasePingRanges
void AICivilianRoadMapClass::GenerateSpecialCasePingRanges(MAreal maximumRadiusOverride) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_SpoolCentre_int_ primarySpoolCentreAutoPtr;
	// unsigned int pingTypeIndex;
	// struct MAv2 spoolCentrePositionMAv2;
	// MAreal radiusToUse;
	for (unsigned int i = 0; i < 2; i++) {
		m_numberOfPingRoadDoughnutIntersectionsArray[i] = 0;
		m_numberOfPingRoadDiscIntersectionRangesArray[i] = 0;
		m_rTotalLengthOfPingRanges[i] = 0.0f;
	}
	CAutoPtr_SpoolCentre_int_ primarySpoolCentreAutoPtr = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SpoolManager::spoolManagerPrimarySpoolCentre();
	if (primarySpoolCentreAutoPtr.m_pPointer != nullptr) {
		MAv2 spoolCentrePositionMAv2 = primarySpoolCentreAutoPtr.m_pPointer->SpoolCentre::GetSpoolCentre();
		for (unsigned int i = 0; i < 2; i++) {
			float radiusNew = maximumRadiusOverride;
			if (maximumRadiusOverride <= 0.0f) {
				radiusNew = m_maximumRadiusArray[i];
			}
			MAv2 positionNew = spoolCentrePositionMAv2;
			MAv2 positionOld = previousSpoolCentrePosition;
			bool (*pred)(struct AI__Road__Class &) = (i == 1) ? AI__Atlas__roadWithRoadPavementLane : AI__Atlas__roadWithRoadNormalLaneAndRoadParkingLane;
			float radiusOld = 0.0f;
			if (m_bPreviousSpoolDataIsValid != false) {
				radiusOld = radiusNew * 0.9f;
			}
			GenerateInitialPingRangesAndSubsequentPingLocations(*m_atlasPtr, pred, positionNew, radiusNew, positionOld, radiusOld, m_pingRoadDiscIntersectionRangeArrayArray[i], 0x40, m_numberOfPingRoadDiscIntersectionRangesArray[i], m_rTotalLengthOfPingRanges[i], m_pingRoadDoughnutIntersectionArrayArray[i], 0x40, m_numberOfPingRoadDoughnutIntersectionsArray[i]);
		}
		previousSpoolCentrePosition = spoolCentrePositionMAv2;
	}
}

// 0x108d60 AICivilianRoadMapClass::addBlockage
void AICivilianRoadMapClass::addBlockage(struct AI__Road__Class &roadNormalLane) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class &roadNormalLane;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianRoadMapBlockageClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_node_AICivilianRoadMapBlockageClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_AICivilianRoadMapBlockageClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	using Node = fuz_inline::node_t<decltype(m_blockageList)>;
	fixed_list_node_pointers *it = m_blockageList.m_end.next;
	while (it != &m_blockageList.m_end && (void *)&roadNormalLane != (void *)fuz_inline::value<Node>(it).m_roadNormalLanePtr) it = it->next;
	if (it == &m_blockageList.m_end) {
		if (m_blockageList.m_allocator.m_size < 0x20) {
			AICivilianRoadMapBlockageClass blockage;
			blockage.m_roadNormalLanePtr = (AI__Road__NormalLane__Class *)&roadNormalLane;
			blockage.m_numberOfReferences = 1;
			fixed_list_node_pointers *node = m_blockageList.m_allocator.m_next_free;
			if (m_blockageList.m_allocator.m_num_freed == 0) {
				fuz_inline::value<Node>(node) = blockage;
				m_blockageList.m_allocator.m_next_free = fuz_inline::links(fuz_inline::node_of<Node>(node) + 1);
			} else {
				fixed_list_node_pointers *nextFree = node->prev;
				fuz_inline::value<Node>(node) = blockage;
				m_blockageList.m_allocator.m_next_free = nextFree;
				m_blockageList.m_allocator.m_num_freed = m_blockageList.m_allocator.m_num_freed - 1;
			}
			m_blockageList.m_allocator.m_size = m_blockageList.m_allocator.m_size + 1;
			node->prev = m_blockageList.m_end.prev;
			node->next = &m_blockageList.m_end;
			m_blockageList.m_end.prev->next = node;
			m_blockageList.m_end.prev = node;
		}
	} else {
		fuz_inline::value<Node>(it).m_numberOfReferences = fuz_inline::value<Node>(it).m_numberOfReferences + 1;
	}
}

// 0x108e58 AICivilianRoadMapClass::removeBlockage
void AICivilianRoadMapClass::removeBlockage(struct AI__Road__Class &roadNormalLane) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class &roadNormalLane;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AICivilianRoadMapBlockageClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	using Node = fuz_inline::node_t<decltype(m_blockageList)>;
	fixed_list_node_pointers *it = m_blockageList.m_end.next;
	while (it != &m_blockageList.m_end && (void *)&roadNormalLane != (void *)fuz_inline::value<Node>(it).m_roadNormalLanePtr) it = it->next;
	if (it != &m_blockageList.m_end) {
		AICivilianRoadMapBlockageClass &b = fuz_inline::value<Node>(it);
		b.m_numberOfReferences = b.m_numberOfReferences - 1;
		if (b.m_numberOfReferences == 0) {
			fuz_inline::erase(m_blockageList, it);
		}
	}
}

// 0x108ee8 AICivilianRoadMapClass::blocked
bool AICivilianRoadMapClass::blocked(struct AI__Road__Class &roadNormalLane) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Road__Class &roadNormalLane;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AICivilianRoadMapBlockageClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	using Node = fuz_inline::node_t<decltype(m_blockageList)>;
	fixed_list_node_pointers *it = m_blockageList.m_end.next;
	while (it != &m_blockageList.m_end && (void *)&roadNormalLane != (void *)fuz_inline::value<Node>(it).m_roadNormalLanePtr) it = it->next;
	return it != &m_blockageList.m_end;
}

// 0x108f80 AICivilianRoadMapClass::totalLengthOfPingRanges
MAreal AICivilianRoadMapClass::totalLengthOfPingRanges(AICivilianRoadMapAIPingTypeEnum pingType) {
  return this->m_rTotalLengthOfPingRanges[pingType];
}

// 0x108f90 AICivilianRoadMapClass::setMaximumRadius
void AICivilianRoadMapClass::setMaximumRadius(AICivilianRoadMapAIPingTypeEnum pingType, float maximumRadius) {
  float fVar1;
  
  fVar1 = 0.0f;
  this->m_maximumRadiusArray[pingType] = maximumRadius;
  if (maximumRadius != 0.0f) {
    fVar1 = 1.0f / maximumRadius;
  }
  this->m_reciprocalMaximumRadiusArray[pingType] = fVar1;
  return;
}

// 0x108fc8 AICivilianRoadMapClass::generateDiscPingLocation
bool AICivilianRoadMapClass::generateDiscPingLocation(AICivilianRoadMapAIPingTypeEnum pingType, AICivilianRoadMapLaneEnum lane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Class *&returnRoadLanePtr, struct AI__Road__Class *&returnRoadNormalLanePtr, struct AI__Road__Class *&returnRoadPavementLanePtr, struct AI__Road__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIDirectionEnum &returnLaneDirection;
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
  
  bVar1 = AIPingGenerateDiscPingLocation(this->m_pingRoadDiscIntersectionRangeArrayArray[pingType], this->m_numberOfPingRoadDiscIntersectionRangesArray[pingType], lane, *((AI__Road__Class **)returnRoadPtr__p), *((AI__Road__Lane__Class **)returnRoadLanePtr__p), *((AI__Road__NormalLane__Class **)returnRoadNormalLanePtr__p), *((AI__Road__PavementLane__Class **)returnRoadPavementLanePtr__p), *((AI__Road__ParkingLane__Class **)returnRoadParkingLanePtr__p), *returnLaneDirection__p, *returnLaneParameter__p, hamsterRandomAutoPtr);
  return bVar1;
}

// 0x109018 AICivilianRoadMapClass::generateDoughnutPingLocation
bool AICivilianRoadMapClass::generateDoughnutPingLocation(AICivilianRoadMapAIPingTypeEnum pingType, AICivilianRoadMapLaneEnum lane, struct AI__Road__Class *&returnRoadPtr, struct AI__Road__Class *&returnRoadLanePtr, struct AI__Road__Class *&returnRoadNormalLanePtr, struct AI__Road__Class *&returnRoadPavementLanePtr, struct AI__Road__Class *&returnRoadParkingLanePtr, AIDirectionEnum &returnLaneDirection, float &returnLaneParameter, struct HamsterRandomClass *hamsterRandomAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// AIDirectionEnum &returnLaneDirection;
	ResidentAreaClass *residentArea = residentAreaGetSingleton();
	MAv2 directionUnit = residentArea->ResidentAreaClass::residentAreaPrimarySpoolCentrePositionChangeDirectionUnit();
	float speed = residentAreaGetSingleton()->ResidentAreaClass::residentAreaPrimarySpoolCentreSpeed();
	return AIPingGenerateDoughnutPingLocation(m_pingRoadDoughnutIntersectionArrayArray[pingType], m_numberOfPingRoadDoughnutIntersectionsArray[pingType], speed, directionUnit, lane, returnRoadPtr, *((AI__Road__Lane__Class **)&returnRoadLanePtr), *((AI__Road__NormalLane__Class **)&returnRoadNormalLanePtr), *((AI__Road__PavementLane__Class **)&returnRoadPavementLanePtr), *((AI__Road__ParkingLane__Class **)&returnRoadParkingLanePtr), returnLaneDirection, returnLaneParameter, hamsterRandomAutoPtr);
}

// 0x109118 AICivilianRoadMapNew
AICivilianRoadMapAutoPtrClass AICivilianRoadMapNew(float civilianCarMaximumRadius, float pedestrianMaximumRadius, struct AI__Atlas__Class &atlas) {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// float civilianCarMaximumRadius;
	// float pedestrianMaximumRadius;
	// struct AI__Atlas__Class &atlas;
	AICivilianRoadMapClass *p = (AICivilianRoadMapClass *)hamster__CreateObject(ESingletonType_AICivilianRoadMap);
	_7hamster_g_aSingletons[ESingletonType_AICivilianRoadMap] = p;
	p->m_atlasPtr = &atlas;
	p->m_maximumRadiusArray[0] = civilianCarMaximumRadius;
	p->m_reciprocalMaximumRadiusArray[0] = (civilianCarMaximumRadius == 0.0f) ? 0.0f : 1.0f / civilianCarMaximumRadius;
	p->m_maximumRadiusArray[1] = pedestrianMaximumRadius;
	p->m_reciprocalMaximumRadiusArray[1] = (pedestrianMaximumRadius == 0.0f) ? 0.0f : 1.0f / pedestrianMaximumRadius;
	for (int i = 0; i < 2; i++) {
		p->m_numberOfPingRoadDoughnutIntersectionsArray[i] = 0;
		p->m_numberOfPingRoadDiscIntersectionRangesArray[i] = 0;
	}
	p->residentAreaChangedEvent();
	return p;
}

// 0x109208 AICivilianRoadMapDelete
void AICivilianRoadMapDelete(AICivilianRoadMapAutoPtrClass &autoPtr) {
  autoPtr = (AICivilianRoadMapAutoPtrClass)0x0;
  void_hamster__DeleteSingletonObjectVar_AICivilianRoadMapClass_(ESingletonType_AICivilianRoadMap);
  return;
}

