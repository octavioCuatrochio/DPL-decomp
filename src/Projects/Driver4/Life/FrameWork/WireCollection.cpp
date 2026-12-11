// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/WireCollection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/WireCollection.cpp
#include "dpl.h"

// The wire list is a WireCollectionHeader followed by `count` WIRE records.
static inline struct WIRE *Wires(struct WireCollectionHeader *header) {
	return (struct WIRE *)(header + 1);
}

// 0x1a6ba0 WireCollection::NotifySuccess
void WireCollection::NotifySuccess() {
	struct WireCollectionHeader *list = this->m_pWireList;
	if (list == nullptr) return;
	bool bDebugMessageLogged = false;
	struct WIRE *pWires = Wires(list);
	for (uint32 current = 0; current < this->m_pWireList->count; current++) {
		struct ILifeNode *node = this->m_pNodeFactory->GetNode(pWires[current].index);
		if (node == nullptr) continue;
		switch (pWires[current].type) {
		case 1: case 5: case 13:
			LogNotifySuccess(bDebugMessageLogged);
			node->Enable();
			break;
		case 2: case 6: case 14:
			LogNotifySuccess(bDebugMessageLogged);
			node->Disable();
			break;
		default:
			break;
		}
	}
}

// 0x1a6cc8 WireCollection::NotifyFailure
void WireCollection::NotifyFailure() {
	struct WireCollectionHeader *list = this->m_pWireList;
	if (list == nullptr) return;
	bool bDebugMessageLogged = false;
	struct WIRE *pWires = Wires(list);
	for (uint32 current = 0; current < this->m_pWireList->count; current++) {
		struct ILifeNode *node = this->m_pNodeFactory->GetNode(pWires[current].index);
		if (node == nullptr) continue;
		switch (pWires[current].type) {
		case 3: case 5: case 14:
			LogNotifyFailure(bDebugMessageLogged);
			node->Enable();
			break;
		case 4: case 6: case 13:
			LogNotifyFailure(bDebugMessageLogged);
			node->Disable();
			break;
		default:
			break;
		}
	}
}

// 0x1a6df0 WireCollection::FireSuccessWire
void WireCollection::FireSuccessWire(struct CAutoPtr_ILifeNode_int_ pNode, uint8 wireType) {
	bool bDebugMessageLogged = false;
	switch (wireType) {
	case 1: case 5: case 13:
		pNode.m_pPointer->Enable();
		LogNotifySuccess(bDebugMessageLogged);
		break;
	case 2: case 6: case 14:
		pNode.m_pPointer->Disable();
		LogNotifySuccess(bDebugMessageLogged);
		break;
	default:
		break;
	}
}

// 0x1a6e98 WireCollection::FireFailureWire
void WireCollection::FireFailureWire(struct CAutoPtr_ILifeNode_int_ pNode, uint8 wireType) {
	bool bDebugMessageLogged = false;
	switch (wireType) {
	case 3: case 5: case 14:
		pNode.m_pPointer->Enable();
		LogNotifyFailure(bDebugMessageLogged);
		break;
	case 4: case 6: case 13:
		pNode.m_pPointer->Disable();
		LogNotifyFailure(bDebugMessageLogged);
		break;
	default:
		break;
	}
}

// 0x1a6f40 WireCollection::NodeSpecificEnable
void WireCollection::NodeSpecificEnable() {
	struct WireCollectionHeader *list = this->m_pWireList;
	if (list == nullptr || list->count == 0) return;
	struct WIRE *pWires = Wires(list);
	uint32 current = 0;
	do {
		int8_t type = (int8_t)pWires[current].type;
		if (type == 11) {
			struct ILifeNode *node = this->m_pNodeFactory->GetNode(pWires[current].index);
			if (node != nullptr) node->Enable();
		} else if (type == 12) {
			this->m_pNodeFactory->GetNode(pWires[current].index)->Disable();   // no null check on the PS2
		}
		current++;
	} while (current < this->m_pWireList->count);
}

// 0x1a7028 WireCollection::NodeSpecificDisable
void WireCollection::NodeSpecificDisable() {
	struct WireCollectionHeader *list = this->m_pWireList;
	if (list == nullptr || list->count == 0) return;
	struct WIRE *pWires = Wires(list);
	uint32 current = 0;
	do {
		int8_t type = (int8_t)pWires[current].type;
		if (type == 11) {
			this->m_pNodeFactory->GetNode(pWires[current].index)->Disable();   // no null check on the PS2
		} else if (type == 12) {
			this->m_pNodeFactory->GetNode(pWires[current].index)->Enable();
		}
		current++;
	} while (current < this->m_pWireList->count);
}

// 0x1a7108 WireCollection::WireCollection
WireCollection::WireCollection() {
	this->m_pWireList = nullptr;
	this->m_pNodeFactory = nullptr;
}

// 0x1a7120 WireCollection::WireCollection
WireCollection::WireCollection(struct WireCollectionHeader *pCollection, struct CLifeNodeFactory *pNodeFactory) {
	this->m_pWireList = pCollection;
	this->m_pNodeFactory = pNodeFactory;
}

// 0x1a7130 WireCollection::~WireCollection
WireCollection::~WireCollection() {
	// empty in original (the deleting variant only frees this)
}

// 0x1a7158 WireCollection::operator=
struct WireCollection &WireCollection::operator=(struct WireCollection &other) {
	this->m_pWireList = other.m_pWireList;
	this->m_pNodeFactory = other.m_pNodeFactory;
	return *this;
}

// 0x1a7170 WireCollection::NotifyWireSuccess
void WireCollection::NotifyWireSuccess(uint wireNumber) {
	// PS2 address arithmetic is 32-bit: header + (wireNumber + 1) * 4 wraps (wireNumber 0xffffffff -> the header)
	struct WIRE *wire = (struct WIRE *)((char *)this->m_pWireList + (uint32)((wireNumber + 1) * 4));
	struct CAutoPtr_ILifeNode_int_ pNode;
	pNode.m_pPointer = this->m_pNodeFactory->GetNode(wire->index);
	if (pNode.m_pPointer != nullptr) {
		FireSuccessWire(pNode, wire->type);
	}
}

// 0x1a71c8 WireCollection::GetNumberOfWires
uint32 WireCollection::GetNumberOfWires() {
	return this->m_pWireList->count;
}

// 0x1a71d8 WireCollection::LogNotifySuccess
void WireCollection::LogNotifySuccess(bool &bMessageLogged) {
	if (bMessageLogged) return;
	struct BaseLifeNode *node = (struct BaseLifeNode *)this->m_owningNode.m_pPointer;
	struct CAutoPtr_CLifeEventData_int_ owner = node->GetOwner();
	uint64 uid = (uint64)node->GetUID();
	owner.m_pPointer->m_debug.AddNodeLogMessage(uid, (char *)"", (char *)"Notify Success");
	bMessageLogged = true;
}

// 0x1a7260 WireCollection::LogNotifyFailure
void WireCollection::LogNotifyFailure(bool &bMessageLogged) {
	if (bMessageLogged) return;
	struct BaseLifeNode *node = (struct BaseLifeNode *)this->m_owningNode.m_pPointer;
	struct CAutoPtr_CLifeEventData_int_ owner = node->GetOwner();
	uint64 uid = (uint64)node->GetUID();
	owner.m_pPointer->m_debug.AddNodeLogMessage(uid, (char *)"", (char *)"Notify Failure");
	bMessageLogged = true;
}
