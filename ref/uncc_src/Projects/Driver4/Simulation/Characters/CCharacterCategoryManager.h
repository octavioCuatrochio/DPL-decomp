// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERCATEGORYMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERCATEGORYMANAGER_H

// warning: multiple differing types with the same name (enum constant not equal)
enum type {
	B01_Now = 63,
	B01_Then = 24,
	B02_Now = 126,
	B03_Then = 23,
	Beatnik01_Then = 21,
	Beatnik02_Then = 22,
	BGang01_Now = 82,
	BGang02_Now = 83,
	BGang03_Now = 84,
	Biker01_Now = 61,
	Biker01_Then = 111,
	Biker02_Now = 62,
	Biker02_Then = 112,
	Biker03_Then = 113,
	bishop_now = 167,
	Bishop_Then = 35,
	bsgang01_now = 192,
	bsgang02_now = 191,
	business01_now = 147,
	business01_then = 140,
	business02_now = 148,
	business02_then = 141,
	businessw01_now = 197,
	businessw02_now = 196,
	businesswoman01_then = 182,
	businesswoman02_then = 181,
	C01_Then = 19,
	C02_Then = 20,
	Candy_Now = 34,
	Candy_Then = 105,
	CandyPrison_Then = 104,
	cfemale01_then = 200,
	CFemale_Now = 125,
	CG01_Now = 77,
	CG02_Now = 78,
	CG03_Now = 79,
	CG04_Now = 80,
	CG05_Now = 81,
	cmale01_then = 204,
	CMale_Now = 124,
	Col_Goon01_Then = 106,
	Col_Goon02_Then = 107,
	Col_Goon03_Then = 108,
	Col_Goon04_Then = 109,
	Col_Goon05_Then = 110,
	Cop01_Now = 88,
	Cop01_Then = 57,
	Cop02_Now = 86,
	Cop02_Then = 56,
	Cop03_Now = 87,
	Cop03_Then = 55,
	Cop04_Then = 54,
	Cop05_Then = 53,
	corrigan_now = 168,
	corrigan_then = 139,
	CRivals01_Now = 74,
	CRivals02_Now = 75,
	CRivals03_Now = 73,
	CRivals04_Now = 76,
	fped01_then = 160,
	fped02_then = 161,
	fped03_then = 162,
	fped04_then = 163,
	Hippy01_Then = 16,
	Hippy02_Then = 17,
	Hippy03_Then = 18,
	his01_now = 132,
	his02_now = 133,
	Hitman01_Now = 85,
	homeless01_now = 134,
	homeless02_now = 135,
	hooker01_now = 152,
	hooker01_then = 142,
	hooker02_now = 156,
	hooker02_then = 143,
	hooker03_then = 178,
	jogger01_now = 136,
	jogger01_then = 205,
	jogger02_now = 150,
	Liquor01_Then = 99,
	Low_W01_Now = 123,
	Low_W01_Then = 15,
	low_w02_now = 137,
	Low_W02_Then = 14,
	Low_W03_Now = 121,
	Low_W03_Then = 13,
	Low_W04_Then = 12,
	mariacortez_now = 169,
	mcb01_now = 199,
	mcb01_then = 180,
	mcb02_now = 198,
	mcb02_then = 179,
	mcbfemale_now = 190,
	mcbmale_now = 189,
	mcwfemale_now = 130,
	MCWMale_Now = 119,
	Merc01_Then = 7,
	Merc02_Then = 8,
	Merc03_Then = 9,
	Merc04_Then = 10,
	Merc05_Then = 11,
	MIB01_Now = 70,
	MIB02_Now = 71,
	MIB03_Now = 72,
	oworker01_now = 184,
	oworker02_now = 183,
	PB01_Then = 94,
	PB02_Then = 95,
	PB03_Then = 96,
	pbfemale01_then = 144,
	pbfemale02_then = 145,
	PBMale_Now = 118,
	phfemale_now = 188,
	phmale_now = 187,
	pimp01_now = 158,
	Pimp01_Then = 97,
	pimp02_now = 193,
	Pimp02_Then = 98,
	Prisoner01_Then = 36,
	Prisoner02_Then = 37,
	Prisoner03_Then = 38,
	prisonguard01_now = 153,
	prisonguard02_now = 154,
	PWFemale_Now = 117,
	PWMale_Now = 116,
	RafMartinez_Then = 103,
	ray_now = 170,
	Ray_Then = 89,
	RBF01_Then = 93,
	rbf02_then = 203,
	RWF01_Then = 92,
	RWF02_Then = 91,
	rwfemale_now = 138,
	rwmale01_then = 151,
	rwmale02_then = 155,
	RWMale_Now = 115,
	Security01_Then = 52,
	Security02_Then = 51,
	Security03_Then = 50,
	Security04_Then = 49,
	Security05_Then = 48,
	SG01_Now = 65,
	SG02_Now = 66,
	SG03_Now = 67,
	SG04_Now = 68,
	SG05_Now = 69,
	slink_now = 202,
	slink_then = 201,
	spunk01_then = 173,
	spunk02_then = 174,
	spunk03_then = 175,
	spunk04_then = 176,
	spunk05_then = 177,
	streetgang01_now = 164,
	streetgang02_now = 166,
	Swat01_Then = 47,
	Swat_Now = 128,
	TheDriver_Now = 4,
	thedriver_online_now = 165,
	TheKid_Then = 29,
	TheKidOnline_Then = 100,
	themexican_now = 172,
	TheMexican_Then = 90,
	tourist01_now = 131,
	tourist02_now = 129,
	tourist03_now = 146,
	tourist04_now = 149,
	trucker01_now = 195,
	trucker02_now = 194,
	Trucker_Then = 6,
	UCW01_Now = 60,
	UCW02_Now = 114,
	UCW03_Now = 58,
	Upp_W01_Then = 5,
	Upp_W05_Then = 127,
	worker01_now = 157,
	Worker01_Then = 1,
	worker02_now = 159,
	Worker02_Then = 2,
	Worker03_Then = 3,
	wtstudent01_now = 186,
	wtstudent02_now = 185
};

