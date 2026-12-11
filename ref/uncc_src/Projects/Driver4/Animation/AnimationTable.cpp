// STATUS: NOT STARTED

#include "AnimationTable.h"

static sPerAnim ThenGenericAddict_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1165604788,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3808489808,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3808489808,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3925925453,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenGenericAddict = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericAddict_Anims
};

static sPerAnim ThenGenericAddict1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 429287269,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 429287269,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 379414354,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1708648413,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1689730083,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2561581759,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenGenericAddict1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenGenericAddict1Handed_Anims
};

static sPerAnim ThenGenericAddict2Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 429287525,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 429287525,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 379414610,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1708648669,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1689730339,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2561582015,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenGenericAddict2Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenGenericAddict2Handed_Anims
};

static sPerAnim ThenGenericAsthmatic_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3017144574,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenGenericAsthmatic = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericAsthmatic_Anims
};

static sPerAnim ThenGenericBallsy_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenGenericBallsy = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericBallsy_Anims
};

static sPerAnim ThenGenericBallsy1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1994059743,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2846993089,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1975141413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericBallsy1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericBallsy1Handed_Anims
};

static sPerAnim ThenGenericBallsy2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericBallsy2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericBallsy2Handed_Anims
};

static sPerAnim ThenGenericBitch_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1281852563,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3892644813,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2097618888,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder ThenGenericBitch = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenGenericBitch_Anims
};

static sPerAnim ThenGenericBitch1Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 337196894,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4248543555,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericBitch1Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericBitch1Handed_Anims
};

static sPerAnim ThenGenericBitch2Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 337196895,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4248543556,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericBitch2Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericBitch2Handed_Anims
};

static sPerAnim ThenGenericBouncer_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1388440751,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenGenericBouncer = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericBouncer_Anims
};

static sPerAnim ThenGenericCop_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4032001354,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2004487919,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340988650,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2005733864,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenGenericCop = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenGenericCop_Anims
};

static sPerAnim ThenGenericCop1Handed_Anims[38] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4144702468,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1972971518,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4145360137,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1973628931,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4128932972,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4178838266,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 336214094,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2718773964,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3613420035,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3147302739,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3614077704,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3147960408,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1008297153,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3647555833,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1766864686,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2716698386,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3469084215,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1473052345,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3469741884,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1473644478,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3628948263,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3503285293,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3488377637,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3588550062,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 1609057130,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [25] = */ {
		/* .m_hashCode = */ 86725317,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [26] = */ {
		/* .m_hashCode = */ 2461179832,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2702001659,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [28] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [29] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [30] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [32] = */ {
		/* .m_hashCode = */ 218310174,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [33] = */ {
		/* .m_hashCode = */ 2736668156,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [34] = */ {
		/* .m_hashCode = */ 335745819,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [35] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [36] = */ {
		/* .m_hashCode = */ 1149371630,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [37] = */ {
		/* .m_hashCode = */ 3238630554,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	}
};

static sPerFolder ThenGenericCop1Handed = {
	/* .m_numAnims = */ 38,
	/* .m_anims = */ ThenGenericCop1Handed_Anims
};

static sPerAnim ThenGenericCop2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 218375710,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2736733692,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 335811355,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenGenericCop2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenGenericCop2Handed_Anims
};

static sPerAnim ThenGenericCoward_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenGenericCoward = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericCoward_Anims
};

static sPerAnim ThenGenericCoward1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericCoward1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericCoward1Handed_Anims
};

static sPerAnim ThenGenericCoward2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericCoward2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericCoward2Handed_Anims
};

static sPerAnim ThenGenericFat_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4082334012,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2054820577,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenGenericFat = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenGenericFat_Anims
};

static sPerAnim ThenGenericFat1Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386078477,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericFat1Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericFat1Handed_Anims
};

static sPerAnim ThenGenericFat2Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386144013,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericFat2Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericFat2Handed_Anims
};

static sPerAnim ThenGenericCharacter_Anims[66] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2628551824,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay1
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2628551825,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay2
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2628551826,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay3
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2628551827,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay4
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2628551828,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay5
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2628551829,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay6
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1299936282,
		/* .m_animtype = */ eAnimType_Bind
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3210300373,
		/* .m_animtype = */ eAnimType_BindOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3001348492,
		/* .m_animtype = */ eAnimType_Arrested
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3101418997,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1585243518,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [11] = */ {
		/* .m_hashCode = */ 949597260,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3553645552,
		/* .m_animtype = */ eAnimType_CrouchTurn
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3218297066,
		/* .m_animtype = */ eAnimType_CrouchWalk
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1367370780,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2593969842,
		/* .m_animtype = */ eAnimType_DashScaredOverlay1
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2593970098,
		/* .m_animtype = */ eAnimType_DashScaredOverlay2
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2593970354,
		/* .m_animtype = */ eAnimType_DashScaredOverlay3
	},
	/* [18] = */ {
		/* .m_hashCode = */ 743451332,
		/* .m_animtype = */ eAnimType_Idle1Overlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 743451333,
		/* .m_animtype = */ eAnimType_Idle2Overlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 743451334,
		/* .m_animtype = */ eAnimType_Idle3Overlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 743451335,
		/* .m_animtype = */ eAnimType_Idle4Overlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 743451336,
		/* .m_animtype = */ eAnimType_Idle5Overlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 743451337,
		/* .m_animtype = */ eAnimType_Idle6Overlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 743451338,
		/* .m_animtype = */ eAnimType_Idle7Overlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 743451339,
		/* .m_animtype = */ eAnimType_Idle8Overlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 743451340,
		/* .m_animtype = */ eAnimType_Idle9Overlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2889436139,
		/* .m_animtype = */ eAnimType_DieOneStart
	},
	/* [28] = */ {
		/* .m_hashCode = */ 2973324788,
		/* .m_animtype = */ eAnimType_DieTwoStart
	},
	/* [29] = */ {
		/* .m_hashCode = */ 339237451,
		/* .m_animtype = */ eAnimType_DieThreeStart
	},
	/* [30] = */ {
		/* .m_hashCode = */ 4132850431,
		/* .m_animtype = */ eAnimType_DieFourStart
	},
	/* [31] = */ {
		/* .m_hashCode = */ 4131998713,
		/* .m_animtype = */ eAnimType_DieFiveStart
	},
	/* [32] = */ {
		/* .m_hashCode = */ 2956549862,
		/* .m_animtype = */ eAnimType_DieSixStart
	},
	/* [33] = */ {
		/* .m_hashCode = */ 2797066734,
		/* .m_animtype = */ eAnimType_DieOneEnd
	},
	/* [34] = */ {
		/* .m_hashCode = */ 2880955383,
		/* .m_animtype = */ eAnimType_DieTwoEnd
	},
	/* [35] = */ {
		/* .m_hashCode = */ 2721797321,
		/* .m_animtype = */ eAnimType_DieThreeEnd
	},
	/* [36] = */ {
		/* .m_hashCode = */ 1961119225,
		/* .m_animtype = */ eAnimType_DieFourEnd
	},
	/* [37] = */ {
		/* .m_hashCode = */ 1960267507,
		/* .m_animtype = */ eAnimType_DieFiveEnd
	},
	/* [38] = */ {
		/* .m_hashCode = */ 2864180457,
		/* .m_animtype = */ eAnimType_DieSixEnd
	},
	/* [39] = */ {
		/* .m_hashCode = */ 1266345368,
		/* .m_animtype = */ eAnimType_Tumble
	},
	/* [40] = */ {
		/* .m_hashCode = */ 3024113151,
		/* .m_animtype = */ eAnimType_TumbleRight
	},
	/* [41] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [42] = */ {
		/* .m_hashCode = */ 1466859407,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [43] = */ {
		/* .m_hashCode = */ 1417243695,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [44] = */ {
		/* .m_hashCode = */ 256072800,
		/* .m_animtype = */ eAnimType_HitByCarStart1
	},
	/* [45] = */ {
		/* .m_hashCode = */ 256073056,
		/* .m_animtype = */ eAnimType_HitByCarStart2
	},
	/* [46] = */ {
		/* .m_hashCode = */ 2638620126,
		/* .m_animtype = */ eAnimType_HitByCarEnd
	},
	/* [47] = */ {
		/* .m_hashCode = */ 1048670351,
		/* .m_animtype = */ eAnimType_GetUp
	},
	/* [48] = */ {
		/* .m_hashCode = */ 2715988730,
		/* .m_animtype = */ eAnimType_GetUpBack
	},
	/* [49] = */ {
		/* .m_hashCode = */ 1674222669,
		/* .m_animtype = */ eAnimType_OutOfTheWayRight
	},
	/* [50] = */ {
		/* .m_hashCode = */ 1674222719,
		/* .m_animtype = */ eAnimType_OutOfTheWayRight2
	},
	/* [51] = */ {
		/* .m_hashCode = */ 3923155785,
		/* .m_animtype = */ eAnimType_OutOfTheWayLeft
	},
	/* [52] = */ {
		/* .m_hashCode = */ 467049289,
		/* .m_animtype = */ eAnimType_OutOfTheWayLeft2
	},
	/* [53] = */ {
		/* .m_hashCode = */ 1638805916,
		/* .m_animtype = */ eAnimType_ReceiveMeleeAttack
	},
	/* [54] = */ {
		/* .m_hashCode = */ 3403806569,
		/* .m_animtype = */ eAnimType_PushAway
	},
	/* [55] = */ {
		/* .m_hashCode = */ 3368115694,
		/* .m_animtype = */ eAnimType_PushedAway
	},
	/* [56] = */ {
		/* .m_hashCode = */ 2666914538,
		/* .m_animtype = */ eAnimType_HitCentre
	},
	/* [57] = */ {
		/* .m_hashCode = */ 905304709,
		/* .m_animtype = */ eAnimType_HitLeft
	},
	/* [58] = */ {
		/* .m_hashCode = */ 2951338889,
		/* .m_animtype = */ eAnimType_HitRight
	},
	/* [59] = */ {
		/* .m_hashCode = */ 3051541868,
		/* .m_animtype = */ eAnimType_LandHigh
	},
	/* [60] = */ {
		/* .m_hashCode = */ 1307761520,
		/* .m_animtype = */ eAnimType_LandLow
	},
	/* [61] = */ {
		/* .m_hashCode = */ 1317304973,
		/* .m_animtype = */ eAnimType_Cower
	},
	/* [62] = */ {
		/* .m_hashCode = */ 2579477037,
		/* .m_animtype = */ eAnimType_LeftTurnAdditive
	},
	/* [63] = */ {
		/* .m_hashCode = */ 2645982682,
		/* .m_animtype = */ eAnimType_RightTurnAdditive
	},
	/* [64] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [65] = */ {
		/* .m_hashCode = */ 948364162,
		/* .m_animtype = */ eAnimType_DryOff
	}
};

static sPerFolder ThenGenericCharacter = {
	/* .m_numAnims = */ 66,
	/* .m_anims = */ ThenGenericCharacter_Anims
};

static sPerAnim ThenGenericCharacter1Handed_Anims[54] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2264618122,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3791340325,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2505505485,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3796469588,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2290914991,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1737878701,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1787783739,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1889201335,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1939106373,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3355306940,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1166798518,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2078214572,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1969067951,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2912209922,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1237893992,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1256501306,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1095388270,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3063532556,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1389216626,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1407823940,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1246710904,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2807181755,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2662911471,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2341129739,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 666813809,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 2059362034,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 2931213454,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3399718543,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 809486982,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 2098652074,
		/* .m_animtype = */ eAnimType_ReloadPistol
	},
	/* [30] = */ {
		/* .m_hashCode = */ 1941666102,
		/* .m_animtype = */ eAnimType_ReloadUzi
	},
	/* [31] = */ {
		/* .m_hashCode = */ 3843875351,
		/* .m_animtype = */ eAnimType_ReloadRevolver
	},
	/* [32] = */ {
		/* .m_hashCode = */ 3862336081,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [33] = */ {
		/* .m_hashCode = */ 3976358147,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [34] = */ {
		/* .m_hashCode = */ 2276558987,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [35] = */ {
		/* .m_hashCode = */ 3609966251,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [36] = */ {
		/* .m_hashCode = */ 1762712246,
		/* .m_animtype = */ eAnimType_CrouchReload
	},
	/* [37] = */ {
		/* .m_hashCode = */ 1199520036,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [38] = */ {
		/* .m_hashCode = */ 2732373748,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [39] = */ {
		/* .m_hashCode = */ 1789592438,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [40] = */ {
		/* .m_hashCode = */ 670704506,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [41] = */ {
		/* .m_hashCode = */ 3274578656,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [42] = */ {
		/* .m_hashCode = */ 1773077157,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [43] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [44] = */ {
		/* .m_hashCode = */ 1454115237,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [45] = */ {
		/* .m_hashCode = */ 1125514124,
		/* .m_animtype = */ eAnimType_Idle1Overlay
	},
	/* [46] = */ {
		/* .m_hashCode = */ 1142291340,
		/* .m_animtype = */ eAnimType_Idle2Overlay
	},
	/* [47] = */ {
		/* .m_hashCode = */ 1159068556,
		/* .m_animtype = */ eAnimType_Idle3Overlay
	},
	/* [48] = */ {
		/* .m_hashCode = */ 1175845772,
		/* .m_animtype = */ eAnimType_Idle4Overlay
	},
	/* [49] = */ {
		/* .m_hashCode = */ 1192622988,
		/* .m_animtype = */ eAnimType_Idle5Overlay
	},
	/* [50] = */ {
		/* .m_hashCode = */ 1209400204,
		/* .m_animtype = */ eAnimType_Idle6Overlay
	},
	/* [51] = */ {
		/* .m_hashCode = */ 1226177420,
		/* .m_animtype = */ eAnimType_Idle7Overlay
	},
	/* [52] = */ {
		/* .m_hashCode = */ 1242954636,
		/* .m_animtype = */ eAnimType_Idle8Overlay
	},
	/* [53] = */ {
		/* .m_hashCode = */ 1259731852,
		/* .m_animtype = */ eAnimType_Idle9Overlay
	}
};

static sPerFolder ThenGenericCharacter1Handed = {
	/* .m_numAnims = */ 54,
	/* .m_anims = */ ThenGenericCharacter1Handed_Anims
};

static sPerAnim ThenGenericCharacter2Handed_Anims[60] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2264618123,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3791340326,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 670704507,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3274578657,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2505505486,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3796469589,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3862336082,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2290914992,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1737878702,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1787783740,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1889201336,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1939106374,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3355306941,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1166798519,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2078214573,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1969067952,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1890245539,
		/* .m_animtype = */ eAnimType_ReloadRifle
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3877559979,
		/* .m_animtype = */ eAnimType_ReloadShotgun
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3035731284,
		/* .m_animtype = */ eAnimType_ReloadGrenadeLauncher
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1420949690,
		/* .m_animtype = */ eAnimType_CockShotgun
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3860846752,
		/* .m_animtype = */ eAnimType_ReloadMinigun
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3976358148,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2276558988,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1199520037,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 2732373749,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3609966252,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [26] = */ {
		/* .m_hashCode = */ 1762712247,
		/* .m_animtype = */ eAnimType_CrouchReload
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2732373749,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 2912209923,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 1256501307,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [30] = */ {
		/* .m_hashCode = */ 3063532557,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 1407823941,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [32] = */ {
		/* .m_hashCode = */ 2807181756,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [33] = */ {
		/* .m_hashCode = */ 2341129740,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [34] = */ {
		/* .m_hashCode = */ 2059362035,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [35] = */ {
		/* .m_hashCode = */ 3399718544,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [36] = */ {
		/* .m_hashCode = */ 1237893993,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [37] = */ {
		/* .m_hashCode = */ 1095388271,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [38] = */ {
		/* .m_hashCode = */ 1389216627,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [39] = */ {
		/* .m_hashCode = */ 1246710905,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [40] = */ {
		/* .m_hashCode = */ 2662911472,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [41] = */ {
		/* .m_hashCode = */ 666813810,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [42] = */ {
		/* .m_hashCode = */ 2931213455,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [43] = */ {
		/* .m_hashCode = */ 809486983,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [44] = */ {
		/* .m_hashCode = */ 1789592439,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [45] = */ {
		/* .m_hashCode = */ 1773077158,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [46] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [47] = */ {
		/* .m_hashCode = */ 1454115238,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [48] = */ {
		/* .m_hashCode = */ 1033053223,
		/* .m_animtype = */ eAnimType_CrouchCockShotgun
	},
	/* [49] = */ {
		/* .m_hashCode = */ 595900308,
		/* .m_animtype = */ eAnimType_CrouchReloadShotgun
	},
	/* [50] = */ {
		/* .m_hashCode = */ 194744148,
		/* .m_animtype = */ eAnimType_Arrested
	},
	/* [51] = */ {
		/* .m_hashCode = */ 1125514125,
		/* .m_animtype = */ eAnimType_Idle1Overlay
	},
	/* [52] = */ {
		/* .m_hashCode = */ 1142291341,
		/* .m_animtype = */ eAnimType_Idle2Overlay
	},
	/* [53] = */ {
		/* .m_hashCode = */ 1159068557,
		/* .m_animtype = */ eAnimType_Idle3Overlay
	},
	/* [54] = */ {
		/* .m_hashCode = */ 1175845773,
		/* .m_animtype = */ eAnimType_Idle4Overlay
	},
	/* [55] = */ {
		/* .m_hashCode = */ 1192622989,
		/* .m_animtype = */ eAnimType_Idle5Overlay
	},
	/* [56] = */ {
		/* .m_hashCode = */ 1209400205,
		/* .m_animtype = */ eAnimType_Idle6Overlay
	},
	/* [57] = */ {
		/* .m_hashCode = */ 1226177421,
		/* .m_animtype = */ eAnimType_Idle7Overlay
	},
	/* [58] = */ {
		/* .m_hashCode = */ 1242954637,
		/* .m_animtype = */ eAnimType_Idle8Overlay
	},
	/* [59] = */ {
		/* .m_hashCode = */ 1259731853,
		/* .m_animtype = */ eAnimType_Idle9Overlay
	}
};

static sPerFolder ThenGenericCharacter2Handed = {
	/* .m_numAnims = */ 60,
	/* .m_anims = */ ThenGenericCharacter2Handed_Anims
};

static sPerAnim ThenGenericGirlie_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1367131562,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4127452227,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenGenericGirlie = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericGirlie_Anims
};

static sPerAnim ThenGenericGirlie1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 580941128,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericGirlie1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericGirlie1Handed_Anims
};

static sPerAnim ThenGenericGirlie2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 580941384,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericGirlie2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericGirlie2Handed_Anims
};

static sPerAnim ThenGenericHatted_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3960144189,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenGenericHatted = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericHatted_Anims
};

static sPerAnim ThenGenericHatted1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007186,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericHatted1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericHatted1Handed_Anims
};

static sPerAnim ThenGenericHatted2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007442,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericHatted2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericHatted2Handed_Anims
};

static sPerAnim ThenGenericLady_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1014917192,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2482906647,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1662455247,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1981417167,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenGenericLady = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericLady_Anims
};

static sPerAnim ThenGenericLady1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3962518629,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3961272684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1822918822,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 663337853,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3253569414,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 996698393,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenGenericLady1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenGenericLady1Handed_Anims
};

static sPerAnim ThenGenericLady2Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3979295845,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3978049900,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1013475609,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenGenericLady2Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenGenericLady2Handed_Anims
};

static sPerAnim ThenGenericLongHaired_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 946889900,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenGenericLongHaired = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericLongHaired_Anims
};

static sPerAnim ThenGenericLongHaired1Handed_Anims[13] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1845942977,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 479978701,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1654309922,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4274961288,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1315860674,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2746511266,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 156279705,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1425072831,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1406154501,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2278006177,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	}
};

static sPerFolder ThenGenericLongHaired1Handed = {
	/* .m_numAnims = */ 13,
	/* .m_anims = */ ThenGenericLongHaired1Handed_Anims
};

static sPerAnim ThenGenericLongHaired2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1845943233,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericLongHaired2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericLongHaired2Handed_Anims
};

static sPerAnim ThenGenericMilitary_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3632301880,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenGenericMilitary = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericMilitary_Anims
};

static sPerAnim ThenGenericMilitary1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1636152277,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericMilitary1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericMilitary1Handed_Anims
};

static sPerAnim ThenGenericMilitary2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1652929493,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenGenericMilitary2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericMilitary2Handed_Anims
};

static sPerAnim ThenGenericOriental_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2916536013,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenGenericOriental = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericOriental_Anims
};

static sPerAnim ThenGenericPimp_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1081438544,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2047938519,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenGenericPimp = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericPimp_Anims
};

static sPerAnim ThenGenericPimp1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4029039981,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1889440174,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 729859205,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3320090766,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder ThenGenericPimp1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericPimp1Handed_Anims
};

static sPerAnim ThenGenericPimp2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4045817197,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericPimp2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericPimp2Handed_Anims
};

static sPerAnim ThenGenericSlob_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1130853203,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenGenericSlob = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericSlob_Anims
};

static sPerAnim ThenGenericThug_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1147959631,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenGenericThug = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenGenericThug_Anims
};

static sPerAnim ThenGenericThug1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1955961261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 796380292,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3386611853,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder ThenGenericThug1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenGenericThug1Handed_Anims
};

static sPerAnim ThenGenericThug2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericThug2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericThug2Handed_Anims
};

static sPerAnim ThenGenericHipHop_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4141874513,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenGenericHipHop = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericHipHop_Anims
};

static sPerAnim ThenGenericHipHop1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 745894758,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericHipHop1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericHipHop1Handed_Anims
};

static sPerAnim ThenGenericHipHop2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 745895014,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenGenericHipHop2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenGenericHipHop2Handed_Anims
};

static sPerAnim ThenTheKid_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 438411133,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [2] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 437165188,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2481390559,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenTheKid = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenTheKid_Anims
};

static sPerAnim ThenTheKid1Handed_Anims[38] = {
	/* [0] = */ {
		/* .m_hashCode = */ 41734655,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2831147098,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 893791565,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1151456144,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4044827903,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2594157209,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 405648787,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3080636131,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1168228449,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 401946630,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [14] = */ {
		/* .m_hashCode = */ 914215605,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2962732211,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3080167856,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2062874776,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1579980264,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 216319427,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 1149310375,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 1901761740,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 4200631374,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [30] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [32] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [33] = */ {
		/* .m_hashCode = */ 1921055162,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [34] = */ {
		/* .m_hashCode = */ 2021161795,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [35] = */ {
		/* .m_hashCode = */ 3513545470,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [36] = */ {
		/* .m_hashCode = */ 3369209394,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [37] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenTheKid1Handed = {
	/* .m_numAnims = */ 38,
	/* .m_anims = */ ThenTheKid1Handed_Anims
};

static sPerAnim ThenTheKid2Handed_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078210874,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 41800191,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2831212634,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 893857101,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1151521680,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4044893439,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [6] = */ {
		/* .m_hashCode = */ 402012166,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [7] = */ {
		/* .m_hashCode = */ 914281141,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3080233392,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2962797747,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3513611006,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3369274930,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenTheKid2Handed = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ ThenTheKid2Handed_Anims
};

static sPerAnim ThenSlink1Handed_Anims[24] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3080636131,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 216319427,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1921055162,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1168228449,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1149310375,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2021161795,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2594157209,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2062874776,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1901761740,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 405648787,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1579980264,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4200631374,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenSlink1Handed = {
	/* .m_numAnims = */ 24,
	/* .m_anims = */ ThenSlink1Handed_Anims
};

static sPerAnim ThenSlink2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenSlink2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenSlink2Handed_Anims
};

static sPerAnim ThenCorrigan1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCorrigan1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenCorrigan1Handed_Anims
};

static sPerAnim ThenCorrigan2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCorrigan2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenCorrigan2Handed_Anims
};

static sPerAnim ThenBishop_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenBishop = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenBishop_Anims
};

static sPerAnim ThenBishop1Handed_Anims[29] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 336214094,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1766864686,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3488377637,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2718773964,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2716698386,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3588550062,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4144702468,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3613420035,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3469084215,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1972971518,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3147302739,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1473052345,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 4145360137,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3614077704,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3469741884,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1973628931,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3147960408,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 1473644478,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 4128932972,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [24] = */ {
		/* .m_hashCode = */ 1008297153,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3628948263,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 4178838266,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3647555833,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3503285293,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenBishop1Handed = {
	/* .m_numAnims = */ 29,
	/* .m_anims = */ ThenBishop1Handed_Anims
};

static sPerAnim ThenBishop2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenBishop2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenBishop2Handed_Anims
};

static sPerAnim ThenCandy_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenCandy = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenCandy_Anims
};

static sPerAnim ThenCandy1Handed_Anims[16] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenCandy1Handed = {
	/* .m_numAnims = */ 16,
	/* .m_anims = */ ThenCandy1Handed_Anims
};

static sPerAnim ThenCandy2Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1078210874,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCandy2Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenCandy2Handed_Anims
};

static sPerAnim ThenRay_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenRay = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenRay_Anims
};

static sPerAnim ThenRay1Handed_Anims[17] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 479978701,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1654309922,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4274961288,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1425072831,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1406154501,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2278006177,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenRay1Handed = {
	/* .m_numAnims = */ 17,
	/* .m_anims = */ ThenRay1Handed_Anims
};

static sPerAnim ThenRay2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenRay2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenRay2Handed_Anims
};

static sPerAnim ThenTheMexican_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2054820577,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenTheMexican = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenTheMexican_Anims
};

static sPerAnim ThenTheMexican1Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386078477,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenTheMexican1Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ ThenTheMexican1Handed_Anims
};

static sPerAnim ThenTheMexican2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386144013,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenTheMexican2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenTheMexican2Handed_Anims
};

static sPerAnim ThenRafMartinez1Handed_Anims[12] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenRafMartinez1Handed = {
	/* .m_numAnims = */ 12,
	/* .m_anims = */ ThenRafMartinez1Handed_Anims
};

static sPerAnim ThenRafMartinez2Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenRafMartinez2Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenRafMartinez2Handed_Anims
};

static sPerAnim ThenCandyPrison1Handed_Anims[16] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenCandyPrison1Handed = {
	/* .m_numAnims = */ 16,
	/* .m_anims = */ ThenCandyPrison1Handed_Anims
};

static sPerAnim ThenCandyPrison2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCandyPrison2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenCandyPrison2Handed_Anims
};

static sPerAnim ThenCop_022Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2264618123,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	}
};

static sPerFolder ThenCop_022Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenCop_022Handed_Anims
};

static sPerAnim ThenCop_031Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2264618122,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	}
};

static sPerFolder ThenCop_031Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenCop_031Handed_Anims
};

