// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_ANIMATION_SOURCE_ANIMATION_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_ANIMATION_SOURCE_ANIMATION_H

typedef float MAreal;
typedef uint32_t uint32;

struct IBufferedData : IInterface {
	IBufferedData& operator=();
	IBufferedData();
	IBufferedData();
	/* vtable[1] */ virtual IBufferedData(IBufferedData*, int, void);
	/* vtable[2] */ virtual void Initialise();
	/* vtable[3] */ virtual uint32 BufferSize();
};

struct CAutoPtr<CPropLocator,int> {
	CPropLocator *m_pPointer;
	
	CAutoPtr<CPropLocator,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CPropLocator,int>& operator=();
	CPropLocator* operator->();
	CPropLocator* operator CPropLocator *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> {
private:
	a4 m_array[2];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CPropLocator,int>& at();
	CAutoPtr<CPropLocator,int>& at();
	CAutoPtr<CPropLocator,int>& operator[]();
	CAutoPtr<CPropLocator,int>& operator[]();
	CAutoPtr<CPropLocator,int>* begin();
	CAutoPtr<CPropLocator,int>* begin();
	CAutoPtr<CPropLocator,int>* end();
	CAutoPtr<CPropLocator,int>* end();
	reverse_iterator<hamster::CAutoPtr<CPropLocator,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CPropLocator,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CPropLocator,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CPropLocator,int> *> rend();
	CAutoPtr<CPropLocator,int>& front();
	CAutoPtr<CPropLocator,int>& front();
	CAutoPtr<CPropLocator,int>& back();
	CAutoPtr<CPropLocator,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CPropLocator,int>* erase();
	CAutoPtr<CPropLocator,int>* erase();
	void clear();
	CAutoPtr<CPropLocator,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CPropLocator,int>* typed_array();
	CAutoPtr<CPropLocator,int>* typed_array();
	CAutoPtr<CPropLocator,int>* indexed_pointer();
	CAutoPtr<CPropLocator,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CPropLocatorManager {
protected:
	fixed_vector<hamster::CAutoPtr<CPropLocator,int>,2,ri::fuz_container_failure_policy> m_PropLocatorVector;
public:
	__vtbl_ptr_type *$vf7082;
	
	CPropLocatorManager& operator=();
	CPropLocatorManager();
	CPropLocatorManager();
	/* vtable[1] */ virtual CPropLocatorManager(CPropLocatorManager*, int, void);
	/* vtable[2] */ virtual void Initialise(uint32 nPropLocators, uint8 *pPropLocatorData);
	/* vtable[3] */ virtual CAutoPtr<const CPropLocator,int> GetPropLocator(uint32 PropLocatorID);
	/* vtable[4] */ virtual CAutoPtr<const CPropLocator,int> GetPropLocator();
	/* vtable[5] */ virtual uint32 GetCount();
};

struct CAutoPtr<const CPropLocator,int> {
	CPropLocator *m_pPointer;
	
	CAutoPtr<const CPropLocator,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CPropLocator,int>& operator=();
	CPropLocator* operator->();
	CPropLocator* operator CPropLocator *();
	bool operator<();
};

struct s_PropLocator {
	uint32 m_ID;
	uint32 m_boneID;
	unsigned int m_pad[2];
	MAm4 m_bindTransform;
};

struct CPropLocator {
protected:
	s_PropLocator *m_pLocatorData;
	
public:
	CPropLocator& operator=();
	CPropLocator();
	CPropLocator();
	CPropLocator(CPropLocator*, int, void);
	void Initialise();
	MAm4& GetTransform();
	uint32 GetBoneID();
	uint32 GetID();
	uint32 BufferSize();
};

struct s_SkeletonHeader {
	char skeletonName[44];
	uint32 nBones;
};

struct s_BoneData {
	char boneName[44];
	uint32 boneHashedName;
	MAm4 baseTransform;
	MAm4 inverseTransform;
};

struct CAutoPtr<CPropLocatorManager,int> {
	CPropLocatorManager *m_pPointer;
	
	CAutoPtr<CPropLocatorManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CPropLocatorManager,int>& operator=();
	CPropLocatorManager* operator->();
	CPropLocatorManager* operator CPropLocatorManager *();
	bool operator<();
};

struct CSkeleton : IBufferedData {
protected:
	s_SkeletonHeader *m_pSkeletonHeader;
	s_BoneData *m_pBones;
	uint32 *m_pParents;
	CAutoPtr<CPropLocatorManager,int> m_piPropLocatorManager;
	
public:
	CSkeleton& operator=();
	CSkeleton();
	CSkeleton();
	/* vtable[1] */ virtual CSkeleton(CSkeleton*, int, void);
	/* vtable[2] */ virtual void Initialise(uint8 *pDataBuffer);
	/* vtable[3] */ virtual uint32 BufferSize();
	void BuildHierarchy(MAm4 *jointMatrices);
	void BuildHierarchyEx(MAm4 *jointMatrices);
	uint32 GetSkeletonBoneIndex(uint32 joint_name);
	unsigned int GetSkeletonBoneCount();
	MAreal GetStandingHeight();
	void GetBoneTranslation(unsigned int index, MAv4 &translation);
	void GetBoneRotation(unsigned int index, MAq &quat);
	char* GetName();
	CAutoPtr<CPropLocatorManager,int> GetPropLocatorManager();
	char* GetBoneName(uint32 iBone);
	MAm4 GetBoneLocalTransform(uint32 iBone);
	MAm4 GetBoneInverseBindposeTransform(uint32 iBone);
	uint32 GetBoneParentIndex(uint32 iBone);
};

typedef void *creator_function_return_type;

struct CMatrixPalette {
protected:
	t_MatrixPalette *m_pMatrixPalette;
	static uint32 m_matrix_palette_address;
public:
	static MAreal m_magic_unused_value;
	__vtbl_ptr_type *$vf7173;
	
	CMatrixPalette();
	CMatrixPalette();
	void Clear();
	CMatrixPalette& operator=(CMatrixPalette &otherPalette);
	CJointState* GetMatrixPalette();
	CJointState* GetMatrixPalette();
	void blend(CMatrixPalette &other, MAreal by, MAreal *p_fBlendAlphaArray);
	/* vtable[1] */ virtual CMatrixPalette(CMatrixPalette*, int, void);
};

enum e_AnimationOp {
	e_IdentityAnimationOp = 0,
	e_ReplaceAnimationOp = 1,
	e_BlendAnimationOp = 2,
	e_AddAnimationOp = 3
};

typedef e_AnimationOp t_AnimationOp;

enum e_SubAnimationType {
	GenericSubAnimationType = 0,
	KeyFrameSubAnimationType = 1,
	FullBodySubAnimationType = 2,
	FullBodyOverlaySubAnimationType = 3,
	FullBodyOverlayMultiSubAnimationType = 4,
	ReplaceSubAnimationType = 5,
	OverlaySubAnimationType = 6,
	AdditiveSubAnimationType = 7
};

typedef e_SubAnimationType t_SubAnimationType;

struct CAutoPtr<SubAnimation,int> {
	SubAnimation *m_pPointer;
	
	CAutoPtr<SubAnimation,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<SubAnimation,int>& operator=();
	SubAnimation* operator->();
	SubAnimation* operator SubAnimation *();
	bool operator<();
};

struct CAnimationState {
protected:
	CAnimationInterpolator m_AnimationInterpolator;
	MAreal m_PreviousTimeAlpha;
	MAreal m_PreviousBlendAlpha;
	MAreal m_PlaybackSpeed;
	bool m_timeAlphaUpdated;
	bool m_blendAlphaUpdated;
	
public:
	CAnimationState& operator=();
	CAnimationState();
	CAnimationState();
	void Initialise(MAreal Duration, MAreal BlendDuration);
	void SkipBlendIn();
	MAreal GetTimeAlpha();
	MAreal GetPreviousTimeAlpha();
	MAreal GetInterpolatedTimeAlpha(MAreal stepFraction);
	MAreal GetBlendAlpha();
	MAreal GetPreviousBlendAlpha();
	MAreal GetInterpolatedBlendAlpha(MAreal stepFraction);
	void SetTimeAlpha(MAreal newAlpha, bool splat);
	MAreal GetDuration();
	void SetBlendInTime(MAreal BlendInTime);
	MAreal GetBlendInTime();
	void SetBlendOutTime(MAreal BlendOutTime);
	MAreal GetBlendOutTime();
	bool IsPlaying();
	bool IsEnded();
	bool IsRepeating();
	bool IsPlayingBackward();
	bool IsBlending();
	bool IsInputDriven();
	void SingleShotThisAnimation();
	void RepeatThisAnimation();
	void PlayBackwards();
	void PlayForwards();
	void UpdateAnimationState(MAreal stepTime);
	void UpdateBlendingState();
	void MakeThisAnimationInputDriven();
	void MakeThisAnimationTimeDriven();
	void MakeBlendTimeDriven();
	bool IsAnimationStopped();
	void StopAnimation();
	void StartBlendingOut();
	bool IsBlendingOut();
	void MakeBlendInputDriven(MAreal blendAlpha, bool splat);
	bool IsBlendInputDriven();
	MAreal GetStepTime();
	void SetPlaybackSpeed(MAreal multiplier);
	bool IsBlendingIn();
	MAreal GetPlaybackSpeed();
};

struct CAdditionalClip {
private:
	CAnimClip *m_clip;
	MAreal m_timeAlpha;
	MAreal m_previousTimeAlpha;
	MAreal m_blendAlpha;
	MAreal m_previousBlendAlpha;
	uint16 m_op;
	bool m_timeAlphaUpdated;
	bool m_blendAlphaUpdated;
	
public:
	CAdditionalClip& operator=();
	CAdditionalClip();
	CAdditionalClip();
	void Initialise(CAnimClip *clip, t_AnimationOp op, MAreal blendAlpha, MAreal timeAlpha);
	void SetTimeAlpha(MAreal timeAlpha, bool splat);
	MAreal GetPreviousTimeAlpha();
	MAreal GetTimeAlpha();
	MAreal GetInterpolatedTimeAlpha(MAreal stepFraction);
	MAreal GetPreviousBlendAlpha();
	void SetBlendAlpha(MAreal blendAlpha, bool splat);
	MAreal GetBlendAlpha();
	MAreal GetInterpolatedBlendAlpha(MAreal stepFraction);
	t_AnimationOp GetOp();
	Id& GetId();
	void SetClip(CAnimClip *clip);
	CAnimClip* GetClip();
	void Release();
	void Step();
	CAdditionalClip(CAdditionalClip*, int, void);
};

struct CBoneJointMap {
private:
	uint32 m_jointMap;
	
public:
	CBoneJointMap& operator=();
	CBoneJointMap();
	CBoneJointMap();
	void Initialise();
	uint32 GetBoneJointLink(uint32 iBone);
	bool IsBoneAnimated(uint32 iBone);
	void SetBoneJointLink(uint32 iBone);
	void Set(uint32 uiMap);
};

struct CAutoPtr<const CSkeleton,int> {
	CSkeleton *m_pPointer;
	
	CAutoPtr<const CSkeleton,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CSkeleton,int>& operator=();
	CSkeleton* operator->();
	CSkeleton* operator CSkeleton *();
	bool operator<();
};

struct SubAnimation {
protected:
	CAnimationState m_AnimationState;
	CAdditionalClip m_AdditionalClips[4];
	CAutoPtr<const CSkeleton,int> m_underlyingSkeleton;
	CAnimClip *m_Clip;
	CBoneJointMap m_jointMap;
	CAutoPtr<SubAnimation,int> m_nextSubAnimation;
	t_AnimationOp m_op;
	uint8 m_nAdditionalClips;
	int8 m_slotNumber;
public:
	static uint32 MaxGenericSubAnimations;
	
	SubAnimation& operator=();
	SubAnimation();
	SubAnimation();
	t_SubAnimationType GetSubAnimationType();
	CAnimClip* GetClip();
	t_AnimationOp GetSubAnimationOp();
	CAutoPtr<CAnimationState,int> GetAnimationState();
	CAutoPtr<const CAnimationState,int> GetAnimationState();
	MAreal GetBlendInTime();
	void SetBlendInTime(MAreal bt);
	MAreal GetBlendOutTime();
	void SetBlendOutTime(MAreal bt);
	int32 GetPreferredSlot();
	void SetPreferredSlot(int32 slot);
	void SetNextSubAnimation(CAutoPtr<SubAnimation,int> nextSubAnimation);
	CAnimJoint& GetRootJoint();
	void CalculateClipVelocityPerStep(CAnimClip *clip, MAv4 &tdelta, MAq &rdelta, MAreal stepTime);
	void CalculateRootVelocityPerStep(MAv4 &translation, MAq &rotation, MAreal stepTime);
	void Initialise(CAnimClipIndex *p_clipIndex, CAutoPtr<const CSkeleton,int> UnderlyingSkeleton, t_AnimationOp op);
	CAdditionalClip* AddClip(CAnimClipIndex *p_clipIndex);
	int32 GetAdditionalClipCount();
	CAdditionalClip* GetAdditionalClip(int32 index);
	CAdditionalClip* GetAdditionalClip();
	CAdditionalClip* GetAdditionalClipPtr();
	MAreal GetPlaybackSpeedRatio(uint32 index);
	void BlendPlaybackSpeed(uint32 index);
	void Initialise();
	void UpdateTimeState(MAreal stepTime);
	void CalculateJointState(CJointState *FinalJointStates, MAreal stepFraction, MAreal *p_fBlendFactorArray);
	void GetPelvisAndRootPosition(MAv4 &pelvis, MAv4 &root);
	CBoneJointMap* GetBoneJointMap();
	CAutoPtr<SubAnimation,int> GetNextSubAnimation();
	void Delete();
	SubAnimation();
};

struct array<hamster::CAutoPtr<SubAnimation,int>,4> {
	CAutoPtr<SubAnimation,int> elems[4];
	
	array<hamster::CAutoPtr<SubAnimation,int>,4>& operator=();
	array();
	array();
	CAutoPtr<SubAnimation,int>* begin();
	CAutoPtr<SubAnimation,int>* begin();
	CAutoPtr<SubAnimation,int>* end();
	CAutoPtr<SubAnimation,int>* end();
	reverse_iterator<hamster::CAutoPtr<SubAnimation,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<SubAnimation,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<SubAnimation,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<SubAnimation,int> *> rend();
	CAutoPtr<SubAnimation,int>& operator[]();
	CAutoPtr<SubAnimation,int>& operator[]();
	CAutoPtr<SubAnimation,int>& at();
	CAutoPtr<SubAnimation,int>& at();
	CAutoPtr<SubAnimation,int>& front();
	CAutoPtr<SubAnimation,int>& front();
	CAutoPtr<SubAnimation,int>& back();
	CAutoPtr<SubAnimation,int>& back();
	static size_t size(/* parameters unknown */);
	static bool empty(/* parameters unknown */);
	static size_t max_size(/* parameters unknown */);
	void swap();
	CAutoPtr<SubAnimation,int>* data();
	void assign();
private:
	static void rangecheck(/* parameters unknown */);
};

struct array<float,4> {
	float elems[4];
	
	array<float,4>& operator=();
	array();
	array();
	MAreal* begin();
	MAreal* begin();
	MAreal* end();
	MAreal* end();
	reverse_iterator<float *> rbegin();
	reverse_iterator<const float *> rbegin();
	reverse_iterator<float *> rend();
	reverse_iterator<const float *> rend();
	MAreal& operator[]();
	MAreal& operator[]();
	MAreal& at();
	MAreal& at();
	MAreal& front();
	MAreal& front();
	MAreal& back();
	MAreal& back();
	static size_t size(/* parameters unknown */);
	static bool empty(/* parameters unknown */);
	static size_t max_size(/* parameters unknown */);
	void swap();
	MAreal* data();
	void assign();
private:
	static void rangecheck(/* parameters unknown */);
};

struct CAnimation {
	static int32 max_sub_animations_per_animation;
	static uint32 invalid_sub_animation_handle;
protected:
	static CMatrixPalette m_MatrixPalette;
	array<hamster::CAutoPtr<SubAnimation,int>,4> m_subAnimations;
	array<float,4> m_slot_blend_values;
	array<float,4> m_slot_blend_values_last;
	uint32 m_uiEventBitCode;
	MAreal m_StepTime;
public:
	__vtbl_ptr_type *$vf20656;
	
	CAnimation& operator=();
	CAnimation();
private:
	bool HasBeenBlendedOver(CAutoPtr<const SubAnimation,int> subAnimationToCheck);
	bool HasBlendedOut(CAutoPtr<const SubAnimation,int> subAnimationToCheck);
protected:
	CAutoPtr<SubAnimation,int> UpdateSubAnimationTime(CAutoPtr<SubAnimation,int> sub_animation_to_update);
	void DeleteSubAnimation(CAutoPtr<SubAnimation,int> &subAnimation);
	MAm4 GetJointMatrix(uint32 iJoint);
	CJointState* GetJointState(uint32 iJoint);
	uint32 FindSlot(CAutoPtr<const SubAnimation,int> addedAnimation, int32 iPreferredSlot);
	void ClearSlotTo(uint32 iSlot, CAutoPtr<SubAnimation,int> firstVisibleAnimation);
	void FadeSlotTo(uint32 iSlot, CAutoPtr<SubAnimation,int> fadingAnimation);
public:
	CAnimation();
	bool Initialise(CAutoPtr<SubAnimation,int> baseAnimation, MAreal stepTime);
	CAutoPtr<SubAnimation,int> GetSubAnimation(uint32 iSubAnimation, bool findFirstVisible);
	bool Link(CAutoPtr<SubAnimation,int> nextBaseAnimation, uint32 subAnimationIndex);
	uint32 Add(CAutoPtr<SubAnimation,int> addedAnimation, int32 iPreferredSlot);
	bool Delete(uint32 subAnimationIndex);
	void UpdateTimeState();
	void CalculateJointState(MAreal step_fraction);
	uint32 GetAnimationEvents();
	MAreal GetSlotBlendValue(uint32 slot, float fStepFraction);
	void SetSlotBlendValue(uint32 slot, MAreal blend);
	MAv4 RootToPelvisTranslation();
	uint32 GetJointCount();
	void Release();
	bool MatchSubAnimation(CAutoPtr<SubAnimation,int> piAnim);
	/* vtable[1] */ virtual CAnimation(CAnimation*, int, void);
};

struct CAutoPtr<CSkeleton,int> {
	CSkeleton *m_pPointer;
	
	CAutoPtr<CSkeleton,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CSkeleton,int>& operator=();
	CSkeleton* operator->();
	CSkeleton* operator CSkeleton *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> {
private:
	a4 m_array[4];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<CSkeleton,int>& at();
	CAutoPtr<CSkeleton,int>& at();
	CAutoPtr<CSkeleton,int>& operator[]();
	CAutoPtr<CSkeleton,int>& operator[]();
	CAutoPtr<CSkeleton,int>* begin();
	CAutoPtr<CSkeleton,int>* begin();
	CAutoPtr<CSkeleton,int>* end();
	CAutoPtr<CSkeleton,int>* end();
	reverse_iterator<hamster::CAutoPtr<CSkeleton,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<CSkeleton,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<CSkeleton,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<CSkeleton,int> *> rend();
	CAutoPtr<CSkeleton,int>& front();
	CAutoPtr<CSkeleton,int>& front();
	CAutoPtr<CSkeleton,int>& back();
	CAutoPtr<CSkeleton,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<CSkeleton,int>* erase();
	CAutoPtr<CSkeleton,int>* erase();
	void clear();
	CAutoPtr<CSkeleton,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<CSkeleton,int>* typed_array();
	CAutoPtr<CSkeleton,int>* typed_array();
	CAutoPtr<CSkeleton,int>* indexed_pointer();
	CAutoPtr<CSkeleton,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CSkeletonManager : IChunkDataReceiverTemplate<IChunkDataModule> {
	static uint32 MaxSkeletonsInGame;
private:
	uint8 *m_pChunkData;
	fixed_vector<hamster::CAutoPtr<CSkeleton,int>,4,ri::fuz_container_failure_policy> m_skeletonVector;
	CSkeletonMacro *m_pSkeletonMacros[4];
	
public:
	CSkeletonManager& operator=();
	CSkeletonManager(int __in_chrg);
	CSkeletonManager();
	/* vtable[1] */ virtual CSkeletonManager(CSkeletonManager*, int, void);
	void Initialise();
	CAutoPtr<const CSkeleton,int> GetSkeleton(uint32 skeletonIndex);
	uint32 GetSkeletonIndex(CAutoPtr<const CSkeleton,int> skeletonPtr);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	uint32 Count();
	CSkeletonMacro* GetSkeletonMacro(uint32 index);
};

struct FDeleteFactoryObject {
};

struct CBinaryKeyFrameAnimationLoader {
protected:
	RI_HFILE m_fp;
	void *m_animation_data_buffer;
	uint32 m_animation_data_buffer_size;
	uint8 *m_pClipMem;
	uint32 m_nClipsToLoad;
	uint32 m_iNextClip;
	uint16 m_uiEntryID;
	
public:
	CBinaryKeyFrameAnimationLoader& operator=();
	CBinaryKeyFrameAnimationLoader();
	CBinaryKeyFrameAnimationLoader();
	CBinaryKeyFrameAnimationLoader(CBinaryKeyFrameAnimationLoader*, int, void);
	uint32 GetClipCount();
	bool PrepareAnimationFile(t_AnimationFileHeader *data_buffer, int iBufferSize);
	CAnimClip* GetNextClip();
	uint16 GetEntryID();
};

struct CClipArrayElement {
	CAnimClip *m_clip;
	
	CClipArrayElement();
	CClipArrayElement();
	CClipArrayElement& operator=();
	CClipArrayElement(CClipArrayElement*, int, void);
	bool operator==();
	bool operator<();
	bool operator>();
	bool operator==();
	bool operator<();
};

struct fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> {
private:
	a4 m_array[720];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CClipArrayElement& at();
	CClipArrayElement& at();
	CClipArrayElement& operator[]();
	CClipArrayElement& operator[]();
	CClipArrayElement* begin();
	CClipArrayElement* begin();
	CClipArrayElement* end();
	CClipArrayElement* end();
	reverse_iterator<CAnimClipsModule::CClipArrayElement *> rbegin();
	reverse_iterator<const CAnimClipsModule::CClipArrayElement *> rbegin();
	reverse_iterator<CAnimClipsModule::CClipArrayElement *> rend();
	reverse_iterator<const CAnimClipsModule::CClipArrayElement *> rend();
	CClipArrayElement& front();
	CClipArrayElement& front();
	CClipArrayElement& back();
	CClipArrayElement& back();
	void push_back();
	void pop_back();
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CClipArrayElement* erase();
	CClipArrayElement* erase();
	void clear();
	CClipArrayElement* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CClipArrayElement* typed_array();
	CClipArrayElement* typed_array();
	CClipArrayElement* indexed_pointer();
	CClipArrayElement* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAnimClipsModule : IChunkDataModule {
private:
	fixed_vector<CAnimClipsModule::CClipArrayElement,720,ri::fuz_container_failure_policy> m_kcPointers;
	uint16 m_uiEntryID;
	bool m_bDataRegistered;
	
public:
	CAnimClipsModule& operator=();
	CAnimClipsModule();
	CAnimClipsModule();
	/* vtable[6] */ virtual CAnimClipsModule(CAnimClipsModule*, int, void);
private:
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
	bool LoadAnimationFileFromMemory(void *clipMemory);
	bool AddClip(CAnimClip *Clip);
	bool ClipExists(Id &id);
	CAnimClip* GetClip(Id &id);
public:
	bool AnyReferences();
	bool DataRegistered();
	uint16 GetEntryID();
};

struct CAutoPtr<CAnimationState,int> {
	CAnimationState *m_pPointer;
	
	CAutoPtr<CAnimationState,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CAnimationState,int>& operator=();
	CAnimationState* operator->();
	CAnimationState* operator CAnimationState *();
	bool operator<();
};

enum eBlockType {
	EBlock_Static = 0,
	EBlock_Mission = 1,
	EBlock_Event = 2
};

struct CAutoPtr<CAnimClipsModule,int> {
	CAnimClipsModule *m_pPointer;
	
	CAutoPtr<CAnimClipsModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CAnimClipsModule,int>& operator=();
	CAnimClipsModule* operator->();
	CAnimClipsModule* operator CAnimClipsModule *();
	bool operator<();
};

struct CAnimClipsManager : IChunkDataCoordinator, IChunkDataManager {
private:
	CAutoPtr<CAnimClipsModule,int> m_piMissionBlock;
	CAutoPtr<CAnimClipsModule,int> m_piEventBlock;
	uint16 m_uiMissionBlock;
	uint16 m_uiEventBlock;
	uint32 m_uiNumBlocksCreated;
	CAutoPtr<CAnimClipsModule,int> m_a_piBlocks[3];
	eBlockType m_a_BlockType[3];
	
public:
	CAnimClipsManager& operator=();
	CAnimClipsManager();
private:
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule);
	bool ValidateRelease(uint16 uiBlockID);
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority);
	/* vtable[2] */ virtual void CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID);
	/* vtable[3] */ virtual void NowUnregisteringData(uint16_t entryID);
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t entryID, ESpoolPriority priority);
	/* vtable[6] */ virtual void SetEntityPriority(uint16_t entryID, ESpoolPriority priority);
	/* vtable[7] */ virtual void ResetPreferredCycle();
public:
	CAnimClipsManager();
	/* vtable[1] */ virtual CAnimClipsManager(CAnimClipsManager*, int, void);
};

struct CAnimIndexManager : IChunkDataManager, IChunkDataModule {
private:
	CAnimClipIndex *m_p_ClipIndex;
	void *m_p_vIndexMemory;
	long int m_lNumIndexEntries;
	long int m_lNumIndecesRegistered;
	
public:
	CAnimIndexManager& operator=();
	CAnimIndexManager();
	/* vtable[1] */ virtual CAnimIndexManager(CAnimIndexManager*, int, void);
	CAnimIndexManager();
	CAnimClipIndex* GetClipIndexEntry(Id &id);
	void RegisterClipWithIndex(CAnimClip *p_clip);
	void UnRegisterClipWithIndex(CAnimClip *p_clip);
private:
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule);
	/* vtable[1] */ virtual void RegisterData(CFileChunker *pFileChunker, uint32 nChunk);
	/* vtable[3] */ virtual void UnRegisterData();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
	bool LoadAnimationIndex(void *p_vData);
};

