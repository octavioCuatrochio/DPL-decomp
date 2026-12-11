// STATUS: NOT STARTED

#include "SpoolableEntity.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9614;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
__wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

void SpoolableEntity::Step(TTNZone zone) {
	bool immediate_release;
}

void SpoolableEntity::ReleaseBuffer(bool shutting_down) {}

void SpoolableEntity::SwitchToNotNeededState() {
	bool final_swap;
}

void SpoolableEntity::SetupReleaseNowState() {}

SpoolableEntity* SpoolableEntity::SpoolableEntity() {
	MAv2 *this;
}

void SpoolableEntity::ResetTTN() {}

void SpoolableEntity::ReduceTTNto(float candidate) {
	MAreal x;
	MAreal y;
}

void SpoolableEntity::SetTTN(float ttn) {}

bool SpoolableEntity::DoneYet() {}

float SpoolableEntity::TTN() {}

int SpoolableEntity::GetRequiredBufferSize() {}

int SpoolableEntity::GetChunkID() {}

void SpoolableEntity::SetChunkID(int id) {}

void SpoolableEntity::SetPosition(MAv2 *position) {}

MAv2* SpoolableEntity::GetPosition() {}

ESrStatus SpoolableEntity::GetStatus() {}

void SpoolableEntity::SetStatus(ESrStatus status) {}

void SpoolableEntity::SetDataSize(int size) {}

int SpoolableEntity::GetDataSize() {}

float SpoolableEntity::TTL() {
	SpoolableEntity *this;
}

void SpoolableEntity::SetBufferSizeRequired(int bufferSize) {
	SpoolableEntity *this;
	int size;
}

bool SpoolableEntity::IsThePermanentRegion() {}

bool SpoolableEntity::IsAnInteriorInt() {}

void SpoolableEntity::SetPermenantRegion(int8 value) {}

void SpoolableEntity::SetSpooLoader(CAutoPtr<SpoolLoader,int> loader) {}

CAutoPtr<SpoolLoader,int> SpoolableEntity::GetSpoolLoader() {}

void SpoolableEntity::SetBusyStatus() {}

void SpoolableEntity::SetBusy(bool busy) {}

bool SpoolableEntity::GetBusyStatus() {}

void SpoolableEntity::SetPriority(ESpoolPriority priority) {}

ESpoolPriority SpoolableEntity::GetPriority() {}

void SpoolableEntity::Reset() {}

void SpoolableEntity::Release(bool shutting_down) {
	SpoolableEntity *this;
}

SpooledEntryID SpoolableEntity::GetEntryID() {}

void SpoolableEntity::SetEntryID(SpooledEntryID entryID) {}

bool SpoolableEntity::IsCitySpool() {}

void SpoolableEntity::SetCityEntityType(CityEntityType entity) {}

CityEntityType SpoolableEntity::GetCityEntityType() {}

void SpoolableEntity::SetTTL(float ttl) {}

void SpoolableEntity::SetInitialNominate(bool initial_nominate) {}

bool SpoolableEntity::GetInitialNominate() {}

void SpoolableEntity::SetCourtesyZone(float courtesy_zone) {}

float SpoolableEntity::GetCourtesyZone() {}

void SpoolableEntity::SetResident() {}

void SpoolableEntity::SetNonResident() {}

void SpoolableEntity::MakeResident() {}

bool SpoolableEntity::IsResident() {}

void SpoolableEntity::SetCityScheduled() {}

bool SpoolableEntity::IsCityScheduled() {}

void SpoolableEntity::SetSlotType(uint8_t slot_type) {}

SpooledEntryID* SpoolableEntity::GetEntryIDBeingSpooledOut() {}

void SpoolableEntity::SetSpooledPackageType(SpooledPackageType type) {}

SpooledPackageType SpoolableEntity::GetSpooledPackageType() {}

bool SpoolableEntity::IsUnregisteringBuffer() {}

bool SpoolableEntity::AquiredBuffer() {}

bool SpoolableEntity::ReadyToLoad() {}

bool SpoolableEntity::IsLoading() {}

bool SpoolableEntity::IsFinishedLoading() {}

void SpoolableEntity::StartLoading() {}

void SpoolableEntity::FinishLoading() {}

void SpoolableEntity::TryGetSwapBufferLock() {}

void SpoolableEntity::UnRegisteringStep() {}
