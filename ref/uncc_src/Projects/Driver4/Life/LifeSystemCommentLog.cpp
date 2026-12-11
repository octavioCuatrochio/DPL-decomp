// STATUS: NOT STARTED

#include "LifeSystemCommentLog.h"

struct SHamsterObject_OnHeap<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog> {
	SHamsterObject_OnHeap<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog>,hamster::SHamsterObject_InCage<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog,ECageType_End> > : SHamsterObject_OnHeap<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog> {
};

struct CHamsterObject<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog>,hamster::SHamsterObject_InCage<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog,ECageType_End> > {
};

struct CSingleton<CLifeSystemCommentLog,ESingletonType_LifeCommentLog,ECageType_End> : CHamsterObject<CLifeSystemCommentLog,hamster::ESingletonType,ESingletonType_LifeCommentLog,CLifeSystemCommentLog,ECageType_End> {
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	MissionComment& operator*();
	MissionComment* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	MissionComment& operator*();
	MissionComment* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

float DeadPlayerAlphaMod = 1.f;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeSystemCommentLog::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystemCommentLog::~CLifeSystemCommentLog,
		/* .__delta2 = */ -14120
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystemCommentLog::ProcessCommand,
		/* .__delta2 = */ -11544
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeSystemCommentLog virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystemCommentLog::~CLifeSystemCommentLog,
		/* .__delta2 = */ -14120
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeSystemCommentLog::Draw,
		/* .__delta2 = */ -13256
	},
	/* [3] = */ {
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CLifeSystemCommentLog,ESingletonType_LifeCommentLog,ECageType_End> singleton_commentLog;
MAv4 missionText_colour;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeSystemCommentLog::Initialise() {
	CLifeSystemCommentLog *pToCopy;
	CLifeSystemCommentLog *from;
	CLifeSystemCommentLog *p;
	CLifeSystemCommentLog *pToCopy;
	CLifeSystemCommentLog *from;
	CLifeSystemCommentLog *p;
	IDrawToViewport *from;
}

void CLifeSystemCommentLog::~CLifeSystemCommentLog(int __in_chrg) {
	CLifeSystemCommentLog *pToCopy;
	CLifeSystemCommentLog *from;
	CLifeSystemCommentLog *p;
	IDrawToViewport *from;
	CLifeSystemCommentLog *pToCopy;
	CLifeSystemCommentLog *from;
	CLifeSystemCommentLog *p;
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IDrawToViewport *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CLifeSystemCommentLog::Enable(bool bEnable) {
	CLifeSystemCommentLog *pToCopy;
	CLifeSystemCommentLog *from;
	CLifeSystemCommentLog *p;
	IDrawToViewport *from;
	CLifeSystemCommentLog *pToCopy;
	CLifeSystemCommentLog *from;
	CLifeSystemCommentLog *p;
	IDrawToViewport *from;
}

void CLifeSystemCommentLog::AddMissionComment(LocalisedString localisedString, float fTime, bool fadeOut) {
	MissionComment comment;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
}

void CLifeSystemCommentLog::RemoveMissionComment(LocalisedString localisedString) {
	fixed_list_iterator<fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iterator;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

void CLifeSystemCommentLog::Draw(CAutoPtr<IViewport,int> piViewport) {
	float alphamod;
	FontSpecs specs;
	MAv2 dimensions;
	uint128_t t2;
	uint128_t t1;
	RI_HTEXT texttype;
	Sprite sprite;
	SSpriteInstance instance;
	float fTimeLeft;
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
	uint128_t t1;
	uint128_t t2;
}

void CLifeSystemCommentLog::ProcessCommand(char *szCommand) {}

void CLifeSystemCommentLog::ClearMessages() {
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void CLifeSystemCommentLog::Step() {}

fixed_list_node_pointers* fuz::fixed_node_allocator<CLifeSystemCommentLog::MissionComment, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(MissionComment &val) {
	fixed_node<CLifeSystemCommentLog::MissionComment,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CLifeSystemCommentLog::MissionComment,fuz::fixed_list_node_pointers> *to;
	MissionComment &from;
	void *place;
	MissionComment &val;
	MissionComment &_ctor_arg;
	fixed_node<CLifeSystemCommentLog::MissionComment,fuz::fixed_list_node_pointers> *to;
	MissionComment &from;
	void *place;
	MissionComment &val;
	MissionComment &_ctor_arg;
}

bool CLifeSystemCommentLog::MessageDisplaying(LocalisedString localisedString) {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystemCommentLog, CLifeSystemCommentLog>::Create() {
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CLifeSystemCommentLog::MissionComment,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
	fixed_list<CLifeSystemCommentLog::MissionComment,5,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemCommentLog.cppuAaaaa() {}
