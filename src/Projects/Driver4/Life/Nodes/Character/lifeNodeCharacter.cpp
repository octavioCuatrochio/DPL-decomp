// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Life/Nodes/Character/lifeNodeCharacter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Character/lifeNodeCharacter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// 0x1a9148 Life::Node::Character::Section::actorPathDataWithinSection
void Life__Node__Character__Section__actorPathDataWithinSection(float actorPathParameter, struct Life__Actor__Path__Class &actorPath, struct Life__Node__Character__Section__Class &section, struct MAv4 &position, float &returnActorPathParameterWithinSection, struct MAv4 &returnActorPathPositionWithinSection, struct MAv4 &returnToActorPathPositionWithinSectionDirection, struct MAv4 &returnToActorPathPositionWithinSectionDirectionUnit, float &returnToActorPathPositionWithinSectionDistanceSquared, float &returnToActorPathPositionWithinSectionDistance, float &returnReciprocalToActorPathPositionWithinSectionDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 actorPathPositionArray[2];
	// struct MAv4 toActorPathDirectionArray[2];
	// float toActorPathDistanceSquaredArray[2];
	// struct MAv4 &rhs;
	// MAreal result;
	auto *actorPath__p = &actorPath;
	auto *section__p = &section;
	auto *position__p = &position;
	auto *returnActorPathParameterWithinSection__p = &returnActorPathParameterWithinSection;
	auto *returnActorPathPositionWithinSection__p = &returnActorPathPositionWithinSection;
	auto *returnToActorPathPositionWithinSectionDirection__p = &returnToActorPathPositionWithinSectionDirection;
	auto *returnToActorPathPositionWithinSectionDirectionUnit__p = &returnToActorPathPositionWithinSectionDirectionUnit;
	auto *returnToActorPathPositionWithinSectionDistanceSquared__p = &returnToActorPathPositionWithinSectionDistanceSquared;
	auto *returnToActorPathPositionWithinSectionDistance__p = &returnToActorPathPositionWithinSectionDistance;
	auto *returnReciprocalToActorPathPositionWithinSectionDistance__p = &returnReciprocalToActorPathPositionWithinSectionDistance;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAv4 MVar8;
  MAv4 MVar9;
  float fVar10;
  MAv4 actorPathPositionArray [2];
  MAv4 toActorPathDirectionArray [2];
  float toActorPathDistanceSquaredArray [2];
  
  *returnActorPathParameterWithinSection__p = actorPathParameter;
  if ((actorPathParameter < section__p->m_extremityValueArray[0]) || (section__p->m_extremityValueArray[1] < actorPathParameter)) {
    MVar8 = ((Life__Actor__Path__Class *)(actorPath__p))->Life__Actor__Path__Class::position(section__p->m_extremityValueArray[0]);
    MVar9 = ((Life__Actor__Path__Class *)(actorPath__p))->Life__Actor__Path__Class::position(section__p->m_extremityValueArray[1]);
    fVar10 = AP_F4(MVar9.m_Vector)[0] - AP_F4(position__p->m_Vector)[0];
    fVar2 = AP_F4(MVar9.m_Vector)[1] - AP_F4(position__p->m_Vector)[1];
    fVar4 = AP_F4(MVar9.m_Vector)[2] - AP_F4(position__p->m_Vector)[2];
    fVar6 = AP_F4(MVar9.m_Vector)[3] - AP_F4(position__p->m_Vector)[3];
    fVar1 = AP_F4(MVar8.m_Vector)[0] - AP_F4(position__p->m_Vector)[0];
    fVar3 = AP_F4(MVar8.m_Vector)[1] - AP_F4(position__p->m_Vector)[1];
    fVar5 = AP_F4(MVar8.m_Vector)[2] - AP_F4(position__p->m_Vector)[2];
    fVar7 = AP_F4(MVar8.m_Vector)[3] - AP_F4(position__p->m_Vector)[3];
    if (fVar1 * fVar1 + fVar3 * fVar3 + fVar5 * fVar5 + fVar7 * fVar7 < fVar10 * fVar10 + fVar2 * fVar2 + fVar4 * fVar4 + fVar6 * fVar6) {
      fVar10 = section__p->m_extremityValueArray[0];
    }
    else {
      fVar10 = section__p->m_extremityValueArray[1];
    }
    *returnActorPathParameterWithinSection__p = fVar10;
    fVar10 = *returnActorPathParameterWithinSection__p;
  }
  else {
    fVar10 = *returnActorPathParameterWithinSection__p;
  }
  MVar8 = ((Life__Actor__Path__Class *)(actorPath__p))->Life__Actor__Path__Class::position(fVar10);
  AP_F4(returnActorPathPositionWithinSection__p->m_Vector)[0] = AP_F4(MVar8.m_Vector)[0];
  AP_F4(returnActorPathPositionWithinSection__p->m_Vector)[1] = AP_F4(MVar8.m_Vector)[1];
  AP_F4(returnActorPathPositionWithinSection__p->m_Vector)[2] = AP_F4(MVar8.m_Vector)[2];
  AP_F4(returnActorPathPositionWithinSection__p->m_Vector)[3] = AP_F4(MVar8.m_Vector)[3];
  MVar8 = AI__directionUnit(*position__p, *returnActorPathPositionWithinSection__p, *returnToActorPathPositionWithinSectionDirection__p, *returnToActorPathPositionWithinSectionDistanceSquared__p, *returnToActorPathPositionWithinSectionDistance__p, *returnReciprocalToActorPathPositionWithinSectionDistance__p);
  AP_F4(returnToActorPathPositionWithinSectionDirectionUnit__p->m_Vector)[0] = AP_F4(MVar8.m_Vector)[0];
  AP_F4(returnToActorPathPositionWithinSectionDirectionUnit__p->m_Vector)[1] = AP_F4(MVar8.m_Vector)[1];
  AP_F4(returnToActorPathPositionWithinSectionDirectionUnit__p->m_Vector)[2] = AP_F4(MVar8.m_Vector)[2];
  AP_F4(returnToActorPathPositionWithinSectionDirectionUnit__p->m_Vector)[3] = AP_F4(MVar8.m_Vector)[3];
  return;
}

