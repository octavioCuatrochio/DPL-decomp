// STATUS: PORTED untested: 0x390990 0x3925d0 (PS2 crashes on every random input: free-list element pointers outside the test world) | 0x3925d0 0x390990 asm-reviewed line by line 2026-12-12
// bucket: header   PS2 file: Projects/Driver4/AI/NewCopCarAI/AISearchAStar/AISearchAStar.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/NewCopCarAI/AISearchAStar/AISearchAStar.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

namespace {
using PathAStar = AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_;

// AISearchPathFinderStateClass::IsSameState, inlined: same region and cell, height equal or either "any" (7),
// heading equal or either "any" (6).
static inline bool PathSameState(struct AISearchPathFinderStateClass &a, struct AISearchPathFinderStateClass &b) {
	if (a.m_uiRegionIndex != b.m_uiRegionIndex) return false;
	if (!(a.m_CellMapCoords.m_s == b.m_CellMapCoords.m_s && a.m_CellMapCoords.m_t == b.m_CellMapCoords.m_t)) return false;
	if (!(a.m_uiHeightLevel == b.m_uiHeightLevel || a.m_uiHeightLevel == 7 || b.m_uiHeightLevel == 7)) return false;
	return a.m_uiHeadingDirection == b.m_uiHeadingDirection || a.m_uiHeadingDirection == 6 || b.m_uiHeadingDirection == 6;
}

// FixedSizeAllocator::alloc + placement Node() (inlined): first free element moves to the head of the used list.
static inline struct Node *PathAllocateNode(PathAStar *self) {
	auto *fsa = self->m_pFixedSizeAllocator;
	struct FSA_ELEMENT *e = fsa->m_pFirstFree;
	if (e == nullptr) return nullptr;
	struct FSA_ELEMENT *next = e->pNext;
	fsa->m_pFirstFree = next;
	if (next != nullptr) next->pPrev = nullptr;
	e->pPrev = nullptr;
	if (fsa->m_pFirstUsed != nullptr) {
		fsa->m_pFirstUsed->pPrev = e;
		e->pNext = fsa->m_pFirstUsed;
	} else {
		e->pNext = nullptr;
	}
	fsa->m_pFirstUsed = e;
	struct Node *node = &e->UserType;
	self->m_iAllocatedNodeCount = self->m_iAllocatedNodeCount + 1;
	// Node(): AISearchPathFinderStateClass() sets position, cell coords and the portal index only
	node->m_StateRep.m_ui8PortalIndex = 0xff;
	node->m_pParent = nullptr;
	node->m_pChild = nullptr;
	node->m_G = 0.0f;
	node->m_H = 0.0f;
	node->m_F = 0.0f;
	node->m_StateRep.m_PositionVector.m_s = 0.0f;
	node->m_StateRep.m_PositionVector.m_t = 0.0f;
	node->m_StateRep.m_CellMapCoords.m_s = 0;
	node->m_StateRep.m_CellMapCoords.m_t = 0;
	return node;
}

// FreeNode (inlined): count it, unlink the element from the used list, push it on the free list.
static inline void PathFreeNode(PathAStar *self, struct Node *node) {
	self->m_iFreeNodeCount = self->m_iFreeNodeCount + 1;
	auto *fsa = self->m_pFixedSizeAllocator;
	struct FSA_ELEMENT *e = (struct FSA_ELEMENT *)node;   // UserType is the element's first member
	if (e->pPrev == nullptr) fsa->m_pFirstUsed = e->pNext;
	else e->pPrev->pNext = e->pNext;
	if (e->pNext != nullptr) e->pNext->pPrev = e->pPrev;
	e->pPrev = nullptr;
	if (fsa->m_pFirstFree != nullptr) {
		fsa->m_pFirstFree->pPrev = e;
		e->pNext = fsa->m_pFirstFree;
	} else {
		e->pNext = nullptr;
	}
	fsa->m_pFirstFree = e;
}

// m_OpenList.push_back(node); push_heap(begin, end, HeapCompare_f()) (push_back inlined, no capacity check)
static inline void PathOpenPush(PathAStar *self, struct Node *node) {
	self->m_OpenList.m_array[self->m_OpenList.m_size] = node;
	uint32 size = self->m_OpenList.m_size + 1;
	self->m_OpenList.m_size = size;
	struct HeapCompare_f comp;
	__push_heap_AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___Node_____int__AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___Node____AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___HeapCompare_f_(
		&self->m_OpenList.m_array[0], ((int32)(size * 4) >> 2) - 1, 0, self->m_OpenList.m_array[size - 1], comp);
}

// The start/goal node's H: the smaller estimate to the goal(s)
static inline MAreal PathStartEstimate(PathAStar *self, struct Node *start) {
	MAreal toA = self->m_Map->StateDistanceEstimate(start->m_StateRep, self->m_pGoalA->m_StateRep);
	MAreal toB = toA;
	if (self->m_numGoals == 2) toB = self->m_Map->StateDistanceEstimate(start->m_StateRep, self->m_pGoalB->m_StateRep);
	return (toB < toA) ? toB : toA;   // min.s
}

// ---- the RouteFinder instantiation: same template code; its state's IsSameState and default constructor are
// out-of-line calls (0x12dfb0, 0x12dcc8), its Node is 0x30 bytes (FSA_ELEMENT links at +0x30/+0x34) ----
using RouteAStar = AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_;
using RouteNode = struct Node__14_29955;
using RouteElem = struct FSA_ELEMENT__14_32101;

static inline RouteNode *RouteAllocateNode(RouteAStar *self) {
	auto *fsa = self->m_pFixedSizeAllocator;
	RouteElem *e = fsa->m_pFirstFree;
	if (e == nullptr) return nullptr;
	RouteElem *next = e->pNext;
	fsa->m_pFirstFree = next;
	if (next != nullptr) next->pPrev = nullptr;
	e->pPrev = nullptr;
	if (fsa->m_pFirstUsed != nullptr) {
		fsa->m_pFirstUsed->pPrev = e;
		e->pNext = fsa->m_pFirstUsed;
	} else {
		e->pNext = nullptr;
	}
	fsa->m_pFirstUsed = e;
	RouteNode *node = &e->UserType;
	self->m_iAllocatedNodeCount = self->m_iAllocatedNodeCount + 1;
	node->m_pParent = nullptr;
	node->m_pChild = nullptr;
	node->m_G = 0.0f;
	node->m_H = 0.0f;
	node->m_F = 0.0f;
	new (&node->m_StateRep) AISearchRouteFinderStateClass();   // jal 0x12dcc8
	return node;
}

static inline void RouteFreeNode(RouteAStar *self, RouteNode *node) {
	self->m_iFreeNodeCount = self->m_iFreeNodeCount + 1;
	auto *fsa = self->m_pFixedSizeAllocator;
	RouteElem *e = (RouteElem *)node;   // UserType is the element's first member
	if (e->pPrev == nullptr) fsa->m_pFirstUsed = e->pNext;
	else e->pPrev->pNext = e->pNext;
	if (e->pNext != nullptr) e->pNext->pPrev = e->pPrev;
	e->pPrev = nullptr;
	if (fsa->m_pFirstFree != nullptr) {
		fsa->m_pFirstFree->pPrev = e;
		e->pNext = fsa->m_pFirstFree;
	} else {
		e->pNext = nullptr;
	}
	fsa->m_pFirstFree = e;
}

static inline void RouteOpenPush(RouteAStar *self, RouteNode *node) {
	self->m_OpenList.m_array[self->m_OpenList.m_size] = node;
	uint32 size = self->m_OpenList.m_size + 1;
	self->m_OpenList.m_size = size;
	struct HeapCompare_f comp;
	__push_heap_AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___Node_____int__AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___Node____AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___HeapCompare_f_(
		&self->m_OpenList.m_array[0], ((int32)(size * 4) >> 2) - 1, 0, self->m_OpenList.m_array[size - 1], comp);
}

static inline MAreal RouteStartEstimate(RouteAStar *self, RouteNode *start) {
	MAreal toA = self->m_Map->StateDistanceEstimate(start->m_StateRep, self->m_pGoalA->m_StateRep);
	MAreal toB = toA;
	if (self->m_numGoals == 2) toB = self->m_Map->StateDistanceEstimate(start->m_StateRep, self->m_pGoalB->m_StateRep);
	return (toB < toA) ? toB : toA;   // min.s
}
} // namespace

