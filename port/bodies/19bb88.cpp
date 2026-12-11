	MAv4 velocity;
	AP_SET4(velocity.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			velocity = piMovingObject->GetVelocity();
		}
	}
	return velocity;
