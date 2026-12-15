// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/CCharacterCollisionManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacterCollisionManager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// VU0 128-bit register as four float lanes.
namespace {
struct V4 {
	float x, y, z, w;
};
}

static inline V4 ldv(const void *p) {
	V4 r;
	memcpy(&r, p, sizeof(r));
	return r;
}
static inline void stv(void *p, const V4 &v) { memcpy(p, &v, sizeof(v)); }
static inline V4 add4(const V4 &a, const V4 &b) {
	V4 r = {a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w};
	return r;
}
static inline V4 sub4(const V4 &a, const V4 &b) {
	V4 r = {a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w};
	return r;
}
static inline V4 mul4(const V4 &a, float s) { // vmulw/vmulx .xyzw by a broadcast lane
	V4 r = {a.x * s, a.y * s, a.z * s, a.w * s};
	return r;
}
// vmul.xyzw + vaddy.x + vaddz.x: ((x*x' + y*y') + z*z')
static inline float dot3(const V4 &a, const V4 &b) {
	float px = a.x * b.x;
	float py = a.y * b.y;
	float pz = a.z * b.z;
	float s = px + py;
	return s + pz;
}
static inline MAv4 toMAv4(const V4 &v) {
	MAv4 m;
	stv(&m, v);
	return m;
}
static inline float f32bits(uint32_t u) {
	float f;
	memcpy(&f, &u, sizeof(f));
	return f;
}
static inline V4 charPos(CCharacter *c) { return ldv(&c->m_data.m_m4Matrix.m_Matrix.col[3]); }
static inline V4 charPrevPos(CCharacter *c) { return ldv(&c->m_data.m_m4PreviousMatrix.m_Matrix.col[3]); }

// Collision query part shared by both DoCollision overloads (the PS2 code is identical in both).
// Returns the collision result; sets noCollision when the type is ccmNO_COLLISION (return false).
static PHstatus QueryCollision(CCharacterCollisionManager *self, CCharacter *character, SCharacterCollisionParams &p,
                               PHCharacterWorldCollisionResult &res, bool &noCollision) {
	noCollision = false;
	p.m_collision_params.m_iMaxResults = (p.m_collision_params.m_collision_quality != eCheapCollision) ? 10 : 1;
	int type = (int)p.m_collision_type;
	res.m_wcResult = self->m_coll;
	if (type == ccmLINE_CHECK_ONLY) {
		phLineCollision(g_physics_engine, &p.m_collision_params.m_in, &res.m_out, 1, 0.0f, NULL, NULL, 4);
		res.m_collision_result = 1;
		return res.m_collision_result;
	}
	if (type < 2) {
		if (type == ccmOBJECT_AND_LINE_COLLISION)
			phCharacterCollisionWithWorld(g_physics_engine, &p.m_collision_params, &res, &character->m_BPStaticOverlaps, NULL);
		return res.m_collision_result;
	}
	if (type != ccmOBJECT_COLLISION_ONLY) {
		if (type == ccmNO_COLLISION) {
			noCollision = true;
			return 0;
		}
		return res.m_collision_result;
	}
	if (p.m_collision_params.m_collision_quality == eCheapCollision) {
		int hit = phCylinderCollisionWithWorld(g_physics_engine, &p.m_collision_params.m_position,
		                                       p.m_collision_params.m_height, p.m_collision_params.m_radius, self->m_coll,
		                                       eCheapCollision, p.m_collision_params.m_object_types,
		                                       &character->m_BPStaticOverlaps, NULL);
		PHobject *exclude = p.m_collision_params.m_exclude;
		if (exclude != NULL && self->m_coll[0].collisionObject == exclude)
			hit = 0;
		if (hit == 0) {
			res.m_collision_result = 1;
			res.m_iValidResults = 0;
		} else {
			res.m_collision_result = 2;
			res.m_iValidResults = 1;
		}
	} else {
		PHengine *engine = g_physics_engine;
		self->m_colparams.m_objects_types = ePHOTAll;
		self->m_colparams.m_position = p.m_collision_params.m_position;
		self->m_colparams.m_height = p.m_collision_params.m_height;
		self->m_colparams.m_radius = p.m_collision_params.m_radius;
		self->m_colparams.m_collision = self->m_coll;
		self->m_colparams.m_max_collisions = 10;
		phCylinderCollisionWithWorld(engine, &self->m_colparams, &self->m_colresult, &character->m_BPStaticOverlaps, NULL);
		PHobject *exclude = p.m_collision_params.m_exclude;
		if (exclude != NULL) {
			if (self->m_colresult.m_collision->collisionObject == exclude)
				self->m_colresult.m_result = 0;
		}
		if (self->m_colresult.m_result == 2) {
			res.m_collision_result = 2;
			res.m_iValidResults = (PHint)self->m_colresult.m_num_collisions;
		} else {
			res.m_iValidResults = 0;
			res.m_collision_result = 1;
		}
	}
	res.m_out.result = 1;
	res.m_out.water_intercept = -1.0f;
	return res.m_collision_result;
}