// 0x1a92d0 Life::Node::Character::getActorPosition
struct MAv4 Life__Node__Character__getActorPosition(struct CAutoPtr_const_ILifeActor_int_ actorPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType attackActorHamsterFactoryType;
	// uint128_t t1;
	// uint128_t t2;
	MAv4 result;
	AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	ILifeActor *actor = const_cast<ILifeActor *>(actorPtr.m_pPointer);
	if (actor == nullptr) return result;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Character:
		return static_cast<CLifeActor_Character *>(actor)->GetTargettablePosition();
	case EFactoryType_LifeActor_Vehicle:
		return static_cast<CLifeActor_Vehicle *>(actor)->GetPosition();
	case EFactoryType_LifeActor_Camera:
		return static_cast<CLifeActor_Camera *>(actor)->GetPosition();
	case EFactoryType_LifeActor_Helicopter: {
		AIHelicopterClass *heli = static_cast<CLifeActor_Helicopter *>(actor)->GetAIHelicopterObject().m_pPointer;
		if (heli == nullptr) return result;
		return heli->GetPosition();
	}
	case EFactoryType_LifeActor_Marker:
		return static_cast<CLifeActor_Marker *>(actor)->GetPosition();
	case EFactoryType_LifeActor_Path:
		return static_cast<Life__Actor__Path__Class *>(actor)->m_startPosition;
	case EFactoryType_LifeActor_Prop:
	case EFactoryType_LifeActor_WorldProp:
		return static_cast<ILifeActor_Prop *>(actor)->GetPosition();
	case EFactoryType_LifeActor_Train:
		return static_cast<IGetPosition *>(static_cast<QueryGameInterface_IGetPosition_ *>(static_cast<CLifeActor_Train *>(actor)))->GetPosition();
	default:
		return result;
	}
}

