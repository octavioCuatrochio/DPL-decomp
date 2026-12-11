// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_INGAMESUBTITLES_H
#define PROJECTS_DRIVER4_OVERLAYS_INGAMESUBTITLES_H

struct CInGameSubtitles : IGetMovieDetails, IDrawToViewport, IUserCommand {
private:
	CAutoPtr<ISubtitles,int> m_piSubtitles;
	int m_counter;
	bool m_bDrawSubtitles;
	bool m_bActive;
	bool m_bEnabled;
	
public:
	CInGameSubtitles& operator=();
	CInGameSubtitles();
	CInGameSubtitles();
	/* vtable[1] */ virtual CInGameSubtitles(CInGameSubtitles*, int, void);
	bool Activate(char *szFilename);
	bool ActivateFromMemory(void *pSBN, void *pTXT);
	void Deactivate();
	void Step();
	void Enable(bool bOn);
	void Pause();
	void UnPause();
private:
	/* vtable[2] */ virtual bool GetMovieDetails(SMovieDetails *pInfo);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
};

extern __vtbl_ptr_type CInGameSubtitles::IUserCommand virtual table[4];
extern __vtbl_ptr_type CInGameSubtitles::IDrawToViewport virtual table[4];
extern __vtbl_ptr_type CInGameSubtitles virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CInGameSubtitles,ESingletonType_InGameSubtitles,ECageType_End> singleton_InGameSubtitles;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CInGameSubtitles::~CInGameSubtitles(int __in_chrg);
void void hamster::SHamsterDelete::operator()<CSubtitles>(CSubtitles *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CInGameSubtitles, CInGameSubtitles>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Overlays_InGameSubtitles.cppyGaaaa();

#endif // PROJECTS_DRIVER4_OVERLAYS_INGAMESUBTITLES_H
