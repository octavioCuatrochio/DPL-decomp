// STATUS: PORTED untested: 0x238520(mocked GetSkeleton always null) fails: 0x236db0(tester: mocked GetJointCount>22 overruns g_aa_matCheapBones, PS2/PC global layout differs) 0x236f68(tester: mocked invertRotateTranslate leaves boneBindM unwritten) 0x238a60(tester: out-of-range eCheapAnim -1 indexes past arrays) | untested 0x238520 asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Characters/CCharacterRendering.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/CCharacterRendering.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x236db0 CCharacterRendering::Initialise
void CCharacterRendering::Initialise(ECharacterType eType, struct CAutoPtr_HAnimControl_int_ piAnimCon) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 i;
	// uint32 j;
	CCharacterCategoryManager *pCatMan = (CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]);
	this->m_piAnimControl.m_pPointer = piAnimCon.m_pPointer;
	if (!pCatMan->IsCharacterLoaded(eType)) {
		eType = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->DefaultPed();
	}
	{
		float *v = AP_F4(this->m_vecMuzzleLocal.m_Vector);
		v[1] = 1.7f;   // 0x3fd9999a
		v[2] = 0.35f;  // 0x3eb33333
		v[0] = 0.0f;   // sw $zero (bit pattern 0)
	}
	__int128 muzzle;
	memcpy(&muzzle, &this->m_vecMuzzleLocal.m_Vector, 16);
	this->m_eCharacterType = eType;
	memcpy(&this->m_vecLClavLocal.m_Vector, &muzzle, 16);
	this->m_bImFiringMyWeapon = false;
	this->m_pGunFireSfx = nullptr;
	this->m_bRenderShadow = false;
	this->m_bBonesEvaluatedLastDraw = false;
	this->m_fTimeOfLastFullDraw = -1.0f;
	this->m_fTimeOfLastCheapDraw = -1.0f;
	memcpy(&this->m_vecChestLocal.m_Vector, &muzzle, 16);
	memcpy(&this->m_vecRClavLocal.m_Vector, &muzzle, 16);
	if (!CCharRend_VeryCheapOK) {
		// vf0 = (0,0,0,1); vmr32 rotations give the identity columns; col3 = vf0*vf0
		const float col0[4] = {1.0f, 0.0f, 0.0f, 0.0f};
		const float col1[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		const float col2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
		const float col3[4] = {0.0f * 0.0f, 0.0f * 0.0f, 0.0f * 0.0f, 1.0f * 1.0f};
		for (uint32 i = 0; i < 7; i++) {
			g_a_fCheapBoneValidTime[i] = -1.0f;
			for (uint32 j = 0; j < 22; j++) {
				MAm4 &m = g_aa_matCheapBones[i][j];
				memcpy(&m.m_Matrix.col[3], col3, 16);
				memcpy(&m.m_Matrix.col[2], col2, 16);
				memcpy(&m.m_Matrix.col[1], col1, 16);
				memcpy(&m.m_Matrix.col[0], col0, 16);
			}
		}
		this->CalcCheapMatrixPalette(ECheapAnim_Car, 0.5f);
		this->CalcCheapMatrixPalette(ECheapAnim_Bike_Sports, 0.5f);
		this->CalcCheapMatrixPalette(ECheapAnim_Bike_MCross, 0.5f);
		this->CalcCheapMatrixPalette(ECheapAnim_Bike_Chopper, 0.5f);
		CCharRend_VeryCheapOK = true;
	}
	this->m_fScale = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->GetScale(this->m_eCharacterType);
}

// 0x236f68 GetDefaultLookFrom
struct MAm4 GetDefaultLookFrom(uint32 iBone) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 boneBindM;
	// struct CAutoPtr_const_CSkeleton_int_ piSkel;
	// uint32 iBone;
	MAm4 boneBindM;
	CAutoPtr_const_CSkeleton_int_ piSkel = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
	if (piSkel.m_pPointer != nullptr) {
		MAm4 inv;
		memcpy(&inv, &piSkel.m_pPointer->m_pBones[iBone].inverseTransform, sizeof(MAm4));
		boneBindM.invertRotateTranslate(inv);
	} else {
		// identity built from vf0 = (0,0,0,1)
		const float id[4][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
		for (int i = 0; i < 4; i++) memcpy(&boneBindM.m_Matrix.col[i], id[i], 16);
	}
	return boneBindM;
}

