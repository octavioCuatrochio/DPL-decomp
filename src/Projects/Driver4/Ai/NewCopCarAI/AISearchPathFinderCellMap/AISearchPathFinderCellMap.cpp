// STATUS: PORTED (retest 2026-12-11: RESULT OK after tester fixes)
// bucket: manual   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMap.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

static float cm_f(uint32_t u) {
	float f;
	memcpy(&f, &u, 4);
	return f;
}

// 0x128ad0 AISearchPathFinderCellMapClass::AISearchPathFinderCellMapClass
AISearchPathFinderCellMapClass::AISearchPathFinderCellMapClass(bool inUseWideTurningCircle, eHeuristicType inHeuristicSetting) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 numRegions;
  uint uVar1;
  AISearchPathFinderCellMapRegionClass *this_00;
  int iVar2;
  float fVar3;
  
  iVar2 = 9;
  this_00 = this->m_sCellMapRegionArray;
  (this->m_piCopRoutefindMap).m_pPointer = (struct ICopRoutefindMap *)(_7hamster_g_aSingletons[0x37]);
  do {
    iVar2 = iVar2 + -1;
    new ((void *)(this_00)) AISearchPathFinderCellMapRegionClass();
    this_00 = this_00 + 1;
  } while (iVar2 != -1);
  this->m_uiHeuristicSetting = inHeuristicSetting;
  this->m_temporaryBlockagesListPointer =
       (fixed_vector_AISearchPathFinderCellMapClass__sTemporaryBlockage_32_ri__fuz_container_failure_policy_ *)0x0;
  this->m_thePortalListPointer = (AISearchPathFinderCellMapPortalListClass *)0x0;

  this->m_bUseWideTurningCircle = inUseWideTurningCircle;
  this->m_rReciprocalProjectedChaseCarSpeed = 0.0f;
  this->m_rReciprocalDesiredSpeed = 0.0f;
  uVar1 = *(*(uint **)&((CitySpoolLoader *)(_7hamster_g_aSingletons[0x4d]))->m_pIndexLookupHeader);
  if (uVar1 == 0xc4) {
    this->m_uiNumRegionsAcrossWorld = 0xe;

  }
  if (uVar1 < 0xc5) {
    if (uVar1 == 0x90) {
      this->m_uiNumRegionsAcrossWorld = 0xc;

    }
    if (uVar1 == 0xa9) {
      this->m_uiNumRegionsAcrossWorld = 0xd;

    }
  }
  else {
    if (uVar1 == 0xe1) {
      this->m_uiNumRegionsAcrossWorld = 0xf;

    }
    if (uVar1 == 0x100) {
      this->m_uiNumRegionsAcrossWorld = 0x10;

    }
  }
  fVar3 = floorf(SQRT((float)uVar1) + 0.1f);
  this->m_uiNumRegionsAcrossWorld = (int)(fVar3);
}

