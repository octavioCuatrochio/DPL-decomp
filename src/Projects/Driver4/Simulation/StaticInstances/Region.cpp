// STATUS: PORTED
// note (retest 2026-12-11, ticked per policy; code matches asm): remaining FAILs are tester gaps: tester: 0x26e1b0 DrawInteriorRooms: test world types m_config.m_scene_data as QuadTree (obj6 QuadTree m_instance_size=0 at PS2 +0x10) but port reads SInteriorHeader::m_num_rooms (PS2 +0x10, PC layout differs): trial 90 PS2 returns normally, port crash. Port matches asm. All other funcs PASS/UNTESTED(PS2 crash: StartAnimatedObjects 0x26d970, DrawInstance 0x26e378, ReenableInstances 0x26eec0)
// bucket: broken   PS2 file: Projects/Driver4/Simulation/StaticInstances/Region.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/Region.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"

// World matrix of a static instance (rotation-only for flagged instances, physics transform otherwise).
static MAm4 region_instance_transform(struct static_inst__Instance *inst) {
	MAm4 m;
	if ((int)inst->m_position_x < 0) {
		m = inst->GetRotationOnlyTransform();
	} else {
		float *p = phInstanceTransform(inst);
		memcpy(&m, p, sizeof(MAm4));
	}
	return m;
}

// 2^level as the PS2 computes it (1 << level, converted to float)
static float region_level_count(uint16_t level) {
	return (float)(uint32_t)(1u << (level & 0x1f));
}

// 0x26d970 static_inst::Region::StartAnimatedObjects
void static_inst__Region::StartAnimatedObjects(uint32_t container_id) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t index;
	// struct static_inst__Instance *first;
	// struct static_inst__Instance *last;
  ushort uVar1;
  InstanceDataHeader *pIVar2;
  static_inst__Instance *pIVar3;
  static_inst__Instance *pIVar4;
  uint32_t index;

  pIVar2 = (this->m_config).m_instance_data;
  uVar1 = pIVar2->m_smashable;
  index = (uint32_t)(ushort)pIVar2->m_anim_static;
  pIVar4 = dpl_ptr32<static_inst__Instance>(pIVar2->m_instances);
  for (pIVar3 = pIVar4 + (ushort)pIVar2->m_anim_static; pIVar3 != pIVar4 + uVar1; pIVar3 = pIVar3 + 1) {
    this->AnimateInstanceIfContinuous(pIVar3, index, container_id);
    index = index + 1;
  }
  pIVar2 = (this->m_config).m_instance_data;
  index = (uint32_t)(ushort)pIVar2->m_anim_smashable;
  pIVar3 = dpl_ptr32<static_inst__Instance>(pIVar2->m_instances) + (ushort)pIVar2->m_non_physical;
  pIVar4 = dpl_ptr32<static_inst__Instance>(pIVar2->m_instances) + (ushort)pIVar2->m_anim_smashable;
  if (pIVar4 == pIVar3) {
    pIVar2 = (this->m_config).m_instance_data;
  }
  else {
    do {
      this->AnimateInstanceIfContinuous(pIVar4, index, container_id);
      pIVar4 = pIVar4 + 1;
      index = index + 1;
    } while (pIVar4 != pIVar3);
    pIVar2 = (this->m_config).m_instance_data;
  }
  uVar1 = pIVar2->m_num_instances;
  index = (uint32_t)(ushort)pIVar2->m_anim_non_physical;
  pIVar4 = dpl_ptr32<static_inst__Instance>(pIVar2->m_instances);
  for (pIVar3 = pIVar4 + (ushort)pIVar2->m_anim_non_physical; pIVar3 != pIVar4 + uVar1; pIVar3 = pIVar3 + 1) {
    this->AnimateInstanceIfContinuous(pIVar3, index, container_id);
    index = index + 1;
  }
  return;
}

