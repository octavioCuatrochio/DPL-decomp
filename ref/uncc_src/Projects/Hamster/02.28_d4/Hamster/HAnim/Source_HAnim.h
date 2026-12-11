// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_HANIM_SOURCE_HANIM_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_HANIM_SOURCE_HANIM_H

struct CAnimClipEvent {
	MAreal m_fTime;
	uint32 uiEventCode;
};

struct HAnimClip {
private:
	CAnimClipIndex *m_piClipIndex;
	
public:
	HAnimClip& operator=();
	HAnimClip(CAnimClipIndex *piClipIndex);
	HAnimClip();
	HAnimClip();
	HAnimClip(HAnimClip*, int, void);
	Id& GetId();
	MAq GetRootRotation();
	MAv4 GetRootTranslation();
	float GetDuration();
	float GetBlendOutTime();
	float GetBlendInTime();
	uint32 GetFlags();
	bool IsLoaded();
	bool IsReferenced();
	MAm4 GetJointMatrix(uint32 iJoint, float fTime);
	uint32 GetNumEvents();
	CAnimClipEvent* GetEvent(uint32 uiEvent);
	CAnimJoint* GetNextJoint();
	CAnimJoint* GetFirstJoint();
	bool operator==();
	bool operator!=();
	HAnimClip& operator=();
private:
	CAnimClipIndex* GetClipIndexData();
};

struct HAnimInstance {
private:
	CAutoPtr<SubAnimation,int> m_piSubAnim;
	unsigned char m_ucState;
	unsigned char m_ucPad1;
	unsigned char m_ucPad2;
	unsigned char m_ucPad3;
	
public:
	HAnimInstance(CAutoPtr<SubAnimation,int> piSubAnim, CAutoPtr<HAnimControl,int> piAnimControl, uint32 ulUID);
	HAnimInstance(HAnimInstance*, int, void);
	HAnimInstance();
	HAnimInstance();
	HAnimInstance();
	HAnimClip GetClip(int iClip);
	int AddClip(HAnimClip clip);
	void ReplaceClip(HAnimClip clip, int iClip);
	void EnableTimerUpdates();
	void DisableTimerUpdates();
	void Release();
	void Destroy();
	MAreal GetClipTime(int iClip);
	void SetClipTime(MAreal newAlpha);
	void SetInputDrivenClipTime(MAreal newAlpha, int iClip, bool splat);
	MAreal GetPlaybackSpeed();
	void SetPlaybackSpeed(MAreal multiplier);
	MAreal GetClipBlend(int iClip);
	void SetMasterClipBlend(MAreal fBlend, bool splat);
	bool IsPlaying();
	bool IsFinished();
	bool IsUnstarted();
	t_AnimationOp GetAnimOp();
	void PlayForwards();
	void PlayBackwards();
	bool IsPlayingBackwards();
	bool IsPlayingForwards();
	void SetBlendIn(float fDuration);
	void SetBlendOut(float fDuration);
	void SetRepeat();
	bool HasBlendedIn();
	bool IsInputDriven();
	bool IsTimeDriven();
	void SetNormalisedClipBlends(MAreal *p_fBlends, int iNumBlends, bool bModifyPlaybackRate, bool splat);
	HAnimInstance& operator=(HAnimInstance &other);
	HAnimInstance& operator=();
	bool operator==();
	bool operator!=();
private:
	void SetPlayState();
	unsigned char GetPlayState();
	unsigned char GetPlayState();
	void SetClipBlend(MAreal fBlend, int iClip, bool splat);
	void ForceBlendOut(float fDuration);
	void SetStopFlag();
	COverlayAnimationState* XGetOverlayState();
};

struct HAnimControl {
	CAnimation m_internal;
	CAutoPtr<const CSkeleton,int> m_piSkeleton;
	bool m_bBaseInitialised;
	static unsigned int HAnimControl_uiUniqueIndex;
	
	HAnimControl& operator=();
	HAnimControl();
	HAnimControl();
	HAnimControl(HAnimControl*, int, void);
	void Initialise(uint32 uiSkeletonIndex);
	void Release();
	void Step();
	unsigned int GetJointCount();
	void CalculateJointState(float stepFraction);
	MAm4 GetJointMatrix(unsigned int iJoint);
	MAv4 RootToPelvisTranslation();
	float GetSlotBlend(uint32 slot);
	void SetSlotBlend(unsigned int slot, float value);
	uint32 GetAnimationEvents();
	HAnimInstance PlayAnimation(HAnimClip clip, int iSlot, float fBlendInTime);
	HAnimInstance PlayAnimation();
	void PlayTerminalAnimation(HAnimClip clip, int iSlot, float fSpeed, float fStartPos);
	void PlayTerminalAnimation();
	void StopAnimation(HAnimInstance &anim);
	void RemoveAnimation(HAnimInstance &anim, float fBlendOutTime);
	CJointState* GetJointState(unsigned int iJoint);
private:
	HAnimInstance PlayAnimationInternal(HAnimClip clip, int iSlot, float fBlendInTime, float fBlendOutTime);
};

struct CAutoPtr<CSkeletonManager,int> {
	CSkeletonManager *m_pPointer;
	
	CAutoPtr<CSkeletonManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CSkeletonManager,int>& operator=();
	CSkeletonManager* operator->();
	CSkeletonManager* operator CSkeletonManager *();
	bool operator<();
};

struct HAnimSystem {
private:
	CAutoPtr<CSkeletonManager,int> m_p_SkeletonManager;
	
public:
	HAnimSystem& operator=();
	HAnimSystem();
	HAnimSystem();
	HAnimSystem(HAnimSystem*, int, void);
	void Initialise();
	CAutoPtr<const CSkeleton,int> GetSkeleton(uint32 skeletonIndex);
	HAnimClip GetClip(Id &id);
};

extern unsigned int HAnimControl::HAnimControl_uiUniqueIndex;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CFactory<HAnimControl,EFactoryType_HAnimControl,ECageType_HAnimControl> factory_HAnimControl;
extern CSingleton<HAnimSystem,ESingletonType_HAnimSystem,ECageType_End> singleton_HAnimSystem;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void HAnimClip::~HAnimClip(int __in_chrg);
bool __eq__9HAnimClipPOQ29HAnimClip8NullType_i();
bool __ne__9HAnimClipPOQ29HAnimClip8NullType_i();
void HAnimControl::~HAnimControl(int __in_chrg);
HAnimInstance* __13HAnimInstancePOQ213HAnimInstance8NullType_i();
void HAnimInstance::~HAnimInstance(int __in_chrg);
bool __eq__13HAnimInstancePOQ213HAnimInstance8NullType_i();
bool __ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
HAnimInstance& __as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
void HAnimSystem::~HAnimSystem(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<HAnimControl, HAnimControl, 3>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<HAnimSystem, HAnimSystem>::Create();
void void hamster::SHamsterDelete::operator()<SubAnimation>(SubAnimation *pPointer);
void void hamster::DeleteSingletonObjectVar<CBinaryKeyFrameAnimationLoader>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CSkeletonManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CAnimIndexManager>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CAnimClipsManager>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_HAnim_Source_HAnim.cpp5Naaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_HANIM_SOURCE_HANIM_H