// 0x128c78 AISearchPathFinderCellMapClass::GenerateState
struct AISearchPathFinderStateClass AISearchPathFinderCellMapClass::GenerateState(struct AIVector3FloatClass &posVectIn, uint8 heightLevelIn, MAreal headingAngleIn, uint8 &arrayIndexHint, int8 parentTurningIn) {
	AISearchPathFinderStateClass result;
	memset(&result, 0, sizeof(result));
	AIVector2FloatClass alignedPosVect;
	alignedPosVect.m_s = posVectIn.m_x;
	alignedPosVect.m_t = posVectIn.m_z;
	AIVector2U32Class cellMapCoords;
	cellMapCoords.m_s = 0;
	cellMapCoords.m_t = 0;
	uint8 headingIndex = GetHeadingIndexFromHeadingAngle(headingAngleIn);
	int32 regionIndex = -1;
	AISearchPathFinderStateClass newState;
	memset(&newState, 0, sizeof(newState));
	newState.m_PositionVector.m_s = 0.0f;
	newState.m_PositionVector.m_t = 0.0f;
	newState.m_CellMapCoords.m_s = 0;
	newState.m_CellMapCoords.m_t = 0;
	newState.m_ui8PortalIndex = 0xff;
	AISearchPathFinderStateClass tmp;
	memset(&tmp, 0, sizeof(tmp));
	AISearchPathFinderCellMapRegionClass *region = &this->m_sCellMapRegionArray[arrayIndexHint];
	bool found = region->GetCellMapCoordsFromPositionVector(alignedPosVect, cellMapCoords);
	if (!found) {
		uint32 i = 9;
		do {
			region = &this->m_sCellMapRegionArray[i];
			if (region->GetCellMapCoordsFromPositionVector(alignedPosVect, cellMapCoords)) {
				arrayIndexHint = (uint8)i;
				found = true;
				break;
			}
			i = (i - 1) & 0xff;
		} while (i != 0xff);
	}
	if (found) {
		region->GetPositionVectorFromCellMapCoords(cellMapCoords, alignedPosVect);
		regionIndex = region->GetRegionIndex();
		tmp.m_uiHeightLevel = heightLevelIn;
		tmp.m_uiHeadingDirection = headingIndex;
		tmp.m_iParentTurning = parentTurningIn;
		tmp.m_ui8PortalIndex = 0xff;
		tmp.m_PositionVector.m_s = alignedPosVect.m_s;
		tmp.m_PositionVector.m_t = alignedPosVect.m_t;
		tmp.m_CellMapCoords.m_s = cellMapCoords.m_s;
		tmp.m_CellMapCoords.m_t = cellMapCoords.m_t;
		tmp.m_uiRegionIndex = regionIndex;
		newState.operator=(tmp);
	}
	if (regionIndex == -1) {
		tmp.m_CellMapCoords.m_s = cellMapCoords.m_s;
		tmp.m_CellMapCoords.m_t = cellMapCoords.m_t;
		tmp.m_uiRegionIndex = regionIndex;
		tmp.m_PositionVector.m_s = alignedPosVect.m_s;
		tmp.m_PositionVector.m_t = alignedPosVect.m_t;
		tmp.m_uiHeightLevel = heightLevelIn;
		tmp.m_uiHeadingDirection = headingIndex;
		tmp.m_iParentTurning = parentTurningIn;
		tmp.m_ui8PortalIndex = 0xff;
		newState.operator=(tmp);
	} else {
		uint8 valid = GetValidHeightsInCell(newState);
		uint32 height = (uint32)heightLevelIn & (uint32)valid;
		if (height == 0) {
			height = valid;
		}
		if (height == 5) {
			MAv4 mav4PosVect;
			AP_SET4(mav4PosVect.m_Vector, posVectIn.m_x, posVectIn.m_y, posVectIn.m_z, 1.0f);
			float nearestRoadToTargetDistSquared = 0.0f;
			float parameterOnNearestRoadToTarget = 0.0f;
			MAv4 mav4PositionOnNearestRoadToTarget;
			MAv4 up;
			MAv4 down;
			AI__Road__Class *road0 = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPtr(mav4PosVect, parameterOnNearestRoadToTarget, nearestRoadToTargetDistSquared, mav4PositionOnNearestRoadToTarget, true, true);
			// VU0 vadd.xyzw: pos + (0, 10, 0, 1)
			AP_SET4(up.m_Vector, AP_F4(mav4PosVect.m_Vector)[0] + 0.0f, AP_F4(mav4PosVect.m_Vector)[1] + cm_f(0x41200000), AP_F4(mav4PosVect.m_Vector)[2] + 0.0f, AP_F4(mav4PosVect.m_Vector)[3] + 1.0f);
			AI__Road__Class *road1 = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPtr(up, parameterOnNearestRoadToTarget, nearestRoadToTargetDistSquared, mav4PositionOnNearestRoadToTarget, true, true);
			AP_SET4(down.m_Vector, AP_F4(mav4PosVect.m_Vector)[0] + 0.0f, AP_F4(mav4PosVect.m_Vector)[1] + cm_f(0xc1200000), AP_F4(mav4PosVect.m_Vector)[2] + 0.0f, AP_F4(mav4PosVect.m_Vector)[3] + 1.0f);
			AI__Road__Class *road2 = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPtr(down, parameterOnNearestRoadToTarget, nearestRoadToTargetDistSquared, mav4PositionOnNearestRoadToTarget, true, true);
			newState.m_uiHeightLevel = 4;
			if (road0 != road1 && road0 == road2) {
				newState.m_uiHeightLevel = 1;
			}
		} else {
			newState.m_uiHeightLevel = (uint8)height;
		}
	}
	AIVector2FloatClass &p = newState.GetPositionVector();
	result.m_PositionVector.m_s = p.m_s;
	result.m_PositionVector.m_t = p.m_t;
	result.m_CellMapCoords = newState.GetCellMapCoords();
	result.m_uiRegionIndex = newState.GetRegionIndex();
	result.m_uiHeightLevel = newState.GetHeightLevel();
	result.m_uiHeadingDirection = newState.GetHeadingDirection();
	result.m_iParentTurning = newState.GetParentTurning();
	result.m_ui8PortalIndex = newState.GetPortalIndex();
	return result;
}