static sPerAnim ThenCop_032Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCop_032Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenCop_032Handed_Anims
};

static sPerAnim ThenCop_042Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCop_042Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenCop_042Handed_Anims
};

static sPerAnim ThenCop_051Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1955961261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3386611853,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 796380292,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2264618122,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3862336081,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCop_051Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenCop_051Handed_Anims
};

static sPerAnim ThenCop_052Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenCop_052Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenCop_052Handed_Anims
};

static sPerAnim ThenSwat_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3632301880,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenSwat_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenSwat_01_Anims
};

static sPerAnim ThenSwat_011Handed_Anims[9] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1636152277,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2264618122,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3609966251,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1199520036,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	}
};

static sPerFolder ThenSwat_011Handed = {
	/* .m_numAnims = */ 9,
	/* .m_anims = */ ThenSwat_011Handed_Anims
};

static sPerAnim ThenSwat_012Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1652929493,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenSwat_012Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenSwat_012Handed_Anims
};

static sPerAnim ThenUpperWhite_021Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenUpperWhite_021Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenUpperWhite_021Handed_Anims
};

static sPerAnim ThenLowerWhite_011Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenLowerWhite_011Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenLowerWhite_011Handed_Anims
};

static sPerAnim ThenLowerWhite_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenLowerWhite_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenLowerWhite_012Handed_Anims
};

static sPerAnim ThenLowerWhite_02_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder ThenLowerWhite_02 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenLowerWhite_02_Anims
};

static sPerAnim ThenLowerWhite_021Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenLowerWhite_021Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenLowerWhite_021Handed_Anims
};

static sPerAnim ThenLowerWhite_022Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3862336081,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenLowerWhite_022Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenLowerWhite_022Handed_Anims
};

static sPerAnim ThenLowerWhite_03_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder ThenLowerWhite_03 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenLowerWhite_03_Anims
};

static sPerAnim ThenLowerWhite_031Handed_Anims[19] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1315860674,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2746511266,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 156279705,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenLowerWhite_031Handed = {
	/* .m_numAnims = */ 19,
	/* .m_anims = */ ThenLowerWhite_031Handed_Anims
};

static sPerAnim ThenLowerWhite_032Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenLowerWhite_032Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenLowerWhite_032Handed_Anims
};

static sPerAnim ThenLowerWhite_04_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4082334012,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [6] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenLowerWhite_04 = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenLowerWhite_04_Anims
};

static sPerAnim ThenLowerWhite_041Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenLowerWhite_041Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenLowerWhite_041Handed_Anims
};

static sPerAnim ThenLowerWhite_042Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenLowerWhite_042Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenLowerWhite_042Handed_Anims
};

static sPerAnim ThenBlack_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1147959631,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3960144189,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenBlack_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenBlack_01_Anims
};

static sPerAnim ThenBlack_011Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007186,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1994059743,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1975141413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2846993089,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenBlack_011Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenBlack_011Handed_Anims
};

static sPerAnim ThenBlack_012Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007442,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenBlack_012Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenBlack_012Handed_Anims
};

static sPerAnim ThenChinese_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3632301880,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenChinese_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenChinese_01_Anims
};

static sPerAnim ThenChinese_011Handed_Anims[21] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1636152277,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1315860674,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2746511266,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 156279705,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenChinese_011Handed = {
	/* .m_numAnims = */ 21,
	/* .m_anims = */ ThenChinese_011Handed_Anims
};

static sPerAnim ThenChinese_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1652929493,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenChinese_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenChinese_012Handed_Anims
};

static sPerAnim ThenChinese_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenChinese_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenChinese_02_Anims
};

static sPerAnim ThenChinese_021Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenChinese_021Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenChinese_021Handed_Anims
};

static sPerAnim ThenChinese_022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenChinese_022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenChinese_022Handed_Anims
};

static sPerAnim ThenColumbian_01_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder ThenColumbian_01 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenColumbian_01_Anims
};

static sPerAnim ThenColumbian_011Handed_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenColumbian_011Handed = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ ThenColumbian_011Handed_Anims
};

static sPerAnim ThenColumbian_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenColumbian_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenColumbian_012Handed_Anims
};

static sPerAnim ThenColumbian_02_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenColumbian_02 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenColumbian_02_Anims
};

static sPerAnim ThenColumbian_021Handed_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1315860674,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2746511266,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 156279705,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenColumbian_021Handed = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ ThenColumbian_021Handed_Anims
};

static sPerAnim ThenColumbian_022Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenColumbian_022Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenColumbian_022Handed_Anims
};

static sPerAnim ThenColumbian_03_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenColumbian_03 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenColumbian_03_Anims
};

static sPerAnim ThenColumbian_031Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenColumbian_031Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ ThenColumbian_031Handed_Anims
};

static sPerAnim ThenColumbian_032Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenColumbian_032Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenColumbian_032Handed_Anims
};

static sPerAnim ThenColumbian_04_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3960144189,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenColumbian_04 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenColumbian_04_Anims
};

static sPerAnim ThenColumbian_041Handed_Anims[11] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007186,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 479978701,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1654309922,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4274961288,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1425072831,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1406154501,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2278006177,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	}
};

static sPerFolder ThenColumbian_041Handed = {
	/* .m_numAnims = */ 11,
	/* .m_anims = */ ThenColumbian_041Handed_Anims
};

static sPerAnim ThenColumbian_042Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007442,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenColumbian_042Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenColumbian_042Handed_Anims
};

static sPerAnim ThenColumbian_05_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1081438544,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenColumbian_05 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenColumbian_05_Anims
};

static sPerAnim ThenColumbian_051Handed_Anims[17] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenColumbian_051Handed = {
	/* .m_numAnims = */ 17,
	/* .m_anims = */ ThenColumbian_051Handed_Anims
};

static sPerAnim ThenColumbian_052Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenColumbian_052Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenColumbian_052Handed_Anims
};

static sPerAnim ThenStreetPunk_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3960144189,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenStreetPunk_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenStreetPunk_01_Anims
};

static sPerAnim ThenStreetPunk_011Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007186,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenStreetPunk_011Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ ThenStreetPunk_011Handed_Anims
};

static sPerAnim ThenStreetPunk_012Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 581007442,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenStreetPunk_012Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenStreetPunk_012Handed_Anims
};

static sPerAnim ThenStreetPunk_02_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4141874513,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenStreetPunk_02 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenStreetPunk_02_Anims
};

static sPerAnim ThenStreetPunk_021Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 745894758,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	}
};

static sPerFolder ThenStreetPunk_021Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenStreetPunk_021Handed_Anims
};

static sPerAnim ThenStreetPunk_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 745895014,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenStreetPunk_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenStreetPunk_022Handed_Anims
};

static sPerAnim ThenStreetPunk_03_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 946889900,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3632301880,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenStreetPunk_03 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenStreetPunk_03_Anims
};

static sPerAnim ThenStreetPunk_031Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1636152277,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1845942977,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1994059743,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1975141413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2846993089,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenStreetPunk_031Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenStreetPunk_031Handed_Anims
};

static sPerAnim ThenStreetPunk_032Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1652929493,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1845943233,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenStreetPunk_032Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenStreetPunk_032Handed_Anims
};

static sPerAnim ThenStreetPunk_041Handed_Anims[16] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenStreetPunk_041Handed = {
	/* .m_numAnims = */ 16,
	/* .m_anims = */ ThenStreetPunk_041Handed_Anims
};

static sPerAnim ThenStreetPunk_042Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenStreetPunk_042Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenStreetPunk_042Handed_Anims
};

static sPerAnim ThenStreetPunk_05_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1388440751,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2054820577,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenStreetPunk_05 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenStreetPunk_05_Anims
};

static sPerAnim ThenStreetPunk_051Handed_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 386078477,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenStreetPunk_051Handed = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ ThenStreetPunk_051Handed_Anims
};

static sPerAnim ThenStreetPunk_052Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 386144013,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenStreetPunk_052Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenStreetPunk_052Handed_Anims
};

static sPerAnim ThenBiker_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenBiker_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenBiker_01_Anims
};

static sPerAnim ThenBiker_011Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenBiker_011Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenBiker_011Handed_Anims
};

static sPerAnim ThenBiker_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenBiker_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenBiker_012Handed_Anims
};

static sPerAnim ThenBiker_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1388440751,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenBiker_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenBiker_02_Anims
};

static sPerAnim ThenBiker_021Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenBiker_021Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenBiker_021Handed_Anims
};

static sPerAnim ThenBiker_022Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenBiker_022Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenBiker_022Handed_Anims
};

static sPerAnim ThenBiker_03_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3960144189,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3101418997,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenBiker_03 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenBiker_03_Anims
};

static sPerAnim ThenBiker_031Handed_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007186,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenBiker_031Handed = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ ThenBiker_031Handed_Anims
};

static sPerAnim ThenBiker_032Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007442,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenBiker_032Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenBiker_032Handed_Anims
};

static sPerAnim ThenSecurity_01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3101418997,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenSecurity_01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenSecurity_01_Anims
};

static sPerAnim ThenSecurity_011Handed_Anims[10] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1199520036,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3609966251,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2264618122,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	}
};

static sPerFolder ThenSecurity_011Handed = {
	/* .m_numAnims = */ 10,
	/* .m_anims = */ ThenSecurity_011Handed_Anims
};

static sPerAnim ThenSecurity_012Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3862336082,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenSecurity_012Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenSecurity_012Handed_Anims
};

static sPerAnim ThenSecurity_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1147959631,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1417243695,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenSecurity_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenSecurity_02_Anims
};

static sPerAnim ThenSecurity_021Handed_Anims[8] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1773077157,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3862336081,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1199520036,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	}
};

static sPerFolder ThenSecurity_021Handed = {
	/* .m_numAnims = */ 8,
	/* .m_anims = */ ThenSecurity_021Handed_Anims
};

static sPerAnim ThenSecurity_022Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1773077158,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenSecurity_022Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenSecurity_022Handed_Anims
};

static sPerAnim ThenSecurity_031Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1955961261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3386611853,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 796380292,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2264618122,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	}
};

static sPerFolder ThenSecurity_031Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenSecurity_031Handed_Anims
};

static sPerAnim ThenSecurity_032Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenSecurity_032Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenSecurity_032Handed_Anims
};

static sPerAnim ThenSecurity_04_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1130853203,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenSecurity_04 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenSecurity_04_Anims
};

static sPerAnim ThenSecurity_041Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3791340325,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 670704506,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3274578656,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenSecurity_041Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenSecurity_041Handed_Anims
};

static sPerAnim ThenSecurity_042Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenSecurity_042Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenSecurity_042Handed_Anims
};

static sPerAnim ThenSecurity_05_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3101418997,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenSecurity_05 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenSecurity_05_Anims
};

static sPerAnim ThenSecurity_052Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenSecurity_052Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenSecurity_052Handed_Anims
};

static sPerAnim ThenLiquor_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenLiquor_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenLiquor_01_Anims
};

static sPerAnim ThenLiquor_011Handed_Anims[10] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	}
};

static sPerFolder ThenLiquor_011Handed = {
	/* .m_numAnims = */ 10,
	/* .m_anims = */ ThenLiquor_011Handed_Anims
};

static sPerAnim ThenLiquor_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenLiquor_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenLiquor_012Handed_Anims
};

static sPerAnim ThenMercenary_01_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1147959631,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenMercenary_01 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenMercenary_01_Anims
};

static sPerAnim ThenMercenary_011Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	}
};

static sPerFolder ThenMercenary_011Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenMercenary_011Handed_Anims
};

static sPerAnim ThenMercenary_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenMercenary_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenMercenary_012Handed_Anims
};

static sPerAnim ThenMercenary_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4032001354,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenMercenary_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenMercenary_02_Anims
};

static sPerAnim ThenMercenary_021Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenMercenary_021Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenMercenary_021Handed_Anims
};

static sPerAnim ThenMercenary_022Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenMercenary_022Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenMercenary_022Handed_Anims
};

static sPerAnim ThenMercenary_03_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1388440751,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenMercenary_03 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenMercenary_03_Anims
};

static sPerAnim ThenMercenary_031Handed_Anims[11] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 479978701,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1654309922,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4274961288,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1425072831,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1406154501,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2278006177,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	}
};

static sPerFolder ThenMercenary_031Handed = {
	/* .m_numAnims = */ 11,
	/* .m_anims = */ ThenMercenary_031Handed_Anims
};

static sPerAnim ThenMercenary_032Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenMercenary_032Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenMercenary_032Handed_Anims
};

static sPerAnim ThenMercenary_04_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenMercenary_04 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenMercenary_04_Anims
};

static sPerAnim ThenMercenary_041Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenMercenary_041Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenMercenary_041Handed_Anims
};

static sPerAnim ThenMercenary_042Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenMercenary_042Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenMercenary_042Handed_Anims
};

static sPerAnim ThenMercenary_05_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenMercenary_05 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenMercenary_05_Anims
};

static sPerAnim ThenMercenary_051Handed_Anims[25] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1955961261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3386611853,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 796380292,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3080636131,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [14] = */ {
		/* .m_hashCode = */ 216319427,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1921055162,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1168228449,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1149310375,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2021161795,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2594157209,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2062874776,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1901761740,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 405648787,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1579980264,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 4200631374,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	}
};

static sPerFolder ThenMercenary_051Handed = {
	/* .m_numAnims = */ 25,
	/* .m_anims = */ ThenMercenary_051Handed_Anims
};

static sPerAnim ThenMercenary_052Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenMercenary_052Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenMercenary_052Handed_Anims
};

static sPerAnim ThenTrucker_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenTrucker = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenTrucker_Anims
};

static sPerAnim ThenTrucker1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenTrucker1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenTrucker1Handed_Anims
};

static sPerAnim ThenTrucker2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenTrucker2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenTrucker2Handed_Anims
};

static sPerAnim ThenBeatnik_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3960144189,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenBeatnik_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenBeatnik_01_Anims
};

static sPerAnim ThenBeatnik_011Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1845942977,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenBeatnik_011Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenBeatnik_011Handed_Anims
};

static sPerAnim ThenBeatnik_012Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1845943233,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenBeatnik_012Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenBeatnik_012Handed_Anims
};

static sPerAnim ThenBeatnik_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1014917192,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 946889900,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenBeatnik_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenBeatnik_02_Anims
};

static sPerAnim ThenBeatnik_021Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007186,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenBeatnik_021Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenBeatnik_021Handed_Anims
};

static sPerAnim ThenBeatnik_022Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 581007442,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenBeatnik_022Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenBeatnik_022Handed_Anims
};

static sPerAnim ThenHippy_021Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	}
};

static sPerFolder ThenHippy_021Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenHippy_021Handed_Anims
};

static sPerAnim ThenHippy_03_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4141874513,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder ThenHippy_03 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenHippy_03_Anims
};

static sPerAnim ThenHippy_031Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 745894758,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenHippy_031Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenHippy_031Handed_Anims
};

static sPerAnim ThenHippy_032Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 745895014,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder ThenHippy_032Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenHippy_032Handed_Anims
};

static sPerAnim ThenMiddleBlack_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenMiddleBlack_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenMiddleBlack_01_Anims
};

static sPerAnim ThenMiddleBlack_011Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenMiddleBlack_011Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenMiddleBlack_011Handed_Anims
};

static sPerAnim ThenMiddleBlack_012Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenMiddleBlack_012Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenMiddleBlack_012Handed_Anims
};

static sPerAnim ThenMiddleBlack_02_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenMiddleBlack_02 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenMiddleBlack_02_Anims
};

static sPerAnim ThenMiddleBlack_021Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenMiddleBlack_021Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenMiddleBlack_021Handed_Anims
};

static sPerAnim ThenMiddleBlack_022Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenMiddleBlack_022Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenMiddleBlack_022Handed_Anims
};

static sPerAnim ThenRichWhiteF_01_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1367131562,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenRichWhiteF_01 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenRichWhiteF_01_Anims
};

static sPerAnim ThenRichWhiteF_011Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenRichWhiteF_011Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenRichWhiteF_011Handed_Anims
};

static sPerAnim ThenRichWhiteF_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenRichWhiteF_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenRichWhiteF_012Handed_Anims
};

static sPerAnim ThenRichWhiteF_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1281852563,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2097618888,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4127452227,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenRichWhiteF_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenRichWhiteF_02_Anims
};

static sPerAnim ThenRichWhiteF_021Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 337196894,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 580941128,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	}
};

static sPerFolder ThenRichWhiteF_021Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenRichWhiteF_021Handed_Anims
};

static sPerAnim ThenRichWhiteF_022Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 580941384,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenRichWhiteF_022Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenRichWhiteF_022Handed_Anims
};

static sPerAnim ThenPimp_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenPimp_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenPimp_01_Anims
};

static sPerAnim ThenPimp_011Handed_Anims[13] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 479978701,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1654309922,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4274961288,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1425072831,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1406154501,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2278006177,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1315860674,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2746511266,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 156279705,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	}
};

static sPerFolder ThenPimp_011Handed = {
	/* .m_numAnims = */ 13,
	/* .m_anims = */ ThenPimp_011Handed_Anims
};

static sPerAnim ThenPimp_012Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1078210874,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPimp_012Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenPimp_012Handed_Anims
};

static sPerAnim ThenPimp_02_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1130853203,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2054820577,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3215652104,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4040956907,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2330793181,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenPimp_02 = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenPimp_02_Anims
};

static sPerAnim ThenPimp_021Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3080167856,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386078477,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3243401035,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenPimp_021Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ ThenPimp_021Handed_Anims
};

static sPerAnim ThenPimp_022Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386144013,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3243466571,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenPimp_022Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenPimp_022Handed_Anims
};

static sPerAnim ThenRichBlack_011Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenRichBlack_011Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenRichBlack_011Handed_Anims
};

static sPerAnim ThenRichBlack_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenRichBlack_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenRichBlack_012Handed_Anims
};

static sPerAnim ThenRichBlack_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1281852563,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1981417167,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2097618888,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenRichBlack_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenRichBlack_02_Anims
};

static sPerAnim ThenRichBlack_021Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3962518629,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 337196894,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	}
};

static sPerFolder ThenRichBlack_021Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenRichBlack_021Handed_Anims
};

static sPerAnim ThenRichBlack_022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3979295845,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 337196895,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenRichBlack_022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenRichBlack_022Handed_Anims
};

static sPerAnim ThenBusiness_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1147959631,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2054820577,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenBusiness_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenBusiness_01_Anims
};

static sPerAnim ThenBusiness_011Handed_Anims[17] = {
	/* [0] = */ {
		/* .m_hashCode = */ 386078477,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1955961261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3386611853,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 796380292,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenBusiness_011Handed = {
	/* .m_numAnims = */ 17,
	/* .m_anims = */ ThenBusiness_011Handed_Anims
};

static sPerAnim ThenBusiness_012Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 386144013,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenBusiness_012Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenBusiness_012Handed_Anims
};

static sPerAnim ThenBusiness_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1388440751,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenBusiness_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenBusiness_02_Anims
};

static sPerAnim ThenBusiness_021Handed_Anims[29] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 336214094,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1766864686,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3488377637,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2718773964,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2716698386,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3588550062,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4144702468,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3613420035,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3469084215,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1972971518,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3147302739,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1473052345,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 4145360137,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3614077704,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3469741884,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1973628931,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3147960408,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 1473644478,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 4128932972,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [24] = */ {
		/* .m_hashCode = */ 1008297153,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3628948263,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 4178838266,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3647555833,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3503285293,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenBusiness_021Handed = {
	/* .m_numAnims = */ 29,
	/* .m_anims = */ ThenBusiness_021Handed_Anims
};

static sPerAnim ThenBusiness_022Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenBusiness_022Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenBusiness_022Handed_Anims
};

static sPerAnim ThenFemalePed_011Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1994059743,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1975141413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2846993089,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenFemalePed_011Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenFemalePed_011Handed_Anims
};

static sPerAnim ThenFemalePed_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1367131562,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1981417167,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4127452227,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenFemalePed_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenFemalePed_02_Anims
};

static sPerAnim ThenFemalePed_021Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3962518629,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 580941128,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenFemalePed_021Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenFemalePed_021Handed_Anims
};

static sPerAnim ThenFemalePed_022Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3979295845,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 580941384,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenFemalePed_022Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenFemalePed_022Handed_Anims
};

static sPerAnim ThenFemalePed_03_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3101418997,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenFemalePed_03 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenFemalePed_03_Anims
};

static sPerAnim ThenFemalePed_031Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenFemalePed_031Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenFemalePed_031Handed_Anims
};

static sPerAnim ThenFemalePed_032Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenFemalePed_032Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenFemalePed_032Handed_Anims
};

static sPerAnim ThenFemalePed_04_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1281852563,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenFemalePed_04 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenFemalePed_04_Anims
};

static sPerAnim ThenFemalePed_041Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3791340325,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 670704506,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3274578656,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenFemalePed_041Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenFemalePed_041Handed_Anims
};

static sPerAnim ThenFemalePed_042Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenFemalePed_042Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenFemalePed_042Handed_Anims
};

static sPerAnim ThenPrisoner_01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1130853203,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2054820577,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenPrisoner_01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenPrisoner_01_Anims
};

static sPerAnim ThenPrisoner_011Handed_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386078477,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenPrisoner_011Handed = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ ThenPrisoner_011Handed_Anims
};

static sPerAnim ThenPrisoner_012Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 386144013,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenPrisoner_012Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenPrisoner_012Handed_Anims
};

static sPerAnim ThenPrisoner_021Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPrisoner_021Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenPrisoner_021Handed_Anims
};

static sPerAnim ThenPrisoner_022Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078210874,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPrisoner_022Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenPrisoner_022Handed_Anims
};

static sPerAnim ThenPrisoner_03_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1388440751,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2047938519,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 949597260,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder ThenPrisoner_03 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenPrisoner_03_Anims
};

static sPerAnim ThenPrisoner_031Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4029039981,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenPrisoner_031Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenPrisoner_031Handed_Anims
};

static sPerAnim ThenPrisoner_032Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPrisoner_032Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenPrisoner_032Handed_Anims
};

static sPerAnim ThenWorker_01_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenWorker_01 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenWorker_01_Anims
};

static sPerAnim ThenWorker_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1417243695,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenWorker_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenWorker_02_Anims
};

static sPerAnim ThenWorker_021Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1773077157,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenWorker_021Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenWorker_021Handed_Anims
};

static sPerAnim ThenWorker_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1773077158,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenWorker_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenWorker_022Handed_Anims
};

static sPerAnim ThenWorker_03_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenWorker_03 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenWorker_03_Anims
};

static sPerAnim ThenWorker_031Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenWorker_031Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenWorker_031Handed_Anims
};

static sPerAnim ThenWorker_032Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenWorker_032Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenWorker_032Handed_Anims
};

static sPerAnim ThenHooker_01_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1367131562,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenHooker_01 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenHooker_01_Anims
};

static sPerAnim ThenHooker_011Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenHooker_011Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenHooker_011Handed_Anims
};

static sPerAnim ThenHooker_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3892644813,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2097618888,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4127452227,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1281852563,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenHooker_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenHooker_02_Anims
};

static sPerAnim ThenHooker_021Handed_Anims[27] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4248543555,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 337196894,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 580941128,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3080636131,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 216319427,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1921055162,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1168228449,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1149310375,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2021161795,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2594157209,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2062874776,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1901761740,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 405648787,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1579980264,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 4200631374,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [25] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenHooker_021Handed = {
	/* .m_numAnims = */ 27,
	/* .m_anims = */ ThenHooker_021Handed_Anims
};

static sPerAnim ThenHooker_022Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4248543556,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 337196895,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 580941384,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenHooker_022Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenHooker_022Handed_Anims
};

static sPerAnim ThenHooker_03_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenHooker_03 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenHooker_03_Anims
};

static sPerAnim ThenHooker_031Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenHooker_031Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenHooker_031Handed_Anims
};

static sPerAnim ThenHooker_032Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenHooker_032Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenHooker_032Handed_Anims
};

static sPerAnim ThenPoorBlack_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenPoorBlack_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenPoorBlack_01_Anims
};

static sPerAnim ThenPoorBlack_011Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPoorBlack_011Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenPoorBlack_011Handed_Anims
};

static sPerAnim ThenPoorBlack_012Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenPoorBlack_012Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenPoorBlack_012Handed_Anims
};

static sPerAnim ThenPoorBlack_021Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPoorBlack_021Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenPoorBlack_021Handed_Anims
};

static sPerAnim ThenPoorBlack_022Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078210874,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenPoorBlack_022Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenPoorBlack_022Handed_Anims
};

static sPerAnim ThenPoorBlack_03_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3632301880,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenPoorBlack_03 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenPoorBlack_03_Anims
};

static sPerAnim ThenPoorBlack_031Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1636152277,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenPoorBlack_031Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ ThenPoorBlack_031Handed_Anims
};

static sPerAnim ThenPoorBlack_032Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1652929493,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenPoorBlack_032Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenPoorBlack_032Handed_Anims
};

static sPerAnim ThenPoorBlackF_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4127452227,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenPoorBlackF_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenPoorBlackF_01_Anims
};

static sPerAnim ThenPoorBlackF_011Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 580941128,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder ThenPoorBlackF_011Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenPoorBlackF_011Handed_Anims
};

static sPerAnim ThenPoorBlackF_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 580941384,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenPoorBlackF_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenPoorBlackF_012Handed_Anims
};

static sPerAnim ThenPoorBlackF_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2054820577,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1130853203,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 949597260,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder ThenPoorBlackF_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenPoorBlackF_02_Anims
};

static sPerAnim ThenPoorBlackF_021Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386078477,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1993341656,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1974423326,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2846275002,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPoorBlackF_021Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenPoorBlackF_021Handed_Anims
};

static sPerAnim ThenPoorBlackF_022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 386144013,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1078210874,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenPoorBlackF_022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenPoorBlackF_022Handed_Anims
};

static sPerAnim ThenRichWhite_01_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3017144574,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenRichWhite_01 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenRichWhite_01_Anims
};

static sPerAnim ThenRichWhite_011Handed_Anims[30] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 336214094,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1766864686,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3488377637,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2718773964,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2716698386,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3588550062,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4144702468,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3613420035,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3469084215,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1972971518,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3147302739,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1473052345,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 4145360137,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3614077704,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3469741884,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1973628931,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3147960408,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1473644478,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 4128932972,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [25] = */ {
		/* .m_hashCode = */ 1008297153,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3628948263,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 4178838266,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3647555833,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 3503285293,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenRichWhite_011Handed = {
	/* .m_numAnims = */ 30,
	/* .m_anims = */ ThenRichWhite_011Handed_Anims
};

static sPerAnim ThenRichWhite_012Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1994059999,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1975141669,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2846993345,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenRichWhite_012Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenRichWhite_012Handed_Anims
};

static sPerAnim ThenRichWhite_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4082334012,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2056066522,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4018425927,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder ThenRichWhite_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenRichWhite_02_Anims
};

