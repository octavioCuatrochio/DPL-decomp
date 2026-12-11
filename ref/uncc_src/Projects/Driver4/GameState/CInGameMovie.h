// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CINGAMEMOVIE_H
#define PROJECTS_DRIVER4_GAMESTATE_CINGAMEMOVIE_H

struct CInGameMovie : IMovieCompletion {
private:
	bool m_bSound;
	bool m_bMusic;
	bool m_bOverlays;
	bool m_bOHMap;
	
public:
	CInGameMovie& operator=();
	CInGameMovie();
	CInGameMovie();
	/* vtable[1] */ virtual CInGameMovie(CInGameMovie*, int, void);
	void PlayMovie(char *szFilename, bool bLoop, bool bPauseAtEnd, int iTimeToSkippable);
	/* vtable[2] */ virtual void MovieCompleted();
};

extern __vtbl_ptr_type CInGameMovie virtual table[4];
extern CSingleton<CInGameMovie,ESingletonType_InGameMovie,ECageType_End> singleton_InGameMovie;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CInGameMovie::~CInGameMovie(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CInGameMovie, CInGameMovie>::Create();
void _GLOBAL_$I$z__Projects_Driver4_GameState_CInGameMovie.cppxOaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CINGAMEMOVIE_H
