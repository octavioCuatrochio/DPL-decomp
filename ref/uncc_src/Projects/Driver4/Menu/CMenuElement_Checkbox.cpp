// STATUS: NOT STARTED

#include "CMenuElement_Checkbox.h"

__vtbl_ptr_type CMenuElement_Checkbox virtual table[31] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Checkbox::~CMenuElement_Checkbox,
		/* .__delta2 = */ -16032
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Checkbox::Draw,
		/* .__delta2 = */ -16448
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Checkbox::Serialise,
		/* .__delta2 = */ -15944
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
		/* .__pfn = */ &CMenuElement_Checkbox::Reset,
		/* .__delta2 = */ -15800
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
		/* .__pfn = */ &CMenuElement_Checkbox::SetPosition,
		/* .__delta2 = */ -15832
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

void CMenuElement_Checkbox::Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID) {
	SSpriteInstance SpriteInst;
	Sprite spr;
	unsigned int values[4];
	int32 *pValues;
	unsigned int containerId;
	unsigned int containerId;
}

void CMenuElement_Checkbox::~CMenuElement_Checkbox(int __in_chrg) {
	CMenuElement_Base *this;
	int __in_chrg;
}

void CMenuElement_Checkbox::Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner) {}

void CMenuElement_Checkbox::SetPosition(MAreal xPos, MAreal yPos) {}

void CMenuElement_Checkbox::Reset(bool bSkipActivateStage) {}
