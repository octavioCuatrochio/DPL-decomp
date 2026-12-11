	float impX = AP_F4(impulse->m_Vector)[0];
	float impY = AP_F4(impulse->m_Vector)[1];
	float impZ = AP_F4(impulse->m_Vector)[2];
	float impW = AP_F4(impulse->m_Vector)[3];
	if (unused0 == nullptr) {
		return false;
	}
	PHobject *ourPhysics = this->m_piHandling.m_pPointer->GetPhysicsObject();
	if ((PHobject *)unused0 != ourPhysics) {
		collidedmaincar = false;
	}
	float otherMass = phObjectMass((OBobject *)unused0);
	float twiceMass = fabsf(otherMass + otherMass);
	if (fabsf(otherMass) < (1.0f < twiceMass ? twiceMass : 1.0f) * 5e-06f) {
		return false;
	}
	float ourMass = phObjectMass((OBobject *)this->m_piHandling.m_pPointer->GetPhysicsObject());
	float invMass = 1.0f / ourMass;
	impX = impX * invMass;
	impY = impY * invMass;
	impZ = impZ * invMass;
	float impWSq = (impW * invMass) * (impW * invMass);
	float lengthSq = impX * impX + impY * impY + impZ * impZ;
	if (!(lengthSq < 9.9999994e-11f)) {
		impulseL = sqrtf(lengthSq);
	} else {
		impulseL = 0.0f;
	}
	if (5e-06f <= fabsf(impulseL)) {
		float invLength = 1.0f / impulseL;
		AP_F4(impulseN.m_Vector)[0] = impX * invLength;
		AP_F4(impulseN.m_Vector)[1] = impY * invLength;
		AP_F4(impulseN.m_Vector)[2] = impZ * invLength;
		AP_F4(impulseN.m_Vector)[3] = impWSq;
	} else {
		AP_F4(impulseN.m_Vector)[0] = 0.0f;
		AP_F4(impulseN.m_Vector)[1] = 0.0f;
		AP_F4(impulseN.m_Vector)[2] = 0.0f;
		AP_F4(impulseN.m_Vector)[3] = 0.0f;
	}
	float effectiveImpulse;
	if (collidedmaincar == false) {
		effectiveImpulse = impulseL * (ourMass / phObjectMass((OBobject *)unused0));
	} else {
		effectiveImpulse = impulseL;
	}
	if (effectiveImpulse < 5.75f && !noearlyexit) {
		return false;
	}
	if ((collisionFrameInfo->flags & 1) == 0) {
		float *position = phObjectPosition(unused0);
		auto &frameToWorld = collisionFrameInfo->frame.frameToWorld;
		float *impact = AP_F4(collisionFrameInfo->object[0].impactPoint.m_Vector);
		for (int lane = 0; lane < 3; lane++) {
			AP_F4(colpoint.m_Vector)[lane] = AP_F4(frameToWorld.m_Matrix.col[0])[lane] * impact[0] +
			                                AP_F4(frameToWorld.m_Matrix.col[1])[lane] * impact[1] +
			                                AP_F4(frameToWorld.m_Matrix.col[2])[lane] * impact[2] + position[lane];
		}
		AP_F4(colpoint.m_Vector)[3] = AP_F4(frameToWorld.m_Matrix.col[0])[3] + position[3];
	} else {
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(colpoint.m_Vector)[lane] = AP_F4(collisionFrameInfo->object[0].impactPoint.m_Vector)[lane];
		}
	}
	return true;
