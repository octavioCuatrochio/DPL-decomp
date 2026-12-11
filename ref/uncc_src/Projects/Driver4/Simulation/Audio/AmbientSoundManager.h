// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_AUDIO_AMBIENTSOUNDMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_AUDIO_AMBIENTSOUNDMANAGER_H

struct SPlayList {
	uint8 nEntries;
	int8 nCurrent;
	unsigned char playOrder[49];
	SPlayListEntry *pEntries;
	
	SPlayList& operator=();
	SPlayList();
	SPlayList();
	void GeneratePlayOrder(bool bShuffle);
	void SetStopAtEnd();
	void SetLoopAtEnd();
};

struct list_entry<SPlayListEvent> {
	list_entry<SPlayListEvent> *next;
	list_entry<SPlayListEvent> *prev;
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} pmf;
	static list_entry<SPlayListEvent> end;
	
	list_entry<SPlayListEvent>& operator=();
	list_entry();
	list_entry();
	void fuz_event_receiver_call();
};

struct event_receiver<CAmbientSoundManager,SPlayListEvent> {
private:
	list_entry<SPlayListEvent> m_fuz_event_list_entry;
	
public:
	event_receiver<CAmbientSoundManager,SPlayListEvent>& operator=();
	event_receiver();
	event_receiver();
	event_receiver(event_receiver<CAmbientSoundManager,SPlayListEvent>*, int, void);
private:
	void fuz_event_receiver_call();
};

// warning: multiple differing types with the same name (enum constant not equal)
enum EType {
	EUnknown = 0,
	ENone = 1,
	EOnFoot = 2,
	EInCar = 3
};

struct CAmbientSoundManager : event_receiver<CAmbientSoundManager,SPlayListEvent> {
private:
	bool m_bInitialised;
	bool m_bEnabled;
	EType m_currType;
	static SPlayList m_onfootList;
	static SPlayListEntry m_onfootEntries[0];
	static SPlayList m_incarList;
	static SPlayListEntry m_incarEntries[0];
	
public:
	CAmbientSoundManager& operator=();
	CAmbientSoundManager();
	CAmbientSoundManager();
	CAmbientSoundManager(CAmbientSoundManager*, int, void);
	void Initialise();
	void Release();
	void Step(MAv4ref camera, uint32 loadBalance);
	void SetAmbientTrack(char *szFilename);
	void SetMusicTrack(int track);
	void EnableMusic(bool bEnabled);
	void Silence();
	void SetShoreWaveIntensity();
	void SetAmbientEnvironment();
	void Thunder();
	void event();
private:
	void ValidatePlayList();
	void SetupPlaylist(EType type, int flags);
};

struct SPlayListEvent {
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern list_entry<SPlayListEvent> fuz_detail::event::list_entry<SPlayListEvent>::end;
extern SPlayList CAmbientSoundManager::m_onfootList;
extern SPlayListEntry CAmbientSoundManager::m_onfootEntries[1];
extern SPlayList CAmbientSoundManager::m_incarList;
extern CSingleton<CAmbientSoundManager,ESingletonType_AmbientSoundManager,ECageType_End> singleton_AmbientSoundManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void fuz::event_receiver<CAmbientSoundManager, SPlayListEvent>::fuz_event_receiver_call(SPlayListEvent &r);
void CAmbientSoundManager::~CAmbientSoundManager(int __in_chrg);
void void fuz_detail::event::register_receiver<SPlayListEvent>(list_entry<SPlayListEvent> &node);
creator_function_return_type hamster::CHamsterObjectCreator<CAmbientSoundManager, CAmbientSoundManager>::Create();
void void fuz_detail::event::unregister_receiver<SPlayListEvent>(list_entry<SPlayListEvent> &node);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_AmbientSoundManager.cpplxaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_AUDIO_AMBIENTSOUNDMANAGER_H
