// STATUS: NOT STARTED

#include "CMenuElement_Movie.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10791;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

__vtbl_ptr_type CMenuElement_Movie virtual table[31] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Movie::~CMenuElement_Movie,
		/* .__delta2 = */ -13344
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Movie::Draw,
		/* .__delta2 = */ -13624
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Movie::Serialise,
		/* .__delta2 = */ -13256
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::GetNewIndex,
		/* .__delta2 = */ -14312
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::GetMouseActions,
		/* .__delta2 = */ -14304
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::TurnOn,
		/* .__delta2 = */ -14296
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::TurnOff,
		/* .__delta2 = */ -14288
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::Disable,
		/* .__delta2 = */ -14280
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::Highlight,
		/* .__delta2 = */ -14272
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::GetHotspot,
		/* .__delta2 = */ -14264
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::CheckHotspot,
		/* .__delta2 = */ -14256
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::GetState,
		/* .__delta2 = */ -14248
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::ResetToOriginalState,
		/* .__delta2 = */ -14240
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::Reset,
		/* .__delta2 = */ -14232
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::ResetElementsScale,
		/* .__delta2 = */ -14224
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::SetPosition,
		/* .__delta2 = */ -14216
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::GetPosition,
		/* .__delta2 = */ -23360
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::IsRotatoryItem,
		/* .__delta2 = */ -14208
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::SetRotatoryItemDrawFlag,
		/* .__delta2 = */ -14200
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::GetRotatoryItemDrawFlag,
		/* .__delta2 = */ -14192
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::IsRotating,
		/* .__delta2 = */ -14184
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::StopRotating,
		/* .__delta2 = */ -14176
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::RotateProcess,
		/* .__delta2 = */ -14168
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::SetRotateData,
		/* .__delta2 = */ -14160
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::ButtonTextMonitoring,
		/* .__delta2 = */ -14152
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::ForceElementsWithinToDeactivateStage,
		/* .__delta2 = */ -14144
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::ListCtrlButtonPressed,
		/* .__delta2 = */ -14136
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::IsListbox,
		/* .__delta2 = */ -14128
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::IsListbox,
		/* .__delta2 = */ -14120
	},
	/* [30] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CMenuElement_Movie::Draw(CAutoPtr<IViewport,int> piViewport) {
	SMovieDetails movieDetails;
	SSpriteInstance inst;
	Sprite spr;
}

void CMenuElement_Movie::~CMenuElement_Movie(int __in_chrg) {
	CMenuElement_Base *this;
	int __in_chrg;
}

void CMenuElement_Movie::Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner) {}
