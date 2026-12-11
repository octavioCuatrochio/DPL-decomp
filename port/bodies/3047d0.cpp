	for (unsigned int list = 0; list < 4; list++) {
		for (unsigned int node = 0; node < 0x40; node++) {
			this->m_VisitLists[list][node].part = 0xffffffffu;
			this->m_VisitLists[list][node].pop = 0;
		}
	}
	this->FillVisitList(PT_PANEL);
	this->FillVisitList(PT_WHEEL);
	this->FillVisitList(PT_HEADER_BIT);
	this->FillVisitList(PT_MOVINGPART);
