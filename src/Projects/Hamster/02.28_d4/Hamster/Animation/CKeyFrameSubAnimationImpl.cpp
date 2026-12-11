// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CKeyFrameSubAnimationImpl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CKeyFrameSubAnimationImpl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// VU0 quaternion composition (inlined in the PS2 build): q1 = q1 * q2, dot3 = (x1*x2 + y1*y2) + z1*z2
static void kfsa_compose_quat(float *q1, const float *q2) {
	float x1 = q1[0], y1 = q1[1], z1 = q1[2], w1 = q1[3];
	float x2 = q2[0], y2 = q2[1], z2 = q2[2], w2 = q2[3];
	float dot3 = (x1 * x2 + y1 * y2) + z1 * z2;
	float cx = y1 * z2 - z1 * y2;
	float cy = z1 * x2 - x1 * z2;
	float cz = x1 * y2 - y1 * x2;
	q1[0] = (x2 * w1 + x1 * w2) + cx;
	q1[1] = (y2 * w1 + y1 * w2) + cy;
	q1[2] = (z2 * w1 + z1 * w2) + cz;
	q1[3] = w1 * w2 - dot3;
}

// 0x2a6990 CKeyFrameSubAnimationImpl::MergeJointState
void CKeyFrameSubAnimationImpl__MergeJointState(struct CAutoPtr_const_CSkeleton_int_ underlyingSkeleton, struct AnimLib__CAnimClip *additionalClip, t_AnimationOp op, struct AnimLib__CJointState *unused3, struct AnimLib__CJointState *FinalJointStates, MAreal timeAlpha, MAreal blendAlpha, struct CBoneJointMap *JointToBoneMap) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CJointState additionalJoint;
	// struct AnimLib__CAnimJoint *joint;
	// uint32 iBone;
	// uint32 modmask;
	// unsigned int index;
	// struct MAm4 &m;
	AnimLib__CJointState additionalJoint;
	AnimLib__CAnimJoint *joint = additionalClip->GetFirstJoint();
	CSkeleton *skeleton = underlyingSkeleton.m_pPointer;
	if (skeleton->m_pSkeletonHeader->nBones != 0) {
		uint32 i = 0;
		do {
			if (JointToBoneMap == nullptr || ((JointToBoneMap->m_jointMap >> (i & 0x1f)) & 1) != 0) {
				uint32 state = joint->GetState(additionalJoint, timeAlpha);
				if ((state & 2) == 0) {
					AP_COPY4(additionalJoint.m_translation.m_Vector, skeleton->m_pBones[i].baseTransform.m_Matrix.col[3]);
				}
				if (((state ^ 1) & 1) != 0) {
					additionalJoint.m_rotation.rotation = MAq::construct(skeleton->m_pBones[i].baseTransform);
				}
				if (op < 3) {
					if (op < 1) {
						if (op == 0) {
							FinalJointStates[i].SetId();
						}
					} else {
						FinalJointStates[i].Blend(additionalJoint, blendAlpha);
					}
				} else if (op == 3) {
					kfsa_compose_quat(AP_F4(FinalJointStates[i].m_rotation.rotation.m_Quaternion), AP_F4(additionalJoint.m_rotation.rotation.m_Quaternion));
				}
				joint = additionalClip->GetNextJoint(joint);
			}
			i++;
		} while (i < skeleton->m_pSkeletonHeader->nBones);
	}}

