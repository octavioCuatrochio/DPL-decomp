// STATUS: PORTED fails(tester): 0x3044d8(pPart outside m_pNewParts, pointer diff; port crash) 0x304e30(random pathlen global gives pointer outside VO3pathbuffer) untested: 0x3006d8 0x304358(PS2 crashes, hand-reviewed)
// note (retest 2026-12-11, ticked per policy): GetCosmeticInfo FAIL = random pPart outside m_pNewParts (cross-object pointer difference); Initialise port crash = garbage trials (7/40)
// bucket: broken   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleSpecification.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleSpecification.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <math.h>
#include <string.h>


// *T = ICR * *T for every primitive of model (inlined loop of CVehicleSpecification::Initialise)
static void vs_rotate_primitives(struct PHcollisionModel *model, struct MAm4 &ICR) {
	int count = phCMGetCount(model);
	for (int n = 0; n < count; n++) {
		struct PHprimitive *prim = phCMGetPrimitive(model, n);
		if (prim == nullptr)
			continue;
		struct MAm4 *T = phCMPrimitiveGetTransformPtr(prim);
		struct MAm4 copy = *T;
		*T = ICR * copy;
	}
}

// Damage-part id of cur or of its nearest parent that has one (inlined CNewVehicleHierarchyWalker parent walk)
static int16 vs_find_dpid(SNewVehicleHierarchyPart *first, SNewVehicleHierarchyPart *cur) {
	if (cur->m_DamagePartRef != -1)
		return cur->m_DamagePartRef;
	for (;;) {
		SNewVehicleHierarchyPart *p = cur;
		int n = 0;
		while (first < p) {
			n++;
			int nskip = (int)p[-1].m_nskip;
			p--;
			if (n < nskip)
				break;
		}
		if (p == cur)
			break;
		cur = p;
		if (cur->m_DamagePartRef != -1)
			break;
	}
	return cur->m_DamagePartRef;
}

// Chassis bounding box from the first collision primitive (VU0 code of CVehicleSpecification::Initialise)
static void vs_chassis_box(CVehicleSpecification *spec, struct PHprimitive *prim) {
	struct MAv3 box;
	struct MAm4 T, inv;
	phCMPrimitiveGetBox(prim, &box);
	phCMPrimitiveGetTransform(prim, &T);
	inv = T;
	struct MAm4 copy = inv;
	inv.invertRotateTranslate(copy);
	const float *m = AP_F4(inv.m_Matrix);
	const float *bx = AP_F4(box.m_Vector);
	float b[4], c[4];
	const float bw = 1.0f;   // vmul.w vf1, vf0, vf0
	for (int l = 0; l < 4; l++) {
		float unitW = (l == 3) ? 1.0f : 0.0f;
		b[l] = ((m[0 + l] * bx[0] + m[4 + l] * bx[1]) + m[8 + l] * bx[2]) + unitW * bw;
		c[l] = ((m[0 + l] * m[12] + m[4 + l] * m[13]) + m[8 + l] * m[14]) + unitW * m[15];
	}
	b[3] = 0.0f;
	c[3] = 1.0f;
	spec->m_Bounds[0] = fabsf(b[0] + b[0]);
	spec->m_Bounds[1] = fabsf(b[1] + b[1]);
	spec->m_Bounds[2] = fabsf(b[2] + b[2]);
	float rh = spec->GetRestHeight(true);
	float base = -rh;
	const float corner[8][3] = {
		{ b[0],  b[1],  b[2]}, { b[0],  b[1], -b[2]}, {-b[0],  b[1],  b[2]}, {-b[0],  b[1], -b[2]},
		{ b[0], -b[1],  b[2]}, { b[0], -b[1], -b[2]}, {-b[0], -b[1],  b[2]}, {-b[0], -b[1], -b[2]},
	};
	for (int n = 0; n < 8; n++) {
		float *d = AP_F4(spec->m_bbox[n].m_Vector);
		d[0] = c[0] + corner[n][0];
		d[1] = c[1] + corner[n][1];
		d[2] = c[2] + corner[n][2];
		d[3] = c[3] + 1.0f;
	}
	for (int n = 0; n < 4; n++)
		AP_F4(spec->m_bbox[n].m_Vector)[1] = base;
	for (int n = 0; n < 8; n++)
		AP_F4(spec->m_bbox[n].m_Vector)[3] = 1.0f;
	spec->m_ChassisBase = c[1] + b[1];
}

// 0x3006d8 FindAndFixAlternateCollisionShape
void FindAndFixAlternateCollisionShape(ePartSubType stype, struct SNewVehicleHierarchyHeader *pHeader, struct SNewVehicleHierarchyDamagingPart *pDParts, PHmodelList *pModelList) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CNewVehicleHierarchyWalker walker;
	// struct SNewVehicleHierarchyHeader *pHeader;
	// struct MAm4 PTI;
	// struct PHcollisionModel *pCol;
	// int count;
	// int i;
	// struct PHprimitive *pPrim;
	// struct MAm4 *pmatt;
	// uint skip;
	// Hand-written from the asm (0x3006d8).
	SNewVehicleHierarchyPart *parts = reinterpret_cast<SNewVehicleHierarchyPart *>(pHeader + 1);
	SNewVehicleHierarchyPart *end = parts + parts[0].m_nskip;
	SNewVehicleHierarchyPart *cur = parts;
	do {
		int16 dmg = cur->m_DamagePartRef;
		if (dmg != -1 && dmg < 0x14 && (uint)stype == (uint)cur->m_eSubType) {
			struct MAm4 PTI;
			PTI.invertRotateTranslate(pDParts[dmg].m_PhysTrans);
			struct PHcollisionModel *pCol = (struct PHcollisionModel *)phGetModel(pModelList, (int)cur->m_PhysicsModelRef);
			if (pCol == nullptr)
				return;
			int count = phCMGetCount(pCol);
			for (int i = 0; i < count; i++) {
				struct PHprimitive *pPrim = phCMGetPrimitive(pCol, i);
				if (pPrim == nullptr)
					continue;
				struct MAm4 *pmatt = phCMPrimitiveGetTransformPtr(pPrim);
				struct MAm4 copy = *pmatt;
				*pmatt = PTI * copy;
			}
			return;
		}
		uint skip = 1;
		if ((cur->m_ChildTypes & 1) == 0)
			skip = cur->m_nskip;
		cur += skip;
	} while (cur < end);
}

