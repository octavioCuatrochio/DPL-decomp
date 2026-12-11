// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MENU_CMENUEFFECTS_H
#define PROJECTS_DRIVER4_MENU_CMENUEFFECTS_H

struct SMenuEffect {
	short unsigned int nType[2];
	float fTime[2];
	float fData[2];
};

struct SMenuExpBackupData {
	MAreal fX;
	MAreal fY;
	uint8 nFlags;
};

struct SMenuBaseExpData {
	MAreal fTopLeftX;
	MAreal fTopLeftY;
	MAreal fSizeX;
	MAreal fSizeY;
	MAv4 v4Colour;
	MAreal fScale;
	int16 nOnActivate;
	int16 nOnStepping;
	int16 nOnDeactivate;
};

struct SMenuBaseEffectGameData {
	MAv4 v4Colour;
	MAreal fScale;
	MAreal fSpacing;
};

enum EMenuEffectStage {
	eMenuEffectStage_EnterActivate = 0,
	eMenuEffectStage_ProcessActivate = 1,
	eMenuEffectStage_EnterStepping = 2,
	eMenuEffectStage_ProcessStepping = 3,
	eMenuEffectStage_EnterDeactivate = 4,
	eMenuEffectStage_ProcessDeactivate = 5,
	eMenuEffectStage_DeactivateFinished = 6
};

enum EMenuSlideState {
	eMenuSlideState_Idle = 0,
	eMenuSlideState_Sliding = 1,
	eMenuSlideState_Completed = 2
};

struct CMenuEffects {
	SMenuBaseEffectGameData m_BaseEffCurData;
	SMenuEffect *m_pCurEffect;
	SMenuBaseExpData *m_pBaseData;
	SMenuExpBackupData *m_pBackup;
	EMenuSlideState m_eSlideState;
	signed char m_nDirection[2];
	float m_fStartTime[2];
	float m_fEndTime[2];
	float m_fLength[2];
	MAreal m_fInitialSlideOutPos;
	float m_fOffsetData[2];
private:
	EMenuEffectStage m_eStage;
	CAutoPtr<IMenuGUI,int> m_pGui;
	SMenuEffect *m_pReverse;
public:
	__vtbl_ptr_type *$vf25810;
	
	CMenuEffects& operator=();
	CMenuEffects();
	CMenuEffects();
	/* vtable[1] */ virtual CMenuEffects(CMenuEffects*, int, void);
	void Initialise(CAutoPtr<IMenuGUI,int> pGui, SMenuBaseExpData *pBase, SMenuExpBackupData *pBackup, bool bSkipActivateStage);
	void Step();
	void Reset(bool bSkipActivateStage);
	void EnterDeactivateStage();
	void DeactivateInitialise();
	bool IsDeactivateStageFinished();
	void SetupTiming(SMenuEffect *pEffect, uint8 nEffectNum);
	void SetOffset(MAreal pOffsetDataX, MAreal pOffsetDataY);
	EMenuSlideState GetSlideState();
private:
	SMenuEffect* GetEffectPtr(int32 nIndex);
	void KerningStep(uint8 nEffectNum);
	void ScalingStep(uint8 nEffectNum);
	void ScaleUpStep(uint8 nEffectNum);
	void ScaleDownStep(uint8 nEffectNum);
	void AlphaBlendingStep(uint8 nEffectNum);
	void SlideInitialise(bool bSkipActivateStage, SMenuEffect *pEffect);
	bool SlideStep(SMenuEffect *pEffect, bool bReverse);
	void FadeInitialise(bool bSkipActivateStage, uint8 nEffectNum, SMenuEffect *pEffect);
	void EffectMoverInitialise(uint8 nEffectNum, SMenuEffect *pEffect);
	void EffectMoverStep(uint8 nEffectNum);
public:
	/* vtable[2] */ virtual bool FadeStep(uint8 nEffectNum, SMenuEffect *pEffect);
	void ButtonEffectReset();
};

extern __vtbl_ptr_type CMenuEffects virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMenuEffects::~CMenuEffects(int __in_chrg);

#endif // PROJECTS_DRIVER4_MENU_CMENUEFFECTS_H
