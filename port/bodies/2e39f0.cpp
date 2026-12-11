	if (this->state != eLoose) {
		return;
	}
	uint i = (uint)(this - &pOwner->m_pDSecs->m_DSecs[0]);
	SNewVehicleHierarchyPart *mypart = pOwner->m_pParts + pOwner->m_pDPLUT[i];
	bool detachNow = false;
	if (mypart->m_eType == 1 && (uint)(mypart->m_eSubType - 0x23) < 2) {
		detachNow = true;
	} else if (mypart->m_eType == 1 && mypart->m_eSubType == 5) {
		if (((CVehicleSpecification *)(pOwner->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleHasAPickupGateBoot()) {
			detachNow = true;
		}
	}
	if (detachNow) {
		if (bnodrop) {
			this->Revert(pOwner);
		} else {
			if (pOwner->GetDamageSectionHolderIfNecessary() && pOwner->GetMovingPartHolderIfNecessary() && i != 0xffffffff) {
				MAm4 partTransform;
				pOwner->GetFlattenedPartTransform(pOwner->m_pDPLUT[i], partTransform);
				cDamageSection *pDSec = &pOwner->m_pDSecs->GetDSec(i);
				pDSec->DSstatechange(eDetached, pOwner, partTransform, true, nullptr, false);
			}
		}
	} else {
		sOpenCarDoorInstruction inst;
		bool idontcare;
		inst.data.startangle = pOwner->GetDoorOpenPosition(i, (ePartSubType)mypart->m_eSubType, idontcare, nullptr);
		inst.data.fBlendFromPhysics = 0;
		inst.data.fBlendToPhysics = 0;
		inst.data.fForcePhysical = 0;
		inst.data.fForceNonPhysical = 0;
		inst.data.isslidingdoor = 0;
		inst.msgid = eMsgOpenCarDoor;
		inst.data.partID = (ePartSubType)mypart->m_eSubType;
		inst.data.time = 0.5f;
		inst.data.delay = 0.0f;
		inst.data.endangle = 0.0f;
		pOwner->SendVehicleMessage(inst);
		this->Revert(pOwner);
	}