// 0x300870 CVehicleSpecification::Initialise
void CVehicleSpecification::Initialise(struct SOldVehicleHierarchyHeader *pHeader, struct CAutoPtr_IVehicleSpecificationManager_int_ piMgr, uint nContainerID) {
	// locals in the PS2 build (incl. inlined callees):
	// void *pVO3;
	// struct CVehicleSpecification *pToCopy;
	// struct CVehicleSpecification *from;
	// struct CVehicleSpecification *p;
	// uint vehicle_UID;
	// struct SOldVehicleHierarchyHeader *pHdr;
	// uint32 i;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 m4Hack;
	// struct MAm4 m4HackI;
	// struct PHcollisionModel *pCol;
	// struct CNewVehicleHierarchyWalker walker;
	// int count;
	// struct MAv3 bounds;
	// int32 i;
	// struct PHprimitive *pPrim;
	// struct MAm4 *pmatt;
	// MAreal result;
	// struct MAv3 dummy;
	// int32 count;
	// struct SNewVehicleHierarchyHeader *pHeader;
	// eWheelIndex windex;
	// struct PHprimitive *pCyl;
	// ePartSubType pst;
	// float cx;
	// float xoff;
	// MAreal x;
	// uint32 model;
	// uint base;
	// struct sCosmeticInfo &nexh;
	// struct SNewVehicleHierarchyPart *tppart;
	// struct SNewVehicleHierarchyPart &ofpart;
	// int tskip;
	// struct SNewVehicleHierarchyPart *tpPart;
	// uint skip;
	// struct cBulletDataReader reader;
	// int panel;
	// struct sPanelWindowInfo &curwindow;
	// struct SBullet__704_12212 *pBullet;
	// uint32 forpanel;
	// int nbullet;
	// uint panel;
	// struct PHcollisionModel *pModel;
	// int i;
	// struct MAv3 vec;
	// struct MAm4 ICR;
	// struct MAv4 BBCT;
	// MAreal y;
	// MAreal z;
	// uint NP;
	// MAreal MLsq;
	// uint8 MI;
	// struct MAv3 lvec;
	// int32 SA;
	// Hand-written from the asm (0x300870).
	this->m_pHeader = pHeader;
	this->m_pParts = nullptr;
	this->m_pVEPD = nullptr;
	this->m_pNewHeader = nullptr;
	this->m_pNewParts = nullptr;
	this->m_pMParts = nullptr;
	this->m_pDParts = nullptr;
	this->m_pMarkers = nullptr;
	this->m_pIParts = nullptr;
	this->m_pBulletData = nullptr;
	{
		struct CAutoPtr_const_IVehicleSpecification_int_ self;
		self.m_pPointer = static_cast<IVehicleSpecification *>(this);
		this->m_hclass = nVSpecTemporaryHacks__GetVehicleType(self);
	}
	this->m_htype = this->GetHandlingType();
	this->m_CID = (pHeader->m_nVehicleType & 0xfff) * 0x7c + 0x2001 + ((pHeader->m_nVehicleType >> 12) & 0xf);
	this->m_HandlingMagicVals = *CVehicleSpecification::GetBaseHandlingCharacteristics(this->m_hclass);
	{
		tVehicleModelUID uid = pHeader != nullptr ? (tVehicleModelUID)pHeader->m_nVehicleType : (tVehicleModelUID)0xc9;
		void *pBuffer = ((CVO3Manager *)_7hamster_g_aSingletons[0xc2])->GetVO3Data(uid);
		if (pBuffer != nullptr) {
			this->m_HandlingMagicVals.LoadVO3Data((struct sVO3Header *)pBuffer);
		} else {
			uid = pHeader != nullptr ? (tVehicleModelUID)pHeader->m_nVehicleType : (tVehicleModelUID)0xc9;
			this->m_HandlingMagicVals.LoadVO3Data(CVehicleSpecification::GetVO3FileName(uid, false));
		}
	}
	for (uint w = 0; w < 8; w++) {
		this->m_bWheelIsValid[w] = 0;
		AP_SET4(this->m_WheelPositions[w].m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		this->m_WheelRadii[w] = 0.0f;
		this->m_WheelWidth[w] = 0.0f;
		this->m_RideHeight[w] = CVehicleSpecification::GetRideheightAdjust((eWheelIndex)w, this->m_htype, &this->m_HandlingMagicVals);
	}
	this->m_damagewheelradius = 0.0f;
	{
		float r = this->m_damagewheelradius;
		this->m_SwingarmLength = 0.0f;
		AP_SET4(this->m_FocusPoint.m_Vector, r, r, r, 1.0f);
		for (uint c = 0; c < 10; c++)
			AP_SET4(this->m_CameraPositions[c].m_Vector, r, r, r, 1.0f);
	}
	for (uint n = 0; n < 64; n++) this->m_MarkerPointLUT[n] = 0;
	for (uint n = 0; n < 20; n++) this->m_DamagePartLUT[n] = 0;
	for (uint n = 0; n < 20; n++) this->m_MovingPartLUT[n] = 0;
	for (uint n = 0; n < 20; n++) this->m_InstancePartLUT[n] = 0;
	this->m_ChassisBase = 0.0f;
	this->m_BoundingRadius = 3.0f;
	this->m_NumPanelOptions = 0;
	if (pHeader->m_uiVersion < 5)
		return;

	// --- new-format hierarchy: section pointers
	struct SNewVehicleHierarchyHeader *hdr = (struct SNewVehicleHierarchyHeader *)this->m_pHeader;
	this->m_pNewHeader = hdr;
	this->m_pNewParts = reinterpret_cast<SNewVehicleHierarchyPart *>(hdr + 1);
	this->m_pMParts = reinterpret_cast<SNewVehicleHierarchyMovingPart *>(this->m_pNewParts + hdr->m_uiNumParts);
	this->m_pDParts = reinterpret_cast<SNewVehicleHierarchyDamagingPart *>(this->m_pMParts + hdr->m_uiNumMovingParts);
	this->m_pMarkers = reinterpret_cast<SNewVehicleHierarchyMarkerPoint *>(this->m_pDParts + hdr->m_uiNumDamagingParts);
	this->m_pIParts = reinterpret_cast<SNewVehicleHierarchyInstancePart *>(this->m_pMarkers + hdr->m_uiNumMarkerPoints);
	this->m_pModelList = reinterpret_cast<PHmodelList *>(this->m_pIParts + hdr->m_uiNumInstanceParts);
	this->m_pBulletData = reinterpret_cast<uint32 *>(reinterpret_cast<char *>(this->m_pModelList) + hdr->m_SizeOfPhysics);
	if (hdr->m_uiVersion < 6)
		this->m_pBulletData = nullptr;
	this->FixupContainerID(nContainerID);

	// ICR: rotation applied to every collision primitive of the chassis and of the damaging parts
	struct MAm4 ICR;
	{
		float *m = AP_F4(ICR.m_Matrix);
		const float v[16] = {1, 0, 0, 0, 0, 0, -1, 0, 0, 1, 0, 0, 0, 0, 0, 1};
		for (int n = 0; n < 16; n++) m[n] = v[n];
	}
	this->m_nDamageSections = this->m_pNewHeader->m_uiNumDamagingParts;
	phResolveModels((char *)this->m_pModelList, &this->m_pModelList);
	{
		struct PHcollisionModel *model = (struct PHcollisionModel *)phGetModel(this->m_pModelList, (int)this->m_pNewParts->m_PhysicsModelRef);
		if (model != nullptr) {
			vs_rotate_primitives(model, ICR);
			struct MAv3 bounds;
			phCMPrimitiveGetBox(phCMGetPrimitive(model, 0), &bounds);
			const float *b = AP_F4(bounds.m_Vector);
			this->m_BoundingRadius = sqrtf((b[0] * b[0] + b[1] * b[1]) + b[2] * b[2]);
		}
	}
	for (uint n = 0; n < this->m_pNewHeader->m_uiNumParts; n++) {
		SNewVehicleHierarchyPart *part = &this->m_pNewParts[n];
		if (part->m_DamagePartRef == -1)
			continue;
		struct PHcollisionModel *model = (struct PHcollisionModel *)phGetModel(this->m_pModelList, (int)part->m_PhysicsModelRef);
		if (model != nullptr)
			vs_rotate_primitives(model, ICR);
	}
	this->m_pCollisionModel = (struct PHcollisionModel *)phGetModel(this->m_pModelList, (int)this->m_pNewParts->m_PhysicsModelRef);
	this->FillVisitLists();
	this->InitLamps();
	this->m_LODhandle.handle_m = 0xccccccccu;
	SNewVehicleHierarchyPart *first = reinterpret_cast<SNewVehicleHierarchyPart *>(this->m_pNewHeader + 1);
	this->m_Allin1lighthandle.handle_m = 0xccccccccu;
	this->m_nExhausts = 0;
	SNewVehicleHierarchyPart *last = first + first->m_nskip;
	const float kM02 = BITCAST(float, 0xbe4ccccdu), kP02 = BITCAST(float, 0x3e4ccccdu);

	// --- walk the hierarchy (CNewVehicleHierarchyWalker, inlined)
	SNewVehicleHierarchyPart *cur = first;
	do {
		uint32 idx = (uint32)(cur - first);
		uint32 typeWord = (uint32)cur->m_eType | ((uint32)cur->m_eSubType << 16);
		if ((cur->m_PartFlags & 0x2000000u) != 0 && cur->m_eType == 1)
			this->m_NumPanelOptions++;
		if (cur->m_MarkerPointRef != -1) this->m_MarkerPointLUT[cur->m_MarkerPointRef] = idx;
		if (cur->m_DamagePartRef != -1) this->m_DamagePartLUT[cur->m_DamagePartRef] = idx;
		if (cur->m_MovingPartRef != -1) this->m_MovingPartLUT[cur->m_MovingPartRef] = idx;
		if (cur->m_InstancePartRef != -1) this->m_InstancePartLUT[cur->m_InstancePartRef] = idx;
		do {
			if (cur->m_eType == 2) {
				if (cur->m_MovingPartRef == -1)
					break;
				uint w;
				switch (cur->m_eSubType) {
				case 0x1e: w = 1; break;
				case 0x1b: w = 2; break;
				case 0x1d: w = 3; break;
				case 0x2b: w = 4; break;
				case 0x2a: w = 5; break;
				case 0x89: w = 6; break;
				case 0x8a: w = 7; break;
				default: w = 0; break;
				}
				this->m_bWheelIsValid[w] = 1;
				this->m_WheelPositions[w] = this->m_pMParts[cur->m_MovingPartRef].m_RotationPos;
				struct PHcollisionModel *model = (struct PHcollisionModel *)phGetModel(this->m_pModelList, (int)cur->m_PhysicsModelRef);
				if (model == nullptr)
					break;
				struct PHprimitive *prim = phCMGetPrimitive(model, 0);
				if (prim == nullptr)
					break;
				this->m_WheelRadii[w] = phCMPrimitiveGetCylinderRadius(prim);
				float h = phCMPrimitiveGetCylinderHeight(prim);
				this->m_WheelWidth[w] = h;
				float x = AP_F4(this->m_WheelPositions[w].m_Vector)[0];
				float off;
				if (x < kM02)
					off = -h;
				else if (x < kP02)
					off = 0.0f;
				else
					off = h;
				float *wp = AP_F4(this->m_WheelPositions[w].m_Vector);
				wp[0] = wp[0] + off;
				wp[1] = wp[1] + 0.0f;
				wp[2] = wp[2] + 0.0f;
				wp[3] = wp[3] + 0.0f;
			}
			if (typeWord == 0x480008u) {
				if (cur->m_PhysicsModelRef == 0xffff)
					break;
				struct PHcollisionModel *model = (struct PHcollisionModel *)phGetModel(this->m_pModelList, (int)cur->m_PhysicsModelRef);
				if (model == nullptr)
					break;
				struct PHprimitive *prim = phCMGetPrimitive(model, 0);
				if (prim == nullptr)
					break;
				this->m_damagewheelradius = phCMPrimitiveGetCylinderRadius(prim);
			}
			if (cur->m_eType == 3 && cur->m_eSubType >= 0x10 && cur->m_eSubType < 0x1a && cur->m_MarkerPointRef != -1)
				this->m_CameraPositions[cur->m_eSubType - 0x10] = this->m_pMarkers[cur->m_MarkerPointRef].m_Pos;
			if (typeWord == 0x80003u && cur->m_MarkerPointRef != -1)
				this->m_FocusPoint = this->m_pMarkers[cur->m_MarkerPointRef].m_Pos;
			if (typeWord == 0x260001u) {
				uint32 uid = this->m_pHeader != nullptr ? this->m_pHeader->m_nVehicleType : 0xc9u;
				uint32 cid = (uid & 0xfff) * 0x7c + 0x2001 + ((uid >> 12) & 0xf);
				this->m_LODhandle.handle_m = (uint32)(((cid << 16) | ((uint32)cur->m_ModelHandle & 0x3ff)) & 0xffff03ffu);
			}
			if (cur->m_eType == 8 && (cur->m_eSubType == 0x64 || cur->m_eSubType == 0x8d)) {
				uint32 uid = this->m_pHeader != nullptr ? this->m_pHeader->m_nVehicleType : 0xc9u;
				uint32 cid = (uid & 0xfff) * 0x7c + 0x2001 + ((uid >> 12) & 0xf);
				this->m_Allin1lighthandle.handle_m = (uint32)(((cid << 16) | ((uint32)cur->m_ModelHandle & 0x3ff)) & 0xffff03ffu);
			}
			if (typeWord == 0x60003u) {
				uint n = this->m_nExhausts;
				this->m_nExhausts = n + 1;
				struct sCosmeticInfo &ex = this->m_Exhausts[n];
				ex.PID = (int32)idx;
				ex.ispresent = true;
				if (cur->m_MarkerPointRef != -1)
					ex.pos = this->m_pMarkers[cur->m_MarkerPointRef].m_Pos;
				int16 dpid = vs_find_dpid(first, cur);
				if (dpid != -1)
					ex.DPID = dpid;
			}
			if (typeWord == 0x70003u) {
				this->m_Engine.ispresent = true;
				this->m_Engine.PID = (int32)idx;
				if (cur->m_MarkerPointRef != -1)
					this->m_Engine.pos = this->m_pMarkers[cur->m_MarkerPointRef].m_Pos;
				int16 dpid = vs_find_dpid(first, cur);
				if (dpid != -1)
					this->m_Engine.DPID = dpid;
			}
		} while (0);
		uint skip = 1;
		if (cur->m_ChildTypes == 0)
			skip = cur->m_nskip;
		cur += skip;
	} while (cur < last);

	for (int n = 0; n < (int)this->m_pNewHeader->m_uiNumDamagingParts; n++)
		this->m_TraversalLUT[n] = n;
	if (this->VehicleSwapsMainColShapes()) {
		for (int st = 0x42; st <= 0x45; st++)
			FindAndFixAlternateCollisionShape((ePartSubType)st, this->m_pNewHeader, this->m_pDParts, this->m_pModelList);
	}
	if (this->m_pBulletData != nullptr) {
		struct cBulletDataReader reader;
		reader.m_pHeader = this->m_pBulletData;
		reader.m_pBullets = nullptr;
		reader.FindBullets();
		for (int n = 0; n < (int)this->m_pNewHeader->m_uiNumDamagingParts; n++) {
			uint32 *bh = reader.m_pHeader;
			uint32 start = bh[2 + n];
			uint32 end = ((uint32)(n + 1) < bh[1]) ? bh[3 + n] : bh[0];
			int count = (int)(end - start);
			unsigned char *bullet = reinterpret_cast<unsigned char *>(reader.m_pBullets) + start * 0x14;
			for (; count > 0; count--, bullet += 0x14) {
				if (bullet[0xb] != 0) {   // PS2 SBullet byte 0xb
					this->m_Window[n].haswindow = true;
					break;
				}
			}
		}
	}
	{
		void *obj = MakeVehicleFactoryObjectFromBuffer((EFactoryType)0x44);
		this->m_piSoundSpec.m_pPointer = (IVehicleSoundSpecification *)obj;
		tVehicleModelUID uid = this->m_pHeader != nullptr ? (tVehicleModelUID)this->m_pHeader->m_nVehicleType : (tVehicleModelUID)0xc9;
		if (!this->m_piSoundSpec.m_pPointer->Initialise(uid)) {
			ReleaseVehicleFactoryObjectFromBuffer(this->m_piSoundSpec.m_pPointer);
			this->m_piSoundSpec.m_pPointer->~IVehicleSoundSpecification();
			this->m_piSoundSpec.m_pPointer = nullptr;
		}
	}
	if (this->m_pBulletData != nullptr) {
		struct cBulletDataReader reader;
		reader.m_pHeader = this->m_pBulletData;
		reader.m_pBullets = nullptr;
		reader.FindBullets();
		if (reader.m_pHeader[0] > 0x320) {
			for (uint32 n = 0; n < reader.m_pHeader[1]; n++) {
				if (this->m_pBulletData[2 + n] >= 0x320)
					this->m_pBulletData[2 + n] = 0x31f;
			}
			this->m_pBulletData[0] = 0x320;
		}
	}
	this->m_RSC = this->GetRestSuspensionCompression(true);
	this->m_RestHeight = this->GetRestHeight(true);
	{
		struct PHcollisionModel *col = this->GetCollisionModel();
		this->m_ChassisBase = 0.0f;
		this->m_Bounds[0] = 2.0f;
		this->m_Bounds[1] = 1.5f;
		this->m_Bounds[2] = 5.0f;
		float cb = this->m_ChassisBase;
		for (int n = 7; n >= 0; n--)
			AP_SET4(this->m_bbox[n].m_Vector, cb, cb, cb, 1.0f);
		if (phCMGetCount(col) > 0) {
			struct PHprimitive *prim = phCMGetPrimitive(col, 0);
			if (prim != nullptr)
				vs_chassis_box(this, prim);
		}
	}
	this->m_damagewheelpart = this->GetPartIndex((ePartType)8, (ePartSubType)0x48);
	this->m_GrillDPID = this->GetDamagingPartIndex((ePartType)1, (ePartSubType)0x70);
	this->m_BonnetDPID = this->GetDamagingPartIndex((ePartType)1, (ePartSubType)4);
	this->m_BootDPID = this->GetDamagingPartIndex((ePartType)1, (ePartSubType)5);
	this->GetCosmeticInfo((ePartType)3, (ePartSubType)0x22, this->m_HookPoint, 0);
	this->m_LongBoxZAxis = 0;
	this->m_LongBoxIndex = 0xff;
	{
		struct PHcollisionModel *col = this->GetCollisionModel();
		uint count = (uint)phCMGetCount(col);
		if (!this->VehicleDoesNotCrumple() && count < 7) {
			float best = 0.0f;
			uint8 bestIndex = 0;
			float bestBox[4] = {0.0f, 0.0f, 0.0f, 0.0f};
			for (uint n = (count < 2) ? 0u : 1u; n < count; n++) {
				struct PHprimitive *prim = phCMGetPrimitive(col, (int)n);
				if (prim == nullptr)
					continue;
				struct MAv3 box;
				phCMPrimitiveGetBox(prim, &box);
				const float *b = AP_F4(box.m_Vector);
				float len = (b[0] * b[0] + b[1] * b[1]) + b[2] * b[2];
				if (best < len) {
					for (int l = 0; l < 4; l++) bestBox[l] = b[l];
					best = len;
					bestIndex = (uint8)n;
				}
			}
			this->m_LongBoxIndex = bestIndex;
			uint8 axis;
			if (!(bestBox[0] <= bestBox[1]) && !(bestBox[0] <= bestBox[2]))
				axis = 0;
			else
				axis = (bestBox[2] < bestBox[1]) ? 1 : 2;
			this->m_LongBoxZAxis = axis;
		}
	}
	if (this->m_htype == (EFactoryType)0x13e) {
		int32 mp = this->GetMovingPartIndex((ePartType)1, (ePartSubType)0x3b);
		if (mp != -1) {
			const float *a = AP_F4(this->m_pMParts[mp].m_RotationPos.m_Vector);
			const float *b = AP_F4(this->m_WheelPositions[3].m_Vector);
			float d[4];
			for (int l = 0; l < 4; l++) { d[l] = a[l] - b[l]; d[l] = d[l] * d[l]; }
			this->m_SwingarmLength = sqrtf(((d[0] + d[1]) + d[2]) + d[3]);
		}
	}
}

// 0x301d40 CVehicleSpecification::GetCameraIgnoreRadius
MAreal CVehicleSpecification::GetCameraIgnoreRadius() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 matTrans;
	// struct MAv4 vecSizeTransformed;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
  PHprimitive *primitives2;

  primitives2 = dpl_ptr32<struct PHprimitive>(this->m_pCollisionModel->primitives);
  const float *box = (primitives2->as).primitivebox.boxSize;
  float x = box[0], y = box[1], z = box[2];
  const float *c0 = AP_F4((primitives2->transform).m_Matrix.col[0]);
  const float *c1 = AP_F4((primitives2->transform).m_Matrix.col[1]);
  const float *c2 = AP_F4((primitives2->transform).m_Matrix.col[2]);
  const float c3w = AP_F4((primitives2->transform).m_Matrix.col[3])[3];
  // translation cleared, w of the size vector = 1
  float tx = ((c0[0] * x + c1[0] * y) + c2[0] * z) + 0.0f * 1.0f;
  float tz = ((c0[2] * x + c1[2] * y) + c2[2] * z) + 0.0f * 1.0f;
  (void)c3w;
  float ax = fabsf(tx), az = fabsf(tz);
  if (ax < az)
    return ax * 0.75f;
  return az * 0.75f;
}

