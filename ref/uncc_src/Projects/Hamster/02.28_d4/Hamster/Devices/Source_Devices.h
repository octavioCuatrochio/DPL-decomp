// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_DEVICES_SOURCE_DEVICES_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_DEVICES_SOURCE_DEVICES_H

enum EPadType {
	EPadType_NotConnected = 0,
	EPadType_Unsupported = 1,
	EPadType_Keyboard = 2,
	EPadType_Mouse = 3,
	EPadType_PS2_DualShock2 = 4,
	EPadType_Xbox_Duke = 5,
	EPadType_Xbox_Japan = 6,
	EPadType_NetworkDevice = 7,
	EPadType_nuberOf = 8
};

typedef struct {
	uint8 flags;
	EPadType type;
} GAMEPAD_STATE;

struct CGamepad {
private:
	GAMEPAD_STATE padState[2];
	CPS2Controller *pPads[2];
	bool bInitialised;
	
public:
	CGamepad& operator=();
	CGamepad();
	CGamepad();
	CGamepad(CGamepad*, int, void);
	bool Initialise();
	bool Release();
	bool Update();
	bool GetPadState(GAMEPAD_ID ePad, GAMEPAD_STATE &state);
	bool IsPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton);
	bool WasPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton);
	uint GetButtonU8(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton);
	float GetButtonF(GAMEPAD_ID ePad, GAMEPAD_BUTTON eButton);
	int GetStickI8(GAMEPAD_ID ePad, GAMEPAD_STICK eStick);
	float GetStickF(GAMEPAD_ID ePad, GAMEPAD_STICK eStick);
	bool IsAnyButtonPressed(GAMEPAD_ID ePad, GAMEPAD_BUTTON &eButton);
	bool IsAnyStickPressed(GAMEPAD_ID ePad, GAMEPAD_STICK &eStick, bool &bDirection);
	void SetDeadZone();
	void SetForceMagnitude(GAMEPAD_ID ePad, float fMagnitude);
	bool SetForceEffect(GAMEPAD_ID ePad, EForceHandle eHandle, GAMEPAD_EFFECT &effect);
	bool GetPortSettings(GAMEPAD_ID ePad, GAMEPAD_INFO &info);
	CAutoPtr<IGamepadInternal,int> GetGamepadInternal();
};

enum EForceEffect {
	eForceEffect_Constant = 0,
	eForceEffect_Ramp = 1,
	eForceEffect_Sine = 2,
	eForceEffect_Square = 3,
	eForceEffect_Triangle = 4,
	eForceEffect_SawToothUp = 5,
	eForceEffect_SawToothDown = 6,
	eForceEffect_numberOf = 7
};

typedef struct {
	uint32 Direction;
	float Magnitude;
	FORCE_ENVELOPE Envelope;
} FORCE_CONSTANT;

typedef struct {
	float MagnitudeStart;
	float MagnitudeEnd;
	uint32 Direction;
} FORCE_RAMP;

typedef struct {
	float Magnitude;
	uint32 Direction;
	uint32 Period;
	FORCE_ENVELOPE Envelope;
} FORCE_PERIODIC;

typedef struct {
	EForceEffect eEffectType;
	uint32 StartDelay;
	uint32 Duration;
	union {
		FORCE_CONSTANT Constant;
		FORCE_RAMP Ramp;
		FORCE_PERIODIC Periodic;
	};
	float *pWaveform;
} GAMEPAD_EFFECT;

enum GAMEPAD_ID {
	GAMEPAD1 = 0,
	GAMEPAD2 = 1,
	GAMEPAD3 = 2,
	GAMEPAD4 = 3,
	NUM_GAMEPADS = 4
};

typedef int32 RI_HMUFILE;

struct MUTime {
	uint8 reserved;
	uint8 sec;
	uint8 min;
	uint8 hour;
	uint8 day;
	uint8 month;
	uint16 year;
	
	MUTime& operator=();
	MUTime();
	MUTime();
	bool operator==();
};

