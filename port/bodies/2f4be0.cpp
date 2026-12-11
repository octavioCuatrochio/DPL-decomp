	if (pDoorState != nullptr) {
		pDoorState->duration = 0.0f;
		pDoorState->endangle = 0.0f;
		pDoorState->startangle = 0.0f;
		pDoorState->timeleft = 0.0f;
	}
	if (pid > -1 && pid < this->m_NumDS) {
		cDamageSection *pDSec = nullptr;
		if (this->m_pDSecs != nullptr) {
			pDSec = this->m_pDSecs->m_DSecs + pid;
		}
		if (pDSec == nullptr) {
			bIsHeOff = false;
		} else {
			if (3 < (int)pDSec->GetState()) {
				bIsHeOff = true;
				return 0.0f;
			}
			bIsHeOff = false;
		}
		CVehicle__sAnimatingPanelManager *doorOpener = this->m_pDoorOpener;
		if (doorOpener != nullptr) {
			int doorIndex = -1;
			for (int i = 0; i < doorOpener->ndoors; i++) {
				CVehicle__sAnimatingPanel &door = doorOpener->doors[i];
				if (pst == door.params.partID && door.params.delay == 0.0f) {
					if (pDoorState != nullptr) {
						pDoorState->startangle = door.params.startangle;
						pDoorState->endangle = door.params.endangle;
						pDoorState->duration = 1.0f / door.ootimefull;
						pDoorState->timeleft = door.params.time + 0.008333334f;
					}
					doorIndex = i;
					break;
				}
			}
			if (doorIndex == -1 && pDoorState != nullptr) {
				pDoorState->endangle = 0.0f;
				pDoorState->startangle = 0.0f;
				pDoorState->timeleft = 0.0f;
				pDoorState->duration = 0.0f;
			}
			if (doorIndex != -1) {
				CVehicle__sAnimatingPanel &door = doorOpener->doors[doorIndex];
				bool physicsOverride = false;
				float jointAngle = 0.0f;
				if (pDSec != nullptr) {
					physicsOverride = 2 < (ushort)pDSec->state && pDSec->pPhys != nullptr;
					if (pDSec->pPhys != nullptr && pDSec->GetState() == eLoose) {
						float jointPos = BITCAST(float, phObjectGetJointPos((OBobject *)pDSec->pPhys));
						jointAngle = (jointPos - -0.7853982f) * 0.63661975f;
					}
				}
				float startAngle = door.params.startangle;
				if (door.params.fBlendFromPhysics != 0 && physicsOverride) {
					startAngle = jointAngle;
				}
				float endAngle = door.params.endangle;
				if (door.params.fBlendToPhysics != 0 && physicsOverride) {
					endAngle = jointAngle;
				}
				float fraction = 1.0f - (door.params.time + 0.008333334f) * door.ootimefull;
				if (pDoorState != nullptr) {
					pDoorState->endangle = endAngle;
					pDoorState->startangle = startAngle;
				}
				return startAngle * (1.0f - fraction) + endAngle * fraction;
			}
		}
		if (pDSec != nullptr && pDSec->pPhys != nullptr && pDSec->GetState() == eLoose) {
			float jointPos = BITCAST(float, phObjectGetJointPos((OBobject *)pDSec->pPhys));
			return (jointPos - -0.7853982f) * 0.63661975f;
		}
	}
	return 0.0f;
