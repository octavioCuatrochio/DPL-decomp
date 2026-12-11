// STATUS: NOT STARTED

#include "SpoolLoader.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11472;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& operator*();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<unsigned short, hamster::CAutoPtr<IChunkBuffer, int> >, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >& operator*();
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<unsigned short, unsigned short>, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const short unsigned int,short unsigned int>& operator*();
	pair<const short unsigned int,short unsigned int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	bool second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	bool second;
};

char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
__wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];

__vtbl_ptr_type SpoolLoader::IChunkDataModule virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolLoader::RegisterData,
		/* .__delta2 = */ 11288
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
		/* .__pfn = */ &SpoolLoader::UnRegisterData,
		/* .__delta2 = */ 11344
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
		/* .__pfn = */ &SpoolLoader::~SpoolLoader,
		/* .__delta2 = */ 4320
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type SpoolLoader virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolLoader::~SpoolLoader,
		/* .__delta2 = */ 4320
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolLoader::CreateModule,
		/* .__delta2 = */ 11264
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &SpoolLoader::DeleteModule,
		/* .__delta2 = */ 11280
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

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

SpoolLoader* SpoolLoader::SpoolLoader(int __in_chrg) {
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void SpoolLoader::~SpoolLoader(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
	IChunkDataReceiverTemplate<IChunkDataModule> *this;
	IChunkDataManager *this;
	IInterface *this;
}

void SpoolLoader::Initialise(char *filename, SpooledPackageType package) {
	size_t numChunks;
	size_t ssic_chunker_index;
	SpoolLoader *pToCopy;
	SpoolLoader *from;
	SpoolLoader *p;
	IChunkDataManager *from;
	size_t loop;
}

void SpoolLoader::InitialiseBuffers() {
	size_t i;
	size_t i;
	size_t slot;
	size_t i;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
}

void SpoolLoader::Step() {
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t size;
	CAutoPtr<IChunkBuffer,int> *buffer;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkBuffer,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<IChunkBuffer,int> &r;
	size_t size;
	SHamsterDelete d;
}

CAutoPtr<IChunkBuffer,int> SpoolLoader::GetSpoolSwapBuffer(SpooledEntryID pendingLoadEntryID) {
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ref;
	SpooledEntryID beingReleasedEntryID;
	fixed_list_node_pointers *ptrs;
}

CAutoPtr<IChunkBuffer,int> SpoolLoader::GetNominatedSwapBuffer(uint16_t entryID, uint16_t beingReleasedEntryID, uint8_t slot_type) {
	bool ref_error;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > buffer;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > replace;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ref;
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void SpoolLoader::RemoveAnySwapBufferLock(SpooledEntryID pendingLoadEntryID) {
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

bool SpoolLoader::ReleaseSwapBuffer(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID pendingLoadEntryID, SpooledEntryID pendingReplaceEntryID) {
	bool final_release;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ref;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

void SpoolLoader::UpdateAllocatedSpoolBuffer(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID entryID) {
	SpooledEntryID oldEntryID;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

void SpoolLoader::RegistrationCompleted(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID entryID) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

int SpoolLoader::ReleaseBuffer(SpooledEntryID entryID) {
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

void SpoolLoader::ReleaseAllEntities() {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > allocated;
	fixed_list_node_pointers *ptrs;
}

bool SpoolLoader::ReleasePending() {
	bool all_done;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > buffer;
	SpooledEntryID entryID;
	size_t slotType;
	fixed_list_node_pointers *ptrs;
	SpoolLoader *this;
	SpooledEntryID entryID;
	size_t i;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void IChunkDataManager::ModuleActive() {}

void IChunkDataManager::ModuleInactive() {}

void IChunkDataModule::RegisterData() {}

void IChunkDataModule::~IChunkDataModule(int __in_chrg) {
	SDataModule *this;
}

void SpoolLoader::Release() {}

bool SpoolLoader::DoneYet() {}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,short unsigned int> &val) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_list_node_pointers *at_prev;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,short unsigned int> &from;
	void *place;
	pair<const short unsigned int,short unsigned int> &val;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
}

void SpoolLoader::StartLoading(SpooledEntryID entryID, CAutoPtr<IChunkBuffer,int> buffer, ESpoolPriority priority, float ttn) {}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

SpooledEntryID& fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::operator[](SpooledEntryID &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	SpooledEntryID &__a;
	fixed_list<pair<const short unsigned int,short unsigned int>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const short unsigned int,short unsigned int>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

CAutoPtr<IChunkBuffer,int>& fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::operator[](SpooledEntryID &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	SpooledEntryID &__a;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range(SpooledEntryID &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	SpooledEntryID &__y;
	SpooledEntryID &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void SpoolLoader::CheckNoOtherSwapInInProgress(SpooledEntryID entryID, SpooledEntryID beingReleasedEntryID) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > replace;
}

CAutoPtr<IChunkBuffer,int> SpoolLoader::GetFreshBuffer(SpooledEntryID pendingLoadEntryID, uint8_t slot_type) {
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
}

bool SpoolLoader::GetSwapBufferLock(SpooledEntryID pendingLoadEntryID) {
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

SpooledEntryID SpoolLoader::GetSwapBufferNominatedEntryID(SpooledEntryID pendingLoadEntryID) {
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

void SpoolLoader::ReleaseFreshBuffer(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID entryID) {
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
}

bool SpoolLoader::IsSwapReferenced(SpooledEntryID pendingLoadEntryID) {
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

bool SpoolLoader::IsUnregistering(SpooledEntryID pendingLoadEntryID) {
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

bool SpoolLoader::IsSlotUnregistering(SpooledEntryID unloadingEntryID) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > rep;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::insert(pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &val) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
	fixed_list<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,ri::fuz_container_failure_policy> *this;
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &val;
	fixed_list_node_pointers *at_prev;
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &val;
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &from;
	void *place;
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &val;
	fixed_node<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,fuz::fixed_list_node_pointers> *to;
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &from;
	void *place;
	pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> > &val;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> *this;
}

void SpoolLoader::SetChunkDataCoordinator(CAutoPtr<IChunkDataCoordinator,int> coordinator) {}

CAutoPtr<IChunkDataCoordinator,int> SpoolLoader::GetChunkDataCoordinator() {}

void SpoolLoader::TakeOverBufferRelease(CAutoPtr<IChunkBuffer,int> buffer, SpooledEntryID pendingReleaseEntryID) {}

bool SpoolLoader::IsValidEntryID(SpooledEntryID entryID) {
	size_t i;
}

bool SpoolLoader::IsReadyForRequests() {}

bool SpoolLoader::IsInitialised() {}

bool SpoolLoader::IsAllocatedBuffer(SpooledEntryID entryID) {
	fixed_map<short unsigned int,hamster::CAutoPtr<IChunkBuffer,int>,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,hamster::CAutoPtr<IChunkBuffer,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

size_t SpoolLoader::GetNumSlots(size_t slotType) {}

size_t SpoolLoader::GetNumAvailableSlots(size_t slotType) {
	fixed_vector<hamster::CAutoPtr<IChunkBuffer,int>,16,ri::fuz_container_failure_policy> *this;
}

float SpoolLoader::GetTTL(uint8_t num_loads, size_t slotType) {
	float size;
}

bool SpoolLoader::IsEntityLoading(SpooledEntryID entryID) {
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

bool SpoolLoader::IsEntityLoaded(SpooledEntryID entryID) {
	fixed_map<short unsigned int,short unsigned int,16,less<short unsigned int>,ri::fuz_container_failure_policy> *this;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

bool SpoolLoader::IsEntityPendingRelease(SpooledEntryID pendingReleaseEntryID) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const short unsigned int,short unsigned int>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > id;
}

CAutoPtr<IChunkDataModule,int> SpoolLoader::CreateModule() {}

void SpoolLoader::DeleteModule() {}

void SpoolLoader::RegisterData(CFileChunker *pFileChunker, uint32 nChunk) {
	uint8_t *data;
}

void SpoolLoader::UnRegisterData() {}

size_t SpoolLoader::GetChunkIndex(SpooledEntryID entryID) {
	size_t i;
}

uint8_t SpoolLoader::GetSlotType(SpooledEntryID entryID) {
	size_t i;
}

void void hamster::SHamsterDelete::operator()<IChunkBuffer>(IChunkBuffer *pPointer) {
	ECageType eCage;
	IChunkBuffer *ptr;
	ECageType eCage;
}

bool IChunkDataReceiverTemplate<IChunkDataModule>::AreYouDoneYet() {}

uint32 IChunkDataReceiverTemplate<IChunkDataModule>::GetChunkID() {
	CChunkDataReceiver *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Spooling_SpoolLoader.cppg7aaaa() {}
