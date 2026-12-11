// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_INITIALISATIONDATA_LEVELLIST_H
#define PROJECTS_DRIVER4_INITIALISATIONDATA_LEVELLIST_H

typedef struct {
	uint32 uCurrent;
	uint32 uFlags;
	char szName[32];
	char szFilename[64];
	char szBaseLifeEvent[64];
	char szMoodName[64];
	char szSpooledVehiclesName[64];
	char szGlobalVehicleTexturesName[64];
	char szCharacterModels[64];
	char szAnimationsName[64];
	char szMapName[64];
	char szSoundName[64];
	char szHUDName[64];
	MAv4 v4ForcedStartPosition;
	char szPauseMenu[64];
	char szVEditMenu[64];
	char szVEditTutorialMenu[64];
	char szFont[64];
	char szTRPauseMenu[64];
	char szDynamicSkyName[64];
	EType eEra;
	char szSpoolFile[64];
	char szMissionTextPackage[64];
	uint32 uNumCompleteMissions;
	short unsigned int pCompleteMissions[20];
} LevelInfo;

struct fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy> {
private:
	a16 m_array[160];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	LevelStartPoints& at();
	LevelStartPoints& at();
	LevelStartPoints& operator[]();
	LevelStartPoints& operator[]();
	LevelStartPoints* begin();
	LevelStartPoints* begin();
	LevelStartPoints* end();
	LevelStartPoints* end();
	reverse_iterator<LevelStartPoints *> rbegin();
	reverse_iterator<const LevelStartPoints *> rbegin();
	reverse_iterator<LevelStartPoints *> rend();
	reverse_iterator<const LevelStartPoints *> rend();
	LevelStartPoints& front();
	LevelStartPoints& front();
	LevelStartPoints& back();
	LevelStartPoints& back();
	void push_back();
	void pop_back();
	fixed_vector<LevelStartPoints,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	LevelStartPoints* erase();
	LevelStartPoints* erase();
	void clear();
	LevelStartPoints* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	LevelStartPoints* typed_array();
	LevelStartPoints* typed_array();
	LevelStartPoints* indexed_pointer();
	LevelStartPoints* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

extern CLevelList gs_LevelList;
extern LevelInfo g_selectedLevel;
extern LevelInfo *g_Levels[64];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLevelList::~CLevelList(int __in_chrg);
void TableOutput(char *out);
char* CheckFileExists(char *name);
void _GLOBAL_$I$z__Projects_Driver4_InitialisationData_LevelList.cpprtaaaa();

#endif // PROJECTS_DRIVER4_INITIALISATIONDATA_LEVELLIST_H
