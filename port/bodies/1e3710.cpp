	CMenuScreen *pScreen = m_ScreensList.m_array[m_nCurScreenIndex].m_pPointer;
	m_fFrameTime = m_fFrameTime + 0.008333334f;
	if (m_bSpooling != false) {
		CMenuScreenLoader *pLoader = (CMenuScreenLoader *)(_7hamster_g_aSingletons[ESingletonType_MenuScreenLoader]);
		m_nContainerId = pLoader->GetContainerID();
		if (!pLoader->IsMaterialsLoaded(pScreen->m_ExpData.strScreenTag)) {
			return;
		}
	}
	if (0 < (int)m_eActionAfterDeactivate) {
		this->DeactivateStageStep();
		return;
	}
	rNavHelper.mouseHelper = m_mouseHelper;
	pScreen->Step(rNavHelper);
	if ((rNavHelper.actionWanted & 1) != 0 && g_bMenuGone == false && pScreen->m_bSkipSetActiveButton == false) {
		pScreen->SetActiveButton(rNavHelper.index);
	}
	if ((rNavHelper.actionWanted & 4) != 0 && g_bMenuGone == false) {
		CAutoPtr_IUserCommand_int_ noSender;
		noSender.m_pPointer = nullptr;
		((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand(rNavHelper.message, noSender);
	}
	if ((rNavHelper.actionWanted & 2) != 0 && g_bMenuGone == false) {
		this->AddScreenToStack(rNavHelper.index, false);
	}
	if ((rNavHelper.actionWanted & 8) == 0) {
		m_bSkipDropbackAfterSetScreen = false;
	} else {
		if (m_bSkipDropbackAfterSetScreen == false && g_bMenuGone == false && pScreen->m_ExpData.bDisableDropBack == 0) {
			if (m_ScreenIndexStackList.m_allocator.m_size == 0) {
				CAutoPtr_IUserCommand_int_ noSender;
				noSender.m_pPointer = nullptr;
				((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"exitmenu", noSender);
			} else {
				pScreen->DeActivate(false);
				m_eActionAfterDeactivate = eActionAfterDeactivate_DropBack;
			}
		}
		m_bSkipDropbackAfterSetScreen = false;
	}
	g_bMenuGone = false;
	m_mouseHelper.haveEvent = false;
