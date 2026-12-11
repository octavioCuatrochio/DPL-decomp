	int count = (int)(this->passengers.m_pNext - this->passengers.m_Stack);
	for (int i = count - 1; i >= 0; i--) {
		CVehicle__sPassengers__sPassenger &passenger = this->passengers.m_Stack[i];
		if (passenger.piChar.m_pPointer != nullptr && passenger.bCanBeDetached != false) {
			passenger.piChar.m_pPointer->TakeImpactDamageWhileInVehicle(1000.0f, CAutoPtr_IVehicle_int_{(IVehicle *)pOwner});
		}
	}
