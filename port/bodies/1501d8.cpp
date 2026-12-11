	CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	for (int role = eCharacterRole_Player; role < 6; role++) {
		auto &characters = characterManager->GetCharacters((ECharacterRoles)role);
		for (size_t index = 0; index < characters.m_size; index++) {
			MAv4 position = characters.m_array[index].m_pPointer->GetPosition();
			float *p = AP_F4(position.m_Vector);
			float *c = AP_F4(checkPosition.m_Vector);
			float dx = p[0] - c[0];
			float dy = p[1] - c[1];
			float dz = p[2] - c[2];
			float dw = p[3] - c[3];
			if (dx * dx + dy * dy + dz * dz + dw * dw < radius * radius) {
				return true;
			}
		}
	}
	return false;
