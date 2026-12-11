// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDMODULE_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDMODULE_H

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_Idle = 0,
	EState_Load = 1,
	EState_Loading = 2,
	EState_Transferring = 3,
	EState_Playing = 4
};

struct CharacterSoundModule {
private:
	COneTimeSound m_sound;
	CharacterSoundLoader *m_pLoader;
	CAutoPtr<const IMovingObject,int> m_piMovingObject;
	ECharacterType m_characterType;
	EState m_eState;
	int m_iCounter;
	int m_addr;
	int m_bankID;
	int m_iSample;
	float m_fVolume;
	
public:
	CharacterSoundModule& operator=();
	CharacterSoundModule(CharacterSoundLoader *pLoader, int bankID);
	CharacterSoundModule();
	CharacterSoundModule(CharacterSoundModule*, int, void);
	void Play(CAutoPtr<const IMovingObject,int> piMovingObject, ECharacterType characterType, int iSample, float volume);
	void Stop();
	void Step();
	bool InUse();
	CAutoPtr<const IMovingObject,int> piMovingObject();
	ECharacterType characterType();
private:
	void Terminate();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CharacterSoundModule::~CharacterSoundModule(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_CharacterSoundModule.cppGwaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_CHARACTERSOUNDMODULE_H
