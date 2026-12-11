// STATUS: NOT STARTED

#include "CCheats_KeyPadCode.h"

struct SCheatsKeyPadCode {
	ECheat eCheat;
	char szCode[9];
};

SCheatsKeyPadCode g_CheatsKeyPadCode[8] = {
	/* [0] = */ {
		/* .eCheat = */ eCheat_IndestructableCars,
		/* .szCode = */ {
			/* [0] = */ 82,
			/* [1] = */ 79,
			/* [2] = */ 76,
			/* [3] = */ 76,
			/* [4] = */ 66,
			/* [5] = */ 65,
			/* [6] = */ 82,
			/* [7] = */ 0,
			/* [8] = */ 0
		}
	},
	/* [1] = */ {
		/* .eCheat = */ eCheat_InfiniteAmmo,
		/* .szCode = */ {
			/* [0] = */ 71,
			/* [1] = */ 85,
			/* [2] = */ 78,
			/* [3] = */ 66,
			/* [4] = */ 69,
			/* [5] = */ 76,
			/* [6] = */ 84,
			/* [7] = */ 0,
			/* [8] = */ 0
		}
	},
	/* [2] = */ {
		/* .eCheat = */ eCheat_InfiniteNitro,
		/* .szCode = */ {
			/* [0] = */ 90,
			/* [1] = */ 79,
			/* [2] = */ 79,
			/* [3] = */ 77,
			/* [4] = */ 90,
			/* [5] = */ 79,
			/* [6] = */ 79,
			/* [7] = */ 77,
			/* [8] = */ 0
		}
	},
	/* [3] = */ {
		/* .eCheat = */ eCheat_Invincibility,
		/* .szCode = */ {
			/* [0] = */ 73,
			/* [1] = */ 82,
			/* [2] = */ 79,
			/* [3] = */ 78,
			/* [4] = */ 77,
			/* [5] = */ 65,
			/* [6] = */ 78,
			/* [7] = */ 0,
			/* [8] = */ 0
		}
	},
	/* [4] = */ {
		/* .eCheat = */ eCheat_WeakCopCars,
		/* .szCode = */ {
			/* [0] = */ 75,
			/* [1] = */ 69,
			/* [2] = */ 89,
			/* [3] = */ 83,
			/* [4] = */ 84,
			/* [5] = */ 79,
			/* [6] = */ 78,
			/* [7] = */ 69,
			/* [8] = */ 0
		}
	},
	/* [5] = */ {
		/* .eCheat = */ eCheat_ZeroCost,
		/* .szCode = */ {
			/* [0] = */ 84,
			/* [1] = */ 79,
			/* [2] = */ 79,
			/* [3] = */ 76,
			/* [4] = */ 69,
			/* [5] = */ 68,
			/* [6] = */ 85,
			/* [7] = */ 80,
			/* [8] = */ 0
		}
	},
	/* [6] = */ {
		/* .eCheat = */ eCheat_AllWeapons,
		/* .szCode = */ {
			/* [0] = */ 71,
			/* [1] = */ 85,
			/* [2] = */ 78,
			/* [3] = */ 82,
			/* [4] = */ 65,
			/* [5] = */ 78,
			/* [6] = */ 71,
			/* [7] = */ 69,
			/* [8] = */ 0
		}
	},
	/* [7] = */ {
		/* .eCheat = */ eCheat_AllVehicles,
		/* .szCode = */ {
			/* [0] = */ 67,
			/* [1] = */ 65,
			/* [2] = */ 82,
			/* [3] = */ 83,
			/* [4] = */ 72,
			/* [5] = */ 79,
			/* [6] = */ 87,
			/* [7] = */ 0,
			/* [8] = */ 0
		}
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

ECheat CCheats_KeyPadCode::IsAnyCheatDetected(UTF16 *utfToCompare) {
	short unsigned int utf[9];
	UTF16 *dest;
	UTF16 c2;
	UTF16 c1;
}

void CCheats_KeyPadCode::UnlockCheat(ECheat eCheat) {
	C2DSoundWrapper *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
}

void C2DSoundWrapper::SoundCallback(ESoundCallbackCause cause, int param) {}

CCheats_KeyPadCode* CCheats_KeyPadCode::CCheats_KeyPadCode() {}

void CCheats_KeyPadCode::~CCheats_KeyPadCode(int __in_chrg) {}

void C2DSoundWrapper::Stop() {
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
	CAutoPtr<ISound2D,int> *this;
}
