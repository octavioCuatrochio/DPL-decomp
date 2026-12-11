	CDriver4 *object = new CDriver4();
	link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *timeFrameLink = object;
	timeFrameLink->m_next = timeFrameLink;
	timeFrameLink->m_prev = timeFrameLink;
	return static_cast<IGame *>(object);
