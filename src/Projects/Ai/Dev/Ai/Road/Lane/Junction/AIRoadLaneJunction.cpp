// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Ai/Dev/Ai/Road/Lane/Junction/AIRoadLaneJunction.cpp
// Bodies: python3 -I tools/agent.py body Projects/Ai/Dev/Ai/Road/Lane/Junction/AIRoadLaneJunction.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x30e610 AI::Road::Lane::Junction::Exit::Class::position
struct MAv4 AI__Road__Lane__Junction__Exit__Class::position(float parameter, struct AI__Road__Lane__Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, struct AI__Road__Lane__Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 theControlPointPosition0;
	// struct MAm4 matrix;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal y;
	// MAreal dummy;
	auto *fromRoadLane__p = &fromRoadLane;
	auto *toRoadLane__p = &toRoadLane;
  MAv4 MVar1;
  MAv4 MVar2;
  int iVar3;
  int iVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fStack_50;
  float fStack_4c;
  float fStack_48;
  float fStack_44;
  
  MVar1 = ((AI__Road__Lane__Class *)(fromRoadLane__p))->AI__Road__Lane__Class::position(fromRoadLaneExtremity);
  iVar4 = (this->m_controlPointPosition1ZAndLowControlPointPosition1Y & 0xffffff) - 0x800000;
  iVar3 = (this->m_controlPointPosition1XAndHiControlPointPosition1Y & 0xffffff) - 0x800000;
  fVar6 = (float)(iVar4 + (short)this->m_controlPointPosition2ZDelta) * 0.01f;
  fVar5 = (float)iVar3 * 0.01f;
  fVar11 = (float)(int)((this->m_controlPointPosition1XAndHiControlPointPosition1Y >> 0x10 & 0xff00 | this->m_controlPointPosition1ZAndLowControlPointPosition1Y >> 0x18) - 0x8000) * 0.01f;
  fVar8 = (float)iVar4 * 0.01f;
  fVar12 = (float)(iVar3 + (short)this->m_controlPointPosition2XDelta) * 0.01f;
  fVar10 = (float)(int)(short)this->m_controlPointPosition2Y * 0.01f;
  MVar2 = ((AI__Road__Lane__Class *)(toRoadLane__p))->AI__Road__Lane__Class::position(toRoadLaneExtremity);
  fVar9 = parameter * parameter;
  fVar7 = fVar9 * parameter;
  fStack_50 = AP_F4(MVar1.m_Vector)[0];
  fStack_4c = AP_F4(MVar1.m_Vector)[1];
  fStack_48 = AP_F4(MVar1.m_Vector)[2];
  fStack_44 = AP_F4(MVar1.m_Vector)[3];
  AP_F4(MVar1.m_Vector)[0] =
       fStack_50 * 1.0f + (fVar5 - fStack_50) * 3.0f * parameter +
       ((fStack_50 - fVar5 * 2.0f) + fVar12) * 3.0f * fVar9 +
       (((fVar5 * 3.0f - fStack_50) - fVar12 * 3.0f) + AP_F4(MVar2.m_Vector)[0]) * fVar7;
  AP_F4(MVar1.m_Vector)[1] =
       fStack_4c * 1.0f + (fVar11 - fStack_4c) * 3.0f * parameter +
       ((fStack_4c - fVar11 * 2.0f) + fVar10) * 3.0f * fVar9 +
       (((fVar11 * 3.0f - fStack_4c) - fVar10 * 3.0f) + AP_F4(MVar2.m_Vector)[1]) * fVar7;
  AP_F4(MVar1.m_Vector)[2] =
       fStack_48 * 1.0f + (fVar8 - fStack_48) * 3.0f * parameter +
       ((fStack_48 - fVar8 * 2.0f) + fVar6) * 3.0f * fVar9 +
       (((fVar8 * 3.0f - fStack_48) - fVar6 * 3.0f) + AP_F4(MVar2.m_Vector)[2]) * fVar7;
  AP_F4(MVar1.m_Vector)[3] =
       fStack_44 * 1.0f + (1.0f - fStack_44) * 3.0f * parameter +
       ((fStack_44 - 2.0f) + 1.0f) * 3.0f * fVar9 +
       (((3.0f - fStack_44) - 3.0f) + AP_F4(MVar2.m_Vector)[3]) * fVar7;
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x30e828 AI::Road::Lane::Junction::Exit::Class::tangentDirectionUnit
struct MAv4 AI__Road__Lane__Junction__Exit__Class::tangentDirectionUnit(float parameter, struct AI__Road__Lane__Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, struct AI__Road__Lane__Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 theControlPointPosition0;
	// struct MAm4 matrix;
	// struct MAv4 tangent;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal y;
	// MAreal dummy;
	auto *fromRoadLane__p = &fromRoadLane;
	auto *toRoadLane__p = &toRoadLane;
  float fVar1;
  float fVar3;
  float fVar4;
  MAv4 MVar2;
  int iVar5;
  int iVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  
  fVar15 = 1.0f;
  MVar2 = ((AI__Road__Lane__Class *)(fromRoadLane__p))->AI__Road__Lane__Class::position(fromRoadLaneExtremity);
  iVar6 = (this->m_controlPointPosition1ZAndLowControlPointPosition1Y & 0xffffff) - 0x800000;
  iVar5 = (this->m_controlPointPosition1XAndHiControlPointPosition1Y & 0xffffff) - 0x800000;
  fVar8 = (float)(iVar6 + (short)this->m_controlPointPosition2ZDelta) * 0.01f;
  fVar1 = AP_F4(MVar2.m_Vector)[0];
  fVar3 = AP_F4(MVar2.m_Vector)[1];
  fVar4 = AP_F4(MVar2.m_Vector)[2];
  fVar7 = (float)iVar5 * 0.01f;
  fVar13 = (float)(int)((this->m_controlPointPosition1XAndHiControlPointPosition1Y >> 0x10 & 0xff00 | this->m_controlPointPosition1ZAndLowControlPointPosition1Y >> 0x18) - 0x8000) * 0.01f;
  fVar10 = (float)iVar6 * 0.01f;
  fVar14 = (float)(iVar5 + (short)this->m_controlPointPosition2XDelta) * 0.01f;
  fVar12 = (float)(int)(short)this->m_controlPointPosition2Y * 0.01f;
  MVar2 = ((AI__Road__Lane__Class *)(toRoadLane__p))->AI__Road__Lane__Class::position(toRoadLaneExtremity);
  fVar11 = parameter * parameter;
  fVar9 = fVar11 * parameter;
  fVar1 = (fVar7 - fVar1) * 3.0f * 1.0f + ((fVar1 - fVar7 * 2.0f) + fVar14) * 6.0f * parameter +
          (((fVar7 * 3.0f - fVar1) - fVar14 * 3.0f) + AP_F4(MVar2.m_Vector)[0]) * 3.0f * fVar11 + fVar9 * 0.0f;
  fVar3 = (fVar13 - fVar3) * 3.0f * 1.0f + ((fVar3 - fVar13 * 2.0f) + fVar12) * 6.0f * parameter +
          (((fVar13 * 3.0f - fVar3) - fVar12 * 3.0f) + AP_F4(MVar2.m_Vector)[1]) * 3.0f * fVar11 + fVar9 * 0.0f
  ;
  fVar4 = (fVar10 - fVar4) * 3.0f * 1.0f + ((fVar4 - fVar10 * 2.0f) + fVar8) * 6.0f * parameter +
          (((fVar10 * 3.0f - fVar4) - fVar8 * 3.0f) + AP_F4(MVar2.m_Vector)[2]) * 3.0f * fVar11 + fVar9 * 0.0f;
  fVar15 = fVar15 / SQRT(fVar1 * fVar1 + fVar3 * fVar3 + fVar4 * fVar4);
  AP_F4(MVar2.m_Vector)[0] = fVar1 * fVar15;
  AP_F4(MVar2.m_Vector)[1] = fVar3 * fVar15;
  AP_F4(MVar2.m_Vector)[2] = fVar4 * fVar15;
  AP_F4(MVar2.m_Vector)[3] = 0.0f;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x30ea98 AI::Road::Lane::Junction::Exit::Class::coordinateFrame
void AI__Road__Lane__Junction__Exit__Class::coordinateFrame(float parameter, struct AI__Road__Lane__Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, struct AI__Road__Lane__Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
	auto *fromRoadLane__p = &fromRoadLane;
	auto *toRoadLane__p = &toRoadLane;
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  MAv4 MVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  fVar4 = 1.0f;
  MVar1 = this->tangentDirectionUnit(parameter, *fromRoadLane__p, fromRoadLaneExtremity, *toRoadLane__p, toRoadLaneExtremity);
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[0] = AP_F4(MVar1.m_Vector)[0];
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[1] = AP_F4(MVar1.m_Vector)[1];
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[2] = AP_F4(MVar1.m_Vector)[2];
  AP_F4(returnTangentDirectionUnit__p->m_Vector)[3] = AP_F4(MVar1.m_Vector)[3];
  fVar2 = AP_F4(returnTangentDirectionUnit__p->m_Vector)[2];
  fVar3 = -AP_F4(returnTangentDirectionUnit__p->m_Vector)[0];
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = fVar2;
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = 0.0f;
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = fVar3;
  AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = 0.0f;
  if (1e-05f < ABS(AP_F4(returnTangentDirectionUnit__p->m_Vector)[1])) {
    fVar4 = fVar4 / SQRT(fVar2 * fVar2 + 0.0f + fVar3 * fVar3 + 0.0f);
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[0] = fVar2 * fVar4;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[1] = fVar4 * 0.0f;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[2] = fVar3 * fVar4;
    AP_F4(returnNormalDirectionUnit__p->m_Vector)[3] = fVar4 * 0.0f;
    fVar2 = AP_F4(returnNormalDirectionUnit__p->m_Vector)[0];
  }
  else {
    fVar2 = AP_F4(returnNormalDirectionUnit__p->m_Vector)[0];
  }
  fVar5 = AP_F4(returnTangentDirectionUnit__p->m_Vector)[1];
  fVar6 = AP_F4(returnNormalDirectionUnit__p->m_Vector)[2];
  fVar4 = AP_F4(returnTangentDirectionUnit__p->m_Vector)[0];
  fVar3 = AP_F4(returnTangentDirectionUnit__p->m_Vector)[2];
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[0] = fVar5 * fVar6;
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[1] = fVar3 * fVar2 - fVar6 * fVar4;
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[2] = -(fVar2 * fVar5);
  AP_F4(returnBinormalDirectionUnit__p->m_Vector)[3] = 0.0f;
  return;
}

// 0x30eb98 AI::Road::Lane::Junction::Exit::Class::closestParameter
float AI__Road__Lane__Junction__Exit__Class::closestParameter(struct MAv4 &position, struct AI__Road__Lane__Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, struct AI__Road__Lane__Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity, float &returnDistanceSquared, struct MAv4 &returnClosestPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// float parameter;
	// struct MAv4 origin;
	// struct DataClass closestData;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Road__Lane__Junction__Exit__ClosestParameter__DataClass_7_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ closestDataIterator;
	// struct DataClass secondClosestData;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Road__Lane__Junction__Exit__ClosestParameter__DataClass_7_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ secondClosestDataIterator;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// unsigned int positionIndex;
	// struct MAv4 thePosition;
	// struct MAv4 &rhs;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Road__Lane__Junction__Exit__ClosestParameter__DataClass_7_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ dataIterator;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// float lineParameter;
	// MAreal dummy;
	// MAreal s;
	// Hand-written from the asm (0x30eb98): sample 7 positions into the static list, take the two closest
	// samples, then project position onto the segment between them.
	typedef struct fixed_list_node_DataClass_ Node;
	DataListClass &dataList = _Q62AI4Road4Lane8Junction4Exit16ClosestParameter_dataList;
	const float farDistanceSquared = BITCAST(float, 0x7f7fffffu);   // .rodata 0x44d578 (FLT_MAX)
	// inlined clear(): pop_back size times
	for (uint32 s = (uint32)dataList.m_allocator.m_size - 1; s != 0xffffffffu; s--) {
		struct fixed_list_node_pointers *p = dataList.m_end.prev;
		struct fixed_list_node_pointers *new_back = p->prev;
		p->prev = dataList.m_allocator.m_next_free;
		dataList.m_allocator.m_next_free = p;
		dataList.m_allocator.m_num_freed = (uint32)dataList.m_allocator.m_num_freed + 1;
		dataList.m_allocator.m_size = (uint32)dataList.m_allocator.m_size - 1;
		new_back->next = &dataList.m_end;
		dataList.m_end.prev = new_back;
	}
	const float *pos = AP_F4(position.m_Vector);
	float parameter = 0.0f;
	for (unsigned int positionIndex = 0; positionIndex < 7; positionIndex++) {
		struct DataClass data;
		data.m_position = this->position(parameter, fromRoadLane, fromRoadLaneExtremity, toRoadLane, toRoadLaneExtremity);
		const float *thePosition = AP_F4(data.m_position.m_Vector);
		float dx = thePosition[0] - pos[0], dy = thePosition[1] - pos[1], dz = thePosition[2] - pos[2];
		data.m_parameter = parameter;
		parameter = parameter + BITCAST(float, 0x3e2aaaabu);   // 1/6
		data.m_distanceSquared = dx * dx + dy * dy + dz * dz;
		dataList.push_back(data);
	}
	if (AI__Road__Lane__Junction__Exit__Class__closestParameter__origin__guard == 0) {
		AI__Road__Lane__Junction__Exit__Class__closestParameter__origin__guard = 1;
		AP_SET4(AI__Road__Lane__Junction__Exit__Class__closestParameter__origin.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	}
	struct DataClass closestData;
	closestData.m_position = AI__Road__Lane__Junction__Exit__Class__closestParameter__origin;
	closestData.m_distanceSquared = farDistanceSquared;
	closestData.m_parameter = 0.5f;
	struct fixed_list_node_pointers *closestDataIterator = &dataList.m_end;
	for (struct fixed_list_node_pointers *it = dataList.m_end.next; it != &dataList.m_end; it = it->next) {
		struct DataClass &value = reinterpret_cast<Node *>(it)->value;
		if (value.m_distanceSquared < closestData.m_distanceSquared || closestDataIterator == &dataList.m_end) {
			closestData = value;
			closestDataIterator = it;
		}
	}
	// inlined erase(closestDataIterator) (runs on m_end itself when the list is empty, as on the PS2)
	{
		struct fixed_list_node_pointers *prev = closestDataIterator->prev;
		struct fixed_list_node_pointers *next = closestDataIterator->next;
		prev->next = next;
		next->prev = prev;
		closestDataIterator->prev = dataList.m_allocator.m_next_free;
		dataList.m_allocator.m_next_free = closestDataIterator;
		dataList.m_allocator.m_num_freed = (uint32)dataList.m_allocator.m_num_freed + 1;
		dataList.m_allocator.m_size = (uint32)dataList.m_allocator.m_size - 1;
	}
	struct DataClass secondClosestData;
	secondClosestData.m_position = AI__Road__Lane__Junction__Exit__Class__closestParameter__origin;
	secondClosestData.m_distanceSquared = farDistanceSquared;
	secondClosestData.m_parameter = 0.5f;
	struct fixed_list_node_pointers *secondClosestDataIterator = &dataList.m_end;
	for (struct fixed_list_node_pointers *it = dataList.m_end.next; it != &dataList.m_end; it = it->next) {
		struct DataClass &value = reinterpret_cast<Node *>(it)->value;
		if (value.m_distanceSquared < secondClosestData.m_distanceSquared || secondClosestDataIterator == &dataList.m_end) {
			secondClosestData = value;
			secondClosestDataIterator = it;
		}
	}
	const float *c = AP_F4(closestData.m_position.m_Vector);
	const float *sc = AP_F4(secondClosestData.m_position.m_Vector);
	float direction[4];
	for (int l = 0; l < 4; l++)
		direction[l] = sc[l] - c[l];
	float lengthSquared = direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2];
	float length;
	if (!(1e-05f < lengthSquared) || !(1e-05f < (length = sqrtf(lengthSquared)))) {
		returnDistanceSquared = closestData.m_distanceSquared;
		returnClosestPosition.m_Vector = closestData.m_position.m_Vector;
		return closestData.m_parameter;
	}
	float reciprocalLength = 1.0f / length;
	float unit[4];
	for (int l = 0; l < 4; l++)
		unit[l] = direction[l] * reciprocalLength;
	float a = pos[0] * unit[0] + pos[1] * unit[1] + pos[2] * unit[2];
	float b = c[0] * unit[0] + c[1] * unit[1] + c[2] * unit[2];
	float lineParameter = (a - b) * reciprocalLength;
	if (lineParameter < 0.0f)
		lineParameter = 0.0f;
	else if (1.0f < lineParameter)
		lineParameter = 1.0f;
	float *out = AP_F4(returnClosestPosition.m_Vector);
	float closest[4];
	for (int l = 0; l < 4; l++)
		closest[l] = c[l] + direction[l] * lineParameter;
	AP_SET4(returnClosestPosition.m_Vector, closest[0], closest[1], closest[2], closest[3]);
	float result = closestData.m_parameter + lineParameter * (secondClosestData.m_parameter - closestData.m_parameter);
	const float *p2 = AP_F4(position.m_Vector);
	float ex = out[0] - p2[0], ey = out[1] - p2[1], ez = out[2] - p2[2];
	returnDistanceSquared = ex * ex + ey * ey + ez * ez;
	return result;
}

// 0x30f008 AI::Road::Lane::Junction::Exit::Class::import
void AI__Road__Lane__Junction__Exit__Class::import(unsigned int unused0) {
  return;
}

// 0x30f028 AI::Road::Lane::Junction::Exit::Class::splineCurvature
Enum__6_12975 AI__Road__Lane__Junction__Exit__Class::splineCurvature() {
  return (Enum__6_12975)((uint32)(unsigned short)this->m_splineCurvatureAndLength >> 0xe);   // lhu + srl
}

// 0x30f038 AI::Road::Lane::Junction::Exit::Class::length
float AI__Road__Lane__Junction__Exit__Class::length() {
  return (float)(this->m_splineCurvatureAndLength & 0x3fff) * 0.01f;
}

// 0x30f060 AI::Road::Lane::Junction::Exit::Class::reciprocalLength
float AI__Road__Lane__Junction__Exit__Class::reciprocalLength() {
  return 1.0f / ((float)(this->m_splineCurvatureAndLength & 0x3fff) * 0.01f);
}

// 0x30f0a0 AI::Road::Lane::Junction::Exit::Class::position
struct MAv4 AI__Road__Lane__Junction__Exit__Class::position(AIExtremityEnum extremity, struct AI__Road__Lane__Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, struct AI__Road__Lane__Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	auto *fromRoadLane__p = &fromRoadLane;
	auto *toRoadLane__p = &toRoadLane;
  MAv4 MVar1;
  
  if (extremity == AIExtremityStart) {
    toRoadLaneExtremity = fromRoadLaneExtremity;
    toRoadLane__p = fromRoadLane__p;
  }
  MVar1 = ((AI__Road__Lane__Class *)(toRoadLane__p))->AI__Road__Lane__Class::position(toRoadLaneExtremity);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x30f0d8 AI::Road::Lane::Junction::Exit::Class::tangentDirectionUnit
struct MAv4 AI__Road__Lane__Junction__Exit__Class::tangentDirectionUnit(AIExtremityEnum extremity, struct AI__Road__Lane__Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, struct AI__Road__Lane__Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity) {
	auto *fromRoadLane__p = &fromRoadLane;
	auto *toRoadLane__p = &toRoadLane;
  MAv4 MVar1;
  float parameter;
  
  parameter = 1.0f;
  if (extremity == AIExtremityStart) {
    parameter = 0.0f;
  }
  MVar1 = this->tangentDirectionUnit(parameter, *fromRoadLane__p, fromRoadLaneExtremity, *toRoadLane__p, toRoadLaneExtremity);
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x30f120 AI::Road::Lane::Junction::Exit::Class::coordinateFrame
void AI__Road__Lane__Junction__Exit__Class::coordinateFrame(AIExtremityEnum extremity, struct AI__Road__Lane__Class &fromRoadLane, AIExtremityEnum fromRoadLaneExtremity, struct AI__Road__Lane__Class &toRoadLane, AIExtremityEnum toRoadLaneExtremity, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	auto *fromRoadLane__p = &fromRoadLane;
	auto *toRoadLane__p = &toRoadLane;
	auto *returnTangentDirectionUnit__p = &returnTangentDirectionUnit;
	auto *returnNormalDirectionUnit__p = &returnNormalDirectionUnit;
	auto *returnBinormalDirectionUnit__p = &returnBinormalDirectionUnit;
  float parameter;
  
  parameter = 1.0f;
  if (extremity == AIExtremityStart) {
    parameter = 0.0f;
  }
  this->coordinateFrame(parameter, *fromRoadLane__p, fromRoadLaneExtremity, *toRoadLane__p, toRoadLaneExtremity, *returnTangentDirectionUnit__p, *returnNormalDirectionUnit__p, *returnBinormalDirectionUnit__p);
  return;
}

