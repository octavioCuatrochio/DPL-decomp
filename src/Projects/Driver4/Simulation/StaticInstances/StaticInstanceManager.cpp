// STATUS: PORTED fails (tester?): 0x26efe0 Initialise only when a manager observers m_size is garbage (PS2 16970913, port 2: tester clamps the garbage size), 0x26f4a0 Draw 1 in 100 trials a mapped pointer in CFramework_PS2 differs by 4 (mock pointer)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: tester: Initialise 2/100 trials: observers m_size garbage (PS2 huge value, tester/port clamps) -> observer array writes differ; Draw rare mapped pointer off by 4; code matches asm
// bucket: manual   PS2 file: Projects/Driver4/Simulation/StaticInstances/StaticInstanceManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/StaticInstanceManager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include <new>
#include <string.h>

// DataObservee<N>::RegisterObserver inlined on the PS2 (find, then append or update the user data)
template <class Observee> static void SIMRegisterObserver(Observee &observee, IDataObserver *observer, uintptr_t user_data) {
	SObserverData *first = &observee.m_observers.m_array[0];
	SObserverData *end = first + observee.m_observers.m_size;
	SObserverData *found = first;
	while (found != end && found->m_observer.m_pPointer != observer) {
		found++;
	}
	if (found == end) {
		found->m_observer.m_pPointer = observer;
		found->m_user_data = (void *)user_data;
		observee.m_observers.m_size = observee.m_observers.m_size + 1;
	} else {
		found->m_user_data = (void *)user_data;
	}
}

// 0x26ef08 StaticInstanceManager::~StaticInstanceManager
StaticInstanceManager::~StaticInstanceManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct StaticInstanceManager *pToCopy;
	// struct StaticInstanceManager *from;
	// struct StaticInstanceManager *p;
	// struct IDataObserver *from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;

  ((DataObservee_1_ *)(((DataObservee_1_ *)((AnimatedObjectDataManager *)(_7hamster_g_aSingletons[0x38])))))->DataObservee_1_::UnregisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))(this)});
  ((DataObservee_1_ *)(((DataObservee_1_ *)((RegionPhysicsDataManager *)(_7hamster_g_aSingletons[0x34])))))->DataObservee_1_::UnregisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))(this)});
  ((DataObservee_1_ *)(_7hamster_g_aSingletons[0x3e]))->DataObservee_1_::UnregisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))(this)});
  ((DataObservee_30_ *)(((DataObservee_30_ *)((InstanceDataManager *)(_7hamster_g_aSingletons[0x35])))))->DataObservee_30_::UnregisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))(this)});
  pfVar2 = (this->m_region).m_end.next;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  while (pfVar2 != &(this->m_region).m_end) {
    pfVar1 = pfVar2->next;
    ((static_inst__Region *)((static_inst__Region *)(pfVar2 + 1)))->~static_inst__Region();
    pfVar2 = pfVar1;
  }

  return;
}

