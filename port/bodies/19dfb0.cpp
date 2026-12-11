	// Hand-written from the asm (0x19dfb0): replay the stored step parameters through the
	// virtual step() with the current game frame and no AI colliders.
	this->step((unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame,
		this->m_initialPosition, this->m_positionChangePerGameStep, this->m_constrainPositionChange,
		ePHOTDynamics, ccmOBJECT_COLLISION_ONLY, this->m_initialHeading, this->m_headingChangePerGameStep,
		this->m_crouch, this->m_cowerIfCrouched, this->m_strafeAndWeaponDrawn, this->m_shootIfWeaponDrawn,
		this->m_melee, this->m_weaponDrawn, this->m_inaccuracy, this->m_vehiclePtr, this->m_vehicleDoor,
		this->m_targetPosition, this->m_arrested, this->m_weapon, 0, nullptr);
	return 4;