// 0x390990 AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SetTwinStartAndGoalStates
void AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_::SetTwinStartAndGoalStates(struct AISearchPathFinderStateClass &StartA, struct AISearchPathFinderStateClass &StartB, struct AISearchPathFinderStateClass &GoalA, struct AISearchPathFinderStateClass &GoalB) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal goalADistEstA;
	// MAreal goalBDistEstA;
	// struct Node *address;
	// void *place;
	// struct AISearchPathFinderStateClass &rhs;
	// MAreal goalADistEstB;
	// MAreal goalBDistEstB;
	if (this->m_eStatus != SEARCH_STATUS_INITIALISED) this->FreeAllNodes();
	this->m_pStartA = PathAllocateNode(this);
	this->m_pGoalA = PathAllocateNode(this);
	this->m_pStartA->m_StateRep = StartA;
	this->m_pGoalA->m_StateRep = GoalA;
	this->m_numGoals = 1;
	if (PathSameState(GoalB, GoalA)) {
		this->m_pGoalB = this->m_pGoalA;
	} else {
		struct Node *goalB = PathAllocateNode(this);
		this->m_pGoalB = goalB;
		goalB->m_StateRep = GoalB;
		this->m_numGoals = 2;
	}
	this->m_pStartA->m_G = 0.0f;
	MAreal h = PathStartEstimate(this, this->m_pStartA);
	this->m_pStartA->m_F = h;
	this->m_pStartA->m_H = h;
	this->m_bSearchClosedList = 500000.0f < this->m_pStartA->m_H;
	this->m_pStartA->m_pParent = nullptr;
	PathOpenPush(this, this->m_pStartA);
	this->m_numStarts = 1;
	if (PathSameState(StartB, StartA)) {
		this->m_pStartB = this->m_pStartA;
	} else {
		struct Node *startB = PathAllocateNode(this);
		this->m_pStartB = startB;
		startB->m_StateRep = StartB;
		this->m_pStartB->m_G = 0.0f;
		MAreal hB = PathStartEstimate(this, this->m_pStartB);
		this->m_pStartB->m_F = hB;
		this->m_pStartB->m_H = hB;
		this->m_pStartB->m_pParent = nullptr;
		PathOpenPush(this, this->m_pStartB);
		this->m_numStarts = 2;
	}
	struct Node *best = this->m_pStartB;
	if (this->m_pStartA->m_H < best->m_H) best = this->m_pStartA;
	this->m_pBestSoFar = best;
	this->m_eStatus = SEARCH_STATUS_SEARCHING;
	this->m_ui8SolutionLength = 0;
	this->m_iSteps = 0;
}

