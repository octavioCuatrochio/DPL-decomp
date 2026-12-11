// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_SPOOLABLEENTITY_H
#define PROJECTS_DRIVER4_SPOOLING_SPOOLABLEENTITY_H

enum CityEntityType {
	CityEntityType_PermanentRegion = 0,
	CityEntityType_SuperRegion = 1,
	CityEntityType_Region = 2,
	CityEntityType_ExternalInterior = 3,
	CityEntityType_InternalInterior = 4,
	CityEntityType_Mission = 5,
	CityEntityType_numTypes = 6,
	CityEntityType_Uninitialised = 7
};

enum ESrStatus {
	ESrStatusAbsent = 0,
	ESrStatusLoadRequestPending = 1,
	ESrStatusLoading = 2,
	ESrStatusResident = 3
};

enum TTNZone {
	TTNZone_Uninitialsed = 0,
	TTNZone_NotNeeded = 1,
	TTNZone_CourtesyNotification = 2,
	TTNZone_LoadNow = 3
};

enum SEState {
	SEState_Uninitialised = 0,
	SEState_NotNeeded = 1,
	SEState_EnteringCourtesyZone = 2,
	SEState_WithinCourtesyZone = 3,
	SEState_ReleaseNow = 4,
	SEState_Unregistering = 5,
	SEState_BufferReady = 6,
	SEState_Loading = 7,
	SEState_FinishedRegistering = 8,
	SEState_Resident = 9
};

struct CAutoPtr<SpoolLoader,int> {
	SpoolLoader *m_pPointer;
	
	CAutoPtr<SpoolLoader,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<SpoolLoader,int>& operator=();
	SpoolLoader* operator->();
	SpoolLoader* operator SpoolLoader *();
	bool operator<();
};

struct SpoolableEntity {
protected:
	MAv2 m_position;
	CAutoPtr<SpoolLoader,int> m_spoolloader;
	CAutoPtr<IChunkBuffer,int> m_buffer;
	float m_timeUntilNeeded;
	float m_ttl;
	float m_courtesy_zone;
	int16 m_bufferSizeRequired;
	int16 m_dataSize;
	int16 m_id;
	SpooledEntryID m_entryID;
	SpooledEntryID m_entityIDBeingReleased;
	SEState m_state;
	TTNZone m_ttn_zone;
	SpooledPackageType m_package_type;
	ESpoolPriority m_priority;
	CityEntityType m_city_entity_type;
	uint8_t m_slot_type;
	int8 m_bPermanentRegion;
	int8 m_status;
	bool m_initial_nominate;
	bool m_in_city_schedule;
	bool m_required_swap;
	bool m_validEntryID_ToRelease;
	bool m_busy;
	bool m_required_at_position;
	
public:
	SpoolableEntity& operator=();
	SpoolableEntity();
	SpoolableEntity();
	void ResetTTN();
	void ReduceTTNto(float candidate);
	void Step(TTNZone zone);
	bool DoneYet();
	float TTN();
	void SetTTN(float ttn);
	int GetRequiredBufferSize();
	int GetChunkID();
	void SetChunkID(int id);
	void SetPosition(MAv2 *position);
	MAv2* GetPosition();
	ESrStatus GetStatus();
	void SetStatus(ESrStatus status);
	void SetDataSize(int size);
	int GetDataSize();
	float TTL();
	void SetBufferSizeRequired(int bufferSize);
	bool IsThePermanentRegion();
	bool IsAnInteriorInt();
	void SetPermenantRegion(int8 value);
	void SetSpooLoader(CAutoPtr<SpoolLoader,int> loader);
	CAutoPtr<SpoolLoader,int> GetSpoolLoader();
	void SetBusyStatus();
	void SetBusy(bool busy);
	bool GetBusyStatus();
	void SetPriority(ESpoolPriority priority);
	ESpoolPriority GetPriority();
	void Reset();
	void Release(bool shutting_down);
	void ReleaseBuffer(bool shutting_down);
	SpooledEntryID GetEntryID();
	void SetEntryID(SpooledEntryID entryID);
	bool IsCitySpool();
	void SetCityEntityType(CityEntityType entity);
	CityEntityType GetCityEntityType();
	void SetTTL(float ttl);
	void SetInitialNominate(bool initial_nominate);
	bool GetInitialNominate();
	void SetCourtesyZone(float courtesy_zone);
	float GetCourtesyZone();
	void SetResident();
	void SetNonResident();
	bool IsResident();
	void MakeResident();
	void SetCityScheduled();
	bool IsCityScheduled();
	void SetSlotType(uint8_t slot_type);
	SpooledEntryID* GetEntryIDBeingSpooledOut();
	void SetSpooledPackageType(SpooledPackageType type);
	SpooledPackageType GetSpooledPackageType();
	bool IsUnregisteringBuffer();
	bool AquiredBuffer();
	bool ReadyToLoad();
	bool IsLoading();
	bool IsFinishedLoading();
	void StartLoading();
	void FinishLoading();
	char* GetState();
	char* GetTTNZone();
private:
	void SwitchToNotNeededState();
	void TryGetSwapBufferLock();
	void SetupReleaseNowState();
	void UnRegisteringStep();
};

extern char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
extern __wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;


#endif // PROJECTS_DRIVER4_SPOOLING_SPOOLABLEENTITY_H