// 0x26efe0 StaticInstanceManager::Initialise
void StaticInstanceManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// float cell_size;
	// struct CAutoPtr_InstanceDataModule_int_ *inst_first;
	// struct CAutoPtr_SceneDataModule_int_ *found_scene;
	// struct CAutoPtr_RegionPhysicsDataModule_int_ *found_physics;
	// uint32_t level;
	// struct StaticInstanceManager *pToCopy;
	// struct StaticInstanceManager *from;
	// struct StaticInstanceManager *p;
	// struct IDataObserver *from;
	// struct SObserverData obs;
	// struct SObserverData observer;
	// size_t index;
	// struct SpoolEvent event;
	// struct CAutoPtr_InstanceDataModule_int_ &rhs;
	// struct CAutoPtr_InstanceDataModule_int_ &from;
	// struct InstanceDataModule *p;
	// struct IChunkDataModule *from;
	// union RegionId id;
	// struct CAutoPtr_RegionPhysicsDataModule_int_ &rhs;
	// struct CAutoPtr_RegionPhysicsDataModule_int_ &from;
	// struct RegionPhysicsDataModule *p;
	// struct SpoolEvent__96_9787 event;
	// struct CAutoPtr_SceneDataModule_int_ &rhs;
	// struct CAutoPtr_SceneDataModule_int_ &from;
	// struct SceneDataModule *p;
	// struct InteriorSceneDataModule *p;
	// struct InteriorSceneDataModule *from;
	float bounding_radius = 768.0f;
	for (int level = 0; level != 0x10; level++) {
		float cutoff = SDrawHelper::GetCutoffDistance(bounding_radius);
		bounding_radius = bounding_radius * 0.5f;
		_11static_inst_g_quadtree_cell_level_to_draw_distance[level] = cutoff;
	}
	m_room_drawn_mask = 1;
	m_spooling_config.m_region_id.xz = 0xffffffff;
	m_interior = nullptr;
	m_spooling_config.m_scene_data.m_quad_tree = nullptr;
	m_spooling_config.m_instance_data = nullptr;
	m_spooling_config.m_physics_broadphase = nullptr;
	InstanceDataManager *instanceManager = (InstanceDataManager *)_7hamster_g_aSingletons[0x35];
	SIMRegisterObserver(static_cast<DataObservee_30_ &>(*instanceManager), this, 0);
	SceneDataManager *sceneManager = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
	SIMRegisterObserver(static_cast<DataObservee_1_ &>(*sceneManager), this, 2);
	RegionPhysicsDataManager *physicsManager = (RegionPhysicsDataManager *)_7hamster_g_aSingletons[0x34];
	SIMRegisterObserver(static_cast<DataObservee_1_ &>(*physicsManager), this, 1);
	AnimatedObjectDataManager *animatedManager = (AnimatedObjectDataManager *)_7hamster_g_aSingletons[0x38];
	SIMRegisterObserver(static_cast<DataObservee_1_ &>(*animatedManager), this, 3);
	// replay the modules that are already registered
	size_t numInstance = instanceManager->m_module.m_size;
	size_t numPhysics = physicsManager->m_module.m_size;
	size_t numScene = sceneManager->m_scene_data.m_size;
	for (size_t i = 0; i != numInstance; i++) {
		InstanceDataModule *instanceModule = instanceManager->m_module.m_array[i].m_pPointer;
		if (instanceModule->m_instance_data == nullptr) {
			continue;
		}
		uint32_t region_id = instanceModule->m_instance_data->m_region_id.xz;
		SpoolEvent instanceEvent;
		instanceEvent.m_event_type = ESpoolEvent_Registered;
		instanceEvent.m_module.m_pPointer = instanceModule;
		this->OnDataEvent(&instanceEvent, (void *)0);
		for (size_t j = 0; j != numPhysics; j++) {
			RegionPhysicsDataModule *physicsModule = physicsManager->m_module.m_array[j].m_pPointer;
			if (physicsModule->m_physics == nullptr) {
				continue;
			}
			BPstatics *broadphase = dpl_ptr32<BPstatics>(physicsModule->m_physics->_anon0.m_PhysicsBPstatics);
			uint32_t physics_id = ((uint32_t)(uint16_t)broadphase->m_IndexZ << 16) | (uint16_t)broadphase->m_IndexX;
			if (physics_id == region_id) {
				SpoolEvent physicsEvent;
				physicsEvent.m_event_type = ESpoolEvent_Registered;
				physicsEvent.m_module.m_pPointer = physicsModule;
				this->OnDataEvent(&physicsEvent, (void *)1);
				break;
			}
		}
		if (region_id == 0xfffdfffdu) {
			InteriorSceneDataModule *interiorModule = sceneManager->m_interior_scene_data.m_pPointer;
			if (interiorModule->m_scene_data != nullptr && interiorModule->m_scene_data->m_region_id.xz == region_id) {
				SpoolEvent__96_9787 interiorEvent;
				interiorEvent.m_event_type = ESpoolEvent_Registered;
				interiorEvent.m_module.m_pPointer = interiorModule;
				interiorEvent.m_module_type = EFactoryType_InteriorSceneDataModule;
				this->OnDataEvent(&interiorEvent, (void *)2);
			}
		} else {
			for (size_t k = 0; k != numScene; k++) {
				SceneDataModule *sceneModule = sceneManager->m_scene_data.m_array[k].m_pPointer;
				if (sceneModule->m_scene_data == nullptr) {
					continue;
				}
				uint32_t scene_id = ((uint32_t)(uint16_t)sceneModule->m_scene_data->m_indexZ << 16) | (uint16_t)sceneModule->m_scene_data->m_indexX;
				if (scene_id == region_id) {
					SpoolEvent__96_9787 sceneEvent;
					sceneEvent.m_event_type = ESpoolEvent_Registered;
					sceneEvent.m_module.m_pPointer = sceneModule;
					sceneEvent.m_module_type = EFactoryType_SceneDataModule;
					this->OnDataEvent(&sceneEvent, (void *)2);
					break;
				}
			}
		}
	}
}

