// STATUS: NOT STARTED

#include "CMenuEffects.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9737;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

__vtbl_ptr_type CMenuEffects virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuEffects::~CMenuEffects,
		/* .__delta2 = */ -24976
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMenuEffects::FadeStep,
		/* .__delta2 = */ -29552
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CMenuEffects::Initialise(CAutoPtr<IMenuGUI,int> pGui, SMenuBaseExpData *pBase, SMenuExpBackupData *pBackup, bool bSkipActivateStage) {
	CMenuEffects *this;
	SMenuEffect *pTemp;
	CMenuEffects *this;
	int32 nIndex;
}

void CMenuEffects::DeactivateInitialise() {
	SMenuEffect *pEffect;
	CMenuEffects *this;
	int32 nIndex;
}

void CMenuEffects::Step() {
	CMenuEffects *this;
	int32 nIndex;
	SMenuEffect *pOnStepping;
	CMenuEffects *this;
	uint8 i;
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
	CMenuEffects *this;
	int32 nIndex;
	uint8 i;
	CMenuEffects *this;
	int32 nIndex;
}

void CMenuEffects::FadeInitialise(bool bSkipActivateStage, uint8 nEffectNum, SMenuEffect *pEffect) {
	MAv4 *this;
	MAv4 *this;
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
}

bool CMenuEffects::FadeStep(uint8 nEffectNum, SMenuEffect *pEffect) {
	MAreal fExt;
	MAreal fAmount;
	MAv4 *this;
	MAv4 *this;
}

void CMenuEffects::KerningStep(uint8 nEffectNum) {
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
	MAreal fExt;
	MAreal fAmount;
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
}

void CMenuEffects::ScalingStep(uint8 nEffectNum) {
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
	MAreal fExt;
	MAreal fAmount;
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
}

void CMenuEffects::AlphaBlendingStep(uint8 nEffectNum) {
	MAv4 *this;
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
	MAreal fExt;
	MAreal fAmount;
	MAv4 *this;
	MAv4 *this;
	MAv4 *this;
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
}

bool CMenuEffects::SlideStep(SMenuEffect *pEffect, bool bReverse) {
	MAreal fExt;
	MAreal fAmount;
}

void CMenuEffects::ButtonEffectReset() {
	CMenuEffects *this;
	int32 nIndex;
	uint8 i;
	CMenuEffects *this;
	int32 nIndex;
	uint8 i;
	CMenuEffects *this;
	uint8 nEffectNum;
}

void CMenuEffects::ScaleUpStep(uint8 nEffectNum) {
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
	MAreal fExt;
	MAreal fAmount;
}

void CMenuEffects::ScaleDownStep(uint8 nEffectNum) {
	CMenuEffects *this;
	uint8 nEffectNum;
	MAreal fExt;
	MAreal fAmount;
}

void CMenuEffects::EffectMoverInitialise(uint8 nEffectNum, SMenuEffect *pEffect) {
	CMenuEffects *this;
	SMenuEffect *pEffect;
	uint8 nEffectNum;
}

void CMenuEffects::EffectMoverStep(uint8 nEffectNum) {
	MAreal fExt;
	MAreal fCurrentDuration;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
}

CMenuEffects* CMenuEffects::CMenuEffects() {
	SMenuBaseEffectGameData *this;
	MAv4 *this;
	int32 i;
}

void CMenuEffects::~CMenuEffects(int __in_chrg) {}

void CMenuEffects::SetupTiming(SMenuEffect *pEffect, uint8 nEffectNum) {}

void CMenuEffects::SetOffset(MAreal pOffsetDataX, MAreal pOffsetDataY) {}

SMenuEffect* CMenuEffects::GetEffectPtr(int32 nIndex) {}

void CMenuEffects::EnterDeactivateStage() {}

bool CMenuEffects::IsDeactivateStageFinished() {}

void CMenuEffects::Reset(bool bSkipActivateStage) {}

EMenuSlideState CMenuEffects::GetSlideState() {}

void CMenuEffects::SlideInitialise(bool bSkipActivateStage, SMenuEffect *pEffect) {
	CMenuEffects *this;
	SMenuEffect *pEffect;
}
