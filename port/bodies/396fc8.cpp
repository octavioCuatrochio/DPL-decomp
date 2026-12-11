	StraightSection *section = new (hamster__cage_detail__AllocateCageSlot(ECageType_StraightSegment)) StraightSection;
	section->ePavementPieceType = PavementPieceTypeNumberOf;
	AP_SET4(section->m_v4ExtremityStart.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4(section->m_v4Tangent.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	section->m_rLength = 0.0f;
	section->m_rreciprocalLength = 0.0f;
	return section;
