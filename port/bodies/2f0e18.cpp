	// Rewritten from the asm (0x2f0e18): mid/m1/m2 start as identities (Ghidra read vf0 as all zero).
	if (this->m_pMParts == nullptr || this->m_bStepHierarchyFlattened) {
		return;
	}
	auto identity = [](MAm4 &m) {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(m.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	};
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(this->m_pHierarchy + 1);
	MAm4 *flat = this->m_pMParts->m_FlatHierarchy;
	MAm4 mid, m1, m2, m4VehicleMatrixI;
	identity(mid);
	identity(m1);
	identity(m2);
	MAm4 *stack[8] = {&mid, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
	MAm4 **next = stack + 1;
	this->m_bStepHierarchyFlattened = true;
	bool haveInverse = false;
	sVisitNode *node = this->m_pMPVL;
	if (node->part == 0xffffffffu) {
		return;
	}
	do {
		SNewVehicleHierarchyPart *part = parts + node->part;
		short ref = part->m_MovingPartRef;
		MAm4 *out = flat + ref;
		CVehicle__cMovingPartHolder *holder = this->m_pMParts;
		if (holder == nullptr || holder->m_MParts[ref].data.m_bIdentity || part->m_eType == 2) {
			*out = *next[-1];
		}
		else if (!holder->m_MParts[ref].data.m_bOverride) {
			float *rp = AP_F4(this->m_pHMParts[ref].m_RotationPos.m_Vector);
			float *m1c3 = AP_F4(m1.m_Matrix.col[3]);
			float *m2c3 = AP_F4(m2.m_Matrix.col[3]);
			for (int i = 0; i < 4; i++) {
				m1c3[i] = rp[i];
			}
			for (int i = 0; i < 3; i++) {
				m2c3[i] = 0.0f - rp[i];
			}
			m2c3[3] = 1.0f;
			MAm4 a = m1 * holder->m_MParts[ref].data.m_trans;
			MAm4 b = a * m2;
			*out = *next[-1] * b;
		}
		else {
			if (!haveInverse) {
				haveInverse = true;
				MAm4 vm = this->GetMatrix();
				m4VehicleMatrixI.invertRotateTranslate(vm);
			}
			*out = m4VehicleMatrixI * holder->m_MParts[ref].data.m_trans;
		}
		*next = out;
		next = next + (1 - (int)node->pop);
		node = node + 1;
	} while (node->part != 0xffffffffu);