// 0x391028 AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::FreeAllNodes
void AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_::FreeAllNodes() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Node **iterOpen;
	// struct Node **iterClosed;
	// size_t index;
	// struct Node *node;
	// struct Node *&user_data;
	// struct FSA_ELEMENT *pNode;
	if (this->m_eStatus == SEARCH_STATUS_INITIALISED) return;
	for (uint32 i = 0; i != (uint32)this->m_OpenList.m_size; i++) PathFreeNode(this, this->m_OpenList.m_array[i]);
	this->m_OpenList.m_size = 0;
	for (uint32 i = 0; i != (uint32)this->m_ClosedList.m_size; i++) PathFreeNode(this, this->m_ClosedList.m_array[i]);
	this->m_ClosedList.m_size = 0;
	if (this->m_pGoalA != nullptr) PathFreeNode(this, this->m_pGoalA);
	if (this->m_numGoals == 2) PathFreeNode(this, this->m_pGoalB);
	this->m_pBestSoFar = nullptr;
	this->m_eStatus = SEARCH_STATUS_INITIALISED;
	this->m_pGoalB = nullptr;
	this->m_pGoalA = nullptr;
	this->m_pStartB = nullptr;
	this->m_pStartA = nullptr;
}

// 0x3912c0 AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::SearchStep
eSearchStatus AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_::SearchStep() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Node *__value;
	// struct AISearchPathFinderStateClass &rhs;
	// struct Node *node;
	// struct Node *&user_data;
	// struct FSA_ELEMENT *pNode;
	// struct Node *nodeChild;
	// struct Node *nodeParent;
	// struct Node **successor;
	// size_t index;
	// MAreal goalADistEst;
	// MAreal goalBDistEst;
	// MAreal newg;
	// struct Node **openlistResult;
	// struct Node **remove;
	// struct Node **from;
	// size_t size;
	// struct Node **closedlistResult;
	// struct Node *&val;
	// struct Node *&from;
	// struct Node **__first;
	if (this->m_eStatus != SEARCH_STATUS_SEARCHING) return this->m_eStatus;
	uint32 openSize = this->m_OpenList.m_size;
	if (openSize == 0) {
		this->m_eStatus = SEARCH_STATUS_FAILED;
		return SEARCH_STATUS_FAILED;
	}
	// pop_heap + pop_back
	struct Node *node = this->m_OpenList.m_array[0];
	this->m_iSteps = this->m_iSteps + 1;
	struct Node *last = this->m_OpenList.m_array[openSize - 1];
	this->m_OpenList.m_array[openSize - 1] = node;
	{
		struct HeapCompare_f comp;
		__adjust_heap_AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___Node_____int__AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___Node____AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___HeapCompare_f_(
			&this->m_OpenList.m_array[0], 0, (int32)(openSize * 4 - 4) >> 2, last, comp);
	}
	this->m_OpenList.m_size = this->m_OpenList.m_size - 1;

	if (PathSameState(node->m_StateRep, this->m_pGoalA->m_StateRep) || PathSameState(node->m_StateRep, this->m_pGoalB->m_StateRep)) {
		// goal reached: the node replaces goal A, link the children back to a start
		PathFreeNode(this, this->m_pGoalA);
		this->m_ui8SolutionLength = 1;
		this->m_pGoalA = node;
		if (node == this->m_pStartA || node == this->m_pStartB) {
			this->m_pStartA = this->m_pGoalA;
			this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
			return SEARCH_STATUS_SUCCEEDED;
		}
		struct Node *nodeParent = node->m_pParent;
		nodeParent->m_pChild = node;
		for (;;) {
			struct Node *grandParent = nodeParent->m_pParent;
			uint8 length = (uint8)(this->m_ui8SolutionLength + 1);
			this->m_ui8SolutionLength = length;
			if (length == 0xff) break;
			if (nodeParent == this->m_pStartA) {
				this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
				return SEARCH_STATUS_SUCCEEDED;
			}
			if (nodeParent == this->m_pStartB) {
				this->m_pStartA = nodeParent;
				this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
				return SEARCH_STATUS_SUCCEEDED;
			}
			grandParent->m_pChild = nodeParent;
			nodeParent = grandParent;
		}
		this->m_eStatus = SEARCH_STATUS_FAILED;
		return SEARCH_STATUS_FAILED;
	}

	this->m_Successors.m_size = 0;
	if (!this->m_Map->GetSuccessors(*this, node->m_StateRep, node->m_G)) {
		for (uint32 i = 0; i != (uint32)this->m_Successors.m_size; i++) PathFreeNode(this, this->m_Successors.m_array[i]);
		this->m_ClosedList.m_array[this->m_ClosedList.m_size] = node;
		this->m_eStatus = SEARCH_STATUS_OUT_OF_MEMORY;
		uint32 closedSize = this->m_ClosedList.m_size;
		this->m_Successors.m_size = 0;
		this->m_ClosedList.m_size = closedSize + 1;
		return SEARCH_STATUS_OUT_OF_MEMORY;
	}
	if (this->m_Successors.m_size != 0 && node->m_H < this->m_pBestSoFar->m_H - 0.5f) this->m_pBestSoFar = node;

	for (uint32 s = 0; s != (uint32)this->m_Successors.m_size; s++) {
		struct Node *successor = this->m_Successors.m_array[s];
		bool keep = true;
		if (this->m_bSearchClosedList) {
			MAreal newg = successor->m_G;
			uint32 o = 0;
			for (; o != (uint32)this->m_OpenList.m_size; o++) {
				if (PathSameState(this->m_OpenList.m_array[o]->m_StateRep, this->m_Successors.m_array[s]->m_StateRep)) break;
			}
			if (o != (uint32)this->m_OpenList.m_size) {
				struct Node *open = this->m_OpenList.m_array[o];
				if (open->m_G <= newg) {
					PathFreeNode(this, this->m_Successors.m_array[s]);   // the open one is as good
					keep = false;
				} else {
					PathFreeNode(this, open);
					// m_OpenList.erase(o), then make_heap
					uint32 size = this->m_OpenList.m_size;
					for (uint32 k = o; k + 1 < size; k++) this->m_OpenList.m_array[k] = this->m_OpenList.m_array[k + 1];
					this->m_OpenList.m_size = size - 1;
					struct HeapCompare_f comp;
					__make_heap_AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___Node_____AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___HeapCompare_f__AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass___Node____int_(
						&this->m_OpenList.m_array[0], &this->m_OpenList.m_array[size - 1], comp, nullptr, nullptr);
				}
			} else {
				uint32 c = 0;
				for (; c != (uint32)this->m_ClosedList.m_size; c++) {
					if (PathSameState(this->m_ClosedList.m_array[c]->m_StateRep, this->m_Successors.m_array[s]->m_StateRep)) break;
				}
				if (c != (uint32)this->m_ClosedList.m_size) {
					struct Node *closed = this->m_ClosedList.m_array[c];
					if (closed->m_G <= newg + 0.005f) {
						PathFreeNode(this, this->m_Successors.m_array[s]);
						keep = false;
					} else {
						PathFreeNode(this, closed);
						// m_ClosedList.erase(c)
						uint32 size = this->m_ClosedList.m_size;
						for (uint32 k = c; k + 1 < size; k++) this->m_ClosedList.m_array[k] = this->m_ClosedList.m_array[k + 1];
						this->m_ClosedList.m_size = size - 1;
					}
				}
			}
		}
		if (keep) {
			successor = this->m_Successors.m_array[s];
			successor->m_pParent = node;
			MAreal toA = this->m_Map->StateDistanceEstimate(this->m_Successors.m_array[s]->m_StateRep, this->m_pGoalA->m_StateRep);
			MAreal toB = 999999.0f;
			if (this->m_numGoals == 2) toB = this->m_Map->StateDistanceEstimate(this->m_Successors.m_array[s]->m_StateRep, this->m_pGoalB->m_StateRep);
			this->m_Successors.m_array[s]->m_H = (toB < toA) ? toB : toA;   // min.s
			successor = this->m_Successors.m_array[s];
			successor->m_F = successor->m_G + successor->m_H;
			if (this->m_OpenList.m_size < 600) PathOpenPush(this, this->m_Successors.m_array[s]);
			else this->m_eStatus = SEARCH_STATUS_OUT_OF_MEMORY;
		}
	}
	this->m_ClosedList.m_array[this->m_ClosedList.m_size] = node;
	uint32 closedSize = this->m_ClosedList.m_size;
	eSearchStatus status = this->m_eStatus;
	this->m_ClosedList.m_size = closedSize + 1;
	return status;
}

