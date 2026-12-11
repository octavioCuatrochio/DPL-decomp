	sVehicleDataHeader *header = (sVehicleDataHeader *)pBuffer;
	bool withHandling = ((flags ^ 1) & 1) != 0;
	header->version = 4;
	header->size = 0xc;
	header->vehicleoffset = 0xffff;
	header->mainphysicsoffset = 0xffff;
	header->hasMEextradata = 0;
	header->hasVelPhysics = 0;
	header->pad32 = 0;
	header->handlingoffset = 0xc;
	if (withHandling) {
		header->vehicleoffset = (uint16)(this->m_piHandling.m_pPointer->GetCreationDataSize() + 0xc);
	} else {
		header->vehicleoffset = 0xc;
	}
	void *pData = (uint8 *)pBuffer + 0xc;
	if (!withHandling) {
		header->handlingoffset = 0xffff;
		header->mainphysicsoffset = 0xffff;
	} else {
		this->m_piHandling.m_pPointer->SaveCreationData(pData, *header);
		pData = (uint8 *)pData + this->m_piHandling.m_pPointer->GetCreationDataSize();
		header->mainphysicsoffset = (uint16)(header->mainphysicsoffset + header->handlingoffset);
	}
	this->SaveCreationDataInternal(pData);