// Ground info built from the line check (shared tail of both DoCollision overloads).
// relVel: source of m_relative_velocity (NULL = zero vector, as in the first overload).
static void BuildGroundInfo(GroundInfo &gi, PHCharacterWorldCollisionResult &res, SCharacterCollisionParams &p,
                            bool useDirection, MAv3 *relVel) {
	gi.m_water_intercept = res.m_out.water_intercept;
	gi.m_material = res.m_out.material;
	gi.m_ground_found = res.m_out.result == 2;
	if (!gi.m_ground_found)
		return;
	PHLineCollisionParameters &in = p.m_collision_params.m_in;
	V4 point = ldv(&in.point);
	float floor_position;
	if (useDirection) {
		V4 dir = ldv(&in.direction);
		float along = dir.y * res.m_out.intercept;
		floor_position = point.y + along;
	} else {
		floor_position = point.y - res.m_out.intercept;
	}
	V4 normal = mul4(ldv(&res.m_out.normal), 1.0f);
	normal.w = 0.0f;
	stv(&gi.m_floor_normal, normal);
	gi.m_floor_position = floor_position;
	V4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
	PHobject *hit = res.m_out.hitObj;
	if (hit == NULL) {
		stv(&gi.m_floor_velocity, zero);
		stv(&gi.m_floor_ang_velocity, zero);
		stv(&gi.m_relative_position, zero);
		gi.m_floor_object = NULL;
	} else {
		gi.m_floor_object = hit;
		V4 world_position = {point.x, floor_position, point.z, 1.0f};
		V4 objPos = mul4(ldv(phObjectPosition((PHbaseObj *)hit)), 1.0f);
		objPos.w = 0.0f;
		V4 rel = sub4(world_position, objPos);
		stv(&gi.m_relative_position, rel);
		V4 ang = mul4(ldv(phObjectAngularVelocity(res.m_out.hitObj)), 1.0f);
		ang.w = 0.0f;
		stv(&gi.m_floor_ang_velocity, ang);
		OBobject *hitObj = res.m_out.hitObj;
		V4 vel = mul4(ldv(phObjectVelocity(hitObj)), 1.0f);
		// vopmula/vopmsub: ang x rel
		V4 a = ldv(&gi.m_floor_ang_velocity);
		V4 r = ldv(&gi.m_relative_position);
		float ax = a.y * r.z, ay = a.z * r.x, az = a.x * r.y;
		float bx = r.y * a.z, by = r.z * a.x, bz = r.x * a.y;
		V4 cross = {ax - bx, ay - by, az - bz, 0.0f};
		V4 fv = vel;
		fv.w = 0.0f;
		fv = add4(fv, cross);
		stv(&gi.m_floor_velocity, fv);
	}
	if (relVel == NULL) {
		stv(&gi.m_relative_velocity, zero);
	} else {
		V4 rv = mul4(ldv(relVel), 1.0f);
		rv.w = 0.0f;
		stv(&gi.m_relative_velocity, rv);
	}
}

