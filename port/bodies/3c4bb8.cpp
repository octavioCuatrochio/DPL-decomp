	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____))) NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