// 0x1290b8 AISearchPathFinderCellMapClass::GetSuccessors
bool AISearchPathFinderCellMapClass::GetSuccessors(struct AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_ &theAISearchAStar, struct AISearchPathFinderStateClass &currentState, MAreal costSoFar) {
	AISearchPathFinderStateClass newSuccessorAISearchPathFinderStates[5];
	float costArray[5];
	for (int n = 0; n < 5; n++) {
		memset(&newSuccessorAISearchPathFinderStates[n], 0, sizeof(AISearchPathFinderStateClass));
		newSuccessorAISearchPathFinderStates[n].m_ui8PortalIndex = 0xff;
		costArray[n] = 0.0f;
	}
	AIVector2S32Class newSignedCellMapCoords;
	newSignedCellMapCoords.m_s = 0;
	newSignedCellMapCoords.m_t = 0;
	uint32 idx = (uint32)((int)currentState.m_uiHeadingDirection + 4) % 6u;
	uint32 k = 0;
	do {
		idx = idx & 0xff;
		bool odd = (currentState.m_CellMapCoords.m_s & 1) != 0;
		int8 c = odd ? circularSteppingArrayForOddColumns[idx][0] : circularSteppingArrayForEvenColumns[idx][0];
		int8 iv = odd ? circularSteppingArrayForOddColumns[idx][1] : circularSteppingArrayForEvenColumns[idx][1];
		float newS = currentState.m_PositionVector.m_s + (float)((int)c * 0x18) * cm_f(0x3dcccccd);
		float newT;
		if (c == 0) {
			newT = currentState.m_PositionVector.m_t + (float)((int)iv * 0x18) * cm_f(0x3dcccccd);
		} else {
			newT = currentState.m_PositionVector.m_t + (((float)(int)iv + cm_f(0x3f000000)) - (float)(int)(currentState.m_CellMapCoords.m_s & 1)) * cm_f(0x4019999a);
		}
		newSignedCellMapCoords.m_s = (int)currentState.m_CellMapCoords.m_s + (int)c;
		newSignedCellMapCoords.m_t = (int)currentState.m_CellMapCoords.m_t + (int)iv;
		AISearchPathFinderStateClass tmp;
		memset(&tmp, 0, sizeof(tmp));
		tmp.m_uiRegionIndex = (int32)GetNewRegionIndexFromRegionAndCellMapCoords((uint32)currentState.m_uiRegionIndex, newSignedCellMapCoords);
		tmp.m_iParentTurning = (int8)((int)k - 2);
		tmp.m_CellMapCoords.m_s = (uint32)newSignedCellMapCoords.m_s;
		tmp.m_CellMapCoords.m_t = (uint32)newSignedCellMapCoords.m_t;
		tmp.m_uiHeightLevel = 7;
		tmp.m_PositionVector.m_t = newT;
		tmp.m_ui8PortalIndex = 0xff;
		tmp.m_uiHeadingDirection = (uint8)(idx % 6u);
		tmp.m_PositionVector.m_s = newS;
		newSuccessorAISearchPathFinderStates[k].operator=(tmp);
		costArray[k] = GetSuccessorCost(currentState, newSuccessorAISearchPathFinderStates[k], costSoFar);
		k = (k + 1) & 0xff;
		idx = (idx + 1) & 0xff;
	} while (k < 5);
	uint32 start = 1;
	uint32 end = 3;
	uint32 fallback = 6;
	if (this->m_bUseWideTurningCircle != false) {
		if (currentState.m_iParentTurning < 0) {
			start = 2;
			fallback = 1;
		} else if (currentState.m_iParentTurning > 0) {
			end = 2;
			fallback = 3;
		}
	}
	bool successorAdded = false;
	for (uint32 n = start; n <= end; n = (n + 1) & 0xff) {
		if (costArray[n] < cm_f(0x497423e0)) {
			float factor;
			if (n == 2) {
				factor = 1.0f;
			} else {
				factor = cm_f(0x3f4ccccd);
				if (currentState.m_iParentTurning != 0) {
					factor = cm_f(0x3f5d0720);
				}
			}
			bool added = theAISearchAStar.AddSuccessor(newSuccessorAISearchPathFinderStates[n], costSoFar + costArray[n] * factor);
			successorAdded = true;
			if (!added) {
				return false;
			}
		}
	}
	if (this->m_thePortalListPointer != nullptr) {
		auto &portals = this->m_thePortalListPointer->m_thePortalList;
		using PNode = fuz_inline::node_t<std::remove_reference_t<decltype(portals)>>;
		struct fixed_list_node_pointers *it = portals.m_end.next;
		while (it != &portals.m_end) {
			AISearchPathFinderCellMapPortalClass &portal = fuz_inline::value<PNode>(it);
			auto &states = portal.m_PortalStateList;
			using SNode = fuz_inline::node_t<std::remove_reference_t<decltype(states)>>;
			uint32 size = (uint32)states.m_allocator.m_size;
			if (size >= 2) {
				AISearchPathFinderStateClass &first = fuz_inline::value<SNode>(states.m_end.next);
				bool match = false;
				if (currentState.m_uiRegionIndex == first.m_uiRegionIndex) {
					if (currentState.m_CellMapCoords.m_s == first.m_CellMapCoords.m_s && currentState.m_CellMapCoords.m_t == first.m_CellMapCoords.m_t) {
						bool heightOk;
						if (currentState.m_uiHeightLevel == first.m_uiHeightLevel) {
							heightOk = true;
						} else if (currentState.m_uiHeightLevel == 7) {
							heightOk = true;
						} else {
							heightOk = (first.m_uiHeightLevel == 7);
						}
						if (heightOk) {
							uint8 portalHeading = first.m_uiHeadingDirection;
							if (currentState.m_uiHeadingDirection == portalHeading) {
								match = true;
							} else if (currentState.m_uiHeadingDirection == 6) {
								match = true;
							} else if (portalHeading == 6) {
								match = true;
							}
						}
					}
				}
				if (match) {
					AISearchPathFinderStateClass &last = fuz_inline::value<SNode>(states.m_end.prev);
					float cost = (float)(int)(size - 1) * cm_f(0x41200000);
					bool added = theAISearchAStar.AddSuccessor(last, cost);
					successorAdded = true;
					if (!added) {
						return false;
					}
				}
			}
			it = it->next;
		}
	}
	if (successorAdded) {
		return true;
	}
	if (fallback == 6) {
		return true;
	}
	if (!(costArray[fallback] < cm_f(0x497423e0))) {
		return true;
	}
	return theAISearchAStar.AddSuccessor(newSuccessorAISearchPathFinderStates[fallback], costSoFar + costArray[fallback]);
}

