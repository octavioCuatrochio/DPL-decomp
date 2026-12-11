// STATUS: NOT STARTED

#include "CRumble.h"

struct SHamsterObject_OnHeap<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble> {
	SHamsterObject_OnHeap<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble>,hamster::SHamsterObject_InCage<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble,ECageType_End> > : SHamsterObject_OnHeap<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble> {
};

struct CHamsterObject<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble>,hamster::SHamsterObject_InCage<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble,ECageType_End> > {
};

struct CSingleton<CRumble,ESingletonType_Rumble,ECageType_End> : CHamsterObject<CRumble,hamster::ESingletonType,ESingletonType_Rumble,CRumble,ECageType_End> {
};

float CRumble::m_highshake[20] = {
	/* [0] = */ 1.f,
	/* [1] = */ 1.f,
	/* [2] = */ 0.784313798f,
	/* [3] = */ 0.313725501f,
	/* [4] = */ 0.313725501f,
	/* [5] = */ 0.313725501f,
	/* [6] = */ 0.313725501f,
	/* [7] = */ 0.313725501f,
	/* [8] = */ 0.274509817f,
	/* [9] = */ 0.274509817f,
	/* [10] = */ 0.274509817f,
	/* [11] = */ 0.274509817f,
	/* [12] = */ 0.274509817f,
	/* [13] = */ 0.0392156877f,
	/* [14] = */ 0.0392156877f,
	/* [15] = */ 0.0392156877f,
	/* [16] = */ 0.0392156877f,
	/* [17] = */ 0.0392156877f,
	/* [18] = */ 0.0392156877f,
	/* [19] = */ 0.f
};

float CRumble::m_medshake[12] = {
	/* [0] = */ 0.784313798f,
	/* [1] = */ 0.784313798f,
	/* [2] = */ 0.392156899f,
	/* [3] = */ 0.274509817f,
	/* [4] = */ 0.274509817f,
	/* [5] = */ 0.274509817f,
	/* [6] = */ 0.274509817f,
	/* [7] = */ 0.274509817f,
	/* [8] = */ 0.0392156877f,
	/* [9] = */ 0.0392156877f,
	/* [10] = */ 0.0392156877f,
	/* [11] = */ 0.f
};

float CRumble::m_lowshake[9] = {
	/* [0] = */ 0.627451f,
	/* [1] = */ 0.627451f,
	/* [2] = */ 0.274509817f,
	/* [3] = */ 0.274509817f,
	/* [4] = */ 0.0392156877f,
	/* [5] = */ 0.0392156877f,
	/* [6] = */ 0.0392156877f,
	/* [7] = */ 0.0392156877f,
	/* [8] = */ 0.f
};

float CRumble::m_grass1[3] = {
	/* [0] = */ 0.235294133f,
	/* [1] = */ 0.235294133f,
	/* [2] = */ 0.f
};

float CRumble::m_grass2[3] = {
	/* [0] = */ 0.294117659f,
	/* [1] = */ 0.294117659f,
	/* [2] = */ 0.f
};

float CRumble::m_grass3[3] = {
	/* [0] = */ 0.352941185f,
	/* [1] = */ 0.352941185f,
	/* [2] = */ 0.f
};

float CRumble::m_copaware[14] = {
	/* [0] = */ 1.f,
	/* [1] = */ 1.f,
	/* [2] = */ 1.f,
	/* [3] = */ 1.f,
	/* [4] = */ 1.f,
	/* [5] = */ 1.f,
	/* [6] = */ 1.f,
	/* [7] = */ 1.f,
	/* [8] = */ 1.f,
	/* [9] = */ 1.f,
	/* [10] = */ 1.f,
	/* [11] = */ 1.f,
	/* [12] = */ 1.f,
	/* [13] = */ 0.f
};

float CRumble::m_shoot[4] = {
	/* [0] = */ 1.f,
	/* [1] = */ 0.70588237f,
	/* [2] = */ 0.376470625f,
	/* [3] = */ 0.f
};

float CRumble::m_shot[6] = {
	/* [0] = */ 1.f,
	/* [1] = */ 1.f,
	/* [2] = */ 0.70588237f,
	/* [3] = */ 0.352941185f,
	/* [4] = */ 0.235294133f,
	/* [5] = */ 0.f
};

CSingleton<CRumble,ESingletonType_Rumble,ECageType_End> singleton_Rumble;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CRumble::Initialise() {
	CAutoPtr<IGamepad,int> *this;
}

void CRumble::Release() {}

void CRumble::SetRumbleStrength(EPlayer player, float strength) {}

void CRumble::SetImpact(EPlayer player, float impact) {
	GAMEPAD_EFFECT effect;
}

void CRumble::SetShot(EPlayer player) {
	GAMEPAD_EFFECT effect;
}

void CRumble::SetCopAware(EPlayer player) {
	GAMEPAD_EFFECT effect;
}

void CRumble::SetBumpyRoad(EPlayer player, float intensity) {
	GAMEPAD_EFFECT effect;
}

void CRumble::SetShoot(EPlayer player) {
	GAMEPAD_EFFECT effect;
}

void CRumble::SendEffect(EPlayer player, EForceHandle handle, GAMEPAD_EFFECT &effect) {
	CAutoPtr<IGamepad,int> *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CRumble, CRumble>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_Rumble_CRumble.cpptUaaaa() {}
