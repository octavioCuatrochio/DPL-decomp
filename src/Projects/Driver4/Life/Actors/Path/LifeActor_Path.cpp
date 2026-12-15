// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Actors/Path/LifeActor_Path.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/Path/LifeActor_Path.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x195dd0 Life::Actor::Path::Class::Initialise
struct CAutoPtr_ILifeActor_int_ Life__Actor__Path__Class::Initialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, unsigned int unused1, uint64 UID, struct SLifeDataObjects *lifeDataObjectsPtr) {
	auto makeVec = [](float x, float y, float z, float w) {
		float f[4] = {x, y, z, w};
		MAv4 v;
		memcpy(&v, f, sizeof(v));
		return v;
	};
	struct SPathData pathData;
	m_pOwner = lifeDataObjectsPtr->m_lifeEventData;
	m_UID = UID;
	pathData.points.m_size = 0;
	lifePropertyStreamPtr.m_pPointer->GetPath((char *)"Path", pathData);
	m_AISplineLineArraySize = 0;
	m_startPosition = makeVec(0.0f, 0.0f, 0.0f, 1.0f);
	m_length = 0.0f;
	if (pathData.size != 0) {
		memcpy(&m_startPosition, &pathData.points.m_array[0], sizeof(m_startPosition));
		m_AISplineLineArraySize = (unsigned char)(pathData.size - 1);
		if (m_AISplineLineArraySize > 0x1f) {
			m_AISplineLineArraySize = 0x1f;
		}
		unsigned int index = 0;
		while (index < m_AISplineLineArraySize) {
			MAv4 startPointPosition;
			MAv4 endPointPosition;
			memcpy(&startPointPosition, &pathData.points.m_array[index], sizeof(startPointPosition));
			memcpy(&endPointPosition, &pathData.points.m_array[index + 1], sizeof(endPointPosition));
			MAv4 direction = makeVec(0.0f, 0.0f, 1.0f, 0.0f);
			float lengthSquared = 0.0f;
			float length = 0.0f;
			float reciprocalLength = 0.0f;
			AI__directionUnit(startPointPosition, endPointPosition, direction, lengthSquared, length, reciprocalLength);
			MAv4 normalDirectionUnit = makeVec(1.0f, 0.0f, 0.0f, 0.0f);
			MAv4 binormalDirectionUnit = makeVec(0.0f, 1.0f, 0.0f, 0.0f);
			MAv4 tangentDirectionUnit = direction;
			AI__tangentDirectionToCoordinateFrame(direction, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit);
			MAm4 orientationMatrix;
			orientationMatrix.m_Matrix.col[0] = normalDirectionUnit.m_Vector;
			// asm 0x195fb8..0x195fd4: col1 = binormal, col2 = tangent (stored through the column pointers)
			orientationMatrix.m_Matrix.col[1] = binormalDirectionUnit.m_Vector;
			orientationMatrix.m_Matrix.col[2] = tangentDirectionUnit.m_Vector;
			orientationMatrix.m_Matrix.col[3] = makeVec(0.0f, 0.0f, 0.0f, 1.0f).m_Vector;
			MAq orientation = MAq::construct(orientationMatrix);
			m_AISplineLineArray[index] = AI__Spline__LineClass(orientation, length);
			m_length = m_length + length;
			index++;
		}
	}
	if (1e-05f < m_length) {
		m_reciprocalLength = 1.0f / m_length;
	} else {
		m_reciprocalLength = 0.0f;
	}
	return CAutoPtr_ILifeActor_int_{this};
}

// 0x196138 Life::Actor::Path::Class::Create
bool Life__Actor__Path__Class::Create() {
  ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_UID, (char *)"Path", (char *)"Enable");
  return true;
}

// 0x196170 Life::Actor::Path::Class::Delete
void Life__Actor__Path__Class::Delete() {
  ((CLifeDebug *)(&((this->m_pOwner).m_pPointer)->m_debug))->CLifeDebug::AddActorLogMessage(this->m_UID, (char *)"Path", (char *)"Disable");
  return;
}