static sPerAnim ThenRichWhite_021Handed_Anims[28] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 268642832,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 336214094,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1766864686,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3488377637,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2718773964,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2716698386,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3588550062,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4144702468,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3613420035,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3469084215,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1972971518,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3147302739,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1473052345,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 4145360137,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3614077704,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3469741884,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1973628931,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3147960408,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1473644478,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 4128932972,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1008297153,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3628948263,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 4178838266,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3647555833,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3503285293,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenRichWhite_021Handed = {
	/* .m_numAnims = */ 28,
	/* .m_anims = */ ThenRichWhite_021Handed_Anims
};

static sPerAnim ThenRichWhite_022Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 268708368,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenRichWhite_022Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenRichWhite_022Handed_Anims
};

static sPerAnim ThenChinese_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1981417167,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1981417167,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4127452227,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1367131562,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenChinese = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenChinese_Anims
};

static sPerAnim ThenChinese1Handed_Anims[8] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3962518629,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3962518629,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 580941128,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1822918822,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3253569414,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 663337853,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	}
};

static sPerFolder ThenChinese1Handed = {
	/* .m_numAnims = */ 8,
	/* .m_anims = */ ThenChinese1Handed_Anims
};

static sPerAnim ThenChinese2Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3979295845,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3979295845,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 580941384,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder ThenChinese2Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenChinese2Handed_Anims
};

static sPerAnim ThenChineseF_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1014917192,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 773600383,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder ThenChineseF = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ ThenChineseF_Anims
};

static sPerAnim ThenChineseF1Handed_Anims[23] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186122641,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1994059743,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1975141413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2846993089,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1315860674,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2746511266,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 156279705,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenChineseF1Handed = {
	/* .m_numAnims = */ 23,
	/* .m_anims = */ ThenChineseF1Handed_Anims
};

static sPerAnim ThenChineseF2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1186188177,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder ThenChineseF2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenChineseF2Handed_Anims
};

static sPerAnim ThenBusinessW_01_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1147959631,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2114459606,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4211336783,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [6] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenBusinessW_01 = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenBusinessW_01_Anims
};

static sPerAnim ThenBusinessW_011Handed_Anims[26] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4095561068,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 664825684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3775922703,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 911606255,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2633119206,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3260552427,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1315860674,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2746511266,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 156279705,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2651709907,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2120361938,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1976091398,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [24] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenBusinessW_011Handed = {
	/* .m_numAnims = */ 26,
	/* .m_anims = */ ThenBusinessW_011Handed_Anims
};

static sPerAnim ThenBusinessW_012Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4112338284,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664825940,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3792699919,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 928383471,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2649896422,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenBusinessW_012Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ ThenBusinessW_012Handed_Anims
};

static sPerAnim ThenBusinessW_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1014917192,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1981417167,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1981417167,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1662455247,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder ThenBusinessW_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenBusinessW_02_Anims
};

static sPerAnim ThenBusinessW_021Handed_Anims[30] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3962518629,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3962518629,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3961272684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1317248618,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 785966185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 624853149,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 336214094,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1766864686,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3488377637,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2718773964,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2716698386,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3588550062,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4144702468,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3613420035,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3469084215,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1972971518,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3147302739,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1473052345,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 4145360137,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3614077704,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3469741884,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1973628931,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3147960408,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1473644478,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 4128932972,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [25] = */ {
		/* .m_hashCode = */ 1008297153,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3628948263,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 4178838266,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3647555833,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 3503285293,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenBusinessW_021Handed = {
	/* .m_numAnims = */ 30,
	/* .m_anims = */ ThenBusinessW_021Handed_Anims
};

static sPerAnim ThenBusinessW_022Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3979295845,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3979295845,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3978049900,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2645599141,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenBusinessW_022Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenBusinessW_022Handed_Anims
};

static sPerAnim ThenJogger_01_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3017144574,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3917185066,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4227395912,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1648264093,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2473634176,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [5] = */ {
		/* .m_hashCode = */ 763470450,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder ThenJogger_01 = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenJogger_01_Anims
};

static sPerAnim ThenJogger_011Handed_Anims[18] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1692855776,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2156763328,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 664107597,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1955961261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3386611853,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 796380292,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2594814878,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2063466909,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1902419409,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 406306456,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1580637933,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4201289043,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2578321921,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3752718934,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2078403004,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2628292751,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2097010318,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1935897282,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder ThenJogger_011Handed = {
	/* .m_numAnims = */ 18,
	/* .m_anims = */ ThenJogger_011Handed_Anims
};

static sPerAnim ThenJogger_012Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2156763329,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 664107853,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1906217390,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3336867982,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 746636421,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1692921312,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder ThenJogger_012Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenJogger_012Handed_Anims
};

static sPerAnim ThenUpp_W05_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1367131562,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder ThenUpp_W05 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenUpp_W05_Anims
};

static sPerAnim ThenUpp_W051Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2645533605,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenUpp_W051Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenUpp_W051Handed_Anims
};

static sPerAnim ThenUpp_W052Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1078145338,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder ThenUpp_W052Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenUpp_W052Handed_Anims
};

static sPerAnim ThenSports_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3029185013,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4219700833,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [2] = */ {
		/* .m_hashCode = */ 419335000,
		/* .m_animtype = */ eAnimType_SteerReverse
	}
};

static sPerFolder ThenSports = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenSports_Anims
};

static sPerAnim ThenSportsFrontLeft_Anims[11] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1634702427,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3085718829,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3084767775,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3765340240,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1432851293,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3816196199,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4195593354,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2772002099,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2689361943,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3151097289,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3882322771,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenSportsFrontLeft = {
	/* .m_numAnims = */ 11,
	/* .m_anims = */ ThenSportsFrontLeft_Anims
};

static sPerAnim ThenSportsFrontRight_Anims[11] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2238418102,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [1] = */ {
		/* .m_hashCode = */ 36462092,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4087959564,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2220851509,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2104135338,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2355075128,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1590425763,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1329358074,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1648314613,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3151097289,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2103608380,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenSportsFrontRight = {
	/* .m_numAnims = */ 11,
	/* .m_anims = */ ThenSportsFrontRight_Anims
};

static sPerAnim ThenSports1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2873675254,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	}
};

static sPerFolder ThenSports1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenSports1Handed_Anims
};

static sPerAnim ThenSports1HandedFrontLeft_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1070640783,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1219649155,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 835792777,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1104622369,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenSports1HandedFrontLeft = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ ThenSports1HandedFrontLeft_Anims
};

static sPerAnim ThenSports1HandedFrontRight_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 241743507,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1624905720,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4028148380,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 266973317,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 367872149,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenSports1HandedFrontRight = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenSports1HandedFrontRight_Anims
};

static sPerAnim ThenTruck_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2880344953,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 401967438,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [2] = */ {
		/* .m_hashCode = */ 236061779,
		/* .m_animtype = */ eAnimType_SteerReverse
	}
};

static sPerFolder ThenTruck = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenTruck_Anims
};

static sPerAnim ThenTruckFrontLeft_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2034461009,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 291206492,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3820089885,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2217470139,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [4] = */ {
		/* .m_hashCode = */ 114979920,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [5] = */ {
		/* .m_hashCode = */ 323972443,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [6] = */ {
		/* .m_hashCode = */ 501054544,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3455540782,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4271565716,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2101890748,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3919527725,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3449442864,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2142623669,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [13] = */ {
		/* .m_hashCode = */ 165768531,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenTruckFrontLeft = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ ThenTruckFrontLeft_Anims
};

static sPerAnim ThenTruckFrontRight_Anims[13] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1416849084,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1820291412,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3271307814,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1022546119,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1618440278,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4001785184,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [6] = */ {
		/* .m_hashCode = */ 141050640,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2885003585,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1498993088,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2957591084,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2874950928,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2142623669,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4067911756,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenTruckFrontRight = {
	/* .m_numAnims = */ 13,
	/* .m_anims = */ ThenTruckFrontRight_Anims
};

static sPerAnim ThenTruck1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2896514709,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	}
};

static sPerFolder ThenTruck1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenTruck1Handed_Anims
};

static sPerAnim ThenTruck1HandedFrontLeft_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 960673830,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1059837943,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3611024891,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenTruck1HandedFrontLeft = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenTruck1HandedFrontLeft_Anims
};

static sPerAnim ThenTruck1HandedFrontRight_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1391074930,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 990506872,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1259336464,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenTruck1HandedFrontRight = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenTruck1HandedFrontRight_Anims
};

static sPerAnim ThenSportsBike_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1506397832,
		/* .m_animtype = */ eAnimType_LeanForwardSteerLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1438895765,
		/* .m_animtype = */ eAnimType_LeanForwardSteerFast
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1564721801,
		/* .m_animtype = */ eAnimType_LeanForwardSteerRight
	},
	/* [3] = */ {
		/* .m_hashCode = */ 810858630,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerLeft
	},
	/* [4] = */ {
		/* .m_hashCode = */ 710198658,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerFast
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2856892810,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerRight
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2364278482,
		/* .m_animtype = */ eAnimType_FootDownLeft
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2422667987,
		/* .m_animtype = */ eAnimType_FootDownRight
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4215040837,
		/* .m_animtype = */ eAnimType_FootDownLeftPose
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3771428162,
		/* .m_animtype = */ eAnimType_FootDownRightPose
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2350245325,
		/* .m_animtype = */ eAnimType_DisMountLeft
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2425346510,
		/* .m_animtype = */ eAnimType_DisMountRight
	},
	/* [12] = */ {
		/* .m_hashCode = */ 72057952,
		/* .m_animtype = */ eAnimType_MountLeft
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2118092132,
		/* .m_animtype = */ eAnimType_MountRight
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3568787247,
		/* .m_animtype = */ eAnimType_SteerSlowReverse
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1216136340,
		/* .m_animtype = */ eAnimType_SteerSlowReverseSteer
	},
	/* [16] = */ {
		/* .m_hashCode = */ 273843287,
		/* .m_animtype = */ eAnimType_SteerSlow
	},
	/* [17] = */ {
		/* .m_hashCode = */ 55543884,
		/* .m_animtype = */ eAnimType_SteerFast
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2984058619,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [19] = */ {
		/* .m_hashCode = */ 55541600,
		/* .m_animtype = */ eAnimType_ShuntRear
	}
};

static sPerFolder ThenSportsBike = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ ThenSportsBike_Anims
};

static sPerAnim ThenSportsBike1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 344601185,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3314723266,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3413887123,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1668859032,
		/* .m_animtype = */ eAnimType_AimMed
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1670106775,
		/* .m_animtype = */ eAnimType_AimLow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1013410080,
		/* .m_animtype = */ eAnimType_Reload
	}
};

static sPerFolder ThenSportsBike1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenSportsBike1Handed_Anims
};

static sPerAnim ThenGenericVehicle_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1616406968,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 905304709,
		/* .m_animtype = */ eAnimType_HitLeft
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2951338889,
		/* .m_animtype = */ eAnimType_HitRight
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2666914538,
		/* .m_animtype = */ eAnimType_HitCentre
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2806922788,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3301524251,
		/* .m_animtype = */ eAnimType_SteerReverse
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3469786556,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1738319244,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1072842779,
		/* .m_animtype = */ eAnimType_BikeLeftPullup
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1106025858,
		/* .m_animtype = */ eAnimType_BikeLeftPreMount
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1072841762,
		/* .m_animtype = */ eAnimType_BikeLeftPushup
	},
	/* [11] = */ {
		/* .m_hashCode = */ 588463253,
		/* .m_animtype = */ eAnimType_BikeRightPullup
	},
	/* [12] = */ {
		/* .m_hashCode = */ 493396887,
		/* .m_animtype = */ eAnimType_BikeRightPreMount
	},
	/* [13] = */ {
		/* .m_hashCode = */ 588202901,
		/* .m_animtype = */ eAnimType_BikeRightPushup
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1579509934,
		/* .m_animtype = */ eAnimType_BikeDie
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1039281919,
		/* .m_animtype = */ eAnimType_BikeHijackLeft
	},
	/* [16] = */ {
		/* .m_hashCode = */ 838021753,
		/* .m_animtype = */ eAnimType_BikeHijackRight
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3144632344,
		/* .m_animtype = */ eAnimType_BikeBailLeft
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3219733529,
		/* .m_animtype = */ eAnimType_BikeBailRight
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3265088534,
		/* .m_animtype = */ eAnimType_FlappingHair
	}
};

static sPerFolder ThenGenericVehicle = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ ThenGenericVehicle_Anims
};

static sPerAnim ThenGenericVehicleFrontLeft_Anims[24] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4113449350,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 221924382,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1672941040,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1847393258,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1964833766,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1671989986,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3719146385,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2352562195,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3634999170,
		/* .m_animtype = */ eAnimType_BailLoop
	},
	/* [9] = */ {
		/* .m_hashCode = */ 20073248,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1689236834,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2403418154,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2837651162,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1286636555,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [14] = */ {
		/* .m_hashCode = */ 289098778,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2208084332,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [16] = */ {
		/* .m_hashCode = */ 4281219722,
		/* .m_animtype = */ eAnimType_Escape
	},
	/* [17] = */ {
		/* .m_hashCode = */ 4203784592,
		/* .m_animtype = */ eAnimType_DieSlump
	},
	/* [18] = */ {
		/* .m_hashCode = */ 4195593354,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [19] = */ {
		/* .m_hashCode = */ 4271287960,
		/* .m_animtype = */ eAnimType_Arrested
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1359224310,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1276584154,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [22] = */ {
		/* .m_hashCode = */ 1738319244,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2469544726,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenGenericVehicleFrontLeft = {
	/* .m_numAnims = */ 24,
	/* .m_anims = */ ThenGenericVehicleFrontLeft_Anims
};

static sPerAnim ThenGenericVehicleFrontRight_Anims[23] = {
	/* [0] = */ {
		/* .m_hashCode = */ 623619169,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 825640057,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2935428815,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 333779162,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 333778145,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2675181775,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2761275209,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 808073720,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2694424644,
		/* .m_animtype = */ eAnimType_BailLoop
	},
	/* [9] = */ {
		/* .m_hashCode = */ 691357293,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2795473104,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 942297339,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [12] = */ {
		/* .m_hashCode = */ 436731925,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2809016760,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [14] = */ {
		/* .m_hashCode = */ 842416253,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2476446447,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [16] = */ {
		/* .m_hashCode = */ 623161451,
		/* .m_animtype = */ eAnimType_Escape
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2274604646,
		/* .m_animtype = */ eAnimType_DieSlump
	},
	/* [18] = */ {
		/* .m_hashCode = */ 177647718,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [19] = */ {
		/* .m_hashCode = */ 4211547325,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [20] = */ {
		/* .m_hashCode = */ 235536568,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1738319244,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [22] = */ {
		/* .m_hashCode = */ 690830591,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenGenericVehicleFrontRight = {
	/* .m_numAnims = */ 23,
	/* .m_anims = */ ThenGenericVehicleFrontRight_Anims
};

static sPerAnim ThenGenericVehicleRearLeft_Anims[19] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4113449350,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 221924382,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1672941040,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1847393258,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1964833766,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1671989986,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3719146385,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 20073248,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1689236834,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2403418154,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2837651162,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1286636555,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [12] = */ {
		/* .m_hashCode = */ 289098778,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2208084332,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [14] = */ {
		/* .m_hashCode = */ 787296122,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2588156139,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2118071278,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1738319244,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3129363985,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenGenericVehicleRearLeft = {
	/* .m_numAnims = */ 19,
	/* .m_anims = */ ThenGenericVehicleRearLeft_Anims
};

static sPerAnim ThenGenericVehicleRearRight_Anims[19] = {
	/* [0] = */ {
		/* .m_hashCode = */ 623619169,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 825640057,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2935428815,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 333779162,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 333778145,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2675181775,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2761275209,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 691357293,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2795473104,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 942297339,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [10] = */ {
		/* .m_hashCode = */ 436731925,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2809016760,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [12] = */ {
		/* .m_hashCode = */ 842416253,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2476446447,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [14] = */ {
		/* .m_hashCode = */ 184398462,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1642996714,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1543579342,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1738319244,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2736539914,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenGenericVehicleRearRight = {
	/* .m_numAnims = */ 19,
	/* .m_anims = */ ThenGenericVehicleRearRight_Anims
};

static sPerAnim ThenGenericVehicle1Handed_Anims[10] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3335964760,
		/* .m_animtype = */ eAnimType_ChangeWeaponLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3352969804,
		/* .m_animtype = */ eAnimType_ChangeWeaponRight
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1460897209,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3152859734,
		/* .m_animtype = */ eAnimType_DriverReloadLeft
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1344039987,
		/* .m_animtype = */ eAnimType_PassengerReloadLeft
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1142780077,
		/* .m_animtype = */ eAnimType_PassengerReloadRight
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3735231451,
		/* .m_animtype = */ eAnimType_ShootLeftRecoil
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1192459409,
		/* .m_animtype = */ eAnimType_ShootLeftRecoilRapid
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3436249930,
		/* .m_animtype = */ eAnimType_ShootRightRecoil
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1009957299,
		/* .m_animtype = */ eAnimType_ShootRightRecoilRapid
	}
};

static sPerFolder ThenGenericVehicle1Handed = {
	/* .m_numAnims = */ 10,
	/* .m_anims = */ ThenGenericVehicle1Handed_Anims
};

static sPerAnim ThenGenericVehicle1HandedFrontLeft_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3952830034,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1357764787,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4101838406,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3718047564,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3986877412,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenGenericVehicle1HandedFrontLeft = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenGenericVehicle1HandedFrontLeft_Anims
};

static sPerAnim ThenGenericVehicle1HandedFrontRight_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3123932758,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 212193211,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2632147551,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3149162568,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3250061400,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenGenericVehicle1HandedFrontRight = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenGenericVehicle1HandedFrontRight_Anims
};

static sPerAnim ThenGenericVehicle1HandedRearLeft_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3952830034,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1357764787,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3487930880,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3587094993,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1843314645,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenGenericVehicle1HandedRearLeft = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenGenericVehicle1HandedRearLeft_Anims
};

static sPerAnim ThenGenericVehicle1HandedRearRight_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3123932758,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 212193211,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3901554764,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3517763922,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3786593770,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenGenericVehicle1HandedRearRight = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ ThenGenericVehicle1HandedRearRight_Anims
};

static sPerAnim ThenFwd_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 657439086,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 486811061,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2550734034,
		/* .m_animtype = */ eAnimType_SteerReverse
	}
};

static sPerFolder ThenFwd = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenFwd_Anims
};

static sPerAnim ThenFwdFrontLeft_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4245128963,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 152182555,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2262036849,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2001789809,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2087817963,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [5] = */ {
		/* .m_hashCode = */ 17899791,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [6] = */ {
		/* .m_hashCode = */ 268839837,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4075084727,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2135559258,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2352562195,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3799157512,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3554932575,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3873889114,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1802210677,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [14] = */ {
		/* .m_hashCode = */ 17373089,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenFwdFrontLeft = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ ThenFwdFrontLeft_Anims
};

static sPerAnim ThenFwdFrontRight_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4201800243,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 84572735,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3336360124,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1137627309,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1685932722,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [5] = */ {
		/* .m_hashCode = */ 67923511,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4179033158,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3620083240,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1039645109,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1702258456,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3605184009,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3653679388,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1802210677,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [13] = */ {
		/* .m_hashCode = */ 4227989559,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder ThenFwdFrontRight = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ ThenFwdFrontRight_Anims
};

static sPerAnim ThenFwd1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3796613733,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	}
};

static sPerFolder ThenFwd1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ ThenFwd1Handed_Anims
};

static sPerAnim ThenFwd1HandedFrontLeft_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1289504514,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1806519787,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1907484155,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenFwd1HandedFrontLeft = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenFwd1HandedFrontLeft_Anims
};

static sPerAnim ThenFwd1HandedFrontRight_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2988990634,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2200848841,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2277923279,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder ThenFwd1HandedFrontRight = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ ThenFwd1HandedFrontRight_Anims
};

static sPerAnim ThenMotocross_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 704872011,
		/* .m_animtype = */ eAnimType_MountLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 779973196,
		/* .m_animtype = */ eAnimType_MountRight
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2542487724,
		/* .m_animtype = */ eAnimType_DisMountLeft
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2559558304,
		/* .m_animtype = */ eAnimType_DisMountRight
	},
	/* [4] = */ {
		/* .m_hashCode = */ 554665291,
		/* .m_animtype = */ eAnimType_SteerSlow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 369263183,
		/* .m_animtype = */ eAnimType_SteerFast
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3316650213,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [7] = */ {
		/* .m_hashCode = */ 704807494,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1381563541,
		/* .m_animtype = */ eAnimType_LeanForwardSteerLeft
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1599403669,
		/* .m_animtype = */ eAnimType_LeanForwardSteerFast
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1398568585,
		/* .m_animtype = */ eAnimType_LeanForwardSteerRight
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1345292159,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerLeft
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1277790092,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerFast
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1420393344,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerRight
	},
	/* [14] = */ {
		/* .m_hashCode = */ 4191414822,
		/* .m_animtype = */ eAnimType_SteerSlowReverse
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1581756299,
		/* .m_animtype = */ eAnimType_SteerSlowReverseSteer
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2626363341,
		/* .m_animtype = */ eAnimType_FootDownLeft
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2643433921,
		/* .m_animtype = */ eAnimType_FootDownRight
	},
	/* [18] = */ {
		/* .m_hashCode = */ 268070706,
		/* .m_animtype = */ eAnimType_FootDownLeftPose
	},
	/* [19] = */ {
		/* .m_hashCode = */ 216006196,
		/* .m_animtype = */ eAnimType_FootDownRightPose
	}
};

static sPerFolder ThenMotocross = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ ThenMotocross_Anims
};

static sPerAnim ThenMotocross1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 722714105,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2361705840,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1573564047,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1650633611,
		/* .m_animtype = */ eAnimType_AimMed
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1633861269,
		/* .m_animtype = */ eAnimType_AimLow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1013410080,
		/* .m_animtype = */ eAnimType_Reload
	}
};

static sPerFolder ThenMotocross1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenMotocross1Handed_Anims
};

static sPerAnim ThenChopper_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 320475074,
		/* .m_animtype = */ eAnimType_MountLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 119214908,
		/* .m_animtype = */ eAnimType_MountRight
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3715857482,
		/* .m_animtype = */ eAnimType_DisMountLeft
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1466924366,
		/* .m_animtype = */ eAnimType_DisMountRight
	},
	/* [4] = */ {
		/* .m_hashCode = */ 437913294,
		/* .m_animtype = */ eAnimType_SteerSlow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 387906497,
		/* .m_animtype = */ eAnimType_SteerFast
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2780080751,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [7] = */ {
		/* .m_hashCode = */ 387256257,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2439264023,
		/* .m_animtype = */ eAnimType_LeanForwardSteerLeft
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2338604051,
		/* .m_animtype = */ eAnimType_LeanForwardSteerFast
	},
	/* [10] = */ {
		/* .m_hashCode = */ 190330907,
		/* .m_animtype = */ eAnimType_LeanForwardSteerRight
	},
	/* [11] = */ {
		/* .m_hashCode = */ 474887662,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerLeft
	},
	/* [12] = */ {
		/* .m_hashCode = */ 475738600,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerFast
	},
	/* [13] = */ {
		/* .m_hashCode = */ 273627496,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerRight
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2146819730,
		/* .m_animtype = */ eAnimType_SteerSlowReverse
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1146766086,
		/* .m_animtype = */ eAnimType_SteerSlowReverseSteer
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3030155594,
		/* .m_animtype = */ eAnimType_FootDownLeft
	},
	/* [17] = */ {
		/* .m_hashCode = */ 781222478,
		/* .m_animtype = */ eAnimType_FootDownRight
	},
	/* [18] = */ {
		/* .m_hashCode = */ 67237049,
		/* .m_animtype = */ eAnimType_FootDownLeftPose
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2466509214,
		/* .m_animtype = */ eAnimType_FootDownRightPose
	}
};

static sPerFolder ThenChopper = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ ThenChopper_Anims
};

static sPerAnim ThenChopper1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1388843218,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1514107267,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1130250889,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1079658273,
		/* .m_animtype = */ eAnimType_AimMed
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1399080481,
		/* .m_animtype = */ eAnimType_AimLow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1013410080,
		/* .m_animtype = */ eAnimType_Reload
	}
};

static sPerFolder ThenChopper1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ ThenChopper1Handed_Anims
};

static sPerAnim NowGenericAddict_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1615758237,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4243327703,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4193454788,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4243327703,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder NowGenericAddict = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericAddict_Anims
};

static sPerAnim NowGenericAddict1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 287481933,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 287481933,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4263487309,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2305745357,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1805760648,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3480076578,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowGenericAddict1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowGenericAddict1Handed_Anims
};

static sPerAnim NowGenericAddict2Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 287481934,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 287481934,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4263487310,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2305745358,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1805760649,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3480076579,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowGenericAddict2Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowGenericAddict2Handed_Anims
};

static sPerAnim NowGenericAsthmatic_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2864504798,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowGenericAsthmatic = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericAsthmatic_Anims
};

static sPerAnim NowGenericAsthmatic1Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericAsthmatic1Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericAsthmatic1Handed_Anims
};

static sPerAnim NowGenericAsthmatic2Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericAsthmatic2Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericAsthmatic2Handed_Anims
};

static sPerAnim NowGenericBallsy_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1650427557,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowGenericBallsy = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericBallsy_Anims
};

static sPerAnim NowGenericBallsy1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414677,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1840429968,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745898,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericBallsy1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericBallsy1Handed_Anims
};

static sPerAnim NowGenericBallsy2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericBallsy2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericBallsy2Handed_Anims
};

static sPerAnim NowGenericBitch_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1062564202,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2045841393,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1954943237,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder NowGenericBitch = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericBitch_Anims
};

static sPerAnim NowGenericBitch1Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4010165639,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 169681693,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder NowGenericBitch1Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericBitch1Handed_Anims
};

static sPerAnim NowGenericBitch2Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4026942855,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 186458909,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder NowGenericBitch2Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericBitch2Handed_Anims
};

static sPerAnim NowGenericBouncer_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1532742610,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowGenericBouncer = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericBouncer_Anims
};

static sPerAnim NowGenericCop_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4143537499,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3033052379,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2608891124,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2526319244,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2491455479,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2549736961,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2308175866,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder NowGenericCop = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowGenericCop_Anims
};

