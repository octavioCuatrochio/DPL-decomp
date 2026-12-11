	ILifeActor *piAttachedTo = (this->m_piAttachedTo).m_pPointer;
	MAv4 v4WorldPos = this->m_v4Position;
	if (piAttachedTo != nullptr) {
		CAutoPtr_IQueryActorInterface_int_ queryInterface = piAttachedTo->QueryInterface(EActorInterface_MovingObject);
		IMovingObject *piMovingObject = static_cast<QueryGameInterface_IMovingObject_ *>(queryInterface.m_pPointer);
		if (piMovingObject != nullptr) {
			MAm4 matrix = piMovingObject->GetMatrix();
			float *pos = AP_F4(v4WorldPos.m_Vector);
			float *col0 = AP_F4(matrix.m_Matrix.col[0]);
			float *col1 = AP_F4(matrix.m_Matrix.col[1]);
			float *col2 = AP_F4(matrix.m_Matrix.col[2]);
			float *col3 = AP_F4(matrix.m_Matrix.col[3]);
			float x = pos[0], y = pos[1], z = pos[2], w = pos[3];
			pos[0] = col0[0] * x + col1[0] * y + col2[0] * z + col3[0] * w;
			pos[1] = col0[1] * x + col1[1] * y + col2[1] * z + col3[1] * w;
			pos[2] = col0[2] * x + col1[2] * y + col2[2] * z + col3[2] * w;
			pos[3] = col0[3] * x + col1[3] * y + col2[3] * z + col3[3] * w;
		}
	}
	return v4WorldPos;
