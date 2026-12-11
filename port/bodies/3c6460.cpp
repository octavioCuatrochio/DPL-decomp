	SubAnimation *animation = static_cast<SubAnimation *>(hamster__cage_detail__AllocateCageSlot(ECageType_GenericSubAnimation));
	for (int i = 0; i < 4; i++) {
		CAdditionalClip &clip = animation->m_AdditionalClips[i];
		clip.m_timeAlpha = -1.0f;
		clip.m_blendAlpha = 0.0f;
		clip.m_previousTimeAlpha = -1.0f;
		clip.m_previousBlendAlpha = 0.0f;
		clip.m_op = 2;
		clip.m_clip = nullptr;
		clip.m_timeAlphaUpdated = false;
		clip.m_blendAlphaUpdated = false;
	}
	animation->m_op = static_cast<t_AnimationOp>(0);
	animation->m_underlyingSkeleton.m_pPointer = nullptr;
	animation->m_nextSubAnimation.m_pPointer = nullptr;
	animation->m_nAdditionalClips = 0;
	animation->m_jointMap.m_jointMap = 0;
	animation->m_Clip = nullptr;
	return animation;
