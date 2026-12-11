	MAq MVar1;
	MAreal MVar2;
	float angle;
	MAreal MVar4;
	MAm3 result;
	HAnimClip aHStack_60 [4];
	MAq MStack_50;
	HAnimClip aHStack_40 [4];

	aHStack_60[0] = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
	MVar1 = ((HAnimClip *)(aHStack_60))->HAnimClip::GetRootRotation();
	for (int i = 0; i < 4; i++) {
		AP_F4(MStack_50.m_Quaternion)[i] = AP_F4(MVar1.m_Quaternion)[i];
	}
	result = MStack_50;
	((HAnimClip *)(aHStack_60))->~HAnimClip();
	MVar2 = maATan2(AP_F4(result.m_Matrix.col[2])[0],AP_F4(result.m_Matrix.col[2])[2]);
	aHStack_40[0] = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
	angle = ((HAnimClip *)(aHStack_40))->HAnimClip::GetDuration();
	MVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetPlaybackSpeed();
	((HAnimClip *)(aHStack_40))->~HAnimClip();
	this->m_data->m_animLinearRotationY = MVar2 / (angle / MVar4);
	return;
