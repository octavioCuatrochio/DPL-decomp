	CollectionHeader *setList = this->m_pSetList;
	if (setList != nullptr && setList->count != 0) {
		unsigned int i = 0;
		do {
			ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[i + 1].count).m_pPointer;
			i++;
			actor->Delete();
		} while (i < this->m_pSetList->count);
	}
