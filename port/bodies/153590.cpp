	CCharacter *character = inPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	MAv4 currentPosition = character->GetPosition();
	float px = AP_F4(currentPosition.m_Vector)[0];
	float py = AP_F4(currentPosition.m_Vector)[1];
	float pz = AP_F4(currentPosition.m_Vector)[2];
	float pw = AP_F4(currentPosition.m_Vector)[3];
	// vector from the pedestrian to where it wants to go
	float toX = AP_F4(v4InOutFinalPosition.m_Vector)[0] - px;
	float toY = AP_F4(v4InOutFinalPosition.m_Vector)[1] - py;
	float toZ = AP_F4(v4InOutFinalPosition.m_Vector)[2] - pz;
	float toW = AP_F4(v4InOutFinalPosition.m_Vector)[3] - pw;

	CAutoPtr_const_GenericPavementWrapper_int_ path = inPedestrian.m_pPointer->m_CPedestrianRoute.getCurrentGenericPath();
	MAreal parameter = inPedestrian.m_pPointer->GetCurrentJourneySegmentParameter();
	MAv4 tangent = path.m_pPointer->TravelAlignedTangent(parameter);
	MAv4 normal = path.m_pPointer->TravelAlignedNormal(parameter);
	float nx = AP_F4(normal.m_Vector)[0];
	float ny = AP_F4(normal.m_Vector)[1];
	float nz = AP_F4(normal.m_Vector)[2];
	float nw = AP_F4(normal.m_Vector)[3];
	// make the tangent point the way the pedestrian is heading
	if (toX * AP_F4(tangent.m_Vector)[0] + toY * AP_F4(tangent.m_Vector)[1] + toZ * AP_F4(tangent.m_Vector)[2] + toW * AP_F4(tangent.m_Vector)[3] < 0.0f) {
		AP_F4(tangent.m_Vector)[0] = AP_F4(tangent.m_Vector)[0] * -1.0f;
		AP_F4(tangent.m_Vector)[1] = AP_F4(tangent.m_Vector)[1] * -1.0f;
		AP_F4(tangent.m_Vector)[2] = AP_F4(tangent.m_Vector)[2] * -1.0f;
		AP_F4(tangent.m_Vector)[3] = AP_F4(tangent.m_Vector)[3] * -1.0f;
	}
	float targetOffset = toX * nx + toY * ny + toZ * nz + toW * nw;
	MAreal distanceSquaredUnused;
	MAv4 closestPosition;
	path.m_pPointer->closestParameter(currentPosition, distanceSquaredUnused, closestPosition);
	float offset = (px - AP_F4(closestPosition.m_Vector)[0]) * nx + (py - AP_F4(closestPosition.m_Vector)[1]) * ny +
		(pz - AP_F4(closestPosition.m_Vector)[2]) * nz + (pw - AP_F4(closestPosition.m_Vector)[3]) * nw + targetOffset;
	bool beyondLeft = offset < -0.75f;
	float sideStep = 0.0f;
	if (beyondLeft) {
		sideStep = targetOffset - (offset + 0.75f);
	}
	bool beyondRight = 0.75f < offset;
	if (beyondRight) {
		sideStep = targetOffset - (offset - 0.75f);
	}
	if (!(beyondRight || beyondLeft)) {
		return false;
	}
	// pull the final position back inside the corridor
	float distanceSquared = toX * toX + toY * toY + toZ * toZ + toW * toW;
	float alongStep;
	if (distanceSquared < sideStep * sideStep) {
		sideStep = sideStep < 0.0f ? -sqrtf(distanceSquared) : sqrtf(distanceSquared);
		alongStep = 0.0f;
	} else {
		alongStep = sqrtf(distanceSquared - sideStep * sideStep);
	}
	AP_F4(v4InOutFinalPosition.m_Vector)[0] = px + nx * sideStep + AP_F4(tangent.m_Vector)[0] * alongStep;
	AP_F4(v4InOutFinalPosition.m_Vector)[1] = py + ny * sideStep + AP_F4(tangent.m_Vector)[1] * alongStep;
	AP_F4(v4InOutFinalPosition.m_Vector)[2] = pz + nz * sideStep + AP_F4(tangent.m_Vector)[2] * alongStep;
	AP_F4(v4InOutFinalPosition.m_Vector)[3] = pw + nw * sideStep + AP_F4(tangent.m_Vector)[3] * alongStep;
	return true;