// 0x2a6b98 CKeyFrameSubAnimationImpl::CalculateJoints
void CKeyFrameSubAnimationImpl__CalculateJoints(struct CAutoPtr_const_CSkeleton_int_ underlyingSkeleton, struct AnimLib__CAnimClip *clip, MAreal timeAlpha, MAreal stepFraction, struct AnimLib__CJointState *FinalJointStates, struct AnimLib__CJointState *OurJointStates, struct CBoneJointMap *JointToBoneMap, uint32 additionalClipCount, struct CAdditionalClip *additionalClips) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AnimLib__CAnimJoint *joint;
	// uint32 iBone;
	// uint32 modmask;
	// unsigned int index;
	// struct MAm4 &m;
	// uint32 iClip;
	// MAreal blendAlpha;
	// bool skip_clip;
	// MAreal stepFraction;
	CSkeleton *skeleton = underlyingSkeleton.m_pPointer;
	AnimLib__CAnimJoint *joint = clip->GetFirstJoint();
	if (skeleton->m_pSkeletonHeader->nBones != 0) {
		uint32 i = 0;
		do {
			if (JointToBoneMap == nullptr || ((JointToBoneMap->m_jointMap >> (i & 0x1f)) & 1) != 0) {
				uint32 state = joint->GetState(OurJointStates[i], timeAlpha);
				if ((state & 2) == 0) {
					AP_COPY4(OurJointStates[i].m_translation.m_Vector, skeleton->m_pBones[i].baseTransform.m_Matrix.col[3]);
				}
				if (((state ^ 1) & 1) != 0) {
					OurJointStates[i].m_rotation.rotation = MAq::construct(skeleton->m_pBones[i].baseTransform);
				}
				joint = clip->GetNextJoint(joint);
			}
			i++;
		} while (i < skeleton->m_pSkeletonHeader->nBones);
	}
	if (additionalClipCount != 0) {
		uint32 i = 0;
		do {
			CAdditionalClip *c = &additionalClips[i];
			MAreal blendAlpha = c->m_previousBlendAlpha + (c->m_blendAlpha - c->m_previousBlendAlpha) * stepFraction;
			bool skip;
			if (blendAlpha < 0.02f) {
				skip = true;
			} else if (i == additionalClipCount - 1) {
				skip = false;
			} else {
				CAdditionalClip *n = &additionalClips[i + 1];
				skip = 0.98f < n->m_previousBlendAlpha + (n->m_blendAlpha - n->m_previousBlendAlpha) * stepFraction;
			}
			if (!skip) {
				MAreal alpha = c->m_previousTimeAlpha + (c->m_timeAlpha - c->m_previousTimeAlpha) * stepFraction;
				if (!(0.0f <= alpha)) {
					alpha = timeAlpha;
				} else {
					alpha = c->m_previousTimeAlpha + (c->m_timeAlpha - c->m_previousTimeAlpha) * stepFraction;
				}
				CKeyFrameSubAnimationImpl__MergeJointState(underlyingSkeleton, c->m_clip, (t_AnimationOp)c->m_op, nullptr, OurJointStates, alpha, blendAlpha, JointToBoneMap);
			}
			i++;
		} while (i < additionalClipCount);
	}}

// 0x2a6e30 CKeyFrameSubAnimationImpl::ComposeJoints
void CKeyFrameSubAnimationImpl__ComposeJoints(struct CAutoPtr_const_CSkeleton_int_ underlyingSkeleton, struct AnimLib__CAnimClip *unused1, t_AnimationOp op, struct AnimLib__CJointState *FinalJointStates, struct AnimLib__CJointState *TempJointStates, MAreal blendCoefficent, struct CBoneJointMap *unused6, struct CBoneJointMap *JointToBoneMap) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 iBone;
	// the PS2 reads the CBoneJointMap in the 7th parameter (the 8th is never read)
	CSkeleton *skeleton = underlyingSkeleton.m_pPointer;
	if (skeleton->m_pSkeletonHeader->nBones != 0) {
		uint32 i = 0;
		do {
			if (unused6 == nullptr || ((unused6->m_jointMap >> (i & 0x1f)) & 1) != 0) {
				if (op < 3) {
					if (op < 1) {
						if (op == 0) {
							FinalJointStates[i].SetId();
						}
					} else if (0.02f < blendCoefficent) {
						if (0.98f < blendCoefficent) {
							AP_COPY4(FinalJointStates[i].m_rotation.rotation.m_Quaternion, TempJointStates[i].m_rotation.rotation.m_Quaternion);
							AP_COPY4(FinalJointStates[i].m_translation.m_Vector, TempJointStates[i].m_translation.m_Vector);
						} else {
							FinalJointStates[i].Blend(const_cast<AnimLib__CJointState &>(TempJointStates[i]), blendCoefficent);
						}
					}
				} else if (op == 3) {
					kfsa_compose_quat(AP_F4(FinalJointStates[i].m_rotation.rotation.m_Quaternion), AP_F4(TempJointStates[i].m_rotation.rotation.m_Quaternion));
				}
			}
			i++;
		} while (i < skeleton->m_pSkeletonHeader->nBones);
	}}

