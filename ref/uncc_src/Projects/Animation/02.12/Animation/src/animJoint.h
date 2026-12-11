// STATUS: NOT STARTED

#ifndef PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMJOINT_H
#define PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMJOINT_H

struct CRotatedJointState {
	MAq rotation;
	
	CRotatedJointState& operator=();
	CRotatedJointState(MAq &rot);
	CRotatedJointState();
	CRotatedJointState();
	void Blend(CRotatedJointState &otherJoint, MAreal by);
	MAm4 GetMatrix();
	void SetMatrix(MAm4 &mat);
	CRotatedJointState operator+(CRotatedJointState &other);
	void SetId();
};

struct CJointState {
	static uint32 joint_was_rotated;
	static uint32 joint_was_translated;
	CRotatedJointState m_rotation;
	MAv4 m_translation;
	
	CJointState& operator=();
	CJointState(MAv4 &pos, MAq &rot);
	CJointState();
	CJointState();
	void Blend(CRotatedJointState &otherJoint, MAreal by);
	void Blend();
	MAm4 GetMatrix();
	void SetMatrix(MAm4 &mat);
	void SetId();
	CRotatedJointState operator+(CRotatedJointState &other);
	CJointState operator+();
};

struct CAnimJoint {
private:
	uint16 m_nRotationKeys;
	uint16 m_nPositionKeys;
	
public:
	CAnimJoint& operator=();
	CAnimJoint();
private:
	void GetInterpolationParams(MAreal t, size_t array_size, CompressedTimeStamp *timestamp_array, size_t &prev, size_t &next, MAreal &ratio);
protected:
	MAreal GetEndTime();
	CompressedTimeStamp* GetRotationKeyTimeStampArray();
	CompressedTimeStamp* GetPositionKeyTimeStampArray();
public:
	CAnimJoint();
	size_t GetPositionKeyCount();
	size_t GetRotationKeyCount();
	MAreal GetRotationKeyTimeStamp(uint32 index);
	MAq GetRotationKey(uint32 index);
	MAreal GetPositionKeyTimeStamp(uint32 index);
	MAv4 GetPositionKey(uint32 index);
	size_t GetJointSize(uint32 pos_key_count, uint32 rot_key_count);
	size_t GetJointSize();
	bool GetTranslation(MAv4 &translation, MAreal animAlpha);
	bool GetRotation(MAq &rotation, MAreal animAlpha);
	uint32 GetState(CJointState &state, MAreal animAlpha);
	uint32 GetState();
	CAnimJoint(CAnimJoint*, int, void);
};

MAq AnimLib::nLerp(MAq &lhs, MAq &rhs, MAreal by);
void AnimLib::CAnimJoint::~CAnimJoint(int __in_chrg);

#endif // PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMJOINT_H