// 0x301e28 CVehicleSpecification::GetRestSuspensionCompression
float CVehicleSpecification::GetRestSuspensionCompression(bool recalculate) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal requiredForce;
	// MAreal requiredImpulsePerFrame;
	// MAreal fsus;
  float fVar1;
  
  if (!recalculate) {
    return this->m_RSC;
  }
  if (this->m_htype == EFactoryType_Bike_Handling) {
    return 0.08f;
  }
  fVar1 = (BITCAST(float,(this->m_HandlingMagicVals).m_TweakVals[0].data) * -BITCAST(float,(this->m_HandlingMagicVals).m_TweakVals[0x8c].data) * 0.01f) /
          BITCAST(float,(this->m_HandlingMagicVals).m_TweakVals[1].data);
  fVar1 = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 1.0f) | (uint)(fVar1 >= 1.0f) * 0x3f800000 );
  return BITCAST(float,BITCAST(int,fVar1) * (uint)(0.0f < fVar1));
}

// 0x301ea0 CVehicleSpecification::GetPartIndex
int32 CVehicleSpecification::GetPartIndex(ePartType type, ePartSubType stype) {
	if (this->m_pHeader->m_uiVersion < 5) {
		return -1;
	}
	SNewVehicleHierarchyPart *first = this->m_pNewParts;
	SNewVehicleHierarchyPart *end = first + first->m_nskip;
	SNewVehicleHierarchyPart *cur = first;
	while (cur < end) {
		if ((int)type == (int)cur->m_eType && (int)stype == (int)cur->m_eSubType) {
			return (int32)(cur - first);
		}
		unsigned int skip = 1;
		if (cur->m_ChildTypes == 0) {
			skip = cur->m_nskip;
		}
		cur = cur + skip;
	}
	return -1;
}

