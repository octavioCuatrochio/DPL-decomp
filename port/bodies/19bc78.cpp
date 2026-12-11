	static const float identity[16] = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
	MAm4 m4Matrix;
	memcpy(&m4Matrix, identity, sizeof(m4Matrix));
	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			m4Matrix = piMovingObject->GetMatrix();
		}
	}
	return m4Matrix;
