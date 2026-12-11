// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Menu/CMenuElement_Base.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Base.h
#include "dpl.h"

// 0x3ac7e8 CMenuElement_Base::~CMenuElement_Base
CMenuElement_Base::~CMenuElement_Base() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}

// 0x3ac818 CMenuElement_Base::GetNewIndex
void CMenuElement_Base::GetNewIndex(EInputAction unused0, struct SGetMenuNavigationHelper &unused1, bool unused2) {
	// empty in original
}

// 0x3ac820 CMenuElement_Base::GetMouseActions
void CMenuElement_Base::GetMouseActions(EMouseEvent unused0, struct SGetMenuNavigationHelper &unused1) {
	// empty in original
}

// 0x3ac828 CMenuElement_Base::TurnOn
void CMenuElement_Base::TurnOn() {
	// empty in original
}

// 0x3ac830 CMenuElement_Base::TurnOff
void CMenuElement_Base::TurnOff() {
	// empty in original
}

// 0x3ac838 CMenuElement_Base::Disable
void CMenuElement_Base::Disable() {
	// empty in original
}

// 0x3ac840 CMenuElement_Base::Highlight
void CMenuElement_Base::Highlight(bool unused0) {
	// empty in original
}

// 0x3ac848 CMenuElement_Base::GetHotspot
void CMenuElement_Base::GetHotspot(float &unused0, float &unused1, float &unused2, float &unused3) {
	// empty in original
}

// 0x3ac850 CMenuElement_Base::CheckHotspot
bool CMenuElement_Base::CheckHotspot(float unused0, float unused1) {
	return false;
}

// 0x3ac858 CMenuElement_Base::GetState
uint CMenuElement_Base::GetState() {
	return 0;
}

// 0x3ac860 CMenuElement_Base::ResetToOriginalState
void CMenuElement_Base::ResetToOriginalState(bool bResetRotatory, bool bSkipActivateStage) {
	// empty in original
}

// 0x3ac868 CMenuElement_Base::Reset
void CMenuElement_Base::Reset(bool bSkipActivateStage) {
	// empty in original
}

// 0x3ac870 CMenuElement_Base::ResetElementsScale
void CMenuElement_Base::ResetElementsScale() {
	// empty in original
}

// 0x3ac878 CMenuElement_Base::SetPosition
void CMenuElement_Base::SetPosition(float unused0, float unused1) {
	// empty in original
}

// 0x3ac880 CMenuElement_Base::IsRotatoryItem
bool CMenuElement_Base::IsRotatoryItem() {
	return false;
}

// 0x3ac888 CMenuElement_Base::SetRotatoryItemDrawFlag
void CMenuElement_Base::SetRotatoryItemDrawFlag(bool unused0) {
	// empty in original
}

// 0x3ac890 CMenuElement_Base::GetRotatoryItemDrawFlag
bool CMenuElement_Base::GetRotatoryItemDrawFlag() {
	return false;
}

// 0x3ac898 CMenuElement_Base::IsRotating
bool CMenuElement_Base::IsRotating() {
	return false;
}

// 0x3ac8a0 CMenuElement_Base::StopRotating
void CMenuElement_Base::StopRotating() {
	// empty in original
}

// 0x3ac8a8 CMenuElement_Base::RotateProcess
void CMenuElement_Base::RotateProcess() {
	// empty in original
}

// 0x3ac8b0 CMenuElement_Base::SetRotateData
void CMenuElement_Base::SetRotateData(float unused0, float unused1, int unused2, unsigned short unused3, unsigned short unused4) {
	// empty in original
}

// 0x3ac8b8 CMenuElement_Base::ButtonTextMonitoring
void CMenuElement_Base::ButtonTextMonitoring(unsigned int unused0) {
	// empty in original
}

// 0x3ac8c0 CMenuElement_Base::ForceElementsWithinToDeactivateStage
void CMenuElement_Base::ForceElementsWithinToDeactivateStage() {
	// empty in original
}

// 0x3ac8c8 CMenuElement_Base::ListCtrlButtonPressed
void CMenuElement_Base::ListCtrlButtonPressed(EInputAction eAction) {
	// empty in original
}

// 0x3ac8d0 CMenuElement_Base::IsListbox
bool CMenuElement_Base::IsListbox() {
	return false;
}

// 0x3ac8d8 CMenuElement_Base::IsListbox
bool CMenuElement_Base::IsListbox(char *strListName) {
	return false;
}
