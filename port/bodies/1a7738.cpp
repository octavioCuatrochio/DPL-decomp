	CollectionHeader *setList = this->m_pSetList;
	if (setList == nullptr) {
		return false;
	}
	ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Vehicle: {
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		IQueryActorInterface *atomInterface = actor->QueryInterface(EActorInterface_Atom).m_pPointer;
		if (atomInterface == nullptr) {
			return false;
		}
		ILifeInstance_Vehicle *vehicleInstance = static_cast<ILifeInstance_Vehicle *>(
			static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atomInterface)));
		IVehicle *vehicle = vehicleInstance->IVehiclePtr().m_pPointer;
		if (vehicle == nullptr) {
			return false;
		}
		return vehicle->QueryVehicleDeathState() == 0;
	}
	case EFactoryType_LifeActor_Character: {
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		float health = static_cast<CLifeActor_Character *>(actor)->health();
		return 0.0f < health;
	}
	case EFactoryType_LifeActor_Marker:
		return true;
	case EFactoryType_LifeActor_Prop:
	case EFactoryType_LifeActor_WorldProp: {
		actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		return !static_cast<ILifeActor_Prop *>(actor)->IsSmashed();
	}
	default:
		return false;
	}
