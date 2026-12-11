// STATUS: PORTED untested: 0x1c0880(PS2 crashed on every random input (strcpy of null GetString result); reviewed against asm twice)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/PlayStreamedAudio/LifeNode_PlayStreamedAudio.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/PlayStreamedAudio/LifeNode_PlayStreamedAudio.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// 0x1c0880 CLifeNode_PlayStreamedAudio::OnInitialise
void CLifeNode_PlayStreamedAudio::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// char *pText;
	// char *szFilename;
	char *pText;
	propertiesStream.m_pPointer->GetString((char *)"Audio", pText);
	if (!propertiesStream.m_pPointer->GetScalar((char *)"Timer", m_secondsToPlayFor)) {
		m_secondsToPlayFor = 60.0f;
	}
	// PS2 builds the entry in a stack temporary (eType 0 + filename) and copies it over m_entry[0]
	SPlayListEntry entry;
	memset(&entry, 0, sizeof(entry));
	entry.eType = (EEntryType)0;
	strcpy(entry.sData.sGameTrack.szFilename, pText);
	m_entry[0] = entry;
	m_playList.pEntries = m_entry;
	m_playList.nCurrent = 0;
	m_playList.nEntries = 1;
	m_playList.GeneratePlayOrder(false);
	m_playList.playOrder[m_playList.nEntries] = 0xff;
	if (!GetSubtitleNameFromString(pText, m_subsFilename, 0x40)) {
		m_pOwner.m_pPointer->m_debug.AddNodeDebugMessage(GetUID(), (char *)"Unable to create subtitle filename from specified audio filename.");
	}
	m_bActivated = false;
}

// 0x1c09c8 CLifeNode_PlayStreamedAudio::OnDisable
void CLifeNode_PlayStreamedAudio::OnDisable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_PlayStreamedAudio *pToCopy;
	// struct CLifeNode_PlayStreamedAudio *from;
	// struct CLifeNode_PlayStreamedAudio *p;
	// struct ILifeEntity *from;
  bool bVar1;
  
  bVar1 = (this)->IsEnabled();
  if (bVar1) {
    if (this->m_bActivated != false) {
      ((CGameMusicManager *)(_7hamster_g_aSingletons[0x68]))->CGameMusicManager::Activate(this->m_oldList, this->m_oldFlags);
      ((CInGameSubtitles *)(_7hamster_g_aSingletons[0x82]))->CInGameSubtitles::Deactivate();
      this->m_bActivated = false;
    }
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::UnregisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)});
  }
  return;
}

// 0x1c0a50 CLifeNode_PlayStreamedAudio::TryAndPlay
void CLifeNode_PlayStreamedAudio::TryAndPlay() {
  EPlayList EVar1;
  CLifeEventData *pCVar2;
  bool bVar3;
  int64 iVar4;
  
  EVar1 = ((CGameMusicManager *)(_7hamster_g_aSingletons[0x68]))->m_ePlayList;
  this->m_oldList = EVar1;
  if (EVar1 == EPlayList_IGCS) {
    this->m_bActivated = false;
  }
  else {
    bVar3 = ((CInGameSubtitles *)(_7hamster_g_aSingletons[0x82]))->CInGameSubtitles::Activate(this->m_subsFilename);
    if (!bVar3) {
      pCVar2 = (this->m_pOwner).m_pPointer;
      iVar4 = (this)->GetUID();
      ((CLifeDebug *)(&pCVar2->m_debug))->CLifeDebug::AddNodeDebugMessage(iVar4, (char *)"Failed to load subtitles.");
    }
    this->m_oldFlags = ((CGameMusicManager *)(_7hamster_g_aSingletons[0x68]))->m_iPlayListFlags;
    ((CGameMusicManager *)(_7hamster_g_aSingletons[0x68]))->CGameMusicManager::SetPlayList(EPlayList_IGCS, &this->m_playList);
    ((CGameMusicManager *)(_7hamster_g_aSingletons[0x68]))->CGameMusicManager::Activate(EPlayList_IGCS, 1);
    this->m_secondsPlayed = 0.0f;
    this->m_bActivated = true;
  }
  return;
}

