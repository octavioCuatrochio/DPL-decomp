	// the PS2 code copies the clip twice more before reading the joint matrix
	HAnimClip clipCopy2 = clip;
	HAnimClip clipCopy1 = clip;
	return clipCopy1.GetJointMatrix(m_data.m_uiRoot, t);