// 0x1961a8 Life::Actor::Path::Class::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ Life__Actor__Path__Class::QueryInterface(EActorInterface unused0) {
  return CAutoPtr_IQueryActorInterface_int_{(decltype(CAutoPtr_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x1961b0 Life::Actor::Path::Class::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ Life__Actor__Path__Class::QueryInterface__c(EActorInterface unused0) {
  return CAutoPtr_const_IQueryActorInterface_int_{(decltype(CAutoPtr_const_IQueryActorInterface_int_::m_pPointer))((IQueryActorInterface *)0x0)};
}

// 0x1961b8 Life::Actor::Path::Class::position
struct MAv4 Life__Actor__Path__Class::position(float parameter) {
	return AI__Spline__position(m_startPosition, m_AISplineLineArraySize, m_AISplineLineArray, m_length, parameter);
}

// 0x1961e8 Life::Actor::Path::Class::position
struct MAv4 Life__Actor__Path__Class::position(AIExtremityEnum extremity) {
	return AI__Spline__position(m_startPosition, m_AISplineLineArraySize, m_AISplineLineArray, extremity);
}

// 0x196210 Life::Actor::Path::Class::tangentDirectionUnit
struct MAv4 Life__Actor__Path__Class::tangentDirectionUnit(float parameter) {
	return AI__Spline__tangentDirectionUnit(m_startPosition, m_AISplineLineArraySize, m_AISplineLineArray, m_length, parameter);
}

// 0x196240 Life::Actor::Path::Class::coordinateFrame
void Life__Actor__Path__Class::coordinateFrame(float parameter, struct MAv4 &returnTangentDirectionUnit, struct MAv4 &returnNormalDirectionUnit, struct MAv4 &returnBinormalDirectionUnit) {
	AI__Spline__coordinateFrame(m_startPosition, m_AISplineLineArraySize, m_AISplineLineArray, m_length, parameter, returnTangentDirectionUnit, returnNormalDirectionUnit, returnBinormalDirectionUnit);
}

// 0x196280 Life::Actor::Path::Class::closestParameter
float Life__Actor__Path__Class::closestParameter(struct MAv4 &position, float &returnClosestDistanceSquared, struct MAv4 &returnClosestPosition, unsigned char &returnClosestAISplineLineIndex, float &returnClosestAISplineLineParameter, struct MAv4 &returnClosestAISplineLineStartPosition) {
	return AI__Spline__closestParameter(m_startPosition, m_AISplineLineArraySize, m_AISplineLineArray, m_reciprocalLength, position, returnClosestDistanceSquared, returnClosestPosition, returnClosestAISplineLineIndex, returnClosestAISplineLineParameter, returnClosestAISplineLineStartPosition);
}

// 0x1962d0 Life::Actor::Path::Class::farthestParameter
float Life__Actor__Path__Class::farthestParameter(struct MAv4 &position, float &returnFarthestDistanceSquared, struct MAv4 &returnFarthestPosition, unsigned char &returnFarthestAISplineLineIndex, float &returnFarthestAISplineLineParameter, struct MAv4 &returnFarthestAISplineLineStartPosition) {
	return AI__Spline__farthestParameter(m_startPosition, m_AISplineLineArraySize, m_AISplineLineArray, m_reciprocalLength, position, returnFarthestDistanceSquared, returnFarthestPosition, returnFarthestAISplineLineIndex, returnFarthestAISplineLineParameter, returnFarthestAISplineLineStartPosition);
}

// 0x196320 Life::Actor::Path::Class::AISplineLineIndex
unsigned char Life__Actor__Path__Class::AISplineLineIndex(float parameter, float &returnAISplineLineParameter, struct MAv4 &returnAISplineLineStartPosition) {
	return AI__Spline__lineIndex(m_startPosition, m_AISplineLineArraySize, m_AISplineLineArray, m_length, parameter, returnAISplineLineParameter, returnAISplineLineStartPosition);
}

