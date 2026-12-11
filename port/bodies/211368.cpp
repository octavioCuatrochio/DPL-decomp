	float posX = AP_F4(position.m_Vector)[0];
	float posY = AP_F4(position.m_Vector)[1];
	float posZ = AP_F4(position.m_Vector)[2];
	float posW = AP_F4(position.m_Vector)[3];
	float deltaX = posX - AP_F4((this->m_current_position).m_Vector)[0];
	float deltaY = posY - AP_F4((this->m_current_position).m_Vector)[1];
	float deltaZ = posZ - AP_F4((this->m_current_position).m_Vector)[2];
	float distance = SQRT(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ + 0.0f);
	if (20.0f < distance) {
		this->m_alpha_ramp = 0.0f;
		this->m_skid_state = EState_SkidStart;
		this->AddInitialQuad(position, ground_normal, tangent);
		return;
	}
	float tangentX = AP_F4(tangent.m_Vector)[0];
	float tangentY = AP_F4(tangent.m_Vector)[1];
	float tangentZ = AP_F4(tangent.m_Vector)[2];
	bool direction_change = AP_F4((this->m_current_direction).m_Vector)[0] * tangentX +
	                        AP_F4((this->m_current_direction).m_Vector)[1] * tangentY +
	                        AP_F4((this->m_current_direction).m_Vector)[2] * tangentZ < 0.0f;
	if (!(1e-05f < distance)) {
		return;
	}
	float sideX = AP_F4(ground_normal.m_Vector)[1] * tangentZ - tangentY * AP_F4(ground_normal.m_Vector)[2];
	float sideY = AP_F4(ground_normal.m_Vector)[2] * tangentX - tangentZ * AP_F4(ground_normal.m_Vector)[0];
	float sideZ = AP_F4(ground_normal.m_Vector)[0] * tangentY - tangentX * AP_F4(ground_normal.m_Vector)[1];
	uint32_t index = this->m_next_vert_pair_index;
	while (true) {
		float *current_u = &this->m_current_texture_U;
		if (0x129 < index) {
			struct VertPair *lastPair = this->m_vertices + (index - 1);
			while (index != 0) {
				this->m_vertices[this->m_next_vert_pair_index] = *lastPair;
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				index = (this->m_next_vert_pair_index + 1) % 300;
				this->m_next_vert_pair_index = index;
			}
			this->m_vertices[0] = *lastPair;
			this->NormaliseU(*current_u, this->m_vertices[0]);
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			this->m_next_vert_pair_index = (this->m_next_vert_pair_index + 1) % 300;
		}
		if (direction_change) {
			uint32_t flipIndex = this->m_next_vert_pair_index;
			struct VertPair *previousPair = this->m_vertices + (flipIndex - 1);
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			uint32_t newIndex = (this->m_next_vert_pair_index + 1) % 300;
			this->m_next_vert_pair_index = newIndex;
			struct VertPair *newPair = this->m_vertices + newIndex;
			newPair->m_v0.m_x = previousPair->m_v1.m_x;
			newPair->m_v0.m_y = previousPair->m_v1.m_y;
			newPair->m_v0.m_z = previousPair->m_v1.m_z;
			newIndex = this->m_next_vert_pair_index;
			this->m_vertices[newIndex].m_v1.m_x = previousPair->m_v0.m_x;
			this->m_vertices[newIndex].m_v1.m_y = previousPair->m_v0.m_y;
			this->m_vertices[newIndex].m_v1.m_z = previousPair->m_v0.m_z;
			this->NormaliseU(*current_u, this->m_vertices[this->m_next_vert_pair_index]);
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			direction_change = false;
			this->m_next_vert_pair_index = (this->m_next_vert_pair_index + 1) % 300;
			this->FillInDegenerate(this->m_vertices + flipIndex);
		} else {
			float textureU = this->m_current_texture_U;
			float endU = textureU + distance;
			float tangentW = AP_F4(tangent.m_Vector)[3];
			uint32_t quadIndex;
			if (endU < 15.9f) {
				MAv4 colour;
				AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, this->m_skid_alpha * this->m_alpha_ramp * 0.5f);
				float oldX = AP_F4((this->m_current_position).m_Vector)[0];
				float oldY = AP_F4((this->m_current_position).m_Vector)[1];
				float oldZ = AP_F4((this->m_current_position).m_Vector)[2];
				float oldW = AP_F4((this->m_current_position).m_Vector)[3];
				float width = this->m_skid_width;
				AP_SET4((this->m_current_position).m_Vector, posX, posY, posZ, posW);
				AP_SET4((this->m_current_direction).m_Vector, tangentX, tangentY, tangentZ, tangentW);
				float sideScale = 1.0f / SQRT(sideX * sideX + sideY * sideY + sideZ * sideZ);
				quadIndex = this->m_next_vert_pair_index;
				float offsetX = sideX * sideScale * width;
				float offsetY = sideY * sideScale * width;
				float offsetZ = sideZ * sideScale * width;
				AP_SET4((this->m_previous_position).m_Vector, oldX, oldY, oldZ, oldW);
				this->m_previous_texture_U = textureU;
				MAv4 Rpos;
				AP_SET4(Rpos.m_Vector, posX - offsetX, posY - offsetY, posZ - offsetZ, posW - 0.0f);
				MAv4 Lpos;
				AP_SET4(Lpos.m_Vector, posX + offsetX, posY + offsetY, posZ + offsetZ, posW + 0.0f);
				this->m_current_texture_U = endU;
				this->SetVertPair(quadIndex, Lpos, Rpos, ground_normal, endU, colour);
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				quadIndex = this->m_next_vert_pair_index;
				distance = 0.0f;
			} else {
				float splitLength = 15.9f - textureU;
				float alphaRamp = this->m_alpha_ramp;
				MAv4 colour;
				AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, this->m_skid_alpha * alphaRamp * 0.5f);
				float oldX = AP_F4((this->m_current_position).m_Vector)[0];
				float oldY = AP_F4((this->m_current_position).m_Vector)[1];
				float oldZ = AP_F4((this->m_current_position).m_Vector)[2];
				float oldW = AP_F4((this->m_current_position).m_Vector)[3];
				float fraction = splitLength / distance;
				float width = this->m_skid_width;
				AP_SET4((this->m_previous_position).m_Vector, oldX, oldY, oldZ, oldW);
				AP_SET4((this->m_current_direction).m_Vector, tangentX, tangentY, tangentZ, tangentW);
				float sideScale = 1.0f / SQRT(sideX * sideX + sideY * sideY + sideZ * sideZ);
				quadIndex = this->m_next_vert_pair_index;
				float splitX = oldX + (posX - oldX) * fraction;
				float splitY = oldY + (posY - oldY) * fraction;
				float splitZ = oldZ + (posZ - oldZ) * fraction;
				float splitW = oldW + (posW - oldW) * fraction;
				float offsetX = sideX * sideScale * width;
				float offsetY = sideY * sideScale * width;
				float offsetZ = sideZ * sideScale * width;
				AP_SET4((this->m_current_position).m_Vector, splitX, splitY, splitZ, splitW);
				MAv4 Rpos;
				AP_SET4(Rpos.m_Vector, splitX - offsetX, splitY - offsetY, splitZ - offsetZ, splitW - 0.0f);
				this->m_previous_texture_U = textureU;
				MAv4 Lpos;
				AP_SET4(Lpos.m_Vector, splitX + offsetX, splitY + offsetY, splitZ + offsetZ, splitW + 0.0f);
				this->m_current_texture_U = textureU + splitLength;
				this->SetVertPair(quadIndex, Lpos, Rpos, ground_normal, textureU + splitLength, colour);
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				quadIndex = (this->m_next_vert_pair_index + 1) % 300;
				this->m_next_vert_pair_index = quadIndex;
				struct VertPair *nextPair = this->m_vertices + quadIndex;
				*nextPair = nextPair[-1];
				this->NormaliseU(*current_u, *nextPair);
				if (this->m_num_vert_pairs != 300) {
					this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
				}
				quadIndex = this->m_next_vert_pair_index;
				distance = distance - splitLength;
			}
			this->m_next_vert_pair_index = (quadIndex + 1) % 300;
		}
		this->FadeTrailingEdge();
		if (distance <= 1e-05f) {
			break;
		}
		index = this->m_next_vert_pair_index;
	}
	return;
