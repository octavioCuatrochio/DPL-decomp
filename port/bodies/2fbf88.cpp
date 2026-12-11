	// Hand-written from the asm (0x2fbf88). pData is a creation blob: three self-relative uint16
	// offsets at +2/+4/+6 (0xffff = absent) must all be present.
	CAutoPtr_IVehicle_int_ none = {nullptr};
	char *blob = (char *)pData;
	auto section = [blob](int at) -> char * {
		uint16 off;
		memcpy(&off, blob + at, 2);
		return off == 0xffff ? nullptr : blob + off;
	};
	bool valid = false;
	if (section(2) != nullptr && section(4) != nullptr && section(6) != nullptr) {
		valid = true;
	}
	if (!valid) {
		return none;
	}
	auto stuff = this->CreateUninitialisedVehicle(eType);
	IHandlingInternal *hand = stuff.second.first.m_pPointer;
	IVehicle *veh = stuff.first.m_pPointer;
	// TODO(asm 0x2fc04c): the PS2 destroys each factory object through vtable slot 1 (in-charge 2,
	// no delete) before giving its buffer back; dpl.h declares no virtual destructor for
	// IHandlingInternal / IVehicle, so only the buffer release is done here.
	auto discard = [&]() {
		if (hand != nullptr) {
			if (gpVehicleObjectBufferHolder != nullptr) {
				gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(hand);
			}
			stuff.second.first.m_pPointer = nullptr;
		}
		if (veh != nullptr) {
			if (gpVehicleObjectBufferHolder != nullptr) {
				gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(veh);
			}
			stuff.first.m_pPointer = nullptr;
		}
	};
	if (hand == nullptr || veh == nullptr || stuff.second.second.m_pPointer == nullptr) {
		discard();
		return none;
	}
	if (hand->Initialise(pData, stuff.second.second) != true) {
		discard();
		return none;
	}
	veh->Initialise(pData, CAutoPtr_IHandling_int_{(IHandling *)hand}, stuff.second.second);
	SVehicleData &slot = this->m_vVehicles.m_array[this->m_vVehicles.m_size];
	slot.piVehicle.m_pPointer = veh;
	slot.piHandling.m_pPointer = hand;
	slot.bHasVultures = false;
	this->m_vVehicles.m_size = this->m_vVehicles.m_size + 1;
	hand->SetVehicle(CAutoPtr_IVehicle_int_{veh});
	return stuff.first;