// 0x129640 AISearchPathFinderCellMapClass::GetCellEntryCost
MAreal AISearchPathFinderCellMapClass::GetCellEntryCost(struct AISearchPathFinderStateClass &targetState, uint8 currentHeightLevel, MAreal costSoFar) {
	auto *list = this->m_temporaryBlockagesListPointer;
	if (list != nullptr) {
		uint32 size = (uint32)list->m_size;
		if (size != 0 && size != 1) {
			sTemporaryBlockage *first = &list->m_array[0];
			float refWidth = first->rWidth;
			float refLength = first->rLength;
			uint32 n = 1;
			do {
				sTemporaryBlockage *elem = &list->m_array[n];
				if (((uint32)elem->uiHeightLevel ^ (uint32)currentHeightLevel) != 5) {
					float vx = elem->v2Velocity.m_s * costSoFar;
					float vy = elem->v2Velocity.m_t * costSoFar;
					float px = vx * this->m_rReciprocalProjectedChaseCarSpeed;
					float py = vy * this->m_rReciprocalProjectedChaseCarSpeed;
					float dx = targetState.m_PositionVector.m_s - (elem->v2Position.m_s + px);
					float dy = targetState.m_PositionVector.m_t - (elem->v2Position.m_t + py);
					float distSq = dx * dx + dy * dy;
					float along = elem->v2Heading.m_s * dx + elem->v2Heading.m_t * dy;
					float halfWidth = (elem->rWidth + refWidth) * cm_f(0x3f000000);
					float len = elem->rLength + refLength;
					along = along * along;
					float widthTol = halfWidth * halfWidth;
					if (distSq - along < widthTol) {
						float lenTol = len * cm_f(0x3f19999a);
						lenTol = lenTol * lenTol;
						if (along < lenTol) {
							return cm_f(0x497423f0);
						}
					}
				}
				n = n + 1;
				size = (uint32)list->m_size;
			} while (n != size);
		}
	}
	if (targetState.m_uiRegionIndex != -1 && GetArrayIndexFromRegionIndex(targetState.m_uiRegionIndex) != -1) {
		int32 arrayIndex = GetArrayIndexFromRegionIndex(targetState.m_uiRegionIndex);
		CompressedMap *map = this->m_sCellMapRegionArray[arrayIndex].GetAssociatedCellMap();
		uint32 bits = this->m_CompressedMapManager.readBits(map, targetState.m_CellMapCoords.m_s, targetState.m_CellMapCoords.m_t);
		const unsigned short *heightMask = AISearchPathFinderCellMapClass__GetCellEntryCost__heightMaskFromHeightLevel;
		const unsigned char *heightLevel = AISearchPathFinderCellMapClass__GetCellEntryCost__heightLevelFromHeightMask;
		uint32 mask = (uint32)heightMask[currentHeightLevel] & (bits & 0xffff);
		if (mask != 0) {
			targetState.m_uiHeightLevel = heightLevel[mask];
			return cm_f(0x4019999a);
		}
	}
	return cm_f(0x497423f0);
}