typedef type ECharacterType;

struct fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const d4::assets::character::type,float>& front();
	pair<const d4::assets::character::type,float>& front();
	pair<const d4::assets::character::type,float>& back();
	pair<const d4::assets::character::type,float>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct less<d4::assets::character::type> : binary_function<d4::assets::character::type,d4::assets::character::type,bool> {
	less<d4::assets::character::type>& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> m_list;
	less<d4::assets::character::type> m_compare;
	
public:
	fixed_map(fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	MAreal& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<d4::assets::character::type> key_comp();
	value_compare value_comp();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const d4::assets::character::type,float>& operator*();
	pair<const d4::assets::character::type,float>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<d4::assets::character::type, float>, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const d4::assets::character::type,float>& operator*();
	pair<const d4::assets::character::type,float>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

enum ECCMEra {
	ECCMEra_Undefined = -1,
	ECCMEra_Then = 0,
	ECCMEra_Now = 1
};

struct SCharacterSelectionItem {
	ECharacterType m_eCharacter;
	uint8 m_ucMinScale;
	uint8 m_ucMaxScale;
	uint8 m_ucSlotHack;
	uint8 m_ucNumMunges;
	uint8 m_ucTopColour1;
	uint8 m_ucBotColour1;
	uint8 m_ucTopColour2;
	uint8 m_ucBotColour2;
	eCharAnimType m_eSkinGenericAnimType;
	eCharAnimType m_eCharAnimType;
	uint32 m_uiCategories;
	uint16 m_idleAnimFlags;
	uint8 m_ucFlags;
	uint8 m_ucPriority;
	uint8 m_uiReferenceCount;
};

struct fixed_vector<CCharacterCategoryManager::SCharacterCategoryPair,60,ri::fuz_container_failure_policy> {
private:
	a4 m_array[180];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CCharacterCategoryManager::SCharacterCategoryPair,60,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SCharacterCategoryPair& at();
	SCharacterCategoryPair& at();
	SCharacterCategoryPair& operator[]();
	SCharacterCategoryPair& operator[]();
	SCharacterCategoryPair* begin();
	SCharacterCategoryPair* begin();
	SCharacterCategoryPair* end();
	SCharacterCategoryPair* end();
	reverse_iterator<CCharacterCategoryManager::SCharacterCategoryPair *> rbegin();
	reverse_iterator<const CCharacterCategoryManager::SCharacterCategoryPair *> rbegin();
	reverse_iterator<CCharacterCategoryManager::SCharacterCategoryPair *> rend();
	reverse_iterator<const CCharacterCategoryManager::SCharacterCategoryPair *> rend();
	SCharacterCategoryPair& front();
	SCharacterCategoryPair& front();
	SCharacterCategoryPair& back();
	SCharacterCategoryPair& back();
	void push_back();
	void pop_back();
	fixed_vector<CCharacterCategoryManager::SCharacterCategoryPair,60,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SCharacterCategoryPair* erase();
	SCharacterCategoryPair* erase();
	void clear();
	SCharacterCategoryPair* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SCharacterCategoryPair* typed_array();
	SCharacterCategoryPair* typed_array();
	SCharacterCategoryPair* indexed_pointer();
	SCharacterCategoryPair* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CCharacterCategoryManager : IChunkDataCoordinator {
private:
	fixed_vector<CCharacterCategoryManager::SCharacterCategoryPair,60,ri::fuz_container_failure_policy> m_categoryMap;
	fixed_vector<CCharacterCategoryManager::SCharacterCategoryPair,60,ri::fuz_container_failure_policy> m_selectionMap;
	HamsterRandomClass m_randomGenerator;
	uint32 m_uiNumSkinsLoaded;
	uint32 m_uiNumCopsLoaded;
	uint32 m_uiNumPreferredLoaded;
	uint32 m_uiNumInstancesActive;
	uint32 m_uiIdleCounter;
	ECharacterType m_eCharacterPlayer;
	ECharacterType m_eDefaultPed;
	bool m_bCategoryMapValid;
	bool m_bAvatarSet;
	ECCMEra m_eCCMEra;
	bool m_bPreferredRequested;
	bool m_bCopRequested;
	bool m_bPolicePresence;
public:
	static type m_a_NowCops[6];
	static type m_a_ThenCops[6];
	static uint32 m_uiNumNowCops;
	static uint32 m_uiNumThenCops;
	static bool m_a_bNowCopsLoaded[6];
	static bool m_a_bThenCopsLoaded[6];
	static HAnimClip m_a_animGeneric[7];
	static float m_a_fAnimDuration[7];
	static float m_a_fAnimSpeed[7];
	
	CCharacterCategoryManager& operator=();
	CCharacterCategoryManager();
private:
	void BuildCharacterCategoryMap();
	uint32 BuildSelectionMap(uint32 uiIncludeCategories, uint32 uiExcludeCategories, bool bAllowEmptySelection, bool bIgnoreProbabilities);
	ECharacterType GetCharacterFromSelection(uint32 uiSeed, uint32 uiProbabilityTotal);
	SCharacterSelectionItem* GetCharacter(ECharacterType eCharacter);
	void WhatToNominate(bool &bNominateCopsRef, bool &bNominatePedsRef);
public:
	CCharacterCategoryManager();
	/* vtable[8] */ virtual CCharacterCategoryManager(CCharacterCategoryManager*, int, void);
	void CharacterPackageReady();
	ECharacterType GetCharacterFromCategories(uint32 uiSeed, uint32 uiIncludeCategories, uint32 uiExcludeCategories, bool bAllowNullReturn, bool bIgnoreProbabilities);
	eCharAnimType GetCharacterAnimationType(ECharacterType eCharacter);
	eCharAnimType GetSkinGenericAnimationType(ECharacterType eCharacter);
	uint16 GetCharacterIdleFlags(ECharacterType eCharacter);
	bool IsCharacterValidForCreation(ECharacterType eCharacter);
	bool DoesCharacterExistInPackage(ECharacterType eCharacter);
	bool IsCharacterLoaded(ECharacterType eCharacter);
	void InstanceDestroyed(ECharacterType eType);
	void InstanceCreated(ECharacterType eType);
	void Step();
	void ApplyPriorityList(uint16 *p_usEntryIDList, uint8 *p_ucPriorityList, uint32 uiNumEntries);
	void SetPlayerAvatar(ECharacterType ePlayer);
	ECharacterType GetPlayerAvatar();
	void SetCharacterRequired(ECharacterType eCharacter);
	void ClearCharacterRequired(ECharacterType eCharacter);
	ECCMEra GetEra();
	void SetEra(ECCMEra eEra);
	/* vtable[1] */ virtual uint16_t NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority);
	/* vtable[2] */ virtual void CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID);
	/* vtable[3] */ virtual void NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID);
	/* vtable[4] */ virtual void NowUnregisteringData();
	/* vtable[5] */ virtual void RegistrationCompleted(uint16_t entryID, ESpoolPriority priority);
	/* vtable[6] */ virtual void SetEntityPriority(uint16_t entryID, ESpoolPriority priority);
	/* vtable[7] */ virtual void ResetPreferredCycle();
	uint32 GetCharacterCategoryFlags(ECharacterType eCharacter);
	uint32 GetClosestLoadedCharacter(ECharacterType eCharacterType, uint32 uiCharacterSubstance, ECharacterType &eClosestTypeRef, uint32 &uiClosestSubstanceRef);
	uint32 GetDistance(CCMColours iTop1, CCMColours iBot1, CCMColours iTop2, CCMColours iBot2);
	ECharacterType DefaultPed();
	float GetScale(ECharacterType eCharacter);
};