// 0x26f4a0 StaticInstanceManager::Draw
void StaticInstanceManager::Draw(MAm4ref camera_to_world, struct CAutoPtr_IViewport_Draw_int_ viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct static_inst__DrawScene draw_scene;
	// struct fuz__fixed_vector_static_inst__DrawOrder__11__ri__fuz_container_failure_policy_ region_draw_order;
	// struct DrawOrder *r;
	// size_t index;
	// size_t size;
	static_inst__DrawScene draw_scene(camera_to_world, viewport);
	phResetInstanceTransformCacheLock();
	fuz__fixed_vector_static_inst__DrawOrder__11__ri__fuz_container_failure_policy_ region_draw_order;
	region_draw_order.m_size = 0;
	GetRegionDrawOrder(AP_VEC<MAv4ref>(draw_scene.m_camera_to_world.m_Matrix.col[3]), region_draw_order);
	draw_scene.SetQuadTreeChildOrder();
	if (m_interior != nullptr) {
		m_interior->Draw(draw_scene);
	}
	bool bDrawAll = m_interior == nullptr || !((int)draw_scene.m_room[0] < 0);
	size_t numRegions = region_draw_order.m_size;
	if (bDrawAll) {
		for (size_t i = 0; i != numRegions; i++) {
			region_draw_order.m_array[i].m_region->Draw(draw_scene);
		}
	} else {
		for (size_t i = 0; i != numRegions; i++) {
			if (region_draw_order.m_array[i].m_region->Intersects(AP_VEC<MAv4ref>(draw_scene.m_camera_to_world.m_Matrix.col[3]), 30.0f)) {
				draw_scene.m_shadows_only = true;
				region_draw_order.m_array[i].m_region->Draw(draw_scene);
				draw_scene.m_shadows_only = false;
			}
		}
	}
	m_room_drawn_mask = draw_scene.m_room_drawn_mask;
	// the fixed_vector destructor (DrawOrder has none): nothing
	if (draw_scene.m_inst_batch.m_num_instances != 0) {
		draw_scene.m_inst_batch.SendBatch();
	}
}