// 0x1c0b20 CLifeNode_PlayStreamedAudio::Render
void CLifeNode_PlayStreamedAudio::Render(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct FontSpecs fs;
	// uint128_t t2;
	// uint128_t t1;
	if (((CDebugOptions *)_7hamster_g_aSingletons[ESingletonType_DebugOptions])->GetNamedOptionValueI32((char *)"Show Audio Node Info") == 0) return;
	CFontManager *fontManager = (CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	FontSpecs fs;
	memset(&fs, 0, sizeof(fs));
	float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
	memcpy(&fs.colour, white, 16);
	fs.x = 0.1f;
	fs.y = 0.6f;
	fs.w = 0.8f;
	fs.xScale = 1.0f;
	fs.yScale = 1.0f;
	fs.fontType = (RI_HFONT)0;
	fs.textType = (RI_HTEXT)0;
	fs.justify = (EJustify)0;
	fs.flags = 0;
	fs.spacing = 0.0f;
	if (!m_bActivated) {
		float red[4] = {1.0f, 0.0f, 0.0f, 1.0f};
		memcpy(&fs.colour, red, 16);
		fontManager->DebugPrint(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fs, (char *)"Waiting for streamed audio");
	} else {
		float green[4] = {0.0f, 1.0f, 0.0f, 1.0f};
		memcpy(&fs.colour, green, 16);
		fontManager->DebugPrint(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fs, (char *)"Playing streamed audio");
	}
}

// 0x1c0ca0 CLifeNode_PlayStreamedAudio::~CLifeNode_PlayStreamedAudio
CLifeNode_PlayStreamedAudio::~CLifeNode_PlayStreamedAudio() {
                    /* end of inlined section */

  this->OnDisable();

  return;
}

// 0x1c0ce8 CLifeNode_PlayStreamedAudio::OnEnable
void CLifeNode_PlayStreamedAudio::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeNode_PlayStreamedAudio *pToCopy;
	// struct CLifeNode_PlayStreamedAudio *from;
	// struct CLifeNode_PlayStreamedAudio *p;
	// struct ILifeEntity *from;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  bool bVar1;
  
  bVar1 = (this)->IsEnabled();
  if (!bVar1) {
    this->TryAndPlay();
    ((CLifeEntityManager *)(_7hamster_g_aSingletons[0xa6]))->CLifeEntityManager::RegisterRender(CAutoPtr_ILifeEntity_int_{(decltype(CAutoPtr_ILifeEntity_int_::m_pPointer))(this)})
    ;
  }
  return;
}

// 0x1c0d40 CLifeNode_PlayStreamedAudio::OnUpdate
int CLifeNode_PlayStreamedAudio::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  float fVar1;
  
  fVar1 = this->m_secondsPlayed + 0.16666667f;
  this->m_secondsPlayed = fVar1;
  if (fVar1 < this->m_secondsToPlayFor) {
    if (this->m_bActivated == false) {
      this->TryAndPlay();
      return 0x14;
    }
    if ((*(char *)&((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->m_bPlaying) != '\0') {
      return 0x14;
    }
  }
  enabled = false;
  wireToFire = eWire_Success;
  return 0x14;
}

// 0x1c0db8 CLifeNode_PlayStreamedAudio::GetSubtitleNameFromString
bool CLifeNode_PlayStreamedAudio::GetSubtitleNameFromString(char *pInput, char *pOutput, int outLen) {
	// locals in the PS2 build (incl. inlined callees):
	// char *pt;
	strncpy(pOutput, pInput, outLen - 1);
	pOutput[outLen] = '\0';
	for (char *c = pOutput; *c != '\0'; c++) {  // strupr
		if (*c >= 'a' && *c <= 'z') *c = (char)(*c - 'a' + 'A');
	}
	if (strncmp(pOutput, "LANG:", 5) == 0) {
		memmove(pOutput, pOutput + 5, strlen(pOutput + 5) + 1);  // overlapping strcpy (forward copy)
		char *ext = strstr(pOutput, ".XA");
		if (ext != nullptr) {
			*ext = '\0';
		}
		return true;
	}
	*pOutput = '\0';
	return false;
}

