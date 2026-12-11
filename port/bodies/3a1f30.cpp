	CLifeActor_Collectable *collectable = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_Collectable;
	collectable->m_attractorHandle.m_element = nullptr;
	collectable->m_attractorHandle.m_issue = 0;
	return collectable;
