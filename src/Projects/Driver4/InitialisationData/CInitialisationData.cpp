// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/InitialisationData/CInitialisationData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/InitialisationData/CInitialisationData.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x17f3f8 CInitialisationData::GetStartLocation
struct MAv4 CInitialisationData::GetStartLocation() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 startPos;
  MAv4 MVar1;
  bool bVar2;
  MAv4 startPos{};
  
  if (this->m_bStartLocationChanged == false) {
    bVar2 = ((CLevelList *)(&gs_LevelList))->CLevelList::GetForcedStartPosition(startPos);
    if (!bVar2) {
      AP_F4(startPos.m_Vector)[2] = (this->m_data).afStartPosition[1];
      AP_F4(startPos.m_Vector)[0] = (this->m_data).afStartPosition[0];
      AP_F4(startPos.m_Vector)[3] = 1.0f;
      AP_F4(startPos.m_Vector)[1] = 0.0f;
    }
  }
  else {
    AP_F4(startPos.m_Vector)[0] = AP_F4((this->m_startLocation).m_Vector)[0];
    AP_F4(startPos.m_Vector)[1] = AP_F4((this->m_startLocation).m_Vector)[1];
    AP_F4(startPos.m_Vector)[2] = AP_F4((this->m_startLocation).m_Vector)[2];
    AP_F4(startPos.m_Vector)[3] = AP_F4((this->m_startLocation).m_Vector)[3];
  }
  AP_F4(MVar1.m_Vector)[1] = AP_F4(startPos.m_Vector)[1];
  AP_F4(MVar1.m_Vector)[0] = AP_F4(startPos.m_Vector)[0];
  AP_F4(MVar1.m_Vector)[2] = AP_F4(startPos.m_Vector)[2];
  AP_F4(MVar1.m_Vector)[3] = AP_F4(startPos.m_Vector)[3];
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

// 0x17f498 CInitialisationData::Initialise
struct CAutoPtr_IInitialisationData_int_ CInitialisationData::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CInitialisationData *pToCopy;
	// struct CInitialisationData *from;
	// struct CInitialisationData *p;
	// struct IInitialisationData *from;
                    /* end of inlined section */
  this->m_bStartLocationChanged = false;
  return CAutoPtr_IInitialisationData_int_{(decltype(CAutoPtr_IInitialisationData_int_::m_pPointer))((IInitialisationData *)this)};
}

// 0x17f4a8 CInitialisationData::SetLevel
void CInitialisationData::SetLevel(uint32 levelIndex) {
  ((CLevelList *)(&gs_LevelList))->SetLevel(levelIndex);
  return;
}

// 0x17f4c8 CInitialisationData::SetStartLocation
void CInitialisationData::SetStartLocation(MAv4ref startLocation) {
  AP_COPY4((this->m_startLocation).m_Vector, startLocation.m_Vector);
  this->m_bStartLocationChanged = true;
  return;
}

// 0x17f4d8 CInitialisationData::SetMission
void CInitialisationData::SetMission(EMS_MissionID eMission) {
  return;
}

// 0x17f4e0 CInitialisationData::GetMission
EMS_MissionID CInitialisationData::GetMission() {
  return this->m_eMission;
}

// 0x17f4e8 CInitialisationData::GetEra
EType__10_7258 CInitialisationData::GetEra() {
  EType__10_7258 era;
  
  era = ((CLevelList *)(&gs_LevelList))->GetEra();
  return era;
}

// 0x17f508 CInitialisationData::GetCity
EMS_City CInitialisationData::GetCity() {
  return EMS_C_None;
}

// 0x17f510 CInitialisationData::GetCityName
char *CInitialisationData::GetCityName() {
  char *levelName;
  
  levelName = ((CLevelList *)(&gs_LevelList))->GetLevelName(-1);
  return levelName;
}

// 0x17f538 CInitialisationData::GetLifeSpoolFile
char *CInitialisationData::GetLifeSpoolFile() {
  char *lifeSpoolFile;
  
  lifeSpoolFile = ((CLevelList *)(&gs_LevelList))->GetLifeSpoolFile();
  return lifeSpoolFile;
}

// 0x17f558 CInitialisationData::GetCityFilename
struct quick_fixed_string_64_ CInitialisationData::GetCityFilename() {
	quick_fixed_string_64_ result{};
	strcpy(result.m_str, ((CLevelList *)(&gs_LevelList))->GetLevelFilename());
	return result;
}

