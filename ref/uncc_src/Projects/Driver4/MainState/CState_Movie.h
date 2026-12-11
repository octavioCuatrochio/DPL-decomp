// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MAINSTATE_CSTATE_MOVIE_H
#define PROJECTS_DRIVER4_MAINSTATE_CSTATE_MOVIE_H

struct IMovieCompletion : IInterface {
	IMovieCompletion& operator=();
	IMovieCompletion();
	IMovieCompletion();
	/* vtable[1] */ virtual IMovieCompletion(IMovieCompletion*, int, void);
	/* vtable[2] */ virtual void MovieCompleted();
};

struct IMoviePlayer : IDrawToViewport {
	IMoviePlayer& operator=();
	IMoviePlayer();
	IMoviePlayer();
	/* vtable[1] */ virtual IMoviePlayer(IMoviePlayer*, int, void);
	/* vtable[3] */ virtual void Initialise();
	/* vtable[4] */ virtual void Step();
	/* vtable[5] */ virtual void SkipMovie();
	/* vtable[6] */ virtual bool AreYouDoneYet();
};

extern __vtbl_ptr_type CState_Movie virtual table[11];
extern CSingleton<CState_Movie,EStateType_Movie,ECageType_End> state_movie;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_Movie::~CState_Movie(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IMoviePlayer>(IMoviePlayer *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CState_Movie, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_MainState_CState_Movie.cppPxaaaa();

#endif // PROJECTS_DRIVER4_MAINSTATE_CSTATE_MOVIE_H