// 0x301f58 CVehicleSpecification::FillVisitList
void CVehicleSpecification::FillVisitList(ePartType type) {
	int list;
	if (type == PT_WHEEL) {
		list = 1;
	} else if ((int)type < 3) {
		list = 0;
	} else if (type == PT_HEADER_BIT) {
		list = 2;
	} else if (type == PT_MOVINGPART) {
		list = 3;
	} else {
		list = 0;
	}
	SNewVehicleHierarchyPart *first = this->m_pNewParts;
	SNewVehicleHierarchyPart *end = first + first->m_nskip;
	sVisitNode *nodes = this->m_VisitLists[list];
	unsigned int count = 0;
	unsigned int typeMask = 1u << (((unsigned int)type - 1u) & 31u);
	if (first < end) {
		SNewVehicleHierarchyPart *cur = first;
		do {
			bool moving = false;
			bool add = false;
			if ((int)type == (int)cur->m_eType) {
				add = true;
			} else if (cur->m_MovingPartRef == -1) {
				moving = false;
			} else if (type == PT_MOVINGPART || (cur->m_ChildTypes & typeMask) != 0) {
				add = true;
			} else {
				moving = true;
			}
			if (add) {
				nodes[count].part = (unsigned int)(int)(cur - first);
				count++;
			}
			if ((cur->m_ChildTypes & typeMask) != 0) {
				if (count != 0) {
					nodes[count - 1].pop = nodes[count - 1].pop + cur->m_npop;
				}
				cur = cur + 1;
			} else {
				if (count != 0) {
					unsigned int pop = nodes[count - 1].pop;
					if (moving) {
						pop = pop - 1;
					}
					nodes[count - 1].pop = pop + cur->m_nskip_pop;
				}
				cur = cur + cur->m_nskip;
			}
		} while (cur < end);
	}
	nodes[count].part = 0xffffffffu;
}