static sPerAnim NowGenericCop1Handed_Anims[38] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [4] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 375976489,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [25] = */ {
		/* .m_hashCode = */ 1896756536,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [26] = */ {
		/* .m_hashCode = */ 1687927941,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2812942123,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [28] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [29] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [30] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [32] = */ {
		/* .m_hashCode = */ 3390442764,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [33] = */ {
		/* .m_hashCode = */ 2829854755,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [34] = */ {
		/* .m_hashCode = */ 3340570105,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [35] = */ {
		/* .m_hashCode = */ 4157234245,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [36] = */ {
		/* .m_hashCode = */ 2588773610,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [37] = */ {
		/* .m_hashCode = */ 1187648378,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	}
};

static sPerFolder NowGenericCop1Handed = {
	/* .m_numAnims = */ 38,
	/* .m_anims = */ NowGenericCop1Handed_Anims
};

static sPerAnim NowGenericCop2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3390443020,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2829855011,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3340570361,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4157234501,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowGenericCop2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowGenericCop2Handed_Anims
};

static sPerAnim NowGenericCoward_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowGenericCoward = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericCoward_Anims
};

static sPerAnim NowGenericCoward1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericCoward1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericCoward1Handed_Anims
};

static sPerAnim NowGenericCoward2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericCoward2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericCoward2Handed_Anims
};

static sPerAnim NowGenericFat_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3908853087,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2256771067,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2374206712,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowGenericFat = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericFat_Anims
};

static sPerAnim NowGenericFat1Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3155758352,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3105885693,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericFat1Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericFat1Handed_Anims
};

static sPerAnim NowGenericFat2Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3155758608,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3105885949,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericFat2Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericFat2Handed_Anims
};

static sPerAnim NowGenericCharacter_Anims[66] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1017493098,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay1
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1034270314,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay2
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1051047530,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay3
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1067824746,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay4
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1084601962,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay5
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1101379178,
		/* .m_animtype = */ eAnimType_AudioIdleOverlay6
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3327559002,
		/* .m_animtype = */ eAnimType_Bind
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2177393457,
		/* .m_animtype = */ eAnimType_BindOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 951840471,
		/* .m_animtype = */ eAnimType_Arrested
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2713839051,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [10] = */ {
		/* .m_hashCode = */ 711427787,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4165051290,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2631719481,
		/* .m_animtype = */ eAnimType_CrouchTurn
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2529746230,
		/* .m_animtype = */ eAnimType_CrouchWalk
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3361376850,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1587783356,
		/* .m_animtype = */ eAnimType_DashScaredOverlay1
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1587783357,
		/* .m_animtype = */ eAnimType_DashScaredOverlay2
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1587783358,
		/* .m_animtype = */ eAnimType_DashScaredOverlay3
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1882544656,
		/* .m_animtype = */ eAnimType_Idle1Overlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1899321872,
		/* .m_animtype = */ eAnimType_Idle2Overlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1916099088,
		/* .m_animtype = */ eAnimType_Idle3Overlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1932876304,
		/* .m_animtype = */ eAnimType_Idle4Overlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 1949653520,
		/* .m_animtype = */ eAnimType_Idle5Overlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1966430736,
		/* .m_animtype = */ eAnimType_Idle6Overlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 1983207952,
		/* .m_animtype = */ eAnimType_Idle7Overlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 1999985168,
		/* .m_animtype = */ eAnimType_Idle8Overlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 2016762384,
		/* .m_animtype = */ eAnimType_Idle9Overlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2545238833,
		/* .m_animtype = */ eAnimType_DieOneStart
	},
	/* [28] = */ {
		/* .m_hashCode = */ 2696561467,
		/* .m_animtype = */ eAnimType_DieTwoStart
	},
	/* [29] = */ {
		/* .m_hashCode = */ 4145889856,
		/* .m_animtype = */ eAnimType_DieThreeStart
	},
	/* [30] = */ {
		/* .m_hashCode = */ 2885640240,
		/* .m_animtype = */ eAnimType_DieFourStart
	},
	/* [31] = */ {
		/* .m_hashCode = */ 2784973617,
		/* .m_animtype = */ eAnimType_DieFiveStart
	},
	/* [32] = */ {
		/* .m_hashCode = */ 2461614916,
		/* .m_animtype = */ eAnimType_DieSixStart
	},
	/* [33] = */ {
		/* .m_hashCode = */ 2595209663,
		/* .m_animtype = */ eAnimType_DieOneEnd
	},
	/* [34] = */ {
		/* .m_hashCode = */ 2746532297,
		/* .m_animtype = */ eAnimType_DieTwoEnd
	},
	/* [35] = */ {
		/* .m_hashCode = */ 1974158650,
		/* .m_animtype = */ eAnimType_DieThreeEnd
	},
	/* [36] = */ {
		/* .m_hashCode = */ 2776493619,
		/* .m_animtype = */ eAnimType_DieFourEnd
	},
	/* [37] = */ {
		/* .m_hashCode = */ 2675826996,
		/* .m_animtype = */ eAnimType_DieFiveEnd
	},
	/* [38] = */ {
		/* .m_hashCode = */ 2511585746,
		/* .m_animtype = */ eAnimType_DieSixEnd
	},
	/* [39] = */ {
		/* .m_hashCode = */ 1146389707,
		/* .m_animtype = */ eAnimType_Tumble
	},
	/* [40] = */ {
		/* .m_hashCode = */ 2881309235,
		/* .m_animtype = */ eAnimType_TumbleRight
	},
	/* [41] = */ {
		/* .m_hashCode = */ 3606218086,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [42] = */ {
		/* .m_hashCode = */ 996178021,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [43] = */ {
		/* .m_hashCode = */ 3680338770,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [44] = */ {
		/* .m_hashCode = */ 202919234,
		/* .m_animtype = */ eAnimType_HitByCarStart1
	},
	/* [45] = */ {
		/* .m_hashCode = */ 202919235,
		/* .m_animtype = */ eAnimType_HitByCarStart2
	},
	/* [46] = */ {
		/* .m_hashCode = */ 2326155275,
		/* .m_animtype = */ eAnimType_HitByCarEnd
	},
	/* [47] = */ {
		/* .m_hashCode = */ 994544470,
		/* .m_animtype = */ eAnimType_GetUp
	},
	/* [48] = */ {
		/* .m_hashCode = */ 2796219544,
		/* .m_animtype = */ eAnimType_GetUpBack
	},
	/* [49] = */ {
		/* .m_hashCode = */ 4184659074,
		/* .m_animtype = */ eAnimType_OutOfTheWayRight
	},
	/* [50] = */ {
		/* .m_hashCode = */ 728552578,
		/* .m_animtype = */ eAnimType_OutOfTheWayRight2
	},
	/* [51] = */ {
		/* .m_hashCode = */ 4126335105,
		/* .m_animtype = */ eAnimType_OutOfTheWayLeft
	},
	/* [52] = */ {
		/* .m_hashCode = */ 4112834689,
		/* .m_animtype = */ eAnimType_OutOfTheWayLeft2
	},
	/* [53] = */ {
		/* .m_hashCode = */ 1214953495,
		/* .m_animtype = */ eAnimType_ReceiveMeleeAttack
	},
	/* [54] = */ {
		/* .m_hashCode = */ 366210013,
		/* .m_animtype = */ eAnimType_PushAway
	},
	/* [55] = */ {
		/* .m_hashCode = */ 2597440323,
		/* .m_animtype = */ eAnimType_PushedAway
	},
	/* [56] = */ {
		/* .m_hashCode = */ 2527592392,
		/* .m_animtype = */ eAnimType_HitCentre
	},
	/* [57] = */ {
		/* .m_hashCode = */ 826212288,
		/* .m_animtype = */ eAnimType_HitLeft
	},
	/* [58] = */ {
		/* .m_hashCode = */ 901313473,
		/* .m_animtype = */ eAnimType_HitRight
	},
	/* [59] = */ {
		/* .m_hashCode = */ 415165627,
		/* .m_animtype = */ eAnimType_LandHigh
	},
	/* [60] = */ {
		/* .m_hashCode = */ 475462849,
		/* .m_animtype = */ eAnimType_LandLow
	},
	/* [61] = */ {
		/* .m_hashCode = */ 962039392,
		/* .m_animtype = */ eAnimType_Cower
	},
	/* [62] = */ {
		/* .m_hashCode = */ 3651324312,
		/* .m_animtype = */ eAnimType_LeftTurnAdditive
	},
	/* [63] = */ {
		/* .m_hashCode = */ 2259075171,
		/* .m_animtype = */ eAnimType_RightTurnAdditive
	},
	/* [64] = */ {
		/* .m_hashCode = */ 2546688762,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [65] = */ {
		/* .m_hashCode = */ 776048841,
		/* .m_animtype = */ eAnimType_DryOff
	}
};

static sPerFolder NowGenericCharacter = {
	/* .m_numAnims = */ 66,
	/* .m_anims = */ NowGenericCharacter_Anims
};

static sPerAnim NowGenericCharacter1Handed_Anims[54] = {
	/* [0] = */ {
		/* .m_hashCode = */ 915342650,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3521774889,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2040422624,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 15422317,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1536267900,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1500553170,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3883112784,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1668916434,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4051476048,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1758463953,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1649317332,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1485105647,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1535010685,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2931203762,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 340972201,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3864260246,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 441078834,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3099567026,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 509335465,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 4032623510,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 609442098,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1739611159,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2611462835,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3079967924,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 489736363,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 2659436868,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 985120938,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 1003728252,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 842615216,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 1451630793,
		/* .m_animtype = */ eAnimType_ReloadPistol
	},
	/* [30] = */ {
		/* .m_hashCode = */ 3799827807,
		/* .m_animtype = */ eAnimType_ReloadUzi
	},
	/* [31] = */ {
		/* .m_hashCode = */ 4290640763,
		/* .m_animtype = */ eAnimType_ReloadGrenadeLauncher
	},
	/* [32] = */ {
		/* .m_hashCode = */ 4260315256,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [33] = */ {
		/* .m_hashCode = */ 2952137807,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [34] = */ {
		/* .m_hashCode = */ 932232046,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [35] = */ {
		/* .m_hashCode = */ 1474311580,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [36] = */ {
		/* .m_hashCode = */ 1651645120,
		/* .m_animtype = */ eAnimType_CrouchReload
	},
	/* [37] = */ {
		/* .m_hashCode = */ 3494938911,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [38] = */ {
		/* .m_hashCode = */ 2695620252,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [39] = */ {
		/* .m_hashCode = */ 578008553,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [40] = */ {
		/* .m_hashCode = */ 640680969,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [41] = */ {
		/* .m_hashCode = */ 2362193920,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [42] = */ {
		/* .m_hashCode = */ 1366473192,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [43] = */ {
		/* .m_hashCode = */ 1820956542,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [44] = */ {
		/* .m_hashCode = */ 1365227247,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [45] = */ {
		/* .m_hashCode = */ 944512993,
		/* .m_animtype = */ eAnimType_Idle1Overlay
	},
	/* [46] = */ {
		/* .m_hashCode = */ 944578529,
		/* .m_animtype = */ eAnimType_Idle2Overlay
	},
	/* [47] = */ {
		/* .m_hashCode = */ 944644065,
		/* .m_animtype = */ eAnimType_Idle3Overlay
	},
	/* [48] = */ {
		/* .m_hashCode = */ 944709601,
		/* .m_animtype = */ eAnimType_Idle4Overlay
	},
	/* [49] = */ {
		/* .m_hashCode = */ 944775137,
		/* .m_animtype = */ eAnimType_Idle5Overlay
	},
	/* [50] = */ {
		/* .m_hashCode = */ 944840673,
		/* .m_animtype = */ eAnimType_Idle6Overlay
	},
	/* [51] = */ {
		/* .m_hashCode = */ 944906209,
		/* .m_animtype = */ eAnimType_Idle7Overlay
	},
	/* [52] = */ {
		/* .m_hashCode = */ 944971745,
		/* .m_animtype = */ eAnimType_Idle8Overlay
	},
	/* [53] = */ {
		/* .m_hashCode = */ 945037281,
		/* .m_animtype = */ eAnimType_Idle9Overlay
	}
};

static sPerFolder NowGenericCharacter1Handed = {
	/* .m_numAnims = */ 54,
	/* .m_anims = */ NowGenericCharacter1Handed_Anims
};

static sPerAnim NowGenericCharacter2Handed_Anims[63] = {
	/* [0] = */ {
		/* .m_hashCode = */ 932119866,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3538552105,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 657458185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2378971136,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2057199840,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 32199533,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4277092472,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1553045116,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1517330386,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3899890000,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1685693650,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4068253264,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1775241169,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1666094548,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1501882863,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1551787901,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1333376193,
		/* .m_animtype = */ eAnimType_ReloadRifle
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1475356868,
		/* .m_animtype = */ eAnimType_ReloadShotgun
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1717418974,
		/* .m_animtype = */ eAnimType_CockShotgun
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1290742206,
		/* .m_animtype = */ eAnimType_ReloadMinigun
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2968915023,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [21] = */ {
		/* .m_hashCode = */ 949009262,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3511716127,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2712397468,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 1491088796,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [25] = */ {
		/* .m_hashCode = */ 1668422336,
		/* .m_animtype = */ eAnimType_CrouchReload
	},
	/* [26] = */ {
		/* .m_hashCode = */ 2712397468,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2947980978,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3881037462,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 3116344242,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [30] = */ {
		/* .m_hashCode = */ 4049400726,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 1756388375,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [32] = */ {
		/* .m_hashCode = */ 3096745140,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [33] = */ {
		/* .m_hashCode = */ 2676214084,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [34] = */ {
		/* .m_hashCode = */ 1020505468,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [35] = */ {
		/* .m_hashCode = */ 357749417,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [36] = */ {
		/* .m_hashCode = */ 457856050,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [37] = */ {
		/* .m_hashCode = */ 526112681,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [38] = */ {
		/* .m_hashCode = */ 626219314,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [39] = */ {
		/* .m_hashCode = */ 2628240051,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [40] = */ {
		/* .m_hashCode = */ 506513579,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [41] = */ {
		/* .m_hashCode = */ 1001898154,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [42] = */ {
		/* .m_hashCode = */ 859392432,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [43] = */ {
		/* .m_hashCode = */ 594785769,
		/* .m_animtype = */ eAnimType_MeleeAttack
	},
	/* [44] = */ {
		/* .m_hashCode = */ 1383250408,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [45] = */ {
		/* .m_hashCode = */ 1837733758,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [46] = */ {
		/* .m_hashCode = */ 1382004463,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [47] = */ {
		/* .m_hashCode = */ 3544620298,
		/* .m_animtype = */ eAnimType_CrouchCockShotgun
	},
	/* [48] = */ {
		/* .m_hashCode = */ 1076661917,
		/* .m_animtype = */ eAnimType_CrouchReloadShotgun
	},
	/* [49] = */ {
		/* .m_hashCode = */ 1784200411,
		/* .m_animtype = */ eAnimType_DrawMinigun
	},
	/* [50] = */ {
		/* .m_hashCode = */ 3405382629,
		/* .m_animtype = */ eAnimType_HolsterMinigun
	},
	/* [51] = */ {
		/* .m_hashCode = */ 1734126054,
		/* .m_animtype = */ eAnimType_HoldMinigun
	},
	/* [52] = */ {
		/* .m_hashCode = */ 1353077,
		/* .m_animtype = */ eAnimType_Arrested
	},
	/* [53] = */ {
		/* .m_hashCode = */ 961290209,
		/* .m_animtype = */ eAnimType_Idle1Overlay
	},
	/* [54] = */ {
		/* .m_hashCode = */ 961355745,
		/* .m_animtype = */ eAnimType_Idle2Overlay
	},
	/* [55] = */ {
		/* .m_hashCode = */ 961421281,
		/* .m_animtype = */ eAnimType_Idle3Overlay
	},
	/* [56] = */ {
		/* .m_hashCode = */ 961486817,
		/* .m_animtype = */ eAnimType_Idle4Overlay
	},
	/* [57] = */ {
		/* .m_hashCode = */ 961552353,
		/* .m_animtype = */ eAnimType_Idle5Overlay
	},
	/* [58] = */ {
		/* .m_hashCode = */ 961617889,
		/* .m_animtype = */ eAnimType_Idle6Overlay
	},
	/* [59] = */ {
		/* .m_hashCode = */ 961683425,
		/* .m_animtype = */ eAnimType_Idle7Overlay
	},
	/* [60] = */ {
		/* .m_hashCode = */ 961748961,
		/* .m_animtype = */ eAnimType_Idle8Overlay
	},
	/* [61] = */ {
		/* .m_hashCode = */ 961814497,
		/* .m_animtype = */ eAnimType_Idle9Overlay
	},
	/* [62] = */ {
		/* .m_hashCode = */ 3876048457,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterMinigun
	}
};

static sPerFolder NowGenericCharacter2Handed = {
	/* .m_numAnims = */ 63,
	/* .m_anims = */ NowGenericCharacter2Handed_Anims
};

static sPerAnim NowGenericGirlie_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1448773291,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4026469842,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowGenericGirlie = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericGirlie_Anims
};

static sPerAnim NowGenericGirlie1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4096502363,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericGirlie1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericGirlie1Handed_Anims
};

static sPerAnim NowGenericGirlie2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4096502364,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericGirlie2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericGirlie2Handed_Anims
};

static sPerAnim NowGenericHatted_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowGenericHatted = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericHatted_Anims
};

static sPerAnim NowGenericHatted1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericHatted1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericHatted1Handed_Anims
};

static sPerAnim NowGenericHatted2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericHatted2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericHatted2Handed_Anims
};

static sPerAnim NowGenericLady_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4098197582,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2070684147,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2071930092,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowGenericLady = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericLady_Anims
};

static sPerAnim NowGenericLady1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1383444846,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 691049377,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 852162413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 301283618,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 418719263,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowGenericLady1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowGenericLady1Handed_Anims
};

static sPerAnim NowGenericLady2Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301349154,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 418784799,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowGenericLady2Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericLady2Handed_Anims
};

static sPerAnim NowGenericLongHaired_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1480686154,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowGenericLongHaired = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericLongHaired_Anims
};

static sPerAnim NowGenericLongHaired1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519616,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericLongHaired1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericLongHaired1Handed_Anims
};

static sPerAnim NowGenericLongHaired2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519617,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericLongHaired2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericLongHaired2Handed_Anims
};

static sPerAnim NowGenericMilitary1Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowGenericMilitary1Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericMilitary1Handed_Anims
};

static sPerAnim NowGenericMilitary2Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowGenericMilitary2Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericMilitary2Handed_Anims
};

static sPerAnim NowGenericOriental_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowGenericOriental = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericOriental_Anims
};

static sPerAnim NowGenericPimp_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4232675159,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2206407669,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowGenericPimp = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericPimp_Anims
};

static sPerAnim NowGenericPimp1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1517922423,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 825526954,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 986639990,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 435761195,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericPimp1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericPimp1Handed_Anims
};

static sPerAnim NowGenericPimp2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 435826731,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericPimp2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericPimp2Handed_Anims
};

static sPerAnim NowGenericSlob_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowGenericSlob = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericSlob_Anims
};

static sPerAnim NowGenericThug_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4216157791,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowGenericThug = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericThug_Anims
};

static sPerAnim NowGenericThug1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericThug1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowGenericThug1Handed_Anims
};

static sPerAnim NowGenericThug2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	}
};

static sPerFolder NowGenericThug2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowGenericThug2Handed_Anims
};

static sPerAnim NowGenericHipHop_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1633772201,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4261407203,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowGenericHipHop = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowGenericHipHop_Anims
};

static sPerAnim NowGenericHipHop1Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495897,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericHipHop1Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericHipHop1Handed_Anims
};

static sPerAnim NowGenericHipHop2Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495898,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowGenericHipHop2Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowGenericHipHop2Handed_Anims
};

static sPerAnim NowSlink_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1099067464,
		/* .m_animtype = */ eAnimType_DieSpecificStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3205526338,
		/* .m_animtype = */ eAnimType_DieSpecificEnd
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder NowSlink = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowSlink_Anims
};

static sPerAnim NowSlink1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder NowSlink1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowSlink1Handed_Anims
};

static sPerAnim NowSlink2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder NowSlink2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowSlink2Handed_Anims
};

static sPerAnim NowCorrigan_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4216157791,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder NowCorrigan = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCorrigan_Anims
};

static sPerAnim NowCorrigan1Handed_Anims[18] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowCorrigan1Handed = {
	/* .m_numAnims = */ 18,
	/* .m_anims = */ NowCorrigan1Handed_Anims
};

static sPerAnim NowCorrigan2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowCorrigan2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowCorrigan2Handed_Anims
};

static sPerAnim NowBishop_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1316450474,
		/* .m_animtype = */ eAnimType_DieSpecificStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3699010088,
		/* .m_animtype = */ eAnimType_DieSpecificEnd
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowBishop = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowBishop_Anims
};

static sPerAnim NowBishop1Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowBishop1Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBishop1Handed_Anims
};

static sPerAnim NowBishop2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowBishop2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBishop2Handed_Anims
};

static sPerAnim NowCandy_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1064858941,
		/* .m_animtype = */ eAnimType_DieSpecificStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3171317815,
		/* .m_animtype = */ eAnimType_DieSpecificEnd
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowCandy = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowCandy_Anims
};

static sPerAnim NowCandy1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandy1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowCandy1Handed_Anims
};

static sPerAnim NowCandy2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandy2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowCandy2Handed_Anims
};

static sPerAnim NowRay1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowRay1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowRay1Handed_Anims
};

static sPerAnim NowRay2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowRay2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowRay2Handed_Anims
};

static sPerAnim NowTheMexican_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3082799903,
		/* .m_animtype = */ eAnimType_DieSpecificStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1170392477,
		/* .m_animtype = */ eAnimType_DieSpecificEnd
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	}
};

static sPerFolder NowTheMexican = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowTheMexican_Anims
};

static sPerAnim NowTheMexican1Handed_Anims[8] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowTheMexican1Handed = {
	/* .m_numAnims = */ 8,
	/* .m_anims = */ NowTheMexican1Handed_Anims
};

static sPerAnim NowTheMexican2Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowTheMexican2Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowTheMexican2Handed_Anims
};

static sPerAnim NowUpperWhite_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowUpperWhite_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowUpperWhite_01_Anims
};

static sPerAnim NowUpperWhite_011Handed_Anims[28] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowUpperWhite_011Handed = {
	/* .m_numAnims = */ 28,
	/* .m_anims = */ NowUpperWhite_011Handed_Anims
};

static sPerAnim NowUpperWhite_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowUpperWhite_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowUpperWhite_012Handed_Anims
};

static sPerAnim NowUpperWhite_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1480686154,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowUpperWhite_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowUpperWhite_02_Anims
};

static sPerAnim NowUpperWhite_021Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1836519616,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowUpperWhite_021Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowUpperWhite_021Handed_Anims
};

static sPerAnim NowUpperWhite_022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1836519617,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowUpperWhite_022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowUpperWhite_022Handed_Anims
};

static sPerAnim NowLowerWhite_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4165051290,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowLowerWhite_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowLowerWhite_01_Anims
};

static sPerAnim NowLowerWhite_011Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2695620252,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowLowerWhite_011Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowLowerWhite_011Handed_Anims
};

static sPerAnim NowLowerWhite_012Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2712397468,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowLowerWhite_012Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowLowerWhite_012Handed_Anims
};

static sPerAnim NowLowerWhite_02_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2071930092,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowLowerWhite_02 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowLowerWhite_02_Anims
};

static sPerAnim NowLowerWhite_021Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301283618,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowLowerWhite_021Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowLowerWhite_021Handed_Anims
};

static sPerAnim NowLowerWhite_022Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301349154,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder NowLowerWhite_022Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowLowerWhite_022Handed_Anims
};

static sPerAnim NowBlack_01_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3033052379,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2549736961,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2308175866,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder NowBlack_01 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowBlack_01_Anims
};

static sPerAnim NowBlack_011Handed_Anims[30] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4157234245,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowBlack_011Handed = {
	/* .m_numAnims = */ 30,
	/* .m_anims = */ NowBlack_011Handed_Anims
};

static sPerAnim NowBlack_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4157234501,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBlack_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBlack_012Handed_Anims
};

static sPerAnim NowBiker_01_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowBiker_01 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowBiker_01_Anims
};

static sPerAnim NowBiker_011Handed_Anims[25] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowBiker_011Handed = {
	/* .m_numAnims = */ 25,
	/* .m_anims = */ NowBiker_011Handed_Anims
};

static sPerAnim NowBiker_012Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowBiker_012Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowBiker_012Handed_Anims
};

static sPerAnim NowBiker_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4216157791,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2549736961,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2308175866,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3033052379,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowBiker_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowBiker_02_Anims
};

static sPerAnim NowBiker_021Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4157234245,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBiker_021Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowBiker_021Handed_Anims
};

static sPerAnim NowBiker_022Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4157234501,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBiker_022Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowBiker_022Handed_Anims
};

static sPerAnim NowCandysGang_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowCandysGang_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCandysGang_01_Anims
};

static sPerAnim NowCandysGang_011Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowCandysGang_011Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ NowCandysGang_011Handed_Anims
};

static sPerAnim NowCandysGang_012Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandysGang_012Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowCandysGang_012Handed_Anims
};

static sPerAnim NowCandysGang_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowCandysGang_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCandysGang_02_Anims
};

static sPerAnim NowCandysGang_021Handed_Anims[13] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowCandysGang_021Handed = {
	/* .m_numAnims = */ 13,
	/* .m_anims = */ NowCandysGang_021Handed_Anims
};

static sPerAnim NowCandysGang_022Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowCandysGang_022Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowCandysGang_022Handed_Anims
};

static sPerAnim NowCandysGang_031Handed_Anims[16] = {
	/* [0] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowCandysGang_031Handed = {
	/* .m_numAnims = */ 16,
	/* .m_anims = */ NowCandysGang_031Handed_Anims
};

static sPerAnim NowCandysGang_032Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowCandysGang_032Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowCandysGang_032Handed_Anims
};

static sPerAnim NowCandysGang_04_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowCandysGang_04 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowCandysGang_04_Anims
};

static sPerAnim NowCandysGang_041Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1517922423,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 825526954,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 986639990,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandysGang_041Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowCandysGang_041Handed_Anims
};

static sPerAnim NowCandysGang_042Handed_Anims[9] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 806257261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 306272552,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1980588738,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3574502354,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3832101141,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 828163740,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3617576439,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandysGang_042Handed = {
	/* .m_numAnims = */ 9,
	/* .m_anims = */ NowCandysGang_042Handed_Anims
};

static sPerAnim NowCandysGang_05_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4216157791,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2374206712,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowCandysGang_05 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowCandysGang_05_Anims
};

static sPerAnim NowCandysGang_051Handed_Anims[19] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3105885693,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [14] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowCandysGang_051Handed = {
	/* .m_numAnims = */ 19,
	/* .m_anims = */ NowCandysGang_051Handed_Anims
};

static sPerAnim NowCandysGang_052Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3105885949,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowCandysGang_052Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowCandysGang_052Handed_Anims
};

static sPerAnim NowMiddleBlack_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowMiddleBlack_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowMiddleBlack_02_Anims
};

