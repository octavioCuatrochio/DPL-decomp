// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_GAMESTATE_CSTATE_LOADMISSION_H
#define PROJECTS_DRIVER4_GAMESTATE_CSTATE_LOADMISSION_H

// warning: multiple differing types with the same name (enum constant not equal)
enum type {
	Albion = 0,
	Albion_Racer = 1,
	Antilli_VO3 = 2,
	Antilli_VO3_Special = 90,
	Ardenne = 36,
	Ardenne_Punk = 91,
	Ardenne_Racer = 37,
	Atlus = 3,
	Atlus_Racer = 4,
	Bonsai = 38,
	Bonsai_Racer = 39,
	Brooklyn = 40,
	Brooklyn_Punk = 92,
	Brooklyn_Racer = 41,
	Bus = 42,
	Challenger = 5,
	Challenger_Cargo_Trailer = 6,
	Challenger_Flatbed_Trailer = 7,
	Challenger_Tanker_Trailer = 8,
	Chauffeur = 43,
	Chopper = 44,
	Citation = 45,
	Colonna = 9,
	Colonna_Racer = 10,
	Courier = 46,
	Coyote = 47,
	Coyote_Punk = 93,
	Coyote_Racer = 48,
	Delivery_Van = 49,
	Dolva = 50,
	Dolva_Flatbed = 51,
	Dozer = 52,
	Eagle = 53,
	Eagle_Punk = 94,
	Eagle_Racer = 54,
	Enforcer = 11,
	Fairview = 56,
	Firetruck = 57,
	Grand_Valley = 58,
	Hotrod = 12,
	Indiana = 13,
	Kenilworth = 59,
	Kramer = 14,
	Kramer_Racer = 15,
	Land_Roamer = 60,
	Meat_Wagon = 61,
	Melizzano = 62,
	Melizzano_Racer = 63,
	MissionTruck = 83,
	Miyagi = 16,
	Montara = 17,
	mutsumi_1000r = 18,
	MX2000 = 19,
	MX2000_Racer = 20,
	Negotiator = 21,
	Nomad = 22,
	Nomad_Racer = 23,
	Nomad_Turbo = 96,
	Olympic = 24,
	Olympic_Punk = 95,
	Paramedic = 25,
	Pimp_Wagon = 87,
	Prestige = 26,
	Prestige_Racer = 27,
	Prison_Bus = 84,
	Prison_Van = 86,
	RamRaider = 85,
	Raven = 64,
	Raven_Racer = 65,
	Refuse_Truck = 66,
	Regina = 67,
	Regina_Racer = 68,
	Rhapsody = 69,
	Rosalita = 70,
	Safari = 28,
	San_Marino = 71,
	San_Marino_Racer = 72,
	San_Marino_Spyder = 73,
	San_Marino_Spyder_Racer = 74,
	School_Bus = 75,
	Schweizer = 29,
	Schweizer_Racer = 30,
	Security_Van = 31,
	SolAire = 76,
	Swift_Van = 89,
	Teramo = 32,
	Teramo_Racer = 33,
	The_Mexicans_Ride = 88,
	Traveller = 77,
	Wayfarer = 78,
	Wayfarer_Turbo = 97,
	Wombat = 79,
	Woody = 80,
	Wrecker = 81,
	Yamashita_900 = 82,
	Zenda = 34,
	Zenda_Racer = 35
};

extern __vtbl_ptr_type CState_LoadMission virtual table[9];
extern CSingleton<CState_LoadMission,EStateType_LoadMission,ECageType_End> state_LoadMission;
extern uint playerAvatar;
extern type copSkinAsset;
extern type copAsset;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CState_LoadMission::~CState_LoadMission(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CState_LoadMission, IState>::Create();
void _GLOBAL_$I$z__Projects_Driver4_GameState_CState_LoadMission.cppwEaaaa();

#endif // PROJECTS_DRIVER4_GAMESTATE_CSTATE_LOADMISSION_H
