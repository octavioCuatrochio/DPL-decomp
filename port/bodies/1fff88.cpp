	int firstTrack = 0;
	IInitialisationData *initialisationData = (IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData];
	if (initialisationData != nullptr && (int)initialisationData->GetEra() != Then) {
		firstTrack = 0x30;
	}
	for (unsigned int track = 0; track < 0x30; track++) {
		char fileName[16];
		sprintf(fileName, "MUSIC\\%02d.XA", firstTrack + track + 1);
		this->sTracks[track].eType = EEntryType_Game;
		memset(this->sTracks[track].sData.sGameTrack.szFilename, 0, sizeof(this->sTracks[track].sData.sGameTrack.szFilename));
		strcpy(this->sTracks[track].sData.sGameTrack.szFilename, fileName);
		this->uTrackOrder[track] = (unsigned char)track;
	}
	this->nTracks = '0';
	this->bShuffle = true;
	this->iUserSoundTrack = 0xffff;
	this->utfPlayListName[0] = 0;
