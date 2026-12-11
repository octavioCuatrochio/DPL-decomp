// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_FONT_SOURCE_FONT_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_FONT_SOURCE_FONT_H

struct m_Vector_tag {
	float v[2];
};

struct MAv2 {
private:
	m_Vector_tag m_Vector;
	
public:
	MAv2& operator=();
	MAv2();
	static MAv2 construct(/* parameters unknown */);
	static MAv2 construct(/* parameters unknown */);
	MAv2();
	MAv2();
	void initFromMAv4XZ();
	MAreal& operator[]();
	MAreal operator[]();
	MAv2 operator+();
	MAv2& operator+=();
	MAv2 operator-();
	MAv2& operator-=();
	MAv2 operator+();
	MAv2& operator+=();
	MAv2 operator-();
	MAv2& operator-=();
	MAv2 operator*();
	MAv2& operator*=();
	MAv2 operator/();
	MAv2& operator/=();
	MAreal dot();
	MAreal cross();
	bool approxEqual();
	void getNormal();
	MAreal length();
	void abs();
	void floor();
	void max();
	void min();
};

typedef uint16_t UTF16;

struct CAutoPtr<IViewport,int> {
	CViewport *m_pPointer;
	
	CAutoPtr<IViewport,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IViewport,int>& operator=();
	CViewport* operator->();
	CViewport* operator CPS2Viewport *();
	bool operator<();
};

typedef int32 RI_HTEXT;

struct ITextManager : IInterface {
	ITextManager& operator=();
	ITextManager();
	ITextManager();
	/* vtable[1] */ virtual ITextManager(ITextManager*, int, void);
	/* vtable[2] */ virtual RI_HTEXT LoadText();
	/* vtable[3] */ virtual RI_HTEXT LoadTextFromMemory();
	/* vtable[4] */ virtual void UnloadText(ITextManager*, int, void);
	/* vtable[5] */ virtual UTF16* GetString();
	/* vtable[6] */ virtual uint32 GetStringCount();
};

typedef int32 RI_HFONT;

enum EJustify {
	EJustify_Left = 0,
	EJustify_Right = 1,
	EJustify_Centered = 2,
	EJustify_SizeOf = 2147483647
};

struct FontSpecs {
	MAv4 colour;
	RI_HFONT fontType;
	RI_HTEXT textType;
	float x;
	float y;
	float w;
	float xScale;
	float yScale;
	float spacing;
	EJustify justify;
	uint32 flags;
};

typedef char *__gnuc_va_list;
typedef __gnuc_va_list va_list;
extern __vtbl_ptr_type CTextStrings virtual table[9];
extern __vtbl_ptr_type CTextManager virtual table[8];
extern __vtbl_ptr_type CFontManager::ITask virtual table[4];
extern __vtbl_ptr_type CFontManager virtual table[22];
extern __vtbl_ptr_type CGameFont::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CGameFont virtual table[26];
extern CFactory<CGameFont,EFactoryType_Font,ECageType_End> factory_Font;
extern CSingleton<CFontManager,ESingletonType_FontManager,ECageType_End> singleton_FontManager;
extern CSingleton<CTextManager,ESingletonType_TextManager,ECageType_End> singleton_TextManager;
extern CFactory<CTextStrings,EFactoryType_TextStrings,ECageType_TextStrings> factory_TextStrings;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type IInterface virtual table[3];

void CGameFont::~CGameFont(int __in_chrg);
void void CGameFont::MakeString<unsigned short *>(UTF16 *buffer, UTF16 *szString, va_list marker);
void void CGameFont::MakeString<char *>(UTF16 *buffer, char *szString, va_list marker);
void IDebugGameFont::~IDebugGameFont(int __in_chrg);
void CFontManager::~CFontManager(int __in_chrg);
void CTextManager::~CTextManager(int __in_chrg);
void CTextStrings::~CTextStrings(int __in_chrg);
void void hamster::SHamsterDelete::operator()<ITextStrings>(ITextStrings *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CGameFont, IGameFont>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CFontManager, IFontManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CTextManager, ITextManager>::Create();
creator_function_return_type hamster::CCagedObjectCreator<CTextStrings, ITextStrings, 1>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer);
void void hamster::SHamsterDelete::operator()<IGameFont>(IGameFont *pPointer);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Font_Source_Font.cppBNaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_FONT_SOURCE_FONT_H
