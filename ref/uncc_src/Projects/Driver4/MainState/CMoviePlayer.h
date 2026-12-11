// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CMOVIEPLAYER_H
#define PROJECTS_DRIVER4_MAINSTATE_CMOVIEPLAYER_H

struct CAutoPtr<ISubtitles,int> {
	CSubtitles *m_pPointer;
	
	CAutoPtr<ISubtitles,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ISubtitles,int>& operator=();
	CSubtitles* operator->();
	CSubtitles* operator CSubtitles *();
	bool operator<();
};

struct CAutoPtr<IMovie,int> {
	CMovie *m_pPointer;
	
	CAutoPtr<IMovie,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMovie,int>& operator=();
	CMovie* operator->();
	CMovie* operator CMovie *();
	bool operator<();
};

extern __vtbl_ptr_type CMoviePlayer virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CMoviePlayer,EFactoryType_MoviePlayer,ECageType_MoviePlayer> factory_moviePlayer;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMoviePlayer::~CMoviePlayer(int __in_chrg);
void void hamster::SHamsterDelete::operator()<CSubtitles>(CSubtitles *pPointer);
void void hamster::SHamsterDelete::operator()<CMovie>(CMovie *pPointer);
creator_function_return_type hamster::CCagedObjectCreator<CMoviePlayer, IMoviePlayer, 26>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CMoviePlayer.cppjDaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CMOVIEPLAYER_H