// 0x232fd0 CCharacterCollisionManager::DoCollision
bool CCharacterCollisionManager::DoCollision(struct CCharacter *character, struct SCharacterCollisionParams params, struct PHCharacterWorldCollisionResult &returnPHCharacterWorldCollisionResult, bool setGroundInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// bool returnValue;
	// int result;
	// float yPos;
	// struct MAv3 dummy;
	// ECollisionType collisionType;
	// struct GroundInfo ground_info;
	// struct MAv4 world_position;
	PHCharacterWorldCollisionResult &res = returnPHCharacterWorldCollisionResult;
	SCharacterCollisionParams p;
	memcpy((void *)&p, (const void *)&params, sizeof(p)); // the PS2 works on its own stack copy
	bool returnValue = false;
	bool noCollision;
	PHstatus result = QueryCollision(this, character, p, res, noCollision);
	if (noCollision)
		return false;
	if (result == 2) {
		if (!character->IsBallistic()) {
			MAv4 &add = character->m_data.m_additionalVelocity;
			uint32_t zero = 0;
			memcpy((char *)&add + 0, &zero, 4);
			memcpy((char *)&add + 8, &zero, 4);
		}
		V4 oldPos = charPos(character);
		__int128 &pos = character->m_data.m_m4Matrix.m_Matrix.col[3];
		float yPos;
		memcpy(&yPos, (char *)&pos + 4, 4);
		if (p.m_collision_params.m_collision_quality == eCheapCollision) {
			ResolvePeasentCollision(character, p, res);
			returnValue = true;
		} else {
			MAv3 dummy;
			memset((void *)&dummy, 0, sizeof(dummy));
			returnValue = ResolveTannerCollision(character, p, res, true, dummy, dummy);
		}
		memcpy((char *)&pos + 4, &yPos, 4);
		character->HasBeenNormalised(toMAv4(sub4(charPos(character), oldPos)));
		if (p.m_collision_type != ccmOBJECT_COLLISION_ONLY) {
			V4 cur = charPos(character);
			V4 point = {0.0f + cur.x, 0.0f + cur.y, 0.0f + cur.z, 0.0f};
			point.y = point.y + 0.2f;
			stv(&p.m_collision_params.m_in.point, point);
			phLineCollision(g_physics_engine, &p.m_collision_params.m_in, &res.m_out, 1, 0.0f,
			                &character->m_BPStaticOverlaps, NULL, 4);
		}
	}
	if ((uint32_t)p.m_collision_type >= 2)
		return returnValue;
	GroundInfo ground_info;
	memset((void *)&ground_info, 0, sizeof(ground_info)); // PS2: stack garbage in the fields not written
	BuildGroundInfo(ground_info, res, p, false, NULL);
	if (setGroundInfo)
		character->SetGroundInfo(ground_info);
	return returnValue;
}