extern uint32 g_uiNumCharactersDefined;
extern unsigned char g_aa_ucColorDistances[16][16];
extern SCharacterSelectionItem g_a_Characters[206];
extern type CCharacterCategoryManager::m_a_NowCops[6];
extern type CCharacterCategoryManager::m_a_ThenCops[6];
extern uint32 CCharacterCategoryManager::m_uiNumNowCops;
extern uint32 CCharacterCategoryManager::m_uiNumThenCops;
extern bool CCharacterCategoryManager::m_a_bNowCopsLoaded[6];
extern bool CCharacterCategoryManager::m_a_bThenCopsLoaded[6];
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type CCharacterCategoryManager virtual table[10];
extern CSingleton<CCharacterCategoryManager,ESingletonType_CharacterCategoryManager,ECageType_End> singleton_CharacterCategoryManager;
extern HAnimClip CCharacterCategoryManager::m_a_animGeneric[7];
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern float CCharacterCategoryManager::m_a_fAnimDuration[7];
extern float CCharacterCategoryManager::m_a_fAnimSpeed[7];
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;

void CCharacterCategoryManager::~CCharacterCategoryManager(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<d4::assets::character::type, float, 16, less<d4::assets::character::type>, ri::fuz_container_failure_policy>::equal_range(ECharacterType &key);
creator_function_return_type hamster::CHamsterObjectCreator<CCharacterCategoryManager, CCharacterCategoryManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Characters_CCharacterCategoryManager.cppfDaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_CHARACTERS_CCHARACTERCATEGORYMANAGER_H