// 0x391d08 AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::AcceptBestSoFar
eSearchStatus AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_::AcceptBestSoFar(bool favourStart) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Node *nodeChild;
	// struct Node *nodeParent;
	// struct Node &_ctor_arg;
	this->m_ui8SolutionLength = 1;
	struct Node *best = this->m_pBestSoFar;
	if (best == this->m_pStartA || best == this->m_pStartB) {
		if (!favourStart) {
			this->m_pStartA = this->m_pGoalA;
		} else {
			// *m_pGoalA = *m_pBestSoFar (Node copy: fields, then the state's operator=)
			struct Node *goal = this->m_pGoalA;
			best = this->m_pBestSoFar;
			goal->m_pParent = best->m_pParent;
			goal->m_pChild = best->m_pChild;
			goal->m_G = best->m_G;
			goal->m_H = best->m_H;
			goal->m_F = best->m_F;
			goal->m_StateRep = best->m_StateRep;
		}
		this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
		return SEARCH_STATUS_SUCCEEDED;
	}
	struct Node *goal = this->m_pGoalA;
	goal->m_pParent = best->m_pParent;
	goal->m_pChild = best->m_pChild;
	goal->m_G = best->m_G;
	goal->m_H = best->m_H;
	goal->m_F = best->m_F;
	goal->m_StateRep = best->m_StateRep;
	struct Node *nodeChild = this->m_pGoalA;
	struct Node *nodeParent = nodeChild->m_pParent;
	while (nodeParent != nullptr) {
		nodeParent->m_pChild = nodeChild;
		nodeChild = nodeParent;
		nodeParent = nodeChild->m_pParent;
		uint8 length = (uint8)(this->m_ui8SolutionLength + 1);
		this->m_ui8SolutionLength = length;
		if (length == 0xff) {
			this->m_eStatus = SEARCH_STATUS_FAILED;
			return SEARCH_STATUS_FAILED;
		}
		if (nodeChild == this->m_pStartA) {
			this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
			return SEARCH_STATUS_SUCCEEDED;
		}
		if (nodeChild == this->m_pStartB) break;
	}
	if (nodeChild != this->m_pStartA) this->m_pStartA = this->m_pStartB;
	this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
	return SEARCH_STATUS_SUCCEEDED;
}

