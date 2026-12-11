// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Car/handling.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Car/handling.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d2538 HAwheel::Reset
void HAwheel::Reset() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
  float susCompression2;
  
  this->susCompression = 0.0f;
  susCompression2 = this->susCompression;
  this->skiddingVelocity = susCompression2;
  AP_SET4((this->m_contactFrame).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_pointVelocity).m_Vector, susCompression2, susCompression2, susCompression2, susCompression2);
  AP_SET4((this->m_rubberDeformation).m_Vector, susCompression2, susCompression2, susCompression2, 0.0f);
  this->surfaceType = -1;
  AP_SET4((this->m_contactFrame).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_contactFrame).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_contactFrame).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  this->contactspeed = susCompression2;
  this->LF = susCompression2;
  this->skiddingAmount = susCompression2;
  return;
}

// 0x3d2798 CAR_DATA_D3P::CAR_DATA_D3P
CAR_DATA_D3P::CAR_DATA_D3P() {
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar4 = 1.0f;
  fVar3 = 0.0f;
  fVar2 = 0.0f;
  fVar1 = 0.0f;
  this->body = nullptr;
  this->direction = 0.0f;
  this->wheelSpeedR = 0.0f;
  this->wheelSpeedF = 0.0f;
  this->speed = 0.0f;
  this->numwheels = 0;
  this->forceautobrake = 0.0f;
  this->acceleration = 0.0f;
  this->wheelAngle = 0.0f;
  this->fwheelspin = 0.0f;
  this->handbrake = 0;
  this->autobrake = 0.0f;
  this->aggressiveBraking = '\0';

  this->firstFrame = true;
  this->TractionTweak = 1.0f;
  this->m_iSuspensionCheckFlag = 1;
  this->mypri = eVehicleControlCivAIBeached;
  this->brakeLockDelay = 0.25f;
  AP_SET4((this->where).m_Matrix.col[3], fVar1 * fVar1, fVar2 * fVar2, fVar3 * fVar3, fVar4 * fVar4);
  AP_SET4((this->where).m_Matrix.col[0], fVar4, fVar1, fVar2, fVar3);
  this->m_thrustInput = 0.0f;
  this->m_thrustInput2 = 0.0f;
  this->m_sunk = false;
  this->m_wheelsInWaterCount = 0;
  this->m_hasDriver = false;
  this->m_hasEverHadDriver = false;
  this->EngineTweak = 1.0f;
  this->m_burnOutInput = false;
  this->bcollisionclamp = false;
  this->m_accel_normal = 0.0f;
  this->bcheat = false;
  this->wheelsincontact = '\0';
  this->nitro = false;
  this->brakeLock = false;
  this->brakesLocking = false;
  this->RHdiff = 0.0f;
  AP_SET4((this->where).m_Matrix.col[2], fVar2, fVar3, fVar4, fVar1);
  AP_SET4((this->where).m_Matrix.col[1], fVar3, fVar4, fVar1, fVar2);
}

// 0x3d8278 HAwheel::HAwheel
HAwheel::HAwheel() {
	this->susCompression = 0.0f;
	// PS2 clears bits 0-3 and 6-12 of the flag word at 0x64 (smoking, skidding and pad are left alone)
	this->locked = 0;
	this->onGrass = 0;
	this->hitdynamic = 0;
	this->waterdetected = 0;
	this->ispresent = 0;
	this->isdetached = 0;
	this->isshot = 0;
	this->isforcing = 0;
	this->hblocks = 0;
	this->steering = 0;
	this->driving = 0;
	this->surfaceType = -1;
	AP_SET4((this->m_contactFrame).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	AP_SET4((this->m_rubberDeformation).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->contactspeed = 0.0f;
	this->LF = 0.0f;
	this->skiddingAmount = 0.0f;
	this->skiddingVelocity = 0.0f;
	AP_SET4((this->m_contactFrame).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4((this->m_contactFrame).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
	AP_SET4((this->m_contactFrame).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
}

