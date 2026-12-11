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
