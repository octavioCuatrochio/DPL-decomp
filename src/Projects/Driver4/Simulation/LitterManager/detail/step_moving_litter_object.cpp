// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/step_moving_litter_object.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/step_moving_litter_object.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x289950 litter_manager::step_moving_litter_object::operator()
void litter_manager__step_moving_litter_object::operator()(struct moving_litter_type &litter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct litter_params_type &params;
	// struct MAv4 litter_to_group;
	// float ground_height;
	// float vertical_speed;
	// MAreal result;
	// float x;
	// float z;
	// MAreal z;
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm3 rotation;
	// struct MAq &q;
	// struct MAm3 result;
	// MAint colIndex;
	// MAreal s;
	// MAreal dummy;
	litter_group_type *group = litter.group;
	litter_params_type *params = litter.model->params;
	float *pos = AP_F4(litter.position.m_Vector);
	float *vel = AP_F4(litter.velocity.m_Vector);
	float *cen = AP_F4(group->centre_position.m_Vector);
	float *nrm = AP_F4(group->normal.m_Vector);
	// distance (y ignored) from the group centre
	float dx = pos[0] - cen[0];
	float dy = 0.0f;
	float dz = pos[2] - cen[2];
	float dw = pos[3] - cen[3];
	float distSq = dx * dx + dy * dy + dz * dz + dw * dw;
	bool outside = group->radius_squared < distSq;
	// ground height = plane (normal, centre) at the litter's x/z
	float ground_height = (nrm[0] * (cen[0] - pos[0]) + nrm[1] * (cen[1] - 0.0f) + nrm[2] * (cen[2] - pos[2]) + nrm[3] * (cen[3] - 1.0f)) / nrm[1];
	const float gravity = 0.00068125007f;
	if (outside) {
		vel[1] = vel[1] - gravity;
	} else if (ground_height < pos[1]) {
		vel[1] = vel[1] - gravity;
	} else if (pos[1] < ground_height) {
		pos[1] = ground_height;
		if (vel[1] <= -params->settle_speed) {
			vel[1] = -vel[1] * params->bounce;
		} else {
			vel[1] = 0.0f;
		}
		if (vel[1] == 0.0f) {
			AP_SET4(litter.rotational_velocity.m_Quaternion, 0.0f, 0.0f, 0.0f, 1.0f);
			MAq *q = &litter.rotation;
			MAm3 result;
			MAm3 rotation;
			if (params->reset_axis == 1) {
				result = *q;
				rotation.m_Matrix.col[0] = result.m_Matrix.col[0];
				rotation.m_Matrix.col[2] = result.m_Matrix.col[2];
				AP_SET4(rotation.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
				Reorthonormalise(rotation, 1, 0);
				*q = rotation;
			} else {
				result = *q;
				rotation.m_Matrix.col[0] = result.m_Matrix.col[0];
				rotation.m_Matrix.col[1] = result.m_Matrix.col[1];
				rotation.m_Matrix.col[2] = result.m_Matrix.col[2];
				AP_F4(rotation.m_Matrix.col[params->reset_axis])[1] = 0.0f;
				Reorthonormalise(rotation, params->reset_axis, 2 - params->reset_axis);
				*q = rotation;
			}
		}
	}
	if (pos[1] == ground_height) {
		MAreal r = maRand();
		if (r < params->big_bounce_freq) {
			float speed = SQRT(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2] + vel[3] * vel[3]);
			vel[1] = params->initial_y * speed * params->big_bounce_scale;
		}
	}
	float vertical_speed = vel[1];
	vel[1] = 0.0f;
	// horizontal speed limit
	float hsum = vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2] + vel[3] * vel[3];
	if (params->terminal_vel_horz < SQRT(hsum)) {
		// vrsqrt: 1 / sqrt(|sum|)
		float rq = 1.0f / sqrtf(fabsf(hsum));
		float nx = vel[0] * rq, ny = vel[1] * rq, nz = vel[2] * rq, nw = vel[3] * rq;
		float t = params->terminal_vel_horz;
		vel[0] = nx * t;
		vel[1] = ny * t;
		vel[2] = nz * t;
		vel[3] = nw * t;
	}
	float resistance = (pos[1] == ground_height) ? params->ground_resistance : params->air_resistance;
	vel[0] = vel[0] * resistance;
	vel[1] = vel[1] * resistance;
	vel[2] = vel[2] * resistance;
	vel[3] = vel[3] * resistance;
	if (params->terminal_vel_up < vertical_speed) vertical_speed = params->terminal_vel_up;
	if (vertical_speed < -params->terminal_vel_down) vertical_speed = -params->terminal_vel_down;
	float *q = AP_F4(litter.rotation.m_Quaternion);
	float *rv = AP_F4(litter.rotational_velocity.m_Quaternion);
	float qx = q[0], qy = q[1], qz = q[2], qw = q[3];
	float rx = rv[0], ry = rv[1], rz = rv[2], rw = rv[3];
	vel[1] = vertical_speed;
	// position += velocity
	pos[0] = pos[0] + vel[0];
	pos[1] = pos[1] + vel[1];
	pos[2] = pos[2] + vel[2];
	pos[3] = pos[3] + vel[3];
	// rotation = rotation * rotational_velocity (quaternion product)
	float dot3 = qx * rx + qy * ry + qz * rz;
	q[0] = (rx * qw + qx * rw) + (qy * rz - ry * qz);
	q[1] = (ry * qw + qy * rw) + (qz * rx - rz * qx);
	q[2] = (rz * qw + qz * rw) + (qx * ry - rx * qy);
	q[3] = qw * rw - dot3;
}

