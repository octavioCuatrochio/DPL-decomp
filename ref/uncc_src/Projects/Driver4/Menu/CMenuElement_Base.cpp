// STATUS: NOT STARTED

#include "CMenuElement_Base.h"

__vtbl_ptr_type CMenuElement_Base virtual table[31] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::~CMenuElement_Base,
		/* .__delta2 = */ -14360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::Draw,
		/* .__delta2 = */ -23440
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Base::Serialise,
		/* .__delta2 = */ -23432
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

void CMenuElement_Base::AllocateEffectsMemoryAndInit() {}

void CMenuElement_Base::~CMenuElement_Base(int __in_chrg) {}

void CMenuElement_Base::GetNewIndex() {}

void CMenuElement_Base::GetMouseActions() {}

void CMenuElement_Base::TurnOn() {}

void CMenuElement_Base::TurnOff() {}

void CMenuElement_Base::Disable() {}

void CMenuElement_Base::Highlight() {}

void CMenuElement_Base::GetHotspot() {}

bool CMenuElement_Base::CheckHotspot() {}

uint CMenuElement_Base::GetState() {}

void CMenuElement_Base::ResetToOriginalState(bool bResetRotatory, bool bSkipActivateStage) {}

void CMenuElement_Base::Reset(bool bSkipActivateStage) {}

void CMenuElement_Base::ResetElementsScale() {}

void CMenuElement_Base::SetPosition() {}

bool CMenuElement_Base::IsRotatoryItem() {}

void CMenuElement_Base::SetRotatoryItemDrawFlag() {}

bool CMenuElement_Base::GetRotatoryItemDrawFlag() {}

bool CMenuElement_Base::IsRotating() {}

void CMenuElement_Base::StopRotating() {}

void CMenuElement_Base::RotateProcess() {}

void CMenuElement_Base::SetRotateData() {}

void CMenuElement_Base::ButtonTextMonitoring() {}

void CMenuElement_Base::ForceElementsWithinToDeactivateStage() {}

void CMenuElement_Base::ListCtrlButtonPressed(EInputAction eAction) {}

bool CMenuElement_Base::IsListbox() {}

bool CMenuElement_Base::IsListbox(char *strListName) {}

void CMenuElement_Base::ReleaseEffectsMemory() {}

void CMenuElement_Base::Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID) {}

void CMenuElement_Base::Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner) {
	IMenuGUI *rhs;
	IMenuGUI *from;
	IMenuGUI *p;
	IMenuGUI *from;
}

void CMenuElement_Base::GetPosition(MAreal &xPos, MAreal &yPos) {}

void CMenuElement_Base::FillBackupData(uint8 nFlag) {}

void CMenuElement_Base::RestoreBackupPosition() {}

void ReadMenuData(void *pDest, uint32 dataSize, char *&pBuffer) {}

void ReadMenuData(void *pDest, uint32 wantedLoadSize, uint32 dataSize, char *&pBuffer) {
	void *pDest;
	uint32 dataSize;
	char *&pBuffer;
	void *pDest;
	uint32 dataSize;
	char *&pBuffer;
}

CMenuEffects* CMenuEffects * PlacementConstructObjects<CMenuEffects>(size_t num) {
	CMenuEffects *base;
	size_t i;
	void *place;
}

void void PlacementDeleteObjects<CMenuEffects>(CMenuEffects *base, size_t num) {
	CMenuEffects *item;
	size_t i;
}
