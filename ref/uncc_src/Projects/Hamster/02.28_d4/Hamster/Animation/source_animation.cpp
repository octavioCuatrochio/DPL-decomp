// STATUS: NOT STARTED

#include "source_animation.h"

struct s_AnimationFileHeader {
	char a_cContext[2];
	uint16 uiEntryID;
	uint32 nClips;
	uint32 version;
	uint32 stringBlock;
};

typedef s_AnimationFileHeader t_AnimationFileHeader;

struct SHamsterObject_OnHeap<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader> {
	SHamsterObject_OnHeap<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader>,hamster::SHamsterObject_InCage<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader,ECageType_End> > : SHamsterObject_OnHeap<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader> {
};

struct CHamsterObject<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader>,hamster::SHamsterObject_InCage<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader,ECageType_End> > {
};

struct CSingleton<CBinaryKeyFrameAnimationLoader,ESingletonType_BinaryAnimationLoader,ECageType_End> : CHamsterObject<CBinaryKeyFrameAnimationLoader,hamster::ESingletonType,ESingletonType_BinaryAnimationLoader,CBinaryKeyFrameAnimationLoader,ECageType_End> {
};

struct CAutoPtr<const SubAnimation,int> {
	SubAnimation *m_pPointer;
	
	CAutoPtr<const SubAnimation,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const SubAnimation,int>& operator=();
	SubAnimation* operator->();
	SubAnimation* operator SubAnimation *();
	bool operator<();
};

struct CAutoPtr<const CAnimationState,int> {
	CAnimationState *m_pPointer;
	