// 0x26f650 StaticInstanceManager::OnDataEvent
void StaticInstanceManager::OnDataEvent(void *event_data, void *observer_user_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IChunkDataModule *p;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// union RegionId id;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	SpoolEvent__96_9787 *event = (SpoolEvent__96_9787 *)event_data;
	uintptr_t user = (uintptr_t)observer_user_data;
	typedef fixed_node_static_inst__Region_fuz__fixed_list_node_pointers_ RegionNode;
	if (user == 1) {
		// RegionPhysicsDataModule
		if (event->m_event_type == ESpoolEvent_Registered) {
			RegionPhysicsDataModule *module = (RegionPhysicsDataModule *)event->m_module.m_pPointer;
			m_spooling_config.m_physics_broadphase = dpl_ptr32<BPstatics>(module->m_physics->_anon0.m_PhysicsBPstatics);
			BPstatics *broadphase = m_spooling_config.m_physics_broadphase;
			m_spooling_config.m_region_id.xz = ((uint32_t)(uint16_t)broadphase->m_IndexZ << 16) | (uint16_t)broadphase->m_IndexX;
		}
	} else if (user == 0) {
		// InstanceDataModule
		if (event->m_event_type == ESpoolEvent_Registered) {
			InstanceDataModule *module = (InstanceDataModule *)event->m_module.m_pPointer;
			m_spooling_config.m_instance_data = module->m_instance_data;
			m_spooling_config.m_region_id.xz = m_spooling_config.m_instance_data->m_region_id.xz;
		} else if (event->m_event_type == 1) {
			InstanceDataModule *module = (InstanceDataModule *)event->m_module.m_pPointer;
			uint32_t region_id = module->m_instance_data->m_region_id.xz;
			struct fixed_list_node_pointers *end = &m_region.m_end;
			struct fixed_list_node_pointers *node = m_region.m_end.next;
			while (node != end) {
				RegionNode *regionNode = static_cast<RegionNode *>(node);
				if (regionNode->value.m_config.m_region_id.xz == region_id) {
					if (m_interior == &regionNode->value) {
						m_interior = nullptr;
					}
					// fixed_list::erase inlined: unlink, destroy, put the node on the free list
					struct fixed_list_node_pointers *prev = node->prev;
					struct fixed_list_node_pointers *next = node->next;
					prev->next = next;
					next->prev = prev;
					regionNode->value.~static_inst__Region();
					node->prev = m_region.m_allocator.m_next_free;
					m_region.m_allocator.m_next_free = node;
					size_t size = m_region.m_allocator.m_size;
					m_region.m_allocator.m_num_freed = m_region.m_allocator.m_num_freed + 1;
					m_region.m_allocator.m_size = size - 1;
					break;
				}
				node = node->next;
			}
		}
	} else if (user == 2) {
		// SceneDataModule / InteriorSceneDataModule
		if (event->m_event_type == ESpoolEvent_Registered) {
			if (event->m_module_type == EFactoryType_SceneDataModule) {
				SceneDataModule *module = (SceneDataModule *)event->m_module.m_pPointer;
				m_spooling_config.m_scene_data.m_quad_tree = module->m_scene_data;
				QuadTree *quadTree = m_spooling_config.m_scene_data.m_quad_tree;
				m_spooling_config.m_region_id.xz = ((uint32_t)(uint16_t)quadTree->m_indexZ << 16) | (uint16_t)quadTree->m_indexX;
			} else if (event->m_module_type == EFactoryType_InteriorSceneDataModule) {
				InteriorSceneDataModule *module = (InteriorSceneDataModule *)event->m_module.m_pPointer;
				m_spooling_config.m_scene_data.m_interior = module->m_scene_data;
				m_spooling_config.m_region_id.xz = m_spooling_config.m_scene_data.m_interior->m_region_id.xz;
			}
		}
	} else if (user == 3) {
		// AnimatedObjectDataModule
		if (event->m_event_type == ESpoolEvent_Registered) {
			AnimatedObjectDataModule *module = (AnimatedObjectDataModule *)event->m_module.m_pPointer;
			struct fixed_list_node_pointers *end = &m_region.m_end;
			for (struct fixed_list_node_pointers *node = m_region.m_end.next; node != end; node = node->next) {
				static_cast<RegionNode *>(node)->value.StartAnimatedObjects(module->m_header->m_container_id);
			}
		}
	}
	// a region is complete when the spooling config has all its parts
	bool bComplete = false;
	if (m_spooling_config.m_region_id.xz != 0xffffffffu && m_spooling_config.m_scene_data.m_quad_tree != nullptr && m_spooling_config.m_instance_data != nullptr) {
		if (m_spooling_config.m_instance_data->m_non_physical == 0) {
			bComplete = true;
		} else if (m_spooling_config.m_physics_broadphase != nullptr) {
			bComplete = true;
		}
	}
	if (bComplete) {
		// the temporary Region is destroyed right after it is copied into the list
		alignas(static_inst__Region) unsigned char tempStorage[sizeof(static_inst__Region)];
		static_inst__Region *temp = new (tempStorage) static_inst__Region();
		struct fixed_list_node_pointers *newNode = m_region.m_allocator.allocate(*temp);
		newNode->next = &m_region.m_end;
		newNode->prev = m_region.m_end.prev;
		m_region.m_end.prev->next = newNode;
		m_region.m_end.prev = newNode;
		temp->~static_inst__Region();
		RegionNode *lastNode = static_cast<RegionNode *>(m_region.m_end.prev);
		lastNode->value.Initialise(m_spooling_config);
		lastNode = static_cast<RegionNode *>(m_region.m_end.prev);
		if (lastNode->value.m_region_type == ERegionType_Interior) {
			m_interior = &lastNode->value;
		}
		m_spooling_config.m_physics_broadphase = nullptr;
		m_spooling_config.m_region_id.xz = 0xffffffff;
		m_spooling_config.m_scene_data.m_quad_tree = nullptr;
		m_spooling_config.m_instance_data = nullptr;
	}
}

