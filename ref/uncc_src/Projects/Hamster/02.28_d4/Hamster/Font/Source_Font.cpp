// STATUS: NOT STARTED

#include "Source_Font.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9632;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct IGameFont : IChunkDataReceiverTemplate<IChunkDataModule> {
	IGameFont& operator=();
	IGameFont();
	IGameFont();
	/* vtable[1] */ virtual IGameFont(IGameFont*, int, void);
	/* vtable[6] */ virtual void Release();
	/* vtable[7] */ virtual void SetColour();
	/* vtable[8] */ virtual void SetJustify();
	/* vtable[9] */ virtual void SetPosition();
	/* vtable[10] */ virtual void SetScale();
	/* vtable[11] */ virtual void SetScaleXY();
	/* vtable[12] */ virtual void SetTextType(IGameFont*, int, void);
	/* vtable[13] */ virtual void SetSpacing();
	/* vtable[14] */ virtual void SetFlags();
	/* vtable[15] */ virtual int32 GetFontWidth();
	/* vtable[16] */ virtual int32 GetFontHeight();
	/* vtable[17] */ virtual MAv2 Print();
	/* vtable[18] */ virtual MAv2 Print();
	/* vtable[19] */ virtual MAv2 Print();
	/* vtable[20] */ virtual MAv2 GetDimensions();
	/* vtable[21] */ virtual MAv2 GetDimensions();
	/* vtable[22] */ virtual MAv2 GetDimensions();
};

struct IDebugGameFont : IGameFont {
	IDebugGameFont& operator=();
	IDebugGameFont();
	IDebugGameFont();
	/* vtable[1] */ virtual IDebugGameFont(IDebugGameFont*, int, void);
	/* vtable[23] */ virtual MAv2 DebugPrint();
	/* vtable[24] */ virtual MAv2 DebugPrint();
};

struct alignment_of_hack<CGameFont::LINEINFO> {
	char c;
	LINEINFO t;
};