// 0x391f60 AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::AddSuccessor
bool AISearchAStarClass_AISearchPathFinderCellMapClass__AISearchPathFinderStateClass_::AddSuccessor(struct AISearchPathFinderStateClass &State, MAreal gCost) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Node *newNode;
	// struct Node *address;
	// void *place;
	// size_t index;
	if (!((uint32)this->m_Successors.m_size < 10)) return true;
	struct Node *newNode = PathAllocateNode(this);
	if (newNode == nullptr) return false;
	newNode->m_StateRep = State;
	newNode->m_G = gCost;
	this->m_Successors.m_array[this->m_Successors.m_size] = newNode;
	this->m_Successors.m_size = this->m_Successors.m_size + 1;
	return true;
}

// 0x392338 AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::FreeAllNodes
void AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_::FreeAllNodes() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Node__14_29955 **iterOpen;
	// struct Node__14_29955 **iterClosed;
	// size_t index;
	// struct Node__14_29955 *node;
	// struct Node__14_29955 *&user_data;
	// struct FSA_ELEMENT__14_32101 *pNode;
	if (this->m_eStatus == SEARCH_STATUS_INITIALISED) return;
	for (uint32 i = 0; i != (uint32)this->m_OpenList.m_size; i++) RouteFreeNode(this, this->m_OpenList.m_array[i]);
	this->m_OpenList.m_size = 0;
	for (uint32 i = 0; i != (uint32)this->m_ClosedList.m_size; i++) RouteFreeNode(this, this->m_ClosedList.m_array[i]);
	this->m_ClosedList.m_size = 0;
	if (this->m_pGoalA != nullptr) RouteFreeNode(this, this->m_pGoalA);
	if (this->m_numGoals == 2) RouteFreeNode(this, this->m_pGoalB);
	this->m_pBestSoFar = nullptr;
	this->m_eStatus = SEARCH_STATUS_INITIALISED;
	this->m_pGoalB = nullptr;
	this->m_pGoalA = nullptr;
	this->m_pStartB = nullptr;
	this->m_pStartA = nullptr;
}