// 0x26da88 static_inst::Region::AnimateInstanceIfContinuous
void static_inst__Region::AnimateInstanceIfContinuous(struct static_inst__Instance *inst, uint32_t index, uint32_t container_id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimData *anim_obj_data;
	AnimatedObjectManager *mgr = (AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a];
	bool animate = false;
	AnimData *anim_obj_data = nullptr;
	if (((this->m_instance_state.m_disabled.m_bits[index >> 5] >> (index & 0x1f)) & 1) == 0) {
		uint16_t handle = (uint16_t)(inst->m_position_y >> 16);
		if (container_id == 0xffffffffu || container_id == (uint32_t)(handle >> 10)) {
			PI_MODEL_HANDLE model_handle;
			model_handle.handle_m = ((uint32_t)(handle >> 10) << 16) | (handle & 0x3ff);
			if (mgr->FindAnimatedObjectData(model_handle, anim_obj_data)) {
				uint8_t hi = anim_obj_data->m_type >> 4;
				uint8_t lo = anim_obj_data->m_type & 0xf;
				if (hi == 2 || hi == 1 || lo == 2 || lo == 1) animate = true;
			}
		}
	}
	if (animate) {
		struct RuntimeInstRef inst_ref;
		inst_ref.m_region = this;
		inst_ref.m_index = index;
		struct Handle__183_10039 h = mgr->CreateAnimatedProp(inst_ref, 1);
		mgr->Play(h);
	}
}

// 0x26dbc0 static_inst::Region::Draw
void static_inst__Region::Draw(struct static_inst__DrawScene &draw_scene) {
	// locals in the PS2 build (incl. inlined callees):
	// struct InteriorFrustum frustum;
	// struct MAv4 start_point;
	this->m_draw_scene = &draw_scene;
	ERegionType type = this->m_region_type;
	if ((int)type < 0) return;
	if ((int)type < 2) {
		QuadTree *qt = this->m_config.m_scene_data.m_quad_tree;
		float cx = AP_F4(draw_scene.m_camera_to_world.m_Matrix.col[3])[0];
		float cz = AP_F4(draw_scene.m_camera_to_world.m_Matrix.col[3])[2];
		float ox = 0.0f - (cx - qt->m_minX);
		float oz = 0.0f - (cz - qt->m_minZ);
		AP_SET4(draw_scene.m_region_origin, ox, 0.0f, oz, 0.0f);
		this->DrawThisAndKids(dpl_ptr32<Node__15_11003>(this->m_config.m_scene_data.m_quad_tree->_anon0.m_quad_tree));
	} else if (type == ERegionType_Interior) {
		draw_scene.ClearInteriorData();
		SInteriorHeader *interior = this->m_config.m_scene_data.m_interior;
		float *cam = AP_F4(draw_scene.m_camera_to_world.m_Matrix.col[3]);
		float ox = 0.0f - (cam[0] - interior->m_worldX);
		float oz = 0.0f - (cam[2] - interior->m_worldZ);
		AP_SET4(draw_scene.m_region_origin, ox, 0.0f, oz, -1.0f);
		struct InteriorFrustum frustum(draw_scene.m_viewport);
		int pass = 0;
		do {
			struct MAv4 start_point;
			float *sp = AP_F4(start_point);
			float *fwd = AP_F4(draw_scene.m_camera_forward);
			if (pass == 0) {
				sp[0] = cam[0];
				sp[1] = cam[1];
				sp[2] = cam[2];
				sp[3] = cam[3];
			} else {
				sp[0] = cam[0] - fwd[0] * 0.5f;
				sp[1] = cam[1] - fwd[1] * 0.5f;
				sp[2] = cam[2] - fwd[2] * 0.5f;
				sp[3] = cam[3] - fwd[3] * 0.5f;
			}
			pass++;
			uint32 room_index = this->m_config.m_scene_data.m_interior->GetNextRoomPointIsIn(start_point, 0);
			for (;;) {
				if ((int)this->m_draw_scene->m_room[room_index] < 0) {
					this->NavigateInteriorPortals(room_index, frustum);
				}
				if (room_index == 0) break;
				room_index = this->m_config.m_scene_data.m_interior->GetNextRoomPointIsIn(start_point, room_index);
				if (room_index == 0) break;
			}
		} while (pass < 2);
		((IOccluderManager *)_7hamster_g_aSingletons[7])->SetCurrentCameraRoomMask(draw_scene.m_room_drawn_mask);
		this->DrawInteriorRooms();
	}
}

