	Life__Node__Character__Shoot__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) Life__Node__Character__Shoot__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_hamsterRandom.seed(0);
	node->m_numberOfLifeActorCharacterStepsUntilShoot = 0;
	node->m_actorCharacterShoot = true;
	node->m_characterToFireSuccessFor = 0;
	node->m_charactersWhoHaveCheckedCallback = 0;
	return node;
