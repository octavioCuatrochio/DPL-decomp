	if (this->m_bExploded != false && this->m_bChassisBroken != false && this->m_MChassisDPID != -1) {
		MAm4 combined = matrix * this->m_pDParts[this->m_MChassisDPID].m_PhysTrans;
		for (int col = 0; col < 4; col++) {
			for (int lane = 0; lane < 4; lane++) {
				AP_F4(matrix.m_Matrix.col[col])[lane] = AP_F4(combined.m_Matrix.col[col])[lane];
			}
		}
	}
