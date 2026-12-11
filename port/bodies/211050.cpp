	float posX = AP_F4(position.m_Vector)[0];
	float posY = AP_F4(position.m_Vector)[1];
	struct VertPair *degen = nullptr;
	uint32_t index = this->m_next_vert_pair_index;
	float tangentX = AP_F4(tangent.m_Vector)[0];
	float tangentY = AP_F4(tangent.m_Vector)[1];
	float tangentZ = AP_F4(tangent.m_Vector)[2];
	if (index - 1 < 0x128) {
		degen = this->m_vertices + index;
		if (this->m_num_vert_pairs != 300) {
			this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
		}
		this->m_next_vert_pair_index = (this->m_next_vert_pair_index + 1) % 300;
	} else {
		while (index != 0) {
			this->m_vertices[this->m_next_vert_pair_index] = this->m_vertices[this->m_next_vert_pair_index - 1];
			if (this->m_num_vert_pairs != 300) {
				this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
			}
			index = (this->m_next_vert_pair_index + 1) % 300;
			this->m_next_vert_pair_index = index;
		}
	}
	float sideX = AP_F4(ground_normal.m_Vector)[1] * tangentZ - tangentY * AP_F4(ground_normal.m_Vector)[2];
	float sideY = AP_F4(ground_normal.m_Vector)[2] * tangentX - tangentZ * AP_F4(ground_normal.m_Vector)[0];
	float sideZ = AP_F4(ground_normal.m_Vector)[0] * tangentY - tangentX * AP_F4(ground_normal.m_Vector)[1];
	float width = this->m_skid_width;
	float sideScale = 1.0f / SQRT(sideX * sideX + sideY * sideY + sideZ * sideZ);
	sideX = sideX * sideScale * width;
	sideY = sideY * sideScale * width;
	sideZ = sideZ * sideScale * width;
	float posZ = AP_F4(position.m_Vector)[2];
	float posW = AP_F4(position.m_Vector)[3];
	MAv4 Rpos;
	AP_SET4(Rpos.m_Vector, posX - sideX, posY - sideY, posZ - sideZ, posW - 0.0f);
	MAv4 Lpos;
	AP_SET4(Lpos.m_Vector, posX + sideX, posY + sideY, posZ + sideZ, posW + 0.0f);
	MAv4 colour;
	AP_SET4(colour.m_Vector, 1.0f, 1.0f, 1.0f, this->m_skid_alpha * this->m_alpha_ramp * 0.5f);
	this->SetVertPair(this->m_next_vert_pair_index, Lpos, Rpos, ground_normal, 0.0f, colour);
	if (this->m_num_vert_pairs != 300) {
		this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
	}
	index = (this->m_next_vert_pair_index + 1) % 300;
	this->m_next_vert_pair_index = index;
	if (index != 0) {
		// The PS2 code copies vertex index - 1 unconditionally; at index 0 that reads memory before the array.
		this->m_vertices[index] = this->m_vertices[index - 1];
	}
	if (this->m_num_vert_pairs != 300) {
		this->m_num_vert_pairs = this->m_num_vert_pairs + 1;
	}
	index = this->m_next_vert_pair_index;
	AP_SET4((this->m_current_position).m_Vector, posX, posY, posZ, posW);
	this->m_current_texture_U = 0.0f;
	AP_SET4((this->m_current_direction).m_Vector, tangentX, tangentY, tangentZ, AP_F4(tangent.m_Vector)[3]);
	AP_SET4((this->m_previous_position).m_Vector, posX, posY, posZ, posW);
	this->m_previous_texture_U = 0.0f;
	this->m_next_vert_pair_index = (index + 1) % 300;
	if (degen != nullptr) {
		this->FillInDegenerate(degen);
	}
	this->FadeTrailingEdge();
	this->m_skid_state = EState_Skidding;
	return;
