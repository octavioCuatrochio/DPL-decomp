// STATUS: NOT STARTED

#include "AmbientSoundManager.h"

struct SHamsterObject_OnHeap<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager> {
	SHamsterObject_OnHeap<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager>,hamster::SHamsterObject_InCage<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager,ECageType_End> > : SHamsterObject_OnHeap<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager> {
};

struct CHamsterObject<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager>,hamster::SHamsterObject_InCage<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager,ECageType_End> > {
};

struct CSingleton<CAmbientSoundManager,ESingletonType_AmbientSoundManager,ECageType_End> : CHamsterObject<CAmbientSoundManager,hamster::ESingletonType,ESingletonType_AmbientSoundManager,CAmbientSoundManager,ECageType_End> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

list_entry<SPlayListEvent> fuz_detail::event::list_entry<SPlayListEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<SPlayListEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<SPlayListEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<SPlayListEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ -12456
		}
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
SPlayList CAmbientSoundManager::m_onfootList;
SPlayListEntry CAmbientSoundManager::m_onfootEntries[1];
SPlayList CAmbientSoundManager::m_incarList;
CSingleton<CAmbientSoundManager,ESingletonType_AmbientSoundManager,ECageType_End> singleton_AmbientSoundManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

CAmbientSoundManager* CAmbientSoundManager::CAmbientSoundManager() {
	event_receiver<CAmbientSoundManager,SPlayListEvent> *this;
	uint8 *pOrder;
	uint i;
}

void CAmbientSoundManager::Step(MAv4ref camera, uint32 loadBalance) {
	CAutoPtr<const CCharacter,int> playerCharacterPtr;
	MAv4ref point;
	InteriorSceneDataModule *p;
	InteriorSceneDataModule *from;
}

void CAmbientSoundManager::SetMusicTrack(int track) {
	uint8 i;
}

void CAmbientSoundManager::ValidatePlayList() {
	SPlayListEntry *pPlayList;
	uint8 *pPlayOrder;
	int count;
	int offset;
	uint8 i;
	char fn[16];
}

void CAmbientSoundManager::event() {
	uint8 *pOrder;
	uint i;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void SPlayList::GeneratePlayOrder(bool bShuffle) {
	bool bSelected[48];
	uint i;
	bool bFound;
	uint count;
	uint8 index;
	uint8 j;
	uint8 i;
}

uint32 SInteriorHeader::GetNextRoomPointIsIn(MAv4 &point, uint32 current_room) {
	MAv4 radius;
	uint32 room_index;
	uint32 c;
	MAm4 toCameraBoxSpace;
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
	uint64_t x80000000twice;
	uint64_t tmp64;
	uint128_t tmp;
}

void fuz::event_receiver<CAmbientSoundManager, SPlayListEvent>::fuz_event_receiver_call(SPlayListEvent &r) {}

void CAmbientSoundManager::~CAmbientSoundManager(int __in_chrg) {
	event_receiver<CAmbientSoundManager,SPlayListEvent> *this;
	int __in_chrg;
}

void CAmbientSoundManager::Initialise() {}

void CAmbientSoundManager::Release() {}

void CAmbientSoundManager::SetAmbientTrack(char *szFilename) {}

void CAmbientSoundManager::EnableMusic(bool bEnabled) {}

void CAmbientSoundManager::Silence() {}

void CAmbientSoundManager::SetupPlaylist(EType type, int flags) {}

void fuz_detail::event::list_entry<SPlayListEvent>::fuz_event_receiver_call() {}

void void fuz_detail::event::register_receiver<SPlayListEvent>(list_entry<SPlayListEvent> &node) {}

creator_function_return_type hamster::CHamsterObjectCreator<CAmbientSoundManager, CAmbientSoundManager>::Create() {}

void void fuz_detail::event::unregister_receiver<SPlayListEvent>(list_entry<SPlayListEvent> &node) {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Audio_AmbientSoundManager.cpplxaaaa() {}
