// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_ONBIKESTATEMACHINE_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_ONBIKESTATEMACHINE_H

enum OnBikeFullBodyMode {
	OnBikeFullBodyMode_NULLMode = 0,
	OnBikeFullBodyMode_StoppedMode = 1,
	OnBikeFullBodyMode_FootUpMode = 2,
	OnBikeFullBodyMode_FootDownMode = 3,
	OnBikeFullBodyMode_ReverseMode = 4,
	OnBikeFullBodyMode_RideMode = 5,
	OnBikeFullBodyMode_ShuntMode = 6,
	OnBikeFullBodyMode_DeathMode = 7
};

enum OnBikeOverlayMode {
	OnBikeOverlayMode_NULLMode = 0,
	OnBikeOverlayMode_IdleMode = 1,
	OnBikeOverlayMode_DrawMode = 2,
	OnBikeOverlayMode_HoldMode = 3,
	OnBikeOverlayMode_AimMode = 4,
	OnBikeOverlayMode_ReverseMode = 5,
	OnBikeOverlayMode_HolsterMode = 6,
	OnBikeOverlayMode_ReloadMode = 7
};

enum eSteerSegment {
	eSteerSegment_ForwardRight = 0,
	eSteerSegment_Right = 1,
	eSteerSegment_BackwardRight = 2,
	eSteerSegment_BackwardLeft = 3,
	eSteerSegment_Left = 4,
	eSteerSegment_ForwardLeft = 5,
	eSteerSegment_Invalid = 6
};

struct OnBikeStateMachine {
private:
	CharacterData *m_data;
	CCharacter *m_character;
	OnBikeFullBodyMode m_fullBodyMode;
	OnBikeOverlayMode m_overlayMode;
	HAnimInstance m_overlayAnims[4];
	eAnimType m_overlayAnimTypes[4];
	MAv4 m_prevVel;
	float m_forwardsInputFromBike;
	float m_leftRightInputFromBike;
	float m_leftRightInputFromBikeVel;
	CAutoPtr<IWeapon,int> m_copyOfRequestedDrawWeapon;
	int m_overlayIsBusyTimer;
	int m_isShootingTimer;
	eSteerSegment m_playingSteerSegmentAnim;
	int m_aimTimer;
	float m_leftFactor;
	float m_rightFactor;
	bool m_notPlayedFirstAnimYet;
	bool m_forceWeaponInvalidate;
	bool m_hadValidTarget;
	
public:
	OnBikeStateMachine& operator=();
	OnBikeStateMachine();
	OnBikeStateMachine();
	OnBikeStateMachine(OnBikeStateMachine*, int, void);
	void Initialise(CCharacter *character, CharacterData *data);
	void Step(CCharacter *character, CharacterData *data);
	void Release();
	void ExitVehicleImmediate(EVehicleDoor exitDoor, eCharacterOrientation exitOrientation, MAm4 *pExitM);
	bool IsCrouching();
	bool IsStrafing();
	bool IsAiming();
	bool IsShooting();
	bool NeedToStepCharacter();
	void EnteredVehicle(bool bNoWeapon);
private:
	void StepFullBodyMode();
	void StepOverlayMode();
	void SetMode(OnBikeFullBodyMode m);
	void SetOverlayMode(OnBikeOverlayMode m);
	float PlayOverlayAnim(eAnimType anim, OnBikeAnimationSlots slot, bool terminal, float blendInTime);
	void PlayFullBodyAnim(eAnimType anim, float blendInTime);
	void PlayBindPoseAnimation();
	void HandleEvents();
	float HandleBarTimeFromRawInput(float rawInputFromBike);
	void DoFastSteer(bool useBlendIn, bool useBlat);
	EVehicleDoor ExitVehicleGetDoor(MAv4 &vExitUp);
	void ExitVehicle();
	void DoAim(bool useBlat);
	void CheckShootWeapon();
	void SetHandleBarPosition(OnBikeAnimationSlots slot);
	bool IsShunted();
	void SetStoppedMode(bool longBlendIn, bool superLongBlendIn);
	void StoppedMode();
	void SetFootUpMode();
	void FootUpMode();
	void SetFootDownMode();
	void FootDownMode();
	void SetReverseMode();
	void ReverseMode();
	void SetRideMode();
	void RideMode();
	void SetShuntMode(int anim);
	void ShuntMode();
	void SetDeathMode();
	void DeathMode();
	void SetIdleOverlayMode();
	void IdleOverlayMode();
	void SetDrawOverlayMode();
	void DrawOverlayMode();
	void SetHoldOverlayMode();
	void HoldOverlayMode();
	void SetAimOverlayMode();
	void AimOverlayMode();
	void SetReverseOverlayMode();
	void ReverseOverlayMode();
	void SetHolsterOverlayMode();
	void HolsterOverlayMode();
	void SetReloadOverlayMode();
	void ReloadOverlayMode();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void OnBikeStateMachine::~OnBikeStateMachine(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_OnBikeStateMachine.cppCxaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_ONBIKESTATEMACHINE_H