// 0x2334a8 CCharacterCollisionManager::DoCollision
bool CCharacterCollisionManager::DoCollision(struct CCharacter *character, struct SCharacterCollisionParams params, struct SCharacterCollisionResult &result, bool setGroundInfo) {
	// locals in the PS2 build (incl. inlined callees):
	// bool returnValue;
	// int result;
	// MAreal dummy;
	// struct MAv3 resultNormal;
	// MAreal x;
	// struct MAv3 dummy;
	// MAreal result;
	// ECollisionType collisionType;
	// struct GroundInfo ground_info;
	// struct MAv4 world_position;
	PHCharacterWorldCollisionResult &res = result.m_result;
	SCharacterCollisionParams p;
	memcpy((void *)&p, (const void *)&params, sizeof(p)); // the PS2 works on its own stack copy
	bool returnValue = false;
	bool noCollision;
	PHstatus status = QueryCollision(this, character, p, res, noCollision);
	if (noCollision)
		return false;
	if (status == 2) {
		V4 oldPos = charPos(character);
		if (p.m_collision_params.m_collision_quality == eCheapCollision) {
			ResolvePeasentCollision(character, p, res);
			returnValue = true;
		} else {
			bool ballistic = character->IsBallistic();
			returnValue = ResolveTannerCollision(character, p, res, !ballistic, result.m_resultantPosition,
			                                     result.m_resultantVelocity);
		}
		V4 rp = mul4(ldv(&result.m_resultantPosition), 1.0f);
		rp.w = 0.0f;
		character->HasBeenNormalised(toMAv4(sub4(rp, oldPos)));
		if (p.m_collision_type != ccmOBJECT_COLLISION_ONLY) {
			V4 point;
			if (!character->IsBallistic()) {
				V4 cur = charPos(character);
				point.x = 0.0f + cur.x;
				point.y = 0.0f + cur.y;
				point.z = 0.0f + cur.z;
				point.w = 0.0f;
			} else if (returnValue) {
				point.x = 0.0f + oldPos.x;
				point.y = 0.0f + oldPos.y;
				point.z = 0.0f + oldPos.z;
				point.w = 0.0f;
			} else {
				point = ldv(&result.m_resultantPosition);
			}
			point.y = point.y + 0.2f;
			stv(&p.m_collision_params.m_in.point, point);
			phLineCollision(g_physics_engine, &p.m_collision_params.m_in, &res.m_out, 1, 0.0f,
			                &character->m_BPStaticOverlaps, NULL, 4);
			if (returnValue) {
				if (res.m_out.result == 2) {
					if (!character->IsBallistic()) {
						V4 pt = ldv(&p.m_collision_params.m_in.point);
						V4 dir = ldv(&p.m_collision_params.m_in.direction);
						float t = res.m_out.intercept;
						V4 np = {pt.x + dir.x * t, pt.y + dir.y * t, pt.z + dir.z * t, 1.0f};
						stv(&character->m_data.m_m4Matrix.m_Matrix.col[3], np);
					} else {
						V4 normal = ldv(&res.m_wcResult->normal);
						if (!(0.1f <= fabsf(normal.y))) {
							res.m_out.result = 0;
						} else {
							V4 pt = ldv(&p.m_collision_params.m_in.point);
							V4 dir = ldv(&p.m_collision_params.m_in.direction);
							float t = res.m_out.intercept;
							V4 np = {pt.x + dir.x * t, pt.y + dir.y * t, pt.z + dir.z * t, 1.0f};
							stv(&character->m_data.m_m4Matrix.m_Matrix.col[3], np);
							V4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
							V4 rpos = {0.0f + np.x, 0.0f + np.y, 0.0f + np.z, 0.0f};
							stv(&result.m_resultantVelocity, zero);
							stv(&result.m_resultantPosition, rpos);
						}
					}
				}
			} else if (res.m_iValidResults > 0) {
				V4 normal = ldv(&res.m_wcResult->normal);
				if (res.m_out.result == 2 && character->IsBallistic()) {
					if (fabsf(normal.y) < 0.1f) {
						float d = dot3(ldv(&result.m_resultantVelocity), normal);
						if (0.0f < d)
							returnValue = true;
					}
				}
			}
		}
	}
	if ((uint32_t)p.m_collision_type >= 2)
		return returnValue;
	GroundInfo ground_info;
	memset((void *)&ground_info, 0, sizeof(ground_info)); // PS2: stack garbage in the fields not written
	BuildGroundInfo(ground_info, res, p, true, &result.m_resultantVelocity);
	if (setGroundInfo)
		character->SetGroundInfo(ground_info);
	return returnValue;
}

