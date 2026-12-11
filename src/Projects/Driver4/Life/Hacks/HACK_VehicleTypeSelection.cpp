// STATUS: PORTED note: 0x1d2d50 FAILs on 3 trials only in bytes past the token's NUL read from uninitialised stack (mocked ScanString fills part of token); parser kept in raw storage like the PS2
// bucket: auto   PS2 file: Projects/Driver4/Life/Hacks/HACK_VehicleTypeSelection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Hacks/HACK_VehicleTypeSelection.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d2d50 VEHICLE_SELECTION_HACK::HACK_ConstructVehicleLookupTables
void VEHICLE_SELECTION_HACK__HACK_ConstructVehicleLookupTables() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CTextFileParser fileParser;
	// int counter;
	// char *buffer;
	// char token[128];
  bool bVar1;
  CHAR_CODE CVar2;
  long lVar3;
  int iVar4;
  int iVar5;
  // raw storage: the PS2 constructs/destroys the parser explicitly (no implicit ctor/dtor calls)
  alignas(CTextFileParser) unsigned char fileParser_storage[sizeof(CTextFileParser)];
  CTextFileParser &fileParser = *(CTextFileParser *)fileParser_storage;
  char token [128];
  char *buffer;
  
  if (_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch != (sNameToEVehicleType *)0x0) {
    iVar5 = 0;
    new ((void *)(&fileParser)) CTextFileParser();
    buffer = ((CTextFileParser *)(&fileParser))->CTextFileParser::OpenFile((char *)"Vehicles\134Vehicles.txt");
    if (buffer == (char *)0x0) {
      ((CTextFileParser *)(&fileParser))->~CTextFileParser();
    }
    else {
      do {
        bVar1 = ((CTextFileParser *)(&fileParser))->CTextFileParser::AreYouDoneYet();
      } while (!bVar1);
      ((CTextFileParser *)(&fileParser))->CTextFileParser::SkipWhiteSpace(buffer);
      iVar4 = 0;
      while( true ) {
        CVar2 = ((CTextFileParser *)(&fileParser))->CTextFileParser::GetCharCode(buffer);
        if (CVar2 == CC_EOF) break;
        bVar1 = ((CTextFileParser *)(&fileParser))->CTextFileParser::ScanString(token, buffer, 0x80);
        if (bVar1) {
          lVar3 = strcasecmp(token,(char *)"ENDVEHCILES");
          if (lVar3 != 0) {
            strcpy(_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch->str + iVar4,token);
            *(int *)(_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch->str + iVar4 + 0x80) = iVar5;
            iVar4 = iVar4 + 0x84;
            iVar5 = iVar5 + 1;
          }
        }
        else {
          ((CTextFileParser *)(&fileParser))->CTextFileParser::ScanWord(token, buffer, 0x80);
          strcasecmp(token,(char *)"ENDVEHICLES");
        }
      }
      _22VEHICLE_SELECTION_HACK_numVehicles = iVar5;
      ((CTextFileParser *)(&fileParser))->~CTextFileParser();
    }
  }
  return;
}

// 0x1d2eb8 VEHICLE_SELECTION_HACK::AllocateVehicleSelectionHackTable
void VEHICLE_SELECTION_HACK__AllocateVehicleSelectionHackTable() {
	if (_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch == nullptr) {
		_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch = (sNameToEVehicleType *)operator_new___(0x4410, (char *)"z:/Projects/Driver4/Life/Hacks/HACK_VehicleTypeSelection.cpp", 0x42);
	}
}

// 0x1d2f00 VEHICLE_SELECTION_HACK::FreeVehicleSelectionHackTable
void VEHICLE_SELECTION_HACK__FreeVehicleSelectionHackTable() {
  if (_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch != nullptr) {
    __builtin_vec_delete(_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch);
    _22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch = nullptr;
  }
  return;
}

// 0x1d2f40 VEHICLE_SELECTION_HACK::GetCurrentVehicleType
int VEHICLE_SELECTION_HACK__GetCurrentVehicleType() {
	return _22VEHICLE_SELECTION_HACK_currentVehicleType;
}

// 0x1d2f60 VEHICLE_SELECTION_HACK::GetCurrentVehicleName
char *VEHICLE_SELECTION_HACK__GetCurrentVehicleName() {
  if (_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch == nullptr) {
    return (char *)"error";
  }
  if (_22VEHICLE_SELECTION_HACK_currentVehicle == -1) {
    return (char *)"Default";
  }
  return _22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch[_22VEHICLE_SELECTION_HACK_currentVehicle].str;
}

// 0x1d2fb0 VEHICLE_SELECTION_HACK::PrevVehicle
void VEHICLE_SELECTION_HACK__PrevVehicle() {
  _22VEHICLE_SELECTION_HACK_currentVehicle = _22VEHICLE_SELECTION_HACK_currentVehicle + -1;
  if (_22VEHICLE_SELECTION_HACK_currentVehicle < -1) {
    _22VEHICLE_SELECTION_HACK_currentVehicle = _22VEHICLE_SELECTION_HACK_numVehicles + -1;
  }
  if (_22VEHICLE_SELECTION_HACK_currentVehicle == -1) {
    _22VEHICLE_SELECTION_HACK_currentVehicleType = _22VEHICLE_SELECTION_HACK_currentVehicle;
    return;
  }
  if (_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch != nullptr) {
    _22VEHICLE_SELECTION_HACK_currentVehicleType = _22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch[_22VEHICLE_SELECTION_HACK_currentVehicle].type;
  }
  return;
}

// 0x1d3020 VEHICLE_SELECTION_HACK::NextVehicle
void VEHICLE_SELECTION_HACK__NextVehicle() {
  _22VEHICLE_SELECTION_HACK_currentVehicle = _22VEHICLE_SELECTION_HACK_currentVehicle + 1;
  if (_22VEHICLE_SELECTION_HACK_numVehicles <= _22VEHICLE_SELECTION_HACK_currentVehicle) {
    _22VEHICLE_SELECTION_HACK_currentVehicle = -1;
  }
  if (_22VEHICLE_SELECTION_HACK_currentVehicle == -1) {
    _22VEHICLE_SELECTION_HACK_currentVehicleType = _22VEHICLE_SELECTION_HACK_currentVehicle;
    return;
  }
  if (_22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch != nullptr) {
    _22VEHICLE_SELECTION_HACK_currentVehicleType = _22VEHICLE_SELECTION_HACK_NameToEVehicleTypeMatch[_22VEHICLE_SELECTION_HACK_currentVehicle].type;
  }
  return;
}

