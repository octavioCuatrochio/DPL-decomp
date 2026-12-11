// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_MENUSOUND_H
#define PROJECTS_DRIVER4_MENU_MENUSOUND_H

enum ESoundCallbackCause {
	CAUSE_ENDOFSAMPLE = 0,
	CAUSE_OUTOFRANGE = 1,
	CAUSE_WITHINRANGE = 2
};

struct CMusicSoundWrapper {
private:
	CAutoPtr<ISound2D,int> m_piChannel;
	
public:
	CMusicSoundWrapper& operator=();
	CMusicSoundWrapper();
private:
	static void SoundCallback(/* parameters unknown */);
public:
	CMusicSoundWrapper();
	CMusicSoundWrapper(CMusicSoundWrapper*, int, void);
	bool InUse();
	void Trigger();
	void Stop();
};

struct IMenuSound : IInterface {
	IMenuSound& operator=();
	IMenuSound();
	IMenuSound();
	/* vtable[1] */ virtual IMenuSound(IMenuSound*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual void PlaySample();
};

extern __vtbl_ptr_type CMenuSound::ITaskParam virtual table[4];
extern __vtbl_ptr_type CMenuSound virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CMenuSound,ESingletonType_MenuSound,ECageType_End> singleton_MenuSound;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuSound::~CMenuSound(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CMenuSound, IMenuSound>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Menu_MenuSound.cppKwaaaa();

#endif // PROJECTS_DRIVER4_MENU_MENUSOUND_H
