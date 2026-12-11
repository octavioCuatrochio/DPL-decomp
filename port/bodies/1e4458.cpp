	CMenuScreen *pScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	pScreen->ResetButtons(false, true, false);
	pScreen->ResetElements(false);
	pScreen->Activate(true);
