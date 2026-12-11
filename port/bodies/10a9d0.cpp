	AIVirtualVehicleClass *virtualVehicle = AIVehicle.GetVirtualVehiclePtr();
	if (virtualVehicle == nullptr) {
		return;
	}
	ePartSubType lights[10];
	int lightsArrayIndex = 0;
	if (virtualVehicle->m_bNightlightsOn != false) {
		lights[0] = PST_LHEADLIGHT;
		lights[1] = PST_RHEADLIGHT;
		lights[2] = PST_LSIDELIGHT;
		lights[3] = PST_RSIDELIGHT;
		lightsArrayIndex = 4;
	}
	if (virtualVehicle->m_bBrakeLightsOn != false) {
		lights[lightsArrayIndex] = PST_LBRAKELIGHT;
		lights[lightsArrayIndex + 1] = PST_RBRAKELIGHT;
		lightsArrayIndex = lightsArrayIndex + 2;
	}
	if (virtualVehicle->m_bLeftIndicatorOn != false) {
		lights[lightsArrayIndex] = PST_FLINDICATOR;
		lights[lightsArrayIndex + 1] = PST_BLINDICATOR;
		lightsArrayIndex = lightsArrayIndex + 2;
	}
	else if (virtualVehicle->m_bRightIndicatorOn != false) {
		lights[lightsArrayIndex] = PST_FRINDICATOR;
		lights[lightsArrayIndex + 1] = PST_BRINDICATOR;
		lightsArrayIndex = lightsArrayIndex + 2;
	}
	lights[lightsArrayIndex] = PST_INVALID;

	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[0x25];
	MAreal ratio = ((float)(int)(gameTime->m_nGameFrame - virtualVehicle->m_ui32StepGameFrame) + gameTime->m_fStepFraction)
		* AIVehicle.m_rNumberOfStepsBetweenAICivilianCarStepReciprocal;
	if (1.0f < ratio) {
		ratio = 1.0f;
	}
	MAm4 oldTransformationMatrix = virtualVehicle->m_mam4OldTransformationMatrix;
	MAm4 newTransformationMatrix = virtualVehicle->m_mam4NewTransformationMatrix;
	MAm4 lerpedTransformationMatrix = LinearInterpolate(oldTransformationMatrix, newTransformationMatrix, ratio, 1, 2);
	virtualVehicle->m_mam4CurrentTransformationMatrix = lerpedTransformationMatrix;
	if (actuallyDraw) {
		VirtualVehicle__draw(viewportDrawAutoPtr, lerpedTransformationMatrix, virtualVehicle->m_piVehicleSpecification,
			virtualVehicle->m_i32Tint, lights, 0, nullptr);
	}
	eVehicleType vehicleClass = ((CVehicleSpecification *)virtualVehicle->m_piVehicleSpecification.m_pPointer)->GetVehicleClass();
	bool isBike = vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
	if (!(isBike && virtualVehicle->m_bDriver != false)) {
		return;
	}
	ECharacterType characterType = (ECharacterType)0x1d;
	bool driverFound = false;
	for (fixed_list_node_pointers *node = characterList.m_end.next; node != &characterList.m_end; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (character.GetAIVehicleAutoPtr().m_pPointer == &AIVehicle) {
			characterType = character.m_VirtualCharacter.m_eCharacterType;
			driverFound = true;
		}
	}
	if (!driverFound) {
		return;
	}
	MAv4 offset;
	GetSeatedOffset(virtualVehicle->m_piVehicleSpecification, lerpedTransformationMatrix, EVehicleDoor_FrontLeft, offset);
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[0] = AP_F4(offset.m_Vector)[0];
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[1] = AP_F4(offset.m_Vector)[1];
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[2] = AP_F4(offset.m_Vector)[2];
	AP_F4(lerpedTransformationMatrix.m_Matrix.col[3])[3] = AP_F4(offset.m_Vector)[3];
	ECheapAnim cheapAnim = ECheapAnim_None;
	long driveType = virtualVehicle->m_piVehicleSpecification.m_pPointer->GetDriveType();
	if (driveType == 0xc) {
		cheapAnim = ECheapAnim_Bike_MCross;
	}
	else if (driveType == 6) {
		cheapAnim = ECheapAnim_Bike_Sports;
	}
	else if (driveType == 0xd) {
		cheapAnim = ECheapAnim_Bike_Chopper;
	}
	CCharacterRendering::Static_VeryCheapDraw(viewportDrawAutoPtr, lerpedTransformationMatrix, characterType,
		cheapAnim, virtualVehicle->m_i32Tint, 1.0f);