// 0x26de30 static_inst::Region::DrawThisAndKids
void static_inst__Region::DrawThisAndKids(struct Node__15_11003 *node) {
	// locals in the PS2 build (incl. inlined callees):
	// ELodType lod;
	// MAreal nearest_point;
	ELodType lod = LT_ZERO;
	MAreal nearest_point = 0.0f;
	float cell_size = this->m_config.m_scene_data.m_quad_tree->m_region_size / region_level_count(node->m_level);
	if (!this->IsInFrustum(cell_size, node, lod, nearest_point)) return;
	if (this->m_draw_scene->m_shadows_only != false) lod = LT_SHADOW;
	uint16_t sublist = node->m_instance_sublist.m_listbase_and_length;
	uint32_t count = sublist >> 12;
	uint32_t base = sublist & 0xfff;
	for (uint32_t i = 0; i < count; i++) {
		QuadTree *qt = this->m_config.m_scene_data.m_quad_tree;
		uint32_t instance_index = *(uint32_t *)(dpl_ptr32<uint8>(qt->_anon4.m_instance) + base * qt->m_instance_size);
		if (((this->m_instance_state.m_disabled.m_bits[instance_index >> 5] >> (instance_index & 0x1f)) & 1) == 0) {
			this->DrawInstance(instance_index, lod, nearest_point, 0);
		}
		base++;
	}
	unsigned int *child_order = this->m_draw_scene->m_child_order;
	Node__15_11003 *nodes = dpl_ptr32<Node__15_11003>(this->m_config.m_scene_data.m_quad_tree->_anon0.m_quad_tree);
	for (int k = 0; k < 4; k++) {
		unsigned short child = node->m_quad[child_order[k]];
		if (child != 0) this->DrawThisAndKids(nodes + child);
	}
}

// 0x26dfd0 static_inst::Region::NavigateInteriorPortals
void static_inst__Region::NavigateInteriorPortals(uint32_t room_index, struct InteriorFrustum &frustum) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SInteriorRoom *room;
	// struct SInteriorPortal *portal;
	// struct MAm4 portal_corners;
	if (!(this->m_draw_scene->m_draw_depth < 0x15)) return;
	this->m_draw_scene->SetRoomToDraw(room_index, frustum.m_nearest_corner);
	SInteriorHeader *interior = this->m_config.m_scene_data.m_interior;
	SInteriorRoom *rooms = dpl_ptr32<SInteriorRoom>(interior->m_room);
	SInteriorPortal *portal = dpl_ptr32<SInteriorPortal>(interior->m_portal) + rooms[room_index].m_portal_offset;
	SInteriorPortal *portal_end = portal + rooms[room_index].m_num_portals;
	for (; portal != portal_end; portal++) {
		MAm4 portal_corners = portal->GetPortalCorners();
		bool process = true;
		if (room_index == 0) {
			struct MAv4 box[8];
			for (int k = 0; k < 4; k++) {
				AP_COPY4(box[k], portal_corners.m_Matrix.col[k]);
				AP_COPY4(box[k + 4], portal_corners.m_Matrix.col[k]);
			}
			process = this->m_draw_scene->m_viewport.m_pPointer->IsBoxVisible(box, true, false, 0xffffffffu);
		}
		if (process) {
			struct InteriorFrustum sub_frustum(frustum, portal_corners);
			if (!sub_frustum.m_empty) {
				((IOccluderManager *)_7hamster_g_aSingletons[7])->AddAntiOccluder(portal_corners, 1u << (portal->m_target_room & 0x1f));
				this->m_draw_scene->m_draw_depth = this->m_draw_scene->m_draw_depth + 1;
				this->NavigateInteriorPortals(portal->m_target_room, sub_frustum);
				this->m_draw_scene->m_draw_depth = this->m_draw_scene->m_draw_depth - 1;
			}
		}
	}
}