// 0x129878 AISearchPathFinderCellMapClass::StateDistanceEstimate
MAreal AISearchPathFinderCellMapClass::StateDistanceEstimate(struct AISearchPathFinderStateClass &currentState, struct AISearchPathFinderStateClass &targetState) {
	bool sameState = false;
	if (currentState.m_uiRegionIndex == targetState.m_uiRegionIndex) {
		bool sameCell = false;
		if (currentState.m_CellMapCoords.m_s == targetState.m_CellMapCoords.m_s) {
			sameCell = (currentState.m_CellMapCoords.m_t == targetState.m_CellMapCoords.m_t);
		}
		if (sameCell) {
			bool heightOk = (currentState.m_uiHeightLevel == targetState.m_uiHeightLevel) || currentState.m_uiHeightLevel == 7 || targetState.m_uiHeightLevel == 7;
			if (heightOk) {
				uint8 targetHeading = targetState.m_uiHeadingDirection;
				if (currentState.m_uiHeadingDirection == targetHeading || currentState.m_uiHeadingDirection == 6 || targetHeading == 6) {
					sameState = true;
				}
			}
		}
	}
	if (sameState) {
		return 0.0f;
	}
	AIVector2FloatClass distanceVector;
	distanceVector.m_s = targetState.m_PositionVector.m_s - currentState.m_PositionVector.m_s;
	distanceVector.m_t = targetState.m_PositionVector.m_t - currentState.m_PositionVector.m_t;
	float len = distanceVector.length();
	AIVector2FloatClass normalisedDistanceVector;
	if (len == 0.0f) {
		normalisedDistanceVector.m_s = 0.0f;
		normalisedDistanceVector.m_t = 0.0f;
	} else {
		float inv = 1.0f / len;
		normalisedDistanceVector.m_s = distanceVector.m_s * inv;
		normalisedDistanceVector.m_t = distanceVector.m_t * inv;
	}
	float startManouvreCost = 0.0f;
	float lengthSquared = distanceVector.m_s * distanceVector.m_s + distanceVector.m_t * distanceVector.m_t;
	float estimate = lengthSquared;
	if (currentState.m_uiHeadingDirection < 6) {
		AIVector2FloatClass hv = currentState.GetHeadingDirectionUnitVector();
		float dot = hv.m_s * normalisedDistanceVector.m_s + hv.m_t * normalisedDistanceVector.m_t;
		startManouvreCost = ((1.0f - dot) * cm_f(0x3fc90fdb)) * cm_f(0x40078dde);
	}
	float targetManouvreCost = 0.0f;
	if (targetState.m_uiHeadingDirection < 6) {
		AIVector2FloatClass hv = targetState.GetHeadingDirectionUnitVector();
		float k = cm_f(0x4099999a);
		float ts = targetState.m_PositionVector.m_s;
		float tt = targetState.m_PositionVector.m_t;
		float cs = currentState.m_PositionVector.m_s;
		float ct = currentState.m_PositionVector.m_t;
		float leftX = (-hv.m_t * k) + ts;
		float leftY = (hv.m_s * k) + tt;
		float aheadX = (hv.m_s * k) + ts;
		float aheadY = (hv.m_t * k) + tt;
		float rightX = (hv.m_t * k) + ts;
		float rightY = (-hv.m_s * k) + tt;
		float dot = hv.m_s * normalisedDistanceVector.m_s + hv.m_t * normalisedDistanceVector.m_t;
		float lx = leftX - cs;
		float ly = leftY - ct;
		float ax = aheadX - cs;
		float ay = aheadY - ct;
		float rx = rightX - cs;
		float ry = rightY - ct;
		targetManouvreCost = ((1.0f - dot) * cm_f(0x3fc90fdb)) * cm_f(0x40078dde);
		float leftSq = lx * lx + ly * ly;
		float rightSq = rx * rx + ry * ry;
		float aheadSq = ax * ax + ay * ay;
		float tol = cm_f(0x414f5c29);
		if (leftSq < tol || rightSq < tol || aheadSq < tol) {
			estimate = cm_f(0x430d1eb8) - lengthSquared;
		}
	}
	if (this->m_uiHeuristicSetting == 0) {
		// eHeuristicType_LengthSquared: estimate unchanged
	} else if (this->m_uiHeuristicSetting == 1) {
		if (estimate < cm_f(0x42480000)) {
			estimate = estimate * cm_f(0x3e10d0c3);
		} else {
			float m;
			float c;
			if (estimate < cm_f(0x42c80000)) {
				m = cm_f(0x3d6ff029);
				c = cm_f(0x40848c60);
			} else if (estimate < cm_f(0x43480000)) {
				m = cm_f(0x3d29a970);
				c = cm_f(0x40bb73a0);
			} else if (estimate < cm_f(0x43c80000)) {
				m = cm_f(0x3ceff029);
				c = cm_f(0x41048c60);
			} else if (estimate < cm_f(0x44480000)) {
				m = cm_f(0x3ca9a970);
				c = cm_f(0x413b73a0);
			} else {
				m = cm_f(0x3c6ff029);
				c = cm_f(0x41848c60);
			}
			estimate = estimate * m + c;
		}
	} else {
		return 0.0f;
	}
	return (estimate + startManouvreCost) + targetManouvreCost;
}

