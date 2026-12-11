	// Hand-written from the asm (0x2fc3f0).
	pair_hamster__CAutoPtr_IVehicle_int__pair_hamster__CAutoPtr_IHandlingInternal_int__hamster__CAutoPtr_const_IVehicleSpecification_int_____ result;
	result.first.m_pPointer = nullptr;
	result.second.first.m_pPointer = nullptr;
	result.second.second.m_pPointer = nullptr;
	IVehicleSpecification *spec = ((IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1])->GetVehicleSpecification(eType).m_pPointer;
	if (spec == nullptr) {
		return result;
	}
	CVehicleSpecification *cspec = (CVehicleSpecification *)spec;
	eType = cspec->GetVehicleType();
	if (this->IsDeprecated(eType) && (int)this->m_pref.m_state == 2) {
		return result;
	}
	if (phObjectFindFree(g_physics_engine) != 2) {
		return result;
	}
	EFactoryType objType = cspec->GetObjectType();
	void *veh = gpVehicleObjectBufferHolder != nullptr ? gpVehicleObjectBufferHolder->MakeVehicleFactoryObjectFromBuffer(objType) : nullptr;
	EFactoryType handlingType = cspec->GetHandlingType();
	void *hand = gpVehicleObjectBufferHolder != nullptr ? gpVehicleObjectBufferHolder->MakeVehicleFactoryObjectFromBuffer(handlingType) : nullptr;
	result.second.first.m_pPointer = (IHandlingInternal *)hand;
	result.second.second.m_pPointer = spec;
	result.first.m_pPointer = (IVehicle *)veh;
	return result;
