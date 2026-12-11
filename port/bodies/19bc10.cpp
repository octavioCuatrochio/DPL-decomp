	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			return piMovingObject->GetHeading();
		}
	}
	return 0.0f;
