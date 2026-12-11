// STATUS: NOT STARTED

#include "ActionMaps.h"

struct SActionMap {
	DataUnion *pArray;
	EInputAction eStart;
	EInputAction eEnd;
};

struct ActionMaps {
private:
	CTextFileParser m_fileParser;
	SActionMap m_maps[3];
	static char *m_actionNames[0];
	static char *m_buttonNames[0];
	static char *m_stickNames[0];
	
public:
	ActionMaps& operator=();
	ActionMaps();
	ActionMaps();
	ActionMaps(ActionMaps*, int, void);
	void Initialise(EActionMap eMap, DataUnion *pArray, EInputAction eStart, EInputAction eEnd);
	bool LoadScript(EActionMap eMap, char *szFilename);
	DataUnion* GetActionMappings(EActionMap eMap, EInputAction &start);
	int GetNumActionMappings(EActionMap eMap);
	void Modify(EActionMap eMap, EInputAction action, GAMEPAD_STICK eStick, bool bDirection);
	void Modify();
private:
	void MakeHeader(DataUnion *&pArray, int count);
	void MakeButton(DataUnion *&pArray, GAMEPAD_BUTTON b1, GAMEPAD_BUTTON b2);
	void MakeStick(DataUnion *&pArray, GAMEPAD_STICK s, bool bDirection);
	DataUnion* FindAction(EActionMap eMap, char *szAction);
	uint16 FindButton(char *szButton);
	uint16 FindStick(char *szStick);
};

char *ActionMaps::m_buttonNames[19] = {
	/* [0] = */ 0x43d0c0,
	/* [1] = */ 0x43d0c8,
	/* [2] = */ 0x43d0d0,
	/* [3] = */ 0x43d0d8,
	/* [4] = */ 0x43d0e8,
	/* [5] = */ 0x43d0f8,
	/* [6] = */ 0x43d108,
	/* [7] = */ 0x43d118,
	/* [8] = */ 0x43d128,
	/* [9] = */ 0x43d130,
	/* [10] = */ 0x43d138,
	/* [11] = */ 0x43d148,
	/* [12] = */ 0x43d158,
	/* [13] = */ 0x43d168,
	/* [14] = */ 0x43d178,
	/* [15] = */ 0x43d180,
	/* [16] = */ 0x43d190,
	/* [17] = */ 0x43d1a0,
	/* [18] = */ 0x43d1b0
};

char *ActionMaps::m_stickNames[8] = {
	/* [0] = */ 0x43d1c0,
	/* [1] = */ 0x43d1d0,
	/* [2] = */ 0x43d1e0,
	/* [3] = */ 0x43d1f0,
	/* [4] = */ 0x43d200,
	/* [5] = */ 0x43d210,
	/* [6] = */ 0x43d220,
	/* [7] = */ 0x43d230
};

ActionMaps g_ActionMaps;
char *ActionMaps::m_actionNames[104];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool ActionMaps::LoadScript(EActionMap eMap, char *szFilename) {
	char *buffer;
	int actionCount;
	char szToken[32];
	DataUnion *pAction;
	int bIndex;
	uint8 direction;
	uint16 button;
	uint16 stick;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void ActionMaps::Initialise(EActionMap eMap, DataUnion *pArray, EInputAction eStart, EInputAction eEnd) {
	int action;
}

DataUnion* ActionMaps::GetActionMappings(EActionMap eMap, EInputAction &start) {}

int ActionMaps::GetNumActionMappings(EActionMap eMap) {}

void ActionMaps::Modify(EActionMap eMap, EInputAction action, GAMEPAD_BUTTON eBut1, GAMEPAD_BUTTON eBut2) {
	DataUnion *pData;
	int index;
}

void ActionMaps::Modify(EActionMap eMap, EInputAction action, GAMEPAD_STICK eStick, bool bDirection) {
	DataUnion *pData;
	int index;
}

void ActionMaps::MakeHeader(DataUnion *&pArray, int count) {}

void ActionMaps::MakeButton(DataUnion *&pArray, GAMEPAD_BUTTON b1, GAMEPAD_BUTTON b2) {}

void ActionMaps::MakeStick(DataUnion *&pArray, GAMEPAD_STICK s, bool bDirection) {}

DataUnion* ActionMaps::FindAction(EActionMap eMap, char *szAction) {
	int i;
}

uint16 ActionMaps::FindButton(char *szButton) {
	uint16 i;
}

uint16 ActionMaps::FindStick(char *szStick) {
	uint16 i;
}

void _GLOBAL_$I$z__Projects_Driver4_Settings_ActionMaps.cppFiaaaa() {}
