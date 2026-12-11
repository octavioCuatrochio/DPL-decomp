// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleBehaviour_InputMap.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleBehaviour_InputMap.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2f86f8 CVehicleBehaviour_InputMap::Step
void CVehicleBehaviour_InputMap::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SVehicleManipulationPacket packet;
	// float &f;
	// float fSpeed;
	// MAreal y;
	// PS2 FPU max.s / min.s
	struct Fpu {
		static float max(float a, float b) { return a > b ? a : b; }
		static float min(float a, float b) { return a < b ? a : b; }
	};
	IInputMap *input;
	bool edge = false;
	if (this->m_bLastAccel == false) {
		input = this->m_piInputMap.m_pPointer;
		edge = input->IsPressed(EInputAction_Vehicle_Accelerate);
	}
	this->m_bAccelerateEdge = edge;
	input = this->m_piInputMap.m_pPointer;
	this->m_bLastAccel = input->IsPressed(EInputAction_Vehicle_Accelerate);
	SVehicleManipulationPacket packet;
	packet.fThrust = 0.0f;
	packet.fSteerValue = 0.0f;
	packet.fBurnout = 0.0f;
	packet.fHornVolume = 0.0f;
	packet.fLeanFB = 0.0f;
	packet.bHandbrake = false;
	packet.bNitro = false;
	packet.bAction1 = false;
	packet.bBrakeIsPressed = false;
	input = this->m_piInputMap.m_pPointer;
	packet.bHandbrake = input->IsPressed(EInputAction_Vehicle_HandBrake);
	// burnout
	bool checkSpecification = true;
	input = this->m_piInputMap.m_pPointer;
	if (!input->IsPressed(EInputAction_Vehicle_BurnOut)) {
		input = this->m_piInputMap.m_pPointer;
		if (input->IsPressed(EInputAction_Vehicle_Accelerate)) {
			input = this->m_piInputMap.m_pPointer;
			if (input->IsPressed(EInputAction_Vehicle_Reverse)) {
				input = this->m_piInputMap.m_pPointer;
				packet.fBurnout = input->GetValue(EInputAction_Vehicle_Accelerate);
				checkSpecification = false;
			}
		}
	}
	if (checkSpecification) {
		CAutoPtr_const_IVehicleSpecification_int_ specification = this->m_piVehicle.m_pPointer->GetSpecification();
		bool overloads = ((CVehicleSpecification *)specification.m_pPointer)->CVehicleSpecification::VehicleOverloadsBurnoutControl();
		if (overloads) {
			input = this->m_piInputMap.m_pPointer;
			packet.fBurnout = input->GetValue(EInputAction_Vehicle_BurnOut);
		} else if (packet.bHandbrake != false) {
			packet.fBurnout = 0.0f;
		} else {
			input = this->m_piInputMap.m_pPointer;
			packet.fBurnout = input->GetValue(EInputAction_Vehicle_BurnOut);
		}
	}
	input = this->m_piInputMap.m_pPointer;
	packet.fSteerValue = input->GetValue(EInputAction_Vehicle_Steer);
	if (this->m_bIsBike) {
		input = this->m_piInputMap.m_pPointer;
		packet.fLeanFB = input->GetValue(EInputAction_Vehicle_LeanFB);
	} else {
		packet.fLeanFB = 0.0f;
	}
	input = this->m_piInputMap.m_pPointer;
	packet.bAction1 = input->IsPressed(EInputAction_Vehicle_Action1);
	// nitro double tap
	if (this->m_nitrostate != false) {
		input = this->m_piInputMap.m_pPointer;
		this->m_nitrostate = input->IsPressed(EInputAction_Vehicle_Accelerate);
		this->m_nitrotaptime = 0.0f;
	} else {
		this->m_nitrotaptime = Fpu::max(this->m_nitrotaptime - 0.008333334f, 0.0f);
		input = this->m_piInputMap.m_pPointer;
		if (input->IsPressed(EInputAction_Vehicle_Accelerate) && this->m_bAccelerateEdge != false) {
			float tap = this->m_nitrotaptime;
			if (tap < 0.4f && 0.0f < tap) {
				this->m_nitrotaptime = 0.0f;
				this->m_nitrostate = true;
			} else {
				this->m_nitrotaptime = 0.5f;
			}
		}
	}
	bool nitroState = this->m_nitrostate;
	g_DebugNitro = nitroState;
	packet.bNitro = nitroState;
	bool nitroAccelerate = false;
	input = this->m_piInputMap.m_pPointer;
	if (input->IsPressed(EInputAction_Vehicle_Nitro)) {
		input = this->m_piInputMap.m_pPointer;
		nitroAccelerate = input->IsPressed(EInputAction_Vehicle_Accelerate);
	}
	packet.bNitro = nitroState || nitroAccelerate;
	// steering assist at low speed
	float fSpeed = this->m_piVehicle.m_pPointer->GetSpeed();
	if (fSpeed < 10.0f) {
		if (5.0f <= fSpeed) {
			packet.fSteerValue = (10.0f - fSpeed) * 0.09090909f * packet.fSteerValue + packet.fSteerValue;
		} else {
			packet.fSteerValue = packet.fSteerValue * 1.4545455f;
		}
	}
	// thrust
	input = this->m_piInputMap.m_pPointer;
	if (input->IsPressed(EInputAction_Vehicle_Reverse)) {
		input = this->m_piInputMap.m_pPointer;
		float reverse = Fpu::max(input->GetValue(EInputAction_Vehicle_Reverse), 0.0f);
		packet.fThrust = -reverse;
		input = this->m_piInputMap.m_pPointer;
		if (input->IsPressed(EInputAction_Vehicle_Accelerate)) {
			input = this->m_piInputMap.m_pPointer;
			float accelerate = input->GetValue(EInputAction_Vehicle_Accelerate);
			accelerate = Fpu::min(Fpu::max(accelerate, reverse), 1.0f);
			packet.fThrust = packet.fThrust + accelerate;
		}
		packet.bBrakeIsPressed = true;
	} else {
		input = this->m_piInputMap.m_pPointer;
		packet.fThrust = input->GetValue(EInputAction_Vehicle_Accelerate);
		packet.bBrakeIsPressed = false;
	}
	packet.fThrust = Fpu::max(Fpu::min(packet.fThrust, 1.0f), -1.0f);
	input = this->m_piInputMap.m_pPointer;
	packet.fHornVolume = input->IsPressed(EInputAction_Vehicle_Horn) ? 1.0f : 0.0f;
	if (packet.fThrust != 0.0f) {
		g_bPlayerHandbrake = false;
	}
	if (g_bPlayerHandbrake != false || g_bdisablePlayerInput != false) {
		packet.fHornVolume = 0.0f;
		packet.bHandbrake = true;
		packet.fBurnout = 0.0f;
		packet.fSteerValue = 0.0f;
		packet.fThrust = 0.0f;
	}
	this->m_piVehicle.m_pPointer->SendManipulationPacket(packet);
}

// 0x2f8ce0 CVehicleBehaviour_InputMap::~CVehicleBehaviour_InputMap
CVehicleBehaviour_InputMap::~CVehicleBehaviour_InputMap() {

  return;
}

// 0x2f8d10 CVehicleBehaviour_InputMap::Initialise
void CVehicleBehaviour_InputMap::Initialise(CVehicleManipulator piVehicle, struct CAutoPtr_const_IInputMap_int_ piInputMap) {
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  EFactoryType handlingType;
  
  (this->m_piInputMap).m_pPointer = piInputMap.m_pPointer;
  (this->m_piVehicle).m_pPointer = piVehicle.m_pPointer;
  this_00 = ((piVehicle.m_pPointer))->GetSpecification();
  handlingType = (((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
  this->m_bLastAccel = false;
  this->m_nitrotaptime = 0.0f;
  this->m_bIsBike = handlingType == EFactoryType_Bike_Handling;
  this->m_nitrostate = false;
  this->m_bAccelerateEdge = false;
  return;
}