// 0x3925d0 AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SetTwinStartAndGoalStates
void AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_::SetTwinStartAndGoalStates(struct AISearchRouteFinderStateClass &StartA, struct AISearchRouteFinderStateClass &StartB, struct AISearchRouteFinderStateClass &GoalA, struct AISearchRouteFinderStateClass &GoalB) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal goalADistEstA;
	// MAreal goalBDistEstA;
	// struct Node__14_29955 *address;
	// void *place;
	// MAreal goalADistEstB;
	// MAreal goalBDistEstB;
	if (this->m_eStatus != SEARCH_STATUS_INITIALISED) this->FreeAllNodes();
	this->m_pStartA = RouteAllocateNode(this);
	this->m_pGoalA = RouteAllocateNode(this);
	this->m_pStartA->m_StateRep = StartA;   // plain 0x1c-byte copies (ldl/sdl)
	this->m_pGoalA->m_StateRep = GoalA;
	this->m_numGoals = 1;
	if (GoalB.IsSameState(GoalA)) {
		this->m_pGoalB = this->m_pGoalA;
	} else {
		RouteNode *goalB = RouteAllocateNode(this);
		this->m_pGoalB = goalB;
		goalB->m_StateRep = GoalB;
		this->m_numGoals = 2;
	}
	this->m_pStartA->m_G = 0.0f;
	MAreal h = RouteStartEstimate(this, this->m_pStartA);
	this->m_pStartA->m_F = h;
	this->m_pStartA->m_H = h;
	this->m_bSearchClosedList = 500000.0f < this->m_pStartA->m_H;
	this->m_pStartA->m_pParent = nullptr;
	RouteOpenPush(this, this->m_pStartA);
	this->m_numStarts = 1;
	if (StartB.IsSameState(StartA)) {
		this->m_pStartB = this->m_pStartA;
	} else {
		RouteNode *startB = RouteAllocateNode(this);
		this->m_pStartB = startB;
		startB->m_StateRep = StartB;
		this->m_pStartB->m_G = 0.0f;
		MAreal hB = RouteStartEstimate(this, this->m_pStartB);
		this->m_pStartB->m_F = hB;
		this->m_pStartB->m_H = hB;
		this->m_pStartB->m_pParent = nullptr;
		RouteOpenPush(this, this->m_pStartB);
		this->m_numStarts = 2;
	}
	RouteNode *best = this->m_pStartB;
	if (this->m_pStartA->m_H < best->m_H) best = this->m_pStartA;
	this->m_pBestSoFar = best;
	this->m_eStatus = SEARCH_STATUS_SEARCHING;
	this->m_ui8SolutionLength = 0;
	this->m_iSteps = 0;
}