// 0x237040 CCharacterRendering::Draw
void CCharacterRendering::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAm4 &m4Matrix, ELodType eLod, int materialSubstance, MAreal alpha, MAreal stepFraction, bool bProp, type__6_11361 eGunType, uint32 uiPropLoc, bool bBlobShadow, bool bLook, struct MAm4 *pm4Look, struct MAm4 *pm4LookFrom, struct MAm4 *pm4LookAnimFrom, ECheapAnim eCheapAnim) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bBlobShadow;
	// bool bLook;
	// struct MAm4 *pm4LookFrom;
	// struct MAm4 *pm4LookAnimFrom;
	// struct SBonedInstanceWrapper BonedInstance;
	// struct SBonedInstanceWrapper BonedInstanceShadow;
	// uint32 shadowID;
	// float fTime;
	// bool draw_character;
	// bool draw_character_shadow;
	// bool draw_character_shadow_only;
	// bool is_model_visible;
	// struct MAm4 defaultM;
	// bool bCheap;
	// ELodType lhs;
	// unsigned int containerId;
	// unsigned int nJointCount;
	// struct CAutoPtr_const_CSkeleton_int_ piSkel;
	// struct MAm4 *pBoneM;
	// bool bLitInstances;
	// struct Illumination lighting;
	// struct CAutoPtr_const_CPropLocator_int_ piPropLocator;
	// unsigned int id;
	// unsigned int iBone;
	// struct MAm4 lookM;
	// struct MAm4 headBindM;
	// struct MAm4 headBindOrientM;
	// struct MAm4 headBindInvM;
	// struct MAm4 headSkelM;
	// struct MAm4 headLookM;
	// uint32 iBone;
	// struct sBlobShadow blobbo;
	// struct SLitStaticInstance staticInstance;
	// uint128_t t2;
	// uint128_t t1;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct MAm4 Mat;
	// struct MAm4 m4MuzzleMatrix;
	// struct MAm4 m4ShellMatrix;
	MAm4 lookFromM;  // sp+0: result written to pm4LookAnimFrom / pm4LookFrom on the early-out paths
	if (_12garage_store_bBypassCharacterDraw || ((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->GetActiveMenuID() == EMenu_VEdit) {
		if (pm4LookAnimFrom == nullptr && pm4LookFrom == nullptr) {
			return;
		}
		lookFromM = GetDefaultLookFrom(20);
	} else {
		SBonedInstanceWrapper BonedInstance;
		uint32 shadowID = 0xffffffffu;
		SBonedInstanceWrapper BonedInstanceShadow;
		SLitBonedInstance &bi = BonedInstance.bonedInstance;
		SLitBonedInstance &bs = BonedInstanceShadow.bonedInstance;
		if (stepFraction < 0.0f) stepFraction = 0.0f;
		if (1.0f < stepFraction) stepFraction = 1.0f;
		this->m_bBonesEvaluatedLastDraw = false;
		float fTime = (float)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * 0.008333334f;  // 0x3c088889
		if (CCharRend_bDoCheapRender) {
			if ((int)eCheapAnim != -1) {
				bool bCheap = false;
				if (eLod == LT_1) {
					bCheap = true;
				} else if (_19CCharacterRendering_Static_bCameraMovingFast && ((int)eLod & LT_3) == 0) {
					bCheap = (uint32)eCheapAnim < 3;
				}
				if (bCheap) {
					this->CheapDraw(piViewport, m4Matrix, materialSubstance, alpha, stepFraction, pm4LookFrom, pm4LookAnimFrom, eCheapAnim, false);
					this->m_fTimeOfLastCheapDraw = fTime;
					return;
				}
				if (fTime - this->m_fTimeOfLastCheapDraw < 0.5f) {
					this->CheapDraw(piViewport, m4Matrix, materialSubstance, alpha, stepFraction, pm4LookFrom, pm4LookAnimFrom, eCheapAnim, true);
					return;
				}
			}
			this->m_fTimeOfLastFullDraw = fTime;
		}
		bool draw_character = ((int)eLod & LT_LODS) != 0;
		bool draw_character_shadow = false;
		bool draw_character_shadow_only = false;
		if (eLod == 0) {
			return;
		}
		bool is_model_visible = false;
		if (draw_character) {
			memcpy(&bi.mtxWorldTransform, &m4Matrix, sizeof(MAm4));
			bi.eLod = eLod;
			unsigned int containerId;
			if (((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->IsCharacterLoaded(this->m_eCharacterType)) {
				containerId = (uint32)this->m_eCharacterType & 0xffffu;
			} else {
				containerId = (uint32)((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->DefaultPed() & 0xffffu;
			}
			bi.hModel.handle_m = (containerId + 0xc00u) << 16;
			is_model_visible = ((StaticInstanceManager *)(_7hamster_g_aSingletons[ESingletonType_StaticInstanceManager]))->IsModelVisible(piViewport, &bi);
		}
		if (eLod == LT_SHADOW) {
			is_model_visible = true;
		}
		if (is_model_visible) {
			if (((int)eLod & LT_SHADOW) != 0) {
				if (!this->m_bRenderShadow) {
					shadowID = 0xffffffffu;
				} else {
					shadowID = 0;
					draw_character_shadow = true;
					draw_character_shadow_only = (eLod == LT_SHADOW);
				}
			}
			if (draw_character_shadow) {
				memcpy(&bs.mtxWorldTransform, &m4Matrix, sizeof(MAm4));
				bs.hModel.handle_m = shadowID | 0x0c000000u;
				bs.fScale = this->m_fScale;
				bs.eLod = eLod;
			}
			((HAnimControl *)this->m_piAnimControl.m_pPointer)->CalculateJointState(stepFraction);
			unsigned int nJointCount = ((HAnimControl *)this->m_piAnimControl.m_pPointer)->GetJointCount();
			for (unsigned int iBone = 0; iBone < nJointCount; iBone++) {
				MAm4 m = ((HAnimControl *)this->m_piAnimControl.m_pPointer)->GetJointMatrix(iBone);
				memcpy(&bi.pBoneTransforms[iBone], &m, sizeof(MAm4));
			}
			CAutoPtr_const_CSkeleton_int_ piSkel = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
			piSkel.m_pPointer->BuildHierarchyEx(bi.pBoneTransforms);
			this->m_bBonesEvaluatedLastDraw = true;
			{
				MAm4 *pBoneM = bi.pBoneTransforms;
				memcpy(&this->m_vecChestLocal.m_Vector, &pBoneM[7].m_Matrix.col[3], 16);
				memcpy(&this->m_vecRClavLocal.m_Vector, &pBoneM[14].m_Matrix.col[3], 16);
				memcpy(&this->m_vecLClavLocal.m_Vector, &pBoneM[8].m_Matrix.col[3], 16);
				if (pm4LookAnimFrom != nullptr) {
					memcpy(pm4LookAnimFrom, &pBoneM[20], sizeof(MAm4));
				}
			}
			if (bLook && pm4Look != nullptr) {
				MAm4 lookM;
				memcpy(&lookM, pm4Look, sizeof(MAm4));
				MAm4 headBindInvM;
				memcpy(&headBindInvM, &piSkel.m_pPointer->m_pBones[20].inverseTransform, sizeof(MAm4));
				MAm4 headBindM;
				headBindM.invertRotateTranslate(headBindInvM);
				// headBindOrientM = headBindM rotation, col3 = vf0 (0,0,0,1)
				MAm4 headBindOrientM;
				memcpy(&headBindOrientM.m_Matrix.col[0], &headBindM.m_Matrix.col[0], 16);
				memcpy(&headBindOrientM.m_Matrix.col[1], &headBindM.m_Matrix.col[1], 16);
				memcpy(&headBindOrientM.m_Matrix.col[2], &headBindM.m_Matrix.col[2], 16);
				{
					const float w[4] = {0.0f, 0.0f, 0.0f, 1.0f};
					memcpy(&headBindOrientM.m_Matrix.col[3], w, 16);
				}
				// headSkelM = identity rotation, translation = head bone position
				MAm4 headSkelM;
				{
					const float c0[4] = {1.0f, 0.0f, 0.0f, 0.0f};
					const float c1[4] = {0.0f, 1.0f, 0.0f, 0.0f};
					const float c2[4] = {0.0f, 0.0f, 1.0f, 0.0f};
					memcpy(&headSkelM.m_Matrix.col[0], c0, 16);
					memcpy(&headSkelM.m_Matrix.col[1], c1, 16);
					memcpy(&headSkelM.m_Matrix.col[2], c2, 16);
					memcpy(&headSkelM.m_Matrix.col[3], &bi.pBoneTransforms[20].m_Matrix.col[3], 16);
				}
				MAm4 headLookM = lookM.operator*(headBindOrientM);
				{
					MAm4 tmp = headSkelM.operator*(headLookM);
					memcpy(&headLookM, &tmp, sizeof(MAm4));
				}
				memcpy(&bi.pBoneTransforms[20], &headLookM, sizeof(MAm4));
				MAm4 baseM;
				memcpy(&baseM, &piSkel.m_pPointer->m_pBones[21].baseTransform, sizeof(MAm4));
				MAm4 tmp = headLookM.operator*(baseM);
				memcpy(&bi.pBoneTransforms[21], &tmp, sizeof(MAm4));
			}
			if (pm4LookFrom != nullptr) {
				memcpy(pm4LookFrom, &bi.pBoneTransforms[20], sizeof(MAm4));
			}
			{
				MAm4 *pBoneM = bi.pBoneTransforms;
				for (unsigned int iBone = 0; iBone < nJointCount; iBone++) {
					MAm4 inv;
					memcpy(&inv, &piSkel.m_pPointer->m_pBones[iBone].inverseTransform, sizeof(MAm4));
					MAm4 res = pBoneM[iBone].operator*(inv);
					memcpy(&pBoneM[iBone], &res, sizeof(MAm4));
					float *t = AP_F4(pBoneM[iBone].m_Matrix.col[3]);
					t[0] = t[0] * this->m_fScale;
					t[1] = t[1] * this->m_fScale;
					t[2] = t[2] * this->m_fScale;
				}
			}
			if (draw_character_shadow) {
				bs.pBoneTransforms = bi.pBoneTransforms;
			}
			Illumination lighting;
			{
				MAv4 where;
				memcpy(&where.m_Vector, &m4Matrix.m_Matrix.col[3], 16);
				((LightingEnvironment *)(_7hamster_g_aSingletons[ESingletonType_LightingEnvironment]))->Illuminate(where, lighting);
			}
			bi.eConfig = LC_AMDIR2;
			memcpy(&bi.ambColour.m_Vector, &lighting.m_ambient_colour.m_Vector, 16);
			memcpy(&bi.light.vDir.m_Vector, &lighting.m_direction.m_Vector, 16);
			memcpy(&bi.light.vColour.m_Vector, &lighting.m_directional_colour.m_Vector, 16);
			bi.whichSubstance = materialSubstance;
			bi.fScale = this->m_fScale;
			if (1e-05f < fabsf(alpha - 1.0f)) {  // 0x3727c5ac
				draw_character_shadow = false;
				bi.fAlpha = alpha;
				draw_character = true;
				bi.eLod = (ELodType)((int)bi.eLod | LT_ALPHA);
			}
			if (draw_character) {
				((CPS2Viewport *)piViewport.m_pPointer)->AddBonedInstance(&bi);
			}
			if (draw_character_shadow) {
				bs.eConfig = bi.eConfig;
				memcpy(&bs.ambColour.m_Vector, &bi.ambColour.m_Vector, 16);
				memcpy(&bs.light.vDir.m_Vector, &bi.light.vDir.m_Vector, 16);
				memcpy(&bs.light.vColour.m_Vector, &bi.light.vColour.m_Vector, 16);
				((CPS2Viewport *)piViewport.m_pPointer)->AddBonedInstance(&bs);
			}
			if (bBlobShadow) {
				sBlobShadow blobbo;
				memcpy(&blobbo.point.m_Vector, &m4Matrix.m_Matrix.col[3], 16);
				memcpy(&blobbo.axis[1].m_Vector, &m4Matrix.m_Matrix.col[1], 16);
				memcpy(&blobbo.axis[0].m_Vector, &m4Matrix.m_Matrix.col[0], 16);
				memcpy(&blobbo.axis[2].m_Vector, &m4Matrix.m_Matrix.col[2], 16);
				AP_F4(blobbo.point.m_Vector)[1] = AP_F4(blobbo.point.m_Vector)[1] + 0.1f;  // 0x3dcccccd
				blobbo.hlength = 0.6f;  // 0x3f19999a
				blobbo.fade = 0.5f;
				blobbo.iscarshadow = false;
				blobbo.hwidth = 0.6f;
				((CISFXServer *)(_7hamster_g_aSingletons[ESingletonType_SFXServer]))->AddBlobShadow(blobbo);
			}
			CAutoPtr_const_CSkeleton_int_ piSkel2 = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
			CPropLocatorManager *pMgr = piSkel2.m_pPointer->m_piPropLocatorManager.m_pPointer;
			CAutoPtr_const_CPropLocator_int_ piPropLocator = pMgr->GetPropLocator((uint32)uiPropLoc);  // vtable slot 4
			if (bProp && (draw_character_shadow || draw_character)) {
				SLitStaticInstance staticInstance;
				staticInstance.hModel.handle_m = 0xccccccccu;
				{
					const float colour[4] = {1.0f, 1.0f, 1.0f, 0.0f};
					memcpy(&staticInstance.colour.m_Vector, colour, 16);
				}
				staticInstance.roomMask = 1;
				staticInstance.distanceFromCamera = 0.0f;
				staticInstance.whichSubstance = 0;
				if (draw_character_shadow_only) {
					if (this->m_bRenderShadow) {
						staticInstance.eLOD = LT_SHADOW;
					}
				} else {
					staticInstance.eLOD = eLod;
					if (!this->m_bRenderShadow) {
						staticInstance.eLOD = (ELodType)((int)eLod & ~LT_SHADOW);
					}
				}
				PI_HANDLE hGadget = ((CGadgetHandler *)(_7hamster_g_aSingletons[ESingletonType_GadgetHandler]))->GetGadgetModelHandle((uint)eGunType);
				unsigned int nContainerID = (uint32)hGadget.handle_m >> 10;
				unsigned int nId = (uint32)hGadget.handle_m & 0x3ffu;
				staticInstance.hModel.handle_m = (nContainerID << 16) | nId;
				if (piPropLocator.m_pPointer != nullptr) {
					MAm4 m4PropMatrix;
					{
						s_PropLocator *pData = piPropLocator.m_pPointer->m_pLocatorData;
						float fScale = this->m_fScale;
						memcpy(&m4PropMatrix, &pData->m_bindTransform, sizeof(MAm4));
						float *t = AP_F4(m4PropMatrix.m_Matrix.col[3]);
						t[0] = t[0] * fScale;
						t[1] = t[1] * fScale;
						t[2] = t[2] * fScale;
					}
					MAm4 boneProp = bi.pBoneTransforms[piPropLocator.m_pPointer->m_pLocatorData->m_boneID].operator*(m4PropMatrix);
					MAm4 Mat = m4Matrix.operator*(boneProp);
					memcpy(&staticInstance.ambColour.m_Vector, &bi.ambColour.m_Vector, 16);
					memcpy(&staticInstance.mtxWorldTransform, &Mat, sizeof(MAm4));
					staticInstance.roomMask = 0xffffffffu;
					staticInstance.eConfig = bi.eConfig;
					memcpy(&staticInstance.light.vDir.m_Vector, &bi.light.vDir.m_Vector, 16);
					memcpy(&staticInstance.light.vColour.m_Vector, &bi.light.vColour.m_Vector, 16);
					if (draw_character_shadow) {
						staticInstance.eLOD = (ELodType)((int)staticInstance.eLOD | LT_SHADOW);
					} else {
						staticInstance.eLOD = (ELodType)((int)staticInstance.eLOD & ~LT_SHADOW);
					}
					((CPS2Viewport *)piViewport.m_pPointer)->AddStaticInstance(&staticInstance);
				}
			}
			if (piPropLocator.m_pPointer == nullptr) {
				return;
			}
			MAm4 m4MuzzleMatrix;
			MAm4 m4ShellMatrix;
			if (this->m_bImFiringMyWeapon) {
				memcpy(&this->m_weaponInfo.m_m4Matrix, &m4Matrix, sizeof(MAm4));
				if (draw_character) {
					this->DrawGunFire(BonedInstance, eGunType);
				} else {
					this->CalcEffectPositions(BonedInstance, eGunType, m4MuzzleMatrix, m4ShellMatrix, uiPropLoc);
				}
				this->m_bImFiringMyWeapon = false;
			} else {
				this->CalcEffectPositions(BonedInstance, eGunType, m4MuzzleMatrix, m4ShellMatrix, uiPropLoc);
			}
			return;
		}
		// not visible
		if (pm4LookAnimFrom == nullptr && pm4LookFrom == nullptr) {
			return;
		}
		CAutoPtr_const_CSkeleton_int_ piSkel = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
		MAm4 inv;
		memcpy(&inv, &piSkel.m_pPointer->m_pBones[20].inverseTransform, sizeof(MAm4));
		lookFromM.invertRotateTranslate(inv);
	}
	if (pm4LookAnimFrom != nullptr) {
		memcpy(pm4LookAnimFrom, &lookFromM, sizeof(MAm4));
	}
	if (pm4LookFrom != nullptr) {
		memcpy(pm4LookFrom, &lookFromM, sizeof(MAm4));
	}
}

// 0x237bb0 CCharacterRendering::CheapDraw
void CCharacterRendering::CheapDraw(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAm4 &m4Matrix, int materialSubstance, MAreal alpha, MAreal stepFraction, struct MAm4 *pm4LookFrom, struct MAm4 *pm4LookAnimFrom, ECheapAnim eCheapAnim, bool bShouldBeHigh) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SBonedInstanceWrapper BonedInstance;
	// unsigned int containerId;
	// struct CAutoPtr_const_CSkeleton_int_ piSkel;
	// float fT;
	// float fGameTime;
	// float fCheapAlpha;
	// float fTimeSinceLastFullDraw;
	// float fTimeSinceLastCheapDraw;
	// struct Illumination lighting;
	// float fDuration;
	// MAreal x;
	// MAreal y;
	// struct MAm4 *pBoneM;
	// unsigned int iBone;
	// struct MAm4 matAnim;
	// struct MAm4 matCheap;
	// MAint dummy;
	// uint32 iBone;
	// struct MAm4 headBindM;
	CCharacterCategoryManager *pCatMan = (CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]);
	SBonedInstanceWrapper BonedInstance;
	SLitBonedInstance &bi = BonedInstance.bonedInstance;
	this->m_bBonesEvaluatedLastDraw = false;
	memcpy(&bi.mtxWorldTransform, &m4Matrix, sizeof(MAm4));
	bi.eLod = LT_1;
	unsigned int containerId;
	if (pCatMan->IsCharacterLoaded(this->m_eCharacterType)) {
		containerId = (uint32)this->m_eCharacterType & 0xffffu;
	} else {
		containerId = (uint32)((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->DefaultPed() & 0xffffu;
	}
	bi.hModel.handle_m = (containerId + 0xc00u) << 16;
	if (((StaticInstanceManager *)(_7hamster_g_aSingletons[ESingletonType_StaticInstanceManager]))->IsModelVisible(piViewport, &bi)) {
		CAutoPtr_const_CSkeleton_int_ piSkel = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
		float fGameTime = (float)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * 0.008333334f;  // 0x3c088889
		float fT = 0.5f;
		if ((uint32)eCheapAnim < 3) {
			float fDuration = _25CCharacterCategoryManager_m_a_fAnimDuration[eCheapAnim];
			fT = fmodf(fGameTime, fDuration) / fDuration;
		}
		this->CalcCheapMatrixPalette(eCheapAnim, fT);
		float fCheapAlpha = 1.0f;
		float fTimeSinceLastFullDraw = fGameTime - this->m_fTimeOfLastFullDraw;
		float fTimeSinceLastCheapDraw = fGameTime - this->m_fTimeOfLastCheapDraw;
		if (fTimeSinceLastFullDraw < 0.5f) {
			fCheapAlpha = fTimeSinceLastFullDraw + fTimeSinceLastFullDraw;
			((HAnimControl *)this->m_piAnimControl.m_pPointer)->CalculateJointState(stepFraction);
		} else if (fTimeSinceLastCheapDraw < 0.5f) {
			if (bShouldBeHigh) {
				((HAnimControl *)this->m_piAnimControl.m_pPointer)->CalculateJointState(stepFraction);
				fCheapAlpha = fCheapAlpha - (fTimeSinceLastCheapDraw + fTimeSinceLastCheapDraw);
			}
		}
		CheapRenderSpeedup *pSpeedup = _19CCharacterRendering_Static_p_Speedup.m_pPointer;
		if (pSpeedup->a_bDataValid[eCheapAnim] && fCheapAlpha == 1.0f) {
			// cached palette
			memcpy(BonedInstance.mtxTransforms, pSpeedup->a_BoneInstances[eCheapAnim].mtxTransforms, sizeof(MAm4) * 22);
		} else {
			MAm4 *pBoneM = g_aa_matCheapBones[eCheapAnim];
			for (unsigned int iBone = 0; iBone < 22; iBone++, pBoneM++) {
				if (fCheapAlpha == 1.0f) {
					memcpy(&bi.pBoneTransforms[iBone], pBoneM, sizeof(MAm4));
				} else {
					AnimLib__CJointState *pState = ((HAnimControl *)this->m_piAnimControl.m_pPointer)->GetJointState(iBone);
					MAm4 matAnim = pState->GetMatrix();
					MAm4 matCheap;
					memcpy(&matCheap, pBoneM, sizeof(MAm4));
					float x = 1.0f - fCheapAlpha;
					for (int c = 0; c < 4; c++) {
						float va[4], vc[4], r[4];
						memcpy(va, &matAnim.m_Matrix.col[c], 16);
						memcpy(vc, &matCheap.m_Matrix.col[c], 16);
						// vmulaw ACC = cheap*1; vmsubax ACC -= cheap*x; vmaddx r = ACC + anim*x
						for (int l = 0; l < 4; l++) r[l] = (vc[l] * 1.0f - vc[l] * x) + va[l] * x;
						memcpy(&bi.pBoneTransforms[iBone].m_Matrix.col[c], r, 16);
					}
				}
			}
			piSkel.m_pPointer->BuildHierarchyEx(bi.pBoneTransforms);
			this->m_bBonesEvaluatedLastDraw = true;
			MAm4 *pBones = bi.pBoneTransforms;
			memcpy(&this->m_vecChestLocal.m_Vector, &pBones[7].m_Matrix.col[3], 16);
			memcpy(&this->m_vecRClavLocal.m_Vector, &pBones[14].m_Matrix.col[3], 16);
			memcpy(&this->m_vecLClavLocal.m_Vector, &pBones[8].m_Matrix.col[3], 16);
			for (uint32 iBone = 0; iBone < 22; iBone++) {
				MAm4 inv;
				memcpy(&inv, &piSkel.m_pPointer->m_pBones[iBone].inverseTransform, sizeof(MAm4));
				MAm4 res = pBones[iBone].operator*(inv);
				memcpy(&pBones[iBone], &res, sizeof(MAm4));
			}
			if (fCheapAlpha == 1.0f) {
				memcpy(pSpeedup->a_BoneInstances[eCheapAnim].mtxTransforms, BonedInstance.mtxTransforms, sizeof(MAm4) * 22);
				_19CCharacterRendering_Static_p_Speedup.m_pPointer->a_bDataValid[eCheapAnim] = true;
			}
		}
		if (this->m_fScale < 0.999f /* 0x3f7fbe77 */ || 1.001f /* 0x3f8020c5 */ < this->m_fScale) {
			MAm4 *pBones = bi.pBoneTransforms;
			for (unsigned int iBone = 0; iBone < 22; iBone++) {
				float *t = AP_F4(pBones[iBone].m_Matrix.col[3]);
				t[0] = t[0] * this->m_fScale;
				t[1] = t[1] * this->m_fScale;
				t[2] = t[2] * this->m_fScale;
			}
		}
		Illumination lighting;
		MAv4 where;
		memcpy(&where.m_Vector, &m4Matrix.m_Matrix.col[3], 16);
		((LightingEnvironment *)(_7hamster_g_aSingletons[ESingletonType_LightingEnvironment]))->Illuminate(where, lighting);
		bi.eConfig = LC_AMDIR2;
		memcpy(&bi.ambColour.m_Vector, &lighting.m_ambient_colour.m_Vector, 16);
		memcpy(&bi.light.vDir.m_Vector, &lighting.m_direction.m_Vector, 16);
		memcpy(&bi.light.vColour.m_Vector, &lighting.m_directional_colour.m_Vector, 16);
		bi.whichSubstance = materialSubstance;
		bi.fScale = this->m_fScale;
		if (1e-05f < fabsf(alpha - 1.0f)) {  // 0x3727c5ac
			bi.fAlpha = alpha;
			bi.eLod = (ELodType)((int)bi.eLod | LT_ALPHA);
		}
		((CPS2Viewport *)piViewport.m_pPointer)->AddBonedInstance(&bi);
	}
	if (pm4LookAnimFrom != nullptr || pm4LookFrom != nullptr) {
		CAutoPtr_const_CSkeleton_int_ piSkel = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
		MAm4 inv;
		memcpy(&inv, &piSkel.m_pPointer->m_pBones[20].inverseTransform, sizeof(MAm4));
		MAm4 headBindM;
		headBindM.invertRotateTranslate(inv);
		if (pm4LookAnimFrom != nullptr) {
			memcpy(pm4LookAnimFrom, &headBindM, sizeof(MAm4));
		}
		if (pm4LookFrom != nullptr) {
			memcpy(pm4LookFrom, &headBindM, sizeof(MAm4));
		}
	}
}

// 0x2382a8 CCharacterRendering::Static_VeryCheapDraw
void CCharacterRendering::Static_VeryCheapDraw(struct CAutoPtr_IViewport_Draw_int_ piViewport, struct MAm4 &m4Matrix, ECharacterType eCharacterType, ECheapAnim eCheapAnim, int materialSubstance, MAreal alpha) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SBonedInstanceWrapper BonedInstance;
	// unsigned int containerId;
	// struct CAutoPtr_const_CSkeleton_int_ piSkel;
	// struct MAm4 *pBoneM;
	// struct Illumination lighting;
	// unsigned int iBone;
	// uint32 iBone;
	SBonedInstanceWrapper BonedInstance;
	SLitBonedInstance &bi = BonedInstance.bonedInstance;
	memcpy(&bi.mtxWorldTransform, &m4Matrix, sizeof(MAm4));
	bi.eLod = LT_1;
	if (!((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->IsCharacterLoaded(eCharacterType)) {
		eCharacterType = ((CCharacterCategoryManager *)(_7hamster_g_aSingletons[ESingletonType_CharacterCategoryManager]))->DefaultPed();
	}
	unsigned int containerId = ((uint32)eCharacterType & 0xffffu) + 0xc00u;
	bi.hModel.handle_m = containerId << 16;
	if (!((StaticInstanceManager *)(_7hamster_g_aSingletons[ESingletonType_StaticInstanceManager]))->IsModelVisible(piViewport, &bi)) {
		return;
	}
	CAutoPtr_const_CSkeleton_int_ piSkel = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
	MAm4 *pBoneM = g_aa_matCheapBones[eCheapAnim];
	for (unsigned int iBone = 0; iBone < 22; iBone++) {
		memcpy(&bi.pBoneTransforms[iBone], &pBoneM[iBone], sizeof(MAm4));
	}
	piSkel.m_pPointer->BuildHierarchyEx(bi.pBoneTransforms);
	MAm4 *pDst = bi.pBoneTransforms;
	for (uint32 iBone = 0; iBone < 22; iBone++) {
		MAm4 inv;
		memcpy(&inv, &piSkel.m_pPointer->m_pBones[iBone].inverseTransform, sizeof(MAm4));
		MAm4 res = pDst[iBone].operator*(inv);
		memcpy(&pDst[iBone], &res, sizeof(MAm4));
	}
	Illumination lighting;
	MAv4 where;
	memcpy(&where.m_Vector, &m4Matrix.m_Matrix.col[3], 16);
	((LightingEnvironment *)(_7hamster_g_aSingletons[ESingletonType_LightingEnvironment]))->Illuminate(where, lighting);
	memcpy(&bi.ambColour.m_Vector, &lighting.m_ambient_colour.m_Vector, 16);
	bi.eConfig = LC_AMDIR2;
	memcpy(&bi.light.vDir.m_Vector, &lighting.m_direction.m_Vector, 16);
	memcpy(&bi.light.vColour.m_Vector, &lighting.m_directional_colour.m_Vector, 16);
	bi.whichSubstance = materialSubstance;
	if (1e-05f < fabsf(alpha - 1.0f)) {  // 0x3727c5ac
		bi.fAlpha = alpha;
		bi.eLod = (ELodType)((int)bi.eLod | LT_ALPHA);
	}
	((CPS2Viewport *)piViewport.m_pPointer)->AddBonedInstance(&bi);
}

// VU0 vmulax/vmadday/vmaddaz/vmaddw: out = ((c0*v.x + c1*v.y) + c2*v.z) + c3*v.w, per lane
static void CCharRend_MulMV(float out[4], const MAm4 &m, const float v[4]) {
	float c[4][4];
	memcpy(c, &m.m_Matrix.col[0], 64);
	float r[4];
	for (int i = 0; i < 4; i++) {
		r[i] = c[0][i] * v[0] + c[1][i] * v[1] + c[2][i] * v[2] + c[3][i] * v[3];
	}
	memcpy(out, r, 16);
}

// 0x238520 CCharacterRendering::CalcEffectPositions
bool CCharacterRendering::CalcEffectPositions(struct SBonedInstanceWrapper &BonedInstance, type__6_11361 eGunType, struct MAm4 &matMuzzleRef, struct MAm4 &matShellRef, uint32 uiPropLoc) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_CPropLocator_int_ piPropLocator;
	// bool bShellEject;
	// struct MAm4 m4PropMatrix;
	// struct MAm4 m4MuzzleLocal;
	// struct MAv4 v4MuzzlePos;
	// struct MAv4 v4ShellPos;
	// struct const_iterator_var begin;
	// struct const_iterator_var end;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct const_iterator_var attractor;
	// EAttractorSubType subtype;
	bool bShellEject = false;
	CAutoPtr_const_CSkeleton_int_ piSkel = ((HAnimSystem *)(_7hamster_g_aSingletons[ESingletonType_HAnimSystem]))->GetSkeleton(0);
	CPropLocatorManager *pMgr = piSkel.m_pPointer->m_piPropLocatorManager.m_pPointer;
	CAutoPtr_const_CPropLocator_int_ piPropLocator = pMgr->GetPropLocator((uint32)uiPropLoc);  // vtable slot 4
	if (piPropLocator.m_pPointer == nullptr) {
		return false;
	}
	MAm4 m4PropMatrix;
	{
		s_PropLocator *pData = piPropLocator.m_pPointer->m_pLocatorData;
		float fScale = this->m_fScale;
		memcpy(&m4PropMatrix, &pData->m_bindTransform, sizeof(MAm4));
		float *t = AP_F4(m4PropMatrix.m_Matrix.col[3]);
		t[0] = t[0] * fScale;
		t[1] = t[1] * fScale;
		t[2] = t[2] * fScale;
	}
	MAm4 *pBones = BonedInstance.bonedInstance.pBoneTransforms;
	MAm4 m4MuzzleLocal = pBones[piPropLocator.m_pPointer->m_pLocatorData->m_boneID].operator*(m4PropMatrix);
	{
		MAm4 tmp = this->m_weaponInfo.m_m4Matrix.operator*(m4MuzzleLocal);
		memcpy(&m4PropMatrix, &tmp, sizeof(MAm4));
	}
	float v4MuzzlePos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	float v4ShellPos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	AttractorManager *pAttrMgr = (AttractorManager *)(_7hamster_g_aSingletons[ESingletonType_AttractorManager]);
	const_iterator_var begin;
	const_iterator_var end;
	begin.m_iter = nullptr;
	end.m_iter = nullptr;
	PI_HANDLE hGadget = ((CGadgetHandler *)(_7hamster_g_aSingletons[ESingletonType_GadgetHandler]))->GetGadgetModelHandle((uint)eGunType);
	unsigned int nContainerID = (uint32)hGadget.handle_m >> 10;
	unsigned int nId = (uint32)hGadget.handle_m & 0x3ffu;
	PI_MODEL_HANDLE hModel;
	hModel.handle_m = (nContainerID << 16) | nId;
	if (pAttrMgr->GetModelAttractors(hModel, begin, end) && begin.m_iter != end.m_iter) {
		attractor__Base *attractor = begin.m_iter;
		do {
			if (((uint32)attractor->m_flags >> 10) == 0xb) {
				EAttractorSubType subtype = attractor->GetSubType();
				if (subtype == EAttractorSubType_GunEffect_MuzzleFlashPistol || subtype == EAttractorSubType_GunEffect_MuzzleFlashMachineGun) {
					MAv4 pos = attractor->GetPosition();
					memcpy(v4MuzzlePos, &pos.m_Vector, 16);
				} else if (subtype == EAttractorSubType_GunEffect_ShellEject) {
					bShellEject = true;
					MAv4 pos = attractor->GetPosition();
					memcpy(v4ShellPos, &pos.m_Vector, 16);
				}
			}
			uint32_t size = unsigned_int_attractor__impl__GetSize_void_((uint32)attractor->m_flags >> 10);
			attractor = (attractor__Base *)((uint8 *)attractor + size);
		} while (attractor != end.m_iter);
	}
	if (this->m_weaponInfo.m_eWeapon == eWeapon70_Shotgun) {
		v4MuzzlePos[1] = v4MuzzlePos[1] + 0.05f;  // 0x3d4ccccd
		v4MuzzlePos[2] = v4MuzzlePos[2] - 0.5f;
	}
	float t1[4];
	CCharRend_MulMV(t1, m4PropMatrix, v4MuzzlePos);
	float t2[4];
	CCharRend_MulMV(t2, m4PropMatrix, v4ShellPos);
	memcpy(&matMuzzleRef.m_Matrix.col[3], t1, 16);
	memcpy(&matMuzzleRef.m_Matrix.col[0], &m4PropMatrix.m_Matrix.col[0], 16);
	memcpy(&matMuzzleRef.m_Matrix.col[1], &m4PropMatrix.m_Matrix.col[1], 16);
	memcpy(&matMuzzleRef.m_Matrix.col[2], &m4PropMatrix.m_Matrix.col[2], 16);
	memcpy(&matShellRef.m_Matrix.col[3], t2, 16);
	memcpy(&matShellRef.m_Matrix.col[0], &m4PropMatrix.m_Matrix.col[0], 16);
	memcpy(&matShellRef.m_Matrix.col[1], &m4PropMatrix.m_Matrix.col[1], 16);
	memcpy(&matShellRef.m_Matrix.col[2], &m4PropMatrix.m_Matrix.col[2], 16);
	float mz[4];
	CCharRend_MulMV(mz, m4MuzzleLocal, v4MuzzlePos);
	memcpy(&this->m_vecMuzzleLocal.m_Vector, mz, 16);
	return bShellEject;
}

// 0x238840 CCharacterRendering::DrawGunFire
void CCharacterRendering::DrawGunFire(struct SBonedInstanceWrapper &BonedInstance, type__6_11361 eGunType) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4MuzzleMatrix;
	// struct MAm4 m4ShellMatrix;
	// bool bShellEject;
	// int flash;
	// CVSfxBulletShell *pShell;
	// struct SCreateFlash MuzzleFlash;
	if (!this->m_bImFiringMyWeapon) {
		return;
	}
	MAm4 m4MuzzleMatrix;
	MAm4 m4ShellMatrix;
	bool bShellEject = this->CalcEffectPositions(BonedInstance, eGunType, m4MuzzleMatrix, m4ShellMatrix, (uint32)this->m_weaponInfo.m_PropLocator);
	int flash;
	// jump table at 0x440a60 (15 entries, unsigned index)
	switch ((uint32)this->m_weaponInfo.m_eWeapon) {
	case 0: case 1: case 2: case 7: case 8:
		flash = 0;
		break;
	case 3: case 4: case 9: case 10: case 11: case 14:
		flash = 1;
		break;
	case 5: case 12:
		flash = 2;
		break;
	default:
		flash = -1;
		break;
	}
	CISFXServer *pSfx = (CISFXServer *)(_7hamster_g_aSingletons[ESingletonType_SFXServer]);
	((CParticleEffectManager *)(_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager]))->AddOneShotParticleEffect(SfxDebrisSmoke /* 0x168d0aa2 */, m4MuzzleMatrix);
	if (bShellEject) {
		CVSfxBulletShell *pShell = pSfx->GetBulletShellFX();
		if (pShell != nullptr) {
			const float *t = AP_F4(m4ShellMatrix.m_Matrix.col[3]);
			const float *d = AP_F4(m4ShellMatrix.m_Matrix.col[0]);
			pShell->Booom(t[0], t[1], t[2], d[0], d[1], d[2]);
		}
	}
	if (flash != -1) {
		void_FragmentManager *pFragMan = (void_FragmentManager *)(_7hamster_g_aSingletons[ESingletonType_FragmentManager]);
		SCreateFlash MuzzleFlash;
		memcpy(&MuzzleFlash.m_instance_to_world, &m4MuzzleMatrix, sizeof(MAm4));
		MuzzleFlash.m_nFlash = (uint8_t)flash;
		MuzzleFlash.m_bFirstPerson = this->m_weaponInfo.m_bFirstPerson;
		pFragMan->CreateFragmentImpl(MuzzleFlash, pFragMan->m_flash, (fragment__Flash **)nullptr);
	}
}

// 0x238a00 CCharacterRendering::CCharacterRendering
CCharacterRendering::CCharacterRendering() {
                    /* end of inlined section */
  (this->m_weaponInfo).m_bFirstPerson = false;
  this->m_fTimeOfLastCheapDraw = -1.0f;
  this->m_fTimeOfLastFullDraw = -1.0f;
  (this->m_piAnimControl).m_pPointer = nullptr;
}

// 0x238a20 CCharacterRendering::~CCharacterRendering
CCharacterRendering::~CCharacterRendering() {
  if ((_7hamster_g_aSingletons[ESingletonType_SFXServer] != 0) && (this->m_pGunFireSfx != nullptr))
  {
    this->m_pGunFireSfx = nullptr;
  }
  return;
}

// 0x238a60 CCharacterRendering::CalcCheapMatrixPalette
void CCharacterRendering::CalcCheapMatrixPalette(ECheapAnim eCheapAnim, float fT) {
	// locals in the PS2 build (incl. inlined callees):
	// struct HAnimClip clip;
	// struct AnimLib__CAnimJoint *p_cheapjoint;
	// unsigned int nJointCount;
	// struct AnimLib__CJointState cheapstate;
	// unsigned int iBone;
	// PS2: clip is a bitwise copy of the generic clip (no constructor call), destroyed at the end.
	alignas(HAnimClip) unsigned char clipBuf[sizeof(HAnimClip)];
	HAnimClip *clip = reinterpret_cast<HAnimClip *>(clipBuf);
	memcpy(clipBuf, &_25CCharacterCategoryManager_m_a_animGeneric[eCheapAnim], sizeof(HAnimClip));
	unsigned int nJointCount = ((HAnimControl *)(this->m_piAnimControl.m_pPointer))->GetJointCount();
	if (!(fT == g_a_fCheapBoneValidTime[eCheapAnim])) {
		g_a_fCheapBoneValidTime[eCheapAnim] = fT;
		AnimLib__CAnimJoint *p_cheapjoint = clip->GetFirstJoint();
		AnimLib__CJointState cheapstate;
		if (nJointCount != 0) {
			MAm4 *pBoneM = g_aa_matCheapBones[eCheapAnim];
			unsigned int iBone = 0;
			do {
				iBone++;
				p_cheapjoint->GetState(cheapstate, fT);
				MAm4 m = cheapstate.GetMatrix();
				memcpy(pBoneM, &m, sizeof(MAm4));
				p_cheapjoint = clip->GetNextJoint();
				pBoneM++;
			} while (iBone < nJointCount);
		}
	}
	clip->~HAnimClip();
}

// 0x238b90 CCharacterRendering::FireWeapon
void CCharacterRendering::FireWeapon(struct MAm4 &m4Matrix, struct MAv4 &v4Direction, EPropLocatorType PropLocator, EWeapons eWeapon, type__6_11361 eGunType, bool bFirstPerson) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CWeaponInfo wi;
	// struct MAm4 &m4Matrix;
	// EPropLocatorType PropLocator;
	// EWeapons eWeapon;
	// bool bFirstPerson;
  float m4Matrix_x;
  float m4Matrix_y;
  float m4Matrix_z;
  float m4Matrix_w;
  float m4Matrix_x2;
  float m4Matrix_y2;
  float m4Matrix_z2;
  float m4Matrix_w2;
  float v4Direction_x;
  float v4Direction_y;
  float v4Direction_z;
  float v4Direction_w;
  float m4Matrix_x3;
  float m4Matrix_y3;
  float m4Matrix_z3;
  float m4Matrix_w3;
  float m4Matrix_x4;
  float m4Matrix_y4;
  float m4Matrix_z4;
  float m4Matrix_w4;
  CWeaponInfo wi;
  
  this->m_bImFiringMyWeapon = true;
  m4Matrix_x4 = AP_F4((m4Matrix.m_Matrix).col[3])[0];
  m4Matrix_y4 = AP_F4((m4Matrix.m_Matrix).col[3])[1];
  m4Matrix_z4 = AP_F4((m4Matrix.m_Matrix).col[3])[2];
  m4Matrix_w4 = AP_F4((m4Matrix.m_Matrix).col[3])[3];
  m4Matrix_x = AP_F4((m4Matrix.m_Matrix).col[0])[0];
  m4Matrix_y = AP_F4((m4Matrix.m_Matrix).col[0])[1];
  m4Matrix_z = AP_F4((m4Matrix.m_Matrix).col[0])[2];
  m4Matrix_w = AP_F4((m4Matrix.m_Matrix).col[0])[3];
  m4Matrix_x3 = AP_F4((m4Matrix.m_Matrix).col[1])[0];
  m4Matrix_y3 = AP_F4((m4Matrix.m_Matrix).col[1])[1];
  m4Matrix_z3 = AP_F4((m4Matrix.m_Matrix).col[1])[2];
  m4Matrix_w3 = AP_F4((m4Matrix.m_Matrix).col[1])[3];
  v4Direction_x = AP_F4(v4Direction.m_Vector)[0];
  v4Direction_y = AP_F4(v4Direction.m_Vector)[1];
  v4Direction_z = AP_F4(v4Direction.m_Vector)[2];
  v4Direction_w = AP_F4(v4Direction.m_Vector)[3];
  m4Matrix_x2 = AP_F4((m4Matrix.m_Matrix).col[2])[0];
  m4Matrix_y2 = AP_F4((m4Matrix.m_Matrix).col[2])[1];
  m4Matrix_z2 = AP_F4((m4Matrix.m_Matrix).col[2])[2];
  m4Matrix_w2 = AP_F4((m4Matrix.m_Matrix).col[2])[3];
  if (&this->m_weaponInfo != &wi) {
    (this->m_weaponInfo).m_bFirstPerson = bFirstPerson;
    AP_SET4((this->m_weaponInfo).m_m4Matrix.m_Matrix.col[0], m4Matrix_x, m4Matrix_y, m4Matrix_z, m4Matrix_w);
    AP_SET4((this->m_weaponInfo).m_m4Matrix.m_Matrix.col[1], m4Matrix_x3, m4Matrix_y3, m4Matrix_z3, m4Matrix_w3);
    AP_SET4((this->m_weaponInfo).m_m4Matrix.m_Matrix.col[2], m4Matrix_x2, m4Matrix_y2, m4Matrix_z2, m4Matrix_w2);
    AP_SET4((this->m_weaponInfo).m_m4Matrix.m_Matrix.col[3], m4Matrix_x4, m4Matrix_y4, m4Matrix_z4, m4Matrix_w4);
    AP_SET4((this->m_weaponInfo).m_v4Direction.m_Vector, v4Direction_x, v4Direction_y, v4Direction_z, v4Direction_w);
    (this->m_weaponInfo).m_PropLocator = PropLocator;
    (this->m_weaponInfo).m_eWeapon = eWeapon;
  }
  return;
}

// 0x238c00 CCharacterRendering::Release
void CCharacterRendering::Release() {
  (this->m_piAnimControl).m_pPointer = nullptr;
  return;
}