// 0x129d00 AISearchPathFinderCellMapClass::InitCellMapDataArray
bool AISearchPathFinderCellMapClass::InitCellMapDataArray() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CompressedMap *currentCompressedMapPtr;
	// bool dataPresent;
	// float s;
	// float t;
  ICopRoutefindMap *pIVar1;
  CompressedMap *inAssociatedCellMap;
  CompressedMap *pCVar3;
  AISearchPathFinderCellMapRegionClass *this_00;
  bool dataPresent;
  CompressedMap *pCVar5;
  AIVector2FloatClass aAStack_50 [2];
  
  this_00 = this->m_sCellMapRegionArray;
  dataPresent = false;
  pIVar1 = (this->m_piCopRoutefindMap).m_pPointer;
  inAssociatedCellMap =
       (pIVar1)->GetMaplistPointer();
  pCVar5 = inAssociatedCellMap + 10;
  pCVar3 = inAssociatedCellMap;
  do {
    if (pCVar3->pPOD_m == (CompressedMapPOD *)0x0) {
      aAStack_50[0].m_s = -999999.9f;
      aAStack_50[0].m_t = -999999.9f;
      ((AISearchPathFinderCellMapRegionClass *)(this_00))->AISearchPathFinderCellMapRegionClass::SetRegionPositionVector((aAStack_50)[0]);
      ((AISearchPathFinderCellMapRegionClass *)(this_00))->AISearchPathFinderCellMapRegionClass::SetRegionIndex(-1);
    }
    else {
      aAStack_50[0].m_s = pCVar3->regionPositionXCoord_m;
      aAStack_50[0].m_t = pCVar3->regionPositionZCoord_m;
      dataPresent = true;
      ((AISearchPathFinderCellMapRegionClass *)(this_00))->AISearchPathFinderCellMapRegionClass::SetRegionPositionVector((aAStack_50)[0]);
      ((AISearchPathFinderCellMapRegionClass *)(this_00))->AISearchPathFinderCellMapRegionClass::SetRegionIndex(pCVar3->regionIndex_m);
      ((AISearchPathFinderCellMapRegionClass *)(this_00))->AISearchPathFinderCellMapRegionClass::SetAssociatedCellMap(*(inAssociatedCellMap));
    }
    inAssociatedCellMap = inAssociatedCellMap + 1;
    this_00 = this_00 + 1;
    pCVar3 = pCVar3 + 1;
  } while ((uintptr_t)(inAssociatedCellMap) < (uintptr_t)(pCVar5));
  return dataPresent;
}