// 0x233b80 CCharacterCollisionManager::ResolvePeasentCollision
bool CCharacterCollisionManager::ResolvePeasentCollision(struct CCharacter *character, struct SCharacterCollisionParams &params, struct PHCharacterWorldCollisionResult &collision) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bCollisionResolved;
	// struct MAv3 new_position;
	// struct MAv3 new_velocity;
	// MAreal frame;
	// struct MAv3 tmp;
	// struct MAv3 v3relative_position;
	// struct MAv4 relative_position;
	// struct MAv3 dummy;
	// MAreal result;
	// MAreal fcollision_velocity;
	// MAreal dummy;
	// MAreal s;
	bool bCollisionResolved = false;
	V4 cur = charPos(character);
	V4 prev = charPrevPos(character);
	V4 new_position = {0.0f + cur.x, 0.0f + cur.y, 0.0f + cur.z, 0.0f};
	V4 old_position = {0.0f + prev.x, 0.0f + prev.y, 0.0f + prev.z, 0.0f};
	V4 position = new_position; // adjusted copy (sp+0x30)
	V4 movement = sub4(new_position, old_position);
	if (m_coll[0].collisionObject != NULL) {
		if (!(50.0f < phObjectMass(m_coll[0].collisionObject))) {
			m_coll[0].collisionObject = NULL;
		} else {
			V4 objPos = ldv(phObjectPosition((PHbaseObj *)m_coll[0].collisionObject));
			MAv3 v3relative_position;
			V4 rel = sub4(position, objPos);
			stv(&v3relative_position, rel);
			MAv4 relative_position;
			V4 relp = mul4(rel, 1.0f);
			relp.w = 0.0f;
			stv(&relative_position, relp);
			V4 vel = mul4(ldv(phObjectVelocityAt(m_coll[0].collisionObject, &v3relative_position)), 1.0f);
			vel.w = 0.0f;
			if (character->HitBySomething(toMAv4(vel), &relative_position, m_coll[0].collisionObject)) {
				params.m_collision_type = ccmOBJECT_COLLISION_ONLY;
				collision.m_out.result = 1;
				return false;
			}
		}
	}
	PHobject *obj = m_coll[0].collisionObject;
	if (!params.m_ballistic_collision && obj == NULL) {
		if (!(dot3(ldv(&m_coll[0].normal), movement) < 1e-05f))
			return false;
		character->m_data.m_m4Matrix.m_Matrix.col[3] = character->m_data.m_m4PreviousMatrix.m_Matrix.col[3];
		return bCollisionResolved;
	}
	V4 normal = ldv(&m_coll[0].normal);
	float d = dot3(normal, sub4(new_position, old_position));
	if (d <= 1e-05f) {
		if (-0.005f < d)
			d = -0.005f;
		float s = -d;
		bCollisionResolved = true;
		V4 push = {(normal.x * s) * 1.6f, (normal.y * s) * 1.6f, (normal.z * s) * 1.6f, 0.0f};
		// PS2: the w lane of the push is a stale GPR half; it only reaches position.w, which is discarded
		position = add4(new_position, push);
	}
	if (obj != NULL) {
		V4 ovel = ldv(phObjectVelocity(obj));
		V4 n = ldv(&m_coll[0].normal);
		float fcollision_velocity = dot3(ovel, n);
		if (-1e-05f < fcollision_velocity) {
			V4 push = {(n.x * fcollision_velocity) * 0.033333335f, (n.y * fcollision_velocity) * 0.033333335f,
			           (n.z * fcollision_velocity) * 0.033333335f, 0.0f};
			position = add4(position, push);
		}
	}
	V4 out = mul4(position, 1.0f);
	out.w = 1.0f;
	stv(&character->m_data.m_m4Matrix.m_Matrix.col[3], out);
	return bCollisionResolved;
}