static sPerAnim NowMiddleBlack_021Handed_Anims[28] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowMiddleBlack_021Handed = {
	/* .m_numAnims = */ 28,
	/* .m_anims = */ NowMiddleBlack_021Handed_Anims
};

static sPerAnim NowMiddleBlack_022Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowMiddleBlack_022Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowMiddleBlack_022Handed_Anims
};

static sPerAnim NowPimp_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1633772201,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4261407203,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowPimp_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowPimp_01_Anims
};

static sPerAnim NowPimp_011Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495897,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowPimp_011Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowPimp_011Handed_Anims
};

static sPerAnim NowPimp_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495898,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3538552105,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 657458185,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2378971136,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowPimp_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowPimp_012Handed_Anims
};

static sPerAnim NowPimp_021Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowPimp_021Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowPimp_021Handed_Anims
};

static sPerAnim NowPimp_022Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowPimp_022Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowPimp_022Handed_Anims
};

static sPerAnim NowBusiness_01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1480686154,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowBusiness_01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBusiness_01_Anims
};

static sPerAnim NowBusiness_011Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519616,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340414677,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3514745898,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1840429968,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowBusiness_011Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowBusiness_011Handed_Anims
};

static sPerAnim NowBusiness_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519617,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBusiness_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowBusiness_012Handed_Anims
};

static sPerAnim NowBusiness_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3680338770,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowBusiness_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowBusiness_02_Anims
};

static sPerAnim NowBusiness_021Handed_Anims[31] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1366473192,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [17] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [29] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [30] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowBusiness_021Handed = {
	/* .m_numAnims = */ 31,
	/* .m_anims = */ NowBusiness_021Handed_Anims
};

static sPerAnim NowBusiness_022Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1383250408,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowBusiness_022Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowBusiness_022Handed_Anims
};

static sPerAnim NowWorker_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowWorker_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowWorker_01_Anims
};

static sPerAnim NowWorker_011Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1383444846,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 691049377,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 852162413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowWorker_011Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowWorker_011Handed_Anims
};

static sPerAnim NowWorker_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowWorker_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowWorker_012Handed_Anims
};

static sPerAnim NowWorker_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2549736961,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2308175866,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3033052379,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowWorker_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowWorker_02_Anims
};

static sPerAnim NowWorker_021Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4157234245,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowWorker_021Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowWorker_021Handed_Anims
};

static sPerAnim NowWorker_022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4157234501,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowWorker_022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowWorker_022Handed_Anims
};

static sPerAnim NowHooker_01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4098197582,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2045841393,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2070684147,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowHooker_01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowHooker_01_Anims
};

static sPerAnim NowHooker_011Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4010165639,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 418719263,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowHooker_011Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowHooker_011Handed_Anims
};

static sPerAnim NowHooker_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4026942855,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 418784799,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowHooker_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowHooker_012Handed_Anims
};

static sPerAnim NowHooker_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2045841393,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4026469842,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowHooker_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowHooker_02_Anims
};

static sPerAnim NowHooker_021Handed_Anims[30] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4010165639,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4096502363,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340414677,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3514745898,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1840429968,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowHooker_021Handed = {
	/* .m_numAnims = */ 30,
	/* .m_anims = */ NowHooker_021Handed_Anims
};

static sPerAnim NowHooker_022Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4026942855,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4096502364,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowHooker_022Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowHooker_022Handed_Anims
};

static sPerAnim NowPoorBlack_011Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowPoorBlack_011Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowPoorBlack_011Handed_Anims
};

static sPerAnim NowChinese_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowChinese = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowChinese_Anims
};

static sPerAnim NowChinese1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowChinese1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowChinese1Handed_Anims
};

static sPerAnim NowChinese2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowChinese2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowChinese2Handed_Anims
};

static sPerAnim NowChineseF_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1448773291,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowChineseF = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowChineseF_Anims
};

static sPerAnim NowTheDriver_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2743905142,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2793520854,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2694032227,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [6] = */ {
		/* .m_hashCode = */ 133047356,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowTheDriver = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowTheDriver_Anims
};

static sPerAnim NowTheDriver1Handed_Anims[38] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3574502353,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3832101140,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 828163739,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3617576438,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 806257260,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3064474612,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3114445186,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3404876019,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3295729398,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1008052298,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3603220434,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3099738604,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2780776684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 4238805833,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2583162753,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3386023225,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 431412694,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 2564489903,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 2422049717,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [30] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [32] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [33] = */ {
		/* .m_hashCode = */ 4257809365,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [34] = */ {
		/* .m_hashCode = */ 2136082893,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [35] = */ {
		/* .m_hashCode = */ 1980588737,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [36] = */ {
		/* .m_hashCode = */ 306272551,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [37] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowTheDriver1Handed = {
	/* .m_numAnims = */ 38,
	/* .m_anims = */ NowTheDriver1Handed_Anims
};

static sPerAnim NowTheDriver2Handed_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3574502354,
		/* .m_animtype = */ eAnimType_ChangeOfStanceDrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3832101141,
		/* .m_animtype = */ eAnimType_ChangeOfStanceHolsterGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 828163740,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3617576439,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 806257261,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1008052299,
		/* .m_animtype = */ eAnimType_ShootSingleShot
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3603220435,
		/* .m_animtype = */ eAnimType_ShootRapid
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2780776685,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3099738605,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1980588738,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 306272552,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowTheDriver2Handed = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ NowTheDriver2Handed_Anims
};

static sPerAnim NowMariaCortez_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2071930092,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowMariaCortez = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowMariaCortez_Anims
};

static sPerAnim NowMariaCortez1Handed_Anims[30] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301283618,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3064474612,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4238805833,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2564489903,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3114445186,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2583162753,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2422049717,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [19] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3404876019,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3386023225,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 4257809365,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3295729398,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [28] = */ {
		/* .m_hashCode = */ 431412694,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 2136082893,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowMariaCortez1Handed = {
	/* .m_numAnims = */ 30,
	/* .m_anims = */ NowMariaCortez1Handed_Anims
};

static sPerAnim NowMariaCortez2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301349154,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowMariaCortez2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowMariaCortez2Handed_Anims
};

static sPerAnim NowCop011Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowCop011Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCop011Handed_Anims
};

static sPerAnim NowCop012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowCop012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCop012Handed_Anims
};

static sPerAnim NowCop022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowCop022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCop022Handed_Anims
};

static sPerAnim NowCop031Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414677,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1840429968,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745898,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowCop031Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCop031Handed_Anims
};

static sPerAnim NowCop032Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowCop032Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCop032Handed_Anims
};

static sPerAnim NowSwat1Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowSwat1Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowSwat1Handed_Anims
};

static sPerAnim NowSwat2Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowSwat2Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowSwat2Handed_Anims
};

static sPerAnim NowUpperWhite_03_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowUpperWhite_03 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowUpperWhite_03_Anims
};

static sPerAnim NowUpperWhite_031Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowUpperWhite_031Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowUpperWhite_031Handed_Anims
};

static sPerAnim NowUpperWhite_032Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowUpperWhite_032Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowUpperWhite_032Handed_Anims
};

static sPerAnim NowBlack_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1480686154,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1480686154,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowBlack_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBlack_02_Anims
};

static sPerAnim NowBlack_021Handed_Anims[16] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519616,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1836519616,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowBlack_021Handed = {
	/* .m_numAnims = */ 16,
	/* .m_anims = */ NowBlack_021Handed_Anims
};

static sPerAnim NowBlack_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519617,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1836519617,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBlack_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBlack_022Handed_Anims
};

static sPerAnim NowHispanic_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2694032227,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowHispanic_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowHispanic_01_Anims
};

static sPerAnim NowHispanic_011Handed_Anims[12] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2780776684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowHispanic_011Handed = {
	/* .m_numAnims = */ 12,
	/* .m_anims = */ NowHispanic_011Handed_Anims
};

static sPerAnim NowHispanic_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2780776685,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowHispanic_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowHispanic_012Handed_Anims
};

static sPerAnim NowHispanic_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1650427557,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2206407669,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowHispanic_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowHispanic_02_Anims
};

static sPerAnim NowHispanic_021Handed_Anims[9] = {
	/* [0] = */ {
		/* .m_hashCode = */ 435761195,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	}
};

static sPerFolder NowHispanic_021Handed = {
	/* .m_numAnims = */ 9,
	/* .m_anims = */ NowHispanic_021Handed_Anims
};

static sPerAnim NowHispanic_022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 435826731,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowHispanic_022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowHispanic_022Handed_Anims
};

static sPerAnim NowStreetGang_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1650427557,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowStreetGang_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowStreetGang_01_Anims
};

static sPerAnim NowStreetGang_011Handed_Anims[29] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414677,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1840429968,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745898,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowStreetGang_011Handed = {
	/* .m_numAnims = */ 29,
	/* .m_anims = */ NowStreetGang_011Handed_Anims
};

static sPerAnim NowStreetGang_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowStreetGang_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowStreetGang_012Handed_Anims
};

static sPerAnim NowStreetGang_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1633772201,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4261407203,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowStreetGang_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowStreetGang_02_Anims
};

static sPerAnim NowStreetGang_021Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495897,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowStreetGang_021Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowStreetGang_021Handed_Anims
};

static sPerAnim NowStreetGang_022Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495898,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowStreetGang_022Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowStreetGang_022Handed_Anims
};

static sPerAnim NowStreetGang_03_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2549736961,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2308175866,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3033052379,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowStreetGang_03 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowStreetGang_03_Anims
};

static sPerAnim NowStreetGang_031Handed_Anims[12] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4157234245,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3521774889,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2362193920,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 640680969,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	}
};

static sPerFolder NowStreetGang_031Handed = {
	/* .m_numAnims = */ 12,
	/* .m_anims = */ NowStreetGang_031Handed_Anims
};

static sPerAnim NowStreetGang_032Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4157234501,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder NowStreetGang_032Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowStreetGang_032Handed_Anims
};

static sPerAnim NowStreetGang_04_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowStreetGang_04 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowStreetGang_04_Anims
};

static sPerAnim NowStreetGang_041Handed_Anims[17] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowStreetGang_041Handed = {
	/* .m_numAnims = */ 17,
	/* .m_anims = */ NowStreetGang_041Handed_Anims
};

static sPerAnim NowStreetGang_042Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowStreetGang_042Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowStreetGang_042Handed_Anims
};

static sPerAnim NowStreetGang_05_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2070684147,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2793520854,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowStreetGang_05 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowStreetGang_05_Anims
};

static sPerAnim NowStreetGang_051Handed_Anims[8] = {
	/* [0] = */ {
		/* .m_hashCode = */ 418719263,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowStreetGang_051Handed = {
	/* .m_numAnims = */ 8,
	/* .m_anims = */ NowStreetGang_051Handed_Anims
};

static sPerAnim NowStreetGang_052Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 418784799,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowStreetGang_052Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowStreetGang_052Handed_Anims
};

static sPerAnim NowCandysRivals_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2793520854,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowCandysRivals_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCandysRivals_01_Anims
};

static sPerAnim NowCandysRivals_011Handed_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowCandysRivals_011Handed = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ NowCandysRivals_011Handed_Anims
};

static sPerAnim NowCandysRivals_012Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandysRivals_012Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowCandysRivals_012Handed_Anims
};

static sPerAnim NowCandysRivals_02_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowCandysRivals_02 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowCandysRivals_02_Anims
};

static sPerAnim NowCandysRivals_021Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowCandysRivals_021Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCandysRivals_021Handed_Anims
};

static sPerAnim NowCandysRivals_022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowCandysRivals_022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowCandysRivals_022Handed_Anims
};

static sPerAnim NowCandysRivals_03_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2793520854,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowCandysRivals_03 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowCandysRivals_03_Anims
};

static sPerAnim NowCandysRivals_031Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandysRivals_031Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowCandysRivals_031Handed_Anims
};

static sPerAnim NowCandysRivals_032Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowCandysRivals_032Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowCandysRivals_032Handed_Anims
};

static sPerAnim NowCandysRivals_04_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4216157791,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2491455479,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2526319244,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2608891124,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowCandysRivals_04 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowCandysRivals_04_Anims
};

static sPerAnim NowCandysRivals_041Handed_Anims[18] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3390442764,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2829854755,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3340570105,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1187648378,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2588773610,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3064474612,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4238805833,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2564489903,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3295729398,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 431412694,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2136082893,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	}
};

static sPerFolder NowCandysRivals_041Handed = {
	/* .m_numAnims = */ 18,
	/* .m_anims = */ NowCandysRivals_041Handed_Anims
};

static sPerAnim NowCandysRivals_042Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3390443020,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2829855011,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3340570361,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowCandysRivals_042Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowCandysRivals_042Handed_Anims
};

static sPerAnim NowBikerGang_01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2491455479,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2526319244,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2608891124,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1532742610,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3033052379,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowBikerGang_01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBikerGang_01_Anims
};

static sPerAnim NowBikerGang_011Handed_Anims[19] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3390442764,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2829854755,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3340570105,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1187648378,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2588773610,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4157234245,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [14] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowBikerGang_011Handed = {
	/* .m_numAnims = */ 19,
	/* .m_anims = */ NowBikerGang_011Handed_Anims
};

static sPerAnim NowBikerGang_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3390443020,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2829855011,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3340570361,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4157234501,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBikerGang_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBikerGang_012Handed_Anims
};

static sPerAnim NowBikerGang_02_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1650427557,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowBikerGang_02 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowBikerGang_02_Anims
};

static sPerAnim NowBikerGang_021Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowBikerGang_021Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowBikerGang_021Handed_Anims
};

static sPerAnim NowBikerGang_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowBikerGang_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBikerGang_022Handed_Anims
};

static sPerAnim NowBikerGang_03_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4216157791,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2793520854,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowBikerGang_03 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowBikerGang_03_Anims
};

static sPerAnim NowBikerGang_031Handed_Anims[10] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowBikerGang_031Handed = {
	/* .m_numAnims = */ 10,
	/* .m_anims = */ NowBikerGang_031Handed_Anims
};

static sPerAnim NowBikerGang_032Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBikerGang_032Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowBikerGang_032Handed_Anims
};

static sPerAnim NowPoorWhiteF_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3908853087,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2374206712,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowPoorWhiteF = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowPoorWhiteF_Anims
};

static sPerAnim NowPoorWhiteF1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3105885693,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowPoorWhiteF1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowPoorWhiteF1Handed_Anims
};

static sPerAnim NowPoorWhiteF2Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3105885949,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowPoorWhiteF2Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowPoorWhiteF2Handed_Anims
};

static sPerAnim NowMiddleWhite_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1480686154,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowMiddleWhite = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowMiddleWhite_Anims
};

static sPerAnim NowMiddleWhite1Handed_Anims[29] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519616,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowMiddleWhite1Handed = {
	/* .m_numAnims = */ 29,
	/* .m_anims = */ NowMiddleWhite1Handed_Anims
};

static sPerAnim NowMiddleWhite2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1836519617,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowMiddleWhite2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowMiddleWhite2Handed_Anims
};

static sPerAnim NowMiddleWhiteF_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4026469842,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowMiddleWhiteF = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowMiddleWhiteF_Anims
};

static sPerAnim NowMiddleWhiteF1Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4096502363,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowMiddleWhiteF1Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowMiddleWhiteF1Handed_Anims
};

static sPerAnim NowMiddleWhiteF2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4096502364,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowMiddleWhiteF2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowMiddleWhiteF2Handed_Anims
};

static sPerAnim NowStreetGang01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4261407203,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowStreetGang01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowStreetGang01_Anims
};

static sPerAnim NowStreetGang011Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1517922423,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 825526954,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 986639990,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 305495897,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2588773610,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	}
};

static sPerFolder NowStreetGang011Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ NowStreetGang011Handed_Anims
};

static sPerAnim NowStreetGang012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 305495898,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowStreetGang012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowStreetGang012Handed_Anims
};

static sPerAnim NowStreetGang02_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowStreetGang02 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowStreetGang02_Anims
};

static sPerAnim NowStreetGang021Handed_Anims[8] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowStreetGang021Handed = {
	/* .m_numAnims = */ 8,
	/* .m_anims = */ NowStreetGang021Handed_Anims
};

static sPerAnim NowStreetGang022Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowStreetGang022Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowStreetGang022Handed_Anims
};

static sPerAnim NowTourist_01_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowTourist_01 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowTourist_01_Anims
};

static sPerAnim NowTourist_011Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowTourist_011Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowTourist_011Handed_Anims
};

static sPerAnim NowTourist_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowTourist_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowTourist_012Handed_Anims
};

static sPerAnim NowTourist_02_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1448773291,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2071930092,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2071930092,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4026469842,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowTourist_02 = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowTourist_02_Anims
};

static sPerAnim NowTourist_021Handed_Anims[9] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301283618,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 301283618,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4096502363,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2588773610,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1383444846,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [6] = */ {
		/* .m_hashCode = */ 691049377,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 852162413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowTourist_021Handed = {
	/* .m_numAnims = */ 9,
	/* .m_anims = */ NowTourist_021Handed_Anims
};

static sPerAnim NowTourist_022Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301349154,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 301349154,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4096502364,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowTourist_022Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowTourist_022Handed_Anims
};

static sPerAnim NowJogger_01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2864504798,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3606218086,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowJogger_01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowJogger_01_Anims
};

static sPerAnim NowJogger_011Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1820956542,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1383444846,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 852162413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 691049377,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowJogger_011Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowJogger_011Handed_Anims
};

static sPerAnim NowJogger_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1837733758,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowJogger_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowJogger_012Handed_Anims
};

static sPerAnim NowJogger_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2864504798,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowJogger_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowJogger_02_Anims
};

static sPerAnim NowJogger_021Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowJogger_021Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowJogger_021Handed_Anims
};

static sPerAnim NowJogger_022Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowJogger_022Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowJogger_022Handed_Anims
};

static sPerAnim NowRichWhite_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4232675159,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowRichWhite = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowRichWhite_Anims
};

static sPerAnim NowRichWhite1Handed_Anims[17] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1517922423,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 986639990,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 825526954,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowRichWhite1Handed = {
	/* .m_numAnims = */ 17,
	/* .m_anims = */ NowRichWhite1Handed_Anims
};

static sPerAnim NowRichWhite2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowRichWhite2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowRichWhite2Handed_Anims
};

static sPerAnim NowRichWhiteF_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowRichWhiteF = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowRichWhiteF_Anims
};

static sPerAnim NowRichWhiteF1Handed_Anims[24] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowRichWhiteF1Handed = {
	/* .m_numAnims = */ 24,
	/* .m_anims = */ NowRichWhiteF1Handed_Anims
};

static sPerAnim NowHomeless_01_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4243327703,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowHomeless_01 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowHomeless_01_Anims
};

static sPerAnim NowHomeless_011Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 287481933,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowHomeless_011Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowHomeless_011Handed_Anims
};

static sPerAnim NowHomeless_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 287481934,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowHomeless_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowHomeless_012Handed_Anims
};

static sPerAnim NowHomeless_02_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowHomeless_02 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowHomeless_02_Anims
};

static sPerAnim NowHomeless_021Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowHomeless_021Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowHomeless_021Handed_Anims
};

static sPerAnim NowHomeless_022Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowHomeless_022Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowHomeless_022Handed_Anims
};

static sPerAnim NowOfficeWorker_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2374206712,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowOfficeWorker_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowOfficeWorker_01_Anims
};

static sPerAnim NowOfficeWorker_011Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3105885693,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1383444846,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 852162413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 691049377,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowOfficeWorker_011Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowOfficeWorker_011Handed_Anims
};

static sPerAnim NowOfficeWorker_012Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3105885949,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowOfficeWorker_012Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowOfficeWorker_012Handed_Anims
};

static sPerAnim NowOfficeWorker_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowOfficeWorker_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowOfficeWorker_02_Anims
};

static sPerAnim NowOfficeWorker_021Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowOfficeWorker_021Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowOfficeWorker_021Handed_Anims
};

static sPerAnim NowOfficeWorker_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowOfficeWorker_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowOfficeWorker_022Handed_Anims
};

static sPerAnim NowStudent_01_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1448773291,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4026469842,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowStudent_01 = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowStudent_01_Anims
};

static sPerAnim NowStudent_011Handed_Anims[32] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4096502363,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [18] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [24] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [30] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowStudent_011Handed = {
	/* .m_numAnims = */ 32,
	/* .m_anims = */ NowStudent_011Handed_Anims
};

static sPerAnim NowStudent_012Handed_Anims[8] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4096502364,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowStudent_012Handed = {
	/* .m_numAnims = */ 8,
	/* .m_anims = */ NowStudent_012Handed_Anims
};

static sPerAnim NowStudent_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1480686154,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowStudent_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowStudent_02_Anims
};

static sPerAnim NowStudent_021Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519616,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowStudent_021Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowStudent_021Handed_Anims
};

static sPerAnim NowStudent_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1836519617,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowStudent_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowStudent_022Handed_Anims
};

static sPerAnim NowHitman_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1650427557,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2491455479,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2526319244,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2608891124,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowHitman = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowHitman_Anims
};

static sPerAnim NowHitman1Handed_Anims[19] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3390442764,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2829854755,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3340570105,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1187648378,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2588773610,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [8] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [14] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowHitman1Handed = {
	/* .m_numAnims = */ 19,
	/* .m_anims = */ NowHitman1Handed_Anims
};

static sPerAnim NowHitman2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3390443020,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2829855011,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3340570361,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowHitman2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowHitman2Handed_Anims
};

static sPerAnim NowPoorHispanic_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4261407203,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowPoorHispanic = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowPoorHispanic_Anims
};

static sPerAnim NowPoorHispanic1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495897,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowPoorHispanic1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowPoorHispanic1Handed_Anims
};

static sPerAnim NowPoorHispanic2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 305495898,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowPoorHispanic2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowPoorHispanic2Handed_Anims
};

static sPerAnim NowPoorHispanicF_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1448773291,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2071930092,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowPoorHispanicF = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowPoorHispanicF_Anims
};

static sPerAnim NowPoorHispanicF1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301283618,
		/* .m_animtype = */ eAnimType_RunOverlay
	}
};

static sPerFolder NowPoorHispanicF1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowPoorHispanicF1Handed_Anims
};

static sPerAnim NowPoorHispanicF2Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301349154,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowPoorHispanicF2Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowPoorHispanicF2Handed_Anims
};

static sPerAnim NowMiddleBlack_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowMiddleBlack = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowMiddleBlack_Anims
};

static sPerAnim NowMiddleBlack1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowMiddleBlack1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowMiddleBlack1Handed_Anims
};

static sPerAnim NowMiddleBlack2Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowMiddleBlack2Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowMiddleBlack2Handed_Anims
};

static sPerAnim NowBlackGang_01_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4093903575,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowBlackGang_01 = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowBlackGang_01_Anims
};

static sPerAnim NowBlackGang_011Handed_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713312,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowBlackGang_011Handed = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ NowBlackGang_011Handed_Anims
};

static sPerAnim NowBlackGang_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4180713313,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowBlackGang_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowBlackGang_012Handed_Anims
};

static sPerAnim NowBlackGang_02_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4283199833,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4194757072,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowBlackGang_02 = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowBlackGang_02_Anims
};

static sPerAnim NowBlackGang_021Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4281501273,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowBlackGang_021Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowBlackGang_021Handed_Anims
};

static sPerAnim NowBlackGang_022Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4281501274,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowBlackGang_022Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowBlackGang_022Handed_Anims
};

static sPerAnim NowPrisonGuard_011Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowPrisonGuard_011Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowPrisonGuard_011Handed_Anims
};

static sPerAnim NowPrisonGuard_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowPrisonGuard_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowPrisonGuard_012Handed_Anims
};

static sPerAnim NowPrisonGuard_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2713839051,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowPrisonGuard_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowPrisonGuard_02_Anims
};

static sPerAnim NowPrisonGuard_021Handed_Anims[9] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1474311580,
		/* .m_animtype = */ eAnimType_CrouchHoldGun
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3494938911,
		/* .m_animtype = */ eAnimType_CrouchWalkOverlay
	}
};

static sPerFolder NowPrisonGuard_021Handed = {
	/* .m_numAnims = */ 9,
	/* .m_anims = */ NowPrisonGuard_021Handed_Anims
};

static sPerAnim NowPrisonGuard_022Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4277092472,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowPrisonGuard_022Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowPrisonGuard_022Handed_Anims
};

static sPerAnim NowTrucker_01_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3680338770,
		/* .m_animtype = */ eAnimType_Walk
	}
};

static sPerFolder NowTrucker_01 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowTrucker_01_Anims
};

static sPerAnim NowTrucker_011Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1366473192,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowTrucker_011Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowTrucker_011Handed_Anims
};

static sPerAnim NowTrucker_012Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1383250408,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowTrucker_012Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowTrucker_012Handed_Anims
};

static sPerAnim NowTrucker_02_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2206407669,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3680338770,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3606218086,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowTrucker_02 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowTrucker_02_Anims
};

static sPerAnim NowTrucker_021Handed_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 435761195,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1366473192,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1820956542,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1517922423,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 986639990,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 825526954,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowTrucker_021Handed = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowTrucker_021Handed_Anims
};

static sPerAnim NowTrucker_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 435826731,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1383250408,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1837733758,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowTrucker_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowTrucker_022Handed_Anims
};

static sPerAnim NowBusinessF_01_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2071930092,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowBusinessF_01 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowBusinessF_01_Anims
};

static sPerAnim NowBusinessF_011Handed_Anims[26] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301283618,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowBusinessF_011Handed = {
	/* .m_numAnims = */ 26,
	/* .m_anims = */ NowBusinessF_011Handed_Anims
};

static sPerAnim NowBusinessF_012Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 301349154,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2305745358,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3480076579,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1805760649,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowBusinessF_012Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBusinessF_012Handed_Anims
};

static sPerAnim NowBusinessF_02_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2045841393,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4026469842,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowBusinessF_02 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowBusinessF_02_Anims
};

static sPerAnim NowBusinessF_021Handed_Anims[17] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4010165639,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4096502363,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [6] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowBusinessF_021Handed = {
	/* .m_numAnims = */ 17,
	/* .m_anims = */ NowBusinessF_021Handed_Anims
};

static sPerAnim NowBusinessF_022Handed_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4026942855,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4096502364,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2340414678,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3514745899,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1840429969,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	}
};

static sPerFolder NowBusinessF_022Handed = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowBusinessF_022Handed_Anims
};

static sPerAnim NowMIB_01_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4211346892,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1532742610,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2549736961,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2308175866,
		/* .m_animtype = */ eAnimType_Stand
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3033052379,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowMIB_01 = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowMIB_01_Anims
};

static sPerAnim NowMIB_011Handed_Anims[18] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3189333,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1369880969,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4157234245,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2222971360,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1722986651,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3397302581,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [7] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [13] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowMIB_011Handed = {
	/* .m_numAnims = */ 18,
	/* .m_anims = */ NowMIB_011Handed_Anims
};

static sPerAnim NowMIB_012Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3189334,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1369881225,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4157234501,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowMIB_012Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowMIB_012Handed_Anims
};