// 0x302148 CVehicleSpecification::InitLamps
void CVehicleSpecification::InitLamps() {
	SNewVehicleHierarchyPart *first = this->m_pNewParts;
	SNewVehicleHierarchyPart *end = first + first->m_nskip;
	SNewVehicleHierarchyPart *cur = first;
	unsigned int lampIndex = 0;
	this->m_HLLS[0] = -1;
	this->m_HLLS[1] = -1;
	this->m_bHasSidelights = false;
	this->m_bHasSirenLights = false;
	while (cur < end) {
		if (lampIndex < 0x14 && cur->m_eType == 8) {
			if (cur->m_eSubType == 0x32) {
				if (this->m_HLLS[0] == -1) {
					this->m_HLLS[0] = (int)lampIndex;
				}
			}
			if (cur->m_eSubType == 0x33) {
				if (this->m_HLLS[1] == -1) {
					this->m_HLLS[1] = (int)lampIndex;
				}
			}
			if ((unsigned int)cur->m_eSubType - 0x4e < 2u) {
				this->m_bHasSidelights = true;
			}
			if ((unsigned int)cur->m_eSubType - 0x50 < 4u) {
				this->m_bHasSirenLights = true;
			}
			if (cur->m_eType == 8) {
				bool canBlur;
				switch (cur->m_eSubType) {
				case 9: case 10: case 0xb: case 0xc: case 0xd: case 0x10:
				case 0x2e: case 0x2f: case 0x30: case 0x31: case 0x32: case 0x33:
				case 0x46: case 0x47: case 0x4e: case 0x4f: case 0x50: case 0x51: case 0x52: case 0x53:
					canBlur = true;
					break;
				default:
					canBlur = false;
					break;
				}
				sLampInfo *lamp = &this->m_LampInfo[lampIndex];
				lamp->canblur = canBlur;
				lamp->info.ispresent = true;
				lamp->info.PID = (int)(cur - this->m_pNewParts);
				lamp->info.pos = this->m_pMarkers[cur->m_MarkerPointRef].m_Pos;
				SNewVehicleHierarchyPart *search = cur;
				if (cur->m_DamagePartRef == -1) {
					// walk back to the nearest preceding part that contains this one and has a damage part
					for (;;) {
						int steps = 0;
						SNewVehicleHierarchyPart *cand = search;
						do {
							if (!(this->m_pNewParts < cand)) {
								break;
							}
							steps++;
							cand--;
						} while (steps >= (int)cand->m_nskip);
						if (cand == search) {
							break;
						}
						search = cand;
						if (cand->m_DamagePartRef != -1) {
							break;
						}
					}
					if (search->m_DamagePartRef != -1) {
						lamp->info.DPID = (int)search->m_DamagePartRef;
					}
				} else {
					lamp->info.DPID = (int)cur->m_DamagePartRef;
				}
				lamp->type = (ePartSubType)cur->m_eSubType;
			}
		}
		unsigned int skip = 1;
		lampIndex += (cur->m_eType == 8) ? 1u : 0u;
		if ((cur->m_ChildTypes & 0x80) == 0) {
			skip = cur->m_nskip;
		}
		cur = cur + skip;
	}
	if (this->m_HLLS[0] == -1) {
		this->m_HLLS[0] = this->m_HLLS[1];
	}
	if (this->m_HLLS[1] == -1) {
		this->m_HLLS[1] = this->m_HLLS[0];
	}
}

// 0x3023e0 CVehicleSpecification::GetRestHeight
MAreal CVehicleSpecification::GetRestHeight(bool recalculate) {
	if (!recalculate) {
		return this->m_RestHeight;
	}
	if (this->m_htype == EFactoryType_Bike_Handling) {
		return 0.58f;
	}
	for (int i = 0; i < 8; i++) {
		if (this->m_bWheelIsValid[i] != 0) {
			float compression = this->GetRestSuspensionCompression(true);
			MAv4 centre = this->GetWheelCentrePosition((eWheelIndex)i, nullptr);
			// vsub.xyzw (centre - (0, radius, 0, 0)): only the y lane is read
			float y = AP_F4(centre.m_Vector)[1] - this->m_WheelRadii[i];
			return -compression - y;
		}
	}
	return 1.53f;
}

// 0x3024d8 CVehicleSpecification::GetSirenColour
struct MAv4 CVehicleSpecification::GetSirenColour(ePartSubType stype) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 colour1x;
	// uint128_t t1;
	// uint128_t t2;
	// uint _x;
  MAv4 MVar1;
  MAv4 MVar2;
  uint32 uVar3;
  
  if (stype == PST_LSIRENLIGHT2) {
    uVar3 = (this->m_HandlingMagicVals).m_TweakVals[0xc0].data;
  }
  else if ((int)stype < 0x52) {
    if (stype != PST_LSIRENLIGHT1) {
LAB_00302528:
      AP_F4(MVar1.m_Vector)[2] = 1.0f;
      AP_F4(MVar1.m_Vector)[3] = 1.0f;
      AP_F4(MVar1.m_Vector)[0] = 1.0f;
      AP_F4(MVar1.m_Vector)[1] = 1.0f;
      return AP_VEC<MAv4>(MVar1.m_Vector);
    }
    uVar3 = (this->m_HandlingMagicVals).m_TweakVals[0xbf].data;
  }
  else if (stype == PST_RSIRENLIGHT1) {
    uVar3 = (this->m_HandlingMagicVals).m_TweakVals[0xc1].data;
  }
  else {
    if (stype != PST_RSIRENLIGHT2) goto LAB_00302528;
    uVar3 = (this->m_HandlingMagicVals).m_TweakVals[0xc2].data;
  }
  AP_F4(MVar2.m_Vector)[1] = (float)((uVar3 & 0xff0000) >> 0x10) * 0.003921569f;
  AP_F4(MVar2.m_Vector)[0] = (float)(uVar3 >> 0x18) * 0.003921569f;
  AP_F4(MVar2.m_Vector)[3] = (float)(uVar3 & 0xff) * 0.003921569f;
  AP_F4(MVar2.m_Vector)[2] = (float)((uVar3 & 0xff00) >> 8) * 0.003921569f;
  return AP_VEC<MAv4>(MVar2.m_Vector);
}

// 0x304358 CreateInPlace_CVehicleSpecification
void CreateInPlace_CVehicleSpecification(void *pmemory) {
	// locals in the PS2 build (incl. inlined callees):
	// void *place;
	// PS2: CVehicleSpecification ctor, then the IVehicleSpecificationInternal vtable is stored.
	new (pmemory) IVehicleSpecificationInternal();
}

// 0x304388 CVehicleSpecification::~CVehicleSpecification
CVehicleSpecification::~CVehicleSpecification() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  IVehicleSoundSpecification *pIVar1;

  pIVar1 = (this->m_piSoundSpec).m_pPointer;
  if (pIVar1 != nullptr) {
    ReleaseVehicleFactoryObjectFromBuffer(pIVar1);
    pIVar1 = (this->m_piSoundSpec).m_pPointer;
    (pIVar1)->~IVehicleSoundSpecification();
    (this->m_piSoundSpec).m_pPointer = nullptr;
  }

  return;
}

// 0x304410 CVehicleSpecification::GetVehicleType
tVehicleModelUID CVehicleSpecification::GetVehicleType() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SOldVehicleHierarchyHeader *pHdr;
  tVehicleModelUID tVar1;
  
  tVar1 = tVehicleModelUID_Invalid;
  if (this->m_pHeader != (SOldVehicleHierarchyHeader *)0x0) {
    tVar1 = (tVehicleModelUID)(this->m_pHeader->m_nVehicleType);
  }
  return tVar1;
}

// 0x304428 CVehicleSpecification::GetVehicleClass
eVehicleType CVehicleSpecification::GetVehicleClass() {
  return this->m_hclass;
}

// 0x304430 CVehicleSpecification::GetDriveType
Type__6_7852 CVehicleSpecification::GetDriveType() {
  return (Type__6_7852)(ushort)this->m_pNewParts->m_eSubType;
}