// 0x392b68 AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::SearchStep
eSearchStatus AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_::SearchStep() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Node__14_29955 *__value;
	// struct Node__14_29955 *node;
	// struct Node__14_29955 *&user_data;
	// struct FSA_ELEMENT__14_32101 *pNode;
	// struct Node__14_29955 *nodeChild;
	// struct Node__14_29955 *nodeParent;
	// struct Node__14_29955 **successor;
	// size_t index;
	// MAreal goalADistEst;
	// MAreal goalBDistEst;
	// MAreal newg;
	// struct Node__14_29955 **openlistResult;
	// struct Node__14_29955 **remove;
	// struct Node__14_29955 **from;
	// size_t size;
	// struct Node__14_29955 **closedlistResult;
	// struct Node__14_29955 *&val;
	// struct Node__14_29955 *&from;
	// struct Node__14_29955 **__first;
	if (this->m_eStatus != SEARCH_STATUS_SEARCHING) return this->m_eStatus;
	uint32 openSize = this->m_OpenList.m_size;
	if (openSize == 0) {
		this->m_eStatus = SEARCH_STATUS_FAILED;
		return SEARCH_STATUS_FAILED;
	}
	// pop_heap + pop_back
	RouteNode *node = this->m_OpenList.m_array[0];
	this->m_iSteps = this->m_iSteps + 1;
	RouteNode *last = this->m_OpenList.m_array[openSize - 1];
	this->m_OpenList.m_array[openSize - 1] = node;
	{
		struct HeapCompare_f comp;
		__adjust_heap_AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___Node_____int__AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___Node____AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___HeapCompare_f_(
			&this->m_OpenList.m_array[0], 0, (int32)(openSize * 4 - 4) >> 2, last, comp);
	}
	this->m_OpenList.m_size = this->m_OpenList.m_size - 1;

	if (node->m_StateRep.IsSameState(this->m_pGoalA->m_StateRep) || node->m_StateRep.IsSameState(this->m_pGoalB->m_StateRep)) {
		// goal reached: the node replaces goal A, link the children back to a start
		RouteFreeNode(this, this->m_pGoalA);
		this->m_ui8SolutionLength = 1;
		this->m_pGoalA = node;
		if (node == this->m_pStartA || node == this->m_pStartB) {
			this->m_pStartA = this->m_pGoalA;
			this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
			return SEARCH_STATUS_SUCCEEDED;
		}
		RouteNode *nodeParent = node->m_pParent;
		nodeParent->m_pChild = node;
		for (;;) {
			RouteNode *grandParent = nodeParent->m_pParent;
			uint8 length = (uint8)(this->m_ui8SolutionLength + 1);
			this->m_ui8SolutionLength = length;
			if (length == 0xff) break;
			if (nodeParent == this->m_pStartA) {
				this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
				return SEARCH_STATUS_SUCCEEDED;
			}
			if (nodeParent == this->m_pStartB) {
				this->m_pStartA = nodeParent;
				this->m_eStatus = SEARCH_STATUS_SUCCEEDED;
				return SEARCH_STATUS_SUCCEEDED;
			}
			grandParent->m_pChild = nodeParent;
			nodeParent = grandParent;
		}
		this->m_eStatus = SEARCH_STATUS_FAILED;
		return SEARCH_STATUS_FAILED;
	}

	this->m_Successors.m_size = 0;
	if (!this->m_Map->GetSuccessors(*this, node->m_StateRep, node->m_G)) {
		for (uint32 i = 0; i != (uint32)this->m_Successors.m_size; i++) RouteFreeNode(this, this->m_Successors.m_array[i]);
		this->m_ClosedList.m_array[this->m_ClosedList.m_size] = node;
		this->m_eStatus = SEARCH_STATUS_OUT_OF_MEMORY;
		uint32 closedSize = this->m_ClosedList.m_size;
		this->m_Successors.m_size = 0;
		this->m_ClosedList.m_size = closedSize + 1;
		return SEARCH_STATUS_OUT_OF_MEMORY;
	}
	if (this->m_Successors.m_size != 0 && node->m_H < this->m_pBestSoFar->m_H - 0.5f) this->m_pBestSoFar = node;

	for (uint32 s = 0; s != (uint32)this->m_Successors.m_size; s++) {
		RouteNode *successor = this->m_Successors.m_array[s];
		bool keep = true;
		if (this->m_bSearchClosedList) {
			MAreal newg = successor->m_G;
			uint32 o = 0;
			for (; o != (uint32)this->m_OpenList.m_size; o++) {
				if (this->m_OpenList.m_array[o]->m_StateRep.IsSameState(this->m_Successors.m_array[s]->m_StateRep)) break;
			}
			if (o != (uint32)this->m_OpenList.m_size) {
				RouteNode *open = this->m_OpenList.m_array[o];
				if (open->m_G <= newg) {
					RouteFreeNode(this, this->m_Successors.m_array[s]);   // the open one is as good
					keep = false;
				} else {
					RouteFreeNode(this, open);
					// m_OpenList.erase(o), then make_heap
					uint32 size = this->m_OpenList.m_size;
					for (uint32 k = o; k + 1 < size; k++) this->m_OpenList.m_array[k] = this->m_OpenList.m_array[k + 1];
					this->m_OpenList.m_size = size - 1;
					struct HeapCompare_f comp;
					__make_heap_AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___Node_____AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___HeapCompare_f__AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass___Node____int_(
						&this->m_OpenList.m_array[0], &this->m_OpenList.m_array[size - 1], comp, nullptr, nullptr);
				}
			} else {
				uint32 c = 0;
				for (; c != (uint32)this->m_ClosedList.m_size; c++) {
					if (this->m_ClosedList.m_array[c]->m_StateRep.IsSameState(this->m_Successors.m_array[s]->m_StateRep)) break;
				}
				if (c != (uint32)this->m_ClosedList.m_size) {
					RouteNode *closed = this->m_ClosedList.m_array[c];
					if (closed->m_G <= newg + 0.005f) {
						RouteFreeNode(this, this->m_Successors.m_array[s]);
						keep = false;
					} else {
						RouteFreeNode(this, closed);
						// m_ClosedList.erase(c)
						uint32 size = this->m_ClosedList.m_size;
						for (uint32 k = c; k + 1 < size; k++) this->m_ClosedList.m_array[k] = this->m_ClosedList.m_array[k + 1];
						this->m_ClosedList.m_size = size - 1;
					}
				}
			}
		}
		if (keep) {
			successor = this->m_Successors.m_array[s];
			successor->m_pParent = node;
			MAreal toA = this->m_Map->StateDistanceEstimate(this->m_Successors.m_array[s]->m_StateRep, this->m_pGoalA->m_StateRep);
			MAreal toB = 999999.0f;
			if (this->m_numGoals == 2) toB = this->m_Map->StateDistanceEstimate(this->m_Successors.m_array[s]->m_StateRep, this->m_pGoalB->m_StateRep);
			this->m_Successors.m_array[s]->m_H = (toB < toA) ? toB : toA;   // min.s
			successor = this->m_Successors.m_array[s];
			successor->m_F = successor->m_G + successor->m_H;
			if (this->m_OpenList.m_size < 600) RouteOpenPush(this, this->m_Successors.m_array[s]);
			else this->m_eStatus = SEARCH_STATUS_OUT_OF_MEMORY;
		}
	}
	this->m_ClosedList.m_array[this->m_ClosedList.m_size] = node;
	uint32 closedSize = this->m_ClosedList.m_size;
	eSearchStatus status = this->m_eStatus;
	this->m_ClosedList.m_size = closedSize + 1;
	return status;
}

// 0x393508 AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::AddSuccessor
bool AISearchAStarClass_AISearchRouteFinderRoadMapClass__AISearchRouteFinderStateClass_::AddSuccessor(struct AISearchRouteFinderStateClass &State, MAreal gCost) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Node__14_29955 *newNode;
	// struct Node__14_29955 *address;
	// void *place;
	// size_t index;
	if (!((uint32)this->m_Successors.m_size < 10)) return true;
	RouteNode *newNode = RouteAllocateNode(this);
	if (newNode == nullptr) return false;
	newNode->m_StateRep = State;
	newNode->m_G = gCost;
	this->m_Successors.m_array[this->m_Successors.m_size] = newNode;
	this->m_Successors.m_size = this->m_Successors.m_size + 1;
	return true;
}

