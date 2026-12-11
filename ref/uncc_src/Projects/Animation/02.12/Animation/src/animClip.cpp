// STATUS: NOT STARTED

#include "animClip.h"

struct CAnimFile {
private:
	char m_a_cContext[2];
	uint16 m_uiEntryID;
	uint32 m_nClips;
	uint32 m_Version;
	uint32 stringBlock;
public:
	static uint32 KeyFrameAnimationFileVersion;
	
	CAnimFile& operator=();
	CAnimFile();
	CAnimFile();
	bool IsValid();
	uint32 GetClipCount();
	CAnimClip* GetClip(uint32 clipIndex);
};

static CAnimJoint *currentJoint = NULL;
static uint32 currentJointIndex = 0;

void AnimLib::CAnimClip::GetRootPositions(MAv4 &start, MAv4 &end) {
	CAnimJoint *wtm_joint;
	CAnimClip *this;
	CAnimClip *this;
	CAnimClip *this;
	uint32 index;
	CAnimClip *this;
	uint8 *bytePtr;
	CAnimClip *this;
	uint8 *bytePtr;
	MAv4 *this;
	MAv4 *this;
}

void AnimLib::CAnimClip::GetRootRotations(MAq &start, MAq &end) {
	CAnimJoint *wtm_joint;
	CAnimClip *this;
	CAnimClip *this;
	CAnimClip *this;
	uint32 index;
	CAnimClip *this;
	uint8 *bytePtr;
	CAnimClip *this;
	uint8 *bytePtr;
	MAq *this;
	MAq *this;
}

void AnimLib::CAnimClipIndex::SetClip(CAnimClip *clip) {
	CAnimJoint *wtm_joint;
	CAnimClip *this;
	CAnimClip *this;
	CAnimClip *this;
	CAnimClip *this;
	uint32 index;
	CAnimClip *this;
	uint8 *bytePtr;
	CAnimClip *this;
	uint8 *bytePtr;
	uint32 uiRootJointOffset;
}

CAnimClip* AnimLib::CAnimClip::CAnimClip() {}

int16 AnimLib::CAnimClip::GetPreferredSlot() {}

MAreal AnimLib::CAnimClip::GetDuration() {}

MAreal AnimLib::CAnimClip::GetBlendIn() {}

MAreal AnimLib::CAnimClip::GetBlendOut() {}

Id& AnimLib::CAnimClip::GetClipId() {}

bool AnimLib::CAnimClip::GetClipFlag(uint32 mask) {}

uint32 AnimLib::CAnimClip::GetClipFlags() {}

uint32 AnimLib::CAnimClip::GetJointCount() {}

uint32 AnimLib::CAnimClip::GetNonWTMJointCount() {
	CAnimClip *this;
}

size_t AnimLib::CAnimClip::GetClipSize() {
	size_t result;
	CAnimJoint *joint;
}

CAnimJoint* AnimLib::CAnimClip::GetFirstJoint() {
	uint8 *bytePtr;
}

CAnimJoint* AnimLib::CAnimClip::GetNextJoint() {
	uint8 *bytePtr;
}

CAnimJoint* AnimLib::CAnimClip::GetNextJoint(CAnimJoint *prevJoint) {}

CAnimJoint* AnimLib::CAnimClip::GetJoint(uint32 index) {
	uint8 *bytePtr;
	CAnimClip *this;
	uint8 *bytePtr;
}

CAnimJoint* AnimLib::CAnimClip::GetWorldTransform() {
	CAnimClip *this;
	CAnimClip *this;
	CAnimClip *this;
	uint32 index;
	uint8 *bytePtr;
	CAnimClip *this;
	uint8 *bytePtr;
}

uint16 AnimLib::CAnimClip::GetNumEvents() {}

CAnimClipEvent* AnimLib::CAnimClip::GetEvent(uint32 index) {
	uint8 *bytePtr;
}

uint32 AnimLib::CAnimClip::GetEventsBetween(float fTimeStart, float fTimeEnd) {
	uint32 uiCode;
	int i;
	CAnimClip *this;
	CAnimClip *this;
	uint32 index;
	int i;
	CAnimClip *this;
	CAnimClip *this;
	uint32 index;
}

uint32 AnimLib::CAnimClip::GetBoneJointMap() {}

void AnimLib::CAnimClip::~CAnimClip(int __in_chrg) {}

CAnimClip* AnimLib::CAnimFile::GetClip(uint32 clipIndex) {
	uint8 *byte_ptr;
	uint32 i;
	CAnimClip *this;
	CAnimJoint *joint;
	size_t result;
}

CAnimClipIndex* AnimLib::CAnimClipIndex::CAnimClipIndex() {}

void AnimLib::CAnimClipIndex::Initialise() {}

void AnimLib::CAnimClipIndex::IncrementReference() {}

void AnimLib::CAnimClipIndex::DecrementReference() {}

void AnimLib::CAnimClipIndex::Release() {}

bool AnimLib::CAnimClipIndex::IsReleased() {}

Id& AnimLib::CAnimClipIndex::GetClipId() {}

CAnimClip* AnimLib::CAnimClipIndex::GetClip() {}

bool AnimLib::CAnimClipIndex::IsValid() {}

bool AnimLib::CAnimClipIndex::IsReferenced() {}

void AnimLib::CAnimClipIndex::GetRootPositions(MAv4 &start, MAv4 &end) {
	CAnimJoint *wtm_joint;
	MAv4 *this;
	MAv4 *this;
}

void AnimLib::CAnimClipIndex::GetRootRotations(MAq &start, MAq &end) {
	CAnimJoint *wtm_joint;
	MAq *this;
	MAq *this;
}
