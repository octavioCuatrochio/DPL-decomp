// STATUS: NOT STARTED

#include "COverlays.h"

typedef struct {
	uint32 id;
	uint32 nOverlays;
	uint32 offsetOverlays;
	uint32 nGraphics;
	uint32 offsetGraphics;
	unsigned int reserved[11];
} OVERLAY_HEADER;

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb12267;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type COverlays virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COverlays::~COverlays,
		/* .__delta2 = */ 20736
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &COverlays::AreYouDoneYet,
		/* .__delta2 = */ 17624
	},
	/* [3] = */ {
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
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

void COverlays::Initialise(char *szFilename) {
	int i;
	COverlays *pToCopy;
	COverlays *from;
	COverlays *p;
	ITask *from;
}

bool COverlays::AreYouDoneYet() {
	OVERLAY_HEADER *pHeader;
	uint32 i;
	float x;
	float y;
	float x;
}

void COverlays::DrawOverlay(CAutoPtr<IViewport_Draw,int> piViewport, SGameOverlaySpec *pOvl) {
	SSpriteInstance instance;
	Sprite sprite;
	SStripInstanceSCT instance;
	SStripVertexSCT poly[4];
}

void COverlays::DrawChaseCarIndicators(CAutoPtr<IViewport_Draw,int> piViewport) {
	COverlays *this;
	SGameOverlaySpec *pOvl;
	uint32 i;
	CAutoPtr<const CCharacter,int> playerCharacterPtr;
	MAv4 playerPosition;
	MAv4 playerBack;
	MAv4 playerRight;
	MAv4 *this;
	int chaseCarType;
	uint32 numChaseCars;
	uint32 i;
	MAv4 carPosition;
	float xPos;
	float alpha;
	Sprite sprite;
	SSpriteInstance spriteInstance;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal w;
	MAreal w;
	uint128_t t1;
	uint128_t t2;
}

void COverlays::CalculatePositions(SGameOverlaySpec &overlay, SStripVertexSCT *pVerts) {
	MAv4 verts[4];
	MAm4 mat;
	float x;
	float y;
	float w;
	float h;
	static float rot = 0.f;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	float x;
	float y;
	float x;
	float y;
	float x;
	float y;
	float x;
	float y;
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

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

COverlays* COverlays::COverlays() {
	ITask *this;
	IInterface *this;
}

void COverlays::~COverlays(int __in_chrg) {
	ITask *this;
	IInterface *this;
}

void COverlays::Release() {}

SGameOverlaySpec* COverlays::GetOverlay(int id, int type) {
	SGameOverlaySpec *pOvl;
	uint32 i;
}

SGameOverlayGraphic* COverlays::GetOverlayGraphic(int id) {
	SGameOverlaySpec *pSpec;
	COverlays *this;
	int id;
	SGameOverlaySpec *pOvl;
	uint32 i;
}

SGameOverlayText* COverlays::GetOverlayText(int id) {
	SGameOverlaySpec *pSpec;
	COverlays *this;
	int id;
	SGameOverlaySpec *pOvl;
	uint32 i;
}

SGameOverlayGraphic* COverlays::GetOverlayPolygon(int id) {
	SGameOverlaySpec *pSpec;
	COverlays *this;
	int id;
	SGameOverlaySpec *pOvl;
	uint32 i;
}

bool COverlays::IsGroupEnabled(int group) {}

void COverlays::EnableGroup(int group, bool enabled) {}

void COverlays::SetGroupAlpha(int group, float alpha) {
	MAreal y;
}

void COverlays::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	SGameOverlaySpec *pOvl;
	uint32 i;
}

void _GLOBAL_$I$z__Projects_Driver4_Overlays_COverlays.cppBkaaaa() {}