// 0x26e1b0 static_inst::Region::DrawInteriorRooms
void static_inst__Region::DrawInteriorRooms() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t room_index;
	// ELodType lod;
	if (this->m_config.m_scene_data.m_interior->m_num_rooms == 0) return;
	uint32_t room_index = 0;
	do {
		uint32_t room_value = this->m_draw_scene->m_room[room_index];
		if ((int)room_value >= 0) {
			float distance_to_camera = (float)(int)(room_value & 0x7fffffffu);
			ELodType lod = SDrawHelper::GetLod(distance_to_camera, 200.0f);
			if (lod == LT_LOW) lod = LT_HIGH;
			if (this->m_draw_scene->m_night_time_lod != false) lod = (ELodType)(lod | LT_NIGHT);
			if (this->m_draw_scene->m_shadow_lod != false) lod = (ELodType)(lod | LT_SHADOW);
			uint32_t num = dpl_ptr32<SInteriorRoom>(this->m_config.m_scene_data.m_interior->m_room)[room_index].m_num_instance_indices;
			for (uint32_t i = 0; i < num; i++) {
				SInteriorHeader *interior = this->m_config.m_scene_data.m_interior;
				SInteriorRoom *room = dpl_ptr32<SInteriorRoom>(interior->m_room) + room_index;
				uint16_t raw = dpl_ptr32<uint16_t>(interior->m_instance_indices)[room->m_instance_index_offset + i];
				uint32_t instance_index = raw & 0x3fff;
				if (((this->m_instance_state.m_disabled.m_bits[instance_index >> 5] >> (instance_index & 0x1f)) & 1) == 0) {
					this->DrawInstance(instance_index, lod, distance_to_camera, room_index);
				}
			}
		}
		room_index++;
	} while (room_index < this->m_config.m_scene_data.m_interior->m_num_rooms);
}

