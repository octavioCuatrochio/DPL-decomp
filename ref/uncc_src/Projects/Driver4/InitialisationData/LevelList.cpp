// STATUS: NOT STARTED

#include "LevelList.h"

struct RendererZoomSettings {
	MAv4 colour;
	float radius;
	float shape;
	float threshold;
	float amount;
	float override;
};

struct GlobalSettings {
	RendererZoomSettings zoom;
};

struct CLevelList {
private:
	uint32 m_uCurrentLevel;
	uint32 m_uLevels;
	int32 m_fileSize;
	char *m_buffer;
	CTextFileParser m_fileParser;
	int32 m_forcedLevel;
	GlobalSettings m_globalSettings;
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> m_levelStartPoints;
	int32 m_uCurrentStartPoint;
	uint32 m_uCurrentCharacter;
	bool m_bInitialised;
	
public:
	CLevelList& operator=();
	CLevelList();
	CLevelList();
	CLevelList(CLevelList*, int, void);
	void Shutdown();
	void Initialise();
	void NextLevel();
	void PreviousLevel();
	void SetLevel(int levelIndex);
	char* GetLevelName(int iLevelNum);
	char* GetLevelFilename();
	int GetLevelIndex();
	uint32 GetNumLevels();
	EType GetEra();
	char* GetBaseLifeEvent();
	char* GetMoodFilename();
	char* GetSpooledVehicleFilename();
	char* GetGlobalVehicleTextureFilename();
	char* GetCharacterModelsFilename();
	char* GetAnimationsFilename();
	char* GetMapFilename();
	char* GetSoundFilename();
	char* GetHUDFilename();
	char* GetDynamicSkyFilename();
	char* GetPauseMenu();
	char* GetTRPauseMenu();
	char* GetVEditMenu();
	char* GetVEditTutorialMenu();
	char* GetFont();
	char* GetLifeSpoolFile();
	char* GetMissionTextSpoolPackage();
	bool GetForcedStartPosition(MAv4 &startPos);
	bool IsOldCity();
	int32 GetForcedLevel();
	bool IsTannerOnlyOverrideOn();
	int GetNumStartPoints();
	char* GetStartPointName(int index);
	char* GetCurrentStartPointName();
	void NextStartPoint();
	void PreviousStartPoint();
	uint32 GetCurrentCharacter();
	void SetCurrentCharacter(uint32 uIndex);
	GlobalSettings& GetGlobalSettings();
	uint32 GetNumCompletedMissions();
	uint16 GetCompletedMission(uint32 index);
private:
	bool CompileStartPoints(char *&file);
	bool CompileLevel(char *&file, uint32 uLevel);
	bool CompileGlobalSettings(char *&file);
	void CompileSun(LevelInfo &level, char *&file);
	bool CompileEnable(LevelInfo &level, char *&file, uint32 uLevel);
	bool CompileDisable(LevelInfo &level, char *&file);
	bool CompileCompleteMissions(LevelInfo &level, char *&file);
	void SanityCheck();
};

CLevelList gs_LevelList;
LevelInfo g_selectedLevel;
LevelInfo *g_Levels[64];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CLevelList* CLevelList::CLevelList() {
	size_t size;
}

void CLevelList::Initialise() {
	uint32 uLevel;
	char *buffer;
	char Token[32];
}

bool CLevelList::CompileLevel(char *&file, uint32 uLevel) {
	bool bContinue;
	bool bLoadOk;
	char szToken[32];
	uint128_t t1;
	uint128_t t2;
	char era[32];
	CLevelList *this;
	char *&file;
	char szToken[32];
	CLevelList *this;
	char *&file;
	uint32 uLevel;
	char szToken[32];
	CLevelList *this;
	char *&file;
	char *pToken;
	char szSeperators[2];
	char szCompleteMissions[128];
}

bool CLevelList::CompileStartPoints(char *&file) {
	bool bContinue;
	char szToken[32];
	LevelStartPoints startPoint;
	uint128_t t1;
	uint128_t t2;
	char token[64];
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> *this;
}

bool CLevelList::CompileGlobalSettings(char *&file) {
	char token[32];
	GlobalSettings settings;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLevelList::~CLevelList(int __in_chrg) {
	size_t size;
}

void CLevelList::Shutdown() {
	size_t size;
}

char* CLevelList::GetBaseLifeEvent() {}

char* CLevelList::GetMoodFilename() {}

char* CLevelList::GetSpooledVehicleFilename() {}

char* CLevelList::GetGlobalVehicleTextureFilename() {}

char* CLevelList::GetCharacterModelsFilename() {}

char* CLevelList::GetAnimationsFilename() {}

char* CLevelList::GetMapFilename() {}

char* CLevelList::GetSoundFilename() {}

char* CLevelList::GetHUDFilename() {}

char* CLevelList::GetDynamicSkyFilename() {}

char* CLevelList::GetPauseMenu() {}

char* CLevelList::GetTRPauseMenu() {}

char* CLevelList::GetVEditMenu() {}

char* CLevelList::GetVEditTutorialMenu() {}

char* CLevelList::GetFont() {}

bool CLevelList::IsOldCity() {}

int32 CLevelList::GetForcedLevel() {}

bool CLevelList::GetForcedStartPosition(MAv4 &startPos) {
	bool forced;
}

bool CLevelList::IsTannerOnlyOverrideOn() {}

uint32 CLevelList::GetNumLevels() {}

EType CLevelList::GetEra() {}

void CLevelList::NextLevel() {}

void CLevelList::PreviousLevel() {}

char* CLevelList::GetLevelName(int iLevelNum) {}

char* CLevelList::GetLevelFilename() {}

int CLevelList::GetLevelIndex() {}

void CLevelList::SetLevel(int levelIndex) {}

void CLevelList::CompileSun(LevelInfo &level, char *&file) {}

bool CLevelList::CompileDisable(LevelInfo &level, char *&file) {
	char szToken[32];
}

bool CLevelList::CompileEnable(LevelInfo &level, char *&file, uint32 uLevel) {
	char szToken[32];
}

bool CLevelList::CompileCompleteMissions(LevelInfo &level, char *&file) {
	char szCompleteMissions[128];
	char szSeperators[2];
	char *pToken;
}

int CLevelList::GetNumStartPoints() {}

char* CLevelList::GetStartPointName(int index) {
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> *this;
}

char* CLevelList::GetCurrentStartPointName() {
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> *this;
}

void CLevelList::NextStartPoint() {}

void CLevelList::PreviousStartPoint() {}

uint32 CLevelList::GetCurrentCharacter() {}

void CLevelList::SetCurrentCharacter(uint32 uIndex) {}

uint32 CLevelList::GetNumCompletedMissions() {}

uint16 CLevelList::GetCompletedMission(uint32 index) {}

char* CLevelList::GetLifeSpoolFile() {}

char* CLevelList::GetMissionTextSpoolPackage() {}

void TableOutput(char *out) {}

char* CheckFileExists(char *name) {
	int32 h;
}

void CLevelList::SanityCheck() {}

void _GLOBAL_$I$z__Projects_Driver4_InitialisationData_LevelList.cpprtaaaa() {}
