// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LOADINGSCREEN_CLOADINGSCREEN_H
#define PROJECTS_DRIVER4_LOADINGSCREEN_CLOADINGSCREEN_H

struct Sprite {
	MAv4 colour;
	float positionX;
	float positionY;
	float sizeX;
	float sizeY;
	float topLeftU;
	float topLeftV;
	float bottomRightU;
	float bottomRightV;
};

struct CLoadingScreen : IDrawToViewport, ITask {
private:
	CAutoPtr<IChunkBuffer,int> m_piChunkBuffer;
	CFileChunker m_fileChunker;
	FontSpecs m_fontSpecs;
	Sprite m_bgSprite;
	SSpriteInstance m_bgInstance;
	SSpriteInstance m_ballInstance;
	Sprite m_ballSprites[16];
	float m_fScale;
	int m_iTextID;
	bool m_bLoaded;
	bool m_bActive;
	static short int m_ballPositions[16][2];
	
public:
	CLoadingScreen& operator=();
	CLoadingScreen();
	CLoadingScreen();
	/* vtable[1] */ virtual CLoadingScreen(CLoadingScreen*, int, void);
	void Initialise(char *szFilename);
	void Activate(bool bRelocating);
	void Deactivate();
	bool IsActive();
private:
	/* vtable[2] */ virtual bool AreYouDoneYet();
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
};

extern short int CLoadingScreen::m_ballPositions[16][2];
extern __vtbl_ptr_type CLoadingScreen::ITask virtual table[4];
extern __vtbl_ptr_type CLoadingScreen virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CLoadingScreen,ESingletonType_LoadingScreen,ECageType_End> singleton_LoadingScreen;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLoadingScreen::~CLoadingScreen(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CLoadingScreen, CLoadingScreen>::Create();
void _GLOBAL_$I$z__Projects_Driver4_LoadingScreen_CLoadingScreen.cppMCaaaa();

#endif // PROJECTS_DRIVER4_LOADINGSCREEN_CLOADINGSCREEN_H