enum MU_ERROR {
	MUOK = 0,
	MUERR_BUSY = 1,
	MUERR_HARDWAREERROR = 2,
	MUERR_NODEVICE = 3,
	MUERR_DEVICECHANGED = 4,
	MUERR_DIRECTORYCORRUPT = 5,
	MUERR_DEVICECORRUPT = 6,
	MUERR_UNFORMATTED = 7,
	MUERR_ACCESSDENIED = 8,
	MUERR_INVALIDPARAMS = 9,
	MUERR_FILEEXISTS = 10,
	MUERR_INSUFFICIENTSPACE = 11,
	MUERR_PATHNOTFOUND = 12,
	MUERR_READFAILED = 13,
	MUERR_WRITEFAILED = 14,
	MUERR_MAKEDIRFAILED = 15,
	MUERR_READDIRFAILED = 16,
	MUERR_DELETEFAILED = 17,
	MUERR_FORMATFAILED = 18,
	MUERR_RENAMEFAILED = 19,
	MUERR_CORRUPTDATA = 20,
	MUERR_UNKNOWN = 21
};

struct IMemoryUnitPS2 : IMemoryUnit {
	IMemoryUnitPS2& operator=();
	IMemoryUnitPS2();
	IMemoryUnitPS2();
	/* vtable[1] */ virtual IMemoryUnitPS2(IMemoryUnitPS2*, int, void);
	/* vtable[30] */ virtual uint32 CalcSpaceRequired();
};

enum GAMEPAD_BUTTON {
	BUTTON_CROSS = 0,
	BUTTON_CIRCLE = 1,
	BUTTON_SQUARE = 2,
	BUTTON_TRIANGLE = 3,
	BUTTON_SHOULDER_L1 = 4,
	BUTTON_SHOULDER_L2 = 5,
	BUTTON_SHOULDER_R1 = 6,
	BUTTON_SHOULDER_R2 = 7,
	BUTTON_START = 8,
	BUTTON_SELECT = 9,
	BUTTON_LEFT_THUMB = 10,
	BUTTON_RIGHT_THUMB = 11,
	BUTTON_DPAD_LEFT = 12,
	BUTTON_DPAD_RIGHT = 13,
	BUTTON_DPAD_UP = 14,
	BUTTON_DPAD_DOWN = 15,
	BUTTON_NOCONTROLLER = 16,
	BUTTON_ALWAYS_ZERO = 17,
	BUTTON_ALWAYS_ONE = 18,
	NUM_BUTTONS = 19
};

enum GAMEPAD_STICK {
	STICK_LEFT_HORZ = 0,
	STICK_LEFT_VERT = 1,
	STICK_RIGHT_HORZ = 2,
	STICK_RIGHT_VERT = 3,
	STICK_OLD_LEFT_HORZ = 4,
	STICK_OLD_LEFT_VERT = 5,
	STICK_OLD_RIGHT_HORZ = 6,
	STICK_OLD_RIGHT_VERT = 7,
	NUM_STICKS = 8
};

enum EForceHandle {
	eForceHandle_1 = 0,
	eForceHandle_2 = 1,
	eForceHandle_3 = 2,
	eForceHandle_4 = 3,
	MAX_FORCE_HANDLES = 4
};

typedef struct {
	u_char stat;
	u_char second;
	u_char minute;
	u_char hour;
	u_char pad;
	u_char day;
	u_char month;
	u_char year;
} sceCdCLOCK;

extern __vtbl_ptr_type CMUAsynchronous virtual table[10];
extern __vtbl_ptr_type CMUSynchronous virtual table[10];
extern __vtbl_ptr_type CMemoryUnitPS2 virtual table[34];
extern __vtbl_ptr_type CPS2Controller virtual table[3];
extern CSingleton<CGamepad,ESingletonType_Gamepad,ECageType_End> singleton_Gamepad;
extern CSingleton<CMemoryUnitPS2,ESingletonType_MemoryUnit,ECageType_End> singleton_MemoryUnit;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

bool MemCardProtection();
void CGamepad::~CGamepad(int __in_chrg);
void GetMachineID(char *szIopImageName);
void CPS2Controller::~CPS2Controller(int __in_chrg);
void CMemoryUnitPS2::~CMemoryUnitPS2(int __in_chrg);
void void hamster::DeleteSingletonObjectVar<IMemoryUnit>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CGamepad>(ESingletonType eSingletonType);
creator_function_return_type hamster::CHamsterObjectCreator<CGamepad, CGamepad>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CMemoryUnitPS2, IMemoryUnit>::Create();
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Devices_Source_Devices.cpp9Daaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_DEVICES_SOURCE_DEVICES_H
