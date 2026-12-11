	CollectionHeader *setList = this->m_pSetList;
	if (setList == nullptr) {
		return false;
	}
	unsigned int gameStepIndex = (unsigned int)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Vehicle:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<CLifeActor_Vehicle *>(actor)->position(gameStepIndex);
		break;
	case EFactoryType_LifeActor_Character:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<CLifeActor_Character *>(actor)->GetTargettablePosition();
		break;
	case EFactoryType_LifeActor_Marker:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<CLifeActor_Marker *>(actor)->GetPosition();
		break;
	case EFactoryType_LifeActor_Prop:
	case EFactoryType_LifeActor_WorldProp:
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		r = static_cast<ILifeActor_Prop *>(actor)->GetPosition();
		break;
	default:
		return false;
	}
	return true;
