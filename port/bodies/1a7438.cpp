	unsigned int count = 0;
	CollectionHeader *setList = this->m_pSetList;
	this->m_lastUpdateFrame = ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame;
	if (setList != nullptr) {
		count = setList->count;
	}
	bool allDead = true;
	for (unsigned int index = 0; index != count; index++) {
		ILifeActor *actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
		switch (actor->hamsterFactoryType()) {
		case EFactoryType_LifeActor_Vehicle: {
			actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
			IQueryActorInterface *atomInterface = actor->QueryInterface(EActorInterface_Atom).m_pPointer;
			if (atomInterface == nullptr) {
				break;
			}
			ILifeInstance_Vehicle *vehicleInstance = static_cast<ILifeInstance_Vehicle *>(
				static_cast<ILifeAtom_HasCreationData *>(static_cast<ILifeInstance *>(atomInterface)));
			IVehicle *vehicle = vehicleInstance->IVehiclePtr().m_pPointer;
			if (vehicle == nullptr) {
				break;
			}
			bool vehicleDead = false;
			if (allDead) {
				vehicleDead = vehicle->QueryVehicleDeathState() != 0;
			}
			allDead = vehicleDead;
			break;
		}
		case EFactoryType_LifeActor_Character:
			if (allDead) {
				allDead = !IsMemberAlive(index);
			}
			else {
				allDead = false;
			}
			break;
		case EFactoryType_LifeActor_Prop:
		case EFactoryType_LifeActor_WorldProp: {
			actor = this->m_pActorFactory.m_pPointer->GetActor(setList[index + 1].count).m_pPointer;
			bool propSmashed = false;
			if (allDead) {
				propSmashed = static_cast<ILifeActor_Prop *>(actor)->IsSmashed();
			}
			allDead = propSmashed;
			break;
		}
		default:
			break;
		}
	}
	if (allDead) {
		this->m_currentState = EStateOfActors_AllDead;
	}
	else {
		this->m_currentState = EStateOfActors_SomeAlive;
	}
	return this->m_currentState;