struct fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> {
private:
	a4 m_array[80];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	LINEINFO& at();
	LINEINFO& at();
	LINEINFO& operator[]();
	LINEINFO& operator[]();
	LINEINFO* begin();
	LINEINFO* begin();
	LINEINFO* end();
	LINEINFO* end();
	reverse_iterator<CGameFont::LINEINFO *> rbegin();
	reverse_iterator<const CGameFont::LINEINFO *> rbegin();
	reverse_iterator<CGameFont::LINEINFO *> rend();
	reverse_iterator<const CGameFont::LINEINFO *> rend();
	LINEINFO& front();
	LINEINFO& front();
	LINEINFO& back();
	LINEINFO& back();
	void push_back();
	void pop_back();
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy>& operator=();
	void assign();
	LINEINFO* erase();
	LINEINFO* erase();
	void clear();
	LINEINFO* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	LINEINFO* typed_array();
	LINEINFO* typed_array();
	LINEINFO* indexed_pointer();
	LINEINFO* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct alignment_of_hack<CGameFont::FONTCHAR> {
	char c;
	FONTCHAR t;
};

struct fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> {
private:
	a4 m_array[768];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	FONTCHAR& at();
	FONTCHAR& at();
	FONTCHAR& operator[]();
	FONTCHAR& operator[]();
	FONTCHAR* begin();
	FONTCHAR* begin();
	FONTCHAR* end();
	FONTCHAR* end();
	reverse_iterator<CGameFont::FONTCHAR *> rbegin();
	reverse_iterator<const CGameFont::FONTCHAR *> rbegin();
	reverse_iterator<CGameFont::FONTCHAR *> rend();
	reverse_iterator<const CGameFont::FONTCHAR *> rend();
	FONTCHAR& front();
	FONTCHAR& front();
	FONTCHAR& back();
	FONTCHAR& back();
	void push_back();
	void pop_back();
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy>& operator=();
	void assign();
	FONTCHAR* erase();
	FONTCHAR* erase();
	void clear();
	FONTCHAR* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	FONTCHAR* typed_array();
	FONTCHAR* typed_array();
	FONTCHAR* indexed_pointer();
	FONTCHAR* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CGameFont : IDebugGameFont {
private:
	bool bFontLoaded;
	RI_HTEXT hText;
	uint8 *pFontBuffer;
	CHARDATA *pFontData;
	uint8 *pKerningData;
	int32 nUnicodeChars;
	int32 iFontHeight;
	int32 iSpaceWidth;
	int32 iTabWidth;
	int32 iFixedWidth;
	int32 iNumberWidth;
	uint32 uMaxTPages;
	uint32 uMaxSubstances;
	uint32 uContainerID;
	uint32 fontFlags;
	MAv4 fontColour;
	FONTWINDOW window;
	EJustify justifyMode;
	float fSpacing;
	float fXPos;
	float fYPos;
	float fXScaleFactor;
	float fYScaleFactor;
	float maxWidth;
	float maxHeight;
	CFileChunker mainChunk;
	CAutoPtr<IChunkBuffer,int> piChunkBuffer;
	SSpriteInstance spriteInstance;
	Sprite sprites[128];
	short unsigned int stringBuf[384];
	float masterScaleFactor;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> processedLines;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> processedChars;
	
public:
	CGameFont& operator=();
	CGameFont(int __in_chrg);
private:
	void ProcessString(UTF16 *pString, bool bLineLooping);
	void DrawString(CViewport *piView, UTF16 *pString);
	void DrawLines(CViewport *piView);
	void DrawProcessedCharacters(CViewport *piView, uint32 offset, uint32 count, float xPos, float yPos);
	void DrawSprites(CViewport *piView);
	int32 UnicodeCharLookup(UTF16 c);
	float CheckKerning(UTF16 uni, UTF16 lastuni);
	void TranslateSpecial(UTF16 &uni);
	void StoreChar(UTF16 *start, UTF16 *&current, UTF16 character);
	UTF16* GetString(uint32 textID);
	/* vtable[6] */ virtual void Release();
	/* vtable[7] */ virtual void SetColour(MAv4 colour);
	/* vtable[8] */ virtual void SetJustify(EJustify justify);
	/* vtable[10] */ virtual void SetScale(float scale);
	/* vtable[11] */ virtual void SetScaleXY(float xScale, float yScale);
	/* vtable[14] */ virtual void SetFlags(uint32 flags);
	/* vtable[12] */ virtual void SetTextType(RI_HTEXT handle);
	/* vtable[13] */ virtual void SetSpacing(float spacing);
	/* vtable[9] */ virtual void SetPosition(float x, float y, float w);
	/* vtable[17] */ virtual MAv2 Print(CAutoPtr<IViewport,int> piView, UTF16 *szString, va_list marker);
	/* vtable[18] */ virtual MAv2 Print();
	/* vtable[19] */ virtual MAv2 Print();
	/* vtable[20] */ virtual MAv2 GetDimensions(bool bLineLooping, UTF16 *szString, va_list marker);
	/* vtable[21] */ virtual MAv2 GetDimensions();
	/* vtable[22] */ virtual MAv2 GetDimensions();
	/* vtable[15] */ virtual int32 GetFontWidth();
	/* vtable[16] */ virtual int32 GetFontHeight();
	/* vtable[23] */ virtual MAv2 DebugPrint(CAutoPtr<IViewport,int> piView, UTF16 *szString, va_list marker);
	/* vtable[24] */ virtual MAv2 DebugPrint();
public:
	/* vtable[1] */ virtual void RegisterData();
	/* vtable[2] */ virtual void RegisterData();
	/* vtable[3] */ virtual void UnRegisterData();
	CGameFont();
	/* vtable[1] */ virtual CGameFont();
};

struct ITextStrings : ITask {
	ITextStrings& operator=();
	ITextStrings();
	ITextStrings();
	/* vtable[1] */ virtual ITextStrings(ITextStrings*, int, void);
	/* vtable[3] */ virtual bool LoadTextFile();
	/* vtable[4] */ virtual bool LoadTextFromMemory();
	/* vtable[5] */ virtual void Release();
	/* vtable[6] */ virtual UTF16* GetString();
	/* vtable[7] */ virtual uint32 GetStringCount();
};

struct SHamsterObject_OnHeap<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont> {
	SHamsterObject_OnHeap<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont>,hamster::SHamsterObject_InCage<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont,ECageType_End> > : SHamsterObject_OnHeap<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont> {
};

struct CHamsterObject<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont>,hamster::SHamsterObject_InCage<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont,ECageType_End> > {
};

struct CFactory<CGameFont,EFactoryType_Font,ECageType_End> : CHamsterObject<CGameFont,hamster::EFactoryType,EFactoryType_Font,IGameFont,ECageType_End> {
};

struct SReferenceCountedFontInnards {
	IGameFont *piGameFont;
	CFileChunker fileChunker;
	IChunkBuffer *piChunkBuffer;
	char szFilename[256];
	int nReferenceCount;
};

struct CFontManager : IDebugFontManager, ITask {
private:
	bool m_bInitialised;
	SReferenceCountedFontInnards m_fontList[4];
	RI_HFONT m_busyFont;
	RI_HFONT m_hDefaultFont;
	enum { // 0x4
		Idle = 0,
		Loading = 1,
		Unloading = 2
	} m_eState;
	
public:
	CFontManager& operator=();
	CFontManager();
private:
	/* vtable[2] */ virtual bool Initialise(char *szFilename);
	/* vtable[3] */ virtual bool Release();
	/* vtable[5] */ virtual RI_HFONT LoadFont(char *szFilename);
	/* vtable[6] */ virtual void UnloadFont(RI_HFONT hFont);
	/* vtable[8] */ virtual char* GetFontFileName(RI_HFONT hFont);
	/* vtable[4] */ virtual void ChangeLanguage();
	/* vtable[9] */ virtual MAv2 Print(CAutoPtr<IViewport,int> piView, FontSpecs &spec, UTF16 *szFormat);
	/* vtable[10] */ virtual MAv2 Print();
	/* vtable[11] */ virtual MAv2 Print();
	/* vtable[12] */ virtual MAv2 GetDimensions(bool bLineLooping, FontSpecs &spec, UTF16 *szFormat);
	/* vtable[13] */ virtual MAv2 GetDimensions();
	/* vtable[14] */ virtual MAv2 GetDimensions();
	/* vtable[15] */ virtual uint32 GetFontWidth(RI_HFONT hFont);
	/* vtable[16] */ virtual uint32 GetFontHeight(RI_HFONT hFont);
	/* vtable[17] */ virtual MAv2 DebugPrint(CAutoPtr<IViewport,int> piView, FontSpecs &spec, UTF16 *szString);
	/* vtable[18] */ virtual MAv2 DebugPrint();
	void Transform3DSpecTo2D(CAutoPtr<IViewport,int> piView, FontSpecs &spec);
	/* vtable[19] */ virtual void DebugPrint3D(CAutoPtr<IViewport,int> piView, FontSpecs &spec, UTF16 *szString);
	/* vtable[20] */ virtual void DebugPrint3D();
	/* vtable[7] */ virtual bool AreYouDoneYet();
	IGameFont* GetFontReady(FontSpecs &spec);
	bool Load(uint font, char *szFilename);
	bool Unload(uint font);
public:
	CFontManager();
	/* vtable[1] */ virtual CFontManager();
};

struct SHamsterObject_OnHeap<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager> {
	SHamsterObject_OnHeap<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager>,hamster::SHamsterObject_InCage<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager,ECageType_End> > : SHamsterObject_OnHeap<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager> {
};

struct CHamsterObject<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager>,hamster::SHamsterObject_InCage<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager,ECageType_End> > {
};

struct CSingleton<CFontManager,ESingletonType_FontManager,ECageType_End> : CHamsterObject<CFontManager,hamster::ESingletonType,ESingletonType_FontManager,IFontManager,ECageType_End> {
};

struct CAutoPtr<ITextStrings,int> {
	ITextStrings *m_pPointer;
	