// 0x129df8 AISearchPathFinderCellMapClass::GetNewRegionIndexFromRegionAndCellMapCoords
uint32 AISearchPathFinderCellMapClass::GetNewRegionIndexFromRegionAndCellMapCoords(uint32 oldRegionIndex, AIVector2S32Class &oldRegionCellMapCoords) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 offspringRegionXStep;
	// int32 offspringRegionZStep;
	// int s;
	// int t;
  int iVar1;
  int iVar2;
  uint32 uVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = oldRegionCellMapCoords.m_s;
  iVar4 = 0;
  iVar5 = 0;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x140;
    iVar4 = -1;
LAB_00129e28:
    oldRegionCellMapCoords.m_s = iVar1;
    iVar1 = oldRegionCellMapCoords.m_t;
  }
  else {
    if (0x13f < iVar1) {
      iVar1 = iVar1 + -0x140;
      iVar4 = 1;
      goto LAB_00129e28;
    }
    iVar1 = oldRegionCellMapCoords.m_t;
  }
  if (iVar1 < 0) {
    iVar2 = iVar1 + 0x140;
    iVar5 = -1;
  }
  else {
    iVar2 = iVar1 + -0x140;
    if (iVar1 < 0x140) goto LAB_00129e54;
    iVar5 = 1;
  }
  oldRegionCellMapCoords.m_t = iVar2;
LAB_00129e54:
  if (iVar4 == 0) {
    if (iVar5 == 0) {
      return oldRegionIndex;
    }
    uVar3 = this->m_uiNumRegionsAcrossWorld;
  }
  else {
    uVar3 = this->m_uiNumRegionsAcrossWorld;
  }
  return (oldRegionIndex + iVar4) - iVar5 * uVar3;
}

// 0x129f98 AISearchPathFinderCellMapClass::GetCellMapRegionArray
struct AISearchPathFinderCellMapRegionClass *AISearchPathFinderCellMapClass::GetCellMapRegionArray() {
                    /* end of inlined section */
  return this->m_sCellMapRegionArray;
}

