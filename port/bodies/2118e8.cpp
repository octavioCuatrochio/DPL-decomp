	struct SStripVertexPNTC vertices[600];
	struct SUpdateModel updater;
	auto decodeX = [](uint16_t x, uint16_t y) { return (float)(int)(((uint32_t)(y & 0x3000) << 4 | (uint32_t)x) - 0x1ffff) * 0.043945614f; };
	auto decodeY = [](uint16_t y) { return (float)(int)((uint32_t)(y & 0xfff) - 0x555) * 0.03663004f; };
	auto decodeZ = [](uint16_t y, uint16_t z) { return (float)(int)(((uint32_t)(y & 0xc000) << 2 | (uint32_t)z) - 0x1ffff) * 0.043945614f; };
	updater.pVertices = vertices;
	uint32_t numVertPairs = this->m_num_vert_pairs;
	uint32_t numVertices = 0;
	if (numVertPairs != 0) {
		struct SStripVertexPNTC *vertex = vertices;
		for (uint32_t i = 0; i < numVertPairs; i++) {
			const struct VertPair &pair = this->m_vertices[i];
			vertex[0].pos[0] = decodeX(pair.m_v0.m_x, pair.m_v0.m_y);
			vertex[0].pos[1] = decodeY(pair.m_v0.m_y);
			vertex[0].pos[2] = decodeZ(pair.m_v0.m_y, pair.m_v0.m_z);
			vertex[0].normal[0] = 0.0f;
			vertex[0].normal[1] = 1.0f;
			vertex[0].normal[2] = 0.0f;
			vertex[0].uv[0] = (float)pair.m_u * 0.0625f;
			vertex[0].uv[1] = 0.0f;
			vertex[0].colour[0] = 1.0f;
			vertex[0].colour[1] = 1.0f;
			vertex[0].colour[2] = 1.0f;
			vertex[0].colour[3] = (float)pair.m_alpha * 0.003921569f;
			vertex[1].pos[0] = decodeX(pair.m_v1.m_x, pair.m_v1.m_y);
			vertex[1].pos[1] = decodeY(pair.m_v1.m_y);
			vertex[1].pos[2] = decodeZ(pair.m_v1.m_y, pair.m_v1.m_z);
			vertex[1].normal[0] = 0.0f;
			vertex[1].normal[1] = 1.0f;
			vertex[1].normal[2] = 0.0f;
			vertex[1].uv[0] = (float)pair.m_u * 0.0625f;
			vertex[1].uv[1] = 1.0f;
			vertex[1].colour[0] = 1.0f;
			vertex[1].colour[1] = 1.0f;
			vertex[1].colour[2] = 1.0f;
			vertex[1].colour[3] = (float)pair.m_alpha * 0.003921569f;
			vertex = vertex + 2;
		}
		numVertices = this->m_num_vert_pairs;
	}
	updater.hModel = this->m_model_handle;
	updater.nNumVertices = numVertices << 1;
	this->m_model_container.m_pPointer->UpdateModel(&updater);