	CAutoPtr<ITextStrings,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ITextStrings,int>& operator=();
	ITextStrings* operator->();
	ITextStrings* operator ITextStrings *();
	bool operator<();
};

struct CTextManager : ITextManager {
private:
	CAutoPtr<ITextStrings,int> m_piTextArray[10];
	
public:
	CTextManager& operator=();
	CTextManager();
private:
	/* vtable[2] */ virtual RI_HTEXT LoadText(char *szFilename);
	/* vtable[3] */ virtual RI_HTEXT LoadTextFromMemory(UTF16 *pData);
	/* vtable[4] */ virtual void UnloadText(RI_HTEXT hText);
	/* vtable[5] */ virtual UTF16* GetString(RI_HTEXT hText, uint32 textID);
	/* vtable[6] */ virtual uint32 GetStringCount(RI_HTEXT hText);
public:
	CTextManager();
	/* vtable[1] */ virtual CTextManager();
};

struct SHamsterObject_OnHeap<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager> {
	SHamsterObject_OnHeap<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager>,hamster::SHamsterObject_InCage<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager,ECageType_End> > : SHamsterObject_OnHeap<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager> {
};

struct CHamsterObject<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager>,hamster::SHamsterObject_InCage<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager,ECageType_End> > {
};

struct CSingleton<CTextManager,ESingletonType_TextManager,ECageType_End> : CHamsterObject<CTextManager,hamster::ESingletonType,ESingletonType_TextManager,ITextManager,ECageType_End> {
};

struct CTextStrings : ITextStrings {
private:
	RI_HFILE m_handle;
	UTF16 *m_pLangBuf;
	bool m_bAllocated;
	UTF16 **m_pStrings;
	uint32 m_uStringCount;
	
public:
	CTextStrings& operator=();
	CTextStrings();
private:
	uint32 Scan(UTF16 *pt, UTF16 **pStrings);
	void TranslateSpecialCodes(UTF16 *pString);
	UTF16* ustrstr(UTF16 *string, char *text);
	int ustrcmp(UTF16 *string, char *text);
	int ustrncmp(UTF16 *string, char *text, int count);
	void utfcpy(UTF16 *dest, UTF16 *src);
public:
	CTextStrings();
	/* vtable[1] */ virtual CTextStrings(CTextStrings*, int, void);
	/* vtable[3] */ virtual bool LoadTextFile(char *szFilename);
	/* vtable[4] */ virtual bool LoadTextFromMemory(UTF16 *pData);
	/* vtable[5] */ virtual void Release();
	/* vtable[6] */ virtual UTF16* GetString(uint32 textID);
	/* vtable[7] */ virtual uint32 GetStringCount();
	/* vtable[2] */ virtual bool AreYouDoneYet();
};

struct SHamsterObject_InCage<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings,ECageType_TextStrings> {
	SHamsterObject_InCage<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings,ECageType_TextStrings>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings>,hamster::SHamsterObject_InCage<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings,ECageType_TextStrings> > : SHamsterObject_InCage<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings,ECageType_TextStrings> {
};

struct CHamsterObject<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings,ECageType_TextStrings> : iif_c<false,hamster::SHamsterObject_OnHeap<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings>,hamster::SHamsterObject_InCage<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings,ECageType_TextStrings> > {
};

struct CFactory<CTextStrings,EFactoryType_TextStrings,ECageType_TextStrings> : CHamsterObject<CTextStrings,hamster::EFactoryType,EFactoryType_TextStrings,ITextStrings,ECageType_TextStrings> {
};

__vtbl_ptr_type CTextStrings virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextStrings::~CTextStrings,
		/* .__delta2 = */ -17584
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextStrings::AreYouDoneYet,
		/* .__delta2 = */ -21648
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextStrings::LoadTextFile,
		/* .__delta2 = */ -21896
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextStrings::LoadTextFromMemory,
		/* .__delta2 = */ -17496
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextStrings::Release,
		/* .__delta2 = */ -22224
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextStrings::GetString,
		/* .__delta2 = */ -17312
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextStrings::GetStringCount,
		/* .__delta2 = */ -17248
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CTextManager virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextManager::~CTextManager,
		/* .__delta2 = */ -17936
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextManager::LoadText,
		/* .__delta2 = */ -22608
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextManager::LoadTextFromMemory,
		/* .__delta2 = */ -22416
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextManager::UnloadText,
		/* .__delta2 = */ -17776
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextManager::GetString,
		/* .__delta2 = */ -17704
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextManager::GetStringCount,
		/* .__delta2 = */ -17648
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CFontManager::ITask virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::~CFontManager,
		/* .__delta2 = */ -19000
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::AreYouDoneYet,
		/* .__delta2 = */ -18264
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CFontManager virtual table[22] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::~CFontManager,
		/* .__delta2 = */ -19000
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::Initialise,
		/* .__delta2 = */ -18752
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::Release,
		/* .__delta2 = */ -26104
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::ChangeLanguage,
		/* .__delta2 = */ -25856
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::LoadFont,
		/* .__delta2 = */ -18616
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::UnloadFont,
		/* .__delta2 = */ -18376
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::AreYouDoneYet,
		/* .__delta2 = */ -18264
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::GetFontFileName,
		/* .__delta2 = */ -18312
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::Print,
		/* .__delta2 = */ -25360
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::Print,
		/* .__delta2 = */ -25200
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::Print,
		/* .__delta2 = */ -25040
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::GetDimensions,
		/* .__delta2 = */ -24880
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::GetDimensions,
		/* .__delta2 = */ -24696
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::GetDimensions,
		/* .__delta2 = */ -24512
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::GetFontWidth,
		/* .__delta2 = */ -18056
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::GetFontHeight,
		/* .__delta2 = */ -18000
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::DebugPrint,
		/* .__delta2 = */ -24080
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::DebugPrint,
		/* .__delta2 = */ -23920
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::DebugPrint3D,
		/* .__delta2 = */ -23544
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CFontManager::DebugPrint3D,
		/* .__delta2 = */ -23344
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CGameFont::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::RegisterData,
		/* .__delta2 = */ -31552
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::RegisterData,
		/* .__delta2 = */ -26608
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::UnRegisterData,
		/* .__delta2 = */ -19016
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet,
		/* .__delta2 = */ -72
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID,
		/* .__delta2 = */ -17408
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::~CGameFont,
		/* .__delta2 = */ -31752
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CGameFont virtual table[26] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::~CGameFont,
		/* .__delta2 = */ -31752
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule,
		/* .__delta2 = */ -17392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule,
		/* .__delta2 = */ -17376
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleActive,
		/* .__delta2 = */ -31024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataManager::ModuleInactive,
		/* .__delta2 = */ -31016
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::Release,
		/* .__delta2 = */ -31648
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetColour,
		/* .__delta2 = */ -31640
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetJustify,
		/* .__delta2 = */ -31632
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetPosition,
		/* .__delta2 = */ -20704
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetScale,
		/* .__delta2 = */ -31624
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetScaleXY,
		/* .__delta2 = */ -31608
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetTextType,
		/* .__delta2 = */ -31584
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetSpacing,
		/* .__delta2 = */ -31576
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::SetFlags,
		/* .__delta2 = */ -31592
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::GetFontWidth,
		/* .__delta2 = */ -31568
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::GetFontHeight,
		/* .__delta2 = */ -31560
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::Print,
		/* .__delta2 = */ -20568
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::Print,
		/* .__delta2 = */ -20400
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::Print,
		/* .__delta2 = */ -20256
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::GetDimensions,
		/* .__delta2 = */ -27536
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::GetDimensions,
		/* .__delta2 = */ -19576
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::GetDimensions,
		/* .__delta2 = */ -19296
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::DebugPrint,
		/* .__delta2 = */ -27200
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGameFont::DebugPrint,
		/* .__delta2 = */ -26904
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CGameFont,EFactoryType_Font,ECageType_End> factory_Font;
CSingleton<CFontManager,ESingletonType_FontManager,ECageType_End> singleton_FontManager;
CSingleton<CTextManager,ESingletonType_TextManager,ECageType_End> singleton_TextManager;
CFactory<CTextStrings,EFactoryType_TextStrings,ECageType_TextStrings> factory_TextStrings;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::~IChunkDataModule,
		/* .__delta2 = */ -28008
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CGameFont* CGameFont::CGameFont(int __in_chrg) {
	IDebugGameFont *this;
	IGameFont *this;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
	CGameFont *this;
	uint128_t t1;
	uint128_t t2;
	CGameFont *this;
	CGameFont *this;
	CGameFont *this;
}

void CGameFont::~CGameFont(int __in_chrg) {
	CGameFont *this;
	size_t size;
	size_t size;
}

void CGameFont::ProcessString(UTF16 *pString, bool bLineLooping) {
	UTF16 uni;
	UTF16 lastuni;
	LINEINFO li;
	FONTCHAR pc;
	float relativeX;
	float relativeY;
	float wordWidth;
	float charW;
	float kernX;
	int c;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t index;
	float offset;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	int c;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CGameFont::DrawLines(CViewport *piView) {
	uint32 line;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
}

void CGameFont::DrawProcessedCharacters(CViewport *piView, uint32 offset, uint32 count, float xPos, float yPos) {
	Sprite *spr;
	float x;
	float y;
	float xo;
	float yo;
	float w;
	float h;
	int u;
	int v;
	int uw;
	int vh;
	uint32 page;
	unsigned int containerId;
	unsigned int id;
	uint32 sub;
	uint32 i;
	size_t index;
	size_t index;
	size_t index;
	size_t index;
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
}

int32 CGameFont::UnicodeCharLookup(UTF16 c) {
	int i;
	int v;
}

void CGameFont::TranslateSpecial(UTF16 &uni) {}

MAv2 CGameFont::GetDimensions(bool bLineLooping, uint32 textID, va_list marker) {
	CGameFont *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

MAv2 CGameFont::DebugPrint(CAutoPtr<IViewport,int> piView, char *szString, va_list marker) {
	CGameFont *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

MAv2 CGameFont::DebugPrint(CAutoPtr<IViewport,int> piView, UTF16 *szString, va_list marker) {
	CGameFont *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

void CGameFont::RegisterData(uint32 containerID, CFileChunker *pFileChunker, uint32 nChunk) {
	FONTHEADER *header;
	unsigned int containerId;
}

CFontManager* CFontManager::CFontManager() {
	IDebugFontManager *this;
	IFontManager *this;
	IInterface *this;
	CAutoPtr<IChunkDataManager,int> aManagers[2];
	creator_function_return_type p;
	creator_function_return_type p;
}

bool CFontManager::Release() {}

void CFontManager::ChangeLanguage() {
	uint i;
	uint i;
}

MAv2 CFontManager::Print(CAutoPtr<IViewport,int> piView, FontSpecs &spec, uint32 textID) {
	MAv2 dim;
}

MAv2 CFontManager::Print(CAutoPtr<IViewport,int> piView, FontSpecs &spec, char *szFormat) {
	MAv2 dim;
}

MAv2 CFontManager::Print(CAutoPtr<IViewport,int> piView, FontSpecs &spec, UTF16 *szFormat) {
	MAv2 dim;
}

MAv2 CFontManager::GetDimensions(bool bLineLooping, FontSpecs &spec, uint32 textID) {
	MAv2 dim;
}

MAv2 CFontManager::GetDimensions(bool bLineLooping, FontSpecs &spec, char *szFormat) {
	MAv2 dim;
}

MAv2 CFontManager::GetDimensions(bool bLineLooping, FontSpecs &spec, UTF16 *szFormat) {
	MAv2 dim;
}

IGameFont* CFontManager::GetFontReady(FontSpecs &spec) {
	IGameFont *pFont;
}

MAv2 CFontManager::DebugPrint(CAutoPtr<IViewport,int> piView, FontSpecs &spec, char *szString) {
	MAv2 dim;
}

MAv2 CFontManager::DebugPrint(CAutoPtr<IViewport,int> piView, FontSpecs &spec, UTF16 *szString) {
	MAv2 dim;
}

void CFontManager::Transform3DSpecTo2D(CAutoPtr<IViewport,int> piView, FontSpecs &spec) {
	MAv4 outPosition;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void CFontManager::DebugPrint3D(CAutoPtr<IViewport,int> piView, FontSpecs &spec, char *szString) {
	FontSpecs threeDeeSpec;
}

void CFontManager::DebugPrint3D(CAutoPtr<IViewport,int> piView, FontSpecs &spec, UTF16 *szString) {
	FontSpecs threeDeeSpec;
}

bool CFontManager::Load(uint font, char *szFilename) {
	SReferenceCountedFontInnards &riGameFont;
	CAutoPtr<IChunkDataManager,int> aManagers[2];
	creator_function_return_type p;
	creator_function_return_type p;
	CFontManager *pToCopy;
	CFontManager *from;
	CFontManager *p;
}

bool CFontManager::Unload(uint font) {
	CFontManager *pToCopy;
	CFontManager *from;
	CFontManager *p;
}

RI_HTEXT CTextManager::LoadText(char *szFilename) {
	uint32 i;
	creator_function_return_type p;
	SHamsterDelete d;
}

RI_HTEXT CTextManager::LoadTextFromMemory(UTF16 *pData) {
	uint32 i;
	creator_function_return_type p;
	SHamsterDelete d;
}

void CTextStrings::Release() {
	uint i;
	UTF16 *pt;
	UTF16 *string;
	unsigned int len;
}

bool CTextStrings::LoadTextFile(char *szFilename) {
	uint32 fLen;
	CTextStrings *pToCopy;
	CTextStrings *from;
	CTextStrings *p;
	ITask *from;
}

bool CTextStrings::AreYouDoneYet() {}

uint32 CTextStrings::Scan(UTF16 *pt, UTF16 **pStrings) {
	uint32 count;
	UTF16 *pLine;
	char num[6];
	uint32 id;
}

void void CGameFont::MakeString<unsigned short *>(UTF16 *buffer, UTF16 *szString, va_list marker) {
	UTF16 c;
	UTF16 *pStr;
	char tmp[40];
	char numBuf[16];
	char n;
	bool bHaveNumbers;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	char *pS;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	UTF16 character;
}

void void CGameFont::MakeString<char *>(UTF16 *buffer, char *szString, va_list marker) {
	UTF16 c;
	UTF16 *pStr;
	char tmp[40];
	char numBuf[16];
	char n;
	bool bHaveNumbers;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	char *pS;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	CGameFont *this;
	UTF16 *start;
	UTF16 character;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IDebugGameFont::~IDebugGameFont(int __in_chrg) {
	IGameFont *this;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CGameFont::Release() {}

void CGameFont::SetColour(MAv4 colour) {}

void CGameFont::SetJustify(EJustify justify) {}

void CGameFont::SetScale(float scale) {}

void CGameFont::SetScaleXY(float xScale, float yScale) {}

void CGameFont::SetFlags(uint32 flags) {}

void CGameFont::SetTextType(RI_HTEXT handle) {}

void CGameFont::SetSpacing(float spacing) {}

int32 CGameFont::GetFontWidth() {}

int32 CGameFont::GetFontHeight() {}

void CGameFont::RegisterData() {}

void CGameFont::SetPosition(float x, float y, float w) {}

MAv2 CGameFont::Print(CAutoPtr<IViewport,int> piView, uint32 textID, va_list marker) {
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

MAv2 CGameFont::Print(CAutoPtr<IViewport,int> piView, char *szString, va_list marker) {
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

MAv2 CGameFont::Print(CAutoPtr<IViewport,int> piView, UTF16 *szString, va_list marker) {
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

void CGameFont::StoreChar(UTF16 *start, UTF16 *&current, UTF16 character) {}

void CGameFont::DrawString(CViewport *piView, UTF16 *pString) {
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
}

void CGameFont::DrawSprites(CViewport *piView) {}

float CGameFont::CheckKerning(UTF16 uni, UTF16 lastuni) {
	int x;
	int y;
}

UTF16* CGameFont::GetString(uint32 textID) {}

MAv2 CGameFont::GetDimensions(bool bLineLooping, char *szString, va_list marker) {
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

MAv2 CGameFont::GetDimensions(bool bLineLooping, UTF16 *szString, va_list marker) {
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::FONTCHAR,384,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	fixed_vector<CGameFont::LINEINFO,20,ri::fuz_container_failure_policy> *this;
	size_t size;
	MAv2 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

void CGameFont::UnRegisterData() {}

void CFontManager::~CFontManager(int __in_chrg) {
	IChunkBuffer *piObject;
	IGameFont *piObject;
	uint32 i;
	SReferenceCountedFontInnards *this;
	IDebugFontManager *this;
	int __in_chrg;
	int __in_chrg;
	IFontManager *this;
	IInterface *this;
	int __in_chrg;
}

bool CFontManager::Initialise(char *szFilename) {}

RI_HFONT CFontManager::LoadFont(char *szFilename) {
	uint32 i;
}

void CFontManager::UnloadFont(RI_HFONT hFont) {}

char* CFontManager::GetFontFileName(RI_HFONT hFont) {}

bool CFontManager::AreYouDoneYet() {
	SReferenceCountedFontInnards &rFontInnards;
	bool bDone;
	IChunkBuffer *piObject;
	IGameFont *piObject;
}

uint32 CFontManager::GetFontWidth(RI_HFONT hFont) {
	IGameFont *pFont;
}

uint32 CFontManager::GetFontHeight(RI_HFONT hFont) {
	IGameFont *pToCopy;
	IGameFont *from;
	IGameFont *p;
	IGameFont *from;
}

CTextManager* CTextManager::CTextManager() {
	ITextManager *this;
	IInterface *this;
	uint32 i;
}

void CTextManager::~CTextManager(int __in_chrg) {
	uint32 i;
	SHamsterDelete d;
	ITextManager *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CTextManager::UnloadText(RI_HTEXT hText) {
	CAutoPtr<ITextStrings,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<ITextStrings,int> &r;
	CAutoPtr<ITextStrings,int> *this;
}

UTF16* CTextManager::GetString(RI_HTEXT hText, uint32 textID) {
	CAutoPtr<ITextStrings,int> *this;
}

uint32 CTextManager::GetStringCount(RI_HTEXT hText) {
	CAutoPtr<ITextStrings,int> *this;
}

CTextStrings* CTextStrings::CTextStrings() {
	ITextStrings *this;
	ITask *this;
	IInterface *this;
}

void CTextStrings::~CTextStrings(int __in_chrg) {
	ITextStrings *this;
	int __in_chrg;
	int __in_chrg;
	ITask *this;
	IInterface *this;
	int __in_chrg;
}

bool CTextStrings::LoadTextFromMemory(UTF16 *pData) {}

UTF16* CTextStrings::GetString(uint32 textID) {}

uint32 CTextStrings::GetStringCount() {}

void CTextStrings::TranslateSpecialCodes(UTF16 *pString) {}

UTF16* CTextStrings::ustrstr(UTF16 *string, char *text) {
	int i;
}

int CTextStrings::ustrcmp(UTF16 *string, char *text) {}

int CTextStrings::ustrncmp(UTF16 *string, char *text, int count) {
	int i;
}

void CTextStrings::utfcpy(UTF16 *dest, UTF16 *src) {}

void void hamster::SHamsterDelete::operator()<ITextStrings>(ITextStrings *pPointer) {
	ECageType eCage;
	ITextStrings *ptr;
	ECageType eCage;
}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<CGameFont, IGameFont>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CFontManager, IFontManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CTextManager, ITextManager>::Create() {
	uint32 i;
}

creator_function_return_type hamster::CCagedObjectCreator<CTextStrings, ITextStrings, 1>::Create() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<IGameFont>(IGameFont *pPointer) {
	ECageType eCage;
	IGameFont *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Font_Source_Font.cppBNaaaa() {}
