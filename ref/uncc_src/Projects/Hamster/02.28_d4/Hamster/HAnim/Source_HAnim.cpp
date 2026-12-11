// STATUS: NOT STARTED

#include "Source_HAnim.h"

struct SHamsterObject_InCage<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl,ECageType_HAnimControl> {
	SHamsterObject_InCage<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl,ECageType_HAnimControl>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl>,hamster::SHamsterObject_InCage<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl,ECageType_HAnimControl> > : SHamsterObject_InCage<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl,ECageType_HAnimControl> {
};

struct CHamsterObject<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl,ECageType_HAnimControl> : iif_c<false,hamster::SHamsterObject_OnHeap<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl>,hamster::SHamsterObject_InCage<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl,ECageType_HAnimControl> > {
};

struct CFactory<HAnimControl,EFactoryType_HAnimControl,ECageType_HAnimControl> : CHamsterObject<HAnimControl,hamster::EFactoryType,EFactoryType_HAnimControl,HAnimControl,ECageType_HAnimControl> {
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10474;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem> {
	SHamsterObject_OnHeap<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem>,hamster::SHamsterObject_InCage<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem,ECageType_End> > : SHamsterObject_OnHeap<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem> {
};

struct CHamsterObject<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem>,hamster::SHamsterObject_InCage<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem,ECageType_End> > {
};

struct CSingleton<HAnimSystem,ESingletonType_HAnimSystem,ECageType_End> : CHamsterObject<HAnimSystem,hamster::ESingletonType,ESingletonType_HAnimSystem,HAnimSystem,ECageType_End> {
};

unsigned int HAnimControl::HAnimControl_uiUniqueIndex = 0;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
CFactory<HAnimControl,EFactoryType_HAnimControl,ECageType_HAnimControl> factory_HAnimControl;
CSingleton<HAnimSystem,ESingletonType_HAnimSystem,ECageType_End> singleton_HAnimSystem;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

MAq HAnimClip::GetRootRotation() {
	MAq rstart;
	MAq rend;
}

HAnimInstance HAnimControl::PlayAnimationInternal(HAnimClip clip, int iSlot, float fBlendInTime, float fBlendOutTime) {
	HAnimInstance anim;
	t_AnimationOp op;
	HAnimInstance instance;
	HAnimControl *pToCopy;
	HAnimControl *from;
	HAnimControl *p;
	HAnimControl *from;
}

HAnimClip HAnimInstance::GetClip(int iClip) {
	HAnimClip clip;
	Id id;
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::SetNormalisedClipBlends(MAreal *p_fBlends, int iNumBlends, bool bModifyPlaybackRate, bool splat) {
	MAreal fBlendTotal;
	int i;
	MAreal fBlend;
	HAnimInstance *this;
	MAreal fBlend;
	int iClip;
	bool splat;
	CAutoPtr<SubAnimation,int> *this;
	HAnimInstance *this;
	int iClip;
	CAutoPtr<SubAnimation,int> *this;
	MAreal fDuration;
	MAreal fSpeedFactor;
	int i;
	HAnimInstance *this;
	MAreal multiplier;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimSystem::Initialise() {
	creator_function_return_type p;
	CAutoPtr<CSkeletonManager,int> *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

HAnimClip* HAnimClip::HAnimClip() {}

HAnimClip* HAnimClip::HAnimClip(CAnimClipIndex *piClipIndex) {}

void HAnimClip::~HAnimClip(int __in_chrg) {}

CAnimClipIndex* HAnimClip::GetClipIndexData() {}

Id& HAnimClip::GetId() {}

float HAnimClip::GetDuration() {}

float HAnimClip::GetBlendOutTime() {}

float HAnimClip::GetBlendInTime() {}

MAv4 HAnimClip::GetRootTranslation() {
	MAv4 p1;
	MAv4 p2;
}

uint32 HAnimClip::GetFlags() {}

bool HAnimClip::IsLoaded() {}

MAm4 HAnimClip::GetJointMatrix(uint32 iJoint, float fTime) {
	CJointState state;
	MAm4 mat;
}

bool HAnimClip::IsReferenced() {}

uint32 HAnimClip::GetNumEvents() {}

CAnimClipEvent* HAnimClip::GetEvent(uint32 uiEvent) {}

bool __eq__9HAnimClipPOQ29HAnimClip8NullType_i() {}

bool __ne__9HAnimClipPOQ29HAnimClip8NullType_i() {}

CAnimJoint* HAnimClip::GetFirstJoint() {}

CAnimJoint* HAnimClip::GetNextJoint() {}

HAnimControl* HAnimControl::HAnimControl() {}

void HAnimControl::~HAnimControl(int __in_chrg) {}

void HAnimControl::Initialise(uint32 uiSkeletonIndex) {}

void HAnimControl::Release() {}

void HAnimControl::Step() {}

unsigned int HAnimControl::GetJointCount() {}

uint32 HAnimControl::GetAnimationEvents() {}

void HAnimControl::CalculateJointState(float stepFraction) {}

MAm4 HAnimControl::GetJointMatrix(unsigned int iJoint) {}

CJointState* HAnimControl::GetJointState(unsigned int iJoint) {}

HAnimInstance HAnimControl::PlayAnimation(Id &id, int iSlot, float fBlendInTime) {
	HAnimClip clip;
}

HAnimInstance HAnimControl::PlayAnimation(HAnimClip clip, int iSlot, float fBlendInTime) {}

void HAnimControl::PlayTerminalAnimation(Id &id, int iSlot, float fSpeed, float fStartPos) {
	HAnimClip clip;
}

void HAnimControl::PlayTerminalAnimation(HAnimClip clip, int iSlot, float fSpeed, float fStartPos) {
	HAnimInstance hanim;
}

void HAnimControl::StopAnimation(HAnimInstance &anim) {
	HAnimInstance *this;
}

float HAnimControl::GetSlotBlend(uint32 slot) {}

void HAnimControl::SetSlotBlend(unsigned int slot, float value) {}

void HAnimControl::RemoveAnimation(HAnimInstance &anim, float fBlendOutTime) {}

MAv4 HAnimControl::RootToPelvisTranslation() {}

HAnimInstance* HAnimInstance::HAnimInstance() {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
	HAnimInstance *this;
}

HAnimInstance* HAnimInstance::HAnimInstance(HAnimInstance &other) {
	CAutoPtr<SubAnimation,int> *this;
}

HAnimInstance* __13HAnimInstancePOQ213HAnimInstance8NullType_i() {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

HAnimInstance* HAnimInstance::HAnimInstance(CAutoPtr<SubAnimation,int> piSubAnim, CAutoPtr<HAnimControl,int> piAnimControl, uint32 ulUID) {
	CAutoPtr<SubAnimation,int> *this;
	HAnimInstance *this;
}

void HAnimInstance::~HAnimInstance(int __in_chrg) {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::Release() {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::Destroy() {
	CAutoPtr<SubAnimation,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<SubAnimation,int> &r;
	CAutoPtr<SubAnimation,int> *this;
}

int HAnimInstance::AddClip(HAnimClip clip) {
	int iClipCount;
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::ReplaceClip(HAnimClip clip, int iClip) {}

MAreal HAnimInstance::GetClipTime(int iClip) {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::SetInputDrivenClipTime(MAreal newAlpha, int iClip, bool splat) {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::SetClipTime(MAreal newAlpha) {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::SetClipBlend(MAreal fBlend, int iClip, bool splat) {}

void HAnimInstance::SetMasterClipBlend(MAreal fBlend, bool splat) {}

MAreal HAnimInstance::GetClipBlend(int iClip) {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

bool HAnimInstance::IsUnstarted() {}

bool HAnimInstance::IsPlaying() {}

bool HAnimInstance::IsFinished() {}

void HAnimInstance::SetPlaybackSpeed(MAreal multiplier) {}

MAreal HAnimInstance::GetPlaybackSpeed() {}

t_AnimationOp HAnimInstance::GetAnimOp() {}

void HAnimInstance::DisableTimerUpdates() {}

void HAnimInstance::EnableTimerUpdates() {}

bool HAnimInstance::IsPlayingBackwards() {}

bool HAnimInstance::IsPlayingForwards() {}

void HAnimInstance::PlayBackwards() {}

void HAnimInstance::PlayForwards() {}

void HAnimInstance::ForceBlendOut(float fDuration) {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

void HAnimInstance::SetBlendIn(float fDuration) {}

void HAnimInstance::SetBlendOut(float fDuration) {}

void HAnimInstance::SetRepeat() {}

void HAnimInstance::SetStopFlag() {}

bool HAnimInstance::IsInputDriven() {}

bool HAnimInstance::IsTimeDriven() {}

bool HAnimInstance::HasBlendedIn() {
	CAutoPtr<SubAnimation,int> *this;
	CAutoPtr<SubAnimation,int> *this;
}

HAnimInstance& HAnimInstance::operator=(HAnimInstance &other) {}

bool __eq__13HAnimInstancePOQ213HAnimInstance8NullType_i() {}

bool __ne__13HAnimInstancePOQ213HAnimInstance8NullType_i() {}

HAnimInstance& __as__13HAnimInstancePOQ213HAnimInstance8NullType_i() {
	CAutoPtr<SubAnimation,int> *this;
}

HAnimSystem* HAnimSystem::HAnimSystem() {
	CAutoPtr<CSkeletonManager,int> *this;
	CAutoPtr<CSkeletonManager,int> *this;
}

void HAnimSystem::~HAnimSystem(int __in_chrg) {
	CAutoPtr<CSkeletonManager,int> &r;
	CAutoPtr<CSkeletonManager,int> *this;
}

CAutoPtr<const CSkeleton,int> HAnimSystem::GetSkeleton(uint32 skeletonIndex) {}

HAnimClip HAnimSystem::GetClip(Id &id) {
	HAnimClip clip;
}

creator_function_return_type hamster::CCagedObjectCreator<HAnimControl, HAnimControl, 3>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<HAnimSystem, HAnimSystem>::Create() {}

void void hamster::SHamsterDelete::operator()<SubAnimation>(SubAnimation *pPointer) {
	ECageType eCage;
	SubAnimation *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CBinaryKeyFrameAnimationLoader>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CBinaryKeyFrameAnimationLoader *p;
	CBinaryKeyFrameAnimationLoader *pPointer;
	ECageType eCage;
	CBinaryKeyFrameAnimationLoader *ptr;
	ECageType eCage;
	CBinaryKeyFrameAnimationLoader *this;
	CBinaryKeyFrameAnimationLoader *this;
}

void void hamster::DeleteSingletonObjectVar<CSkeletonManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CSkeletonManager *p;
	CSkeletonManager *pPointer;
	ECageType eCage;
	CSkeletonManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CAnimIndexManager>(ESingletonType eSingletonType) {
	void *&r;
	CAnimIndexManager *p;
	CAnimIndexManager *pPointer;
	ECageType eCage;
	CAnimIndexManager *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CAnimClipsManager>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CAnimClipsManager *p;
	CAnimClipsManager *pPointer;
	ECageType eCage;
	CAnimClipsManager *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_HAnim_Source_HAnim.cpp5Naaaa() {}
