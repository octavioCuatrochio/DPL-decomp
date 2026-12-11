	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___))) NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IButtonInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
