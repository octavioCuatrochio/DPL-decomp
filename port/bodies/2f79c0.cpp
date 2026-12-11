	MAv4 position = this->m_piQueryHandling.m_pPointer->GetPosition();
	if (this->m_bExploded != false && this->m_bChassisBroken != false && this->m_MChassisDPID != -1) {
		MAm4 &chassisTrans = this->m_pDParts[this->m_MChassisDPID].m_PhysTrans;
		AP_F4(position.m_Vector)[0] = AP_F4(position.m_Vector)[0] + AP_F4(chassisTrans.m_Matrix.col[3])[0];
		AP_F4(position.m_Vector)[1] = AP_F4(position.m_Vector)[1] + AP_F4(chassisTrans.m_Matrix.col[3])[1];
		AP_F4(position.m_Vector)[2] = AP_F4(position.m_Vector)[2] + AP_F4(chassisTrans.m_Matrix.col[3])[2];
		AP_F4(position.m_Vector)[3] = 1.0f;
	}
	return position;
