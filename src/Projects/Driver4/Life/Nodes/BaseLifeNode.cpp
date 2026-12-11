// STATUS: PORTED note: Initialise m_eState comes from GetFlags' out-param, left unset (stack garbage) when the key is missing: ~1% trials differ; Update ~0.7% trials: a garbage factory m_pCollection in a deeper ported callee. Fixed literal pWireCollection
// wireToFire) and string literals to callees, which the tester cannot map (port 0xffffffff); GetNodeName
// returns the literal at PS2 0x4524a8 which agent.py does not expose; the destructor's WireCollection
// destruction is emitted by C++. All expressible bodies are written.
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/BaseLifeNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/BaseLifeNode.cpp
#include "dpl.h"

// 0x1a82e8 BaseLifeNode::Enable
void BaseLifeNode::Enable() {
	struct CLifeEventData *owner = this->m_pOwner.m_pPointer;
	uint64 uid = this->GetUID();
	char *name = this->GetNodeName();
	owner->m_debug.AddNodeLogMessage(uid, name, (char *)"Enable");
	if (this->m_eState != 2) {
		eNodeFireWire wireToFire = eWire_None;
		bool enabled = true;
		this->OnEnable(enabled, wireToFire);
		if (wireToFire == eWire_OldMethod_Used) {
			this->OnEnable();
			if (this->m_bEnabled == false) {
				struct CAutoPtr_CActiveNodeCollectionManager_int_ manager = this->m_pOwner.m_pPointer->GetActiveNodeManager();
				struct CAutoPtr_ILifeNode_int_ self;
				self.m_pPointer = (struct ILifeNode *)this;
				manager.m_pPointer->PushAction(kAddNode, self);
				this->m_bEnabled = true;
			}
		} else {
			if (enabled == false) {
				owner = this->m_pOwner.m_pPointer;
				uid = this->GetUID();
				name = this->GetNodeName();
				owner->m_debug.AddNodeLogMessage(uid, name, (char *)"Disable");
				if (this->m_eState == 1) {
					this->m_eState = 2;
				}
			} else if (this->m_bEnabled == false) {
				struct CAutoPtr_CActiveNodeCollectionManager_int_ manager = this->m_pOwner.m_pPointer->GetActiveNodeManager();
				struct CAutoPtr_ILifeNode_int_ self;
				self.m_pPointer = (struct ILifeNode *)this;
				manager.m_pPointer->PushAction(kAddNode, self);
				this->m_bEnabled = true;
			}
			this->FireWire(wireToFire);
		}
	}
}

// 0x1a8498 BaseLifeNode::Disable
void BaseLifeNode::Disable() {
	struct CLifeEventData *owner = this->m_pOwner.m_pPointer;
	uint64 uid = this->GetUID();
	char *detail = this->GetNodeName();
	owner->m_debug.AddNodeLogMessage(uid, detail, (char *)"Disable");
	if (this->m_eState == 1) {
		this->m_eState = 2;
	}
	this->OnDisable();
	if (this->m_bEnabled != false) {
		struct CAutoPtr_CActiveNodeCollectionManager_int_ manager = this->m_pOwner.m_pPointer->GetActiveNodeManager();
		struct CAutoPtr_ILifeNode_int_ self;
		self.m_pPointer = (struct ILifeNode *)this;
		manager.m_pPointer->PushAction(kRemoveNode, self);
		this->m_bEnabled = false;
	}
}

// 0x1a8568 BaseLifeNode::BaseLifeNode
BaseLifeNode::BaseLifeNode() {
	this->m_pOwner.m_pPointer = (struct CLifeEventData *)0;
	this->m_bEnabled = false;
	this->m_UID = 0;
}

// 0x1a85b0 BaseLifeNode::~BaseLifeNode
BaseLifeNode::~BaseLifeNode() {
	// empty in original: the compiler destroys m_wireCollection (WireCollection::~WireCollection) and
	// deletes `this` when (__in_chrg & 1); C++ emits both.
}

// 0x1a8610 BaseLifeNode::Initialise
void BaseLifeNode::Initialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pO, uint64 uid) {
	int flags;
	pStream.m_pPointer->GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
	this->m_UID = uid;
	pStream.m_pPointer->GetFlags((char *)"Flags", flags);
	this->m_eState = (uint8)(((flags >> 1) ^ 1) & 1);
	this->OnInitialise(pStream, pO);
	this->m_pOwner.m_pPointer = pO.m_pPointer;
}

// 0x1a86b8 BaseLifeNode::IsEnabled
bool BaseLifeNode::IsEnabled() {
	return this->m_bEnabled;
}

// 0x1a86c0 BaseLifeNode::IsReusable
bool BaseLifeNode::IsReusable() {
	return this->m_eState == 0;
}

// 0x1a86d8 BaseLifeNode::Render
void BaseLifeNode::Render(struct CAutoPtr_IViewport_Draw_int_ unused0) {
	// empty in original
}

// 0x1a86e0 BaseLifeNode::Update
int BaseLifeNode::Update() {
	bool enabled = true;
	eNodeFireWire wireToFire = eWire_None;
	int updateRate = this->OnUpdate(enabled, wireToFire);
	if (wireToFire == eWire_OldMethod_Used) {
		updateRate = this->OnUpdate();
	} else {
		this->FireWire(wireToFire);
		if (enabled == false) {
			this->Disable();
		}
	}
	return updateRate;
}

// 0x1a8790 BaseLifeNode::SetNodeName
void BaseLifeNode::SetNodeName(char *unused0) {
	// empty in original
}

// 0x1a8798 BaseLifeNode::GetNodeName
char *BaseLifeNode::GetNodeName() {
	return (char *)"";
}

// 0x1a87a8 BaseLifeNode::GetOwnerID
int BaseLifeNode::GetOwnerID() {
	struct CLifeEventData *owner = this->m_pOwner.m_pPointer;
	EMS_MissionID id = EMS_MID_None;
	if (owner != (struct CLifeEventData *)0) {
		id = owner->GetLifeEventID();
	}
	return (int)id;
}

// 0x1a87d0 BaseLifeNode::GetUID
int64 BaseLifeNode::GetUID() {
	return this->m_UID;
}

// 0x1a87d8 BaseLifeNode::GetOwner
struct CAutoPtr_CLifeEventData_int_ BaseLifeNode::GetOwner() {
	return this->m_pOwner;
}

// 0x1a87e0 BaseLifeNode::FireWire
void BaseLifeNode::FireWire(int wireType) {
	if (wireType == 0) {
		this->m_wireCollection.NotifySuccess();
	} else if (wireType == 1) {
		this->m_wireCollection.NotifyFailure();
	}
}