static sPerAnim NowMIB_02_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1650427557,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowMIB_02 = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowMIB_02_Anims
};

static sPerAnim NowMIB_021Handed_Anims[21] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030232,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3064474612,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4238805833,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2564489903,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3114445186,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2583162753,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2422049717,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3404876019,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3386023225,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 4257809365,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3295729398,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [13] = */ {
		/* .m_hashCode = */ 431412694,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 2136082893,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 370158083,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [16] = */ {
		/* .m_hashCode = */ 4133842946,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3989507126,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2493394429,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3667725650,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1993409720,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	}
};

static sPerFolder NowMIB_021Handed = {
	/* .m_numAnims = */ 21,
	/* .m_anims = */ NowMIB_021Handed_Anims
};

static sPerAnim NowMIB_022Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1517987959,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 825592490,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 986705526,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowMIB_022Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowMIB_022Handed_Anims
};

static sPerAnim NowMIB_03_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1532742610,
		/* .m_animtype = */ eAnimType_Breathing
	}
};

static sPerFolder NowMIB_03 = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowMIB_03_Anims
};

static sPerAnim NowMIB_031Handed_Anims[10] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152681704,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460351515,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604622055,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3215797246,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 95161171,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2715812537,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3265767820,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2734485387,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2573372351,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	}
};

static sPerFolder NowMIB_031Handed = {
	/* .m_numAnims = */ 10,
	/* .m_anims = */ NowMIB_031Handed_Anims
};

static sPerAnim NowMIB_032Handed_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowMIB_032Handed = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowMIB_032Handed_Anims
};

static sPerAnim NowMcbfemale_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2189890301,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	}
};

static sPerFolder NowMcbfemale = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowMcbfemale_Anims
};

static sPerAnim NowMcbfemale1Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419243827,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowMcbfemale1Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowMcbfemale1Handed_Anims
};

static sPerAnim NowMcbfemale2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 419309363,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3152747240,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2460417051,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2604687591,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	}
};

static sPerFolder NowMcbfemale2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowMcbfemale2Handed_Anims
};

static sPerAnim NowMcbmale_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4093152822,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3281782796,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	}
};

static sPerFolder NowMcbmale = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowMcbmale_Anims
};

static sPerAnim NowMcbmale1Handed_Anims[28] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1383444846,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 691049377,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 852162413,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3309597263,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [14] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [21] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [24] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [26] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [27] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowMcbmale1Handed = {
	/* .m_numAnims = */ 28,
	/* .m_anims = */ NowMcbmale1Handed_Anims
};

static sPerAnim NowMcbmale2Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2305745358,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3480076579,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1805760649,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3309662799,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	}
};

static sPerFolder NowMcbmale2Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowMcbmale2Handed_Anims
};

static sPerAnim NowTourist_03_Anims[7] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3908853087,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3925153255,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 948879217,
		/* .m_animtype = */ eAnimType_Run
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2374206712,
		/* .m_animtype = */ eAnimType_Dash
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2276258707,
		/* .m_animtype = */ eAnimType_CrouchBreathing
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2911839429,
		/* .m_animtype = */ eAnimType_Crouch
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2793520854,
		/* .m_animtype = */ eAnimType_Stand
	}
};

static sPerFolder NowTourist_03 = {
	/* .m_numAnims = */ 7,
	/* .m_anims = */ NowTourist_03_Anims
};

static sPerAnim NowTourist_031Handed_Anims[32] = {
	/* [0] = */ {
		/* .m_hashCode = */ 374836612,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 355984074,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1227769958,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4059034939,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4264274781,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3483424519,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [6] = */ {
		/* .m_hashCode = */ 3105885693,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [7] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2952795402,
		/* .m_animtype = */ eAnimType_AimOneStart
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2950720080,
		/* .m_animtype = */ eAnimType_AimOneStartDownOverlay
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3822571756,
		/* .m_animtype = */ eAnimType_AimOneStartUpOverlay
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2860425997,
		/* .m_animtype = */ eAnimType_AimOneEnd
	},
	/* [12] = */ {
		/* .m_hashCode = */ 4291076845,
		/* .m_animtype = */ eAnimType_AimOneEndDownOverlay
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1700845284,
		/* .m_animtype = */ eAnimType_AimOneEndUpOverlay
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3036684051,
		/* .m_animtype = */ eAnimType_AimTwoStart
	},
	/* [15] = */ {
		/* .m_hashCode = */ 3034608729,
		/* .m_animtype = */ eAnimType_AimTwoStartDownOverlay
	},
	/* [16] = */ {
		/* .m_hashCode = */ 3906460405,
		/* .m_animtype = */ eAnimType_AimTwoStartUpOverlay
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2944314646,
		/* .m_animtype = */ eAnimType_AimTwoEnd
	},
	/* [18] = */ {
		/* .m_hashCode = */ 79998198,
		/* .m_animtype = */ eAnimType_AimTwoEndDownOverlay
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1784733933,
		/* .m_animtype = */ eAnimType_AimTwoEndUpOverlay
	},
	/* [20] = */ {
		/* .m_hashCode = */ 419374186,
		/* .m_animtype = */ eAnimType_AimThreeStart
	},
	/* [21] = */ {
		/* .m_hashCode = */ 1833247562,
		/* .m_animtype = */ eAnimType_AimThreeStartDownOverlay
	},
	/* [22] = */ {
		/* .m_hashCode = */ 3554760513,
		/* .m_animtype = */ eAnimType_AimThreeStartUpOverlay
	},
	/* [23] = */ {
		/* .m_hashCode = */ 2785156840,
		/* .m_animtype = */ eAnimType_AimThreeEnd
	},
	/* [24] = */ {
		/* .m_hashCode = */ 2783081262,
		/* .m_animtype = */ eAnimType_AimThreeEndDownOverlay
	},
	/* [25] = */ {
		/* .m_hashCode = */ 3654932938,
		/* .m_animtype = */ eAnimType_AimThreeEndUpOverlay
	},
	/* [26] = */ {
		/* .m_hashCode = */ 4196209694,
		/* .m_animtype = */ eAnimType_AimFourStart
	},
	/* [27] = */ {
		/* .m_hashCode = */ 3664927261,
		/* .m_animtype = */ eAnimType_AimFourStartDownOverlay
	},
	/* [28] = */ {
		/* .m_hashCode = */ 3520656977,
		/* .m_animtype = */ eAnimType_AimFourStartUpOverlay
	},
	/* [29] = */ {
		/* .m_hashCode = */ 2024478488,
		/* .m_animtype = */ eAnimType_AimFourEnd
	},
	/* [30] = */ {
		/* .m_hashCode = */ 3198875501,
		/* .m_animtype = */ eAnimType_AimFourEndDownOverlay
	},
	/* [31] = */ {
		/* .m_hashCode = */ 1524559571,
		/* .m_animtype = */ eAnimType_AimFourEndUpOverlay
	}
};

static sPerFolder NowTourist_031Handed = {
	/* .m_numAnims = */ 32,
	/* .m_anims = */ NowTourist_031Handed_Anims
};

static sPerAnim NowTourist_032Handed_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4059034940,
		/* .m_animtype = */ eAnimType_CrouchBreathingOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4264274782,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3483424520,
		/* .m_animtype = */ eAnimType_RunOverlay
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3105885949,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowTourist_032Handed = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowTourist_032Handed_Anims
};

static sPerAnim NowTourist_04_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2042028212,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2045841393,
		/* .m_animtype = */ eAnimType_Walk
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2694032227,
		/* .m_animtype = */ eAnimType_Dash
	}
};

static sPerFolder NowTourist_04 = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowTourist_04_Anims
};

static sPerAnim NowTourist_041Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4010165639,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2780776684,
		/* .m_animtype = */ eAnimType_DashOverlay
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1501405055,
		/* .m_animtype = */ eAnimType_GunOutBreathing
	},
	/* [3] = */ {
		/* .m_hashCode = */ 970122622,
		/* .m_animtype = */ eAnimType_GunOutBreathingDownOverlay
	},
	/* [4] = */ {
		/* .m_hashCode = */ 809009586,
		/* .m_animtype = */ eAnimType_GunOutBreathingUpOverlay
	},
	/* [5] = */ {
		/* .m_hashCode = */ 894030233,
		/* .m_animtype = */ eAnimType_HoldGun
	}
};

static sPerFolder NowTourist_041Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowTourist_041Handed_Anims
};

static sPerAnim NowTourist_042Handed_Anims[2] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4026942855,
		/* .m_animtype = */ eAnimType_WalkOverlay
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2780776685,
		/* .m_animtype = */ eAnimType_DashOverlay
	}
};

static sPerFolder NowTourist_042Handed = {
	/* .m_numAnims = */ 2,
	/* .m_anims = */ NowTourist_042Handed_Anims
};

static sPerAnim NowSports_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2713556887,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 218402156,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [2] = */ {
		/* .m_hashCode = */ 69273713,
		/* .m_animtype = */ eAnimType_SteerReverse
	}
};

static sPerFolder NowSports = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowSports_Anims
};

static sPerAnim NowSportsFrontLeft_Anims[11] = {
	/* [0] = */ {
		/* .m_hashCode = */ 124418426,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3653301819,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3418417080,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4243159150,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [4] = */ {
		/* .m_hashCode = */ 157184377,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [5] = */ {
		/* .m_hashCode = */ 334266478,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [6] = */ {
		/* .m_hashCode = */ 906173842,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3752739659,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3282654798,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1975835603,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [10] = */ {
		/* .m_hashCode = */ 4293947761,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowSportsFrontLeft = {
	/* .m_numAnims = */ 11,
	/* .m_anims = */ NowSportsFrontLeft_Anims
};

static sPerAnim NowSportsFrontRight_Anims[11] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1653503346,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3087742532,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3103568694,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3784141159,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1451652212,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3834997118,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1332205022,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2790803018,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2708162862,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1975835603,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3901123690,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowSportsFrontRight = {
	/* .m_numAnims = */ 11,
	/* .m_anims = */ NowSportsFrontRight_Anims
};

static sPerAnim NowSports1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2729726643,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	}
};

static sPerFolder NowSports1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowSports1Handed_Anims
};

static sPerAnim NowSports1HandedFrontLeft_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 994630292,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 793885764,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 893049621,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3444236569,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowSports1HandedFrontLeft = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowSports1HandedFrontLeft_Anims
};

static sPerAnim NowSports1HandedFrontRight_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1058501276,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2758403325,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1224286864,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 823718806,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1092548398,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowSports1HandedFrontRight = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowSports1HandedFrontRight_Anims
};

static sPerAnim NowTruck_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 632600697,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4196466543,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4279704810,
		/* .m_animtype = */ eAnimType_SteerReverse
	}
};

static sPerFolder NowTruck = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowTruck_Anims
};

static sPerAnim NowTruckFrontLeft_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4253175119,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 135947611,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3387735000,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1737307598,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4228899930,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [5] = */ {
		/* .m_hashCode = */ 119298387,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4230408034,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3671458116,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1074242769,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1753633332,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3656558885,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3705054264,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1636351933,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [13] = */ {
		/* .m_hashCode = */ 4279429971,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowTruckFrontLeft = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ NowTruckFrontLeft_Anims
};

static sPerAnim NowTruckFrontRight_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1750957388,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 7702871,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3536520728,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1933966518,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4126443595,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [5] = */ {
		/* .m_hashCode = */ 40468822,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [6] = */ {
		/* .m_hashCode = */ 217550923,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3155259945,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3988062095,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1818387127,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3636024104,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3165939243,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1636351933,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [13] = */ {
		/* .m_hashCode = */ 4177232206,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowTruckFrontRight = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ NowTruckFrontRight_Anims
};

static sPerAnim NowTruckBackLeft_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1433892202,
		/* .m_animtype = */ eAnimType_DisEmbark
	}
};

static sPerFolder NowTruckBackLeft = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowTruckBackLeft_Anims
};

static sPerAnim NowTruck1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1102425908,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	}
};

static sPerFolder NowTruck1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowTruck1Handed_Anims
};

static sPerAnim NowTruck1HandedFrontLeft_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3527560350,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2739418557,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2816492995,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowTruck1HandedFrontLeft = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowTruck1HandedFrontLeft_Anims
};

static sPerAnim NowTruck1HandedFrontRight_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 509342724,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 608441301,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3159628249,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowTruck1HandedFrontRight = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowTruck1HandedFrontRight_Anims
};

static sPerAnim NowSportsBike_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 878891956,
		/* .m_animtype = */ eAnimType_LeanForwardSteerLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1096732084,
		/* .m_animtype = */ eAnimType_LeanForwardSteerFast
	},
	/* [2] = */ {
		/* .m_hashCode = */ 895897000,
		/* .m_animtype = */ eAnimType_LeanForwardSteerRight
	},
	/* [3] = */ {
		/* .m_hashCode = */ 842620574,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerLeft
	},
	/* [4] = */ {
		/* .m_hashCode = */ 775118507,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerFast
	},
	/* [5] = */ {
		/* .m_hashCode = */ 917721759,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerRight
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2123757292,
		/* .m_animtype = */ eAnimType_FootDownLeft
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2140762336,
		/* .m_animtype = */ eAnimType_FootDownRight
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4043589201,
		/* .m_animtype = */ eAnimType_FootDownLeftPose
	},
	/* [9] = */ {
		/* .m_hashCode = */ 4008301907,
		/* .m_animtype = */ eAnimType_FootDownRightPose
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2039816139,
		/* .m_animtype = */ eAnimType_DisMountLeft
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2056886719,
		/* .m_animtype = */ eAnimType_DisMountRight
	},
	/* [12] = */ {
		/* .m_hashCode = */ 202200426,
		/* .m_animtype = */ eAnimType_MountLeft
	},
	/* [13] = */ {
		/* .m_hashCode = */ 277301611,
		/* .m_animtype = */ eAnimType_MountRight
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3688743237,
		/* .m_animtype = */ eAnimType_SteerSlowReverse
	},
	/* [15] = */ {
		/* .m_hashCode = */ 1079084714,
		/* .m_animtype = */ eAnimType_SteerSlowReverseSteer
	},
	/* [16] = */ {
		/* .m_hashCode = */ 51993706,
		/* .m_animtype = */ eAnimType_SteerSlow
	},
	/* [17] = */ {
		/* .m_hashCode = */ 4161558894,
		/* .m_animtype = */ eAnimType_SteerFast
	},
	/* [18] = */ {
		/* .m_hashCode = */ 2814043908,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [19] = */ {
		/* .m_hashCode = */ 202135909,
		/* .m_animtype = */ eAnimType_ShuntRear
	}
};

static sPerFolder NowSportsBike = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ NowSportsBike_Anims
};

static sPerAnim NowSportsBike1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 220042264,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1859034255,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1070892462,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1147962026,
		/* .m_animtype = */ eAnimType_AimMed
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1131189684,
		/* .m_animtype = */ eAnimType_AimLow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3427103055,
		/* .m_animtype = */ eAnimType_Reload
	}
};

static sPerFolder NowSportsBike1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowSportsBike1Handed_Anims
};

static sPerAnim NowGenericVehicle_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1684628047,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3501217828,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [2] = */ {
		/* .m_hashCode = */ 3352154921,
		/* .m_animtype = */ eAnimType_SteerReverse
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1758976675,
		/* .m_animtype = */ eAnimType_HolsterGun
	},
	/* [4] = */ {
		/* .m_hashCode = */ 826212288,
		/* .m_animtype = */ eAnimType_HitLeft
	},
	/* [5] = */ {
		/* .m_hashCode = */ 901313473,
		/* .m_animtype = */ eAnimType_HitRight
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2527592392,
		/* .m_animtype = */ eAnimType_HitCentre
	},
	/* [7] = */ {
		/* .m_hashCode = */ 946906763,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3343449134,
		/* .m_animtype = */ eAnimType_BikeLeftPullup
	},
	/* [9] = */ {
		/* .m_hashCode = */ 776664707,
		/* .m_animtype = */ eAnimType_BikeLeftPreMount
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3460889642,
		/* .m_animtype = */ eAnimType_BikeLeftPushup
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1093410082,
		/* .m_animtype = */ eAnimType_BikeRightPullup
	},
	/* [12] = */ {
		/* .m_hashCode = */ 1126593161,
		/* .m_animtype = */ eAnimType_BikeRightPreMount
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1093409065,
		/* .m_animtype = */ eAnimType_BikeRightPushup
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1516711758,
		/* .m_animtype = */ eAnimType_BikeDie
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2873555988,
		/* .m_animtype = */ eAnimType_BikeHijackLeft
	},
	/* [16] = */ {
		/* .m_hashCode = */ 624622872,
		/* .m_animtype = */ eAnimType_BikeHijackRight
	},
	/* [17] = */ {
		/* .m_hashCode = */ 3301210414,
		/* .m_animtype = */ eAnimType_BikeBailLeft
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3318280994,
		/* .m_animtype = */ eAnimType_BikeBailRight
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3268126514,
		/* .m_animtype = */ eAnimType_FlappingHair
	}
};

static sPerFolder NowGenericVehicle = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ NowGenericVehicle_Anims
};

