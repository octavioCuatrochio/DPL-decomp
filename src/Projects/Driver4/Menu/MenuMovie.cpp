// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Menu/MenuMovie.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/MenuMovie.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1e59f8 CMenuMovie::Step
void CMenuMovie::Step() {
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	switch ((int)m_state) {
	case 0:  // eState_Idle
		if (m_bWantNewMovie) {
			m_bWantNewMovie = false;
			m_state = eState_StartMovie;
		}
		break;
	case 1:  // eState_StartMovie
		m_state = EState__423_10190__eState_Idle;
		if (m_szFilename[0] != '\0') {
			m_piMovie.m_pPointer->Initialise();
			CAutoPtr_INextMovieFrame_int_ nextFrame;
			nextFrame.m_pPointer = static_cast<INextMovieFrame *>(m_piMovie.m_pPointer);
			m_piDecoder = renderer->CreateMovieDecoder(nextFrame);
			if (m_piDecoder.m_pPointer == nullptr) {
				m_piMovie.m_pPointer->Release();
			} else {
				m_state = eState_ToMovieMode;
			}
		}
		break;
	case 2:  // eState_ToMovieMode
		if (renderer->SetRendererMode(RM_MOVIE)) {
			if (m_piMovie.m_pPointer->Open(m_szFilename)) {
				m_piMovie.m_pPointer->Play(true, false);
				m_state = eState_Playing;
			} else {
				m_szFilename[0] = '\0';
				m_state = eState_MovieEnd;
			}
		}
		break;
	case 3:  // eState_Playing
		if (!m_bWantNewMovie) {
			if (!m_piMovie.m_pPointer->Step()) {
				m_state = eState_MovieEnd;
				m_bWantNewMovie = true;
			}
		} else {
			m_state = eState_MovieEnd;
		}
		break;
	case 4:  // eState_MovieEnd
		m_piDecoder.m_pPointer->SetNextMovieFrameInterface(CAutoPtr_INextMovieFrame_int_{nullptr});
		m_piMovie.m_pPointer->Close();
		m_piMovie.m_pPointer->Release();
		m_state = eState_MovieEnding;
		break;
	case 5:  // eState_MovieEnding
		if (renderer->SetRendererMode(RM_NORMAL)) {
			renderer->DeleteMovieDecoder(m_piDecoder);
			m_state = EState__423_10190__eState_Idle;
			m_piDecoder.m_pPointer = nullptr;
		}
		break;
	default:
		break;
	}
}

// 0x1e5c18 CMenuMovie::Initialise
void CMenuMovie::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  CMovie *pCVar1;
  
  pCVar1 = (CMovie *)(hamster__CreateObject(EFactoryType_Movie));
  hamster__GetFactoryName(EFactoryType_Movie);
  (this->m_piMovie).m_pPointer = pCVar1;
  this->m_szFilename[0] = '\0';
  this->m_state = (EState__423_10190)(eState_Idle);
  this->m_bWantNewMovie = false;
  return;
}

// 0x1e5c68 CMenuMovie::Release
bool CMenuMovie::Release() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
  bool bVar1;
  void_hamster__SHamsterDelete d;
  
  if (this->m_state == eState_Idle) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()((this->m_piMovie).m_pPointer);
    (this->m_piMovie).m_pPointer = nullptr;
    bVar1 = true;
  }
  else {
    if (this->m_state == eState_Playing) {
      this->m_state = eState_MovieEnd;
    }
    else {
    }
    (this)->Step();
    bVar1 = false;
  }
  return bVar1;
}

// 0x1e5cd8 CMenuMovie::SetActiveMovie
void CMenuMovie::SetActiveMovie(char *szFilename) {
	if (strcasecmp(m_szFilename, szFilename) != 0) {
		strcpy(m_szFilename, szFilename);
		m_bWantNewMovie = true;
	}
}

// 0x1e5d30 CMenuMovie::GetMovieDetails
bool CMenuMovie::GetMovieDetails(struct SMovieDetails &details) {
  CMovie *pCVar1;
  bool bVar3;
  
  bVar3 = false;
  if (this->m_state == eState_Playing) {
    pCVar1 = (this->m_piMovie).m_pPointer;
    bVar3 = (pCVar1)->GetMovieDetails((&details));
  }
  return bVar3;
}

// 0x3ac438 CMenuMovie::~CMenuMovie
CMenuMovie::~CMenuMovie() {

  return;
}

// 0x3ac4c8 CMenuMovieReleaser::~CMenuMovieReleaser
CMenuMovieReleaser::~CMenuMovieReleaser() {

  return;
}

// 0x3ac4f8 CMenuMovieReleaser::AreYouDoneYet
bool CMenuMovieReleaser::AreYouDoneYet() {
  long release;
  
  release = ((CMenuMovie *)(_7hamster_g_aSingletons[ESingletonType_MenuMovie]))->Release();
  if (release != 0) {
    void_hamster__DeleteSingletonObjectVar_IMenuMovie_(ESingletonType_MenuMovie);
  }
  return release != 0;
}