// 0x26e378 static_inst::Region::DrawInstance
void static_inst__Region::DrawInstance(uint32_t instance_index, ELodType lod, MAreal nearest_point, uint32_t room_index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SLitStaticInstance lit_instance;
	InstanceDataHeader *header = this->m_config.m_instance_data;
	static_inst__Instance *inst = dpl_ptr32<static_inst__Instance>(header->m_instances) + instance_index;
	if (_11static_inst_g_max_shadow_distance < nearest_point) lod = (ELodType)(lod & ~LT_SHADOW);
	bool animated = false;
	if (instance_index < (ushort)header->m_anim_static) {
		animated = true;
	} else if (!(instance_index < (ushort)header->m_non_physical)) {
		if (instance_index < (ushort)header->m_anim_non_physical) animated = true;
	}
	if (!animated && nearest_point < _11static_inst_g_light_props_max_distance) {
		struct SLitStaticInstance lit_instance;
		memset(&lit_instance, 0, sizeof(lit_instance));
		lit_instance.hModel.handle_m = 0xccccccccu;
		AP_SET4(lit_instance.colour, 1.0f, 1.0f, 1.0f, 0.0f);
		lit_instance.roomMask = 1;
		lit_instance.distanceFromCamera = 0.0f;
		lit_instance.whichSubstance = 0;
		MAm4 world = region_instance_transform(inst);
		lit_instance.mtxWorldTransform = world;
		lit_instance.roomMask = 1u << (room_index & 0x1f);
		lit_instance.eLOD = (ELodType)(lod | LT_CAMERADISTANCESET);
		uint16_t h = (uint16_t)(inst->m_position_y >> 16);
		lit_instance.hModel.handle_m = ((uint32_t)(h >> 10) << 16) | (h & 0x3ff);
		lit_instance.fAlpha = 1.0f;
		lit_instance.whichSubstance = 0;
		lit_instance.distanceFromCamera = nearest_point;
		struct MAv4 where;
		AP_COPY4(where, world.m_Matrix.col[3]);
		LightingEnvironment *env = (LightingEnvironment *)_7hamster_g_aSingletons[0x5c];
		env->Illuminate(where, lit_instance);
		float fade_start = _11static_inst_g_light_props_max_distance - _11static_inst_g_light_props_fadeout_dist;
		if (fade_start < nearest_point) {
			float t = (nearest_point - _11static_inst_g_light_props_fadeout_dist) / fade_start;
			// PS2 min.s / max.s
			if (!(t < 1.0f)) t = 1.0f;
			if (!(t > 0.0f)) t = 0.0f;
			t = 1.0f - t;
			float *colour = AP_F4(lit_instance.light.vColour);
			float *amb = AP_F4(lit_instance.ambColour);
			float *env_amb = AP_F4(env->m_ambient_colour);
			for (int k = 0; k < 4; k++) {
				colour[k] = colour[k] * t;
				amb[k] = env_amb[k] + (amb[k] - env_amb[k]) * t;
			}
		}
		this->m_draw_scene->m_viewport.m_pPointer->AddStaticInstance(&lit_instance);
		return;
	}
	static_inst__DrawScene *scene = this->m_draw_scene;
	uint32_t slot = scene->m_inst_batch.m_num_instances;
	if (slot == 0x40) {
		scene->m_inst_batch.m_num_instances = 0;
		scene->m_inst_batch.m_viewport.m_pPointer->AddStaticInstances(_11static_inst_g_batch_memory, 0x40);
		scene->m_inst_batch.m_num_instances = 0;
		slot = scene->m_inst_batch.m_num_instances;
	}
	scene->m_inst_batch.m_num_instances = slot + 1;
	struct SStaticInstance *out = _11static_inst_g_batch_memory + slot;
	MAm4 world = region_instance_transform(inst);
	out->mtxWorldTransform = world;
	uint16_t h = (uint16_t)(inst->m_position_y >> 16);
	out->distanceFromCamera = nearest_point;
	out->hModel.handle_m = ((uint32_t)(h >> 10) << 16) | (h & 0x3ff);
	out->eLOD = (ELodType)(lod | LT_CAMERADISTANCESET);
	out->fAlpha = 1.0f;
	out->roomMask = 1u << (room_index & 0x1f);
	out->whichSubstance = 0;
}

