// STATUS: PORTED untested: 0x1f74a0(PS2 crashed/hung every trial; autoport body reviewed against asm twice)
// bucket: auto   PS2 file: Projects/Driver4/Overlays/InGameSubtitles.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/InGameSubtitles.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1f72b8 CInGameSubtitles::CInGameSubtitles
CInGameSubtitles::CInGameSubtitles() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct CInGameSubtitles *pToCopy;
	// struct CInGameSubtitles *from;
	// struct CInGameSubtitles *p;
	// vtable stores have no PC equivalent
	this->m_piSubtitles.m_pPointer = (CSubtitles *)hamster__CreateObject(EFactoryType_Subtitles);
	hamster__GetFactoryName(EFactoryType_Subtitles);
	this->m_bEnabled = true;
	this->m_bDrawSubtitles = false;
	this->m_bActive = false;
	struct CAutoPtr_IDrawToViewport_int_ drawTo;
	drawTo.m_pPointer = static_cast<IDrawToViewport *>(this);
	((IGenericViewport *)_7hamster_g_aSingletons[0x7f])->RegisterViewport(drawTo);
	struct CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(command);
}

// 0x1f7390 CInGameSubtitles::~CInGameSubtitles
CInGameSubtitles::~CInGameSubtitles() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CInGameSubtitles *pToCopy;
	// struct CInGameSubtitles *from;
	// struct CInGameSubtitles *p;
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
	// vtable stores have no PC equivalent; the deleting-destructor "delete this" is C++'s job
	struct CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(command);
	struct CAutoPtr_IDrawToViewport_int_ drawTo;
	drawTo.m_pPointer = static_cast<IDrawToViewport *>(this);
	((IGenericViewport *)_7hamster_g_aSingletons[0x7f])->UnregisterViewport(drawTo);
	void_hamster__SHamsterDelete d;
	d(this->m_piSubtitles.m_pPointer);
}

// 0x1f74a0 CInGameSubtitles::Activate
bool CInGameSubtitles::Activate(char *szFilename) {
	// locals in the PS2 build (incl. inlined callees):
	// char szSBN[64];
	// char szTXT[64];
	// struct CInGameSubtitles *pToCopy;
	// struct CInGameSubtitles *from;
	// struct CInGameSubtitles *p;
	// struct IGetMovieDetails *from;
  bool bVar1;
  char szSBN [64];
  char szTXT [64];
  
                    /* end of inlined section */
  this->Deactivate();
  sprintf(szSBN,(char *)"%s.SBN",szFilename);
  sprintf(szTXT,(char *)"LANG:%s.TXT",szFilename);
  bVar1 = ((CSubtitles *)((this->m_piSubtitles).m_pPointer))->CSubtitles::Initialise(CAutoPtr_IGetMovieDetails_int_{(decltype(CAutoPtr_IGetMovieDetails_int_::m_pPointer))(this)}, szSBN, szTXT);
  if (bVar1) {
    this->m_bActive = true;
  }
  return bVar1;
}

// 0x1f7530 CInGameSubtitles::ActivateFromMemory
bool CInGameSubtitles::ActivateFromMemory(void *pSBN, void *pTXT) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CInGameSubtitles *pToCopy;
	// struct CInGameSubtitles *from;
	// struct CInGameSubtitles *p;
	// struct IGetMovieDetails *from;
  bool bVar1;
  
  this->Deactivate();
  bVar1 = ((CSubtitles *)((this->m_piSubtitles).m_pPointer))->CSubtitles::InitialiseFromMemory(CAutoPtr_IGetMovieDetails_int_{(decltype(CAutoPtr_IGetMovieDetails_int_::m_pPointer))(this)}, pSBN, pTXT);
  if (bVar1) {
    this->m_bActive = true;
  }
  return bVar1;
}

// 0x1f7598 CInGameSubtitles::Deactivate
void CInGameSubtitles::Deactivate() {
  CSubtitles *this_00;
  
  this->m_bDrawSubtitles = false;
  this_00 = (this->m_piSubtitles).m_pPointer;
  this->m_bActive = false;
  this->m_counter = 0;
  this_00->Release();
  return;
}

// 0x1f75c8 CInGameSubtitles::Step
void CInGameSubtitles::Step() {
	if (this->m_bActive != false && this->m_bDrawSubtitles != false && this->m_bEnabled != false) {
		this->m_piSubtitles.m_pPointer->m_bEnabled = (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->m_current.sGameplay.flags >> 6) & 1;
		this->m_piSubtitles.m_pPointer->m_bDrawTextBox = true;
		this->m_counter = this->m_counter + 1;
	}
}

// 0x1f7628 CInGameSubtitles::Draw
void CInGameSubtitles::Draw(struct CAutoPtr_IViewport_int_ piViewport) {
  if (((this->m_bActive != false) && (this->m_bDrawSubtitles != false)) && (this->m_bEnabled != false)) {
    ((CSubtitles *)((this->m_piSubtitles).m_pPointer))->Draw(piViewport);
  }
  return;
}

// 0x1f7668 CInGameSubtitles::GetMovieDetails
bool CInGameSubtitles::GetMovieDetails(struct SMovieDetails *pInfo) {
  if ((this->m_piSubtitles).m_pPointer == nullptr) {
    return false;
  }
  pInfo->currentFrame = (int)((float)this->m_counter * 0.20833334f);
  return true;
}

// 0x1f76a8 CInGameSubtitles::ProcessCommand
void CInGameSubtitles::ProcessCommand(char *unused0, char *szCommand) {
	if ((this->m_bActive != false && strcasecmp(unused0, "music_started") == 0) || strcasecmp(unused0, "start_subs") == 0) {
		this->m_bDrawSubtitles = true;
	}
}

// 0x1f7718 CInGameSubtitles::Pause
void CInGameSubtitles::Pause() {
  if (((this->m_bActive != false) && (this->m_bDrawSubtitles != false)) && (this->m_bEnabled != false)) {
    this->m_bDrawSubtitles = false;
  }
  return;
}

// 0x1f7748 CInGameSubtitles::UnPause
void CInGameSubtitles::UnPause() {
  if (((this->m_bActive != false) && (this->m_bDrawSubtitles == false)) && (this->m_bEnabled != false)) {
    this->m_bDrawSubtitles = true;
  }
  return;
}

