// STATUS: NOT STARTED

#include "LifeProgression.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb12704;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SLifeEventWait {
	CAutoPtr<CLifeEventList,int> m_ID;
	MAreal m_distance;
};

typedef fixed_list<SLifeEventWait,32,ri::fuz_container_failure_policy> TSpooledWaitingList;

struct fixed_node<SLifeEventWait,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	SLifeEventWait value;
};

struct fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[128];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SLifeEventWait& get_node_value(/* parameters unknown */);
	static SLifeEventWait& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<SLifeEventWait,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<SLifeEventWait,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<SLifeEventWait,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<SLifeEventWait,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SLifeEventWait& front();
	SLifeEventWait& front();
	SLifeEventWait& back();
	SLifeEventWait& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<SLifeEventWait,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct SHamsterObject_InCage<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList,ECageType_LifeProgressionEvent> {
	SHamsterObject_InCage<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList,ECageType_LifeProgressionEvent>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList>,hamster::SHamsterObject_InCage<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList,ECageType_LifeProgressionEvent> > : SHamsterObject_InCage<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList,ECageType_LifeProgressionEvent> {
};

struct CHamsterObject<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList,ECageType_LifeProgressionEvent> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList>,hamster::SHamsterObject_InCage<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList,ECageType_LifeProgressionEvent> > {
};

struct CFactory<CLifeEventList,EFactoryType_LifeProgressionEvent,ECageType_LifeProgressionEvent> : CHamsterObject<CLifeEventList,hamster::EFactoryType,EFactoryType_LifeProgressionEvent,CLifeEventList,ECageType_LifeProgressionEvent> {
};

struct fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SLifeEventWait& operator*();
	SLifeEventWait* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SLifeEventWait& operator*();
	SLifeEventWait* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

static CLifeProgression *g_lifeProgressionPtr = NULL;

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

TSpooledWaitingList m_spoolWaitingList;
CFactory<CLifeEventList,EFactoryType_LifeProgressionEvent,ECageType_LifeProgressionEvent> factory_lifeProgressionEvent;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void life_progression::RequestLifeEvent(MAv4 position, SpooledEntryID ID, bool floating) {
	MAv2 pos;
	MAv2 result;
}

void life_progression::UnrequestLifeEvent(MAv4 position, SpooledEntryID ID, bool floating) {
	MAv2 pos;
	MAv2 result;
}

void CLifeEventList::DisplayMarkedEvents() {
	int status;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CLifeEventList *pToCopy;
	CLifeEventList *from;
	CLifeEventList *p;
	CLifeEventList *from;
	CLifeEventList *pToCopy;
	CLifeEventList *from;
	CLifeEventList *p;
	CLifeEventList *from;
	CLifeEventList *pToCopy;
	CLifeEventList *from;
	CLifeEventList *p;
	CLifeEventList *from;
	SMapItem item;
	int eventType;
}

void CLifeEventList::DisableSpooling(bool _network) {
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CLifeEventList *pToCopy;
	CLifeEventList *from;
	CLifeEventList *p;
	CLifeEventList *from;
}

void CLifeEventList::EnableSpooling() {
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CLifeEventList *pToCopy;
	CLifeEventList *from;
	CLifeEventList *p;
	CLifeEventList *from;
	CLifeEventList *pToCopy;
	CLifeEventList *from;
	CLifeEventList *p;
	CLifeEventList *from;
}

void CLifeEventList::EndAllSubEvents(int ignoreID) {
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventData,int> pData;
}

UTF16* CLifeEventList::GetLifeEventDescription() {
	RI_HTEXT textHandle;
}

void CLifeEventList::Shutdown() {
	CAutoPtr<CLifeEventList,int> *this;
	SHamsterDelete d;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<CLifeEventList,int> &r;
}

void CLifeProgression::Initialise() {
	SProgressionData *pData;
	uint i;
	creator_function_return_type p;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	uint128_t t1;
	uint128_t t2;
	SLifeEventData *pLifeData;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> &val;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> &from;
}

void CLifeProgression::Reset() {
	CAutoPtr<CLifeEventList,int> *itCurrent;
	CAutoPtr<CLifeEventList,int> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t size;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<CLifeEventList,int> &r;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<CLifeEventList,int> &r;
	size_t size;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	size_t size;
}

void CLifeProgression::AddLifeEventData(int eID, int parentID, char *filename, LocalisedString *eventName, char *fmvName, MAv4ref rPosition, int eventType, int displayOption, int iconType) {
	int displayOption;
	SLifeEventData *pMissionData;
	CAutoPtr<CLifeEventList,int> pData;
	uint outEventType;
	uint i;
	creator_function_return_type p;
	SLifeEventData *pLifeData;
	int type;
	char *file;
	LocalisedString *eventName;
	char *fmvName;
	int displayOption;
	int iconType;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	SLifeEventData *pLifeData;
	uint type;
	char *inFilename;
	LocalisedString *eventName;
	char *fmvName;
	int display;
	int iconType;
	CAutoPtr<CLifeEventList,int> pFoundEvent;
	creator_function_return_type p;
	int iconType;
	int displayOption;
	char *fmvName;
	LocalisedString *eventName;
	char *file;
	int type;
	SLifeEventData *pLifeData;
	TLifeEventPointer pNext;
	SLifeEventData *pLifeData;
	uint type;
	char *inFilename;
	LocalisedString *eventName;
	char *fmvName;
	int display;
	int iconType;
	CAutoPtr<CLifeEventList,int> pFoundEvent;
	creator_function_return_type p;
	int iconType;
	int displayOption;
	char *fmvName;
	LocalisedString *eventName;
	char *file;
	int type;
	SLifeEventData *pLifeData;
	TLifeEventPointer pNext;
}

bool CLifeProgression::SetLifeEventStatus(int eID, int eStatus, bool fromStatusControl) {
	CAutoPtr<CLifeEventList,int> pLE;
	uint type;
	bool bChangedState;
	int oldStatus;
	int status;
	char c[256];
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t index;
	size_t size;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
}

bool CLifeProgression::FindLifeEvent(int eID, CAutoPtr<CLifeEventList,int> &pData, uint &eventType) {
	CAutoPtr<CLifeEventList,int> pLE;
	CAutoPtr<CLifeEventList,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> *this;
	int eID;
	CAutoPtr<CLifeEventList,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> *this;
	int eID;
}

void CLifeProgression::StoreSoftSaveData(CAutoPtr<CLifeEventList,int> pLifeEvent) {
	CAutoPtr<ILifeInstance_Character,int> inst;
	int i;
}

UTF16* CLifeProgression::GetActiveMissionDescription() {
	UTF16 *pTitle;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	UTF16 *string;
	unsigned int len;
}

bool CLifeProgression::PlayingLifeEvent(EMS_MissionID event) {
	CAutoPtr<CLifeEventList,int> pEvent;
	uint eventType;
	bool playing;
}

void CLifeProgression::EnableIncidentalSpooling() {
	CAutoPtr<CLifeEventList,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
}

void CLifeProgression::DisableIncidentalSpooling(bool killAll) {
	CAutoPtr<CLifeEventList,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,40,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
}

void CLifeProgression::SaveWeapons() {
	CAutoPtr<IPlayerDriverBehaviour,int> pDB;
	CAutoPtr<CCharacterWeapons,int> gb;
	int i;
	CAutoPtr<IWeapon,int> pW;
}

void CLifeProgression::AutoSave() {
	bool dontcare;
	uint i;
}

bool CLifeProgression::CheckLogicStop(int eID) {
	bool found;
	CAutoPtr<CLifeEventList,int> pData;
	uint outEventType;
	CAutoPtr<CLifeEventList,int> *itCurrent;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> *remove;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
}

bool CLifeProgression::InformLogicStopped(int eID) {
	bool found;
	CAutoPtr<CLifeEventList,int> pData;
	uint outEventType;
	CAutoPtr<CLifeEventList,int> *itCurrent;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeEventList,int> *remove;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	CLifeProgression *this;
}

bool CLifeProgression::SafeToSpool(CAutoPtr<CLifeEventList,int> pEvent) {
	MAv4 playerPos;
	MAv4 missionPos;
	MAreal result;
	MAreal extraRadius;
	MAreal spoolRadius;
}

void CLifeProgression::AddToSpoolWaiting(CAutoPtr<CLifeEventList,int> ID, MAreal distance) {
	SLifeEventWait wait;
	MAreal extraRadius;
	MAreal spoolRadius;
	fixed_node<SLifeEventWait,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<SLifeEventWait,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<SLifeEventWait,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void CLifeProgression::RemoveFromSpoolWaiting(CAutoPtr<CLifeEventList,int> ID) {
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

bool CLifeProgression::InSpoolWaiting(CAutoPtr<CLifeEventList,int> ID) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
}

void CLifeProgression::StepSpoolWaiting() {
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	MAv4 playerPos;
	fixed_list_iterator<fuz::fixed_node_allocator<SLifeEventWait,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_node_pointers *ptrs;
	MAreal result;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

CAutoPtr<CLifeEventList,int>* hamster::CAutoPtr<CLifeEventList, int> * find<hamster::CAutoPtr<CLifeEventList, int> *, hamster::CAutoPtr<CLifeEventList, int> >(CAutoPtr<CLifeEventList,int> *__first, CAutoPtr<CLifeEventList,int> *__last, CAutoPtr<CLifeEventList,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<CLifeEventList,int> &lhs;
	CAutoPtr<CLifeEventList,int> &rhs;
	CAutoPtr<CLifeEventList,int> &lhs;
	CAutoPtr<CLifeEventList,int> &rhs;
	CAutoPtr<CLifeEventList,int> &lhs;
	CAutoPtr<CLifeEventList,int> &rhs;
	CAutoPtr<CLifeEventList,int> &lhs;
	CAutoPtr<CLifeEventList,int> &rhs;
	CAutoPtr<CLifeEventList,int> &lhs;
	CAutoPtr<CLifeEventList,int> &rhs;
	CAutoPtr<CLifeEventList,int> &lhs;
	CAutoPtr<CLifeEventList,int> &rhs;
	CAutoPtr<CLifeEventList,int> &lhs;
	CAutoPtr<CLifeEventList,int> &rhs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

void PlayPreviewMovie(char *movieName) {
	char c[256];
}

CLifeProgression& GetLifeProgression() {}

CLifeProgression* CLifeProgression::CreateProgressionObject() {}

void CLifeProgression::DeleteProgressionObject() {}

void CLifeEventList::Initialise(SLifeEventData *pLifeData, int type, char *file, LocalisedString *eventName, char *fmvName, MAv4ref position, int displayOption, int iconType) {
	int iconType;
	CAutoPtr<CLifeEventList,int> *this;
}

void CLifeEventList::AddLifeEvent(SLifeEventData *pLifeData, uint type, char *inFilename, LocalisedString *eventName, char *fmvName, MAv4ref pos, int display, int iconType) {
	int iconType;
	CAutoPtr<CLifeEventList,int> pFoundEvent;
	creator_function_return_type p;
	SLifeEventData *pLifeData;
	int type;
	char *file;
	LocalisedString *eventName;
	char *fmvName;
	int displayOption;
	int iconType;
	CAutoPtr<CLifeEventList,int> *this;
	TLifeEventPointer pNext;
}

bool CLifeEventList::GetLifeEvent(int eID, CAutoPtr<CLifeEventList,int> &data) {
	bool found;
	CAutoPtr<CLifeEventList,int> *this;
	CLifeEventList *rhs;
	CLifeEventList *from;
	CLifeEventList *p;
	CLifeEventList *from;
	CAutoPtr<CLifeEventList,int> *this;
	CAutoPtr<CLifeEventList,int> *this;
}

EMS_MissionID CLifeEventList::GetID() {}

int CLifeEventList::GetStatus() {}

void CLifeEventList::SetStatus(int status) {}

MAv4ref CLifeEventList::GetPosition() {}

char* CLifeEventList::GetFilename() {}

char* CLifeEventList::GetLifeEventName() {}

char* CLifeEventList::GetFMVPreviewName() {}

bool CLifeEventList::HasPreviewPlayed() {}

void CLifeEventList::SetPreviewPlayedStatus(bool status) {}

int CLifeEventList::GetEventType() {}

int CLifeEventList::GetIconType() {}

bool CLifeEventList::DisplayOnMap() {}

bool CLifeEventList::PlayPreviewFMVOnStart() {}

bool CLifeEventList::AutoSave() {}

bool CLifeEventList::IsFloating() {}

bool CLifeEventList::IsDummy() {}

void CLifeEventList::SetRestartPosition(MAm4ref position) {}

CLifeProgression* CLifeProgression::CLifeProgression() {
	CAutoPtr<CLifeEventList,int> *this;
}

void CLifeProgression::ClearProgressionData() {
	unsigned int i;
}

int CLifeProgression::GetLifeEventStatus(int eID) {
	uint i;
}

int CLifeProgression::GetLifeEventType(int eID) {
	CAutoPtr<CLifeEventList,int> pLE;
	uint type;
}

bool CLifeProgression::LifeEventVisible(int eID) {
	CAutoPtr<CLifeEventList,int> pLE;
	uint type;
	bool visible;
}

void CLifeProgression::SetupOverheadMapInfo() {
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CLifeProgression::ShutdownLifeEventSpooling(uint activatedEventType) {}

void CLifeProgression::ActivateLifeEventSpooling(uint activatedEventType) {}

void CLifeProgression::ApplySoftSaveData() {
	int i;
}

bool CLifeProgression::HaveMissionPreview(EMS_MissionID ID) {
	CAutoPtr<CLifeEventList,int> pLE;
	uint eventType;
}

void CLifeProgression::PlayMissionPreview(EMS_MissionID ID, bool checkPlayedFlag) {
	CAutoPtr<CLifeEventList,int> pLE;
	uint eventType;
	char c[256];
}

bool CLifeProgression::HaveActiveMissionPreview() {
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CLifeProgression::PlayActiveMissionPreview() {
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	char c[256];
}

char* CLifeProgression::GetLifeEventFilename(EMS_MissionID ID) {
	CAutoPtr<CLifeEventList,int> pLE;
	uint eventType;
}

int CLifeProgression::GetActiveLifeEventID() {
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
}

bool CLifeProgression::PlayingPlotOrMiniLifeEvent() {}

void CLifeProgression::SetLifeEventRestartPoint(EMS_MissionID event, MAm4ref position) {
	CAutoPtr<CLifeEventList,int> pEvent;
	uint eventType;
	MAm4ref position;
}

void CLifeProgression::EnableSpooling(CAutoPtr<CLifeEventList,int> pEvent) {}

void CLifeProgression::OverrideCompletedEvents() {
	int numCompleted;
	int i;
	uint16 completedMission;
	bool found;
	uint event;
}

bool CLifeProgression::IsWaitingForLogicStop(CAutoPtr<CLifeEventList,int> pEvent) {
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeEventList,int>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
}

bool CLifeProgression::WaitingToLogicStop() {}

void CLifeProgression::RemoveLifeEventFromSpooling(SpooledEntryID ID) {
	CAutoPtr<CLifeEventList,int> pEvent;
	uint eventType;
}

MAreal CLifeProgression::CalculateSafeSpoolDistance(CAutoPtr<CLifeEventList,int> pEvent) {
	MAreal spoolRadius;
	MAreal extraRadius;
}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<CLifeEventList>(CLifeEventList *pPointer) {
	ECageType eCage;
	CLifeEventList *ptr;
	ECageType eCage;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeEventList, CLifeEventList, 41>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void CLifeProgression::~CLifeProgression(int __in_chrg) {
	size_t size;
	size_t size;
	size_t size;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_LifeProgression.cppsAaaaa() {}
