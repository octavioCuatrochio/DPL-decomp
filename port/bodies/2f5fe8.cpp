	// Rewritten from the asm (0x2f5fe8).
	if (pOwner == nullptr) {
		pOwner = gpBulletedVehicle;
		if (pOwner == nullptr) {
			return;
		}
	}
	if (0x13 < panelindex) {
		return;
	}
	if (this->m_BulletHoleBkt[holeindex] != 0xff) {
		return;
	}
	SBullet *bullet = &bullets.m_pBullets[holeindex];
	uint material = (bullet->m_bIsOnGlass != 0) ? 1u : 0u;
	uint bucket = 0;
	while (bucket < 8 && 0x10 <= this->m_PanelData[panelindex].m_nActive[material][bucket]) {
		bucket = bucket + 1;
	}
	if (7 < bucket) {
		bucket = 0;
		MAv4 cpos = bullet->CleanPos();
		uint32 *hdr = bullets.m_pHeader;
		uint32 start = hdr[panelindex + 2];
		uint32 end = ((uint32)(panelindex + 1) < hdr[1]) ? hdr[panelindex + 3] : hdr[0];
		float best = 0.0f;
		for (int j = (int)(end - start) - 1; j >= 0; j--) {
			SBullet *b = &bullets.m_pBullets[start + j];
			uint8 bkt = this->m_BulletHoleBkt[start + j];
			if ((uint)(b->m_bIsOnGlass != 0) == material && bkt != 0xff) {
				MAv4 p = b->CleanPos();
				float dx = AP_F4(p.m_Vector)[0] - AP_F4(cpos.m_Vector)[0];
				float dy = AP_F4(p.m_Vector)[1] - AP_F4(cpos.m_Vector)[1];
				float dz = AP_F4(p.m_Vector)[2] - AP_F4(cpos.m_Vector)[2];
				float d = (dx * dx + dy * dy) + dz * dz;
				if (best < d) {
					bucket = bkt;
					best = d;
				}
			}
		}
		if (7 < bucket) {
			return;
		}
		this->FreeBucket(CAutoPtr_const_IVehicleSpecificationInternal_int_{(IVehicleSpecificationInternal *)pOwner->GetSpecification().m_pPointer}, panelindex, (int)material, (int)bucket);
	}
	cQuadDecalBucket **slot = &this->m_pBulletModels[panelindex][material][bucket];
	cQuadDecalBucket *pBucket = *slot;
	if (pBucket == nullptr) {
		float *pp = AP_F4(this->m_PanelData[panelindex].m_pos.m_Vector);
		MAv4 tpos;
		for (int r = 0; r < 4; r++) {
			AP_F4(tpos.m_Vector)[r] = ((AP_F4(m4VehicleMatrix.m_Matrix.col[0])[r] * pp[0] + AP_F4(m4VehicleMatrix.m_Matrix.col[1])[r] * pp[1]) + AP_F4(m4VehicleMatrix.m_Matrix.col[2])[r] * pp[2]) + AP_F4(m4VehicleMatrix.m_Matrix.col[3])[r] * pp[3];
		}
		pBucket = ((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->GetBulletholeRTModel(_13sBulletHolder_materials[material], pri, CAutoPtr_IVehicle_int_{(IVehicle *)pOwner}, tpos);
		*slot = pBucket;
		if (pBucket == nullptr) {
			return;
		}
		this->m_nModels = this->m_nModels + 1;
		this->m_PanelData[panelindex].numbuckets[material] = this->m_PanelData[panelindex].numbuckets[material] + 1;
	}
	if (_13sBulletHolder_materials[material] == eVRTBulletHolesLast && pDSec != nullptr) {
		if ((uint8)pDSec->window.hits < 3) {
			pDSec->window.hits = pDSec->window.hits + 1;
		}
		if (2 <= (uint8)pDSec->window.hits && (uint8)pDSec->window.state == 0) {
			pDSec->SetWindowState(eFrosty, pOwner, false);
		}
		if (2 < (uint8)pDSec->window.hits && (uint8)pDSec->window.state < 2) {
			pDSec->SetWindowState(eSmashed, pOwner, false);
		}
	}
	this->m_BulletHoleBkt[holeindex] = (unsigned char)bucket;
	this->m_PanelData[panelindex].m_nActive[material][bucket] = this->m_PanelData[panelindex].m_nActive[material][bucket] + 1;
	float lerp = (float)(uint)bullet->m_fLerpValue.lerp * 1.5259022e-05f;
	float dmg = 0.0f;
	if (pDSec != nullptr) {
		dmg = pDSec->damage[0] * (1.0f - lerp) + pDSec->damage[1] * lerp;
	}
	float inv = 1.0f - dmg;
	MAv4 cp = bullet->CleanPos();
	MAv4 dp = bullet->DamagePos();
	MAv4 cn = bullet->CleanNorm();
	MAv4 dn = bullet->DamageNorm();
	float pos[4], n[4];
	for (int r = 0; r < 4; r++) {
		pos[r] = AP_F4(cp.m_Vector)[r] * inv + AP_F4(dp.m_Vector)[r] * dmg;
		n[r] = AP_F4(cn.m_Vector)[r] * inv + AP_F4(dn.m_Vector)[r] * dmg;
	}
	pos[3] = 0.0f;
	n[3] = 0.0f;
	auto dot4 = [](const float *a) -> float {
		return ((a[0] * a[0] + a[1] * a[1]) + a[2] * a[2]) + a[3] * a[3];
	};
	// vopmula/vopmsub: a x b
	auto cross = [](const float *a, const float *b, float *out) {
		out[0] = a[1] * b[2] - b[1] * a[2];
		out[1] = a[2] * b[0] - b[2] * a[0];
		out[2] = a[0] * b[1] - b[0] * a[1];
		out[3] = 0.0f;
	};
	float len = dot4(n);
	if (len < 9.9999994e-11f) {
		return;
	}
	float k = 1.0f / sqrtf(len);
	for (int r = 0; r < 4; r++) {
		n[r] = n[r] * k;
	}
	float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
	float side[4];
	cross(n, up, side);
	if (dot4(side) < 9.9999994e-11f) {
		float up2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
		cross(n, up2, side);
		if (dot4(side) < 9.9999994e-11f) {
			return;
		}
	}
	k = 1.0f / sqrtf(dot4(side));
	for (int r = 0; r < 4; r++) {
		side[r] = side[r] * k;
	}
	float u[4];
	cross(n, side, u);
	float s = (material != 0) ? 0.112500004f : 0.0375f;
	MAv4 v1, v2, v3, v4, nv, colour;
	for (int r = 0; r < 4; r++) {
		float p = pos[r] + n[r] * 0.005f;
		pos[r] = p;
		float a = p + side[r] * s;
		float b = p - side[r] * s;
		float c = u[r] * s;
		AP_F4(v1.m_Vector)[r] = a + c;
		AP_F4(v2.m_Vector)[r] = b + c;
		AP_F4(v3.m_Vector)[r] = a - c;
		AP_F4(v4.m_Vector)[r] = b - c;
		AP_F4(nv.m_Vector)[r] = n[r];
		AP_F4(colour.m_Vector)[r] = 1.0f;
	}
	pBucket->AddQuad(v1, nv, 1.0f, 1.0f, colour, v2, nv, 0.0f, 1.0f, colour, v3, nv, 1.0f, 0.0f, colour, v4, nv, 0.0f, 0.0f, colour);
	if (pSFX == nullptr) {
		return;
	}
	MAm4 subrotation;
	if (bullet->m_bIsOnGlass != 0 && pDSec != nullptr && 2 <= (uint8)pDSec->window.state) {
		return;
	}
	if (pDSec != nullptr) {
		int ds = (int)(pDSec - pOwner->m_pDSecs->m_DSecs);
		pOwner->CVehicle::GetFlattenedPartTransform((int32)pOwner->m_pDPLUT[ds], subrotation);
	}
	else {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(subrotation.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	}
	float p4[4] = {pos[0], pos[1], pos[2], 1.0f};
	float n4[4] = {n[0], n[1], n[2], 0.0f};
	auto mul = [](MAm4 &m, const float *v, float *out) {
		for (int r = 0; r < 4; r++) {
			out[r] = ((AP_F4(m.m_Matrix.col[0])[r] * v[0] + AP_F4(m.m_Matrix.col[1])[r] * v[1]) + AP_F4(m.m_Matrix.col[2])[r] * v[2]) + AP_F4(m.m_Matrix.col[3])[r] * v[3];
		}
	};
	float lp[4], ln[4], wpos[4], wnorm[4];
	mul(subrotation, p4, lp);
	mul(subrotation, n4, ln);
	mul(m4VehicleMatrix, ln, wnorm);
	mul(m4VehicleMatrix, lp, wpos);
	pSFX->SetImpactColor(CSFXBULLETIMPACT_TRANSPARENT_WHITE);
	pSFX->Booom(wpos[0], wpos[1], wpos[2], wnorm[0], wnorm[1], wnorm[2]);
	if (bullet->m_bIsOnGlass == 0) {
		CVSfxSparks *sparks = ((CISFXServer *)pOwner->m_piSFXServer.m_pPointer)->GetSparksFX();
		if (sparks != nullptr) {
			sparks->Booom(wpos[0], wpos[1], wpos[2], wnorm[0], wnorm[1], wnorm[2], 1.0f);
		}
	}