// 0x26f920 StaticInstanceManager::ReenableInstances
void StaticInstanceManager::ReenableInstances(union RegionId region_id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  
  pfVar3 = &(this->m_region).m_end;
  pfVar2 = (this->m_region).m_end.next;
  if (pfVar2 != pfVar3) {
    pfVar1 = pfVar2[1].prev;
    while( true ) {
      if (pfVar1 == (fixed_list_node_pointers *)region_id.xz) {
        ((fixed_node_static_inst__Region_fuz__fixed_list_node_pointers_ *)(pfVar2))->value.static_inst__Region::ReenableInstances();
        pfVar2 = pfVar2->next;
      }
      else {
        pfVar2 = pfVar2->next;
      }
      if (pfVar2 == pfVar3) break;
      pfVar1 = pfVar2[1].prev;
    }
  }
  return;
}

// 0x26f980 StaticInstanceManager::GetRegionDrawOrder
void StaticInstanceManager::GetRegionDrawOrder(MAv4ref camera_position, struct fuz__fixed_vector_static_inst__DrawOrder__11__ri__fuz_container_failure_policy_ &region_draw_order) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct DrawOrder draw_order;
	// struct DrawOrder *i;
	// MAreal result;
	// size_t index;
	typedef fixed_node_static_inst__Region_fuz__fixed_list_node_pointers_ RegionNode;
	struct fixed_list_node_pointers *end = const_cast<struct fixed_list_node_pointers *>(&m_region.m_end);
	for (struct fixed_list_node_pointers *node = m_region.m_end.next; node != end; node = node->next) {
		static_inst__Region *region = &static_cast<RegionNode *>(node)->value;
		if (region->m_region_type == ERegionType_Interior) {
			continue;
		}
		MAv4 centre = region->GetCentre();
		float *c = AP_F4(centre.m_Vector);
		float *cam = AP_F4(camera_position.m_Vector);
		float dx = c[0] - cam[0];
		float dy = c[1] - cam[1];
		float dz = c[2] - cam[2];
		DrawOrder draw_order;
		draw_order.m_dist_sq = dx * dx + dy * dy;
		draw_order.m_dist_sq = draw_order.m_dist_sq + dz * dz;
		// first entry whose distance is greater than the new one (c.olt.s: false for NaN)
		size_t at = 0;
		size_t size = region_draw_order.m_size;
		while (at != size && !(draw_order.m_dist_sq < region_draw_order.m_array[at].m_dist_sq)) {
			at++;
		}
		draw_order.m_region = region;
		region_draw_order.insert(&region_draw_order.m_array[0] + at, draw_order);
	}
}

// 0x26fab0 StaticInstanceManager::Step
void StaticInstanceManager::Step() {
                    /* end of inlined section */
  return;
}

// 0x26fab8 StaticInstanceManager::FindInstances
bool StaticInstanceManager::FindInstances(MAv4ref where, MAreal radius, struct static_inst__IFindInstances &find_results) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	auto *find_results__p = &find_results;
  unsigned __int128 auVar1;
  bool bVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  auVar1 = (unsigned __int128)0x0;
  pfVar4 = &(this->m_region).m_end;
                    /* end of inlined section */
  pfVar3 = (this->m_region).m_end.next;
  if (pfVar3 != pfVar4) {
    do {
      bVar2 = ((static_inst__Region *)((static_inst__Region *)(pfVar3 + 1)))->static_inst__Region::FindInstances(AP_VEC<MAv4ref>((auVar1 | (unsigned __int128)where.m_Vector)), radius, *(find_results__p));
      if (!bVar2) {
        return false;
      }
      pfVar3 = pfVar3->next;
    } while (pfVar3 != pfVar4);
  }
  return true;
}

// 0x26fb40 StaticInstanceManager::IsModelVisible
bool StaticInstanceManager::IsModelVisible(struct CAutoPtr_IViewport_Draw_int_ viewport, struct SInstanceBase *instance) {
  bool isModelVisible;
  
  isModelVisible = ((CPS2Viewport *)(viewport.m_pPointer))->IsModelVisible(instance);
  return isModelVisible;
}

