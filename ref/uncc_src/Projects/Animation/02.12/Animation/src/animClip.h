// STATUS: NOT STARTED

#ifndef PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMCLIP_H
#define PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMCLIP_H

struct CAnimClip {
private:
	MAreal m_Duration;
	uint16 m_ClipFlags;
	uint16 m_nJoints;
	MAreal m_BlendIn;
	MAreal m_BlendOut;
	int16 m_PreferredSlot;
	uint16 m_NumEvents;
	Id m_pClipId;
	uint32 m_uiBoneJointMap;
public:
	static uint16 CLIP_OVERLAY_MASK;
	static uint16 CLIP_CYCLE_MASK;
	static uint16 CLIP_POSE_MASK;
	static uint16 CLIP_ADDITIVE_MASK;
	static uint16 CLIP_SUBANIM_MASK;
	static uint32 maximum_joints_per_animation;
	
	CAnimClip& operator=();
	CAnimClip();
	CAnimClip();
	MAreal GetDuration();
	MAreal GetBlendIn();
	MAreal GetBlendOut();
	int16 GetPreferredSlot();
	bool GetClipFlag(uint32 mask);
	uint32 GetClipFlags();
	Id& GetClipId();
	uint32 GetJointCount();
	uint32 GetNonWTMJointCount();
	CAnimJoint* GetFirstJoint();
	CAnimJoint* GetNextJoint(CAnimJoint *prevJoint);
	CAnimJoint* GetNextJoint();
	CAnimJoint* GetWorldTransform();
	void GetRootPositions(MAv4 &start, MAv4 &end);
	void GetRootRotations(MAq &start, MAq &end);
	CAnimJoint* GetJoint(uint32 index);
	size_t GetClipSize();
	void VersionEightStartDurationSwapBodge();
	uint16 GetNumEvents();
	CAnimClipEvent* GetEvent(uint32 index);
	uint32 GetEventsBetween(float fTimeStart, float fTimeEnd);
	uint32 GetBoneJointMap();
	CAnimClip(CAnimClip*, int, void);
};

struct CAnimClipIndex {
private:
	Id m_clipId;
	CAnimClip *m_p_Clip;
	uint16 m_sReferenceCount;
	uint16 m_usRootJointOffset;
	
public:
	CAnimClipIndex& operator=();
	CAnimClipIndex();
	CAnimClipIndex(CAnimClipIndex*, int, void);
	CAnimClipIndex();
	void Initialise();
	void Release();
	void SetClip(CAnimClip *clip);
	void IncrementReference();
	void DecrementReference();
	bool IsReleased();
	bool IsReferenced();
	bool IsValid();
	Id& GetClipId();
	CAnimClip* GetClip();
	void GetRootPositions(MAv4 &start, MAv4 &end);
	void GetRootRotations(MAq &start, MAq &end);
};


void AnimLib::CAnimClip::~CAnimClip(int __in_chrg);

#endif // PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMCLIP_H