// 0x26e6d0 static_inst::Region::FindInstancesThisAndKids
bool static_inst__Region::FindInstancesThisAndKids(struct Node__15_11003 *node) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 instance_to_world;
	// struct RuntimeInstRef inst_ref;
	FindInstancesData &fid = _11static_inst_g_find_instance_data;
	float px = AP_F4(fid.m_position)[0];
	float pz = AP_F4(fid.m_position)[2];
	QuadTree *qt = this->m_config.m_scene_data.m_quad_tree;
	float dim = qt->m_region_size / region_level_count(node->m_level);
	bool overlap = false;
	if (((float)(ushort)node->m_indexX - 0.5f) * dim + qt->m_minX <= px + fid.m_radius &&
	    ((float)(ushort)node->m_indexZ - 0.5f) * dim + qt->m_minZ <= pz + fid.m_radius &&
	    px - fid.m_radius <= ((float)((ushort)node->m_indexX + 1) + 0.5f) * dim + qt->m_minX &&
	    pz - fid.m_radius <= ((float)((ushort)node->m_indexZ + 1) + 0.5f) * dim + qt->m_minZ) {
		overlap = true;
	}
	if (!overlap) return true;
	Node__15_11003 *nodes = dpl_ptr32<Node__15_11003>(this->m_config.m_scene_data.m_quad_tree->_anon0.m_quad_tree);
	for (int k = 0; k < 4; k++) {
		if (node->m_quad[k] != 0) {
			if (!this->FindInstancesThisAndKids(nodes + node->m_quad[k])) return false;
		}
	}
	uint16_t sublist = node->m_instance_sublist.m_listbase_and_length;
	uint32_t count = sublist >> 12;
	uint32_t base = sublist & 0xfff;
	for (uint32_t i = 0; i < count; i++) {
		QuadTree *q = this->m_config.m_scene_data.m_quad_tree;
		uint32_t index = *(uint32_t *)(dpl_ptr32<uint8>(q->_anon4.m_instance) + base * q->m_instance_size);
		static_inst__Instance *inst = dpl_ptr32<static_inst__Instance>(this->m_config.m_instance_data->m_instances) + index;
		MAm4 instance_to_world = region_instance_transform(inst);
		float *c3 = AP_F4(instance_to_world.m_Matrix.col[3]);
		float dx = c3[0] - AP_F4(fid.m_position)[0];
		float dz = c3[2] - AP_F4(fid.m_position)[2];
		float dist_sq = dx * dx + dz * dz;
		if (dist_sq < fid.m_radius_sq) {
			float approximate_size = region_level_count(node->m_level);
			approximate_size = this->m_config.m_scene_data.m_quad_tree->m_region_size / approximate_size;
			approximate_size = approximate_size * 0.5f;
			struct RuntimeInstRef inst_ref;
			memset(&inst_ref, 0, 8);
			inst_ref.m_region = this;
			inst_ref.m_index = index;
			if (!fid.m_results->AddResult(inst_ref, dist_sq, approximate_size)) return false;
		}
		base++;
	}
	return true;
}

// 0x26ea80 static_inst::Region::FindInstancesInInterior
bool static_inst__Region::FindInstancesInInterior() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 instance_to_world;
	// struct RuntimeInstRef inst_ref;
	FindInstancesData &fid = _11static_inst_g_find_instance_data;
	uint32_t num = (ushort)this->m_config.m_instance_data->m_num_instances;
	for (uint32_t i = 0; i < num; i++) {
		static_inst__Instance *inst = dpl_ptr32<static_inst__Instance>(this->m_config.m_instance_data->m_instances) + i;
		MAm4 instance_to_world = region_instance_transform(inst);
		float *c3 = AP_F4(instance_to_world.m_Matrix.col[3]);
		float dx = c3[0] - AP_F4(fid.m_position)[0];
		float dz = c3[2] - AP_F4(fid.m_position)[2];
		float dist_sq = dx * dx + dz * dz;
		if (dist_sq < fid.m_radius_sq) {
			struct RuntimeInstRef inst_ref;
			memset(&inst_ref, 0, 8);
			inst_ref.m_region = this;
			inst_ref.m_index = i;
			if (!fid.m_results->AddResult(inst_ref, dist_sq, 0.0f)) return false;
		}
	}
	return true;
}

// 0x26ebe8 static_inst::Region::Region
static_inst__Region::static_inst__Region() {
                    /* end of inlined section */
  ((static_inst__RegionConfig *)(&this->m_config))->Clear();
  this->m_region_type = ERegionType_Uninitialised;
  memset(&this->m_instance_state,0,0x204);
}

// 0x26ec28 static_inst::Region::~Region
static_inst__Region::~static_inst__Region() {
  BPstatics *pBVar1;

  pBVar1 = (this->m_config).m_physics_broadphase;
  if (pBVar1 != nullptr) {
    phUnRegisterRegionBroadphase(g_physics_engine,(BPstatics *)pBVar1);
  }
  return;
}