static sPerAnim NowGenericVehicleFrontLeft_Anims[24] = {
	/* [0] = */ {
		/* .m_hashCode = */ 855521319,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3390456882,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2624373235,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2524391137,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2457741025,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2389488240,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1038530449,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3214230310,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [8] = */ {
		/* .m_hashCode = */ 786543509,
		/* .m_animtype = */ eAnimType_BailLoop
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3423222833,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [10] = */ {
		/* .m_hashCode = */ 242071963,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3600304934,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2259823876,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3075848810,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3323610418,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [15] = */ {
		/* .m_hashCode = */ 411870871,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [16] = */ {
		/* .m_hashCode = */ 906508320,
		/* .m_animtype = */ eAnimType_Escape
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1006869135,
		/* .m_animtype = */ eAnimType_DieSlump
	},
	/* [18] = */ {
		/* .m_hashCode = */ 906173842,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1141350548,
		/* .m_animtype = */ eAnimType_Arrested
	},
	/* [20] = */ {
		/* .m_hashCode = */ 2723810819,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [21] = */ {
		/* .m_hashCode = */ 2253725958,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [22] = */ {
		/* .m_hashCode = */ 946906763,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [23] = */ {
		/* .m_hashCode = */ 3265018921,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowGenericVehicleFrontLeft = {
	/* .m_numAnims = */ 24,
	/* .m_anims = */ NowGenericVehicleFrontLeft_Anims
};

static sPerAnim NowGenericVehicleFrontRight_Anims[23] = {
	/* [0] = */ {
		/* .m_hashCode = */ 221132178,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 624574506,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2075591164,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2250043382,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2367483890,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2074640110,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4121796509,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 2755212319,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4037649294,
		/* .m_animtype = */ eAnimType_BailLoop
	},
	/* [9] = */ {
		/* .m_hashCode = */ 422723372,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2091886958,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2806068278,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3240301286,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [13] = */ {
		/* .m_hashCode = */ 1689286679,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [14] = */ {
		/* .m_hashCode = */ 691748902,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2610734456,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [16] = */ {
		/* .m_hashCode = */ 388902550,
		/* .m_animtype = */ eAnimType_Escape
	},
	/* [17] = */ {
		/* .m_hashCode = */ 311467420,
		/* .m_animtype = */ eAnimType_DieSlump
	},
	/* [18] = */ {
		/* .m_hashCode = */ 303276182,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1761874178,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [20] = */ {
		/* .m_hashCode = */ 1679234278,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [21] = */ {
		/* .m_hashCode = */ 946906763,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [22] = */ {
		/* .m_hashCode = */ 2872194850,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowGenericVehicleFrontRight = {
	/* .m_numAnims = */ 23,
	/* .m_anims = */ NowGenericVehicleFrontRight_Anims
};

static sPerAnim NowGenericVehicleRearLeft_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 855521319,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3390456882,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2624373235,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2524391137,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2457741025,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2389488240,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1038530449,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3423222833,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [8] = */ {
		/* .m_hashCode = */ 242071963,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3600304934,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [10] = */ {
		/* .m_hashCode = */ 2259823876,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3075848810,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [12] = */ {
		/* .m_hashCode = */ 3323610418,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [13] = */ {
		/* .m_hashCode = */ 411870871,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1006869135,
		/* .m_animtype = */ eAnimType_DieSlump
	},
	/* [15] = */ {
		/* .m_hashCode = */ 641201941,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2544061958,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2592557337,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [18] = */ {
		/* .m_hashCode = */ 946906763,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3183710260,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowGenericVehicleRearLeft = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ NowGenericVehicleRearLeft_Anims
};

static sPerAnim NowGenericVehicleRearRight_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 221132178,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 624574506,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2075591164,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2250043382,
		/* .m_animtype = */ eAnimType_ShovedPulled
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2367483890,
		/* .m_animtype = */ eAnimType_ShovedPushed
	},
	/* [5] = */ {
		/* .m_hashCode = */ 2074640110,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4121796509,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [7] = */ {
		/* .m_hashCode = */ 422723372,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [8] = */ {
		/* .m_hashCode = */ 2091886958,
		/* .m_animtype = */ eAnimType_CloseDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 2806068278,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3240301286,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [11] = */ {
		/* .m_hashCode = */ 1689286679,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [12] = */ {
		/* .m_hashCode = */ 691748902,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [13] = */ {
		/* .m_hashCode = */ 2610734456,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [14] = */ {
		/* .m_hashCode = */ 311467420,
		/* .m_animtype = */ eAnimType_DieSlump
	},
	/* [15] = */ {
		/* .m_hashCode = */ 705890200,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2523592713,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [17] = */ {
		/* .m_hashCode = */ 2053442316,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [18] = */ {
		/* .m_hashCode = */ 946906763,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3064735279,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowGenericVehicleRearRight = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ NowGenericVehicleRearRight_Anims
};

static sPerAnim NowGenericVehicle1Handed_Anims[10] = {
	/* [0] = */ {
		/* .m_hashCode = */ 80732334,
		/* .m_animtype = */ eAnimType_ChangeWeaponLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4174439464,
		/* .m_animtype = */ eAnimType_ChangeWeaponRight
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1700797803,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [3] = */ {
		/* .m_hashCode = */ 46462648,
		/* .m_animtype = */ eAnimType_DriverReloadLeft
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3747161682,
		/* .m_animtype = */ eAnimType_PassengerReloadLeft
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1498228566,
		/* .m_animtype = */ eAnimType_PassengerReloadRight
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2280107265,
		/* .m_animtype = */ eAnimType_ShootLeftRecoil
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1028660578,
		/* .m_animtype = */ eAnimType_ShootLeftRecoilRapid
	},
	/* [8] = */ {
		/* .m_hashCode = */ 4141210601,
		/* .m_animtype = */ eAnimType_ShootRightRecoil
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1598373023,
		/* .m_animtype = */ eAnimType_ShootRightRecoilRapid
	}
};

static sPerFolder NowGenericVehicle1Handed = {
	/* .m_numAnims = */ 10,
	/* .m_anims = */ NowGenericVehicle1Handed_Anims
};

static sPerAnim NowGenericVehicle1HandedFrontLeft_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4277445964,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1599731646,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4076701692,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4175865549,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2432085201,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowGenericVehicle1HandedFrontLeft = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowGenericVehicle1HandedFrontLeft_Anims
};

static sPerAnim NowGenericVehicle1HandedFrontRight_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 46349652,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1729474485,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 195423560,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4106534478,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 80397030,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowGenericVehicle1HandedFrontRight = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowGenericVehicle1HandedFrontRight_Anims
};

static sPerAnim NowGenericVehicle1HandedRearLeft_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4277445964,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1599731646,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2899898240,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2111756447,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2172053669,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowGenericVehicle1HandedRearLeft = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowGenericVehicle1HandedRearLeft_Anims
};

static sPerAnim NowGenericVehicle1HandedRearRight_Anims[5] = {
	/* [0] = */ {
		/* .m_hashCode = */ 46349652,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1729474485,
		/* .m_animtype = */ eAnimType_AimShuntRear
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4176582630,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4275746487,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2531966139,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowGenericVehicle1HandedRearRight = {
	/* .m_numAnims = */ 5,
	/* .m_anims = */ NowGenericVehicle1HandedRearRight_Anims
};

static sPerAnim NowFwd_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 439368095,
		/* .m_animtype = */ eAnimType_Shuffle
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1629883915,
		/* .m_animtype = */ eAnimType_SteerForwards
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2124485378,
		/* .m_animtype = */ eAnimType_SteerReverse
	}
};

static sPerFolder NowFwd = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowFwd_Anims
};

static sPerAnim NowFwdFrontLeft_Anims[15] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2936410477,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3339852805,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 495967703,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 494951113,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2542107512,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3138001671,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [6] = */ {
		/* .m_hashCode = */ 1226379281,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1677455041,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 109597938,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3214230310,
		/* .m_animtype = */ eAnimType_Bail
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3035331697,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [11] = */ {
		/* .m_hashCode = */ 199028189,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [12] = */ {
		/* .m_hashCode = */ 116388033,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [13] = */ {
		/* .m_hashCode = */ 561280371,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1292506109,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowFwdFrontLeft = {
	/* .m_numAnims = */ 15,
	/* .m_anims = */ NowFwdFrontLeft_Anims
};

static sPerAnim NowFwdFrontRight_Anims[14] = {
	/* [0] = */ {
		/* .m_hashCode = */ 3741547592,
		/* .m_animtype = */ eAnimType_Hijack
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3943568480,
		/* .m_animtype = */ eAnimType_Slump
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1758455478,
		/* .m_animtype = */ eAnimType_ShovedStart
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1498208438,
		/* .m_animtype = */ eAnimType_ShovedDead
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1584236336,
		/* .m_animtype = */ eAnimType_OpenDoor
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3809285716,
		/* .m_animtype = */ eAnimType_Enter
	},
	/* [6] = */ {
		/* .m_hashCode = */ 4060225762,
		/* .m_animtype = */ eAnimType_Exit
	},
	/* [7] = */ {
		/* .m_hashCode = */ 3571503356,
		/* .m_animtype = */ eAnimType_ExitCloseDoor
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1631977887,
		/* .m_animtype = */ eAnimType_ExitNoDoor
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3295576141,
		/* .m_animtype = */ eAnimType_DieFlop
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3051351204,
		/* .m_animtype = */ eAnimType_StandardPose
	},
	/* [11] = */ {
		/* .m_hashCode = */ 3370307743,
		/* .m_animtype = */ eAnimType_DrawnGunPose
	},
	/* [12] = */ {
		/* .m_hashCode = */ 561280371,
		/* .m_animtype = */ eAnimType_Breathing
	},
	/* [13] = */ {
		/* .m_hashCode = */ 3808759014,
		/* .m_animtype = */ eAnimType_Idle
	}
};

static sPerFolder NowFwdFrontRight = {
	/* .m_numAnims = */ 14,
	/* .m_anims = */ NowFwdFrontRight_Anims
};

static sPerAnim NowFwd1Handed_Anims[1] = {
	/* [0] = */ {
		/* .m_hashCode = */ 300635552,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	}
};

static sPerFolder NowFwd1Handed = {
	/* .m_numAnims = */ 1,
	/* .m_anims = */ NowFwd1Handed_Anims
};

static sPerAnim NowFwd1HandedFrontLeft_Anims[4] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2775791161,
		/* .m_animtype = */ eAnimType_AimShunt
	},
	/* [1] = */ {
		/* .m_hashCode = */ 2924865069,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2541008691,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 2809838539,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowFwd1HandedFrontLeft = {
	/* .m_numAnims = */ 4,
	/* .m_anims = */ NowFwd1HandedFrontLeft_Anims
};

static sPerAnim NowFwd1HandedFrontRight_Anims[3] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1455108678,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [1] = */ {
		/* .m_hashCode = */ 1972123695,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [2] = */ {
		/* .m_hashCode = */ 2073088063,
		/* .m_animtype = */ eAnimType_AimLow
	}
};

static sPerFolder NowFwd1HandedFrontRight = {
	/* .m_numAnims = */ 3,
	/* .m_anims = */ NowFwd1HandedFrontRight_Anims
};

static sPerAnim NowMotocross_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 4147318116,
		/* .m_animtype = */ eAnimType_MountLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 4164388696,
		/* .m_animtype = */ eAnimType_MountRight
	},
	/* [2] = */ {
		/* .m_hashCode = */ 1486918958,
		/* .m_animtype = */ eAnimType_DisMountLeft
	},
	/* [3] = */ {
		/* .m_hashCode = */ 1285659048,
		/* .m_animtype = */ eAnimType_DisMountRight
	},
	/* [4] = */ {
		/* .m_hashCode = */ 4146731371,
		/* .m_animtype = */ eAnimType_SteerSlow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 4213116008,
		/* .m_animtype = */ eAnimType_SteerFast
	},
	/* [6] = */ {
		/* .m_hashCode = */ 2446244598,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [7] = */ {
		/* .m_hashCode = */ 4063431784,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [8] = */ {
		/* .m_hashCode = */ 1096508130,
		/* .m_animtype = */ eAnimType_LeanForwardSteerLeft
	},
	/* [9] = */ {
		/* .m_hashCode = */ 1097359068,
		/* .m_animtype = */ eAnimType_LeanForwardSteerFast
	},
	/* [10] = */ {
		/* .m_hashCode = */ 895247964,
		/* .m_animtype = */ eAnimType_LeanForwardSteerRight
	},
	/* [11] = */ {
		/* .m_hashCode = */ 727267693,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerLeft
	},
	/* [12] = */ {
		/* .m_hashCode = */ 945107821,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerFast
	},
	/* [13] = */ {
		/* .m_hashCode = */ 744338273,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerRight
	},
	/* [14] = */ {
		/* .m_hashCode = */ 3523403216,
		/* .m_animtype = */ eAnimType_SteerSlowReverse
	},
	/* [15] = */ {
		/* .m_hashCode = */ 929517973,
		/* .m_animtype = */ eAnimType_SteerSlowReverseSteer
	},
	/* [16] = */ {
		/* .m_hashCode = */ 2040894725,
		/* .m_animtype = */ eAnimType_FootDownLeft
	},
	/* [17] = */ {
		/* .m_hashCode = */ 1839634815,
		/* .m_animtype = */ eAnimType_FootDownRight
	},
	/* [18] = */ {
		/* .m_hashCode = */ 3726115925,
		/* .m_animtype = */ eAnimType_FootDownLeftPose
	},
	/* [19] = */ {
		/* .m_hashCode = */ 3759532516,
		/* .m_animtype = */ eAnimType_FootDownRightPose
	}
};

static sPerFolder NowMotocross = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ NowMotocross_Anims
};

static sPerAnim NowMotocross1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2771656099,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [1] = */ {
		/* .m_hashCode = */ 479579819,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 996594836,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 929787025,
		/* .m_animtype = */ eAnimType_AimMed
	},
	/* [4] = */ {
		/* .m_hashCode = */ 1097493668,
		/* .m_animtype = */ eAnimType_AimLow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3427103055,
		/* .m_animtype = */ eAnimType_Reload
	}
};

static sPerFolder NowMotocross1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowMotocross1Handed_Anims
};

static sPerAnim NowChopper_Anims[20] = {
	/* [0] = */ {
		/* .m_hashCode = */ 1847338229,
		/* .m_animtype = */ eAnimType_MountLeft
	},
	/* [1] = */ {
		/* .m_hashCode = */ 3893372409,
		/* .m_animtype = */ eAnimType_MountRight
	},
	/* [2] = */ {
		/* .m_hashCode = */ 4142302562,
		/* .m_animtype = */ eAnimType_DisMountLeft
	},
	/* [3] = */ {
		/* .m_hashCode = */ 4200626531,
		/* .m_animtype = */ eAnimType_DisMountRight
	},
	/* [4] = */ {
		/* .m_hashCode = */ 2049123564,
		/* .m_animtype = */ eAnimType_SteerSlow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 1830824161,
		/* .m_animtype = */ eAnimType_SteerFast
	},
	/* [6] = */ {
		/* .m_hashCode = */ 464436880,
		/* .m_animtype = */ eAnimType_Shunt
	},
	/* [7] = */ {
		/* .m_hashCode = */ 1830821877,
		/* .m_animtype = */ eAnimType_ShuntRear
	},
	/* [8] = */ {
		/* .m_hashCode = */ 3281677853,
		/* .m_animtype = */ eAnimType_LeanForwardSteerLeft
	},
	/* [9] = */ {
		/* .m_hashCode = */ 3214175786,
		/* .m_animtype = */ eAnimType_LeanForwardSteerFast
	},
	/* [10] = */ {
		/* .m_hashCode = */ 3340001822,
		/* .m_animtype = */ eAnimType_LeanForwardSteerRight
	},
	/* [11] = */ {
		/* .m_hashCode = */ 2586138651,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerLeft
	},
	/* [12] = */ {
		/* .m_hashCode = */ 2485478679,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerFast
	},
	/* [13] = */ {
		/* .m_hashCode = */ 337205535,
		/* .m_animtype = */ eAnimType_LeanBackwardSteerRight
	},
	/* [14] = */ {
		/* .m_hashCode = */ 1049165764,
		/* .m_animtype = */ eAnimType_SteerSlowReverse
	},
	/* [15] = */ {
		/* .m_hashCode = */ 2991416361,
		/* .m_animtype = */ eAnimType_SteerSlowReverseSteer
	},
	/* [16] = */ {
		/* .m_hashCode = */ 4139624039,
		/* .m_animtype = */ eAnimType_FootDownLeft
	},
	/* [17] = */ {
		/* .m_hashCode = */ 4197948008,
		/* .m_animtype = */ eAnimType_FootDownRight
	},
	/* [18] = */ {
		/* .m_hashCode = */ 1695353818,
		/* .m_animtype = */ eAnimType_FootDownLeftPose
	},
	/* [19] = */ {
		/* .m_hashCode = */ 1251741143,
		/* .m_animtype = */ eAnimType_FootDownRightPose
	}
};

static sPerFolder NowChopper = {
	/* .m_numAnims = */ 20,
	/* .m_anims = */ NowChopper_Anims
};

static sPerAnim NowChopper1Handed_Anims[6] = {
	/* [0] = */ {
		/* .m_hashCode = */ 2119946998,
		/* .m_animtype = */ eAnimType_SteerForwardsReverse
	},
	/* [1] = */ {
		/* .m_hashCode = */ 795035991,
		/* .m_animtype = */ eAnimType_DrawGun
	},
	/* [2] = */ {
		/* .m_hashCode = */ 894199848,
		/* .m_animtype = */ eAnimType_AimHigh
	},
	/* [3] = */ {
		/* .m_hashCode = */ 3444139053,
		/* .m_animtype = */ eAnimType_AimMed
	},
	/* [4] = */ {
		/* .m_hashCode = */ 3445386796,
		/* .m_animtype = */ eAnimType_AimLow
	},
	/* [5] = */ {
		/* .m_hashCode = */ 3427103055,
		/* .m_animtype = */ eAnimType_Reload
	}
};

static sPerFolder NowChopper1Handed = {
	/* .m_numAnims = */ 6,
	/* .m_anims = */ NowChopper1Handed_Anims
};

sPerFolder *TheCharacterEnumToHashTable[2][175][3] = {
	/* [0] = */ {
		/* [0] = */ {
			/* [0] = */ &ThenGenericAddict,
			/* [1] = */ &ThenGenericAddict1Handed,
			/* [2] = */ &ThenGenericAddict2Handed
		},
		/* [1] = */ {
			/* [0] = */ &ThenGenericAsthmatic,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [2] = */ {
			/* [0] = */ &ThenGenericBallsy,
			/* [1] = */ &ThenGenericBallsy1Handed,
			/* [2] = */ &ThenGenericBallsy2Handed
		},
		/* [3] = */ {
			/* [0] = */ &ThenGenericBitch,
			/* [1] = */ &ThenGenericBitch1Handed,
			/* [2] = */ &ThenGenericBitch2Handed
		},
		/* [4] = */ {
			/* [0] = */ &ThenGenericBouncer,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [5] = */ {
			/* [0] = */ &ThenGenericCop,
			/* [1] = */ &ThenGenericCop1Handed,
			/* [2] = */ &ThenGenericCop2Handed
		},
		/* [6] = */ {
			/* [0] = */ &ThenGenericCoward,
			/* [1] = */ &ThenGenericCoward1Handed,
			/* [2] = */ &ThenGenericCoward2Handed
		},
		/* [7] = */ {
			/* [0] = */ &ThenGenericFat,
			/* [1] = */ &ThenGenericFat1Handed,
			/* [2] = */ &ThenGenericFat2Handed
		},
		/* [8] = */ {
			/* [0] = */ &ThenGenericCharacter,
			/* [1] = */ &ThenGenericCharacter1Handed,
			/* [2] = */ &ThenGenericCharacter2Handed
		},
		/* [9] = */ {
			/* [0] = */ &ThenGenericGirlie,
			/* [1] = */ &ThenGenericGirlie1Handed,
			/* [2] = */ &ThenGenericGirlie2Handed
		},
		/* [10] = */ {
			/* [0] = */ &ThenGenericHatted,
			/* [1] = */ &ThenGenericHatted1Handed,
			/* [2] = */ &ThenGenericHatted2Handed
		},
		/* [11] = */ {
			/* [0] = */ &ThenGenericLady,
			/* [1] = */ &ThenGenericLady1Handed,
			/* [2] = */ &ThenGenericLady2Handed
		},
		/* [12] = */ {
			/* [0] = */ &ThenGenericLongHaired,
			/* [1] = */ &ThenGenericLongHaired1Handed,
			/* [2] = */ &ThenGenericLongHaired2Handed
		},
		/* [13] = */ {
			/* [0] = */ &ThenGenericMilitary,
			/* [1] = */ &ThenGenericMilitary1Handed,
			/* [2] = */ &ThenGenericMilitary2Handed
		},
		/* [14] = */ {
			/* [0] = */ &ThenGenericOriental,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [15] = */ {
			/* [0] = */ &ThenGenericPimp,
			/* [1] = */ &ThenGenericPimp1Handed,
			/* [2] = */ &ThenGenericPimp2Handed
		},
		/* [16] = */ {
			/* [0] = */ &ThenGenericSlob,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [17] = */ {
			/* [0] = */ &ThenGenericThug,
			/* [1] = */ &ThenGenericThug1Handed,
			/* [2] = */ &ThenGenericThug2Handed
		},
		/* [18] = */ {
			/* [0] = */ &ThenGenericHipHop,
			/* [1] = */ &ThenGenericHipHop1Handed,
			/* [2] = */ &ThenGenericHipHop2Handed
		},
		/* [19] = */ {
			/* [0] = */ &ThenTheKid,
			/* [1] = */ &ThenTheKid1Handed,
			/* [2] = */ &ThenTheKid2Handed
		},
		/* [20] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenSlink1Handed,
			/* [2] = */ &ThenSlink2Handed
		},
		/* [21] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenCorrigan1Handed,
			/* [2] = */ &ThenCorrigan2Handed
		},
		/* [22] = */ {
			/* [0] = */ &ThenBishop,
			/* [1] = */ &ThenBishop1Handed,
			/* [2] = */ &ThenBishop2Handed
		},
		/* [23] = */ {
			/* [0] = */ &ThenCandy,
			/* [1] = */ &ThenCandy1Handed,
			/* [2] = */ &ThenCandy2Handed
		},
		/* [24] = */ {
			/* [0] = */ &ThenRay,
			/* [1] = */ &ThenRay1Handed,
			/* [2] = */ &ThenRay2Handed
		},
		/* [25] = */ {
			/* [0] = */ &ThenTheMexican,
			/* [1] = */ &ThenTheMexican1Handed,
			/* [2] = */ &ThenTheMexican2Handed
		},
		/* [26] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenRafMartinez1Handed,
			/* [2] = */ &ThenRafMartinez2Handed
		},
		/* [27] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenCandyPrison1Handed,
			/* [2] = */ &ThenCandyPrison2Handed
		},
		/* [28] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [29] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ &ThenCop_022Handed
		},
		/* [30] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenCop_031Handed,
			/* [2] = */ &ThenCop_032Handed
		},
		/* [31] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ &ThenCop_042Handed
		},
		/* [32] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenCop_051Handed,
			/* [2] = */ &ThenCop_052Handed
		},
		/* [33] = */ {
			/* [0] = */ &ThenSwat_01,
			/* [1] = */ &ThenSwat_011Handed,
			/* [2] = */ &ThenSwat_012Handed
		},
		/* [34] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [35] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenUpperWhite_021Handed,
			/* [2] = */ NULL
		},
		/* [36] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenLowerWhite_011Handed,
			/* [2] = */ &ThenLowerWhite_012Handed
		},
		/* [37] = */ {
			/* [0] = */ &ThenLowerWhite_02,
			/* [1] = */ &ThenLowerWhite_021Handed,
			/* [2] = */ &ThenLowerWhite_022Handed
		},
		/* [38] = */ {
			/* [0] = */ &ThenLowerWhite_03,
			/* [1] = */ &ThenLowerWhite_031Handed,
			/* [2] = */ &ThenLowerWhite_032Handed
		},
		/* [39] = */ {
			/* [0] = */ &ThenLowerWhite_04,
			/* [1] = */ &ThenLowerWhite_041Handed,
			/* [2] = */ &ThenLowerWhite_042Handed
		},
		/* [40] = */ {
			/* [0] = */ &ThenBlack_01,
			/* [1] = */ &ThenBlack_011Handed,
			/* [2] = */ &ThenBlack_012Handed
		},
		/* [41] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [42] = */ {
			/* [0] = */ &ThenChinese_01,
			/* [1] = */ &ThenChinese_011Handed,
			/* [2] = */ &ThenChinese_012Handed
		},
		/* [43] = */ {
			/* [0] = */ &ThenChinese_02,
			/* [1] = */ &ThenChinese_021Handed,
			/* [2] = */ &ThenChinese_022Handed
		},
		/* [44] = */ {
			/* [0] = */ &ThenColumbian_01,
			/* [1] = */ &ThenColumbian_011Handed,
			/* [2] = */ &ThenColumbian_012Handed
		},
		/* [45] = */ {
			/* [0] = */ &ThenColumbian_02,
			/* [1] = */ &ThenColumbian_021Handed,
			/* [2] = */ &ThenColumbian_022Handed
		},
		/* [46] = */ {
			/* [0] = */ &ThenColumbian_03,
			/* [1] = */ &ThenColumbian_031Handed,
			/* [2] = */ &ThenColumbian_032Handed
		},
		/* [47] = */ {
			/* [0] = */ &ThenColumbian_04,
			/* [1] = */ &ThenColumbian_041Handed,
			/* [2] = */ &ThenColumbian_042Handed
		},
		/* [48] = */ {
			/* [0] = */ &ThenColumbian_05,
			/* [1] = */ &ThenColumbian_051Handed,
			/* [2] = */ &ThenColumbian_052Handed
		},
		/* [49] = */ {
			/* [0] = */ &ThenStreetPunk_01,
			/* [1] = */ &ThenStreetPunk_011Handed,
			/* [2] = */ &ThenStreetPunk_012Handed
		},
		/* [50] = */ {
			/* [0] = */ &ThenStreetPunk_02,
			/* [1] = */ &ThenStreetPunk_021Handed,
			/* [2] = */ &ThenStreetPunk_022Handed
		},
		/* [51] = */ {
			/* [0] = */ &ThenStreetPunk_03,
			/* [1] = */ &ThenStreetPunk_031Handed,
			/* [2] = */ &ThenStreetPunk_032Handed
		},
		/* [52] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenStreetPunk_041Handed,
			/* [2] = */ &ThenStreetPunk_042Handed
		},
		/* [53] = */ {
			/* [0] = */ &ThenStreetPunk_05,
			/* [1] = */ &ThenStreetPunk_051Handed,
			/* [2] = */ &ThenStreetPunk_052Handed
		},
		/* [54] = */ {
			/* [0] = */ &ThenBiker_01,
			/* [1] = */ &ThenBiker_011Handed,
			/* [2] = */ &ThenBiker_012Handed
		},
		/* [55] = */ {
			/* [0] = */ &ThenBiker_02,
			/* [1] = */ &ThenBiker_021Handed,
			/* [2] = */ &ThenBiker_022Handed
		},
		/* [56] = */ {
			/* [0] = */ &ThenBiker_03,
			/* [1] = */ &ThenBiker_031Handed,
			/* [2] = */ &ThenBiker_032Handed
		},
		/* [57] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [58] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [59] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [60] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [61] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [62] = */ {
			/* [0] = */ &ThenSecurity_01,
			/* [1] = */ &ThenSecurity_011Handed,
			/* [2] = */ &ThenSecurity_012Handed
		},
		/* [63] = */ {
			/* [0] = */ &ThenSecurity_02,
			/* [1] = */ &ThenSecurity_021Handed,
			/* [2] = */ &ThenSecurity_022Handed
		},
		/* [64] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenSecurity_031Handed,
			/* [2] = */ &ThenSecurity_032Handed
		},
		/* [65] = */ {
			/* [0] = */ &ThenSecurity_04,
			/* [1] = */ &ThenSecurity_041Handed,
			/* [2] = */ &ThenSecurity_042Handed
		},
		/* [66] = */ {
			/* [0] = */ &ThenSecurity_05,
			/* [1] = */ NULL,
			/* [2] = */ &ThenSecurity_052Handed
		},
		/* [67] = */ {
			/* [0] = */ &ThenLiquor_01,
			/* [1] = */ &ThenLiquor_011Handed,
			/* [2] = */ &ThenLiquor_012Handed
		},
		/* [68] = */ {
			/* [0] = */ &ThenMercenary_01,
			/* [1] = */ &ThenMercenary_011Handed,
			/* [2] = */ &ThenMercenary_012Handed
		},
		/* [69] = */ {
			/* [0] = */ &ThenMercenary_02,
			/* [1] = */ &ThenMercenary_021Handed,
			/* [2] = */ &ThenMercenary_022Handed
		},
		/* [70] = */ {
			/* [0] = */ &ThenMercenary_03,
			/* [1] = */ &ThenMercenary_031Handed,
			/* [2] = */ &ThenMercenary_032Handed
		},
		/* [71] = */ {
			/* [0] = */ &ThenMercenary_04,
			/* [1] = */ &ThenMercenary_041Handed,
			/* [2] = */ &ThenMercenary_042Handed
		},
		/* [72] = */ {
			/* [0] = */ &ThenMercenary_05,
			/* [1] = */ &ThenMercenary_051Handed,
			/* [2] = */ &ThenMercenary_052Handed
		},
		/* [73] = */ {
			/* [0] = */ &ThenTrucker,
			/* [1] = */ &ThenTrucker1Handed,
			/* [2] = */ &ThenTrucker2Handed
		},
		/* [74] = */ {
			/* [0] = */ &ThenBeatnik_01,
			/* [1] = */ &ThenBeatnik_011Handed,
			/* [2] = */ &ThenBeatnik_012Handed
		},
		/* [75] = */ {
			/* [0] = */ &ThenBeatnik_02,
			/* [1] = */ &ThenBeatnik_021Handed,
			/* [2] = */ &ThenBeatnik_022Handed
		},
		/* [76] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [77] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenHippy_021Handed,
			/* [2] = */ NULL
		},
		/* [78] = */ {
			/* [0] = */ &ThenHippy_03,
			/* [1] = */ &ThenHippy_031Handed,
			/* [2] = */ &ThenHippy_032Handed
		},
		/* [79] = */ {
			/* [0] = */ &ThenMiddleBlack_01,
			/* [1] = */ &ThenMiddleBlack_011Handed,
			/* [2] = */ &ThenMiddleBlack_012Handed
		},
		/* [80] = */ {
			/* [0] = */ &ThenMiddleBlack_02,
			/* [1] = */ &ThenMiddleBlack_021Handed,
			/* [2] = */ &ThenMiddleBlack_022Handed
		},
		/* [81] = */ {
			/* [0] = */ &ThenRichWhiteF_01,
			/* [1] = */ &ThenRichWhiteF_011Handed,
			/* [2] = */ &ThenRichWhiteF_012Handed
		},
		/* [82] = */ {
			/* [0] = */ &ThenRichWhiteF_02,
			/* [1] = */ &ThenRichWhiteF_021Handed,
			/* [2] = */ &ThenRichWhiteF_022Handed
		},
		/* [83] = */ {
			/* [0] = */ &ThenPimp_01,
			/* [1] = */ &ThenPimp_011Handed,
			/* [2] = */ &ThenPimp_012Handed
		},
		/* [84] = */ {
			/* [0] = */ &ThenPimp_02,
			/* [1] = */ &ThenPimp_021Handed,
			/* [2] = */ &ThenPimp_022Handed
		},
		/* [85] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenRichBlack_011Handed,
			/* [2] = */ &ThenRichBlack_012Handed
		},
		/* [86] = */ {
			/* [0] = */ &ThenRichBlack_02,
			/* [1] = */ &ThenRichBlack_021Handed,
			/* [2] = */ &ThenRichBlack_022Handed
		},
		/* [87] = */ {
			/* [0] = */ &ThenBusiness_01,
			/* [1] = */ &ThenBusiness_011Handed,
			/* [2] = */ &ThenBusiness_012Handed
		},
		/* [88] = */ {
			/* [0] = */ &ThenBusiness_02,
			/* [1] = */ &ThenBusiness_021Handed,
			/* [2] = */ &ThenBusiness_022Handed
		},
		/* [89] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenFemalePed_011Handed,
			/* [2] = */ NULL
		},
		/* [90] = */ {
			/* [0] = */ &ThenFemalePed_02,
			/* [1] = */ &ThenFemalePed_021Handed,
			/* [2] = */ &ThenFemalePed_022Handed
		},
		/* [91] = */ {
			/* [0] = */ &ThenFemalePed_03,
			/* [1] = */ &ThenFemalePed_031Handed,
			/* [2] = */ &ThenFemalePed_032Handed
		},
		/* [92] = */ {
			/* [0] = */ &ThenFemalePed_04,
			/* [1] = */ &ThenFemalePed_041Handed,
			/* [2] = */ &ThenFemalePed_042Handed
		},
		/* [93] = */ {
			/* [0] = */ &ThenPrisoner_01,
			/* [1] = */ &ThenPrisoner_011Handed,
			/* [2] = */ &ThenPrisoner_012Handed
		},
		/* [94] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenPrisoner_021Handed,
			/* [2] = */ &ThenPrisoner_022Handed
		},
		/* [95] = */ {
			/* [0] = */ &ThenPrisoner_03,
			/* [1] = */ &ThenPrisoner_031Handed,
			/* [2] = */ &ThenPrisoner_032Handed
		},
		/* [96] = */ {
			/* [0] = */ &ThenWorker_01,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [97] = */ {
			/* [0] = */ &ThenWorker_02,
			/* [1] = */ &ThenWorker_021Handed,
			/* [2] = */ &ThenWorker_022Handed
		},
		/* [98] = */ {
			/* [0] = */ &ThenWorker_03,
			/* [1] = */ &ThenWorker_031Handed,
			/* [2] = */ &ThenWorker_032Handed
		},
		/* [99] = */ {
			/* [0] = */ &ThenHooker_01,
			/* [1] = */ &ThenHooker_011Handed,
			/* [2] = */ NULL
		},
		/* [100] = */ {
			/* [0] = */ &ThenHooker_02,
			/* [1] = */ &ThenHooker_021Handed,
			/* [2] = */ &ThenHooker_022Handed
		},
		/* [101] = */ {
			/* [0] = */ &ThenHooker_03,
			/* [1] = */ &ThenHooker_031Handed,
			/* [2] = */ &ThenHooker_032Handed
		},
		/* [102] = */ {
			/* [0] = */ &ThenPoorBlack_01,
			/* [1] = */ &ThenPoorBlack_011Handed,
			/* [2] = */ &ThenPoorBlack_012Handed
		},
		/* [103] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &ThenPoorBlack_021Handed,
			/* [2] = */ &ThenPoorBlack_022Handed
		},
		/* [104] = */ {
			/* [0] = */ &ThenPoorBlack_03,
			/* [1] = */ &ThenPoorBlack_031Handed,
			/* [2] = */ &ThenPoorBlack_032Handed
		},
		/* [105] = */ {
			/* [0] = */ &ThenPoorBlackF_01,
			/* [1] = */ &ThenPoorBlackF_011Handed,
			/* [2] = */ &ThenPoorBlackF_012Handed
		},
		/* [106] = */ {
			/* [0] = */ &ThenPoorBlackF_02,
			/* [1] = */ &ThenPoorBlackF_021Handed,
			/* [2] = */ &ThenPoorBlackF_022Handed
		},
		/* [107] = */ {
			/* [0] = */ &ThenRichWhite_01,
			/* [1] = */ &ThenRichWhite_011Handed,
			/* [2] = */ &ThenRichWhite_012Handed
		},
		/* [108] = */ {
			/* [0] = */ &ThenRichWhite_02,
			/* [1] = */ &ThenRichWhite_021Handed,
			/* [2] = */ &ThenRichWhite_022Handed
		},
		/* [109] = */ {
			/* [0] = */ &ThenChinese,
			/* [1] = */ &ThenChinese1Handed,
			/* [2] = */ &ThenChinese2Handed
		},
		/* [110] = */ {
			/* [0] = */ &ThenChineseF,
			/* [1] = */ &ThenChineseF1Handed,
			/* [2] = */ &ThenChineseF2Handed
		},
		/* [111] = */ {
			/* [0] = */ &ThenBusinessW_01,
			/* [1] = */ &ThenBusinessW_011Handed,
			/* [2] = */ &ThenBusinessW_012Handed
		},
		/* [112] = */ {
			/* [0] = */ &ThenBusinessW_02,
			/* [1] = */ &ThenBusinessW_021Handed,
			/* [2] = */ &ThenBusinessW_022Handed
		},
		/* [113] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [114] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [115] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [116] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [117] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [118] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [119] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [120] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [121] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [122] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [123] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [124] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [125] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [126] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [127] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [128] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [129] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [130] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [131] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [132] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [133] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [134] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [135] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [136] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [137] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [138] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [139] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [140] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [141] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [142] = */ {
			/* [0] = */ &ThenJogger_01,
			/* [1] = */ &ThenJogger_011Handed,
			/* [2] = */ &ThenJogger_012Handed
		},
		/* [143] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [144] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [145] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [146] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [147] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [148] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [149] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [150] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [151] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [152] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [153] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [154] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [155] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [156] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [157] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [158] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [159] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [160] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [161] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [162] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [163] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [164] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [165] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [166] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [167] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [168] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [169] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [170] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [171] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [172] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [173] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [174] = */ {
			/* [0] = */ &ThenUpp_W05,
			/* [1] = */ &ThenUpp_W051Handed,
			/* [2] = */ &ThenUpp_W052Handed
		}
	},
	/* [1] = */ {
		/* [0] = */ {
			/* [0] = */ &NowGenericAddict,
			/* [1] = */ &NowGenericAddict1Handed,
			/* [2] = */ &NowGenericAddict2Handed
		},
		/* [1] = */ {
			/* [0] = */ &NowGenericAsthmatic,
			/* [1] = */ &NowGenericAsthmatic1Handed,
			/* [2] = */ &NowGenericAsthmatic2Handed
		},
		/* [2] = */ {
			/* [0] = */ &NowGenericBallsy,
			/* [1] = */ &NowGenericBallsy1Handed,
			/* [2] = */ &NowGenericBallsy2Handed
		},
		/* [3] = */ {
			/* [0] = */ &NowGenericBitch,
			/* [1] = */ &NowGenericBitch1Handed,
			/* [2] = */ &NowGenericBitch2Handed
		},
		/* [4] = */ {
			/* [0] = */ &NowGenericBouncer,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [5] = */ {
			/* [0] = */ &NowGenericCop,
			/* [1] = */ &NowGenericCop1Handed,
			/* [2] = */ &NowGenericCop2Handed
		},
		/* [6] = */ {
			/* [0] = */ &NowGenericCoward,
			/* [1] = */ &NowGenericCoward1Handed,
			/* [2] = */ &NowGenericCoward2Handed
		},
		/* [7] = */ {
			/* [0] = */ &NowGenericFat,
			/* [1] = */ &NowGenericFat1Handed,
			/* [2] = */ &NowGenericFat2Handed
		},
		/* [8] = */ {
			/* [0] = */ &NowGenericCharacter,
			/* [1] = */ &NowGenericCharacter1Handed,
			/* [2] = */ &NowGenericCharacter2Handed
		},
		/* [9] = */ {
			/* [0] = */ &NowGenericGirlie,
			/* [1] = */ &NowGenericGirlie1Handed,
			/* [2] = */ &NowGenericGirlie2Handed
		},
		/* [10] = */ {
			/* [0] = */ &NowGenericHatted,
			/* [1] = */ &NowGenericHatted1Handed,
			/* [2] = */ &NowGenericHatted2Handed
		},
		/* [11] = */ {
			/* [0] = */ &NowGenericLady,
			/* [1] = */ &NowGenericLady1Handed,
			/* [2] = */ &NowGenericLady2Handed
		},
		/* [12] = */ {
			/* [0] = */ &NowGenericLongHaired,
			/* [1] = */ &NowGenericLongHaired1Handed,
			/* [2] = */ &NowGenericLongHaired2Handed
		},
		/* [13] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowGenericMilitary1Handed,
			/* [2] = */ &NowGenericMilitary2Handed
		},
		/* [14] = */ {
			/* [0] = */ &NowGenericOriental,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [15] = */ {
			/* [0] = */ &NowGenericPimp,
			/* [1] = */ &NowGenericPimp1Handed,
			/* [2] = */ &NowGenericPimp2Handed
		},
		/* [16] = */ {
			/* [0] = */ &NowGenericSlob,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [17] = */ {
			/* [0] = */ &NowGenericThug,
			/* [1] = */ &NowGenericThug1Handed,
			/* [2] = */ &NowGenericThug2Handed
		},
		/* [18] = */ {
			/* [0] = */ &NowGenericHipHop,
			/* [1] = */ &NowGenericHipHop1Handed,
			/* [2] = */ &NowGenericHipHop2Handed
		},
		/* [19] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [20] = */ {
			/* [0] = */ &NowSlink,
			/* [1] = */ &NowSlink1Handed,
			/* [2] = */ &NowSlink2Handed
		},
		/* [21] = */ {
			/* [0] = */ &NowCorrigan,
			/* [1] = */ &NowCorrigan1Handed,
			/* [2] = */ &NowCorrigan2Handed
		},
		/* [22] = */ {
			/* [0] = */ &NowBishop,
			/* [1] = */ &NowBishop1Handed,
			/* [2] = */ &NowBishop2Handed
		},
		/* [23] = */ {
			/* [0] = */ &NowCandy,
			/* [1] = */ &NowCandy1Handed,
			/* [2] = */ &NowCandy2Handed
		},
		/* [24] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowRay1Handed,
			/* [2] = */ &NowRay2Handed
		},
		/* [25] = */ {
			/* [0] = */ &NowTheMexican,
			/* [1] = */ &NowTheMexican1Handed,
			/* [2] = */ &NowTheMexican2Handed
		},
		/* [26] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [27] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [28] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [29] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [30] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [31] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [32] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [33] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [34] = */ {
			/* [0] = */ &NowUpperWhite_01,
			/* [1] = */ &NowUpperWhite_011Handed,
			/* [2] = */ &NowUpperWhite_012Handed
		},
		/* [35] = */ {
			/* [0] = */ &NowUpperWhite_02,
			/* [1] = */ &NowUpperWhite_021Handed,
			/* [2] = */ &NowUpperWhite_022Handed
		},
		/* [36] = */ {
			/* [0] = */ &NowLowerWhite_01,
			/* [1] = */ &NowLowerWhite_011Handed,
			/* [2] = */ &NowLowerWhite_012Handed
		},
		/* [37] = */ {
			/* [0] = */ &NowLowerWhite_02,
			/* [1] = */ &NowLowerWhite_021Handed,
			/* [2] = */ &NowLowerWhite_022Handed
		},
		/* [38] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [39] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [40] = */ {
			/* [0] = */ &NowBlack_01,
			/* [1] = */ &NowBlack_011Handed,
			/* [2] = */ &NowBlack_012Handed
		},
		/* [41] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [42] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [43] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [44] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [45] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [46] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [47] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [48] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [49] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [50] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [51] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [52] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [53] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [54] = */ {
			/* [0] = */ &NowBiker_01,
			/* [1] = */ &NowBiker_011Handed,
			/* [2] = */ &NowBiker_012Handed
		},
		/* [55] = */ {
			/* [0] = */ &NowBiker_02,
			/* [1] = */ &NowBiker_021Handed,
			/* [2] = */ &NowBiker_022Handed
		},
		/* [56] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [57] = */ {
			/* [0] = */ &NowCandysGang_01,
			/* [1] = */ &NowCandysGang_011Handed,
			/* [2] = */ &NowCandysGang_012Handed
		},
		/* [58] = */ {
			/* [0] = */ &NowCandysGang_02,
			/* [1] = */ &NowCandysGang_021Handed,
			/* [2] = */ &NowCandysGang_022Handed
		},
		/* [59] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowCandysGang_031Handed,
			/* [2] = */ &NowCandysGang_032Handed
		},
		/* [60] = */ {
			/* [0] = */ &NowCandysGang_04,
			/* [1] = */ &NowCandysGang_041Handed,
			/* [2] = */ &NowCandysGang_042Handed
		},
		/* [61] = */ {
			/* [0] = */ &NowCandysGang_05,
			/* [1] = */ &NowCandysGang_051Handed,
			/* [2] = */ &NowCandysGang_052Handed
		},
		/* [62] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [63] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [64] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [65] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [66] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [67] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [68] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [69] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [70] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [71] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [72] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [73] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [74] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [75] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [76] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [77] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [78] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [79] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [80] = */ {
			/* [0] = */ &NowMiddleBlack_02,
			/* [1] = */ &NowMiddleBlack_021Handed,
			/* [2] = */ &NowMiddleBlack_022Handed
		},
		/* [81] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [82] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [83] = */ {
			/* [0] = */ &NowPimp_01,
			/* [1] = */ &NowPimp_011Handed,
			/* [2] = */ &NowPimp_012Handed
		},
		/* [84] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowPimp_021Handed,
			/* [2] = */ &NowPimp_022Handed
		},
		/* [85] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [86] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [87] = */ {
			/* [0] = */ &NowBusiness_01,
			/* [1] = */ &NowBusiness_011Handed,
			/* [2] = */ &NowBusiness_012Handed
		},
		/* [88] = */ {
			/* [0] = */ &NowBusiness_02,
			/* [1] = */ &NowBusiness_021Handed,
			/* [2] = */ &NowBusiness_022Handed
		},
		/* [89] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [90] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [91] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [92] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [93] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [94] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [95] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [96] = */ {
			/* [0] = */ &NowWorker_01,
			/* [1] = */ &NowWorker_011Handed,
			/* [2] = */ &NowWorker_012Handed
		},
		/* [97] = */ {
			/* [0] = */ &NowWorker_02,
			/* [1] = */ &NowWorker_021Handed,
			/* [2] = */ &NowWorker_022Handed
		},
		/* [98] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [99] = */ {
			/* [0] = */ &NowHooker_01,
			/* [1] = */ &NowHooker_011Handed,
			/* [2] = */ &NowHooker_012Handed
		},
		/* [100] = */ {
			/* [0] = */ &NowHooker_02,
			/* [1] = */ &NowHooker_021Handed,
			/* [2] = */ &NowHooker_022Handed
		},
		/* [101] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [102] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowPoorBlack_011Handed,
			/* [2] = */ NULL
		},
		/* [103] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [104] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [105] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [106] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [107] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [108] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [109] = */ {
			/* [0] = */ &NowChinese,
			/* [1] = */ &NowChinese1Handed,
			/* [2] = */ &NowChinese2Handed
		},
		/* [110] = */ {
			/* [0] = */ &NowChineseF,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [111] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [112] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [113] = */ {
			/* [0] = */ &NowTheDriver,
			/* [1] = */ &NowTheDriver1Handed,
			/* [2] = */ &NowTheDriver2Handed
		},
		/* [114] = */ {
			/* [0] = */ &NowMariaCortez,
			/* [1] = */ &NowMariaCortez1Handed,
			/* [2] = */ &NowMariaCortez2Handed
		},
		/* [115] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowCop011Handed,
			/* [2] = */ &NowCop012Handed
		},
		/* [116] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ &NowCop022Handed
		},
		/* [117] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowCop031Handed,
			/* [2] = */ &NowCop032Handed
		},
		/* [118] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowSwat1Handed,
			/* [2] = */ &NowSwat2Handed
		},
		/* [119] = */ {
			/* [0] = */ &NowUpperWhite_03,
			/* [1] = */ &NowUpperWhite_031Handed,
			/* [2] = */ &NowUpperWhite_032Handed
		},
		/* [120] = */ {
			/* [0] = */ &NowBlack_02,
			/* [1] = */ &NowBlack_021Handed,
			/* [2] = */ &NowBlack_022Handed
		},
		/* [121] = */ {
			/* [0] = */ &NowHispanic_01,
			/* [1] = */ &NowHispanic_011Handed,
			/* [2] = */ &NowHispanic_012Handed
		},
		/* [122] = */ {
			/* [0] = */ &NowHispanic_02,
			/* [1] = */ &NowHispanic_021Handed,
			/* [2] = */ &NowHispanic_022Handed
		},
		/* [123] = */ {
			/* [0] = */ &NowStreetGang_01,
			/* [1] = */ &NowStreetGang_011Handed,
			/* [2] = */ &NowStreetGang_012Handed
		},
		/* [124] = */ {
			/* [0] = */ &NowStreetGang_02,
			/* [1] = */ &NowStreetGang_021Handed,
			/* [2] = */ &NowStreetGang_022Handed
		},
		/* [125] = */ {
			/* [0] = */ &NowStreetGang_03,
			/* [1] = */ &NowStreetGang_031Handed,
			/* [2] = */ &NowStreetGang_032Handed
		},
		/* [126] = */ {
			/* [0] = */ &NowStreetGang_04,
			/* [1] = */ &NowStreetGang_041Handed,
			/* [2] = */ &NowStreetGang_042Handed
		},
		/* [127] = */ {
			/* [0] = */ &NowStreetGang_05,
			/* [1] = */ &NowStreetGang_051Handed,
			/* [2] = */ &NowStreetGang_052Handed
		},
		/* [128] = */ {
			/* [0] = */ &NowCandysRivals_01,
			/* [1] = */ &NowCandysRivals_011Handed,
			/* [2] = */ &NowCandysRivals_012Handed
		},
		/* [129] = */ {
			/* [0] = */ &NowCandysRivals_02,
			/* [1] = */ &NowCandysRivals_021Handed,
			/* [2] = */ &NowCandysRivals_022Handed
		},
		/* [130] = */ {
			/* [0] = */ &NowCandysRivals_03,
			/* [1] = */ &NowCandysRivals_031Handed,
			/* [2] = */ &NowCandysRivals_032Handed
		},
		/* [131] = */ {
			/* [0] = */ &NowCandysRivals_04,
			/* [1] = */ &NowCandysRivals_041Handed,
			/* [2] = */ &NowCandysRivals_042Handed
		},
		/* [132] = */ {
			/* [0] = */ &NowBikerGang_01,
			/* [1] = */ &NowBikerGang_011Handed,
			/* [2] = */ &NowBikerGang_012Handed
		},
		/* [133] = */ {
			/* [0] = */ &NowBikerGang_02,
			/* [1] = */ &NowBikerGang_021Handed,
			/* [2] = */ &NowBikerGang_022Handed
		},
		/* [134] = */ {
			/* [0] = */ &NowBikerGang_03,
			/* [1] = */ &NowBikerGang_031Handed,
			/* [2] = */ &NowBikerGang_032Handed
		},
		/* [135] = */ {
			/* [0] = */ &NowPoorWhiteF,
			/* [1] = */ &NowPoorWhiteF1Handed,
			/* [2] = */ &NowPoorWhiteF2Handed
		},
		/* [136] = */ {
			/* [0] = */ &NowMiddleWhite,
			/* [1] = */ &NowMiddleWhite1Handed,
			/* [2] = */ &NowMiddleWhite2Handed
		},
		/* [137] = */ {
			/* [0] = */ &NowMiddleWhiteF,
			/* [1] = */ &NowMiddleWhiteF1Handed,
			/* [2] = */ &NowMiddleWhiteF2Handed
		},
		/* [138] = */ {
			/* [0] = */ &NowStreetGang01,
			/* [1] = */ &NowStreetGang011Handed,
			/* [2] = */ &NowStreetGang012Handed
		},
		/* [139] = */ {
			/* [0] = */ &NowStreetGang02,
			/* [1] = */ &NowStreetGang021Handed,
			/* [2] = */ &NowStreetGang022Handed
		},
		/* [140] = */ {
			/* [0] = */ &NowTourist_01,
			/* [1] = */ &NowTourist_011Handed,
			/* [2] = */ &NowTourist_012Handed
		},
		/* [141] = */ {
			/* [0] = */ &NowTourist_02,
			/* [1] = */ &NowTourist_021Handed,
			/* [2] = */ &NowTourist_022Handed
		},
		/* [142] = */ {
			/* [0] = */ &NowJogger_01,
			/* [1] = */ &NowJogger_011Handed,
			/* [2] = */ &NowJogger_012Handed
		},
		/* [143] = */ {
			/* [0] = */ &NowJogger_02,
			/* [1] = */ &NowJogger_021Handed,
			/* [2] = */ &NowJogger_022Handed
		},
		/* [144] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [145] = */ {
			/* [0] = */ &NowRichWhite,
			/* [1] = */ &NowRichWhite1Handed,
			/* [2] = */ &NowRichWhite2Handed
		},
		/* [146] = */ {
			/* [0] = */ &NowRichWhiteF,
			/* [1] = */ &NowRichWhiteF1Handed,
			/* [2] = */ NULL
		},
		/* [147] = */ {
			/* [0] = */ &NowHomeless_01,
			/* [1] = */ &NowHomeless_011Handed,
			/* [2] = */ &NowHomeless_012Handed
		},
		/* [148] = */ {
			/* [0] = */ &NowHomeless_02,
			/* [1] = */ &NowHomeless_021Handed,
			/* [2] = */ &NowHomeless_022Handed
		},
		/* [149] = */ {
			/* [0] = */ &NowOfficeWorker_01,
			/* [1] = */ &NowOfficeWorker_011Handed,
			/* [2] = */ &NowOfficeWorker_012Handed
		},
		/* [150] = */ {
			/* [0] = */ &NowOfficeWorker_02,
			/* [1] = */ &NowOfficeWorker_021Handed,
			/* [2] = */ &NowOfficeWorker_022Handed
		},
		/* [151] = */ {
			/* [0] = */ &NowStudent_01,
			/* [1] = */ &NowStudent_011Handed,
			/* [2] = */ &NowStudent_012Handed
		},
		/* [152] = */ {
			/* [0] = */ &NowStudent_02,
			/* [1] = */ &NowStudent_021Handed,
			/* [2] = */ &NowStudent_022Handed
		},
		/* [153] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [154] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		},
		/* [155] = */ {
			/* [0] = */ &NowHitman,
			/* [1] = */ &NowHitman1Handed,
			/* [2] = */ &NowHitman2Handed
		},
		/* [156] = */ {
			/* [0] = */ &NowPoorHispanic,
			/* [1] = */ &NowPoorHispanic1Handed,
			/* [2] = */ &NowPoorHispanic2Handed
		},
		/* [157] = */ {
			/* [0] = */ &NowPoorHispanicF,
			/* [1] = */ &NowPoorHispanicF1Handed,
			/* [2] = */ &NowPoorHispanicF2Handed
		},
		/* [158] = */ {
			/* [0] = */ &NowMiddleBlack,
			/* [1] = */ &NowMiddleBlack1Handed,
			/* [2] = */ &NowMiddleBlack2Handed
		},
		/* [159] = */ {
			/* [0] = */ &NowBlackGang_01,
			/* [1] = */ &NowBlackGang_011Handed,
			/* [2] = */ &NowBlackGang_012Handed
		},
		/* [160] = */ {
			/* [0] = */ &NowBlackGang_02,
			/* [1] = */ &NowBlackGang_021Handed,
			/* [2] = */ &NowBlackGang_022Handed
		},
		/* [161] = */ {
			/* [0] = */ NULL,
			/* [1] = */ &NowPrisonGuard_011Handed,
			/* [2] = */ &NowPrisonGuard_012Handed
		},
		/* [162] = */ {
			/* [0] = */ &NowPrisonGuard_02,
			/* [1] = */ &NowPrisonGuard_021Handed,
			/* [2] = */ &NowPrisonGuard_022Handed
		},
		/* [163] = */ {
			/* [0] = */ &NowTrucker_01,
			/* [1] = */ &NowTrucker_011Handed,
			/* [2] = */ &NowTrucker_012Handed
		},
		/* [164] = */ {
			/* [0] = */ &NowTrucker_02,
			/* [1] = */ &NowTrucker_021Handed,
			/* [2] = */ &NowTrucker_022Handed
		},
		/* [165] = */ {
			/* [0] = */ &NowBusinessF_01,
			/* [1] = */ &NowBusinessF_011Handed,
			/* [2] = */ &NowBusinessF_012Handed
		},
		/* [166] = */ {
			/* [0] = */ &NowBusinessF_02,
			/* [1] = */ &NowBusinessF_021Handed,
			/* [2] = */ &NowBusinessF_022Handed
		},
		/* [167] = */ {
			/* [0] = */ &NowMIB_01,
			/* [1] = */ &NowMIB_011Handed,
			/* [2] = */ &NowMIB_012Handed
		},
		/* [168] = */ {
			/* [0] = */ &NowMIB_02,
			/* [1] = */ &NowMIB_021Handed,
			/* [2] = */ &NowMIB_022Handed
		},
		/* [169] = */ {
			/* [0] = */ &NowMIB_03,
			/* [1] = */ &NowMIB_031Handed,
			/* [2] = */ &NowMIB_032Handed
		},
		/* [170] = */ {
			/* [0] = */ &NowMcbfemale,
			/* [1] = */ &NowMcbfemale1Handed,
			/* [2] = */ &NowMcbfemale2Handed
		},
		/* [171] = */ {
			/* [0] = */ &NowMcbmale,
			/* [1] = */ &NowMcbmale1Handed,
			/* [2] = */ &NowMcbmale2Handed
		},
		/* [172] = */ {
			/* [0] = */ &NowTourist_03,
			/* [1] = */ &NowTourist_031Handed,
			/* [2] = */ &NowTourist_032Handed
		},
		/* [173] = */ {
			/* [0] = */ &NowTourist_04,
			/* [1] = */ &NowTourist_041Handed,
			/* [2] = */ &NowTourist_042Handed
		},
		/* [174] = */ {
			/* [0] = */ NULL,
			/* [1] = */ NULL,
			/* [2] = */ NULL
		}
	}
};

sPerFolder *TheVehicleEnumToHashTable[2][14][3][7] = {
	/* [0] = */ {
		/* [0] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [1] = */ {
			/* [0] = */ {
				/* [0] = */ &ThenSports,
				/* [1] = */ &ThenSportsFrontLeft,
				/* [2] = */ &ThenSportsFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &ThenSports1Handed,
				/* [1] = */ &ThenSports1HandedFrontLeft,
				/* [2] = */ &ThenSports1HandedFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [2] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [3] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [4] = */ {
			/* [0] = */ {
				/* [0] = */ &ThenTruck,
				/* [1] = */ &ThenTruckFrontLeft,
				/* [2] = */ &ThenTruckFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &ThenTruck1Handed,
				/* [1] = */ &ThenTruck1HandedFrontLeft,
				/* [2] = */ &ThenTruck1HandedFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [5] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [6] = */ {
			/* [0] = */ {
				/* [0] = */ &ThenSportsBike,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &ThenSportsBike1Handed,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [7] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [8] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [9] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [10] = */ {
			/* [0] = */ {
				/* [0] = */ &ThenGenericVehicle,
				/* [1] = */ &ThenGenericVehicleFrontLeft,
				/* [2] = */ &ThenGenericVehicleFrontRight,
				/* [3] = */ &ThenGenericVehicleRearLeft,
				/* [4] = */ &ThenGenericVehicleRearRight,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &ThenGenericVehicle1Handed,
				/* [1] = */ &ThenGenericVehicle1HandedFrontLeft,
				/* [2] = */ &ThenGenericVehicle1HandedFrontRight,
				/* [3] = */ &ThenGenericVehicle1HandedRearLeft,
				/* [4] = */ &ThenGenericVehicle1HandedRearRight,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [11] = */ {
			/* [0] = */ {
				/* [0] = */ &ThenFwd,
				/* [1] = */ &ThenFwdFrontLeft,
				/* [2] = */ &ThenFwdFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &ThenFwd1Handed,
				/* [1] = */ &ThenFwd1HandedFrontLeft,
				/* [2] = */ &ThenFwd1HandedFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [12] = */ {
			/* [0] = */ {
				/* [0] = */ &ThenMotocross,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &ThenMotocross1Handed,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [13] = */ {
			/* [0] = */ {
				/* [0] = */ &ThenChopper,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &ThenChopper1Handed,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		}
	},
	/* [1] = */ {
		/* [0] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [1] = */ {
			/* [0] = */ {
				/* [0] = */ &NowSports,
				/* [1] = */ &NowSportsFrontLeft,
				/* [2] = */ &NowSportsFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &NowSports1Handed,
				/* [1] = */ &NowSports1HandedFrontLeft,
				/* [2] = */ &NowSports1HandedFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [2] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [3] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [4] = */ {
			/* [0] = */ {
				/* [0] = */ &NowTruck,
				/* [1] = */ &NowTruckFrontLeft,
				/* [2] = */ &NowTruckFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ &NowTruckBackLeft,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &NowTruck1Handed,
				/* [1] = */ &NowTruck1HandedFrontLeft,
				/* [2] = */ &NowTruck1HandedFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [5] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [6] = */ {
			/* [0] = */ {
				/* [0] = */ &NowSportsBike,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &NowSportsBike1Handed,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [7] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [8] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [9] = */ {
			/* [0] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [10] = */ {
			/* [0] = */ {
				/* [0] = */ &NowGenericVehicle,
				/* [1] = */ &NowGenericVehicleFrontLeft,
				/* [2] = */ &NowGenericVehicleFrontRight,
				/* [3] = */ &NowGenericVehicleRearLeft,
				/* [4] = */ &NowGenericVehicleRearRight,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &NowGenericVehicle1Handed,
				/* [1] = */ &NowGenericVehicle1HandedFrontLeft,
				/* [2] = */ &NowGenericVehicle1HandedFrontRight,
				/* [3] = */ &NowGenericVehicle1HandedRearLeft,
				/* [4] = */ &NowGenericVehicle1HandedRearRight,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [11] = */ {
			/* [0] = */ {
				/* [0] = */ &NowFwd,
				/* [1] = */ &NowFwdFrontLeft,
				/* [2] = */ &NowFwdFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &NowFwd1Handed,
				/* [1] = */ &NowFwd1HandedFrontLeft,
				/* [2] = */ &NowFwd1HandedFrontRight,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [12] = */ {
			/* [0] = */ {
				/* [0] = */ &NowMotocross,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &NowMotocross1Handed,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		},
		/* [13] = */ {
			/* [0] = */ {
				/* [0] = */ &NowChopper,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [1] = */ {
				/* [0] = */ &NowChopper1Handed,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			},
			/* [2] = */ {
				/* [0] = */ NULL,
				/* [1] = */ NULL,
				/* [2] = */ NULL,
				/* [3] = */ NULL,
				/* [4] = */ NULL,
				/* [5] = */ NULL,
				/* [6] = */ NULL
			}
		}
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
