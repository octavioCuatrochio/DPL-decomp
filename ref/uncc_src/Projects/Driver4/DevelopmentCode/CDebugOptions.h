// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DEVELOPMENTCODE_CDEBUGOPTIONS_H
#define PROJECTS_DRIVER4_DEVELOPMENTCODE_CDEBUGOPTIONS_H

struct IBaseDebugOptions : IInterface {
	IBaseDebugOptions& operator=();
	IBaseDebugOptions();
	IBaseDebugOptions();
	/* vtable[1] */ virtual IBaseDebugOptions(IBaseDebugOptions*, int, void);
	/* vtable[2] */ virtual unsigned int GetNumberDebugOptions();
	/* vtable[3] */ virtual char* GetDebugOptionName();
	/* vtable[4] */ virtual int GetDebugOptionMin();
	/* vtable[5] */ virtual int GetDebugOptionMax();
	/* vtable[6] */ virtual int GetDebugOptionValue();
	/* vtable[7] */ virtual void SetDebugOptionValue();
};

struct SDebugOptionHandler {
	char *szName;
	int32 iValue;
	int32 nMin;
	int32 nMax;
};

struct CAutoPtr<IFPSCounter,int> {
	IFPSCounter *m_pPointer;
	
	CAutoPtr<IFPSCounter,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IFPSCounter,int>& operator=();
	IFPSCounter* operator->();
	IFPSCounter* operator IFPSCounter *();
	bool operator<();
};

struct CAutoPtr<IBaseDebugOptions,int> {
	IBaseDebugOptions *m_pPointer;
	
	CAutoPtr<IBaseDebugOptions,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IBaseDebugOptions,int>& operator=();
	IBaseDebugOptions* operator->();
	IBaseDebugOptions* operator IBaseDebugOptions *();
	bool operator<();
};

struct CDebugOptions : IBaseDebugOptions, IDrawToViewport, IUserCommand {
private:
	static SDebugOptionHandler m_options[0];
	CAutoPtr<IViewport,int> m_piViewport;
	CAutoPtr<IFPSCounter,int> m_piFPS;
	CAutoPtr<IBaseDebugOptions,int> m_piDebugInterface;
	int m_debugOffset;
	unsigned int m_debugOption;
	
public:
	CDebugOptions& operator=();
	CDebugOptions();
	CDebugOptions();
	/* vtable[1] */ virtual CDebugOptions(CDebugOptions*, int, void);
	void Step();
	uint32 GetNumOptions();
	char* GetOptionName(uint32 option);
	int32 GetOptionValueI32(uint32 option);
	void SetOptionValueI32(uint32 option, int32 value);
	int32 GetNamedOptionValueI32(char *optionName);
	/* vtable[2] */ virtual unsigned int GetNumberDebugOptions();
	/* vtable[3] */ virtual char* GetDebugOptionName(unsigned int index);
	/* vtable[4] */ virtual int GetDebugOptionMin(unsigned int index);
	/* vtable[5] */ virtual int GetDebugOptionMax(unsigned int index);
	/* vtable[6] */ virtual int GetDebugOptionValue(unsigned int index);
	/* vtable[7] */ virtual void SetDebugOptionValue(unsigned int index, int value);
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
};

struct IFPSCounter : IInterface {
	IFPSCounter& operator=();
	IFPSCounter();
	IFPSCounter();
	/* vtable[1] */ virtual IFPSCounter(IFPSCounter*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void Reset();
	/* vtable[4] */ virtual void FramePassed();
	/* vtable[5] */ virtual float GetFPS();
};

extern SDebugOptionHandler CDebugOptions::m_options[15];
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CDebugOptions::IUserCommand virtual table[4];
extern __vtbl_ptr_type CDebugOptions::IDrawToViewport virtual table[4];
extern __vtbl_ptr_type CDebugOptions virtual table[9];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CDebugOptions,ESingletonType_DebugOptions,ECageType_End> singleton_DebugOptions;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

void CDebugOptions::~CDebugOptions(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void hamster::SHamsterDelete::operator()<IFPSCounter>(IFPSCounter *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<CDebugOptions, CDebugOptions>::Create();
void _GLOBAL_$I$z__Projects_Driver4_DevelopmentCode_CDebugOptions.cppcwaaaa();

#endif // PROJECTS_DRIVER4_DEVELOPMENTCODE_CDEBUGOPTIONS_H
