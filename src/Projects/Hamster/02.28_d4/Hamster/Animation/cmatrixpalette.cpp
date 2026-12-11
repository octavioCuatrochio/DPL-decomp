// STATUS: AUTO autoport r8
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: tester: ctor/Clear use a 32-bit PS2 address global (m_matrix_palette_address) / m_pMatrixPalette garbage as raw memory; PS2 writes into mapped world memory, port pointer unmapped -> 'port missing output'
// bucket: manual   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/cmatrixpalette.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/cmatrixpalette.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a6158 CMatrixPalette::CMatrixPalette
CMatrixPalette::CMatrixPalette() {
	AnimLib__CJointState *place = (AnimLib__CJointState *)(uintptr_t)_14CMatrixPalette_m_matrix_palette_address;
	for (uint32 i = 0; i < 0x16; i++) {
		new ((void *)(place)) AnimLib__CJointState();
		place = place + 1;
	}
	this->m_pMatrixPalette = (t_MatrixPalette *)(uintptr_t)_14CMatrixPalette_m_matrix_palette_address;
	_14CMatrixPalette_m_matrix_palette_address = _14CMatrixPalette_m_matrix_palette_address + 0x2c0;
	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		AP_F4(joints[i].m_rotation.rotation.m_Quaternion)[0] = _14CMatrixPalette_m_magic_unused_value;
		AP_F4(joints[i].m_translation.m_Vector)[0] = _14CMatrixPalette_m_magic_unused_value;
	}
}

// 0x2a7cc0 CMatrixPalette::Clear
void CMatrixPalette::Clear() {
	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		AP_F4(joints[i].m_rotation.rotation.m_Quaternion)[0] = _14CMatrixPalette_m_magic_unused_value;
		AP_F4(joints[i].m_translation.m_Vector)[0] = _14CMatrixPalette_m_magic_unused_value;
	}
	return;
}

// 0x2a7d08 CMatrixPalette::blend
void CMatrixPalette::blend(struct CMatrixPalette &other, MAreal by, MAreal *p_fBlendAlphaArray) {
	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	AnimLib__CJointState *otherJoints = (AnimLib__CJointState *)other.m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		if (AP_F4(otherJoints[i].m_rotation.rotation.m_Quaternion)[0] != _14CMatrixPalette_m_magic_unused_value) {
			joints[i].m_rotation.rotation = AnimLib__nLerp(joints[i].m_rotation.rotation, otherJoints[i].m_rotation.rotation, by * p_fBlendAlphaArray[i]);
		}
	}
	return;
}

// 0x2a7e00 CMatrixPalette::operator=
struct CMatrixPalette &CMatrixPalette::operator=(struct CMatrixPalette &otherPalette) {
	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	AnimLib__CJointState *otherJoints = (AnimLib__CJointState *)otherPalette.m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		if (AP_F4(otherJoints[i].m_translation.m_Vector)[0] != _14CMatrixPalette_m_magic_unused_value) {
			joints[i].m_translation = otherJoints[i].m_translation;
		}
	}
	for (uint32 i = 0; i < 0x16; i++) {
		if (AP_F4(otherJoints[i].m_rotation.rotation.m_Quaternion)[0] != _14CMatrixPalette_m_magic_unused_value) {
			joints[i].m_rotation = otherJoints[i].m_rotation;
		}
	}
	return *this;
}

// 0x2a7e90 CMatrixPalette::~CMatrixPalette
CMatrixPalette::~CMatrixPalette() {

  _14CMatrixPalette_m_matrix_palette_address = _14CMatrixPalette_m_matrix_palette_address - 0x2c0;
  return;
}