// 0x1a9440 Life::Node::Character::getActorPositionChangePerGameStep
struct MAv4 Life__Node__Character__getActorPositionChangePerGameStep(struct CAutoPtr_const_ILifeActor_int_ actorPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType attackActorHamsterFactoryType;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	MAv4 result;
	AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	ILifeActor *actor = const_cast<ILifeActor *>(actorPtr.m_pPointer);
	if (actor == nullptr) return result;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Character:
		return static_cast<CLifeActor_Character *>(actor)->m_positionChangePerGameStep;
	case EFactoryType_LifeActor_Vehicle:
		return static_cast<CLifeActor_Vehicle *>(actor)->m_positionChangePerGameStep;
	case EFactoryType_LifeActor_Helicopter: {
		AIHelicopterClass *heli = static_cast<CLifeActor_Helicopter *>(actor)->GetAIHelicopterObject().m_pPointer;
		if (heli == nullptr) return result;
		MAv4 velocity = heli->GetVelocity();
		float v[4];
		memcpy(v, &velocity, 16);
		float scale = vu0_from_bits(0x3c088889u);
		for (int i = 0; i < 4; ++i) v[i] = vu0_mul(v[i], scale);
		memcpy(&result, v, 16);
		return result;
	}
	case EFactoryType_LifeActor_AIChaseTarget:
	case EFactoryType_LifeActor_Camera:
	case EFactoryType_LifeActor_Collectable:
	case EFactoryType_LifeActor_Cop:
	case EFactoryType_LifeActor_Marker:
	case EFactoryType_LifeActor_Path:
	case EFactoryType_LifeActor_Prop:
	case EFactoryType_LifeActor_Switch:
	case EFactoryType_LifeActor_TestVolume:
	case EFactoryType_LifeActor_Train:
	case EFactoryType_LifeActor_WorldProp:
		AP_SET4(result.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		return result;
	default:
		return result;
	}
}

// 0x1a9580 Life::Node::Character::getActorAlive
bool Life__Node__Character__getActorAlive(struct CAutoPtr_const_ILifeActor_int_ actorPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// EFactoryType attackActorHamsterFactoryType;
	ILifeActor *actor = const_cast<ILifeActor *>(actorPtr.m_pPointer);
	if (actor == nullptr) return false;
	float alive;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Character:
		alive = static_cast<CLifeActor_Character *>(actor)->health();
		break;
	case EFactoryType_LifeActor_Vehicle:
		alive = 1.0f - static_cast<CLifeActor_Vehicle *>(actor)->damage();
		break;
	case EFactoryType_LifeActor_AIChaseTarget:
	case EFactoryType_LifeActor_Camera:
	case EFactoryType_LifeActor_Collectable:
	case EFactoryType_LifeActor_Cop:
	case EFactoryType_LifeActor_Helicopter:
	case EFactoryType_LifeActor_Marker:
	case EFactoryType_LifeActor_Path:
	case EFactoryType_LifeActor_Switch:
	case EFactoryType_LifeActor_TestVolume:
	case EFactoryType_LifeActor_Train:
		return true;
	case EFactoryType_LifeActor_Prop:
	case EFactoryType_LifeActor_WorldProp:
		return !static_cast<ILifeActor_Prop *>(actor)->IsDestroyed();
	default:
		return false;
	}
	return vu0_from_bits(0x3727c5acu) < alive;
}

// 0x1a96c8 Life::Node::Character::getClosestAliveActorPtr
struct CAutoPtr_const_ILifeActor_int_ Life__Node__Character__getClosestAliveActorPtr(struct CActorSetCollection &attackActorSet, struct MAv4 &position) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_ILifeActor_int_ closestAliveActorPtr;
	// float closestAliveActorDistanceSquared;
	// unsigned int numberOfActors;
	// unsigned int actorIndex;
	// struct CAutoPtr_const_ILifeActor_int_ actorPtr;
	// float toActorDistanceSquared;
	// struct MAv4 &rhs;
	CAutoPtr_const_ILifeActor_int_ closestAliveActorPtr;
	closestAliveActorPtr.m_pPointer = nullptr;
	float closestAliveActorDistanceSquared = vu0_from_bits(0x7f7fffffu);
	unsigned int numberOfActors = attackActorSet.SizeOfSet();
	unsigned int actorIndex = 0;
	float pos[4];
	memcpy(pos, &position, 16);
	while (actorIndex < numberOfActors) {
		CAutoPtr_const_ILifeActor_int_ actorPtr;
		actorPtr.m_pPointer = attackActorSet[actorIndex].m_pPointer;
		if (actorPtr.m_pPointer != nullptr && Life__Node__Character__getActorAlive(actorPtr)) {
			MAv4 actorPosition = Life__Node__Character__getActorPosition(actorPtr);
			float ap[4];
			memcpy(ap, &actorPosition, 16);
			float d[4], sq[4];
			for (int i = 0; i < 4; ++i) {
				d[i] = vu0_sub(ap[i], pos[i]);
				sq[i] = vu0_mul(d[i], d[i]);
			}
			float toActorDistanceSquared = vu0_add(vu0_add(vu0_add(sq[0], sq[1]), sq[2]), sq[3]);
			if (toActorDistanceSquared < closestAliveActorDistanceSquared || closestAliveActorPtr.m_pPointer == nullptr) {
				closestAliveActorPtr = actorPtr;
				closestAliveActorDistanceSquared = toActorDistanceSquared;
			}
		}
		++actorIndex;
	}
	return closestAliveActorPtr;
}

