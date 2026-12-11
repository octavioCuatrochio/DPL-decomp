	SLinearMorphInstance inst;
	inst.mtxWorldTransform = m4VehicleMatrix;
	SNewVehicleHierarchyPart *parts = (SNewVehicleHierarchyPart *)(pthis->m_pHierarchy + 1);
	inst.colour = pthis->m_Tint;
	inst.hModel.handle_m = 0xcccccccc;
	inst.roomMask = 1;
	inst.fZone2 = 0.0f;
	inst.eLOD = (ELodType)(LT_NOVISIBILITYTEST | LT_SHADOW);
	inst.whichSubstance = 0;
	inst.distanceFromCamera = 0.0f;
	inst.bDisableShininess = false;
	inst.fAlpha = 0.0f;
	inst.fZone1 = 0.0f;
	sVisitNode *node = pthis->m_pPanelsVL;
	if (node->part == 0xffffffffu) {
		return;
	}
	do {
		SNewVehicleHierarchyPart *part = parts + node->part;
		if ((uint)(part->m_eSubType - 0x25) < 3) {
			ushort modelHandle = part->m_ModelHandle;
			CVehicleSpecification *spec = (CVehicleSpecification *)pthis->GetSpecification().m_pPointer;
			uint type = (uint)spec->GetVehicleType();
			inst.hModel.handle_m = (((type & 0xfff) * 0x7c + 0x2001 + ((type >> 0xc) & 0xf)) << 16) | (modelHandle & 0x3ff);
			((CPS2Viewport *)piViewport.m_pPointer)->AddLinearMorphInstance(&inst);
		}
		node = node + 1;
	} while (node->part != 0xffffffffu);
