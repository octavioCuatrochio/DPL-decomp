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
			orientationMatrix.m_Matrix.col[1] = makeVec(0.0f, 1.0f, 0.0f, 0.0f).m_Vector;
			orientationMatrix.m_Matrix.col[2] = makeVec(0.0f, 0.0f, 1.0f, 0.0f).m_Vector;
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