// 0x233e68 CCharacterCollisionManager::ResolveTannerCollision
bool CCharacterCollisionManager::ResolveTannerCollision(struct CCharacter *character, struct SCharacterCollisionParams &params, struct PHCharacterWorldCollisionResult &collision, bool bUseFloor, struct MAv3 &resultant_position, struct MAv3 &resultant_velocity) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bCollisionResolved;
	// struct MAv3 new_position;
	// struct MAv3 new_velocity;
	// MAreal speed;
	// MAreal exposed_line_length;
	// bool no_resolution_possible;
	// struct MAv3 dummy;
	// MAreal result;
	// struct MAv3 v3relative_position;
	// struct MAv4 relative_position;
	// MAreal dummy;
	// struct RuntimeInstRef inst_ref;
	// struct static_inst__Instance *instance;
	// struct RuntimeInstRef &inst_ref;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// uint32_t inst_index;
	// struct StaticInstSmashData smash_data;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// int i;
	// struct PHWorlCollisionResult &new_collision;
	// bool ballistic_collision;
	// MAreal fcollision_velocity;
	// MAreal fresultant_velocity;
	// MAreal fballisticelasticity;
	// struct MAv3 reflection;
	// MAreal x;
	// struct MAv3 &v;
	// bool add_collision_velocity;
	// int obj;
	// struct MAv3 rel_position;
	// int j;
	//
	// PS2: several vmulx.xyz results take their w lane from the upper half of the GPR the scalar was
	// moved through ($2 / $3). Those halves are tracked here as hi2w / hi3w (lane w of $2 / $3).
	int bCollisionResolved = 0;
	V4 pvel = ldv(&params.m_velocity);
	float speed2;
	{
		float px = pvel.x * pvel.x, py = pvel.y * pvel.y, pz = pvel.z * pvel.z;
		float s = px + py;
		speed2 = s + pz;
	}
	float hi2w = pvel.w * pvel.w; // qmfc2 $2 of the squared velocity
	V4 cur = charPos(character);
	V4 prev = charPrevPos(character);
	V4 new_position = {0.0f + cur.x, 0.0f + cur.y, 0.0f + cur.z, 0.0f};
	V4 prevp = {0.0f + prev.x, 0.0f + prev.y, 0.0f + prev.z, 0.0f};
	V4 new_velocity = sub4(new_position, prevp);
	if (!(speed2 < BITCAST(float, 0x2edbe6feu)))
		new_velocity = pvel;
	V4 ppos = ldv(&params.m_position);
	float pos2 = dot3(ppos, ppos);
	float hi3w = ppos.w * ppos.w; // qmfc2 $3 of the squared position
	if (!(pos2 < BITCAST(float, 0x2edbe6feu)))
		new_position = ppos;
	V4 old_position = sub4(new_position, new_velocity);
	stv(&resultant_velocity, new_velocity);

	if (m_coll[0].collisionObject != NULL) {
		V4 objPos = ldv(phObjectPosition((PHbaseObj *)m_coll[0].collisionObject));
		MAv3 v3relative_position;
		V4 rel = sub4(new_position, objPos);
		stv(&v3relative_position, rel);
		MAv4 relative_position;
		V4 relp = mul4(rel, 1.0f);
		relp.w = 0.0f;
		stv(&relative_position, relp);
		V4 ovel = ldv(phObjectVelocityAt(m_coll[0].collisionObject, &v3relative_position));
		V4 relv = {(ovel.x - new_velocity.x * 30.0f) * 1.0f, (ovel.y - new_velocity.y * 30.0f) * 1.0f,
		           (ovel.z - new_velocity.z * 30.0f) * 1.0f, 0.0f};
		if (character->HitBySomething(toMAv4(relv), &relative_position, m_coll[0].collisionObject)) {
			params.m_collision_type = ccmOBJECT_COLLISION_ONLY;
			collision.m_out.result = 1;
			return false;
		}
		if (phObjectMass(m_coll[0].collisionObject) <= 50.0f) {
			if (phObjectMotionType(m_coll[0].collisionObject) == 0x65)
				m_coll[0].collisionObject = NULL;
		}
	} else {
		V4 n = ldv(&m_coll[0].normal);
		float d = dot3(new_velocity, n);
		hi2w = new_velocity.w * n.w; // qmfc2 $2 of the products
		if (d < -1e-05f) {
			float f = d * -30.0f;
			V4 nn = mul4(n, 1.0f);
			nn.w = 0.0f;
			if (character->HitBySomething(toMAv4(mul4(nn, f)), NULL, NULL))
				return false;
		}
	}

	if (m_coll[0].collisionStatic != NULL) {
		// inlined StaticInstanceManager lookup of the region owning the instance
		StaticInstanceManager *manager =
		    (StaticInstanceManager *)_7hamster_g_aSingletons[ESingletonType_StaticInstanceManager];
		struct static_inst__Instance *instance = m_coll[0].collisionStatic;
		fixed_list_node_pointers *end = &manager->m_region.m_end;
		RuntimeInstRef inst_ref;
		memset((void *)&inst_ref, 0, sizeof(inst_ref));
		bool found = false;
		for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
			static_inst__Region *region =
			    &static_cast<fixed_node_static_inst__Region_fuz__fixed_list_node_pointers_ *>(node)->value;
			InstanceDataHeader *header = region->m_config.m_instance_data;
			uint32_t byteDiff = (uint32_t)((uintptr_t)instance - (uintptr_t)dpl_ptr32<static_inst__Instance>(header->m_instances));
			uint32_t inst_index = (uint32_t)((int32_t)byteDiff >> 4);
			if (inst_index < (uint32_t)header->m_num_instances) {
				inst_ref.m_region = region;
				inst_ref.m_index = inst_index;
				found = true;
				break;
			}
		}
		if (found) {
			V4 sv = mul4(new_velocity, 1.0f);
			sv.w = 0.0f;
			sv = mul4(sv, 1.0f);
			StaticInstSmashData smash_data;
			memset((void *)&smash_data, 0, sizeof(smash_data));
			smash_data.m_region_id.xz = 0xffffffff;
			smash_data.m_threshold = 0.0f;
			smash_data.m_collide = true;
			smash_data.m_collision_strength = 0.0f;
			smash_data.m_colliding_object = NULL;
			smash_data.m_always_break = false;
			smash_data.m_always_break_dislodgeables = false;
			smash_data.m_bullet_hit = false;
			smash_data.m_triggered = false;
			smash_data.m_smash_result = ESmashResult_Unaffected;
			memset((void *)&smash_data.m_instance_ref, 0, 8);
			stv(&smash_data.m_collider_velocity, sv);
			smash_data.m_collision_strength = _4prop_g_break_threshold_weak;
			smash_data.m_instance_ref = inst_ref;
			smash_data.m_always_break = false;
			((PropManager *)_7hamster_g_aSingletons[ESingletonType_PropManager])->SmashStaticInstance(smash_data);
			hi2w = 0.0f; // lq $2 of the smash velocity (w = 0)
			hi3w = 0.0f; // pextlw $3 of zero
		}
	}

	bool floor = false;
	if (params.m_collision_type != ccmOBJECT_COLLISION_ONLY)
		floor = collision.m_out.result == 2;
	float speed = sqrtf(dot3(new_velocity, new_velocity)); // PS2 sqrt.s
	float radius = params.m_collision_params.m_radius;
	if (radius < speed) {
		float s = radius / speed; // PS2 FPU: x/0 = +-FLT_MAX
		V4 t = {new_velocity.x * s, new_velocity.y * s, new_velocity.z * s, hi2w};
		new_velocity = t;
		new_position = add4(old_position, t);
	}
	float exposed_line_length;
	{
		float dy = ldv(&params.m_collision_params.m_position).y - ldv(&params.m_collision_params.m_in.point).y;
		float a = params.m_collision_params.m_in.length + dy;
		float h = params.m_collision_params.m_height * 0.5f;
		exposed_line_length = a - h;
	}
	if (0.0f < exposed_line_length && exposed_line_length < speed) {
		float inv = 1.0f / speed;
		V4 t = {(new_velocity.x * exposed_line_length) * inv, (new_velocity.y * exposed_line_length) * inv,
		        (new_velocity.z * exposed_line_length) * inv, hi2w};
		new_velocity = t;
		new_position = add4(old_position, t);
	}
	if (floor && bUseFloor) {
		if (collision.m_iValidResults < 10) {
			m_coll[collision.m_iValidResults].collisionObject = NULL;
			m_coll[collision.m_iValidResults].normal = collision.m_out.normal;
			collision.m_iValidResults = collision.m_iValidResults + 1;
		}
	}

	bool no_resolution_possible = false;
	if (collision.m_iValidResults > 0) {
		const float lowest = f32bits(0xff7fffffu); // rodata 0x440830 = -FLT_MAX
		int i = 0;
		for (;;) {
			bool add_collision_velocity = true;
			PHWorlCollisionResult &new_collision = m_coll[i];
			if (!params.m_ballistic_collision) {
				if (fabsf(ldv(&new_collision.normal).y) < 0.1f) {
					uint32_t zero = 0;
					memcpy((char *)&new_collision.normal + 4, &zero, 4);
					if (bUseFloor)
						add_collision_velocity = false;
				}
			}
			V4 n = ldv(&new_collision.normal);
			float fcollision_velocity = dot3(n, new_velocity);
			float fresultant_velocity = dot3(n, ldv(&resultant_velocity));
			float fballisticelasticity = 0.6f;
			if (lowest < params.m_fBallistic_collision_elasticity)
				fballisticelasticity = params.m_fBallistic_collision_elasticity;
			fballisticelasticity = (fballisticelasticity > 0.0f) ? fballisticelasticity : 0.0f; // max.s
			if (fcollision_velocity < 1e-05f) {
				float x;
				if (-1e-05f < fcollision_velocity) {
					x = -0.005f;
					if (!bUseFloor) {
						float ny = ldv(&new_collision.normal).y;
						if (fabsf(ny) < 0.1f) {
							x = -0.005f;
							if (!floor)
								bCollisionResolved = 1;
						} else {
							x = -0.005f;
							if (fabsf(1.0f - ny) < 1e-05f)
								x = 0.0f;
						}
					}
				} else {
					x = fcollision_velocity;
					if (-0.005f < fcollision_velocity)
						x = -0.005f;
				}
				if (!bUseFloor) {
					if (ldv(&new_collision.normal).y == 0.0f)
						fballisticelasticity = (fballisticelasticity > 1.2f) ? fballisticelasticity : 1.2f;
				}
				float k = add_collision_velocity ? (fballisticelasticity + 1.0f) : 1.01f;
				float s = -x;
				V4 nc = ldv(&new_collision.normal);
				V4 reflection = {(nc.x * s) * k, (nc.y * s) * k, (nc.z * s) * k, hi3w};
				new_position = add4(new_position, reflection);
				new_velocity = add4(new_velocity, reflection);
				float r = fresultant_velocity;
				if (-0.005f < r)
					r = -0.005f;
				float s2 = -r;
				V4 nc2 = ldv(&new_collision.normal);
				V4 reflection2 = {(nc2.x * s2) * k, (nc2.y * s2) * k, (nc2.z * s2) * k, hi3w};
				stv(&resultant_velocity, add4(ldv(&resultant_velocity), reflection2));
				if (floor) {
					if (!bUseFloor)
						bCollisionResolved = 1;
					else if (i != collision.m_iValidResults - 1)
						bCollisionResolved = 1;
				}
			}
			PHobject *obj = new_collision.collisionObject;
			if (obj != NULL) {
				bool isNew = true;
				for (int j = 0; j < i; j++) {
					if (m_collision_objects[j] == obj) {
						isNew = false;
						break;
					}
				}
				if (isNew) {
					m_collision_objects[i] = obj;
					V4 objPos = ldv(phObjectPosition((PHbaseObj *)new_collision.collisionObject));
					MAv3 rel_position;
					stv(&rel_position, sub4(new_position, objPos));
					V4 ovel = ldv(phObjectVelocityAt(new_collision.collisionObject, &rel_position));
					V4 nc = ldv(&new_collision.normal);
					float fv = dot3(nc, ovel);
					if (-1e-05f < fv) {
						float k = fballisticelasticity + 1.0f;
						V4 v = {((nc.x * fv) * k) * 0.033333335f, ((nc.y * fv) * k) * 0.033333335f,
						        ((nc.z * fv) * k) * 0.033333335f, hi3w};
						new_position = add4(new_position, v);
						new_velocity = add4(new_velocity, v);
						stv(&resultant_velocity, add4(ldv(&resultant_velocity), v));
					}
				}
			}
			int count = collision.m_iValidResults;
			for (int j = 0; j < i; j++) {
				if (dot3(ldv(&m_coll[j].normal), new_velocity) < 1e-05f) {
					no_resolution_possible = true;
					break;
				}
			}
			i = i + 1;
			if (!(i < count) || no_resolution_possible)
				break;
		}
	}
	if (no_resolution_possible) {
		V4 pp = charPrevPos(character);
		new_position.x = pp.x;
		new_position.z = pp.z;
		new_position.y = pp.y;
	}
	if (dot3(ldv(&params.m_position), ldv(&params.m_position)) < BITCAST(float, 0x2edbe6feu)) {
		V4 out = mul4(new_position, 1.0f);
		out.w = 1.0f;
		stv(&character->m_data.m_m4Matrix.m_Matrix.col[3], out);
	}
	hi2w = new_position.w; // lq $2 of new_position
	stv(&resultant_position, new_position);
	V4 src;
	if (floor) {
		if (bUseFloor)
			new_velocity.y = new_position.y - charPrevPos(character).y;
		src = new_velocity;
	} else {
		src = ldv(&resultant_velocity);
	}
	V4 out = {src.x * 30.0f, src.y * 30.0f, src.z * 30.0f, hi2w};
	stv(&resultant_velocity, out);
	return bCollisionResolved != 0;
}
// 0x234a70 CCharacterCollisionManager::Get
struct CCharacterCollisionManager &CCharacterCollisionManager::Get() {
  return g_CharacterCollisionManager;
}

// 0x234a80 CCharacterCollisionManager::Initialise
void CCharacterCollisionManager::Initialise() {
  return;
}

// 0x234a88 characterCollisionManagerDoCollisionSetCharacterGroundInfo
bool characterCollisionManagerDoCollisionSetCharacterGroundInfo(ECollisionType collisionType) {
  return collisionType < ccmOBJECT_COLLISION_ONLY;
}

