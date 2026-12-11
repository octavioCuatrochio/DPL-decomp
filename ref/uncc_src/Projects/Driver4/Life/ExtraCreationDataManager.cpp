// STATUS: NOT STARTED

#include "ExtraCreationDataManager.h"

struct buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,512> {
	type x[32];
};

struct CExtraCreationDataManager {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,512> m_buffer;
	void *m_pNext;
	
public:
	CExtraCreationDataManager& operator=();
	CExtraCreationDataManager();
	CExtraCreationDataManager();
	CExtraCreationDataManager* Initialise();
	void* GrabBuffer();
	void ReturnBuffer(void *pReturned);
private:
	void* end();
};

struct SHamsterObject_OnHeap<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager> {
	SHamsterObject_OnHeap<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager>,hamster::SHamsterObject_InCage<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager,ECageType_End> > : SHamsterObject_OnHeap<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager> {
};

struct CHamsterObject<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager>,hamster::SHamsterObject_InCage<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager,ECageType_End> > {
};

struct CSingleton<CExtraCreationDataManager,ESingletonType_ExtraCreationDataManager,ECageType_End> : CHamsterObject<CExtraCreationDataManager,hamster::ESingletonType,ESingletonType_ExtraCreationDataManager,CExtraCreationDataManager,ECageType_End> {
};

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

CSingleton<CExtraCreationDataManager,ESingletonType_ExtraCreationDataManager,ECageType_End> singleton_ecdm;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void* CExtraCreationDataManager::GrabBuffer() {
	void *pBuffer;
	Helper h;
	CExtraCreationDataManager *this;
	SLifeEventDebugging &r;
	short unsigned int utfBuffer[256];
	UTF16 *dest;
	SLifeEventDebugging *this;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

CExtraCreationDataManager* CExtraCreationDataManager::Initialise() {
	CExtraCreationDataManager *this;
}

void CExtraCreationDataManager::ReturnBuffer(void *pReturned) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CHamsterObjectCreator<CExtraCreationDataManager, CExtraCreationDataManager>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_ExtraCreationDataManager.cppywaaaa() {}