// 0x17f598 CInitialisationData::GetCharactersFilename
struct quick_fixed_string_64_ CInitialisationData::GetCharactersFilename() {
	quick_fixed_string_64_ result{};
	strcpy(result.m_str, ((CLevelList *)(&gs_LevelList))->GetCharacterModelsFilename());
	return result;
}

// 0x17f5d8 CInitialisationData::GetCharacterAnimationsFilename
struct quick_fixed_string_64_ CInitialisationData::GetCharacterAnimationsFilename() {
	quick_fixed_string_64_ result{};
	strcpy(result.m_str, ((CLevelList *)(&gs_LevelList))->GetAnimationsFilename());
	return result;
}

// 0x17f618 CInitialisationData::GetSpooledVehicleFilename
struct quick_fixed_string_64_ CInitialisationData::GetSpooledVehicleFilename() {
	quick_fixed_string_64_ result{};
	strcpy(result.m_str, ((CLevelList *)(&gs_LevelList))->GetSpooledVehicleFilename());
	return result;
}

// 0x17f658 CInitialisationData::GetVehicleGlobalTexturesFilename
struct quick_fixed_string_64_ CInitialisationData::GetVehicleGlobalTexturesFilename() {
	quick_fixed_string_64_ result{};
	strcpy(result.m_str, ((CLevelList *)(&gs_LevelList))->GetGlobalVehicleTextureFilename());
	return result;
}

// 0x17f698 CInitialisationData::GetNumberOfPlayerSelectedVehicles
unsigned int CInitialisationData::GetNumberOfPlayerSelectedVehicles() {
  return 0;
}

// 0x17f6a0 CInitialisationData::GetPlayerSelectedVehicle
tVehicleModelUID CInitialisationData::GetPlayerSelectedVehicle(unsigned int i) {
  tVehicleModelUID startVehicle;
  
  startVehicle = (this)->GetStartVehicle();
  return startVehicle;
}

// 0x17f6c8 CInitialisationData::GetMissionFilename
struct quick_fixed_string_64_ CInitialisationData::GetMissionFilename() {
	quick_fixed_string_64_ result{};
	strcpy(result.m_str, ((CLevelList *)(&gs_LevelList))->GetBaseLifeEvent());
	return result;
}

// 0x17f708 CInitialisationData::GetStartVehicle
tVehicleModelUID CInitialisationData::GetStartVehicle() {
  return tVehicleModelUID_First;
}

// 0x17f710 CInitialisationData::GetForcedStartLocation
bool CInitialisationData::GetForcedStartLocation(struct MAv4 &location) {
	// locals in the PS2 build (incl. inlined callees):
	// bool startChanged;
	auto *location__p = &location;
  bool startChanged;
  float fVar2;
  float fVar3;
  float fVar4;
  
  startChanged = true;
  if (this->m_bStartLocationChanged == false) {
    startChanged = ((CLevelList *)(&gs_LevelList))->CLevelList::GetForcedStartPosition(*(location__p));
  }
  else {
    fVar2 = AP_F4((this->m_startLocation).m_Vector)[1];
    fVar3 = AP_F4((this->m_startLocation).m_Vector)[2];
    fVar4 = AP_F4((this->m_startLocation).m_Vector)[3];
    AP_F4(location__p->m_Vector)[0] = AP_F4((this->m_startLocation).m_Vector)[0];
    AP_F4(location__p->m_Vector)[1] = fVar2;
    AP_F4(location__p->m_Vector)[2] = fVar3;
    AP_F4(location__p->m_Vector)[3] = fVar4;
  }
  return startChanged;
}

// 0x17f750 CInitialisationData::GetMood
char *CInitialisationData::GetMood() {
  char *moodFilename;
  
  moodFilename = ((CLevelList *)(&gs_LevelList))->GetMoodFilename();
  return moodFilename;
}

// 0x17f770 CInitialisationData::GetMapName
char *CInitialisationData::GetMapName() {
  char *mapFilename;
  
  mapFilename = ((CLevelList *)(&gs_LevelList))->GetMapFilename();
  return mapFilename;
}

// 0x17f790 CInitialisationData::GetWetness
float CInitialisationData::GetWetness() {
  return 0.0f;
}

// 0x17f7a0 CInitialisationData::GetMissionTextPackageFilename
char *CInitialisationData::GetMissionTextPackageFilename() {
  char *missionTextSpoolPackage;
  
  missionTextSpoolPackage = ((CLevelList *)(&gs_LevelList))->GetMissionTextSpoolPackage();
  return missionTextSpoolPackage;
}

// 0x39f270 CInitialisationData::~CInitialisationData
CInitialisationData::~CInitialisationData() {

  return;
}

