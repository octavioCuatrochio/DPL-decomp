// STATUS: NOT STARTED

#include "CMenuElement_Button.h"

__vtbl_ptr_type CMenuElement_Button virtual table[32] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::~CMenuElement_Button,
		/* .__delta2 = */ -17936
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::Draw,
		/* .__delta2 = */ -20288
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::Serialise,
		/* .__delta2 = */ -23032
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::GetNewIndex,
		/* .__delta2 = */ -19568
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::GetMouseActions,
		/* .__delta2 = */ -17712
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::TurnOn,
		/* .__delta2 = */ -17600
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::TurnOff,
		/* .__delta2 = */ -17592
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::Disable,
		/* .__delta2 = */ -17440
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::Highlight,
		/* .__delta2 = */ -17424
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::GetHotspot,
		/* .__delta2 = */ -17416
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::CheckHotspot,
		/* .__delta2 = */ -17376
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::GetState,
		/* .__delta2 = */ -13832
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::ResetToOriginalState,
		/* .__delta2 = */ -18816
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
		/* .__pfn = */ &CMenuElement_Button::ResetElementsScale,
		/* .__delta2 = */ -19800
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::SetPosition,
		/* .__delta2 = */ -17736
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
		/* .__pfn = */ &CMenuElement_Button::IsRotatoryItem,
		/* .__delta2 = */ -17176
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::SetRotatoryItemDrawFlag,
		/* .__delta2 = */ -17144
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::GetRotatoryItemDrawFlag,
		/* .__delta2 = */ -17160
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::IsRotating,
		/* .__delta2 = */ -17192
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::StopRotating,
		/* .__delta2 = */ -17232
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::RotateProcess,
		/* .__delta2 = */ -18552
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::SetRotateData,
		/* .__delta2 = */ -17112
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
		/* .__pfn = */ &CMenuElement_Button::ForceElementsWithinToDeactivateStage,
		/* .__delta2 = */ -16832
	},
	/* [27] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::ListCtrlButtonPressed,
		/* .__delta2 = */ -16680
	},
	/* [28] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuElement_Button::IsListbox,
		/* .__delta2 = */ -16512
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
		/* .__pfn = */ &CMenuElement_Button::FadeStep,
		/* .__delta2 = */ -18368
	},
	/* [31] = */ {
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

void CMenuElement_Button::Serialise(char *&pBuffer, SMenuDataSizes *pDataSizes, IMenuGUI *pOwner) {
	uint32 numContainers;
	static int test = 0;
	size_t size;
	uint32 i;
	fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy> menuElements;
	uint32 numElements;
	uint32 elementCnt;
	uint8 elementCode;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	SMenuEffect *pEffect;
	size_t index;
	size_t size;
	size_t size;
}

void CMenuElement_Button::Draw(CAutoPtr<IViewport,int> piViewport, uint8 containerID) {
	CAutoPtr<CMenuElement_Base,int> *itElements;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
}

void CMenuElement_Button::ResetElementsScale() {
	CAutoPtr<CMenuElement_Base,int> *itElements;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
}

void CMenuElement_Button::GetNewIndex(EInputAction eAction, SGetMenuNavigationHelper &rsHelper, bool bReverse) {
	int nNav[4];
	CMenuElement_Button *this;
	int index;
	SGetMenuNavigationHelper &rsHelper;
	CMenuElement_Button *this;
	int index;
	SGetMenuNavigationHelper &rsHelper;
	CMenuElement_Button *this;
	int index;
	SGetMenuNavigationHelper &rsHelper;
	CMenuElement_Button *this;
	int index;
	SGetMenuNavigationHelper &rsHelper;
	CMenuElement_Button *this;
	SGetMenuNavigationHelper &rsHelper;
}

void CMenuElement_Button::ResetToOriginalState(bool bResetRotatory, bool bSkipActivateStage) {
	CAutoPtr<CMenuElement_Base,int> *itElements;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
}

void CMenuElement_Button::RotateProcess() {
	MAreal x;
	MAreal y;
}

bool CMenuElement_Button::FadeStep(int nEffectNum, SMenuEffect *pEffect) {
	CAutoPtr<CMenuElement_Base,int> *itElements;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	MAreal fExt;
	MAreal fAmount;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
	MAv4 *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
	MAv4 *this;
}

uint CMenuElement_Button::GetState() {}

void CMenuElement_Button::~CMenuElement_Button(int __in_chrg) {
	size_t size;
	size_t size;
	CMenuElement_Base *this;
	int __in_chrg;
}

void CMenuElement_Button::SetPosition(MAreal xPos, MAreal yPos) {}

void CMenuElement_Button::CheckNavigation(int index, SGetMenuNavigationHelper &rsHelper) {}

void CMenuElement_Button::GetMouseActions(EMouseEvent mouseEvent, SGetMenuNavigationHelper &rsHelper) {}

void CMenuElement_Button::TurnOn() {}

void CMenuElement_Button::TurnOff() {
	CAutoPtr<CMenuElement_Base,int> *itElements;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
}

void CMenuElement_Button::Disable() {}

void CMenuElement_Button::Highlight(bool highlight) {}

void CMenuElement_Button::GetHotspot(MAreal &topX, MAreal &topY, MAreal &width, MAreal &height) {}

bool CMenuElement_Button::CheckHotspot(MAreal xpos, MAreal ypos) {}

void CMenuElement_Button::StopRotating() {}

bool CMenuElement_Button::IsRotating() {}

bool CMenuElement_Button::IsRotatoryItem() {}

bool CMenuElement_Button::GetRotatoryItemDrawFlag() {}

void CMenuElement_Button::SetRotatoryItemDrawFlag(bool bOn) {}

void CMenuElement_Button::SetRotateData(MAreal x, MAreal y, int nDir, uint16 nStepX, uint16 nStepY) {}

void CMenuElement_Button::ForceElementsWithinToDeactivateStage() {
	CAutoPtr<CMenuElement_Base,int> *itElements;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
	CAutoPtr<CMenuElement_Base,int> *this;
}

void CMenuElement_Button::ListCtrlButtonPressed(EInputAction eAction) {
	CAutoPtr<CMenuElement_Base,int> *itElements;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	fixed_vector<fuz::fixed_vector<hamster::CAutoPtr<CMenuElement_Base,int>,8,ri::fuz_container_failure_policy>,4,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<CMenuElement_Base,int> *this;
}

bool CMenuElement_Button::IsListbox() {}
