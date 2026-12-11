	char moodName[128];
	char moodFlag[128];
	uint moodStart;
	struct SDataRequest dataRequests[4];
	char Token[32];
	MAreal startTime;
	static char *moodTitles[10] = {
		(char *)"Day beginning", (char *)"Day Early", (char *)"Day", (char *)"Late Day", (char *)"End Day",
		(char *)"Night Beginning", (char *)"Night Early", (char *)"Night", (char *)"Night Late", (char *)"Night End"
	};
	uint moodCount = 0;
	dataRequests[0].nameTag = (char *)"MOOD";
	dataRequests[0].dataType = EDT_STRING;
	dataRequests[0].dataAddress = moodName;
	dataRequests[1].nameTag = (char *)"START";
	dataRequests[1].dataType = EDT_UINT;
	dataRequests[1].dataAddress = &moodStart;
	dataRequests[2].nameTag = (char *)"FLAG";
	dataRequests[2].dataType = EDT_UINT;
	dataRequests[2].dataAddress = moodFlag;
	dataRequests[3].nameTag = (char *)"ENDMOOD";
	dataRequests[3].dataType = EDT_NONE;
	dataRequests[3].dataAddress = nullptr;
	this->m_InitialRateofTime = 60.0f;
	((CTextFileParser *)(&this->m_fileParser))->CTextFileParser::SkipWhiteSpace(this->m_pBuffer);
	while (true) {
		char *&file = this->m_pBuffer;
		CTextFileParser *parser = &this->m_fileParser;
		if (parser->CTextFileParser::GetCharCode(file) == CC_EOF) break;
		bool found = false;
		parser->CTextFileParser::ScanWord(Token, file, 0x20);
		if (strcasecmp((char *)"TIME", Token) == 0) {
			parser->CTextFileParser::ScanFloat(&startTime, file);
			(this->m_lifeTime).startHour = (int)(startTime);
			this->SetLifeTime(startTime * 3600.0f);
		} else if (strcasecmp((char *)"RATE", Token) == 0) {
			parser->CTextFileParser::ScanFloat(&this->m_InitialRateofTime, file);
		} else {
			uint r = 0;
			do {
				if (strcasecmp(dataRequests[r].nameTag, Token) == 0) {
					switch (dataRequests[r].dataType) {
					case EDT_NONE:
						this->m_moods[moodCount].CLifeMood::LoadMood(moodName);
						this->m_moods[moodCount].m_startTime = moodStart;
						strcpy(this->m_moods[moodCount].name, moodTitles[moodCount]);
						moodCount = moodCount + 1;
						break;
					case EDT_STRING:
						found = true;
						parser->CTextFileParser::ScanString((char *)dataRequests[r].dataAddress, file, 0x80);
						break;
					case EDT_UINT:
						found = true;
						parser->CTextFileParser::ScanUINT((uint *)dataRequests[r].dataAddress, file);
						break;
					case EDT_FLOAT:
						found = true;
						parser->CTextFileParser::ScanFloat((float *)dataRequests[r].dataAddress, file);
						break;
					case EDT_MAV4:
						found = true;
						parser->CTextFileParser::ScanMAv4((MAv4 *)dataRequests[r].dataAddress, file);
					}
				}
				r = r + 1;
			} while ((r < 4) && (!found));
		}
	}
	this->m_numMoods = moodCount;
	this->SetShortestDayRate();
	this->m_fileParser.CTextFileParser::Close();
	return true;
