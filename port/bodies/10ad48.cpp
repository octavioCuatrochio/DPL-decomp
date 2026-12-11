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
			if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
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
