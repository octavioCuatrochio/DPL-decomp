	uint32 datasize = (uint32)this->GetCreationDataSize() + 0xc;
	if ((flags & 1) == 0) {
		datasize = datasize + (uint32)this->m_piHandling.m_pPointer->GetCreationDataSize();
	}
	SSizeAndAlignment result;
	result.nSize = datasize;
	result.nAlignment = 4;
	return result;