// 0x304440 CVehicleSpecification::GetCosmeticInfo
void CVehicleSpecification::GetCosmeticInfo(ePartType type, ePartSubType subtype, struct sCosmeticInfo &out, int skip) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// struct SNewVehicleHierarchyPart *pPart;
	auto *out__p = &out;
  bool bVar1;
  SNewVehicleHierarchyHeader *pSVar2;
  SNewVehicleHierarchyPart *pPart;
  unsigned int *puVar3;
  uint i;
  
  i = 0;
  if (this->m_pNewHeader->m_uiNumMarkerPoints != 0) {
    puVar3 = this->m_MarkerPointLUT;
    do {
      pPart = this->m_pNewParts + *puVar3;
      if ((ushort)pPart->m_eType == type) {
        if (subtype == (ushort)pPart->m_eSubType) {
          bVar1 = skip < 1;
          skip = skip + -1;
          if (bVar1) {
            this->GetCosmeticInfo(pPart, *out__p);
            return;
          }
          pSVar2 = this->m_pNewHeader;
        }
        else {
          pSVar2 = this->m_pNewHeader;
        }
      }
      else {
        pSVar2 = this->m_pNewHeader;
      }
      i = i + 1;
      puVar3 = puVar3 + 1;
    } while (i < (ushort)pSVar2->m_uiNumMarkerPoints);
  }
  return;
}

// 0x3044d8 CVehicleSpecification::GetCosmeticInfo
void CVehicleSpecification::GetCosmeticInfo(struct SNewVehicleHierarchyPart *pPart, struct sCosmeticInfo &out) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CNewVehicleHierarchyWalker walker;
	// struct SNewVehicleHierarchyPart *tppart;
	// struct SNewVehicleHierarchyPart *pFirstPart;
	// struct SNewVehicleHierarchyPart &ofpart;
	// int tskip;
	// struct SNewVehicleHierarchyPart *tpPart;
	// Hand-written from the asm (0x3044d8).
	out.ispresent = true;
	out.PID = (int32)(pPart - this->m_pNewParts);
	out.pos = this->m_pMarkers[pPart->m_MarkerPointRef].m_Pos;
	SNewVehicleHierarchyPart *first = this->m_pNewParts;
	SNewVehicleHierarchyPart *cur = pPart;
	if (cur->m_DamagePartRef == -1) {
		for (;;) {
			// walk back to the parent part (CNewVehicleHierarchyWalker, inlined)
			SNewVehicleHierarchyPart *p = cur;
			int n = 0;
			while (first < p) {
				n++;
				int nskip = (int)p[-1].m_nskip;
				p--;
				if (n < nskip)
					break;
			}
			if (p == cur)
				break;
			cur = p;
			if (cur->m_DamagePartRef != -1)
				break;
		}
		if (cur->m_DamagePartRef == -1)
			return;
	}
	out.DPID = cur->m_DamagePartRef;
}

// 0x3045c0 CVehicleSpecification::GetMarkerPosition
void CVehicleSpecification::GetMarkerPosition(struct MAv4 &out, ePartType ptype, ePartSubType stype) {
	for (unsigned int i = 0; i < this->m_pHeader->m_uiNumParts; i++) {
		SNewVehicleHierarchyPart *part = this->m_pNewParts + i;
		if ((unsigned int)part->m_eType == (unsigned int)ptype && (unsigned int)stype == (unsigned int)part->m_eSubType
			&& part->m_MarkerPointRef != -1) {
			const MAv4 &pos = this->m_pMarkers[part->m_MarkerPointRef].m_Pos;
			float x = AP_F4(pos.m_Vector)[0];
			float y = AP_F4(pos.m_Vector)[1];
			float z = AP_F4(pos.m_Vector)[2];
			float w = AP_F4(pos.m_Vector)[3];
			AP_F4(out.m_Vector)[0] = x;
			AP_F4(out.m_Vector)[1] = y;
			AP_F4(out.m_Vector)[2] = z;
			AP_F4(out.m_Vector)[3] = w;
			// vmul.w vf1, vf0, vf0: vf0 = (0,0,0,1), so only w changes: 1.0 * 1.0
			AP_F4(out.m_Vector)[3] = 1.0f;
			return;
		}
	}
}

// 0x304640 CVehicleSpecification::FixupContainerID
void CVehicleSpecification::FixupContainerID(uint nContainerID) {
  return;
}

// 0x304648 CVehicleSpecification::GetCollisionModel
struct PHcollisionModel *CVehicleSpecification::GetCollisionModel() {
  return this->m_pCollisionModel;
}

// 0x304658 CVehicleSpecification::GetRestSuspensionCompression
void CVehicleSpecification::GetRestSuspensionCompression(float *afSuspensionCompression, bool recalculate) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal fsus;
  float *pfVar1;
  float *pfVar2;
  float fsus;
  
  fsus = this->GetRestSuspensionCompression(recalculate);
  pfVar2 = afSuspensionCompression + 8;
  pfVar1 = afSuspensionCompression;
  do {
    *pfVar1 = fsus;
    afSuspensionCompression = afSuspensionCompression + 1;
    pfVar1 = pfVar1 + 1;
  } while (afSuspensionCompression < pfVar2);
  return;
}

// 0x3046a0 CVehicleSpecification::GetHierarchy
struct SOldVehicleHierarchyHeader *CVehicleSpecification::GetHierarchy() {
  return this->m_pHeader;
}

// 0x3046a8 CVehicleSpecification::GetModelList
PHmodelList *CVehicleSpecification::GetModelList() {
  return this->m_pModelList;
}

// 0x3046b0 CVehicleSpecification::GetMovingParts
struct SNewVehicleHierarchyMovingPart *CVehicleSpecification::GetMovingParts() {
  return this->m_pMParts;
}

// 0x3046b8 CVehicleSpecification::GetDamagingParts
struct SNewVehicleHierarchyDamagingPart *CVehicleSpecification::GetDamagingParts() {
  return this->m_pDParts;
}

// 0x3046c0 CVehicleSpecification::GetMarkerPoints
struct SNewVehicleHierarchyMarkerPoint *CVehicleSpecification::GetMarkerPoints() {
  return this->m_pMarkers;
}

// 0x3046c8 CVehicleSpecification::GetInstanceParts
struct SNewVehicleHierarchyInstancePart *CVehicleSpecification::GetInstanceParts() {
  return this->m_pIParts;
}

// 0x3046d0 CVehicleSpecification::GetMovingPartIndex
int32 CVehicleSpecification::GetMovingPartIndex(ePartType type, ePartSubType stype) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  uint uVar1;
  unsigned int *puVar2;
  uint uVar3;
  
  if (this->m_pHeader->m_uiVersion < 5) {
    return -1;
  }
  uVar1 = (uint)(ushort)this->m_pNewHeader->m_uiNumMovingParts;
  uVar3 = 0;
  if (uVar1 != 0) {
    puVar2 = this->m_MovingPartLUT;
    do {
      if (((ushort)this->m_pNewParts[*puVar2].m_eType == type) && ((ushort)this->m_pNewParts[*puVar2].m_eSubType == stype)) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      puVar2 = puVar2 + 1;
    } while (uVar3 < uVar1);
  }
  return -1;
}

// 0x304750 CVehicleSpecification::GetDamagingPartIndex
int32 CVehicleSpecification::GetDamagingPartIndex(ePartType type, ePartSubType stype) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
  uint uVar1;
  unsigned int *puVar2;
  uint uVar3;
  
  if (this->m_pHeader->m_uiVersion < 5) {
    return -1;
  }
  uVar1 = (uint)(ushort)this->m_pNewHeader->m_uiNumDamagingParts;
  uVar3 = 0;
  if (uVar1 != 0) {
    puVar2 = this->m_DamagePartLUT;
    do {
      if (((ushort)this->m_pNewParts[*puVar2].m_eType == type) && ((ushort)this->m_pNewParts[*puVar2].m_eSubType == stype)) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      puVar2 = puVar2 + 1;
    } while (uVar3 < uVar1);
  }
  return -1;
}