// 0x129fa0 AISearchPathFinderCellMapClass::GetSuccessorCost
MAreal AISearchPathFinderCellMapClass::GetSuccessorCost(struct AISearchPathFinderStateClass &currentState, struct AISearchPathFinderStateClass &targetState, MAreal costSoFar) {
	float pixieChaseDistance = 0.0f;
	if (this->m_temporaryBlockagesListPointer != nullptr) {
		pixieChaseDistance = this->m_temporaryBlockagesListPointer->m_array[0].rSpeed * CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER;
	}
	float cost = costSoFar + pixieChaseDistance;
	if (targetState.m_CellMapCoords.m_s == currentState.m_CellMapCoords.m_s) {
		return GetCellEntryCost(targetState, currentState.m_uiHeightLevel, cost);
	}
	MAreal entry = GetCellEntryCost(targetState, currentState.m_uiHeightLevel, cost);
	return entry * cm_f(0x3f8f1bbd);
}

// 0x12a010 AISearchPathFinderCellMapClass::GetValidHeightsInCell
uint8 AISearchPathFinderCellMapClass::GetValidHeightsInCell(struct AISearchPathFinderStateClass &targetState) {
	int32 arrayIndex = GetArrayIndexFromRegionIndex(targetState.m_uiRegionIndex);
	if (arrayIndex == -1) {
		return 0;
	}
	CompressedMap *map = this->m_sCellMapRegionArray[arrayIndex].GetAssociatedCellMap();
	uint32 bits = this->m_CompressedMapManager.readBits(map, targetState.m_CellMapCoords.m_s, targetState.m_CellMapCoords.m_t);
	const unsigned char *table = AISearchPathFinderCellMapClass__GetValidHeightsInCell__heightLevelFromHeightMask;
	return table[bits & 7];
}

// 0x12a090 AISearchPathFinderCellMapClass::GetArrayIndexFromRegionIndex
int32 AISearchPathFinderCellMapClass::GetArrayIndexFromRegionIndex(int32 testRegionIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  int regionIndex;
  AISearchPathFinderCellMapRegionClass *this_00;
  int iVar2;
  
  if (testRegionIndex != -1) {
    this_00 = this->m_sCellMapRegionArray + 9;
    iVar2 = 9;
    do {
      regionIndex = this_00->GetRegionIndex();
      if (regionIndex == testRegionIndex) {
        return iVar2;
      }
      iVar2 = iVar2 + -1;
      this_00 = this_00 + -1;
    } while (iVar2 != -1);
  }
  return -1;
}

// 0x12a100 AISearchPathFinderCellMapClass::GetHeadingIndexFromHeadingAngle
uint8 AISearchPathFinderCellMapClass::GetHeadingIndexFromHeadingAngle(MAreal headingAngle) {
  uint8 uVar1;
  
  if ((headingAngle <= 3.1415927f) && ((((uVar1 = '\x02', 2.6179938f < headingAngle || (uVar1 = '\x03', 1.5707964f < headingAngle)) || (uVar1 = '\x04', 0.5235988f < headingAngle)) || (((uVar1 = '\x05', -0.5235988f < headingAngle || (uVar1 = '\0', -1.5707964f < headingAngle)) || ((uVar1 = '\x01', -2.6179938f < headingAngle || (uVar1 = '\x02', -3.1415927f < headingAngle)))) )))) {
    return uVar1;
  }
  return '\x06';
}

// 0x12a210 AISearchPathFinderCellMapClass::SetTemporaryBlockagesListPointer
void AISearchPathFinderCellMapClass::SetTemporaryBlockagesListPointer(struct fixed_vector_AISearchPathFinderCellMapClass__sTemporaryBlockage_32_ri__fuz_container_failure_policy_ *temporaryBlockagesListPointer) {
	// the store is in the branch delay slot: it happens for a null pointer too
	this->m_temporaryBlockagesListPointer = temporaryBlockagesListPointer;
	if (temporaryBlockagesListPointer != nullptr && (uint32)temporaryBlockagesListPointer->m_size != 0) {
		float den = temporaryBlockagesListPointer->m_array[0].rSpeed * (1.0f - this->m_rReciprocalDesiredSpeed * cm_f(0x40a00000)) + cm_f(0x40a00000);
		// PS2 FPU: division by zero clamps to the largest float
		this->m_rReciprocalProjectedChaseCarSpeed = (den == 0.0f) ? 3.4028235e38f : fabsf(1.0f / den);
	}
}