extern uint32 CMatrixPalette::m_matrix_palette_address;
extern MAreal CMatrixPalette::m_magic_unused_value;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CSkeletonManager::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CSkeletonManager virtual table[7];
extern __vtbl_ptr_type CAnimIndexManager::IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CAnimIndexManager virtual table[7];
extern __vtbl_ptr_type CAnimClipsManager virtual table[9];
extern __vtbl_ptr_type CAnimClipsManager::IChunkDataManager virtual table[7];
extern __vtbl_ptr_type CAnimation virtual table[3];
extern __vtbl_ptr_type CAnimClipsModule virtual table[8];
extern __vtbl_ptr_type IChunkDataModule virtual table[8];
extern __vtbl_ptr_type CMatrixPalette virtual table[3];
extern __vtbl_ptr_type CSkeleton virtual table[5];
extern __vtbl_ptr_type CPropLocatorManager virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CBinaryKeyFrameAnimationLoader,ESingletonType_BinaryAnimationLoader,ECageType_End> singleton_BinaryAnimationLoader;
extern CMatrixPalette CAnimation::m_MatrixPalette;
extern CSingleton<CAnimClipsManager,ESingletonType_AnimClipsManager,ECageType_End> factory_AnimClipsManager;
extern CFactory<CAnimClipsModule,EFactoryType_AnimClipsModule,ECageType_End> factory_AnimClipsModule;
extern CSingleton<CAnimIndexManager,ESingletonType_AnimIndexManager,ECageType_End> factory_AnimIndexManager;
extern CFactory<CSkeleton,EFactoryType_Skeleton,ECageType_End> factory_Skeleton;
extern CFactory<CPropLocator,EFactoryType_PropLocator,ECageType_End> factory_PropLocator;
extern CFactory<CPropLocatorManager,EFactoryType_PropLocatorManager,ECageType_End> factory_PropLocatorManager;
extern CSingleton<CSkeletonManager,ESingletonType_SkeletonManager,ECageType_End> singleton_SkeletonManager;
extern CFactory<SubAnimation,EFactoryType_GenericSubAnimation,ECageType_GenericSubAnimation> factory_GenericSubAnimation;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSkeletonManager::~CSkeletonManager(int __in_chrg);
void CKeyFrameSubAnimationImpl::MergeJointState(CAutoPtr<const CSkeleton,int> underlyingSkeleton, CAnimClip *additionalClip, t_AnimationOp op, CJointState *FinalJointStates, MAreal timeAlpha, MAreal blendAlpha, CBoneJointMap *JointToBoneMap);
void CKeyFrameSubAnimationImpl::CalculateJoints(CAutoPtr<const CSkeleton,int> underlyingSkeleton, CAnimClip *clip, MAreal timeAlpha, MAreal stepFraction, CJointState *FinalJointStates, CJointState *OurJointStates, CBoneJointMap *JointToBoneMap, uint32 additionalClipCount, CAdditionalClip *additionalClips);
void CKeyFrameSubAnimationImpl::ComposeJoints(CAutoPtr<const CSkeleton,int> underlyingSkeleton, t_AnimationOp op, CJointState *FinalJointStates, CJointState *TempJointStates, MAreal blendCoefficent, CBoneJointMap *JointToBoneMap);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void void __adjust_heap<CAnimClipsModule::CClipArrayElement *, int, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, int __holeIndex, int __len, CClipArrayElement __value);
void void __partial_sort<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, CClipArrayElement *__middle, CClipArrayElement *__last);
CClipArrayElement* CAnimClipsModule::CClipArrayElement * __unguarded_partition<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, CClipArrayElement *__last, CClipArrayElement __pivot);
void void __introsort_loop<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement, int>(CClipArrayElement *__first, CClipArrayElement *__last, int __depth_limit);
void void __linear_insert<CAnimClipsModule::CClipArrayElement *, CAnimClipsModule::CClipArrayElement>(CClipArrayElement *__first, CClipArrayElement *__last);
void void __final_insertion_sort<CAnimClipsModule::CClipArrayElement *>(CClipArrayElement *__first, CClipArrayElement *__last);
CAutoPtr<CSkeleton,int>* hamster::CAutoPtr<CSkeleton, int> * find<hamster::CAutoPtr<CSkeleton, int> *, hamster::CAutoPtr<CSkeleton, int> >(CAutoPtr<CSkeleton,int> *__first, CAutoPtr<CSkeleton,int> *__last, CAutoPtr<const CSkeleton,int> &__val);
void void hamster::SHamsterDelete::operator()<SubAnimation>(SubAnimation *pPointer);
creator_function_return_type hamster::CCagedObjectCreator<SubAnimation, SubAnimation, 2>::Create();
void IChunkDataModule::~IChunkDataModule(int __in_chrg);
void CAdditionalClip::~CAdditionalClip(int __in_chrg);
void CAnimation::~CAnimation(int __in_chrg);
void CAnimClipsManager::~CAnimClipsManager(int __in_chrg);
void CAnimIndexManager::~CAnimIndexManager(int __in_chrg);
void CAnimClipsModule::~CAnimClipsModule(int __in_chrg);
void CMatrixPalette::~CMatrixPalette(int __in_chrg);
void CSkeleton::~CSkeleton(int __in_chrg);
void CPropLocator::~CPropLocator(int __in_chrg);
void CPropLocatorManager::~CPropLocatorManager(int __in_chrg);
void CKeyFrameSubAnimationImpl::CalculateJointState(CJointState *FinalJointStates, CAutoPtr<const CSkeleton,int> underlyingSkeleton, CAutoPtr<const SubAnimation,int> thisSubAnimation, t_AnimationOp op, MAreal blendCoefficent, MAreal stepFraction, CBoneJointMap *JointToBoneMap, uint32 additionalClipCount, CAdditionalClip *additionalClips);
void CKeyFrameSubAnimationImpl::Step(CAutoPtr<SubAnimation,int> thisSubAnimation, MAreal stepTime, uint32 additionalClipCount, CAdditionalClip *additionalClip);
void InitialiseSubAnimationFactory();
CAutoPtr<SubAnimation,int> CreateSubAnimation(CAnimClipIndex *p_ClipIndex, MAreal BlendInTime, MAreal BlendOutTime, CAutoPtr<SubAnimation,int> NextSubAnimation, CAutoPtr<const CSkeleton,int> UnderlyingSkeleton, MAreal BlendBy, CAnimClip *PairAnimation, bool bIgnoreMacros, bool bUseNewInit, t_AnimationOp op);
void RemoveSubAnimation(CAutoPtr<SubAnimation,int> &subAnimation);
void DeleteSubAnimationFactory();
void SubAnimation::~SubAnimation(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CBinaryKeyFrameAnimationLoader, CBinaryKeyFrameAnimationLoader>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CAnimClipsManager, CAnimClipsManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CAnimClipsModule, CAnimClipsModule>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CAnimIndexManager, CAnimIndexManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CSkeleton, CSkeleton>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CPropLocator, CPropLocator>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CPropLocatorManager, CPropLocatorManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CSkeletonManager, CSkeletonManager>::Create();
MAq AnimLib::nLerp(MAq &lhs, MAq &rhs, MAreal by);
void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer);
void void hamster::SHamsterDelete::operator()<CPropLocatorManager>(CPropLocatorManager *pPointer);
FDeleteFactoryObject hamster::FDeleteFactoryObject for_each<hamster::CAutoPtr<CPropLocator, int> *, hamster::FDeleteFactoryObject>(CAutoPtr<CPropLocator,int> *__first, CAutoPtr<CPropLocator,int> *__last, FDeleteFactoryObject __f);
FDeleteFactoryObject hamster::FDeleteFactoryObject for_each<hamster::CAutoPtr<CSkeleton, int> *, hamster::FDeleteFactoryObject>(CAutoPtr<CSkeleton,int> *__first, CAutoPtr<CSkeleton,int> *__last, FDeleteFactoryObject __f);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Animation_source_animation.cppsKaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_ANIMATION_SOURCE_ANIMATION_H
