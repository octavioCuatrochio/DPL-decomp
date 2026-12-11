	CLifeNode_PlayStreamedAudio *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) CLifeNode_PlayStreamedAudio;
	node->m_playList.nEntries = 0;
	node->m_playList.nCurrent = 0;
	node->m_playList.playOrder[0] = 0xff;
	node->m_playList.pEntries = nullptr;
	return node;