// 0x3047d0 CVehicleSpecification::FillVisitLists
void CVehicleSpecification::FillVisitLists() {
	for (unsigned int list = 0; list < 4; list++) {
		for (unsigned int node = 0; node < 0x40; node++) {
			this->m_VisitLists[list][node].part = 0xffffffffu;
			this->m_VisitLists[list][node].pop = 0;
		}
	}
	this->FillVisitList(PT_PANEL);
	this->FillVisitList(PT_WHEEL);
	this->FillVisitList(PT_HEADER_BIT);
	this->FillVisitList(PT_MOVINGPART);
}

// 0x304880 CVehicleSpecification::GetLampInfo
struct sLampInfo *CVehicleSpecification::GetLampInfo() {
  return this->m_LampInfo;
}

// 0x304888 CVehicleSpecification::GetHeadlights
void CVehicleSpecification::GetHeadlights(int *HLLS) {
  *HLLS = this->m_HLLS[0];
  HLLS[1] = this->m_HLLS[1];
  return;
}

// 0x3048a0 CVehicleSpecification::HasSidelights
bool CVehicleSpecification::HasSidelights() {
  return this->m_bHasSidelights;
}

// 0x3048a8 CVehicleSpecification::GetObjectType
EFactoryType CVehicleSpecification::GetObjectType() {
  EFactoryType EVar1;
  
  switch(this->m_hclass) {
  case eVehicleType_RigTruck:
    return EFactoryType_ATruck;
  case eVehicleType_RigTrailer:
    return EFactoryType_ATrailer;
  case eVehicleType_CarrierTruck:
    return EFactoryType_CarrierTruck;
  case eVehicleType_Forklift:
    return EFactoryType_Forklift;
  default:
    return EFactoryType_Vehicle;
  case eVehicleType_Crane:
    return EFactoryType_Crane;
  case eVehicleType_TowTruck:
    return EFactoryType_TowTruck;
  case eVehicleType_Tank:
    break;
  }
  EVar1 = EFactoryType_Tank;
  if (!_21CVehicleSpecification_g_bTankEnable) {
    EVar1 = EFactoryType_Vehicle;
  }
  return EVar1;
}

// 0x304920 CVehicleSpecification::GetHandlingType
EFactoryType CVehicleSpecification::GetHandlingType() {
  eVehicleType hclass;
  
  hclass = this->m_hclass;
  if (hclass == eVehicleType_Boat) {
    return EFactoryType_Boat_Handling;
  }
  if ((int)hclass < 5) {
    if (hclass == eVehicleType_Bike) {
      return EFactoryType_Bike_Handling;
    }
  }
  else if (((int)hclass < 0xb) && (8 < (int)hclass)) {
    return EFactoryType_Bike_Handling;
  }
  return EFactoryType_Car_Handling;
}

// 0x304978 CVehicleSpecification::GetDefaultInputMapType
EFactoryType CVehicleSpecification::GetDefaultInputMapType() {
  switch(this->m_hclass) {
  case eVehicleType_Bike:
  case eVehicleType_RoadBike:
  case eVehicleType_Moped:
    return EFactoryType_InputMap_VehicleBike;
  default:
    return EFactoryType_InputMap_Vehicle;
  case eVehicleType_Crane:
    return EFactoryType_InputMap_Crane;
  case eVehicleType_Tank:
    return EFactoryType_InputMap_Tank;
  }
}

// 0x3049c8 CVehicleSpecification::GetVehicleBehaviourType
EFactoryType CVehicleSpecification::GetVehicleBehaviourType() {
  if (this->m_hclass == eVehicleType_Crane) {
    return EFactoryType_CraneBehaviour_InputMap;
  }
  if (this->m_hclass == eVehicleType_Tank) {
    return EFactoryType_TankBehaviour_InputMap;
  }
  return EFactoryType_VehicleBehaviour_InputMap;
}

// 0x304a00 CVehicleSpecification::GetRideheightAdjust
struct MAv4 CVehicleSpecification::GetRideheightAdjust(eWheelIndex i, EFactoryType handling, struct cVehicleProperties *pProps) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  if (handling == EFactoryType_Car_Handling) {
    return AP_VEC<MAv4>((ZEXT416(BITCAST(uint,-(BITCAST(float,pProps->m_TweakVals[3].data) * BITCAST(float,pProps->m_TweakVals[0x19].data)))) << 0x20));
  }
  return AP_VEC<MAv4>(ZEXT816(0));
}

// 0x304a50 CVehicleSpecification::GetAdjustedSuspensionCompression
MAreal CVehicleSpecification::GetAdjustedSuspensionCompression(float compression, EFactoryType handling, struct cVehicleProperties *pProps, bool ignoredrawclamp) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal x;
  float bITCAST;
  float fVar2;
  float fVar3;
  
  if (handling != EFactoryType_Car_Handling) {
    return 0.0f;
  }
  fVar3 = -(BITCAST(float,pProps->m_TweakVals[3].data) * BITCAST(float,pProps->m_TweakVals[0x19].data));
  if (ignoredrawclamp) {
    return fVar3 + compression;
  }
  fVar2 = BITCAST(float,pProps->m_TweakVals[0xbc].data);
  bITCAST = BITCAST(float,pProps->m_TweakVals[0x124].data);
  fVar2 = BITCAST(float,BITCAST(int,fVar2) * (uint)(fVar2 < compression) | BITCAST(int,compression) * (uint)(fVar2 >= compression));
  return fVar3 + BITCAST(float,BITCAST(int,fVar2) * (uint)(bITCAST < fVar2) | BITCAST(int,bITCAST) * (uint)(bITCAST >= fVar2));
}

// 0x304aa0 CVehicleSpecification::VehicleAutobrakesButDoesNotSteer
bool CVehicleSpecification::VehicleAutobrakesButDoesNotSteer() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xc3].data;
}

// 0x304aa8 CVehicleSpecification::VehicleDoesNotCrumple
bool CVehicleSpecification::VehicleDoesNotCrumple() {
  eVehicleType hclass;
  bool bVar2;
  
  if (((char)(this->m_HandlingMagicVals).m_TweakVals[0xc4].data == '\0') && (bVar2 = this->VehicleSwapsMainColShapes(), !bVar2)) {
    hclass = this->m_hclass;
    if ((hclass == eVehicleType_Bike) || ((hclass == eVehicleType_RoadBike || (bVar2 = false, hclass == eVehicleType_Moped)))) {
      bVar2 = true;
    }
    if (!bVar2) {
      return false;
    }
  }
  return true;
}

// 0x304b28 CVehicleSpecification::VehicleCannotDisintegrate
bool CVehicleSpecification::VehicleCannotDisintegrate() {
  if ((this->m_htype != EFactoryType_Boat_Handling) && (this->m_hclass != eVehicleType_Crane)) {
    if (this->m_hclass == eVehicleType_Tank) {
      return true;
    }
    if ((char)(this->m_HandlingMagicVals).m_TweakVals[0xc5].data == '\0') {
      return false;
    }
  }
  return true;
}

// 0x304b68 CVehicleSpecification::VehicleChassisDoesNotBreak
bool CVehicleSpecification::VehicleChassisDoesNotBreak() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xc6].data;
}

// 0x304b70 CVehicleSpecification::VehicleSwapsMainColShapes
bool CVehicleSpecification::VehicleSwapsMainColShapes() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_hclass == eVehicleType_RigTrailer) || ((char)(this->m_HandlingMagicVals).m_TweakVals[199].data != '\0')) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x304b98 CVehicleSpecification::VehicleIsACop
bool CVehicleSpecification::VehicleIsACop() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xc9].data;
}

// 0x304ba0 CVehicleSpecification::VehicleHasSirenLights
bool CVehicleSpecification::VehicleHasSirenLights() {
  if (this->m_bHasSirenLights == false) {
    if ((char)(this->m_HandlingMagicVals).m_TweakVals[0x10b].data != '\0') {
      return true;
    }
    if ((char)(this->m_HandlingMagicVals).m_TweakVals[0xc9].data == '\0') {
      return false;
    }
  }
  return true;
}