// 0x26ec80 static_inst::Region::Initialise
void static_inst__Region::Initialise(struct static_inst__RegionConfig &region_config) {
	// locals in the PS2 build (incl. inlined callees):
	// union RegionId &lhs;
	this->m_config = region_config;
	memset(&this->m_instance_state, 0, 0x204);
	uint32_t xz = this->m_config.m_region_id.xz;
	this->m_instance_state.m_instance_data = this->m_config.m_instance_data;
	if (xz == 0xfffefffeu) {
		this->m_region_type = ERegionType_Global;
	} else if (xz == 0xfffdfffdu) {
		this->m_region_type = ERegionType_Interior;
	} else {
		this->m_region_type = ERegionType_Normal;
	}
	if (this->m_config.m_physics_broadphase != nullptr) {
		phRegisterRegionBroadphase(g_physics_engine, this->m_config.m_physics_broadphase, &this->m_instance_state);
	}
	this->StartAnimatedObjects(0xffffffffu);
}

// 0x26ed38 static_inst::Region::IsInFrustum
bool static_inst__Region::IsInFrustum(MAreal cell_size, struct Node__15_11003 *node, ELodType &lod, MAreal &nearest_point) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	auto *lod__p = &lod;
	auto *nearest_point__p = &nearest_point;
  static_inst__DrawScene *this_00;
  bool bVar1;
  ulong uVar2;
  MAv4 cr_position;

  if ((this->m_region_type != ERegionType_Global) || (cell_size <= 200.0f)) {
    this_00 = this->m_draw_scene;
    uVar2 = SUB168(ZEXT416(0x3f800000),0) << 0x20 |
            (ulong)BITCAST(uint,AP_F4((this_00->m_region_origin).m_Vector)[2] + ((float)(ushort)node->m_indexZ + 0.5f) * cell_size);
    AP_F4(cr_position.m_Vector)[1] = 0.0f;
    AP_F4(cr_position.m_Vector)[0] =
         AP_F4((this_00->m_region_origin).m_Vector)[0] + ((float)(ushort)node->m_indexX + 0.5f) * cell_size;
    AP_F4(cr_position.m_Vector)[2] = BITCAST(float,(int)uVar2);
    AP_F4(cr_position.m_Vector)[3] = BITCAST(float,(int)(uVar2 >> 0x20));
    bVar1 = ((SDrawHelper *)((SDrawHelper *)this_00))->SDrawHelper::IsInFrustumCamRel(cr_position, cell_size * 1.2071f, _11static_inst_g_quadtree_cell_level_to_draw_distance[(ushort)node->m_level], *(lod__p), *(nearest_point__p));
  }
  else {
    *lod__p = LT_HIGH;
    bVar1 = true;
    *nearest_point__p = 100000.0f;
  }
  return bVar1;
}

// 0x26ee40 static_inst::Region::FindInstances
bool static_inst__Region::FindInstances(MAv4ref where, MAreal radius, struct static_inst__IFindInstances &find_results) {
	FindInstancesData &fid = _11static_inst_g_find_instance_data;
	fid.m_position = where;
	fid.m_radius_sq = radius * radius;
	ERegionType type = this->m_region_type;
	fid.m_radius = radius;
	fid.m_results = &find_results;
	if ((int)type < 0) return false;
	if ((int)type < 2) {
		return this->FindInstancesThisAndKids(dpl_ptr32<Node__15_11003>(this->m_config.m_scene_data.m_quad_tree->_anon0.m_quad_tree));
	}
	if (type == ERegionType_Interior) return this->FindInstancesInInterior();
	return false;
}

// 0x26eec0 static_inst::Region::ReenableInstances
void static_inst__Region::ReenableInstances() {
  memset(&this->m_instance_state,0,0x204);
  this->StartAnimatedObjects(0xffffffff);
  phResetOverlapCaches();
  return;
}
