// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/TaskManager/CTaskManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/TaskManager/CTaskManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// fixed_list::push_back(task) as inlined by the PS2 (no capacity check).
static void ctm_push_back(CTaskManager *self, ITask *pTask, ITaskParam *pParam, uint32 uParam, bool bAdopt) {
	auto &list = self->m_tasks._M_c;
	using Node = fuz_inline::node_t<decltype(list)>;
	Node *node = fuz_inline::node_of<Node>(list.m_allocator.m_next_free);
	fixed_list_node_pointers *l = fuz_inline::links(node);
	STask task;
	task.pTask = pTask;
	task.pParam = pParam;
	task.uParam = uParam;
	task.bAdopt = bAdopt;
	if (list.m_allocator.m_num_freed != 0) {
		fixed_list_node_pointers *nextFree = l->prev;
		node->value = task;
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed - 1;
	} else {
		node->value = task;
		list.m_allocator.m_next_free = fuz_inline::links(node + 1);
	}
	list.m_allocator.m_size = list.m_allocator.m_size + 1;
	l->prev = list.m_end.prev;
	l->next = &list.m_end;
	list.m_end.prev->next = l;
	list.m_end.prev = l;
}

// 0x2bc3a8 CTaskManager::~CTaskManager
CTaskManager::~CTaskManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CTaskManager__STask_100_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
                    /* end of inlined section */
  pfVar2 = &(this->m_tasks)._M_c.m_end;

  pfVar1 = (this->m_tasks)._M_c.m_end.next;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }

  return;
}

// 0x2bc410 CTaskManager::AddTask
void CTaskManager::AddTask(struct CAutoPtr_ITask_int_ piTask) {
	// locals in the PS2 build (incl. inlined callees):
	// STask task;
	// struct fixed_node_CTaskManager__STask_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_CTaskManager__STask_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	ctm_push_back(this, piTask.m_pPointer, nullptr, 0, false);}

// 0x2bc4c8 CTaskManager::AddTask
void CTaskManager::AddTask(struct CAutoPtr_ITaskParam_int_ piTask, int uParam) {
	// locals in the PS2 build (incl. inlined callees):
	// STask task;
	// struct fixed_node_CTaskManager__STask_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_CTaskManager__STask_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	ctm_push_back(this, nullptr, piTask.m_pPointer, (uint32)uParam, false);}

// 0x2bc580 CTaskManager::AddTask_Adopt
void CTaskManager::AddTask_Adopt(struct CAutoPtr_ITask_int_ piTask) {
	// locals in the PS2 build (incl. inlined callees):
	// STask task;
	// struct fixed_node_CTaskManager__STask_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_CTaskManager__STask_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	ctm_push_back(this, piTask.m_pPointer, nullptr, 0, true);}

// 0x2bc640 CTaskManager::Step
void CTaskManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// struct fixed_list_node_pointers *new_front;
	// struct fixed_list_node_pointers *p;
	auto &list = this->m_tasks._M_c;
	using Node = fuz_inline::node_t<decltype(list)>;
	if (list.m_allocator.m_size == 0) {
		return;
	}
	fixed_list_node_pointers *p = list.m_end.next;
	while (true) {
		STask &task = fuz_inline::value<Node>(p);
		bool done;
		if (task.pParam == nullptr) {
			done = task.pTask->AreYouDoneYet();
		} else {
			done = task.pParam->AreYouDoneYet((int)task.uParam);
		}
		if (!done) {
			break;
		}
		if (task.bAdopt == false) {
			p = list.m_end.next;
		} else if (task.pParam == nullptr) {
			void_hamster__SHamsterDelete d;
			d.operator()(task.pTask);
			p = list.m_end.next;
		} else {
			void_hamster__SHamsterDelete d;
			d.operator()(task.pParam);
			p = list.m_end.next;
		}
		fixed_list_node_pointers *next = p->next;
		p->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = p;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = list.m_allocator.m_size - 1;
		next->prev = &list.m_end;
		list.m_end.next = next;
		if (list.m_allocator.m_size == 0) {
			return;
		}
		p = list.m_end.next;
	}}

// 0x2bd688 CTaskManager::AreYouDoneYet
bool CTaskManager::AreYouDoneYet() {
                    /* end of inlined section */
  return (this->m_tasks)._M_c.m_allocator.m_size == 0;
}