// 0x1a98e8 Life::Node::Character::Section::Class::Class
Life__Node__Character__Section__Class::Life__Node__Character__Section__Class(float valueA, float valueB) {
                    /* end of inlined section */
  this->m_range = 1.0f;
  if (valueA < valueB) {
    this->m_extremityValueArray[0] = valueA;
    this->m_extremityValueArray[1] = valueB;
  }
  else {
    this->m_extremityValueArray[0] = valueB;
    this->m_extremityValueArray[1] = valueA;
  }
  this->m_range = this->m_extremityValueArray[1] - this->m_extremityValueArray[0];
}

// 0x1a9930 Life::Node::Character::Section::closestActorPathDataWithinSection
void Life__Node__Character__Section__closestActorPathDataWithinSection(struct Life__Actor__Path__Class &actorPath, struct Life__Node__Character__Section__Class &section, struct MAv4 &position, float &returnClosestActorPathParameterWithinSection, struct MAv4 &returnClosestActorPathPositionWithinSection, struct MAv4 &returnToClosestActorPathPositionWithinSectionDirection, struct MAv4 &returnToClosestActorPathPositionWithinSectionDirectionUnit, float &returnToClosestActorPathPositionWithinSectionDistanceSquared, float &returnToClosestActorPathPositionWithinSectionDistance, float &returnReciprocalToClosestActorPathPositionWithinSectionDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// float &returnToClosestActorPathPositionWithinSectionDistance;
	// float &returnReciprocalToClosestActorPathPositionWithinSectionDistance;
	// float actorPathClosestPositionDistanceSquared;
	// struct MAv4 actorPathClosestPosition;
	// unsigned char actorPathClosestAISplineLineIndex;
	// float actorPathClosestAISplineLineParameter;
	// struct MAv4 actorPathClosestAISplineLineStartPosition;
	// uint128_t t1;
	// uint128_t t2;
	float actorPathClosestPositionDistanceSquared = vu0_from_bits(0x7f7fffffu);
	unsigned char actorPathClosestAISplineLineIndex = 0xff;
	float actorPathClosestAISplineLineParameter = 0.0f;
	MAv4 actorPathClosestAISplineLineStartPosition;
	MAv4 actorPathClosestPosition;
	AP_SET4(actorPathClosestAISplineLineStartPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(actorPathClosestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	float actorPathParameter = actorPath.closestParameter(position, actorPathClosestPositionDistanceSquared, actorPathClosestPosition, actorPathClosestAISplineLineIndex, actorPathClosestAISplineLineParameter, actorPathClosestAISplineLineStartPosition);
	Life__Node__Character__Section__actorPathDataWithinSection(actorPathParameter, actorPath, section, position, returnClosestActorPathParameterWithinSection, returnClosestActorPathPositionWithinSection, returnToClosestActorPathPositionWithinSectionDirection, returnToClosestActorPathPositionWithinSectionDirectionUnit, returnToClosestActorPathPositionWithinSectionDistanceSquared, returnToClosestActorPathPositionWithinSectionDistance, returnReciprocalToClosestActorPathPositionWithinSectionDistance);
}

// 0x1a9a40 Life::Node::Character::Section::farthestActorPathDataWithinSection
void Life__Node__Character__Section__farthestActorPathDataWithinSection(struct Life__Actor__Path__Class &actorPath, struct Life__Node__Character__Section__Class &section, struct MAv4 &position, float &returnFarthestActorPathParameterWithinSection, struct MAv4 &returnFarthestActorPathPositionWithinSection, struct MAv4 &returnToFarthestActorPathPositionWithinSectionDirection, struct MAv4 &returnToFarthestActorPathPositionWithinSectionDirectionUnit, float &returnToFarthestActorPathPositionWithinSectionDistanceSquared, float &returnToFarthestActorPathPositionWithinSectionDistance, float &returnReciprocalToFarthestActorPathPositionWithinSectionDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// float &returnToFarthestActorPathPositionWithinSectionDistance;
	// float &returnReciprocalToFarthestActorPathPositionWithinSectionDistance;
	// float actorPathFarthestPositionDistanceSquared;
	// struct MAv4 actorPathFarthestPosition;
	// unsigned char actorPathFarthestAISplineLineIndex;
	// float actorPathFarthestAISplineLineParameter;
	// struct MAv4 actorPathFarthestAISplineLineStartPosition;
	// uint128_t t1;
	// uint128_t t2;
	float actorPathFarthestPositionDistanceSquared = vu0_from_bits(0x7f7fffffu);
	unsigned char actorPathFarthestAISplineLineIndex = 0xff;
	float actorPathFarthestAISplineLineParameter = 0.0f;
	MAv4 actorPathFarthestAISplineLineStartPosition;
	MAv4 actorPathFarthestPosition;
	AP_SET4(actorPathFarthestAISplineLineStartPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(actorPathFarthestPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	float actorPathParameter = actorPath.farthestParameter(position, actorPathFarthestPositionDistanceSquared, actorPathFarthestPosition, actorPathFarthestAISplineLineIndex, actorPathFarthestAISplineLineParameter, actorPathFarthestAISplineLineStartPosition);
	Life__Node__Character__Section__actorPathDataWithinSection(actorPathParameter, actorPath, section, position, returnFarthestActorPathParameterWithinSection, returnFarthestActorPathPositionWithinSection, returnToFarthestActorPathPositionWithinSectionDirection, returnToFarthestActorPathPositionWithinSectionDirectionUnit, returnToFarthestActorPathPositionWithinSectionDistanceSquared, returnToFarthestActorPathPositionWithinSectionDistance, returnReciprocalToFarthestActorPathPositionWithinSectionDistance);
}

// 0x1a9b50 Life::Node::Character::Target::get
void Life__Node__Character__Target__get(struct CLifeActor_Character &targetActorCharacter, unsigned int gameStepIndex, struct MAv4 &returnInitialTargetPosition, struct MAv4 &returnTargetPositionChangePerGameStep) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  float positionChangePerGameStep_y;
  float positionChangePerGameStep_z;
  float positionChangePerGameStep_w;
  MAv4 position2;
  
  position2 = ((CLifeActor_Character *)((&targetActorCharacter)))->position(gameStepIndex);
  AP_SET4(returnInitialTargetPosition.m_Vector, AP_F4(position2.m_Vector)[0] + 0.0f, AP_F4(position2.m_Vector)[1] + 1.4399999f, AP_F4(position2.m_Vector)[2] + 0.0f, AP_F4(position2.m_Vector)[3] + 0.0f);
  positionChangePerGameStep_y = AP_F4((targetActorCharacter.m_positionChangePerGameStep).m_Vector)[1];
  positionChangePerGameStep_z = AP_F4((targetActorCharacter.m_positionChangePerGameStep).m_Vector)[2];
  positionChangePerGameStep_w = AP_F4((targetActorCharacter.m_positionChangePerGameStep).m_Vector)[3];
  AP_F4(returnTargetPositionChangePerGameStep.m_Vector)[0] =
       AP_F4((targetActorCharacter.m_positionChangePerGameStep).m_Vector)[0];
  AP_F4(returnTargetPositionChangePerGameStep.m_Vector)[1] = positionChangePerGameStep_y;
  AP_F4(returnTargetPositionChangePerGameStep.m_Vector)[2] = positionChangePerGameStep_z;
  AP_F4(returnTargetPositionChangePerGameStep.m_Vector)[3] = positionChangePerGameStep_w;
  return;
}

