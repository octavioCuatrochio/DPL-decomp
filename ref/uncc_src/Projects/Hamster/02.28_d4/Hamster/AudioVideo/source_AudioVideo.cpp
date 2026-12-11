// STATUS: NOT STARTED

#include "source_AudioVideo.h"

enum ERPCMode {
	eRPC_WAIT = 0,
	eRPC_NOWAIT = 1,
	eRPC_NOWBDC = 128
};

// warning: multiple differing types with the same name (enum constant not equal)
enum ECmd {
	REQ_SEEK = 0,
	REQ_READ = 1,
	REQ_READIOP = 2,
	REQ_SENDIOP = 3,
	REQ_WAITIOP = 4,
	REQ_INCPTR = 5,
	REQ_FUNC = 6
};

struct SBN_HEADER {
	uint32 magic;
	float fVersion;
	unsigned int offsets[12];
};

struct SHamsterObject_InCage<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles,ECageType_Subtitles> {
	SHamsterObject_InCage<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles,ECageType_Subtitles>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles>,hamster::SHamsterObject_InCage<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles,ECageType_Subtitles> > : SHamsterObject_InCage<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles,ECageType_Subtitles> {
};

struct CHamsterObject<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles,ECageType_Subtitles> : iif_c<false,hamster::SHamsterObject_OnHeap<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles>,hamster::SHamsterObject_InCage<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles,ECageType_Subtitles> > {
};

struct CFactory<CSubtitles,EFactoryType_Subtitles,ECageType_Subtitles> : CHamsterObject<CSubtitles,hamster::EFactoryType,EFactoryType_Subtitles,CSubtitles,ECageType_Subtitles> {
};

struct SHamsterObject_OnHeap<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem> {
	SHamsterObject_OnHeap<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem>,hamster::SHamsterObject_InCage<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem,ECageType_End> > : SHamsterObject_OnHeap<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem> {
};

struct CHamsterObject<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem>,hamster::SHamsterObject_InCage<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem,ECageType_End> > {
};

struct CSingleton<CMusicSystem,ESingletonType_MusicSystem,ECageType_End> : CHamsterObject<CMusicSystem,hamster::ESingletonType,ESingletonType_MusicSystem,CMusicSystem,ECageType_End> {
};

enum ESoundSource {
	SoundSource_SOUNDFX = 0,
	SoundSource_VOCALS = 1,
	SoundSource_MUSIC = 2,
	SoundSource_MASTER = 3,
	NUM_SOUND_SOURCES = 4
};

enum EChannelMode {
	MODE_2D = 0,
	MODE_3D = 1,
	MODE_VOCAL = 2,
	MODE_MUSIC = 3,
	MODE_NULL = 4
};

struct SHamsterObject_OnHeap<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem> {
	SHamsterObject_OnHeap<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem>,hamster::SHamsterObject_InCage<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem,ECageType_End> > : SHamsterObject_OnHeap<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem> {
};

struct CHamsterObject<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem>,hamster::SHamsterObject_InCage<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem,ECageType_End> > {
};

struct CSingleton<CSoundSystem,ESingletonType_SoundSystem,ECageType_End> : CHamsterObject<CSoundSystem,hamster::ESingletonType,ESingletonType_SoundSystem,CSoundSystem,ECageType_End> {
};

struct SHamsterObject_InCage<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie,ECageType_Movies> {
	SHamsterObject_InCage<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie,ECageType_Movies>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie>,hamster::SHamsterObject_InCage<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie,ECageType_Movies> > : SHamsterObject_InCage<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie,ECageType_Movies> {
};

struct CHamsterObject<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie,ECageType_Movies> : iif_c<false,hamster::SHamsterObject_OnHeap<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie>,hamster::SHamsterObject_InCage<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie,ECageType_Movies> > {
};

struct CFactory<CMovie,EFactoryType_Movie,ECageType_Movies> : CHamsterObject<CMovie,hamster::EFactoryType,EFactoryType_Movie,CMovie,ECageType_Movies> {
};

struct SHamsterObject_OnHeap<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer> {
	SHamsterObject_OnHeap<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer>,hamster::SHamsterObject_InCage<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer,ECageType_End> > : SHamsterObject_OnHeap<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer> {
};

struct CHamsterObject<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer>,hamster::SHamsterObject_InCage<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer,ECageType_End> > {
};

struct CSingleton<CCDPlayer,ESingletonType_CDPlayer,ECageType_End> : CHamsterObject<CCDPlayer,hamster::ESingletonType,ESingletonType_CDPlayer,CCDPlayer,ECageType_End> {
};

struct SHamsterObject_OnHeap<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic> {
	SHamsterObject_OnHeap<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic>,hamster::SHamsterObject_InCage<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic,ECageType_End> > : SHamsterObject_OnHeap<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic> {
};

struct CHamsterObject<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic>,hamster::SHamsterObject_InCage<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic,ECageType_End> > {
};

struct CSingleton<CMusic,ESingletonType_Music,ECageType_End> : CHamsterObject<CMusic,hamster::ESingletonType,ESingletonType_Music,CMusic,ECageType_End> {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CMusic::REQUEST,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	REQUEST& operator*();
	REQUEST* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<CMusic::REQUEST, 24, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct SHamsterObject_OnHeap<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound> {
	SHamsterObject_OnHeap<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound>,hamster::SHamsterObject_InCage<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound,ECageType_End> > : SHamsterObject_OnHeap<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound> {
};

struct CHamsterObject<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound>,hamster::SHamsterObject_InCage<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound,ECageType_End> > {
};

struct CSingleton<CSound,ESingletonType_Sound,ECageType_End> : CHamsterObject<CSound,hamster::ESingletonType,ESingletonType_Sound,CSound,ECageType_End> {
};

VolumeTable CSoundChannel::m_PL2Volumes[360];
VolumeTable CSoundChannel::m_StereoVolumes[181];

unsigned char CSoundChannel::m_StereoAngleLookup[360] = {
	/* [0] = */ 90,
	/* [1] = */ 91,
	/* [2] = */ 92,
	/* [3] = */ 93,
	/* [4] = */ 94,
	/* [5] = */ 95,
	/* [6] = */ 96,
	/* [7] = */ 97,
	/* [8] = */ 98,
	/* [9] = */ 99,
	/* [10] = */ 100,
	/* [11] = */ 101,
	/* [12] = */ 102,
	/* [13] = */ 103,
	/* [14] = */ 104,
	/* [15] = */ 105,
	/* [16] = */ 106,
	/* [17] = */ 107,
	/* [18] = */ 108,
	/* [19] = */ 109,
	/* [20] = */ 110,
	/* [21] = */ 111,
	/* [22] = */ 112,
	/* [23] = */ 113,
	/* [24] = */ 114,
	/* [25] = */ 115,
	/* [26] = */ 116,
	/* [27] = */ 117,
	/* [28] = */ 118,
	/* [29] = */ 119,
	/* [30] = */ 120,
	/* [31] = */ 121,
	/* [32] = */ 122,
	/* [33] = */ 123,
	/* [34] = */ 124,
	/* [35] = */ 125,
	/* [36] = */ 126,
	/* [37] = */ 127,
	/* [38] = */ 128,
	/* [39] = */ 129,
	/* [40] = */ 130,
	/* [41] = */ 131,
	/* [42] = */ 132,
	/* [43] = */ 133,
	/* [44] = */ 134,
	/* [45] = */ 135,
	/* [46] = */ 136,
	/* [47] = */ 137,
	/* [48] = */ 138,
	/* [49] = */ 139,
	/* [50] = */ 140,
	/* [51] = */ 141,
	/* [52] = */ 142,
	/* [53] = */ 143,
	/* [54] = */ 144,
	/* [55] = */ 145,
	/* [56] = */ 146,
	/* [57] = */ 147,
	/* [58] = */ 148,
	/* [59] = */ 149,
	/* [60] = */ 150,
	/* [61] = */ 151,
	/* [62] = */ 152,
	/* [63] = */ 153,
	/* [64] = */ 154,
	/* [65] = */ 155,
	/* [66] = */ 156,
	/* [67] = */ 157,
	/* [68] = */ 158,
	/* [69] = */ 159,
	/* [70] = */ 160,
	/* [71] = */ 161,
	/* [72] = */ 162,
	/* [73] = */ 163,
	/* [74] = */ 164,
	/* [75] = */ 165,
	/* [76] = */ 166,
	/* [77] = */ 167,
	/* [78] = */ 168,
	/* [79] = */ 169,
	/* [80] = */ 170,
	/* [81] = */ 171,
	/* [82] = */ 172,
	/* [83] = */ 173,
	/* [84] = */ 174,
	/* [85] = */ 175,
	/* [86] = */ 176,
	/* [87] = */ 177,
	/* [88] = */ 178,
	/* [89] = */ 179,
	/* [90] = */ 180,
	/* [91] = */ 179,
	/* [92] = */ 178,
	/* [93] = */ 177,
	/* [94] = */ 176,
	/* [95] = */ 175,
	/* [96] = */ 174,
	/* [97] = */ 173,
	/* [98] = */ 172,
	/* [99] = */ 171,
	/* [100] = */ 170,
	/* [101] = */ 169,
	/* [102] = */ 168,
	/* [103] = */ 167,
	/* [104] = */ 166,
	/* [105] = */ 165,
	/* [106] = */ 164,
	/* [107] = */ 163,
	/* [108] = */ 162,
	/* [109] = */ 161,
	/* [110] = */ 160,
	/* [111] = */ 159,
	/* [112] = */ 158,
	/* [113] = */ 157,
	/* [114] = */ 156,
	/* [115] = */ 155,
	/* [116] = */ 154,
	/* [117] = */ 153,
	/* [118] = */ 152,
	/* [119] = */ 151,
	/* [120] = */ 150,
	/* [121] = */ 149,
	/* [122] = */ 148,
	/* [123] = */ 147,
	/* [124] = */ 146,
	/* [125] = */ 145,
	/* [126] = */ 144,
	/* [127] = */ 143,
	/* [128] = */ 142,
	/* [129] = */ 141,
	/* [130] = */ 140,
	/* [131] = */ 139,
	/* [132] = */ 138,
	/* [133] = */ 137,
	/* [134] = */ 136,
	/* [135] = */ 135,
	/* [136] = */ 134,
	/* [137] = */ 133,
	/* [138] = */ 132,
	/* [139] = */ 131,
	/* [140] = */ 130,
	/* [141] = */ 129,
	/* [142] = */ 128,
	/* [143] = */ 127,
	/* [144] = */ 126,
	/* [145] = */ 125,
	/* [146] = */ 124,
	/* [147] = */ 123,
	/* [148] = */ 122,
	/* [149] = */ 121,
	/* [150] = */ 120,
	/* [151] = */ 119,
	/* [152] = */ 118,
	/* [153] = */ 117,
	/* [154] = */ 116,
	/* [155] = */ 115,
	/* [156] = */ 114,
	/* [157] = */ 113,
	/* [158] = */ 112,
	/* [159] = */ 111,
	/* [160] = */ 110,
	/* [161] = */ 109,
	/* [162] = */ 108,
	/* [163] = */ 107,
	/* [164] = */ 106,
	/* [165] = */ 105,
	/* [166] = */ 104,
	/* [167] = */ 103,
	/* [168] = */ 102,
	/* [169] = */ 101,
	/* [170] = */ 100,
	/* [171] = */ 99,
	/* [172] = */ 98,
	/* [173] = */ 97,
	/* [174] = */ 96,
	/* [175] = */ 95,
	/* [176] = */ 94,
	/* [177] = */ 93,
	/* [178] = */ 92,
	/* [179] = */ 91,
	/* [180] = */ 90,
	/* [181] = */ 89,
	/* [182] = */ 88,
	/* [183] = */ 87,
	/* [184] = */ 86,
	/* [185] = */ 85,
	/* [186] = */ 84,
	/* [187] = */ 83,
	/* [188] = */ 82,
	/* [189] = */ 81,
	/* [190] = */ 80,
	/* [191] = */ 79,
	/* [192] = */ 78,
	/* [193] = */ 77,
	/* [194] = */ 76,
	/* [195] = */ 75,
	/* [196] = */ 74,
	/* [197] = */ 73,
	/* [198] = */ 72,
	/* [199] = */ 71,
	/* [200] = */ 70,
	/* [201] = */ 69,
	/* [202] = */ 68,
	/* [203] = */ 67,
	/* [204] = */ 66,
	/* [205] = */ 65,
	/* [206] = */ 64,
	/* [207] = */ 63,
	/* [208] = */ 62,
	/* [209] = */ 61,
	/* [210] = */ 60,
	/* [211] = */ 59,
	/* [212] = */ 58,
	/* [213] = */ 57,
	/* [214] = */ 56,
	/* [215] = */ 55,
	/* [216] = */ 54,
	/* [217] = */ 53,
	/* [218] = */ 52,
	/* [219] = */ 51,
	/* [220] = */ 50,
	/* [221] = */ 49,
	/* [222] = */ 48,
	/* [223] = */ 47,
	/* [224] = */ 46,
	/* [225] = */ 45,
	/* [226] = */ 44,
	/* [227] = */ 43,
	/* [228] = */ 42,
	/* [229] = */ 41,
	/* [230] = */ 40,
	/* [231] = */ 39,
	/* [232] = */ 38,
	/* [233] = */ 37,
	/* [234] = */ 36,
	/* [235] = */ 35,
	/* [236] = */ 34,
	/* [237] = */ 33,
	/* [238] = */ 32,
	/* [239] = */ 31,
	/* [240] = */ 30,
	/* [241] = */ 29,
	/* [242] = */ 28,
	/* [243] = */ 27,
	/* [244] = */ 26,
	/* [245] = */ 25,
	/* [246] = */ 24,
	/* [247] = */ 23,
	/* [248] = */ 22,
	/* [249] = */ 21,
	/* [250] = */ 20,
	/* [251] = */ 19,
	/* [252] = */ 18,
	/* [253] = */ 17,
	/* [254] = */ 16,
	/* [255] = */ 15,
	/* [256] = */ 14,
	/* [257] = */ 13,
	/* [258] = */ 12,
	/* [259] = */ 11,
	/* [260] = */ 10,
	/* [261] = */ 9,
	/* [262] = */ 8,
	/* [263] = */ 7,
	/* [264] = */ 6,
	/* [265] = */ 5,
	/* [266] = */ 4,
	/* [267] = */ 3,
	/* [268] = */ 2,
	/* [269] = */ 1,
	/* [270] = */ 0,
	/* [271] = */ 1,
	/* [272] = */ 2,
	/* [273] = */ 3,
	/* [274] = */ 4,
	/* [275] = */ 5,
	/* [276] = */ 6,
	/* [277] = */ 7,
	/* [278] = */ 8,
	/* [279] = */ 9,
	/* [280] = */ 10,
	/* [281] = */ 11,
	/* [282] = */ 12,
	/* [283] = */ 13,
	/* [284] = */ 14,
	/* [285] = */ 15,
	/* [286] = */ 16,
	/* [287] = */ 17,
	/* [288] = */ 18,
	/* [289] = */ 19,
	/* [290] = */ 20,
	/* [291] = */ 21,
	/* [292] = */ 22,
	/* [293] = */ 23,
	/* [294] = */ 24,
	/* [295] = */ 25,
	/* [296] = */ 26,
	/* [297] = */ 27,
	/* [298] = */ 28,
	/* [299] = */ 29,
	/* [300] = */ 30,
	/* [301] = */ 31,
	/* [302] = */ 32,
	/* [303] = */ 33,
	/* [304] = */ 34,
	/* [305] = */ 35,
	/* [306] = */ 36,
	/* [307] = */ 37,
	/* [308] = */ 38,
	/* [309] = */ 39,
	/* [310] = */ 40,
	/* [311] = */ 41,
	/* [312] = */ 42,
	/* [313] = */ 43,
	/* [314] = */ 44,
	/* [315] = */ 45,
	/* [316] = */ 46,
	/* [317] = */ 47,
	/* [318] = */ 48,
	/* [319] = */ 49,
	/* [320] = */ 50,
	/* [321] = */ 51,
	/* [322] = */ 52,
	/* [323] = */ 53,
	/* [324] = */ 54,
	/* [325] = */ 55,
	/* [326] = */ 56,
	/* [327] = */ 57,
	/* [328] = */ 58,
	/* [329] = */ 59,
	/* [330] = */ 60,
	/* [331] = */ 61,
	/* [332] = */ 62,
	/* [333] = */ 63,
	/* [334] = */ 64,
	/* [335] = */ 65,
	/* [336] = */ 66,
	/* [337] = */ 67,
	/* [338] = */ 68,
	/* [339] = */ 69,
	/* [340] = */ 70,
	/* [341] = */ 71,
	/* [342] = */ 72,
	/* [343] = */ 73,
	/* [344] = */ 74,
	/* [345] = */ 75,
	/* [346] = */ 76,
	/* [347] = */ 77,
	/* [348] = */ 78,
	/* [349] = */ 79,
	/* [350] = */ 80,
	/* [351] = */ 81,
	/* [352] = */ 82,
	/* [353] = */ 83,
	/* [354] = */ 84,
	/* [355] = */ 85,
	/* [356] = */ 86,
	/* [357] = */ 87,
	/* [358] = */ 88,
	/* [359] = */ 89
};

__vtbl_ptr_type CSound virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSound::~CSound,
		/* .__delta2 = */ -10336
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSound::Step,
		/* .__delta2 = */ -9160
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSoundChannel virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSoundChannel::~CSoundChannel,
		/* .__delta2 = */ 1040
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CBankLoader virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBankLoader::~CBankLoader,
		/* .__delta2 = */ 144
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBankLoader::AreYouDoneYet,
		/* .__delta2 = */ -18888
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSubtitles virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSubtitles::~CSubtitles,
		/* .__delta2 = */ -6168
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSubtitles::AreYouDoneYet,
		/* .__delta2 = */ -6080
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMovie::IGetMovieDetails virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMovie::~CMovie,
		/* .__delta2 = */ -2392
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CMovie::GetMovieDetails,
		/* .__delta2 = */ -1784
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMovie virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMovie::~CMovie,
		/* .__delta2 = */ -2392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMovie::NextMovieFrame,
		/* .__delta2 = */ -24088
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CMusic virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMusic::~CMusic,
		/* .__delta2 = */ -22072
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CMusic::Step,
		/* .__delta2 = */ -21568
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CIOPFile virtual table[12] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::~CIOPFile,
		/* .__delta2 = */ -3296
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::Open,
		/* .__delta2 = */ -3200
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::Close,
		/* .__delta2 = */ -3184
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::Read,
		/* .__delta2 = */ 27320
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::Seek,
		/* .__delta2 = */ 27328
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::GetSize,
		/* .__delta2 = */ 27336
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::HasIOCompleted,
		/* .__delta2 = */ -3168
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::ReadIOP,
		/* .__delta2 = */ -3152
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::EndOfFile,
		/* .__delta2 = */ 27344
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CIOPFile::SetHighPriority,
		/* .__delta2 = */ 27352
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CBuffer virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBuffer::SetBufferPointer,
		/* .__delta2 = */ 27216
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBuffer::SetBufferRefreshed,
		/* .__delta2 = */ 27232
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBuffer::GetBufferBytesRemaining,
		/* .__delta2 = */ 27248
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBuffer::GetBufferPointer,
		/* .__delta2 = */ 27264
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CBuffer::GetBufferBytes,
		/* .__delta2 = */ 27272
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::~ITimeFrame,
		/* .__delta2 = */ -13088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CSubtitles,EFactoryType_Subtitles,ECageType_Subtitles> factory_Subtitles;
CSingleton<CMusicSystem,ESingletonType_MusicSystem,ECageType_End> singleton_MusicSystem;
CSingleton<CSoundSystem,ESingletonType_SoundSystem,ECageType_End> singleton_SoundSystem;
CRPCManager g_cRPCManager;
CFactory<CMovie,EFactoryType_Movie,ECageType_Movies> factory_Movie;
CSingleton<CCDPlayer,ESingletonType_CDPlayer,ECageType_End> singleton_CDPlayer;
CSingleton<CMusic,ESingletonType_Music,ECageType_End> singleton_Music;
CSingleton<CSound,ESingletonType_Sound,ECageType_End> singleton_Sound;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CSubtitles::Initialise(CAutoPtr<IGetMovieDetails,int> piMovie, char *szSBN, char *szTXT) {
	int size;
	CSubtitles *pToCopy;
	CSubtitles *from;
	CSubtitles *p;
	ITask *from;
}

bool CSubtitles::InitialiseFromMemory(CAutoPtr<IGetMovieDetails,int> piMovie, void *pSBN, void *pTXT) {}

bool CSubtitles::Release() {}

void CSubtitles::Draw(CAutoPtr<IViewport,int> piViewport) {
	SMovieDetails md;
	uint32 line;
	SBN_BLOCK *pBlock;
	float begin;
	float end;
}

void CSubtitles::AddSubtitle(CAutoPtr<IViewport,int> piViewport, SUBTITLE *pSub, uint32 line, float time) {
	int lang;
	FontSpecs fs;
	int effects;
	MAv2 dimensions;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	float factor;
	SSpriteInstance instance;
	Sprite sprite;
	uint128_t t1;
	uint128_t t2;
}

CMusicSystem* CMusicSystem::CMusicSystem() {
	CAutoPtr<IMusic,int> *this;
	creator_function_return_type p;
	CAutoPtr<IMusic,int> *this;
	creator_function_return_type p;
}

void CMusicSystem::Step() {
	CAutoPtr<IMusic,int> *this;
	CMusicSystem *this;
	CAutoPtr<IMusic,int> *this;
	CMusicSystem *this;
	CAutoPtr<IMusic,int> *this;
}

CSoundSystem* CSoundSystem::CSoundSystem() {
	creator_function_return_type p;
}

void CSoundSystem::KillOff() {
	CSoundSystem *this;
	int i;
	int i;
	int i;
}

CRPCClient* CRPCManager::GetClient(uint32 requestID) {
	uint32 requestID;
	int i;
}

CMovie* CMovie::CMovie() {
	INextMovieFrame *this;
	IInterface *this;
	creator_function_return_type p;
}

bool CMovie::Open(char *szFilename) {
	uint32 i;
	uint32 bufferSize;
	int i;
	int i;
}

bool CMovie::Step() {
	CIOPBuffer *this;
	uint32 bufferSize;
	CIOPBuffer *this;
	CIOPBuffer *this;
	uint32 size;
	char *pIOPData;
	CIOPFile *this;
	void *addr;
	uint32 length;
}

void CMovie::NextMovieFrame(CAutoPtr<IMovieDecoder,int> piDecoder) {
	uint32 size;
	SMovieInfo mi;
	char *buf;
	int i;
}

void CMovie::Reset() {
	int i;
	int i;
	CMovie *this;
}

bool CMovie::GetSpoolData(void *pData, uint32 dataSize) {
	uint32 bytesLeft;
	uint32 nextBuffer;
	bool ret;
	CIOPBuffer *this;
	CIOPBuffer *this;
	CIOPBuffer *this;
	CIOPBuffer *this;
	CIOPBuffer *this;
	void *pData;
	uint32 dataSize;
	CIOPBuffer *this;
	uint32 dataSize;
	CIOPBuffer *this;
	void *pData;
	CIOPBuffer *this;
	CIOPBuffer *this;
	void *pData;
	uint32 dataSize;
	CIOPBuffer *this;
	uint32 dataSize;
}

CMusic* CMusic::CMusic() {
	ITimeFrame *this;
	IInterface *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	queue<CMusic::REQUEST,fuz::fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> > *this;
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> *this;
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> *this;
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> *this;
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> *this;
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> *this;
	creator_function_return_type p;
}

void CMusic::~CMusic(int __in_chrg) {
	SHamsterDelete d;
	fixed_list_iterator<fuz::fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ITimeFrame *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CMusic::Reset() {
	CRPCClient *this;
}

void CMusic::Step() {
	CRPCClient *this;
	void *recvData;
	CRPCClient *this;
}

void CMusic::CheckFunc() {
	CRPCClient *this;
	void *sendData;
	CMusic *this;
	CRPCClient *this;
	CRPCClient *this;
	void *sendData;
}

void CMusic::QueueRequest(ECmd cmd, uint32 arg1, uint32 arg2) {
	REQUEST req;
	queue<CMusic::REQUEST,fuz::fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> > *this;
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CMusic::REQUEST,24,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CMusic::REQUEST,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<CMusic::REQUEST,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CMusic::REQUEST,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void CMusic::HandleRequests(bool bUrgent) {
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	CRPCClient *this;
	ERPCMode mode;
	uint32 command;
	CRPCClient *this;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
}

bool CBankLoader::Initialise(char *szFilename) {
	creator_function_return_type p;
}

void CBankLoader::Release() {
	int i;
	SHamsterDelete d;
}

bool CBankLoader::LoadBank(int bankID) {
	int length;
	CBankLoader *pToCopy;
	CBankLoader *from;
	CBankLoader *p;
	ITaskParam *from;
}

bool CBankLoader::AreYouDoneYet(int bankID) {
	CRPCClient *this;
	uint32 command;
	uint32 value;
	CRPCClient *this;
	CRPCClient *this;
	CRPCClient *this;
	sceSifDmaData sd;
	CRPCClient *this;
	CRPCClient *this;
	uint32 value;
}

bool CSoundChannel::Allocate(EChannelMode mode, int32 bank, int32 sample) {
	CSoundChannel *this;
	uint128_t t1;
	uint128_t t2;
	CSound *this;
}

void CSoundChannel::Update() {
	float len;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal result;
	float interim;
	MAreal s;
	MAreal dummy;
	MAreal result;
	float &__b;
	CSoundChannel *this;
	int &__a;
	int &__b;
}

void CSoundChannel::DoStuff() {
	CSoundChannel *this;
	CSoundChannel *this;
	CSoundChannel *this;
	CSoundChannel *this;
	CSoundChannel *this;
	CSound *this;
	CSoundChannel *this;
	CSound *this;
}

bool CSoundChannel::ChangeLoopingSample(int sample) {}

void CSoundChannel::CalculateVolume() {
	float t;
	ESoundMode mode;
	CSound *this;
	float ftmp;
	int itmp;
	float v1;
	float v2;
	float dist;
	float angle;
	int iAng;
	MAreal result;
	MAreal result;
	MAreal x;
	MAreal x;
	int ang[2];
	int currSide;
	int front;
	int rear;
	float vol[2];
	int ang;
	CSoundChannel *this;
	int volume;
	CSoundChannel *this;
	int volume;
	CSoundChannel *this;
	int volume;
	CSoundChannel *this;
	int volume;
}

float CSoundChannel::VolumeFromDistance(float volume, MAv4 &pos, MAv4 &ear, float &dist, int &angle) {
	float distance;
	float fade;
	MAreal result;
	CSound *this;
	float closeness;
}

void CSoundChannel::LostHWChannel() {
	CSoundChannel *this;
	CSoundChannel *this;
}

void CCmdPacket::AddCommand(int cmd) {
	int i;
	int prmCnt;
	int *pt;
}

int8* CCmdPacket::Step() {
	int32 *pt;
	CRPCClient *this;
	void *sendData;
	void *recvData;
}

CSound* CSound::CSound() {
	ITimeFrame *this;
	IInterface *this;
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	CCmdPacket *this;
}

void CSound::~CSound(int __in_chrg) {
	CCmdPacket *this;
	SSifDataBuffer *this;
	ITimeFrame *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CSound::Initialise() {
	CCmdPacket *this;
	CRPCClient *pRPC;
	CRPCClient *this;
	uint128_t t1;
	uint128_t t2;
	uint i;
	CSound *pObj;
}

void CSound::SetCameraMatrix(MAm4 *pCameraMatrix, MAv4 *pCameraVelocity) {
	MAv4 tmp;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAreal x;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void CSound::Step() {
	int8 *pData;
	bool volOverride;
	int i;
	int i;
}

bool CSound::SetReverb(EReverbMode mode, float fDepth, float fDelay, float fFeedback) {
	int depth;
	int delay;
	int feedback;
}

CAutoPtr<ISound2D,int> CSound::Get2DChannel(int bank, int sample) {
	int lastCnl;
	uint lastPri;
	int i;
	CSoundChannel *this;
	CSoundChannel *pToCopy;
	CSoundChannel *from;
	CSoundChannel *p;
	CSoundChannel *from;
}

CAutoPtr<ISound3D,int> CSound::Get3DChannel(int bank, int sample) {
	int lastCnl;
	uint lastPri;
	int i;
	CSoundChannel *this;
	CSoundChannel *pToCopy;
	CSoundChannel *from;
	CSoundChannel *p;
	CSoundChannel *from;
}

CAutoPtr<ISound2D,int> CSound::GetVocalChannel(int bank, int sample, bool bStopExisting) {}

CAutoPtr<ISound2D,int> CSound::GetMusicChannel(int bank, int sample) {
	int lastCnl;
	uint lastPri;
	int i;
	CSoundChannel *this;
	CSoundChannel *pToCopy;
	CSoundChannel *from;
	CSoundChannel *p;
	CSoundChannel *from;
}

int CSound::GetFreeChannel(CSoundChannel *pOwner, uint priority, bool looping) {
	int i;
	int cnl;
	uint lastpri;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint i;
}

void ITimeFrame::~ITimeFrame(int __in_chrg) {
	IInterface *this;
	int __in_chrg;
}

void ITimeFrame::TimeUpdate() {}

void CBuffer::SetBufferPointer(void *pBuffer) {}

void CBuffer::SetBufferRefreshed(uint32 bufferSize) {}

uint32 CBuffer::GetBufferBytesRemaining() {}

void* CBuffer::GetBufferPointer() {}

void* CBuffer::GetBufferBytes(uint32 dataSize) {}

bool CIOPFile::Read(void *addr, uint32 length) {}

int32 CIOPFile::Seek(int32 offset, SEEKMODE mode) {}

int32 CIOPFile::GetSize() {}

bool CIOPFile::EndOfFile() {}

void CIOPFile::SetHighPriority() {}

uint32 CIOPFile::GetWriteSize() {}

void CIOPFile::SetCompleted() {}

bool CMusic::IsPlaying() {}

float CMusic::GetVolume() {}

void CSubtitles::EnableSubtitles(bool bSubtitle) {}

void CSubtitles::EnableTextBox(bool bDrawBox) {}

CSubtitles* CSubtitles::CSubtitles() {
	ITask *this;
	IInterface *this;
	uint32 line;
}

void CSubtitles::~CSubtitles(int __in_chrg) {
	ITask *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CSubtitles::AreYouDoneYet() {
	SBN_HEADER *pHeader;
}

float CSubtitles::FrameToTime(int frame) {}

float CSubtitles::GetY(uint32 line) {
	float ystep;
}

void CMusicSystem::~CMusicSystem(int __in_chrg) {
	CAutoPtr<IMusic,int> *this;
}

void CMusicSystem::SetPlayList(SPlayList *pList) {}

void CMusicSystem::SetVolume(float fVolume) {}

void CMusicSystem::Play(bool bRandomOffset) {
	CAutoPtr<IMusic,int> *this;
}

void CMusicSystem::Stop() {
	CAutoPtr<IMusic,int> *this;
}

void CMusicSystem::Pause() {
	CAutoPtr<IMusic,int> *this;
}

void CMusicSystem::UnPause() {
	CAutoPtr<IMusic,int> *this;
}

void CMusicSystem::NextTrack() {
	CAutoPtr<IMusic,int> *this;
}

void CMusicSystem::PrevTrack() {
	CAutoPtr<IMusic,int> *this;
}

bool CMusicSystem::UpdateTrack() {
	uint8 index;
}

bool CSoundChannel::InUse() {}

bool CSoundChannel::IsLooping() {}

bool CSoundChannel::IsPaused() {}

bool CSoundChannel::IsReserved() {}

uint8 CSoundChannel::GetPriority() {}

void CSoundChannel::ForcePitchUpdate() {}

void CSoundChannel::ForceVolumeUpdate() {}

int CSoundChannel::MakePS2Volume(int volume, bool negate) {}

void CSoundChannel::SetPosition(MAv4 *pPos) {}

void CSoundChannel::SetVelocity(MAv4 *pVel) {}

ESoundMode CSound::GetOutputMode() {}

bool CSound::SetHeadphones() {}

void CSoundSystem::~CSoundSystem(int __in_chrg) {}

bool CSoundSystem::Initialise(char *szFilename) {}

void CSoundSystem::Release() {}

bool CSoundSystem::SetDevice(int iDevice, int iMixerRate, bool bWantEAX) {
	bool ret;
}

bool CSoundSystem::LoadBank(int bankID) {}

void CSoundSystem::UnloadBank(int bankID) {}

bool CSoundSystem::IsBankLoaded(int bankID) {}

uint CSoundSystem::AllocateSoundMemory(uint size) {}

void CSoundSystem::ReleaseSoundMemory(uint ramAddr) {}

bool CSoundSystem::LoadBankFromMemory(uint ramAddr, int bankID, void *pData, uint dataSize) {}

bool CSoundSystem::IsBankLoadedFromMemoryYet(int bankID) {}

void CSoundSystem::UnloadBankFromMemory(int bankID) {}

void CSoundSystem::FlushCache() {
	int i;
	int i;
}

void CSoundSystem::Resurrect() {
	int i;
}

void CSoundSystem::CheckAndWaitForAsyncOp() {
	CSoundSystem *this;
	int bankID;
}

CIOPFile* CIOPFile::CIOPFile() {
	IFilePS2 *this;
	IFile *this;
	IInterface *this;
}

void CIOPFile::~CIOPFile(int __in_chrg) {
	IFilePS2 *this;
	int __in_chrg;
	int __in_chrg;
	IFile *this;
	IInterface *this;
	int __in_chrg;
}

bool CIOPFile::Open(char *szName, OPENMODE mode) {}

bool CIOPFile::Close() {}

bool CIOPFile::Write(void *addr, uint32 length) {}

bool CIOPFile::HasIOCompleted() {}

bool CIOPFile::ReadIOP(void *addr, uint32 length) {}

CRPCClient* CRPCClient::CRPCClient(uint32 requestID) {
	int i;
}

int CRPCClient::Send(ERPCMode mode, uint32 command) {}

int CRPCClient::Send(ERPCMode mode, uint32 command, uint32 value) {}

int CRPCClient::Send(ERPCMode mode, uint32 command, uint32 value, uint32 recvSize) {}

int CRPCClient::Send(ERPCMode mode, uint32 command, void *sendData, uint32 sendSize, void *recvData, uint32 recvSize) {}

int CRPCClient::SendIt(ERPCMode mode, uint32 command, void *sendData, uint32 sendSize, void *recvData, uint32 recvSize) {
	int flags;
	ERPCMode lhs;
	ERPCMode lhs;
	CRPCClient *this;
}

bool CRPCClient::IsBusy() {}

void CRPCClient::WaitForCompletion() {}

void CRPCClient::rpc_end_func(void *p) {}

CRPCManager* CRPCManager::CRPCManager() {}

void CRPCManager::~CRPCManager(int __in_chrg) {}

void CMovie::~CMovie(int __in_chrg) {
	SHamsterDelete d;
	INextMovieFrame *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

bool CMovie::Initialise() {}

bool CMovie::Release() {}

bool CMovie::SetLanguage(ELanguage language) {}

bool CMovie::SetCallback(void *pDataStart, MovieDataCallback pCallback) {}

bool CMovie::Close() {}

bool CMovie::Play(bool bLooping, bool bHoldLastFrame) {}

bool CMovie::GetMovieDetails(SMovieDetails *pInfo) {
	unsigned int nContainerID;
}

void* CMovie::GetIOPSpoolDataPointer(uint32 dataSize) {
	uint32 bytesLeft;
	void *pData;
	CIOPBuffer *this;
	CIOPBuffer *this;
	CIOPBuffer *this;
	CIOPBuffer *this;
}

void CMovie::StartMusic() {}

void CMovie::StopMusic() {}

void CMovie::PauseMusic() {}

void CMovie::UnPauseMusic() {}

void CMusic::SetVolume(float v) {
	MAreal y;
}

bool CMusic::Play(char *szFilename, bool bRandomOffset) {}

bool CMusic::Open(CIOPFile *pFile, XAVHeader *pHeader) {
	CRPCClient *this;
	void *sendData;
	CIOPFile *rhs;
	CIOPFile *from;
	CIOPFile *p;
	IFilePS2 *from;
}

void CMusic::Play() {
	CRPCClient *this;
}

void CMusic::Stop() {
	CRPCClient *this;
}

void CMusic::Pause() {
	CRPCClient *this;
}

void CMusic::UnPause() {
	CRPCClient *this;
}

void CMusic::GetMusicInfo() {}

CBankLoader* CBankLoader::CBankLoader() {
	ITaskParam *this;
	IInterface *this;
}

void CBankLoader::~CBankLoader(int __in_chrg) {
	ITaskParam *this;
	IInterface *this;
}

void CBankLoader::UnloadBank(int bankID) {
	CRPCClient *this;
}

uint CBankLoader::AllocateSoundMemory(uint size) {
	CRPCClient *this;
}

void CBankLoader::ReleaseSoundMemory(uint ramAddress) {
	CRPCClient *this;
}

bool CBankLoader::LoadBankFromMemory(uint ramAddress, int bankID, void *pData, uint dataSize) {}

void CBankLoader::UnloadBankFromMemory(int bankID) {
	CRPCClient *this;
}

bool CBankLoader::IsBankLoadedFromMemoryYet(int bankID) {}

CSoundChannel* CSoundChannel::CSoundChannel() {
	MAv4 *this;
}

void CSoundChannel::~CSoundChannel(int __in_chrg) {}

void CSoundChannel::Initialise(CSound *pObj, bool bYield) {}

void CSoundChannel::Release() {}

void CSoundChannel::SendEvent(ESoundCallbackCause cause) {
	CSoundChannel *this;
}

void CSoundChannel::Pause() {}

void CSoundChannel::UnPause() {}

void CSoundChannel::SetVolume(float fVolume) {}

void CSoundChannel::SetPitch(float p) {}

void CSoundChannel::Play() {}

void CSoundChannel::Play(float fPitch, float fVolume) {
	CSoundChannel *this;
}

void CSoundChannel::Play(float fPitch, float fVolume, MAv4 *pPos, MAv4 *pVel) {
	CSoundChannel *this;
}

void CSoundChannel::SetCallback(SoundCallback callback, int userParam) {}

void CSoundChannel::AudioSettingsChanged() {}

CCmdPacket* CCmdPacket::CCmdPacket() {}

void CCmdPacket::~CCmdPacket(int __in_chrg) {
	SSifDataBuffer *this;
}

bool CCmdPacket::Initialise(CRPCClient *pRPC) {}

void CCmdPacket::Release() {
	int i;
}

void CSound::Release() {
	CRPCClient *this;
}

bool CSound::SetMode(ESoundMode mode) {
	int i;
}

void CSound::SetTimeFactor(float factor) {
	uint i;
}

void CSound::CameraChanged() {}

float CSound::GetVolume(ESoundSource source) {}

bool CSound::SetVolume(ESoundSource source, float fVolume) {
	uint i;
}

bool CSound::Pause() {
	uint i;
}

bool CSound::UnPause() {
	uint i;
}

void CSound::StopAllSounds() {
	uint i;
}

bool CSound::LoadBank(int bank, SNDSampleInfo *pInfo) {
	uint i;
	uint value;
}

void CSound::ClearBank(int bank) {}

int CSound::GetNumDevices() {}

UTF16* CSound::GetDeviceName() {}

bool CSound::SetActiveDevice(int deviceNum) {}

int CSound::GetVocalChannel(CSoundChannel *pOwner) {}

void CSound::ReleaseChannel(int ch) {}

void void hamster::SHamsterDelete::operator()<IFilePS2>(IFilePS2 *pPointer) {
	ECageType eCage;
	IFilePS2 *ptr;
	ECageType eCage;
}

void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

creator_function_return_type hamster::CCagedObjectCreator<CSubtitles, CSubtitles, 5>::Create() {
	uint32 line;
}

creator_function_return_type hamster::CHamsterObjectCreator<CMusicSystem, CMusicSystem>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSoundSystem, CSoundSystem>::Create() {}

creator_function_return_type hamster::CCagedObjectCreator<CMovie, CMovie, 4>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CCDPlayer, CCDPlayer>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CMusic, CMusic>::Create() {}

creator_function_return_type hamster::CHamsterObjectCreator<CSound, CSound>::Create() {}

void void hamster::DeleteSingletonObjectVar<CCDPlayer>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CCDPlayer *p;
	CCDPlayer *pPointer;
	ECageType eCage;
	CCDPlayer *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CMusic>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CMusic *p;
	CMusic *pPointer;
	ECageType eCage;
	CMusic *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<CSound>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	CSound *p;
	CSound *pPointer;
	ECageType eCage;
	CSound *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_AudioVideo_source_AudioVideo.cppMOaaaa() {}