	CAutoPtr<const CAnimationState,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CAnimationState,int>& operator=();
	CAnimationState* operator->();
	CAnimationState* operator CAnimationState *();
	bool operator<();
};

struct SHamsterObject_OnHeap<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager> {
	SHamsterObject_OnHeap<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager>,hamster::SHamsterObject_InCage<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager,ECageType_End> > : SHamsterObject_OnHeap<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager> {
};

struct CHamsterObject<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager>,hamster::SHamsterObject_InCage<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager,ECageType_End> > {
};

struct CSingleton<CAnimClipsManager,ESingletonType_AnimClipsManager,ECageType_End> : CHamsterObject<CAnimClipsManager,hamster::ESingletonType,ESingletonType_AnimClipsManager,CAnimClipsManager,ECageType_End> {
};

struct SHamsterObject_OnHeap<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule> {
	SHamsterObject_OnHeap<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule>,hamster::SHamsterObject_InCage<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule,ECageType_End> > : SHamsterObject_OnHeap<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule> {
};

struct CHamsterObject<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule>,hamster::SHamsterObject_InCage<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule,ECageType_End> > {
};

struct CFactory<CAnimClipsModule,EFactoryType_AnimClipsModule,ECageType_End> : CHamsterObject<CAnimClipsModule,hamster::EFactoryType,EFactoryType_AnimClipsModule,CAnimClipsModule,ECageType_End> {
};

struct SHamsterObject_OnHeap<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager> {
	SHamsterObject_OnHeap<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager>,hamster::SHamsterObject_InCage<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager,ECageType_End> > : SHamsterObject_OnHeap<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager> {
};

struct CHamsterObject<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager>,hamster::SHamsterObject_InCage<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager,ECageType_End> > {
};

struct CSingleton<CAnimIndexManager,ESingletonType_AnimIndexManager,ECageType_End> : CHamsterObject<CAnimIndexManager,hamster::ESingletonType,ESingletonType_AnimIndexManager,CAnimIndexManager,ECageType_End> {
};

struct SHamsterObject_OnHeap<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton> {
	SHamsterObject_OnHeap<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton>,hamster::SHamsterObject_InCage<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton,ECageType_End> > : SHamsterObject_OnHeap<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton> {
};

struct CHamsterObject<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton>,hamster::SHamsterObject_InCage<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton,ECageType_End> > {
};

struct CFactory<CSkeleton,EFactoryType_Skeleton,ECageType_End> : CHamsterObject<CSkeleton,hamster::EFactoryType,EFactoryType_Skeleton,CSkeleton,ECageType_End> {
};

struct SHamsterObject_OnHeap<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator> {
	SHamsterObject_OnHeap<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator>,hamster::SHamsterObject_InCage<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator,ECageType_End> > : SHamsterObject_OnHeap<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator> {
};

struct CHamsterObject<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator>,hamster::SHamsterObject_InCage<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator,ECageType_End> > {
};

struct CFactory<CPropLocator,EFactoryType_PropLocator,ECageType_End> : CHamsterObject<CPropLocator,hamster::EFactoryType,EFactoryType_PropLocator,CPropLocator,ECageType_End> {
};

struct SHamsterObject_OnHeap<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager> {
	SHamsterObject_OnHeap<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager>,hamster::SHamsterObject_InCage<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager,ECageType_End> > : SHamsterObject_OnHeap<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager> {
};

struct CHamsterObject<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager>,hamster::SHamsterObject_InCage<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager,ECageType_End> > {
};

struct CFactory<CPropLocatorManager,EFactoryType_PropLocatorManager,ECageType_End> : CHamsterObject<CPropLocatorManager,hamster::EFactoryType,EFactoryType_PropLocatorManager,CPropLocatorManager,ECageType_End> {
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11805;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager> {
	SHamsterObject_OnHeap<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager>,hamster::SHamsterObject_InCage<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager,ECageType_End> > : SHamsterObject_OnHeap<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager> {
};

struct CHamsterObject<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager>,hamster::SHamsterObject_InCage<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager,ECageType_End> > {
};

struct CSingleton<CSkeletonManager,ESingletonType_SkeletonManager,ECageType_End> : CHamsterObject<CSkeletonManager,hamster::ESingletonType,ESingletonType_SkeletonManager,CSkeletonManager,ECageType_End> {
};

struct SHamsterObject_InCage<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation,ECageType_GenericSubAnimation> {
	SHamsterObject_InCage<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation,ECageType_GenericSubAnimation>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation>,hamster::SHamsterObject_InCage<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation,ECageType_GenericSubAnimation> > : SHamsterObject_InCage<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation,ECageType_GenericSubAnimation> {
};

struct CHamsterObject<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation,ECageType_GenericSubAnimation> : iif_c<false,hamster::SHamsterObject_OnHeap<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation>,hamster::SHamsterObject_InCage<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation,ECageType_GenericSubAnimation> > {
};

struct CFactory<SubAnimation,EFactoryType_GenericSubAnimation,ECageType_GenericSubAnimation> : CHamsterObject<SubAnimation,hamster::EFactoryType,EFactoryType_GenericSubAnimation,SubAnimation,ECageType_GenericSubAnimation> {
};

uint32 CMatrixPalette::m_matrix_palette_address = 1879048192;
MAreal CMatrixPalette::m_magic_unused_value = 197.117386f;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CSkeletonManager::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkeletonManager::RegisterData,
		/* .__delta2 = */ 26472
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkeletonManager::UnRegisterData,
		/* .__delta2 = */ -32488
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
		/* .__pfn = */ &CSkeletonManager::~CSkeletonManager,
		/* .__delta2 = */ 26320
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSkeletonManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkeletonManager::~CSkeletonManager,
		/* .__delta2 = */ 26320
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CAnimIndexManager::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::RegisterData,
		/* .__delta2 = */ 31112
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IChunkDataModule::RegisterData,
		/* .__delta2 = */ -28840
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::UnRegisterData,
		/* .__delta2 = */ 31168
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::AreYouDoneYet,
		/* .__delta2 = */ 26016
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::GetChunkID,
		/* .__delta2 = */ 26024
	},
	/* [6] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::~CAnimIndexManager,
		/* .__delta2 = */ 25952
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CAnimIndexManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::~CAnimIndexManager,
		/* .__delta2 = */ 25952
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::CreateModule,
		/* .__delta2 = */ 31088
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimIndexManager::DeleteModule,
		/* .__delta2 = */ 31104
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CAnimClipsManager virtual table[9] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::NominateReleaseEntryID,
		/* .__delta2 = */ 30688
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::CancelNominatedRelease,
		/* .__delta2 = */ 30712
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::NowUnregisteringData,
		/* .__delta2 = */ 30696
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::NowUnregisteringData,
		/* .__delta2 = */ 30704
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::RegistrationCompleted,
		/* .__delta2 = */ 30720
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::SetEntityPriority,
		/* .__delta2 = */ 30776
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::ResetPreferredCycle,
		/* .__delta2 = */ 30784
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CAnimClipsManager::IChunkDataManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::~CAnimClipsManager,
		/* .__delta2 = */ 30376
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::CreateModule,
		/* .__delta2 = */ 30440
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsManager::DeleteModule,
		/* .__delta2 = */ 30552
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
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CAnimation virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimation::~CAnimation,
		/* .__delta2 = */ 30296
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CAnimClipsModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsModule::RegisterData,
		/* .__delta2 = */ 30920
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
		/* .__pfn = */ &CAnimClipsModule::UnRegisterData,
		/* .__delta2 = */ 24304
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsModule::AreYouDoneYet,
		/* .__delta2 = */ 25928
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsModule::GetChunkID,
		/* .__delta2 = */ 25936
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CAnimClipsModule::~CAnimClipsModule,
		/* .__delta2 = */ 30800
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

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

__vtbl_ptr_type CMatrixPalette virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMatrixPalette::~CMatrixPalette,
		/* .__delta2 = */ 32400
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSkeleton virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkeleton::~CSkeleton,
		/* .__delta2 = */ 32464
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkeleton::Initialise,
		/* .__delta2 = */ 25136
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSkeleton::BufferSize,
		/* .__delta2 = */ 32568
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CPropLocatorManager virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPropLocatorManager::~CPropLocatorManager,
		/* .__delta2 = */ 32760
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPropLocatorManager::Initialise,
		/* .__delta2 = */ 26168
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPropLocatorManager::GetPropLocator,
		/* .__delta2 = */ 25832
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPropLocatorManager::GetPropLocator,
		/* .__delta2 = */ -32616
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CPropLocatorManager::GetCount,
		/* .__delta2 = */ 25872
	},
	/* [6] = */ {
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

CSingleton<CBinaryKeyFrameAnimationLoader,ESingletonType_BinaryAnimationLoader,ECageType_End> singleton_BinaryAnimationLoader;
CMatrixPalette CAnimation::m_MatrixPalette;
CSingleton<CAnimClipsManager,ESingletonType_AnimClipsManager,ECageType_End> factory_AnimClipsManager;
CFactory<CAnimClipsModule,EFactoryType_AnimClipsModule,ECageType_End> factory_AnimClipsModule;
CSingleton<CAnimIndexManager,ESingletonType_AnimIndexManager,ECageType_End> factory_AnimIndexManager;
CFactory<CSkeleton,EFactoryType_Skeleton,ECageType_End> factory_Skeleton;
CFactory<CPropLocator,EFactoryType_PropLocator,ECageType_End> factory_PropLocator;
CFactory<CPropLocatorManager,EFactoryType_PropLocatorManager,ECageType_End> factory_PropLocatorManager;
CSingleton<CSkeletonManager,ESingletonType_SkeletonManager,ECageType_End> singleton_SkeletonManager;
CFactory<SubAnimation,EFactoryType_GenericSubAnimation,ECageType_GenericSubAnimation> factory_GenericSubAnimation;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CAutoPtr<SubAnimation,int> CAnimation::GetSubAnimation(uint32 iSubAnimation, bool findFirstVisible) {
	CAutoPtr<SubAnimation,int> result;
	bool found;
}

uint32 CAnimation::FindSlot(CAutoPtr<const SubAnimation,int> addedAnimation, int32 iPreferredSlot) {
	uint32 slot;
	CAutoPtr<SubAnimation,int> *iSubAnimation;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
}

bool CAnimation::HasBlendedOut(CAutoPtr<const SubAnimation,int> subAnimationToCheck) {
	bool isLast;
	bool isBlendingOut;
}

CAutoPtr<SubAnimation,int> CAnimation::UpdateSubAnimationTime(CAutoPtr<SubAnimation,int> sub_animation_to_update) {
	CAutoPtr<CAnimationState,int> animstate;
}

void CAnimation::UpdateTimeState() {
	CAutoPtr<SubAnimation,int> *iSubAnimation;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> sub_animation_to_update;
	CAutoPtr<SubAnimation,int> previous_sub_animation;
	CAutoPtr<SubAnimation,int> last_invisible_animation;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> next_sub_animation_to_update;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAnimation *this;
	SubAnimation *p;
	SubAnimation *from;
	CAnimation *this;
	bool isLast;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAnimation *this;
	uint32 iSlot;
	CAutoPtr<SubAnimation,int> sub_animation_to_clear;
	size_t i;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	size_t i;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> *this;
	CAnimation *this;
	size_t i;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
}

MAv4 CAnimation::RootToPelvisTranslation() {
	MAv4 pelvis;
	MAv4 root;
	CAutoPtr<SubAnimation,int> firstActiveSubAnimation;
}

void CAnimation::CalculateJointState(MAreal step_fraction) {
	t_MatrixPalette *this;
	uint32 i;
	CAutoPtr<SubAnimation,int> *iSubAnimation;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CMatrixPalette slotMatrixPalette;
	CAutoPtr<SubAnimation,int> firstActiveSubAnimation;
	MAreal slot_blend;
	float a_fBlendFactors[22];
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
}

void CAnimation::Release() {
	CAutoPtr<SubAnimation,int> *sub_animation;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> subAnimationList;
	CAutoPtr<SubAnimation,int> *this;
	CAnimation *this;
	CAutoPtr<SubAnimation,int> &subAnimation;
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> nextSubAnimation;
	CAnimation *this;
	CAutoPtr<SubAnimation,int> *this;
}

CAnimClipsManager* CAnimClipsManager::CAnimClipsManager() {
	IChunkDataCoordinator *this;
}

void CAnimClipsModule::UnRegisterData() {
	uint32 i;
	size_t index;
	size_t index;
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> *this;
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> *this;
	size_t size;
}

bool CAnimClipsModule::AnyReferences() {
	uint32 i;
	size_t index;
	size_t index;
}

bool CAnimClipsModule::LoadAnimationFileFromMemory(void *clipMemory) {
	CAnimClip *loadedClip;
	uint32 iAnimation;
	CAnimClip *pClip;
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> *this;
	CClipArrayElement *__first;
	int __n;
	int __k;
}

bool CAnimClipsModule::AddClip(CAnimClip *Clip) {
	CAnimClip *clip;
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> *this;
}

CAnimClip* CAnimClipsModule::GetClip(Id &id) {
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> result;
	int first;
	int last;
	int mid;
	size_t index;
	size_t index;
	Id &id;
	size_t index;
	size_t index;
	Id &id;
	size_t index;
	size_t index;
	Id &id;
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
	Id &id;
	size_t index;
	size_t index;
	size_t size;
	size_t size;
}

CMatrixPalette* CMatrixPalette::CMatrixPalette() {
	void *place;
	uint32 i;
	MAq *this;
	MAv4 *this;
}

void CSkeleton::Initialise(uint8 *pDataBuffer) {
	MAm4 bindpose[22];
	MAm4 inversebindpose[22];
	unsigned int uiNumHeirDefs;
	unsigned int *p_uiPropData;
	CSkeleton *this;
	unsigned int i;
	CSkeleton *this;
	unsigned int j;
	CSkeleton *this;
	creator_function_return_type p;
}

void CSkeleton::BuildHierarchy(MAm4 *jointMatrices) {
	unsigned int i;
	CSkeleton *this;
}

void CSkeleton::BuildHierarchyEx(MAm4 *jointMatrices) {
	MAm4 *results;
	unsigned int i;
	CSkeleton *this;
}

void CPropLocatorManager::Initialise(uint32 nPropLocators, uint8 *pPropLocatorData) {
	uint32 i;
	creator_function_return_type p;
	void *pData;
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
}

void CSkeletonManager::~CSkeletonManager(int __in_chrg) {
	size_t size;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CSkeletonManager::RegisterData(CFileChunker *pChunker, uint32 nChunk) {
	uint8 *pCurrent;
	uint32 nSkeleton;
	uint iSkeleton;
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> *this;
}

MAreal CAnimationState::GetInterpolatedTimeAlpha(MAreal stepFraction) {
	MAreal result;
	MAreal virtualAlpha;
	MAreal virtualPreviousAlpha;
}

void CKeyFrameSubAnimationImpl::MergeJointState(CAutoPtr<const CSkeleton,int> underlyingSkeleton, CAnimClip *additionalClip, t_AnimationOp op, CJointState *FinalJointStates, MAreal timeAlpha, MAreal blendAlpha, CBoneJointMap *JointToBoneMap) {
	CJointState additionalJoint;
	CAnimJoint *joint;
	uint32 iBone;
	CBoneJointMap *this;
	uint32 iBone;
	uint32 modmask;
	unsigned int index;
	MAm4 *this;
	unsigned int index;
	MAm4 &m;
}

void CKeyFrameSubAnimationImpl::CalculateJoints(CAutoPtr<const CSkeleton,int> underlyingSkeleton, CAnimClip *clip, MAreal timeAlpha, MAreal stepFraction, CJointState *FinalJointStates, CJointState *OurJointStates, CBoneJointMap *JointToBoneMap, uint32 additionalClipCount, CAdditionalClip *additionalClips) {
	CAnimJoint *joint;
	uint32 iBone;
	CBoneJointMap *this;
	uint32 iBone;
	uint32 modmask;
	unsigned int index;
	MAm4 *this;
	unsigned int index;
	MAm4 &m;
	uint32 iClip;
	MAreal blendAlpha;
	bool skip_clip;
	MAreal stepFraction;
	MAreal stepFraction;
	CAdditionalClip *this;
	CAdditionalClip *this;
	CAdditionalClip *this;
	MAreal stepFraction;
	CAdditionalClip *this;
	MAreal stepFraction;
}

void CKeyFrameSubAnimationImpl::ComposeJoints(CAutoPtr<const CSkeleton,int> underlyingSkeleton, t_AnimationOp op, CJointState *FinalJointStates, CJointState *TempJointStates, MAreal blendCoefficent, CBoneJointMap *JointToBoneMap) {
	uint32 iBone;
	CBoneJointMap *this;
	uint32 iBone;
}

void SubAnimation::GetPelvisAndRootPosition(MAv4 &pelvis, MAv4 &root) {
	CAnimJoint *rt;
	CAnimJoint *pt;
	MAv4 root_temp;
	MAv4 pelvis_temp;
	MAreal alpha;
	MAv4 apelvis;
	MAv4 aroot;
	CAnimationState *this;
	uint32 i;
	CAnimJoint *apj;
	CAnimJoint *arj;
	CAnimationState *this;
	CAnimationState *this;
}

void SubAnimation::CalculateClipVelocityPerStep(CAnimClip *clip, MAv4 &tdelta, MAq &rdelta, MAreal stepTime) {
	MAv4 *this;
	MAq *this;
	MAv4 tstart;
	MAv4 tend;
	MAq rstart;
	MAq rend;
	MAq rstartconj;
	MAq id;
	MAv4 *this;
	MAv4 *this;
	MAreal dummy;
	MAv4 *this;
	MAreal s;
	MAreal s;
	MAv4 *this;
	MAreal dummy;
	MAq *this;
}

void SubAnimation::CalculateRootVelocityPerStep(MAv4 &translation, MAq &rotation, MAreal stepTime) {
	MAv4 tdelta;
	MAq rdelta;
	MAq *this;
	uint32 i;
	MAv4 ctdelta;
	MAq crdelta;
	MAint dummy;
	MAv4 ctdelta;
	MAq crdelta;
}

void SubAnimation::UpdateTimeState(MAreal stepTime) {
	SubAnimation *pToCopy;
	SubAnimation *from;
	SubAnimation *p;
	SubAnimation *from;
	MAreal stepTime;
	uint32 additionalClipCount;
	CAutoPtr<CAnimationState,int> thisAnimationState;
	uint32 iClip;
	MAreal stepTime;
}

void SubAnimation::CalculateJointState(CJointState *FinalJointStates, MAreal stepFraction, MAreal *p_fBlendFactorArray) {
	MAreal fBlendAlpha;
	CAnimationState *this;
	MAreal stepFraction;
	SubAnimation *pToCopy;
	SubAnimation *from;
	SubAnimation *p;
	SubAnimation *from;
	CJointState *FinalJointStates;
	t_AnimationOp op;
	MAreal blendCoefficent;
	MAreal stepFraction;
	CAdditionalClip *additionalClips;
	CAnimClip *animationclip;
	uint32 i;
	uint32 iBone;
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

void void __adjust_heap<CAnimClipsModule::CClipArrayElement *, int, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, int __holeIndex, int __len, CClipArrayElement __value) {
	int __topIndex;
	int __secondChild;
	CClipArrayElement *this;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement &other;
	CClipArrayElement *__first;
	int __holeIndex;
	int __topIndex;
	CClipArrayElement __value;
	int __parent;
	CClipArrayElement *this;
	CClipArrayElement *this;
	CClipArrayElement *this;
	CClipArrayElement *this;
}

void void __partial_sort<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, CClipArrayElement *__middle, CClipArrayElement *__last) {
	CClipArrayElement *__last;
	CClipArrayElement *__last;
	ptrdiff_t __parent;
	CClipArrayElement *__i;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement &other;
	CClipArrayElement *__last;
	CClipArrayElement *__result;
	CClipArrayElement __value;
	CClipArrayElement *this;
	CClipArrayElement *__last;
	CClipArrayElement *__first;
	CClipArrayElement __value;
}

CClipArrayElement* CAnimClipsModule::CClipArrayElement * __unguarded_partition<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, CClipArrayElement *__last, CClipArrayElement __pivot) {
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement *__b;
	CClipArrayElement *__b;
	CClipArrayElement __tmp;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement *this;
}

void void __introsort_loop<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement, int>(CClipArrayElement *__first, CClipArrayElement *__last, int __depth_limit) {
	CClipArrayElement *__cut;
	CClipArrayElement *__middle;
	CClipArrayElement *__last;
	CClipArrayElement &__a;
	CClipArrayElement &__b;
	CClipArrayElement &__c;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement &other;
	CClipArrayElement *this;
}

void void __linear_insert<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, CClipArrayElement *__last) {
	CClipArrayElement __val;
	CClipArrayElement &other;
	CClipArrayElement &other;
	CClipArrayElement *__first;
	CClipArrayElement *__last;
	CClipArrayElement *__last;
	CClipArrayElement *__first;
	CClipArrayElement *__first;
	CClipArrayElement *__last;
	CClipArrayElement *__result;
	ptrdiff_t __n;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement *this;
	CClipArrayElement *__last;
	CClipArrayElement __val;
	CClipArrayElement *__next;
	CClipArrayElement &other;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement *this;
}

void void __final_insertion_sort<CAnimClipsModule::CClipArrayElement *>(CClipArrayElement *__first, CClipArrayElement *__last) {
	CClipArrayElement *__last;
	CClipArrayElement *__i;
	CClipArrayElement *__last;
	CClipArrayElement *__last;
	CClipArrayElement *__i;
	CClipArrayElement &other;
	CClipArrayElement *__last;
	CClipArrayElement __val;
	CClipArrayElement *__next;
	CClipArrayElement &other;
	CClipArrayElement &other;
	CClipArrayElement *this;
	CClipArrayElement *this;
	CClipArrayElement *__last;
	CClipArrayElement *__i;
}

CAutoPtr<CSkeleton,int>* hamster::CAutoPtr<CSkeleton, int> * find<hamster::CAutoPtr<CSkeleton, int> *, hamster::CAutoPtr<CSkeleton, int> >(CAutoPtr<CSkeleton,int> *__first, CAutoPtr<CSkeleton,int> *__last, CAutoPtr<const CSkeleton,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<CSkeleton,int> &lhs;
	CAutoPtr<const CSkeleton,int> &rhs;
	CAutoPtr<CSkeleton,int> &lhs;
	CAutoPtr<const CSkeleton,int> &rhs;
	CAutoPtr<CSkeleton,int> &lhs;
	CAutoPtr<const CSkeleton,int> &rhs;
	CAutoPtr<CSkeleton,int> &lhs;
	CAutoPtr<const CSkeleton,int> &rhs;
	CAutoPtr<CSkeleton,int> &lhs;
	CAutoPtr<const CSkeleton,int> &rhs;
	CAutoPtr<CSkeleton,int> &lhs;
	CAutoPtr<const CSkeleton,int> &rhs;
	CAutoPtr<CSkeleton,int> &lhs;
	CAutoPtr<const CSkeleton,int> &rhs;
}

void void hamster::SHamsterDelete::operator()<SubAnimation>(SubAnimation *pPointer) {
	ECageType eCage;
	SubAnimation *ptr;
	ECageType eCage;
	SubAnimation *this;
	uint32 i;
	CAdditionalClip *this;
	SubAnimation *this;
	uint32 i;
	CAdditionalClip *this;
}

creator_function_return_type hamster::CCagedObjectCreator<SubAnimation, SubAnimation, 2>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAq MAq::slerp(MAq &end, MAreal t) {
	MAq to1;
	MAq result;
	MAreal omega;
	MAreal cosom;
	MAreal sinom;
	MAreal scale0;
	MAreal scale1;
	MAreal dummy;
	MAreal &out1;
	MAreal &out2;
	MAreal &out3;
	MAreal &out4;
	MAreal in1;
	long128 vec1;
	MAreal in1;
	MAreal dummy;
	long128 dummyVec;
	long128 result;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAq *this;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
}

MAm4 MAm4::operator*(MAm4 &rhs) {
	MAm4 *result;
	MAm4 *this;
	uint128_t m0;
	uint128_t m1;
	uint128_t m2;
	uint128_t m3;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

CAutoPtr<const CPropLocator,int> CPropLocatorManager::GetPropLocator(EPropLocatorType type) {}

uint32 CPropLocatorManager::GetCount() {}

unsigned int CSkeleton::GetSkeletonBoneCount() {}

MAreal CSkeleton::GetStandingHeight() {}

void CSkeleton::GetBoneTranslation(unsigned int index, MAv4 &translation) {
	MAm4 *this;
}

void CSkeleton::GetBoneRotation(unsigned int index, MAq &quat) {
	MAm4 &m;
}

char* CSkeleton::GetName() {}

CAutoPtr<CPropLocatorManager,int> CSkeleton::GetPropLocatorManager() {}

char* CSkeleton::GetBoneName(uint32 iBone) {}

MAm4 CSkeleton::GetBoneLocalTransform(uint32 iBone) {}

MAm4 CSkeleton::GetBoneInverseBindposeTransform(uint32 iBone) {}

uint32 CSkeleton::GetBoneParentIndex(uint32 iBone) {}

CJointState* CMatrixPalette::GetMatrixPalette() {}

CJointState* CMatrixPalette::GetMatrixPalette() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

bool CAnimClipsModule::AreYouDoneYet() {}

uint32 CAnimClipsModule::GetChunkID() {}

bool CAnimClipsModule::DataRegistered() {}

uint16 CAnimClipsModule::GetEntryID() {}

bool CBinaryKeyFrameAnimationLoader::PrepareAnimationFile(t_AnimationFileHeader *data_buffer, int iBufferSize) {
	uint8 *pClipMem;
}

uint32 CBinaryKeyFrameAnimationLoader::GetClipCount() {}

CAnimClip* CBinaryKeyFrameAnimationLoader::GetNextClip() {
	CAnimClip *pClip;
}

CAdditionalClip* CAdditionalClip::CAdditionalClip() {}

void CAdditionalClip::Initialise(CAnimClip *clip, t_AnimationOp op, MAreal blendAlpha, MAreal timeAlpha) {}

void CAdditionalClip::SetTimeAlpha(MAreal timeAlpha, bool splat) {}

MAreal CAdditionalClip::GetPreviousTimeAlpha() {}

MAreal CAdditionalClip::GetTimeAlpha() {}

MAreal CAdditionalClip::GetInterpolatedTimeAlpha(MAreal stepFraction) {}

void CAdditionalClip::SetBlendAlpha(MAreal blendAlpha, bool splat) {}

MAreal CAdditionalClip::GetPreviousBlendAlpha() {}

MAreal CAdditionalClip::GetBlendAlpha() {}

MAreal CAdditionalClip::GetInterpolatedBlendAlpha(MAreal stepFraction) {}

t_AnimationOp CAdditionalClip::GetOp() {}

Id& CAdditionalClip::GetId() {}

void CAdditionalClip::SetClip(CAnimClip *clip) {}

CAnimClip* CAdditionalClip::GetClip() {}

void CAdditionalClip::Release() {}

void CAdditionalClip::Step() {}

void CAdditionalClip::~CAdditionalClip(int __in_chrg) {}

CAnimation* CAnimation::CAnimation() {
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
}

bool CAnimation::Initialise(CAutoPtr<SubAnimation,int> baseAnimation, MAreal stepTime) {
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
}

bool CAnimation::Link(CAutoPtr<SubAnimation,int> nextBaseAnimation, uint32 subAnimationIndex) {
	CAutoPtr<SubAnimation,int> previousAnimation;
}

uint32 CAnimation::Add(CAutoPtr<SubAnimation,int> addedAnimation, int32 iPreferredSlot) {
	uint32 slot;
	CAutoPtr<SubAnimation,int> *iSubAnimation;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	CAutoPtr<SubAnimation,int> *this;
	CAnimation *this;
	uint32 subAnimationIndex;
	CAutoPtr<SubAnimation,int> previousAnimation;
}

void CAnimation::DeleteSubAnimation(CAutoPtr<SubAnimation,int> &subAnimation) {}

bool CAnimation::Delete(uint32 subAnimationIndex) {
	bool result;
	CAutoPtr<SubAnimation,int> nextSubAnimation;
}

bool CAnimation::HasBeenBlendedOver(CAutoPtr<const SubAnimation,int> subAnimationToCheck) {
	bool isLast;
}

void CAnimation::ClearSlotTo(uint32 iSlot, CAutoPtr<SubAnimation,int> firstVisibleAnimation) {
	CAutoPtr<SubAnimation,int> sub_animation_to_clear;
}

void CAnimation::FadeSlotTo(uint32 iSlot, CAutoPtr<SubAnimation,int> fadingAnimation) {
	MAreal blendOut;
	array<hamster::CAutoPtr<SubAnimation,int>,4> *this;
	size_t i;
}

uint32 CAnimation::GetJointCount() {}

MAm4 CAnimation::GetJointMatrix(uint32 iJoint) {
	t_MatrixPalette *this;
}

CJointState* CAnimation::GetJointState(uint32 iJoint) {
	t_MatrixPalette *this;
}

bool CAnimation::MatchSubAnimation(CAutoPtr<SubAnimation,int> piAnim) {
	CAutoPtr<SubAnimation,int> result;
	bool found;
}

uint32 CAnimation::GetAnimationEvents() {}

MAreal CAnimation::GetSlotBlendValue(uint32 slot, float fStepFraction) {
	size_t i;
	size_t i;
}

void CAnimation::SetSlotBlendValue(uint32 slot, MAreal blend) {
	size_t i;
	array<float,4> *this;
	size_t i;
	size_t i;
}

void CAnimation::~CAnimation(int __in_chrg) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void CAnimClipsManager::~CAnimClipsManager(int __in_chrg) {}

CAutoPtr<IChunkDataModule,int> CAnimClipsManager::CreateModule() {
	creator_function_return_type p;
	CAutoPtr<CAnimClipsModule,int> *this;
	CAutoPtr<CAnimClipsModule,int> &rcpToCopy;
	CAutoPtr<CAnimClipsModule,int> &from;
}

void CAnimClipsManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule) {
	int32 i;
	CAutoPtr<IChunkDataModule,int> &rhs;
	CAutoPtr<CAnimClipsModule,int> *this;
	CAutoPtr<IChunkDataModule,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IChunkDataModule,int> &r;
}

bool CAnimClipsManager::ValidateRelease(uint16 uiBlockID) {
	int32 i;
	CAutoPtr<CAnimClipsModule,int> *this;
}

uint16_t CAnimClipsManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority) {}

void CAnimClipsManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {}

void CAnimClipsManager::NowUnregisteringData(uint16_t entryID) {}

void CAnimClipsManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {}

void CAnimClipsManager::RegistrationCompleted(uint16_t entryID, ESpoolPriority priority) {
	int32 i;
}

void CAnimClipsManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {}

void CAnimClipsManager::ResetPreferredCycle() {}

void CAnimIndexManager::~CAnimIndexManager(int __in_chrg) {
	IChunkDataManager *this;
	IInterface *this;
}

bool CAnimIndexManager::AreYouDoneYet() {}

uint32 CAnimIndexManager::GetChunkID() {}

CAnimClipsModule* CAnimClipsModule::CAnimClipsModule() {
	IChunkDataModule *this;
}

void CAnimClipsModule::~CAnimClipsModule(int __in_chrg) {
	size_t size;
	IChunkDataModule *this;
	int __in_chrg;
	int __in_chrg;
	SDataModule *this;
}

void CAnimClipsModule::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	int iSize;
	void *p_vData;
	t_AnimationFileHeader *data_buffer;
	int iBufferSize;
	uint8 *pClipMem;
}

bool CAnimClipsModule::ClipExists(Id &id) {}

CAnimIndexManager* CAnimIndexManager::CAnimIndexManager() {
	IChunkDataManager *this;
	IInterface *this;
}

CAutoPtr<IChunkDataModule,int> CAnimIndexManager::CreateModule() {}

void CAnimIndexManager::DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule) {}

void CAnimIndexManager::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {}

void CAnimIndexManager::UnRegisterData() {}

bool CAnimIndexManager::LoadAnimationIndex(void *p_vData) {
	short int sNumAnims;
	int i;
	uint32 *p_uiHack;
}

void CAnimIndexManager::RegisterClipWithIndex(CAnimClip *p_clip) {
	int i;
}

void CAnimIndexManager::UnRegisterClipWithIndex(CAnimClip *p_clip) {
	int i;
}

CAnimClipIndex* CAnimIndexManager::GetClipIndexEntry(Id &id) {
	int first;
	int last;
	int mid;
}

void CMatrixPalette::Clear() {
	uint32 i;
	MAq *this;
	MAv4 *this;
}

void CMatrixPalette::blend(CMatrixPalette &other, MAreal by, MAreal *p_fBlendAlphaArray) {
	CJointState *otherJoint;
	CJointState *joint;
	MAq *this;
}

CMatrixPalette& CMatrixPalette::operator=(CMatrixPalette &otherPalette) {
	CJointState *otherJoint;
	CJointState *joint;
	uint32 i;
	uint32 i;
	MAq *this;
}

void CMatrixPalette::~CMatrixPalette(int __in_chrg) {}

CSkeleton* CSkeleton::CSkeleton() {
	IBufferedData *this;
	IInterface *this;
}

void CSkeleton::~CSkeleton(int __in_chrg) {
	SHamsterDelete d;
	IBufferedData *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

uint32 CSkeleton::BufferSize() {
	uint32 sizeOfBuffer;
	uint32 nBones;
}

uint32 CSkeleton::GetSkeletonBoneIndex(uint32 joint_name) {
	uint32 iBone;
	CSkeleton *this;
}

CPropLocator* CPropLocator::CPropLocator() {}

void CPropLocator::~CPropLocator(int __in_chrg) {}

CPropLocatorManager* CPropLocatorManager::CPropLocatorManager() {
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
}

void CPropLocatorManager::~CPropLocatorManager(int __in_chrg) {
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> *this;
	size_t size;
}

CAutoPtr<const CPropLocator,int> CPropLocatorManager::GetPropLocator(uint32 PropLocatorID) {
	CAutoPtr<CPropLocator,int> *it_iPropLocator;
	CAutoPtr<CPropLocator,int> *this;
	CAutoPtr<CPropLocator,int> &rcpToCopy;
	CAutoPtr<CPropLocator,int> &from;
}

uint32 CSkeletonManager::Count() {}

CSkeletonMacro* CSkeletonManager::GetSkeletonMacro(uint32 index) {
	CSkeletonManager *this;
}

CSkeletonManager* CSkeletonManager::CSkeletonManager(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void CSkeletonManager::Initialise() {}

CAutoPtr<const CSkeleton,int> CSkeletonManager::GetSkeleton(uint32 skeletonIndex) {
	CSkeletonManager *this;
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t index;
}

uint32 CSkeletonManager::GetSkeletonIndex(CAutoPtr<const CSkeleton,int> skeletonPtr) {
	uint32 result;
	CAutoPtr<CSkeleton,int> *skpti;
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CSkeletonManager::UnRegisterData() {
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CAnimationState::Initialise(MAreal Duration, MAreal BlendDuration) {}

void CAnimationState::SkipBlendIn() {}

MAreal CAnimationState::GetTimeAlpha() {}

MAreal CAnimationState::GetPreviousTimeAlpha() {}

MAreal CAnimationState::GetBlendAlpha() {}

MAreal CAnimationState::GetPreviousBlendAlpha() {}

MAreal CAnimationState::GetInterpolatedBlendAlpha(MAreal stepFraction) {}

void CAnimationState::SetTimeAlpha(MAreal newAlpha, bool splat) {}

MAreal CAnimationState::GetDuration() {}

bool CAnimationState::IsPlaying() {}

bool CAnimationState::IsEnded() {
	bool result;
}

bool CAnimationState::IsRepeating() {}

bool CAnimationState::IsPlayingBackward() {}

bool CAnimationState::IsBlending() {}

bool CAnimationState::IsInputDriven() {}

void CAnimationState::SingleShotThisAnimation() {}

void CAnimationState::RepeatThisAnimation() {}

void CAnimationState::UpdateAnimationState(MAreal stepTime) {}

void CAnimationState::UpdateBlendingState() {}

void CAnimationState::SetBlendInTime(MAreal BlendInTime) {}

MAreal CAnimationState::GetBlendInTime() {}

void CAnimationState::SetBlendOutTime(MAreal BlendOutTime) {}

MAreal CAnimationState::GetBlendOutTime() {}

void CAnimationState::PlayBackwards() {}

void CAnimationState::PlayForwards() {}

void CAnimationState::MakeThisAnimationInputDriven() {}

void CAnimationState::MakeThisAnimationTimeDriven() {}

void CAnimationState::MakeBlendInputDriven(MAreal blendAlpha, bool splat) {}

void CAnimationState::MakeBlendTimeDriven() {}

bool CAnimationState::IsBlendInputDriven() {}

void CAnimationState::SetPlaybackSpeed(MAreal multiplier) {}

MAreal CAnimationState::GetPlaybackSpeed() {}

void CAnimationState::StopAnimation() {}

bool CAnimationState::IsAnimationStopped() {}

void CAnimationState::StartBlendingOut() {}

bool CAnimationState::IsBlendingOut() {}

bool CAnimationState::IsBlendingIn() {}

void CBoneJointMap::Initialise() {}

uint32 CBoneJointMap::GetBoneJointLink(uint32 iBone) {
	uint32 jointMap;
	uint32 iJoint;
}

bool CBoneJointMap::IsBoneAnimated(uint32 iBone) {}

void CBoneJointMap::SetBoneJointLink(uint32 iBone) {}

void CBoneJointMap::Set(uint32 uiMap) {}

void CKeyFrameSubAnimationImpl::CalculateJointState(CJointState *FinalJointStates, CAutoPtr<const CSkeleton,int> underlyingSkeleton, CAutoPtr<const SubAnimation,int> thisSubAnimation, t_AnimationOp op, MAreal blendCoefficent, MAreal stepFraction, CBoneJointMap *JointToBoneMap, uint32 additionalClipCount, CAdditionalClip *additionalClips) {
	CAdditionalClip *additionalClips;
	CAnimClip *animationclip;
}

void CKeyFrameSubAnimationImpl::Step(CAutoPtr<SubAnimation,int> thisSubAnimation, MAreal stepTime, uint32 additionalClipCount, CAdditionalClip *additionalClip) {
	CAutoPtr<CAnimationState,int> thisAnimationState;
	uint32 iClip;
	MAreal stepTime;
}

void InitialiseSubAnimationFactory() {}

CAutoPtr<SubAnimation,int> CreateSubAnimation(CAnimClipIndex *p_ClipIndex, MAreal BlendInTime, MAreal BlendOutTime, CAutoPtr<SubAnimation,int> NextSubAnimation, CAutoPtr<const CSkeleton,int> UnderlyingSkeleton, MAreal BlendBy, CAnimClip *PairAnimation, bool bIgnoreMacros, bool bUseNewInit, t_AnimationOp op) {
	CAnimClip *p_Clip;
	creator_function_return_type p;
}

void RemoveSubAnimation(CAutoPtr<SubAnimation,int> &subAnimation) {
	CAutoPtr<SubAnimation,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<SubAnimation,int> &r;
}

void DeleteSubAnimationFactory() {}

SubAnimation* SubAnimation::SubAnimation() {}

void SubAnimation::Initialise(CAnimClipIndex *p_clipIndex, CAutoPtr<const CSkeleton,int> UnderlyingSkeleton, t_AnimationOp op) {
	CAnimationState *this;
	CAnimationState *this;
	CAnimationState *this;
}

CAdditionalClip* SubAnimation::AddClip(CAnimClipIndex *p_clipIndex) {
	CAnimClip *aClip;
	CAdditionalClip *this;
	CAnimClip *clip;
}

int32 SubAnimation::GetAdditionalClipCount() {}

CAdditionalClip* SubAnimation::GetAdditionalClip(int32 index) {}

CAdditionalClip* SubAnimation::GetAdditionalClip(int32 index) {}

CAdditionalClip* SubAnimation::GetAdditionalClipPtr() {}

MAreal SubAnimation::GetPlaybackSpeedRatio(uint32 index) {
	CAdditionalClip *this;
}

void SubAnimation::BlendPlaybackSpeed(uint32 index) {
	CAdditionalClip *this;
	SubAnimation *this;
	uint32 index;
	CAdditionalClip *this;
	CAnimationState *this;
}

t_SubAnimationType SubAnimation::GetSubAnimationType() {}

CAnimClip* SubAnimation::GetClip() {}

t_AnimationOp SubAnimation::GetSubAnimationOp() {}

CAutoPtr<CAnimationState,int> SubAnimation::GetAnimationState() {}

CAutoPtr<const CAnimationState,int> SubAnimation::GetAnimationState() {}

MAreal SubAnimation::GetBlendInTime() {}

void SubAnimation::SetBlendInTime(MAreal bt) {}

MAreal SubAnimation::GetBlendOutTime() {}

void SubAnimation::SetBlendOutTime(MAreal bt) {}

int32 SubAnimation::GetPreferredSlot() {}

void SubAnimation::SetPreferredSlot(int32 slot) {}

void SubAnimation::SetNextSubAnimation(CAutoPtr<SubAnimation,int> nextSubAnimation) {}

CBoneJointMap* SubAnimation::GetBoneJointMap() {}

CAutoPtr<SubAnimation,int> SubAnimation::GetNextSubAnimation() {}

void SubAnimation::Delete() {
	uint32 i;
}

void SubAnimation::~SubAnimation(int __in_chrg) {
	uint32 i;
	CAdditionalClip *this;
}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

CAutoPtr<IChunkDataModule,int> IChunkDataReceiverTemplate<IChunkDataModule>::CreateModule() {}

void IChunkDataReceiverTemplate<IChunkDataModule>::DeleteModule() {}

creator_function_return_type hamster::CHamsterObjectCreator<CBinaryKeyFrameAnimationLoader, CBinaryKeyFrameAnimationLoader>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CAnimClipsManager, CAnimClipsManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CAnimClipsModule, CAnimClipsModule>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CAnimIndexManager, CAnimIndexManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSkeleton, CSkeleton>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CPropLocator, CPropLocator>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CPropLocatorManager, CPropLocatorManager>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSkeletonManager, CSkeletonManager>::Create() {}

MAq AnimLib::nLerp(MAq &lhs, MAq &rhs, MAreal by) {
	MAq result;
	MAreal normR;
	MAreal result;
	MAreal dummy;
	MAreal t;
	MAreal dummy;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal s;
	MAreal s;
	MAreal dummy;
}

void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer) {
	ECageType eCage;
	IChunkDataModule *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<CPropLocatorManager>(CPropLocatorManager *pPointer) {
	ECageType eCage;
	CPropLocatorManager *ptr;
	ECageType eCage;
}

FDeleteFactoryObject hamster::FDeleteFactoryObject for_each<hamster::CAutoPtr<CPropLocator, int> *, hamster::FDeleteFactoryObject>(CAutoPtr<CPropLocator,int> *__first, CAutoPtr<CPropLocator,int> *__last, FDeleteFactoryObject __f) {
	CAutoPtr<CPropLocator,int> &ref;
	CAutoPtr<CPropLocator,int> &rpiObject;
	CAutoPtr<CPropLocator,int> &r;
	CPropLocator *pPointer;
	ECageType eCage;
	CPropLocator *ptr;
	ECageType eCage;
	CPropLocator *this;
	CPropLocator *this;
}

FDeleteFactoryObject hamster::FDeleteFactoryObject for_each<hamster::CAutoPtr<CSkeleton, int> *, hamster::FDeleteFactoryObject>(CAutoPtr<CSkeleton,int> *__first, CAutoPtr<CSkeleton,int> *__last, FDeleteFactoryObject __f) {
	CAutoPtr<CSkeleton,int> &ref;
	CAutoPtr<CSkeleton,int> &rpiObject;
	CAutoPtr<CSkeleton,int> &r;
	CSkeleton *pPointer;
	ECageType eCage;
	CSkeleton *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Animation_source_animation.cppsKaaaa() {}
