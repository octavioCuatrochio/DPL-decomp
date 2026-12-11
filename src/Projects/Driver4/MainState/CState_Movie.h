// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/MainState/CState_Movie.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_Movie.h
#include "dpl.h"

// 0x3aa880 CState_Movie::~CState_Movie
CState_Movie::~CState_Movie() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}

// 0x3aa8b8 CState_Movie::SetMovieCompletionInterface
void CState_Movie::SetMovieCompletionInterface(struct CAutoPtr_IMovieCompletion_int_ piCompletion) {
	m_piCompletion.m_pPointer = piCompletion.m_pPointer;
}
