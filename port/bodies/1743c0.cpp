	IVehicle *displayVehicle = m_piDisplayVehicle.m_pPointer;
	if (displayVehicle != nullptr) {
		if (displayVehicle != m_piEntryVehicle.m_pPointer) {
			CAutoPtr_IVehicle_int_ noVehicle;
			noVehicle.m_pPointer = nullptr;
			m_GarageCam.SetVehicle(noVehicle);
			CAutoPtr_IInformOnDeletion_int_ informee;
			informee.m_pPointer = this;
			CAutoPtr_const_IVehicle_int_ subject;
			subject.m_pPointer = m_piDisplayVehicle.m_pPointer;
			((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->CancelInformOfDeletion(informee, subject, 1);
			CAutoPtr_const_IVehicle_int_ piToDelete;
			piToDelete.m_pPointer = m_piDisplayVehicle.m_pPointer;
			m_piDisplayVehicle.m_pPointer = nullptr;
			ICreateVehicle *creator = static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[0xc4]);
			creator->DeleteObject(piToDelete);
		}
	}
	m_piDisplayVehicle.m_pPointer = nullptr;
