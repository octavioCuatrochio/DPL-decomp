// STATUS: NOT STARTED

#include "CMenuElement_Listbox.h"

CMenuElement_Listbox *CMenuElement_Listbox::m_Head = NULL;

__vtbl_ptr_type CMenuElement_Listbox virtual table[31] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Listbox::~CMenuElement_Listbox,
		/* .__delta2 = */ -14304
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Listbox::Draw,
		/* .__delta2 = */ -14792
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Listbox::Serialise,
		/* .__delta2 = */ -14152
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
		/* .__pfn = */ &CMenuElement_Listbox::Reset,
		/* .__delta2 = */ -13856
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
		/* .__pfn = */ &CMenuElement_Listbox::SetPosition,
		/* .__delta2 = */ -13888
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
		/* .__pfn = */ &CMenuElement_Listbox::ListCtrlButtonPressed,
		/* .__delta2 = */ -15072
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Listbox::IsListbox,
		/* .__delta2 = */ -13824
	},
	/* [29] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Listbox::IsListbox,
		/* .__delta2 = */ -13960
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

void CMenuElement_Listbox::ListCtrlButtonPressed(EInputAction eAction) {
	int nCur;
	int32 nOffset;
}

void CMenuElement_Listbox::Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID) {
	FontSpecs specs;
	MAreal fRowHeight;
	int nDisplayCount;
	int nToDisplay;
	int nDisplayingItemStart;
	uint128_t t2;
	uint128_t t1;
}

bool CMenuElement_Listbox::IsListbox() {}

void CMenuElement_Listbox::~CMenuElement_Listbox(int __in_chrg) {
	CMenuElement_Base *this;
	int __in_chrg;
}

void CMenuElement_Listbox::Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner) {}

void CMenuElement_Listbox::LinkListBox(char *strOnState, char *strOffState) {
	CMenuElement_Listbox *pOn;
}

bool CMenuElement_Listbox::IsListbox(char *strListName) {}

int CMenuElement_Listbox::Add(UTF16 *selectionString) {}

void CMenuElement_Listbox::Clear() {}

int CMenuElement_Listbox::GetSelectedIndex() {}

void CMenuElement_Listbox::SetPosition(MAreal xPos, MAreal yPos) {}

void CMenuElement_Listbox::Reset(bool bSkipActivateStage) {}

CMenuElement_Listbox* CMenuElement_Listbox::FindListControl(char *_name) {
	unsigned int findhash;
	CMenuElement_Listbox *mlist;
}

unsigned int CMenuElement_Listbox::GetHash(char *_string) {
	unsigned int h;
	unsigned int g;
	char *str;
	int __x;
}

void CMenuElement_Listbox::OnSelect() {}

int CMenuElement_Listbox::GetNextIndexInList(int nCur) {}
