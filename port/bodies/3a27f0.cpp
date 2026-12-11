	CLifeActor_SpecialEffect *effect = new (hamster__cage_detail__AllocateCageSlot(ECageType_LifeSystemActors_Small)) CLifeActor_SpecialEffect;
	effect->m_particleEffectHandle.m_pEffect = nullptr;
	effect->m_particleEffectHandle.m_uiEffectIssueNum = 0;
	return effect;