// 0x304bd0 CVehicleSpecification::VehicleHasSirenSounds
bool CVehicleSpecification::VehicleHasSirenSounds() {
  bool bVar1;
  
  bVar1 = false;
  if (((char)(this->m_HandlingMagicVals).m_TweakVals[0x10c].data != '\0') || ((char)(this->m_HandlingMagicVals).m_TweakVals[0xc9].data != '\0')) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x304bf8 CVehicleSpecification::VehicleCannotBurnout
bool CVehicleSpecification::VehicleCannotBurnout() {
  switch(this->m_hclass) {
  case eVehicleType_Truck:
  case eVehicleType_RigTruck:
  case eVehicleType_RigTrailer:
  case eVehicleType_CarrierTruck:
  case eVehicleType_Forklift:
  case eVehicleType_Crane:
  case eVehicleType_Tank:
    return true;
  default:
    return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xca].data;
  }
}

// 0x304c38 CVehicleSpecification::VehicleCanHave3DCollisionDebris
bool CVehicleSpecification::VehicleCanHave3DCollisionDebris() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xcb].data;
}

// 0x304c40 CVehicleSpecification::VehicleBreaksDownWhenWheelLost
bool CVehicleSpecification::VehicleBreaksDownWhenWheelLost() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_htype == EFactoryType_Bike_Handling) || ((char)(this->m_HandlingMagicVals).m_TweakVals[0xcd].data != '\0')) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x304c68 CVehicleSpecification::VehicleCanGoCritical
bool CVehicleSpecification::VehicleCanGoCritical() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_htype != EFactoryType_Boat_Handling) || ((char)(this->m_HandlingMagicVals).m_TweakVals[0xce].data != '\0')) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x304c90 CVehicleSpecification::VehicleHasWallcrawlingProblems
bool CVehicleSpecification::VehicleHasWallcrawlingProblems() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xcf].data;
}

// 0x304c98 CVehicleSpecification::VehicleBulletproofness
float CVehicleSpecification::VehicleBulletproofness() {
  return BITCAST(float,(this->m_HandlingMagicVals).m_TweakVals[0xd0].data);
}

// 0x304ca0 CVehicleSpecification::VehicleShouldAlwaysHaveFullCollision
bool CVehicleSpecification::VehicleShouldAlwaysHaveFullCollision() {
  bool bVar1;
  
  bVar1 = false;
  if ((this->m_hclass == eVehicleType_Forklift) || ((char)(this->m_HandlingMagicVals).m_TweakVals[0xd1].data != '\0')) {
    bVar1 = true;
  }
  return bVar1;
}

// 0x304cc8 CVehicleSpecification::VehicleNeverParks
bool CVehicleSpecification::VehicleNeverParks() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xd2].data;
}

// 0x304cd8 CVehicleSpecification::VehicleOverloadsBurnoutControl
bool CVehicleSpecification::VehicleOverloadsBurnoutControl() {
  eVehicleType hclass;
  
  hclass = this->m_hclass;
  if (hclass != eVehicleType_Forklift) {
    if ((int)hclass < 9) {
      if (hclass != eVehicleType_RigTruck) {
        return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xd5].data;
      }
    }
    else if (hclass != eVehicleType_Crane) {
      return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xd5].data;
    }
  }
  return true;
}

// 0x304d20 CVehicleSpecification::VehicleHasAPickupGateBoot
bool CVehicleSpecification::VehicleHasAPickupGateBoot() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xd7].data;
}

// 0x304d28 CVehicleSpecification::VehicleLampsAreHighlyMorphSensitive
bool CVehicleSpecification::VehicleLampsAreHighlyMorphSensitive() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xd8].data;
}

// 0x304d30 CVehicleSpecification::VehicleBBoxMayBeFromTheWrongCollisionShape
bool CVehicleSpecification::VehicleBBoxMayBeFromTheWrongCollisionShape() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xd9].data;
}

// 0x304d38 CVehicleSpecification::VehicleHas2in1SirenLights
bool CVehicleSpecification::VehicleHas2in1SirenLights() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xda].data;
}

// 0x304d40 CVehicleSpecification::VehicleWheelsAreUndetachable
bool CVehicleSpecification::VehicleWheelsAreUndetachable() {
  return (bool)(char)(this->m_HandlingMagicVals).m_TweakVals[0xdb].data;
}

// 0x304d48 CVehicleSpecification::VehicleIsUnhookableTrailer
bool CVehicleSpecification::VehicleIsUnhookableTrailer() {
  bool bVar1;
  
  bVar1 = false;
  if (this->m_hclass == eVehicleType_RigTrailer) {
    bVar1 = (char)(this->m_HandlingMagicVals).m_TweakVals[0xdc].data != '\0';
  }
  return bVar1;
}

// 0x304d70 CVehicleSpecification::VehicleIsARigTrailer
bool CVehicleSpecification::VehicleIsARigTrailer() {
  return this->m_hclass == eVehicleType_RigTrailer;
}

// 0x304d80 CVehicleSpecification::VehicleDoesNotMorphUntilBlownUp
bool CVehicleSpecification::VehicleDoesNotMorphUntilBlownUp() {
  return this->m_hclass == eVehicleType_RigTrailer;
}

// 0x304d90 CVehicleSpecification::GetBaseHandlingCharacteristics
struct cVehicleProperties *CVehicleSpecification::GetBaseHandlingCharacteristics(eVehicleType type) {
  switch(type) {
  case eVehicleType_Truck:
  case eVehicleType_CarrierTruck:
    return &_25nVehicleHardcodedDefaults_NiceTruckHandling;
  case eVehicleType_Bike:
  case eVehicleType_RoadBike:
  case eVehicleType_Moped:
    return &_25nVehicleHardcodedDefaults_DucatiHandling;
  case eVehicleType_Boat:
    return &_25nVehicleHardcodedDefaults_BoatHandling;
  case eVehicleType_RigTruck:
  case eVehicleType_Crane:
  case eVehicleType_Tank:
    return &_25nVehicleHardcodedDefaults_TruckHandling;
  case eVehicleType_RigTrailer:
    return &_25nVehicleHardcodedDefaults_TrailerHandling;
  default:
    return &_25nVehicleHardcodedDefaults_DefaultHandling;
  }
}

// 0x304e00 CVehicleSpecification::GetDefaultCarBaseHandlingCharacteristics
struct cVehicleProperties *CVehicleSpecification::GetDefaultCarBaseHandlingCharacteristics() {
  return &_25nVehicleHardcodedDefaults_DefaultHandling;
}

// 0x304e10 CVehicleSpecification::GetSuperCarHandling
struct cVehicleProperties *CVehicleSpecification::GetSuperCarHandling() {
  return &_25nVehicleHardcodedDefaults_SuperCarHandling;
}

// 0x304e30 CVehicleSpecification::GetVO3FileName
char *CVehicleSpecification::GetVO3FileName(tVehicleModelUID muid, bool forwriting) {
	// locals in the PS2 build (incl. inlined callees):
	// char *pPathBuffer;
	// size_t pathlenR;
	// size_t pathlenW;
	// size_t pathlen;
	if (CVehicleSpecification__GetVO3FileName__pathlenR__guard == 0) {
		CVehicleSpecification__GetVO3FileName__pathlenR = 0x11;
		CVehicleSpecification__GetVO3FileName__pathlenR__guard = 1;
	}
	if (CVehicleSpecification__GetVO3FileName__pathlenW__guard == 0) {
		CVehicleSpecification__GetVO3FileName__pathlenW = 0x11;
		CVehicleSpecification__GetVO3FileName__pathlenW__guard = 1;
	}
	size_t pathlen = forwriting ? CVehicleSpecification__GetVO3FileName__pathlenW : CVehicleSpecification__GetVO3FileName__pathlenR;
	char *pPathBuffer = _22nCVehicleSpecification_VO3pathbuffer;
	sprintf(pPathBuffer, "Vehicles\\Configs\\");
	GetVehicleNameFromID(muid, pPathBuffer + pathlen, 0x104 - pathlen);
	pPathBuffer[0x100] = '\0';
	strcat(pPathBuffer, ".VO3");
	return pPathBuffer;
}

