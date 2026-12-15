// STATUS: PORTED (retest 2026-12-11: RESULT OK)
// bucket: broken   PS2 file: Projects/Driver4/GameState/gamestate_vedit.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/gamestate_vedit.cpp
#include "dpl.h"
#include "ps2_softfp.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>

// 0x171b50 cGarageCamera::RecalculateMatrix
void cGarageCamera::RecalculateMatrix() {
	// blend between the current and the target camera placement
	float frac = m_Frac;
	float invFrac = 1.0f - frac;
	float distance = m_Z * frac + m_tZ * invFrac;
	float headingAngle = m_HO + (m_H * frac + m_tH * invFrac + 90.0f) * 0.017453294f;
	float elevationAngle = m_EO + (m_E * frac + m_tE * invFrac) * 0.017453294f;
	float offsetX = vu0_cos(headingAngle) * distance;
	float offsetY = vu0_sin(elevationAngle) * distance;
	float offsetZ = vu0_sin(headingAngle) * distance;

	MAv4 target;
	AP_F4(target.m_Vector)[0] = AP_F4(m_Origin.m_Vector)[0] * frac + AP_F4(m_tOrigin.m_Vector)[0] * invFrac;
	AP_F4(target.m_Vector)[1] = AP_F4(m_Origin.m_Vector)[1] * frac + AP_F4(m_tOrigin.m_Vector)[1] * invFrac;
	AP_F4(target.m_Vector)[2] = AP_F4(m_Origin.m_Vector)[2] * frac + AP_F4(m_tOrigin.m_Vector)[2] * invFrac;
	AP_F4(target.m_Vector)[3] = 1.0f;

	// cast a line from the target towards the wanted camera position so the camera does not go through walls
	PHLineCollisionParameters params;
	PHLineCollisionResult intersect;
	params.exclude = nullptr;
	if (m_piVehicle.m_pPointer != nullptr) {
		CAutoPtr_IHandling_int_ handling = m_piVehicle.m_pPointer->GetHandling();
		params.exclude = static_cast<IHandlingInternal *>(handling.m_pPointer)->GetPhysicsObject();
	}
	float wantedX = AP_F4(target.m_Vector)[0] + offsetX;
	float wantedY = AP_F4(target.m_Vector)[1] + offsetY;
	float wantedZ = AP_F4(target.m_Vector)[2] + offsetZ;
	float wantedW = AP_F4(target.m_Vector)[3] + 0.0f;
	float deltaX = wantedX - AP_F4(target.m_Vector)[0];
	float deltaY = wantedY - AP_F4(target.m_Vector)[1];
	float deltaZ = wantedZ - AP_F4(target.m_Vector)[2];
	float deltaW = wantedW - AP_F4(target.m_Vector)[3];
	float length = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ + deltaW * deltaW);
	float invLength = 1.0f / length;
	AP_F4(params.point.m_Vector)[0] = 0.0f + AP_F4(target.m_Vector)[0];
	AP_F4(params.point.m_Vector)[1] = 0.0f + AP_F4(target.m_Vector)[1];
	AP_F4(params.point.m_Vector)[2] = 0.0f + AP_F4(target.m_Vector)[2];
	AP_F4(params.point.m_Vector)[3] = 0.0f;
	params.length = length;
	AP_F4(params.direction.m_Vector)[0] = 0.0f + deltaX * invLength;
	AP_F4(params.direction.m_Vector)[1] = 0.0f + deltaY * invLength;
	AP_F4(params.direction.m_Vector)[2] = 0.0f + deltaZ * invLength;
	AP_F4(params.direction.m_Vector)[3] = 0.0f;
	params.lineCheck = 0x20;
	phLineCollision(g_physics_engine, &params, &intersect, 1, 0.3f, nullptr, nullptr, 4);

	MAv4 from;
	if (intersect.result == 2 && intersect.intercept != 0.0f) {
		AP_F4(from.m_Vector)[0] = AP_F4(target.m_Vector)[0] + deltaX * invLength * intersect.intercept;
		AP_F4(from.m_Vector)[1] = AP_F4(target.m_Vector)[1] + deltaY * invLength * intersect.intercept;
		AP_F4(from.m_Vector)[2] = AP_F4(target.m_Vector)[2] + deltaZ * invLength * intersect.intercept;
		AP_F4(from.m_Vector)[3] = AP_F4(target.m_Vector)[3] + deltaW * invLength * intersect.intercept;
	} else {
		AP_F4(from.m_Vector)[0] = wantedX;
		AP_F4(from.m_Vector)[1] = wantedY;
		AP_F4(from.m_Vector)[2] = wantedZ;
		AP_F4(from.m_Vector)[3] = wantedW;
	}
	MAv4 up;
	AP_SET4(up.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
	m_CacheMat = CreateLookAtMatrix(from, target, up);
}

// 0x171e48 cGarageCamera::SetVehicle
void cGarageCamera::SetVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cVehicleProperties *pProps;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal y;
  CAutoPtr_const_IVehicleSpecification_int_ CVar1;
  cVehicleProperties *pMods;
  MAv4 MVar2;
  cVehicleProperties *pProps;
  float fVar4;
  float bITCAST;
  float y2;
  MAreal MVar7;
  
  (this->m_piVehicle).m_pPointer = piVehicle.m_pPointer;
  if (piVehicle.m_pPointer == nullptr) {
    pProps = &_25nVehicleHardcodedDefaults_DefaultHandling;
  }
  else {
    CVar1 = ((piVehicle.m_pPointer))->GetSpecification();
    pProps = &(CVar1.m_pPointer)->m_HandlingMagicVals;
  }
  fVar4 = 0.0f;
  y2 = 0.0f;
  MVar2 = veditGarage__GetGarageDisplayPosition(this->m_Garage);
  bITCAST = BITCAST(float,pProps->m_TweakVals[0x10d].data);
  AP_SET4((this->m_tOrigin).m_Vector, AP_F4(MVar2.m_Vector)[0] + 0.0f, AP_F4(MVar2.m_Vector)[1] + bITCAST + 0.5f, AP_F4(MVar2.m_Vector)[2] + fVar4, AP_F4(MVar2.m_Vector)[3] + y2);
  if (piVehicle.m_pPointer != nullptr) {
    CVar1 = ((piVehicle.m_pPointer))->GetSpecification();
    pMods = ((piVehicle.m_pPointer))->GetVehicleProperties();
    MVar2 = (((CVehicleSpecification *)CVar1.m_pPointer))->CVehicleSpecification::GetWheelCentrePosition(eWheelFL, pMods);
    y2 = (CVar1.m_pPointer)->m_WheelRadii[2];
    fVar4 = AP_F4((this->m_tOrigin).m_Vector)[1];
    AP_F4((this->m_tOrigin).m_Vector)[3] = 1.0f;
    AP_F4((this->m_tOrigin).m_Vector)[1] = fVar4 + (AP_F4(MVar2.m_Vector)[1] - y2) + 0.8f;
  }
  MVar7 = veditGarage__GetGarageDisplayHeading(this->m_Garage);
  fVar4 = MVar7 + BITCAST(float,pProps->m_TweakVals[0xfb].data);
  if (this->m_Garage != eGarageHuntsPoint) {
    fVar4 = fVar4 + 180.0f;
  }
  this->m_tH = fVar4;
  this->m_tE = BITCAST(MAreal,pProps->m_TweakVals[0xfc].data);
  MVar7 = BITCAST(MAreal,pProps->m_TweakVals[0xfd].data);
  this->m_Frac = 1.0f;
  this->m_tZ = MVar7;
  return;
}

// 0x171fe0 D4SafeDeleteSomebodyElsesVehicle
void D4SafeDeleteSomebodyElsesVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
	Enum AIManagerVehicleType = NumberOf;
	CAutoPtr_IVehicle_int_ vehicleCopy;
	vehicleCopy.m_pPointer = piVehicle.m_pPointer;
	AIManagerClass *aiManager = (AIManagerClass *)(_7hamster_g_aSingletons[0x29]);
	AIVehicleAutoPtrClass aiVehicle = aiManager->AIManagerAIVehicle(piVehicle, AIManagerVehicleType);
	if (aiVehicle != (AIVehicleAutoPtrClass)nullptr) {
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
		if (player != nullptr) {
			CAutoPtr_CCharacter_int_ playerCharacterPtr = player->GetCharacter();
			CCharacter *character = playerCharacterPtr.m_pPointer;
			if (character != nullptr && character->IsDriving() && character->GetVehicle().m_pPointer == vehicleCopy.m_pPointer) {
				character->ExitVehicleImmediate();
				character->SetLodHint(ELodHint_DontDraw);
			}
		}
		aiManager->AIManagerVehicleDelete(vehicleCopy);
	}
}

// 0x1720e8 ParkVehicle
void ParkVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
	// Forwards every attractor found to the collector (attractor::AccessorObject<AlwaysTrue>).
	struct AlwaysTrueAccessor : public AccessorObjectBase {
		ICollector &m_collector;
		explicit AlwaysTrueAccessor(ICollector &collector) : m_collector(collector) {}
		void AddResult(attractor__Base &attractor, float distSq) override { m_collector.AddResult(attractor, distSq); }
	};
	bool typesToConsiderArray[4];
	SAttractorParkedVehicle *parkingspaces[16];
	Search search;
	// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
	alignas(attractor__ArrayInserterNearest_SAttractorParkedVehicle_) unsigned char attractorInserterStorage[sizeof(attractor__ArrayInserterNearest_SAttractorParkedVehicle_)];
	attractor__ArrayInserterNearest_SAttractorParkedVehicle_ &attractorInserter = *new (attractorInserterStorage) attractor__ArrayInserterNearest_SAttractorParkedVehicle_;
	MAm4 ori;
	MAv4 nearbyPos;
	CAutoPtr_IVehicle_int_ nearbyVehicle;
	IOverridePhysics__cMaskedSnapshot snap;

	memset(typesToConsiderArray, 0, 4);
	typesToConsiderArray[2] = true;
	search.m_type = EAttractorType_None;
	AP_SET4(search.m_where.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	search.m_radius = 0.0f;
	search.m_search_static_structures = false;
	search.m_search_runtime_structures = false;
	MAv4 position = (piVehicle.m_pPointer)->GetPosition();
	attractorInserter.m_array = parkingspaces;
	AlwaysTrueAccessor accessor(attractorInserter);
	AP_COPY4(search.m_where.m_Vector, position.m_Vector);
	search.m_radius = 75.0f;
	search.m_search_static_structures = true;
	attractorInserter.m_max_elements = 0x10;
	search.m_type = EAttractorType_ParkedVehicle;
	attractorInserter.m_is_sorted = false;
	attractorInserter.m_num_elements = 0;
	AP_COPY4(attractorInserter.m_pred.m_search_centre.m_Vector, search.m_where.m_Vector);
	((AttractorManager *)(_7hamster_g_aSingletons[0x30]))->FindAttractors(search, accessor);
	if (attractorInserter.m_num_elements == 0) {
		return;
	}
	for (uint i = 0; i < attractorInserter.m_num_elements; i++) {
		SAttractorParkedVehicle *space = parkingspaces[i];
		uint attempts = 0;
		bool spaceFree;
		// clear whatever vehicle is parked on the space (at most twice)
		while (true) {
			CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
			MAv4 spacePos = space->m_base.GetPosition();
			AP_SET4(nearbyPos.m_Vector, AP_F4(spacePos.m_Vector)[0] + 0.0f, AP_F4(spacePos.m_Vector)[1] + 1.0f,
			        AP_F4(spacePos.m_Vector)[2] + 0.0f, AP_F4(spacePos.m_Vector)[3] + 0.0f);
			unsigned int found = vehicleManager->GetNearbyVehicles(nearbyPos, &nearbyVehicle, 1, 1.5f);
			spaceFree = attempts < 2;
			if (found == 0) break;
			attempts++;
			spaceFree = attempts < 2;
			if (!spaceFree) break;
			D4SafeDeleteSomebodyElsesVehicle(nearbyVehicle);
		}
		if (!spaceFree) continue;
		// clear AI vehicles on the space, give up on the space if it stays occupied
		uint occupied = 0;
		float speed = 0.0f;
		while (true) {
			MovingObjectManagerClass *movingObjects = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
			MAv4 spacePos = space->m_base.GetPosition();
			MAv4 spaceDir = space->m_direction.GetDirection();
			bool isOccupied = movingObjects->locationOccupied(spacePos, spaceDir, speed, 1.0f, 1.0f, speed, typesToConsiderArray);
			if (!isOccupied) break;
			occupied++;
			if (occupied > 1) break;
			AIVehicleAutoPtrClass dummy = (AIVehicleAutoPtrClass)nullptr;
			spacePos = space->m_base.GetPosition();
			AIVector3FloatClass where;
			where.m_x = AP_F4(spacePos.m_Vector)[0];
			where.m_y = AP_F4(spacePos.m_Vector)[1];
			where.m_z = AP_F4(spacePos.m_Vector)[2];
			unsigned int numFound = AIManagerAIVehiclesInCylinder(where, 1.0f, 1.0f, &dummy, 1);
			if (numFound != 0 && dummy != (AIVehicleAutoPtrClass)nullptr) {
				AI__Manager__vehicleDelete(dummy);
			}
		}
		if (occupied >= 2) continue;

		snap.flags = 0;
		float zero = 0.0f;
		float fVar14 = zero;
		float fVar13 = zero;
		float fVar10 = zero;
		MAv4 spacePos = space->m_base.GetPosition();
		CAutoPtr_const_IVehicleSpecification_int_ spec = (piVehicle.m_pPointer)->GetSpecification();
		MAreal restHeight = ((CVehicleSpecification *)spec.m_pPointer)->GetRestHeight(true);
		MAv4 vin;
		AP_SET4(vin.m_Vector, AP_F4(spacePos.m_Vector)[0] + fVar10, AP_F4(spacePos.m_Vector)[1] + restHeight,
		        AP_F4(spacePos.m_Vector)[2] + fVar14, AP_F4(spacePos.m_Vector)[3] + fVar13);
		snap.SetPosition(vin);
		// orientation: forward = parking direction, up = world Y
		AP_SET4(ori.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
		AP_SET4(ori.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
		AP_SET4(ori.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(ori.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
		MAv4 spaceDir = space->m_direction.GetDirection();
		AP_COPY4(ori.m_Matrix.col[2], spaceDir.m_Vector);
		float *fwd = AP_F4(ori.m_Matrix.col[2]);
		AP_SET4(ori.m_Matrix.col[1], fVar10, 1.0f, fVar14, fVar13);
		fVar13 = fwd[2] * 1.0f - fwd[1] * fVar14;
		fVar14 = fVar14 * fwd[0] - fwd[2] * fVar10;
		fVar10 = fVar10 * fwd[1] - fwd[0] * 1.0f;
		AP_SET4(ori.m_Matrix.col[0], fVar13, fVar14, fVar10, 0.0f);
		float rightX = fwd[1] * fVar10 - fVar14 * fwd[2];
		float rightY = fwd[2] * fVar13 - fVar10 * fwd[0];
		float rightZ = fwd[0] * fVar14 - fVar13 * fwd[1];
		AP_SET4(ori.m_Matrix.col[1], rightX, rightY, rightZ, 0.0f);
		MAq qin = MAq::construct(ori);
		snap.SetOrientation(qin);
		(piVehicle.m_pPointer)->ApplyPhysicsState(&snap);
		(piVehicle.m_pPointer)->SetLodHint(ELodHint_Whatever);
		return;
	}
}

// 0x1725b8 garage_store::SaveModVehicleFelonyToSlot
void garage_store__SaveModVehicleFelonyToSlot() {
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicle_int_ vehicle;
		vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
		float felony = ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->GetVehicleFelonyLevel(vehicle, (AIFelonySystemPatrolCarTypeEnum)0);
		profile->m_vedit.sGarage.vehicles[(int)_12garage_store_MVgarageslot].felony = felony;
	}
}

// 0x172628 garage_store::RestoreModVehicleFelonyFromSlot
void garage_store__RestoreModVehicleFelonyFromSlot() {
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicle_int_ vehicle;
		vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->SetVehicleFelonyLevel(vehicle, profile->m_vedit.sGarage.vehicles[(int)_12garage_store_MVgarageslot].felony, (AIFelonySystemPatrolCarTypeEnum)0);
	}
}

// 0x172688 garage_store::SetCurrentModCar
void garage_store__SetCurrentModCar(struct CAutoPtr_IVehicle_int_ piVehicle, uint gslot, bool saving) {
	CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];

	if (piVehicle.m_pPointer == nullptr) {
		_12garage_store_pModBaseVO3 = nullptr;
		return;
	}
	if (piVehicle.m_pPointer != _12garage_store_piModVehicle.m_pPointer) {
		CAutoPtr_IInformOnDeletion_int_ informee;
		informee.m_pPointer = &_12garage_store_shortstop;
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicle_int_ oldSubject;
			oldSubject.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
			_12garage_store_piModVehicle.m_pPointer->SetCustomCarData(nullptr, nullptr, nullptr);
			D4SafeDeleteSomebodyElsesVehicle(_12garage_store_piModVehicle);
			vehicleManager->CancelInformOfDeletion(informee, oldSubject, 0);
		}
		_12garage_store_piModVehicle = piVehicle;
		CAutoPtr_const_IVehicle_int_ newSubject;
		newSubject.m_pPointer = piVehicle.m_pPointer;
		if (!vehicleManager->InformOfDeletion(informee, newSubject, 0)) {
			_12garage_store_pModBaseVO3 = nullptr;
			_12garage_store_piModVehicle.m_pPointer = nullptr;
			return;
		}
	}
	CAutoPtr_const_IVehicleSpecification_int_ spec = piVehicle.m_pPointer->GetSpecification();
	_12garage_store_pModBaseVO3 = &((CVehicleSpecification *)spec.m_pPointer)->m_HandlingMagicVals;
	if (_12garage_store_pModBaseVO3 == nullptr) {
		_12garage_store_piModVehicle.m_pPointer = nullptr;
		return;
	}
	SVehicle *slot = &profile->m_vedit.sGarage.vehicles[(int)gslot];
	_12garage_store_MVgarageslot = gslot;
	sCustomCar *modState = &slot->mod_state;
	if (modState == _12garage_store_piModVehicle.m_pPointer->GetCustomCarData()) {
		spec = piVehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		bool differs = false;
		if ((slot->make_ID & 0xfff) != (vehicleType & 0xfff)) {
			differs = slot->make_ID != 0xc9;
		}
		if (differs) {
			_12garage_store_piModVehicle.m_pPointer->SetCustomCarData(nullptr, nullptr, nullptr);
		}
	}
	if (modState == _12garage_store_piModVehicle.m_pPointer->GetCustomCarData()) {
		uint slotMake = slot->make_ID;
		spec = piVehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		if ((slotMake >> 0xc & 0xf) == (vehicleType >> 0xc & 0xf)) {
			_12garage_store_lastout = (tVehicleModelUID)slot->make_ID;
			return;
		}
	}
	_12garage_store_modprops = *_12garage_store_pModBaseVO3;
	unsigned char *pBuffer = slot->damage_state;
	sCustomCar *currentCustom = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	if (currentCustom == nullptr) {
		if (saving) {
			slot->felony = 0;
			slot->version = 2;
			slot->make_ID = 0xc9;
			modState->Reset();
			uint32 tint = piVehicle.m_pPointer->GetTint();
			uint32 colour = _12garage_store_pModBaseVO3->m_TweakVals[garage_store__SetCurrentModCar__colourlist[tint]].data;
			modState->basetint.rgb[0] = (unsigned char)(int)((float)(colour >> 0x18) * 0.003921569f * 255.0f);
			modState->basetint.rgb[1] = (unsigned char)(int)((float)((colour & 0xff0000) >> 0x10) * 0.003921569f * 255.0f);
			modState->basetint.rgb[2] = (unsigned char)(int)((float)((colour & 0xff00) >> 8) * 0.003921569f * 255.0f);
			garage_store__SaveModVehicleFelonyToSlot();
			piVehicle.m_pPointer->SaveCreationData(pBuffer, 0x80, 1);
		}
	} else {
		if (modState != _12garage_store_piModVehicle.m_pPointer->GetCustomCarData()) {
			slot->felony = 0;
			slot->version = 2;
			slot->make_ID = 0xc9;
			modState->Reset();
			*modState = *_12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
		}
		_12garage_store_piModVehicle.m_pPointer->SaveCreationData(pBuffer, 0x80, 1);
	}
	_12garage_store_piModVehicle.m_pPointer->SetCustomCarData(modState, &_12garage_store_modprops, pBuffer);
	spec = piVehicle.m_pPointer->GetSpecification();
	tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
	modState->Apply(&_12garage_store_modprops, _12garage_store_pModBaseVO3, (vehicleType >> 0xc & 0xf) != 0);
	if (!saving) {
		_12garage_store_piModVehicle.m_pPointer->RestoreDamage(pBuffer);
		garage_store__RestoreModVehicleFelonyFromSlot();
	}
	spec = piVehicle.m_pPointer->GetSpecification();
	slot->make_ID = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
	_12garage_store_lastout = (tVehicleModelUID)slot->make_ID;
}

// 0x172df8 garage_store::RefreshModVehicle
void garage_store__RefreshModVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCustomCar *pMods;
  sCustomCar *this_;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  tVehicleModelUID vehicleType;
  
  if (((_12garage_store_piModVehicle.m_pPointer != nullptr) && (_12garage_store_pModBaseVO3 != nullptr)) && (this_ = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData(), this_ != nullptr)) {
    this_00 = ((_12garage_store_piModVehicle.m_pPointer))->GetSpecification();
    vehicleType = (((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetVehicleType();
    this_->Apply(&_12garage_store_modprops, _12garage_store_pModBaseVO3, (vehicleType >> 0xc & 0xf) != 0);
  }
  return;
}

// 0x172ea0 garage_store::SeverModVehicleConnectionToProfile
void garage_store__SeverModVehicleConnectionToProfile() {
  if (_12garage_store_piModVehicle.m_pPointer != (IVehicle *)0x0) {
    ((_12garage_store_piModVehicle.m_pPointer))->SetCustomCarData((sCustomCar *)0x0, (cVehicleProperties *)0x0, 0);
    ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::CancelInformOfDeletion(CAutoPtr_IInformOnDeletion_int_{&_12garage_store_shortstop}, CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(_12garage_store_piModVehicle.m_pPointer)}, 0);
    _12garage_store_piModVehicle.m_pPointer = (IVehicle *)0x0;
    _12garage_store_pModBaseVO3 = (cVehicleProperties *)0x0;
    _12garage_store_MVgarageslot = 0;
  }
  return;
}

// 0x172f18 garage_store::HowManyVehiclesPlayerCollected
int32 garage_store__HowManyVehiclesPlayerCollected() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 nCount;
	// uint i;
	// int garageID;
  int iVar1;
  int *piVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = 0;
  uVar4 = 1;
  piVar2 = ((int *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_vedit.sGarage.vehicles[1].make_ID);
  do {
    iVar1 = *piVar2;
    uVar4 = uVar4 + 1;
    piVar2 = piVar2 + 0x42;
    if (iVar1 != 0xc9) {
      iVar3 = iVar3 + 1;
    }
  } while (uVar4 < 0x80);
  if (iVar3 == 0) {
    iVar3 = 1;
  }
  else if (0x4c < iVar3) {
    iVar3 = 0x4c;
  }
  return iVar3;
}

// 0x172f78 garage_store::SetRestoredSoftSavedVehicle
void garage_store__SetRestoredSoftSavedVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
  bool bVar1;
  CAutoPtr_const_IVehicleSpecification_int_ CVar2;
  
  if ((_12garage_store_SSgarageslot != -1) && (_12garage_store_piModVehicle.m_pPointer == (IVehicle *)0x0)) {
    _12garage_store_MVgarageslot = _12garage_store_SSgarageslot;
    _12garage_store_piModVehicle = piVehicle;
    bVar1 = ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::InformOfDeletion(CAutoPtr_IInformOnDeletion_int_{&_12garage_store_shortstop}, CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))(piVehicle.m_pPointer)}, 0);
    if (bVar1) {
      CVar2 = ((piVehicle.m_pPointer))->GetSpecification();
      _12garage_store_pModBaseVO3 = &(CVar2.m_pPointer)->m_HandlingMagicVals;
    }
    else {
      _12garage_store_piModVehicle.m_pPointer = (IVehicle *)0x0;
      _12garage_store_pModBaseVO3 = (cVehicleProperties *)0x0;
    }
  }
  return;
}

// 0x173028 sGetTuningLimits::GetAll
void sGetTuningLimits::GetAll(struct CAutoPtr_const_IVehicleSpecification_int_ piSpec) {
	cVehicleProperties temp;
	sCustomCar maxx0r;
	cVehicleProperties *pBase = &((CVehicleSpecification *)piSpec.m_pPointer)->m_HandlingMagicVals;

	temp = *pBase;
	maxx0r.Reset();
	maxx0r.KitParts = 0xffffffff;
	for (uint k = 0; k < 6; k++) {
		maxx0r.tunables[k] = tunable_limits[k][1];
	}
	maxx0r.Apply(&temp, pBase, true);
	for (uint i = 0; i < 5; i++) {
		eVPropID prop = Match(i);
		if (prop == eVPropTerminator) break;
		float tuned = BITCAST(float, temp.m_TweakVals[prop].data);
		float base = BITCAST(float, pBase->m_TweakVals[Match(i)].data);
		this->limits[i] = 0.0f;
		if (1e-05f < ABS(base)) {
			this->limits[i] = tuned / base;
		}
	}
}

// 0x173238 CGameState_VEdit::CGameState_VEdit
CGameState_VEdit::CGameState_VEdit() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  bool bVar1;
  int iVar2;
  sGetTuningLimits *psVar3;
  uint uVar4;

  uVar4 = 0;

  psVar3 = &this->m_TuningLimits;

  do {
    psVar3->limits[0] = 1.0f;
    uVar4 = uVar4 + 1;
    psVar3 = (sGetTuningLimits *)(psVar3->limits + 1);
  } while (uVar4 < 5);

  // PS2: the inlined cGarageCamera() of m_GarageCam = Initialise(eGarageHuntsPoint) here. dpl.h's cGarageCamera()
  // does exactly that and C++ runs it before this body, so calling it here too initialised the camera twice.

  (this->m_playList).nEntries = '\0';
  (this->m_playList).playOrder[0] = 0xff;
  (this->m_playList).nCurrent = '\0';
  (this->m_playList).pEntries = nullptr;
  iVar2 = -1;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  this->m_szSpeech[0] = (char *)"AUDIO:MUSIC\13401_2_TUT_01.XA";
  this->m_szSpeech[1] = (char *)"AUDIO:MUSIC\13401_2_TUT_02.XA";
  this->m_szSpeech[2] = (char *)"AUDIO:MUSIC\13401_2_TUT_03.XA";
  this->m_szSpeech[3] = (char *)"AUDIO:MUSIC\13401_2_TUT_04.XA";
  this->m_szSpeech[4] = (char *)"AUDIO:MUSIC\13401_2_TUT_05.XA";
  this->m_szSpeech[5] = (char *)"AUDIO:MUSIC\13401_2_TUT_06.XA";
  this->m_szSpeech[6] = (char *)"AUDIO:MUSIC\13401_2_TUT_07.XA";
  this->m_szSpeech[7] = (char *)"AUDIO:MUSIC\13401_2_TUT_08.XA";
  this->m_szSpeech[8] = (char *)"AUDIO:MUSIC\13401_2_TUT_NAG_01A.XA";
  this->m_szSpeech[9] = (char *)"AUDIO:MUSIC\13401_2_TUT_NAG_01B.XA";
  this->m_szSpeech[10] = (char *)"AUDIO:MUSIC\13401_2_TUT_NAG_01C.XA";
  this->m_szSpeech[0xb] = (char *)"AUDIO:MUSIC\13401_2_TUT_NAG_02A.XA";
  this->m_szSpeech[0xc] = (char *)"AUDIO:MUSIC\13401_2_TUT_NAG_02B.XA";
  this->m_szSpeech[0xd] = (char *)"AUDIO:MUSIC\13401_2_TUT_NAG_02C.XA";
  this->m_fStartTime = 0.0f;
  this->m_bTutorialRunthroughEnded = false;
  this->m_bDurationOver = false;
  this->m_nNegativeSpeechCycle = 0;
  this->m_Garage = eGarageHuntsPoint;
}

// 0x1733c0 SetupJumpToGarage
bool SetupJumpToGarage() {
	bool teleportrequired = false;
	IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
	if (player != nullptr) {
		MAv4 playerPos = player->GetPosition();
		eGarages garage = veditGarage__GetNearestGarage(playerPos, teleportrequired);
		if (!teleportrequired) {
			((CLoadingScreen *)(_7hamster_g_aSingletons[0x9f]))->Deactivate();
		} else {
			ITeleport *teleport = (ITeleport *)_7hamster_g_aSingletons[0x96];
			MAv4 displayPos = veditGarage__GetGarageDisplayPosition(garage);
			teleport->RequestTeleport(displayPos, 0.0f, true);
		}
	}
	return teleportrequired;
}

// 0x173478 CGameState_VEdit::OnEnterState
void CGameState_VEdit::OnEnterState() {
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CGameMusicManager *musicManager = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
	CUserCommandProxy *commandProxy = (CUserCommandProxy *)_7hamster_g_aSingletons[0x10];

	uint32 moodData = 0;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetMoodPrivate((ERendererMood)0x10, &moodData);
	((SimulationInputManager *)_7hamster_g_aSingletons[0x74])->Reconnect();
	((VisualsInputManager *)_7hamster_g_aSingletons[0x75])->Reconnect();
	((FrontendInputManager *)_7hamster_g_aSingletons[0x76])->Reconnect();
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Activate(false);
	_12garage_store_bInGarageMode = true;
	m_bNoController = false;
	_12garage_store_bDontPlayAcceptSound = false;
	m_nTutorialStartDelay = 0;
	_11veditGarage_g_TeleportRequest = eGarageNone;
	if (FindCarInGarage((tVehicleModelUID)0x2f) == 0) {
		veditGarage__AddVehicleToGarage((tVehicleModelUID)0x2f);
	}
	g_bMenuSFXDrawOverride = false;

	// work out which garage the player is at
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	m_Garage = eGarageHuntsPoint;
	m_bTeleporting = false;
	if (player != nullptr) {
		MAv4 playerPosition = player->GetPosition();
		m_Garage = veditGarage__GetNearestGarage(playerPosition, m_bTeleporting);
	}
	m_eCurrentState = eLoading;
	m_GarageCam.m_Garage = m_Garage;
	CAutoPtr_ICamera_int_ garageCamera;
	garageCamera.m_pPointer = &m_GarageCam;
	CAutoPtr_IVehicle_int_ noVehicle;
	noVehicle.m_pPointer = nullptr;
	m_GarageCam.SetVehicle(noVehicle);
	m_GarageCam.SyncCoords();
	m_GarageCam.m_EO = 0.0f;
	m_GarageCam.m_HO = 0.0f;
	m_GarageCam.RecalculateMatrix();
	m_bLoadingOn = false;
	m_bCustomColourMode = false;
	_11veditGarage_g_veditInfo.m_bTestTrackActive = false;
	_12garage_store_bTTA = false;
	_12garage_store_bentryvehicleexit = false;
	_11veditGarage_g_veditInfo.m_bWasInGarage = true;

	// reset the state of the editor
	m_SelectVehicleTimer = 0.0f;
	m_DialogTriggerMessage[0] = '\0';
	m_SavedSelectedSlotOnEnter = _12garage_store_MVgarageslot;
	m_CurPST = PST_INVALID;
	m_DisplayElevate = 0.0f;
	m_DisplayHeading = 0.0f;
	m_DisplayRotate = 0.0f;
	m_SelectedVehicle = tVehicleModelUID_Invalid;
	m_VehicleInNameBuffer = tVehicleModelUID_Invalid;
	m_EntryVehicleType = tVehicleModelUID_Invalid;
	m_SavedSelectedVehicleOnEnter = tVehicleModelUID_Invalid;
	m_LastVehicleLoaded = tVehicleModelUID_Invalid;
	m_VName = nullptr;
	m_piEntryVehicle.m_pPointer = nullptr;
	m_piDisplayVehicle.m_pPointer = nullptr;
	m_SavedModKitPartsOnEnter = 0;
	m_nVariationOnEnter = 0;
	AP_SET4(m_DisplayPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	m_bDialogReturn = false;
	m_bColourSaved = false;
	m_bSaveNoTint = false;
	m_PanelColourSaved = -1;
	m_bEntryVehicleSelected = false;
	m_EntryVehicleSlot = 0;
	m_nCurrentSelectedKit = 0;
	m_bSavedEntryVehicleSelectedOnEnter = false;
	m_bDroppingBack = false;
	CAutoPtr_IUserCommand_int_ noSender;
	noSender.m_pPointer = nullptr;
	commandProxy->IssueCommand((char *)"exitMenu", noSender);
	CGameOverlayManager *overlayManager = (CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
	overlayManager->EnableOverlays(false);
	overlayManager->EnableOverheadMap(false);
	((FrontendInputManager *)_7hamster_g_aSingletons[0x76])->DisableAction(EInputAction_Jukebox_NextTrack);
	((FrontendInputManager *)_7hamster_g_aSingletons[0x76])->DisableAction(EInputAction_Jukebox_PrevTrack);
	m_bLaunchOverwriteScreen = false;
	SavePlayerEntryCar();

	// put the player character back into the vehicle it came in (or onto its feet) and hide it
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer != nullptr) {
			CCharacter *playerCharacter = character.m_pPointer;
			playerCharacter->SetLodHint(ELodHint_DontDraw);
			CAutoPtr_IVehicle_int_ entryVehicle = m_piEntryVehicle;
			if (entryVehicle.m_pPointer == nullptr) {
				MAv4 position = playerCharacter->GetPosition();
				MAreal heading = playerCharacter->GetHeading();
				ECharacterType characterType = playerCharacter->GetCharacterType();
				ECharacterRoles role = playerCharacter->GetRole();
				CAutoPtr_IWeapon_int_ weapon = playerCharacter->GetWeapon__c();
				MAreal health = playerCharacter->GetHealth();
				CAutoPtr_ICharacter_int_ noTarget;
				noTarget.m_pPointer = nullptr;
				playerCharacter->Reset(position, heading, characterType, eACond_Default, role, nullptr, false, weapon, nullptr, noTarget, false, health, false);
			} else {
				EVehicleDoor door = playerCharacter->GetVehicleDoor();
				CloseDoor(entryVehicle, door);
				MAv4 offset;
				AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
				ECharacterType characterType = playerCharacter->GetCharacterType();
				ECharacterRoles role = playerCharacter->GetRole();
				CAutoPtr_IWeapon_int_ weapon = playerCharacter->GetWeapon__c();
				MAreal health = playerCharacter->GetHealth();
				playerCharacter->Reset(m_piEntryVehicle, offset, characterType, role, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default, weapon, eWeaponAnimType_Undef, health);
			}
		}
	}
	DisappearPlayer(true, true);

	// start the garage camera from the game camera
	m_GarageCam.m_GameCacheMat = GameCamera::GetInstance()->GetCameraMatrix();
	if (m_piEntryVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = m_piEntryVehicle.m_pPointer->GetSpecification();
		m_SelectedVehicle = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		SpawnDisplayVehicle();
		m_GarageCam.m_Origin = m_GarageCam.m_tOrigin;
		m_GarageCam.m_H = m_GarageCam.m_tH;
		m_GarageCam.m_E = m_GarageCam.m_tE;
		m_GarageCam.m_Z = m_GarageCam.m_tZ;
		m_GarageCam.m_Frac = 0.0f;
	}
	GameCamera::GetInstance()->SetOverrideCamera(garageCamera, 1);
	GameCamera::GetInstance()->Step();

	// the PS2 inlines the destructor (vtable reset only): build in raw storage so the PC does not call it
	alignas(wipe__fade_from_colour) unsigned char wipeStorage[sizeof(wipe__fade_from_colour)];
	wipe__fade_from_colour &wipe = *new (wipeStorage) wipe__fade_from_colour;
	AP_SET4(wipe.m_colour.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	wipe.m_duration = 0.75f;
	wipe.m_bAdditive = false;
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(wipe, EAddWipe_Replace, true);

	// wait for the spooler to free up the super region buffer
	int lockResult;
	while (true) {
		lockResult = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SuperRegionBufferLock(SpoolAllocationModule_VEdit);
		if (lockResult != 1) {
			break;
		}
		((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->Step(false);
		((IRenderer *)_7hamster_g_aSingletons[4])->DrawIfReady();
	}
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = this;
	commandProxy->RegisterCommand(userCommand);

	// load the garage menu
	char *menuName;
	if (!_12garage_store_bTutorial) {
		m_bModernEra = false;
		m_bTriggerPlaylist = false;
		menuName = gs_LevelList.GetVEditMenu();
		if (strcasecmp(menuName, "GUI\\VEGarage90S") == 0) {
			m_bModernEra = true;
		}
	} else {
		menuName = gs_LevelList.GetVEditTutorialMenu();
		m_bModernEra = false;
	}
	menuManager->LoadMenu(menuName, (EMenu)6, lockResult == 0);
	while (!menuManager->AreYouDoneYet()) {
	}
	menuManager->ActivateMenu((EMenu)6);
	m_showMenus = true;
	m_nPartsToConfirm = -1;
	m_bModsChanged = false;
	m_eCurrentState = eRunning;
	m_eBuyGroupToConfirm = eBuyGroup_None;
	m_ePriceToConfirm = ePriceTag_None;
	((CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5])->ClearMessages();
	void_FragmentManager *fragmentManager = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	fragmentManager->RemoveFragments(EType_Rocket);
	fragmentManager->RemoveFragments(EType_Grenade);
	fragmentManager->RemoveFragments(EType_Flash);
	fragmentManager->RemoveFragments(EType_VehiclePanel);
	fragmentManager->RemoveFragments(EType_First);
	((VisualsInputManager *)_7hamster_g_aSingletons[0x75])->DisableAction(EInputAction_Camera_Thrill_Toggle);
	m_oldList = musicManager->m_ePlayList;
	m_oldFlags = musicManager->m_iPlayListFlags;
	((CAmbientSoundManager *)_7hamster_g_aSingletons[0x65])->EnableMusic(false);

	// set up the playlist: background music, or the tutorial speech
	memset(&m_entry[0], 0, sizeof(m_entry[0]));
	m_entry[0].eType = EEntryType_Game;
	unsigned char endMarker;
	if (!_12garage_store_bTutorial) {
		m_szBackgroundMusic = m_bModernEra ? (char *)"MUSIC\\H.XA" : (char *)"MUSIC\\G.XA";
		strcpy(m_entry[0].sData.sGameTrack.szFilename, m_szBackgroundMusic);
		endMarker = 0xfe;
	} else {
		((CSound *)_7hamster_g_aSingletons[0x1c])->SetVolume(SoundSource_MASTER, 1.0f);
		strcpy(m_entry[0].sData.sGameTrack.szFilename, m_szSpeech[0]);
		endMarker = 0xff;
	}
	m_playList.pEntries = m_entry;
	m_playList.nEntries = 1;
	m_playList.nCurrent = 0;
	m_playList.GeneratePlayOrder(false);
	m_playList.playOrder[m_playList.nEntries] = endMarker;
	m_bTriggerPlaylist = true;
	if (_12garage_store_bTutorial) {
		m_nCurSpeechIndex = 0;
	}
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Deactivate();
}

// 0x173d90 CGameState_VEdit::SavePlayerEntryCar
void CGameState_VEdit::SavePlayerEntryCar() {
	m_bEntryVehicleSelected = false;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	profile->m_vedit.sGarage.vehicles[0].make_ID = 0xc9;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		_12garage_store_piModVehicle.m_pPointer->SaveCreationData(profile->m_vedit.sGarage.vehicles[(int)_12garage_store_MVgarageslot].damage_state, 0x80, 1);
	}
	CAutoPtr_IVehicle_int_ piSubject = GetCurrentPlayerCar();
	m_piEntryVehicle.m_pPointer = piSubject.m_pPointer;
	if (piSubject.m_pPointer != nullptr) {
		CAutoPtr_IInformOnDeletion_int_ piInformee;
		piInformee.m_pPointer = this;
		CAutoPtr_const_IVehicle_int_ constSubject;
		constSubject.m_pPointer = piSubject.m_pPointer;
		if (((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->InformOfDeletion(piInformee, constSubject, 0)) {
			m_bEntryVehicleSelected = true;
			CAutoPtr_const_IVehicleSpecification_int_ spec = piSubject.m_pPointer->GetSpecification();
			m_EntryVehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
			if (_12garage_store_MVgarageslot == 0 || piSubject.m_pPointer != _12garage_store_piModVehicle.m_pPointer) {
				spec = piSubject.m_pPointer->GetSpecification();
				tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
				uint gslot = GarageSlotFromVehicleID(vehicleType, false);
				if (gslot == 0) {
					m_bLaunchOverwriteScreen = true;
					if (piSubject.m_pPointer != _12garage_store_piModVehicle.m_pPointer && _12garage_store_MVgarageslot == 0) {
						garage_store__SeverModVehicleConnectionToProfile();
						D4SafeDeleteSomebodyElsesVehicle(_12garage_store_piModVehicle);
					}
				}
				garage_store__SetCurrentModCar(piSubject, gslot, true);
			}
			m_EntryVehicleSlot = _12garage_store_MVgarageslot;
			if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
				spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
				m_TuningLimits.GetAll(spec);
			}
			sSimpleInstruction_eMsgResetWheels_ msg;
			msg.msgid = eMsgResetWheels;
			m_piEntryVehicle.m_pPointer->SendVehicleMessage(msg);
			return;
		}
		m_piEntryVehicle.m_pPointer = nullptr;
	}
	_12garage_store_pModBaseVO3 = nullptr;
}

// 0x173f90 DisappearDriverAndPassengers
void DisappearDriverAndPassengers(struct CAutoPtr_IVehicle_int_ piVehicle, bool disappear) {
	// locals in the PS2 build (incl. inlined callees):
	// ELodHint hint;
	// struct CAutoPtr_ICharacter_int_ passengers[8];
	// uint numpassengers;
	ELodHint hint = disappear ? ELodHint_DontDraw : ELodHint_Whatever;
	if (piVehicle.m_pPointer->GetDriver().m_pPointer != nullptr) {
		piVehicle.m_pPointer->GetDriver().m_pPointer->SetLodHint(hint);
	}
	CAutoPtr_ICharacter_int_ passengers[8];
	for (int i = 0; i < 8; i++) {
		passengers[i].m_pPointer = nullptr;
	}
	uint numpassengers = piVehicle.m_pPointer->GetPassengers(passengers, 8);
	// walk from the last passenger down to the first
	for (uint i = numpassengers - 1; numpassengers != 0 && i != 0xffffffffu; i--) {
		if (passengers[(int)i].m_pPointer != nullptr) {
			passengers[(int)i].m_pPointer->SetLodHint(hint);
		}
	}
}

// 0x1740b0 CGameState_VEdit::DisappearPlayer
void CGameState_VEdit::DisappearPlayer(bool bcoming, bool leavinginadifferentcar) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IVehicle_int_ vehicles[32];
	// uint nvehicles;
	// uint i;
	// struct sSimpleInstruction_eMsgDrawVirtualShadowOn_ msg;
	// struct sSimpleInstruction_eMsgDrawVirtualShadowOff_ msg;
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// uint128_t t1;
	// uint128_t t2;
	// struct CGameState_VEdit *pToCopy;
	// struct CGameState_VEdit *from;
	// struct CGameState_VEdit *p;
	// struct CAutoPtr_CCharacter_int_ playerCharacterPtr;
  bool bVar1;
  MAv4ref vin;
  int iVar5;
  unsigned int uVar6;
  IPlayer *pIVar7;
  CAutoPtr_CCharacter_int_ CVar8;
  MAv4 MVar9;
  CAutoPtr_IVehicle_int_ CVar10;
  CAutoPtr_IInformOnDeletion_int_ piInformee;
  IVehicle *pIVar11;
  CIVehicleManager *this_00;
  CAutoPtr_IVehicle_int_ *pCVar12;
  unsigned __int128 auVar13;
  uint uVar14;
  CAutoPtr_IVehicle_int_ vehicles [32];
  IOverridePhysics__cMaskedSnapshot snap;
  MAv4 MStack_70;
  IVehicleMessage IStack_60;
  sSimpleInstruction_eMsgDrawVirtualShadowOff_ msg;
  
  AP_F4(vin.m_Vector)[0] = 0.0f;
  AP_F4(vin.m_Vector)[1] = 0.0f;
  AP_F4(vin.m_Vector)[2] = 0.0f;
  AP_F4(vin.m_Vector)[3] = 0.0f;
  pCVar12 = vehicles;
  iVar5 = 0x1e;
  do {
    bVar1 = iVar5 != -1;
    iVar5 = iVar5 + -1;
  } while (bVar1);
  uVar14 = 0;
  this_00 = (CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]);
  MVar9 = veditGarage__GetGarageDisplayPosition(this->m_Garage);
  AP_F4(MStack_70.m_Vector)[0] = AP_F4(MVar9.m_Vector)[0];
  AP_F4(MStack_70.m_Vector)[1] = AP_F4(MVar9.m_Vector)[1];
  AP_F4(MStack_70.m_Vector)[2] = AP_F4(MVar9.m_Vector)[2];
  AP_F4(MStack_70.m_Vector)[3] = AP_F4(MVar9.m_Vector)[3];
  uVar6 = ((CIVehicleManager *)(this_00))->CIVehicleManager::GetNearbyVehicles(MStack_70, vehicles, 0x20, 30.0f);
  if (uVar6 == 0) {
    CVar10.m_pPointer = (this->m_piEntryVehicle).m_pPointer;
  }
  else {
    do {
      pIVar11 = pCVar12->m_pPointer;
      if ((pIVar11 != (IVehicle *)0x0) && (pIVar11 != (this->m_piEntryVehicle).m_pPointer)) {
        if (bcoming) {
          (pIVar11)->SetLodHint(ELodHint_DontDraw);
        }
        else {
          (pIVar11)->SetLodHint(ELodHint_Whatever);
        }
      }
      uVar14 = uVar14 + 1;
      pCVar12 = pCVar12 + 1;
    } while (uVar14 < uVar6);
    CVar10.m_pPointer = (this->m_piEntryVehicle).m_pPointer;
  }
  if (CVar10.m_pPointer == (IVehicle *)0x0) {
    pIVar7 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
    if (pIVar7 == (IPlayer *)0x0) {
      return;
    }
    CVar8 = (pIVar7)->GetCharacter();
    if (CVar8.m_pPointer == (CCharacter *)0x0) {
      return;
    }
    if (!bcoming) {
      ((CVar8.m_pPointer))->SetLodHint(ELodHint_AlwaysHigh);
      return;
    }
    ((CVar8.m_pPointer))->SetLodHint(ELodHint_DontDraw);
    return;
  }
  if (bcoming) {
    ((CVar10.m_pPointer))->SetLodHint(ELodHint_DontDraw);
    DisappearDriverAndPassengers(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_piEntryVehicle).m_pPointer)}, true);
    pIVar11 = (this->m_piEntryVehicle).m_pPointer;
    IStack_60.msgid = eMsgDrawVirtualShadowOn;
    (pIVar11)->SendVehicleMessage(IStack_60);
    return;
  }
  if (leavinginadifferentcar) {
    D4SafeDeleteSomebodyElsesVehicle(CVar10);
    CVar10.m_pPointer = (this->m_piEntryVehicle).m_pPointer;
    if ((CVar10.m_pPointer == (IVehicle *)0x0) || (ParkVehicle(CVar10), (this->m_piEntryVehicle).m_pPointer == (IVehicle *)0x0))
    goto LAB_00174300;
    pIVar11 = (this->m_piEntryVehicle).m_pPointer;
  }
  else {
    pIVar11 = (this->m_piEntryVehicle).m_pPointer;
  }
  if (pIVar11 != (IVehicle *)0x0) {
    (pIVar11)->SetLodHint(ELodHint_Whatever);
    DisappearDriverAndPassengers(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_piEntryVehicle).m_pPointer)}, false);
    pIVar11 = (this->m_piEntryVehicle).m_pPointer;
    msg.msgid = eMsgDrawVirtualShadowOff;
    (pIVar11)->SendVehicleMessage(*((IVehicleMessage *)&msg));
    auVar13 = ZEXT816(0);
    snap.flags = 0;
    ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetVelocity(vin);
    ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetAngularVelocity(AP_VEC<MAv4ref>(((unsigned __int128)vin.m_Vector | auVar13)));
    pIVar11 = (this->m_piEntryVehicle).m_pPointer;
    (pIVar11)->ApplyPhysicsState(&snap);
  }
LAB_00174300:
  piInformee.m_pPointer = (IInformOnDeletion *)this;
  if (this == (CGameState_VEdit *)0x0) {
    piInformee.m_pPointer = (IInformOnDeletion *)0x0;
  }
  ((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::CancelInformOfDeletion(piInformee, CAutoPtr_const_IVehicle_int_{(decltype(CAutoPtr_const_IVehicle_int_::m_pPointer))((this->m_piEntryVehicle).m_pPointer)}, 0);
  (this->m_piEntryVehicle).m_pPointer = (IVehicle *)0x0;
  return;
}

// 0x1743c0 CGameState_VEdit::UnSpawnDisplayVehicle
void CGameState_VEdit::UnSpawnDisplayVehicle() {
	IVehicle *displayVehicle = m_piDisplayVehicle.m_pPointer;
	if (displayVehicle != nullptr) {
		if (displayVehicle != m_piEntryVehicle.m_pPointer) {
			CAutoPtr_IVehicle_int_ noVehicle;
			noVehicle.m_pPointer = nullptr;
			m_GarageCam.SetVehicle(noVehicle);
			CAutoPtr_IInformOnDeletion_int_ informee;
			informee.m_pPointer = this;
			CAutoPtr_const_IVehicle_int_ subject;
			subject.m_pPointer = m_piDisplayVehicle.m_pPointer;
			((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->CancelInformOfDeletion(informee, subject, 1);
			CAutoPtr_const_IVehicle_int_ piToDelete;
			piToDelete.m_pPointer = m_piDisplayVehicle.m_pPointer;
			m_piDisplayVehicle.m_pPointer = nullptr;
			ICreateVehicle *creator = static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[0xc4]);
			creator->DeleteObject(piToDelete);
		}
	}
	m_piDisplayVehicle.m_pPointer = nullptr;
}

// 0x174460 CGameState_VEdit::SpawnDisplayVehicle
bool CGameState_VEdit::SpawnDisplayVehicle(tVehicleModelUID make, MAv4ref pos, MAreal facing) {
	CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	AP_F4(m_DisplayPosition.m_Vector)[0] = AP_F4(pos.m_Vector)[0];
	AP_F4(m_DisplayPosition.m_Vector)[1] = AP_F4(pos.m_Vector)[1];
	AP_F4(m_DisplayPosition.m_Vector)[2] = AP_F4(pos.m_Vector)[2];
	AP_F4(m_DisplayPosition.m_Vector)[3] = AP_F4(pos.m_Vector)[3];
	m_DisplayHeading = facing;
	UnSpawnDisplayVehicle();

	// can the vehicle the player drove in be reused as the display vehicle?
	bool reuseEntry = false;
	if (m_bEntryVehicleSelected && m_piEntryVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicleSpecification_int_ entrySpec = m_piEntryVehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)entrySpec.m_pPointer)->GetVehicleType() == m_SelectedVehicle) {
			reuseEntry = true;
		}
	}

	if (!reuseEntry) {
		if (m_piEntryVehicle.m_pPointer != nullptr) {
			m_piEntryVehicle.m_pPointer->SetLodHint(ELodHint_DontDraw);
		}
		CVehicleSpecificationManager_Proper *specManager = (CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1];
		if (!specManager->IsVehicleLoaded(make)) {
			return false;
		}
		CAutoPtr_const_IVehicleSpecification_int_ makeSpecPtr = specManager->GetVehicleSpecification(make);
		CVehicleSpecification *makeSpec = (CVehicleSpecification *)makeSpecPtr.m_pPointer;
		float x = AP_F4(pos.m_Vector)[0];
		float y = AP_F4(pos.m_Vector)[1];
		float z = AP_F4(pos.m_Vector)[2];
		float w = AP_F4(pos.m_Vector)[3];
		ICreateVehicle *creator = static_cast<ICreateVehicle *>((IVehicleManager *)vehicleManager);
		eVehicleType vehicleClass = makeSpec->GetVehicleClass();
		bool isBike = vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
		if (isBike) {
			MAv4 wheelCentre = makeSpec->GetWheelCentrePosition(eWheelFL, nullptr);
			y = y - (AP_F4(wheelCentre.m_Vector)[1] - makeSpec->m_WheelRadii[2]);
		} else {
			y = y + makeSpec->GetRestHeight(true);
		}
		AP_F4(m_DisplayPosition.m_Vector)[0] = x;
		AP_F4(m_DisplayPosition.m_Vector)[1] = y;
		AP_F4(m_DisplayPosition.m_Vector)[2] = z;
		AP_F4(m_DisplayPosition.m_Vector)[3] = w;
		if (vehicleManager->FreeVehicles() == 0) {
			AIManagerDeleteLeastSignificantVehicle(true);
		}
		vehicleManager->LockMultiCreation(true);
		int retries = 0x20;
		while (true) {
			MAv4 createPos;
			AP_F4(createPos.m_Vector)[0] = x;
			AP_F4(createPos.m_Vector)[1] = y;
			AP_F4(createPos.m_Vector)[2] = z;
			AP_F4(createPos.m_Vector)[3] = w;
			CAutoPtr_IVehicle_int_ created = creator->CreateVehicle(make, createPos, facing, false, false, false);
			m_piDisplayVehicle.m_pPointer = created.m_pPointer;
			retries--;
			if (created.m_pPointer != nullptr || retries == -1) break;
			AIManagerDeleteLeastSignificantVehicle(true);
		}
		vehicleManager->LockMultiCreation(false);
		if (m_piDisplayVehicle.m_pPointer == nullptr) {
			return false;
		}
		sSimpleInstruction_eMsgResetWheels_ resetWheels;
		resetWheels.msgid = eMsgResetWheels;
		m_piDisplayVehicle.m_pPointer->SendVehicleMessage(resetWheels);
		CAutoPtr_IInformOnDeletion_int_ informee;
		informee.m_pPointer = this;
		CAutoPtr_const_IVehicle_int_ displaySubject;
		displaySubject.m_pPointer = m_piDisplayVehicle.m_pPointer;
		if (!vehicleManager->InformOfDeletion(informee, displaySubject, 1)) {
			UnSpawnDisplayVehicle();
			return false;
		}
		m_piDisplayVehicle.m_pPointer->SetPhysicsState(eSuspended);
		uint garageSlot;
		if (!m_bEntryVehicleSelected) {
			garageSlot = FindCarInGarage(make);
		} else {
			garageSlot = m_EntryVehicleSlot;
		}
		bool wrongMake = false;
		tVehicleModelUID slotMake = (tVehicleModelUID)profile->m_vedit.sGarage.vehicles[(int)garageSlot].make_ID;
		if (garageSlot != 0 && slotMake != tVehicleModelUID_Invalid) {
			wrongMake = ((slotMake ^ make) & 0xfff) != tVehicleModelUID_First;
		}
		if (wrongMake) {
			CAutoPtr_const_IVehicleSpecification_int_ displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			tVehicleModelUID displayType = ((CVehicleSpecification *)displaySpec.m_pPointer)->GetVehicleType();
			garageSlot = GarageSlotFromVehicleID(displayType, true);
			if (garageSlot == 0) {
				return false;
			}
		}
		garage_store__SetCurrentModCar(m_piDisplayVehicle, garageSlot, false);
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ modSpec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			m_TuningLimits.GetAll(modSpec);
		}
		if (m_piDisplayVehicle.m_pPointer->QueryVehicleDeathState() == eVDSBlownUp) {
			MAv4 npos;
			AP_F4(npos.m_Vector)[0] = AP_F4(pos.m_Vector)[0];
			AP_F4(npos.m_Vector)[1] = AP_F4(pos.m_Vector)[1];
			AP_F4(npos.m_Vector)[2] = AP_F4(pos.m_Vector)[2];
			AP_F4(npos.m_Vector)[3] = AP_F4(pos.m_Vector)[3];
			CAutoPtr_const_IVehicleSpecification_int_ displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			eVehicleType displayClass = ((CVehicleSpecification *)displaySpec.m_pPointer)->GetVehicleClass();
			bool displayIsBike = displayClass == eVehicleType_Bike || displayClass == eVehicleType_RoadBike || displayClass == eVehicleType_Moped;
			displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			if (displayIsBike) {
				AP_F4(npos.m_Vector)[1] = AP_F4(npos.m_Vector)[1] + ((CVehicleSpecification *)displaySpec.m_pPointer)->m_Bounds[0] * 0.5;
			} else {
				AP_F4(npos.m_Vector)[1] = AP_F4(npos.m_Vector)[1] - ((CVehicleSpecification *)displaySpec.m_pPointer)->m_ChassisBase;
			}
			AP_F4(m_DisplayPosition.m_Vector)[0] = AP_F4(npos.m_Vector)[0];
			AP_F4(m_DisplayPosition.m_Vector)[1] = AP_F4(npos.m_Vector)[1];
			AP_F4(m_DisplayPosition.m_Vector)[2] = AP_F4(npos.m_Vector)[2];
			AP_F4(m_DisplayPosition.m_Vector)[3] = AP_F4(npos.m_Vector)[3];
		}
	} else {
		float displayY = AP_F4(pos.m_Vector)[1];
		m_piDisplayVehicle.m_pPointer = m_piEntryVehicle.m_pPointer;
		CAutoPtr_const_IVehicleSpecification_int_ spec = m_piDisplayVehicle.m_pPointer->GetSpecification();
		eVehicleType vehicleClass = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass();
		bool isBike = vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
		eVehicleDeathState deathState = m_piDisplayVehicle.m_pPointer->QueryVehicleDeathState();
		spec = m_piDisplayVehicle.m_pPointer->GetSpecification();
		CVehicleSpecification *displaySpec = (CVehicleSpecification *)spec.m_pPointer;
		if (isBike) {
			if (deathState == eVDSBlownUp) {
				displayY = displayY + displaySpec->m_Bounds[0] * 0.5;
			} else {
				MAv4 wheelCentre = displaySpec->GetWheelCentrePosition(eWheelFL, nullptr);
				displayY = displayY - (AP_F4(wheelCentre.m_Vector)[1] - displaySpec->m_WheelRadii[2]);
			}
		} else {
			if (deathState == eVDSBlownUp) {
				displayY = displayY - displaySpec->m_ChassisBase;
			} else {
				displayY = displayY + displaySpec->GetRestHeight(true);
			}
		}
		AP_F4(m_DisplayPosition.m_Vector)[0] = AP_F4(pos.m_Vector)[0];
		AP_F4(m_DisplayPosition.m_Vector)[1] = displayY;
		AP_F4(m_DisplayPosition.m_Vector)[2] = AP_F4(pos.m_Vector)[2];
		AP_F4(m_DisplayPosition.m_Vector)[3] = AP_F4(pos.m_Vector)[3];
		if (_12garage_store_piModVehicle.m_pPointer != m_piEntryVehicle.m_pPointer) {
			garage_store__SetCurrentModCar(m_piEntryVehicle, m_EntryVehicleSlot, false);
		}
		m_piEntryVehicle.m_pPointer->SetLodHint(ELodHint_Whatever);
		DisappearDriverAndPassengers(m_piEntryVehicle, true);
		sSimpleInstruction_eMsgResetPanelRelativeTransforms_ resetPanels;
		resetPanels.msgid = eMsgResetPanelRelativeTransforms;
		m_piEntryVehicle.m_pPointer->SendVehicleMessage(resetPanels);
	}

	CAutoPtr_const_IVehicleSpecification_int_ finalSpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
	m_SelectedVehicle = ((CVehicleSpecification *)finalSpec.m_pPointer)->GetVehicleType();
	m_GarageCam.SetVehicle(m_piDisplayVehicle);
	UpdateDisplayVehicleTransform();
	if (m_piDisplayVehicle.m_pPointer->QueryVehicleDeathState() == eVDSBlownUp) {
		sSimpleInstruction_eMsgDrawVirtualShadowOff_ shadowOff;
		shadowOff.msgid = eMsgDrawVirtualShadowOff;
		m_piDisplayVehicle.m_pPointer->SendVehicleMessage(shadowOff);
	} else {
		sSimpleInstruction_eMsgDrawVirtualShadowOn_ shadowOn;
		shadowOn.msgid = eMsgDrawVirtualShadowOn;
		m_piDisplayVehicle.m_pPointer->SendVehicleMessage(shadowOn);
	}
	return true;
}

// 0x174bb8 CGameState_VEdit::SpawnExitVehicle
bool CGameState_VEdit::SpawnExitVehicle() {
	CIVehicleManager *vehicleManager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	// put the player character into a vehicle (or back on foot) with all of its current settings
	auto putCharacterInVehicle = [](CCharacter *character, CAutoPtr_IVehicle_int_ vehicle) {
		MAv4 offset;
		AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		ECharacterType characterType = character->GetCharacterType();
		ECharacterRoles role = character->GetRole();
		CAutoPtr_IWeapon_int_ weapon = character->GetWeapon__c();
		MAreal health = character->GetHealth();
		character->Reset(vehicle, offset, characterType, role, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default, weapon, eWeaponAnimType_Undef, health);
	};

	if (m_piDisplayVehicle.m_pPointer == nullptr) {
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
		if (player != nullptr) {
			player->SetPlayerPosition(veditGarage__GetGarageOnFootExitPosition(m_Garage));
		}
	}

	MAv4 exitpos;
	if (!_12garage_store_bTTA) {
		if (m_piDisplayVehicle.m_pPointer == nullptr) {
			exitpos = veditGarage__GetGarageOnFootExitPosition(m_Garage);
		} else {
			exitpos = veditGarage__GetGarageExitPosition(m_Garage);
		}
	} else {
		exitpos = m_DisplayPosition;
	}
	float heading = veditGarage__GetGarageExitHeading(m_Garage) * 3.1415927f;

	CVehicleSpecificationManager_Proper *specManager = (CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1];
	if (!specManager->IsVehicleLoaded(m_SelectedVehicle)) {
		return false;
	}

	// move any vehicle blocking the exit out of the way
	CAutoPtr_const_IVehicleSpecification_int_ selectedSpec = specManager->GetVehicleSpecification(m_SelectedVehicle);
	CVehicleSpecification *selectedVehicleSpec = (CVehicleSpecification *)selectedSpec.m_pPointer;
	CAutoPtr_IVehicle_int_ vehicleInTheWay;
	vehicleInTheWay.m_pPointer = nullptr;
	int retries = 9;
	while (vehicleManager->GetNearbyVehicles(exitpos, &vehicleInTheWay, 1, selectedVehicleSpec->m_BoundingRadius * 1.5f) != 0) {
		retries--;
		if (vehicleInTheWay.m_pPointer != nullptr) {
			ParkVehicle(vehicleInTheWay);
		}
		if (retries == -1) {
			break;
		}
	}

	IVehicle *displayVehicle = m_piDisplayVehicle.m_pPointer;
	IVehicle *entryVehicle = m_piEntryVehicle.m_pPointer;
	if (displayVehicle == entryVehicle && entryVehicle != nullptr) {
		// the vehicle the player came in with is the one that leaves
		sReturnJoinedVehicleWithoutCrashingCamera msg;
		msg.ret.m_pPointer = nullptr;
		msg.msgid = eMsgReturnJoinedVehicleWithoutCrashingCamera;
		entryVehicle->SendVehicleMessage(msg);
		if (msg.ret.m_pPointer != nullptr) {
			AP_F4(exitpos.m_Vector)[0] = AP_F4(exitpos.m_Vector)[0] + vu0_sin(heading) * 10.0f;
			AP_F4(exitpos.m_Vector)[1] = AP_F4(exitpos.m_Vector)[1] + 0.0f;
			AP_F4(exitpos.m_Vector)[2] = AP_F4(exitpos.m_Vector)[2] + vu0_cos(heading) * 10.0f;
			AP_F4(exitpos.m_Vector)[3] = AP_F4(exitpos.m_Vector)[3] + 0.0f;
		}
		SpawnDisplayVehicle(m_SelectedVehicle, exitpos, heading);
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
		if (player != nullptr) {
			CAutoPtr_CCharacter_int_ character = player->GetCharacter();
			if (character.m_pPointer != nullptr && character.m_pPointer->GetVehicle().m_pPointer != m_piEntryVehicle.m_pPointer) {
				putCharacterInVehicle(character.m_pPointer, m_piEntryVehicle);
			}
		}
		GameCamera::GetInstance()->Step();
		return false;
	}

	// otherwise a fresh copy of the selected vehicle is parked at the exit
	if (displayVehicle != nullptr) {
		UnSpawnDisplayVehicle();
	}
	tVehicleModelUID selected = m_SelectedVehicle;
	if (selected == tVehicleModelUID_Invalid || !specManager->IsVehicleLoaded(selected)) {
		return false;
	}
	CAutoPtr_const_IVehicleSpecification_int_ spec = specManager->GetVehicleSpecification(selected);
	MAreal restHeight = ((CVehicleSpecification *)spec.m_pPointer)->GetRestHeight(true);
	_21CVehicleSpecification_g_bTankEnable = true;
	AP_F4(exitpos.m_Vector)[1] = AP_F4(exitpos.m_Vector)[1] + restHeight;
	AIVector3FloatClass position;
	position.m_x = AP_F4(exitpos.m_Vector)[0];
	position.m_y = AP_F4(exitpos.m_Vector)[1];
	position.m_z = AP_F4(exitpos.m_Vector)[2];
	AIVector3FloatClass tangentDirectionUnit;
	tangentDirectionUnit.m_x = 0.0f;
	tangentDirectionUnit.m_y = 0.0f;
	tangentDirectionUnit.m_z = 1.0f;
	AIVector3FloatClass normalDirectionUnit;
	normalDirectionUnit.m_x = 1.0f;
	normalDirectionUnit.m_y = 0.0f;
	normalDirectionUnit.m_z = 0.0f;
	AIVector3FloatClass binormalDirectionUnit;
	binormalDirectionUnit.m_x = 0.0f;
	binormalDirectionUnit.m_y = 1.0f;
	binormalDirectionUnit.m_z = 0.0f;
	bool parked = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->AIManagerParkedCivilianPingInReal(0, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, spec, CivilianParked, 0, false);
	_21CVehicleSpecification_g_bTankEnable = false;
	if (!parked) {
		return false;
	}

	CAutoPtr_IVehicle_int_ vehicle;
	vehicle.m_pPointer = nullptr;
	vehicleManager->GetNearbyVehicles(exitpos, &vehicle, 1, 1.0f);
	if (vehicle.m_pPointer == nullptr) {
		return false;
	}
	// face the vehicle along the exit heading
	float halfHeading = heading * 0.5f;
	float sinHalf = vu0_sin(halfHeading);
	MAq orientation;
	AP_SET4(orientation.m_Quaternion, 0.0f * sinHalf, 1.0f * sinHalf, 0.0f * sinHalf, 1.0f * vu0_cos(halfHeading));
	IOverridePhysics__cMaskedSnapshot snap;
	snap.flags = 0;
	snap.SetOrientation(orientation);
	snap.SetPosition(exitpos);
	vehicle.m_pPointer->ApplyPhysicsState(&snap);
	uint garageSlot;
	if (!m_bEntryVehicleSelected) {
		garageSlot = FindCarInGarage(selected);
	} else {
		garageSlot = m_EntryVehicleSlot;
	}
	garage_store__SetCurrentModCar(vehicle, garageSlot, false);
	vehicle.m_pPointer->SetPhysicsState(eDynamic);
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer != nullptr) {
			bool wasDriving = character.m_pPointer->IsDriving();
			if (wasDriving) {
				character.m_pPointer->ExitVehicleImmediate();
				GameCamera::GetInstance()->Reset(true);
			}
			vehicle.m_pPointer->SetPhysicsPriority(eVehicleControlHighestPlayer);
			vehicle.m_pPointer->SetRenderingPriority(eVehicleControlHighestPlayer);
			putCharacterInVehicle(character.m_pPointer, vehicle);
			if (wasDriving) {
				GameCamera::GetInstance()->Step();
			}
		}
	}
	if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->IsCheatActive(eCheat_ArmouredCars) && vehicle.m_pPointer != nullptr) {
		vehicle.m_pPointer->SetIValue(eDamageMultiplier, 0.5f);
	}
	return true;
}

// 0x175390 CGameState_VEdit::UpdateDisplayVehicleTransform
void CGameState_VEdit::UpdateDisplayVehicleTransform() {
	// locals in the PS2 build (incl. inlined callees):
	// float ha;
	// struct MAq Q;
	// struct IOverridePhysics__cMaskedSnapshot snap;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal theta;
	// MAreal halfTheta;
	// MAreal x;
	// int128_t vec1;
	// float result;
  IVehicle *pIVar1;
  float fVar4;
  float fVar5;
  float fVar6;
  bool bVar7;
  eVehicleDeathState eVar8;
  CAutoPtr_const_IVehicleSpecification_int_ this_00;
  eVehicleType eVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  MAqref qin;
  unsigned __int128 auVar13;
  unsigned __int128 auVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  IOverridePhysics__cMaskedSnapshot snap;
  
  fVar17 = 1.0f;
  pIVar1 = (this->m_piDisplayVehicle).m_pPointer;
  if (pIVar1 == (IVehicle *)0x0) {
    return;
  }
  fVar10 = this->m_DisplayHeading;
  eVar8 = (pIVar1)->QueryVehicleDeathState();
  if (eVar8 == eVDSBlownUp) {
    pIVar1 = (this->m_piDisplayVehicle).m_pPointer;
    this_00 = (pIVar1)->GetSpecification();
    eVar9 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetVehicleClass();
    if (((eVar9 == eVehicleType_Bike) || (eVar9 == eVehicleType_RoadBike)) || (bVar7 = false, eVar9 == eVehicleType_Moped)) {
      bVar7 = true;
    }
    if (bVar7) {
      AP_LNSET<0,8>(auVar14, (ulong)BITCAST(int,fVar10 * 0.5f));
      AP_LNSET<8,8>(auVar14, 0);
      fVar15 = fVar17 / 1.0f;
      auVar13 = AP_VU0_SIN(auVar14);
      auVar14 = AP_VU0_COS(auVar14);
      fVar12 = AP_LN<0,4>(auVar13);
      fVar10 = fVar15 * 0.0f * fVar12;
      fVar4 = fVar15 * 1.0f * fVar12;
      fVar12 = fVar15 * 0.0f * fVar12;
      fVar16 = fVar17 / 1.0f;
      fVar6 = fVar17 * AP_LN<0,4>(auVar14);
      auVar13 = AP_VU0_SIN(ZEXT816(0xffffffffbf490fdb));
      auVar14 = AP_VU0_COS(ZEXT816(0xffffffffbf490fdb));
      fVar11 = AP_LN<0,4>(auVar13);
      fVar15 = fVar16 * 0.0f * fVar11;
      fVar5 = fVar16 * 0.0f * fVar11;
      fVar11 = fVar16 * 1.0f * fVar11;
      fVar16 = fVar17 * AP_LN<0,4>(auVar14);
      AP_F4(qin.m_Quaternion)[1] = fVar5 * fVar6 + fVar4 * fVar16 + (fVar12 * fVar15 - fVar11 * fVar10);
      AP_F4(qin.m_Quaternion)[0] = fVar15 * fVar6 + fVar10 * fVar16 + (fVar4 * fVar11 - fVar5 * fVar12);
      AP_F4(qin.m_Quaternion)[2] = fVar11 * fVar6 + fVar12 * fVar16 + (fVar10 * fVar5 - fVar15 * fVar4);
      AP_F4(qin.m_Quaternion)[3] =
           fVar6 * fVar16 - fVar17 * (fVar10 * fVar15 + fVar4 * fVar5 + fVar12 * fVar11);
      goto LAB_001755bc;
    }
  }
  AP_LNSET<0,8>(auVar13, (ulong)BITCAST(int,fVar10 * 0.5f));
  AP_LNSET<8,8>(auVar13, 0);
  fVar15 = fVar17 / 1.0f;
  auVar14 = AP_VU0_SIN(auVar13);
  auVar13 = AP_VU0_COS(auVar13);
  fVar10 = AP_LN<0,4>(auVar14);
  AP_F4(qin.m_Quaternion)[1] = fVar15 * 1.0f * fVar10;
  AP_F4(qin.m_Quaternion)[0] = fVar15 * 0.0f * fVar10;
  AP_F4(qin.m_Quaternion)[2] = fVar15 * 0.0f * fVar10;
  AP_F4(qin.m_Quaternion)[3] = fVar17 * AP_LN<0,4>(auVar13);
LAB_001755bc:
  snap.flags = 0;
  ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetOrientation(qin);
  ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetPosition(AP_VEC<MAv4ref>(*&(this->m_DisplayPosition).m_Vector));
  ((IOverridePhysics__cMaskedSnapshot *)(&snap))->IOverridePhysics__cMaskedSnapshot::SetDoNotUpdate(true);
  pIVar1 = (this->m_piDisplayVehicle).m_pPointer;
  (pIVar1)->ApplyPhysicsState(&snap);
  return;
}

// 0x175620 CGameState_VEdit::GarageSlotFromVehicleID
uint CGameState_VEdit::GarageSlotFromVehicleID(tVehicleModelUID findid, bool overwriting) {
	// locals in the PS2 build (incl. inlined callees):
	// uint id;
	// uint free;
	// uint i;
	// int garageID;
	// uint base_vehicle_UID;
  uint uVar1;
  uint uVar2;
  tVehicleModelUID *ptVar3;
  uint uVar4;
  
  uVar4 = 0;
  uVar2 = 1;
  ptVar3 = ((tVehicleModelUID *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_vedit.sGarage.vehicles[1].make_ID);
  do {
    if ((*ptVar3 & 0xfff) == (findid & 0xfff)) {
      uVar4 = 0;
      if (overwriting) {
        uVar4 = uVar2;
      }
      return uVar4;
    }
    uVar1 = uVar2;
    if (uVar4 != 0) {
      uVar1 = uVar4;
    }
    uVar2 = uVar2 + 1;
    if (*ptVar3 == tVehicleModelUID_Invalid) {
      uVar4 = uVar1;
    }
    ptVar3 = ptVar3 + 0x42;
  } while (uVar2 < 0x80);
  return uVar4;
}

// 0x175680 CGameState_VEdit::FindCarInGarage
uint CGameState_VEdit::FindCarInGarage(tVehicleModelUID findid) {
	// locals in the PS2 build (incl. inlined callees):
	// uint id;
	// uint i;
	// int garageID;
	// uint base_vehicle_UID;
  tVehicleModelUID *ptVar1;
  uint uVar2;
  
  uVar2 = 1;
  ptVar1 = ((tVehicleModelUID *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_vedit.sGarage.vehicles[1].make_ID);
  do {
    if ((*ptVar1 & 0xfff) == (findid & 0xfff)) {
      return uVar2;
    }
    uVar2 = uVar2 + 1;
    ptVar1 = ptVar1 + 0x42;
  } while (uVar2 < 0x80);
  return 0;
}

// 0x1756c8 CGameState_VEdit::GetCurrentPlayerCar
struct CAutoPtr_IVehicle_int_ CGameState_VEdit::GetCurrentPlayerCar() {
	CAutoPtr_IVehicle_int_ vehicle;
	vehicle.m_pPointer = nullptr;
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player == nullptr) {
		return vehicle;
	}
	CAutoPtr_CCharacter_int_ character = player->GetCharacter();
	if (character.m_pPointer == nullptr) {
		return vehicle;
	}
	if (character.m_pPointer->IsDriving()) {
		vehicle = character.m_pPointer->GetVehicle();
	} else if (!character.m_pPointer->IsOnFloor()) {
		vehicle = character.m_pPointer->GetEnteringVehicle();
	}
	return vehicle;
}

// 0x175780 CGameState_VEdit::StartExitSequence
void CGameState_VEdit::StartExitSequence() {
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Activate(_11veditGarage_g_TeleportRequest != eGarageNone);
	_12garage_store_bBypassCharacterDraw = false;
	_12garage_store_bentryvehicleexit = m_bEntryVehicleSelected;
	CAutoPtr_ICamera_int_ noCamera;
	noCamera.m_pPointer = nullptr;
	GameCamera::GetInstance()->SetOverrideCamera(noCamera, 1);
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = this;
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(userCommand);
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->UnLoadMenu((EMenu)6);
	// the PS2 inlines the destructor (vtable reset only): build in raw storage so the PC does not call it
	alignas(wipe__fade_from_vedit) unsigned char wipeStorage[sizeof(wipe__fade_from_vedit)];
	wipe__fade_from_vedit &wipe = *new (wipeStorage) wipe__fade_from_vedit;
	wipe.m_alpha = 1.0f;
	_13fromveditwipe_bPendingGameRunning = true;
	wipe.m_duration = 1.0f;
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(wipe, EAddWipe_Replace, true);
	bool leavinginadifferentcar = SpawnExitVehicle();
	if (m_piDisplayVehicle.m_pPointer != nullptr) {
		UnSpawnDisplayVehicle();
	}
	if (m_LastVehicleLoaded != tVehicleModelUID_Invalid) {
		((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)m_LastVehicleLoaded, nullptr, ESpoolPriority_Required);
		m_LastVehicleLoaded = tVehicleModelUID_Invalid;
	}
	DisappearPlayer(false, leavinginadifferentcar);
	((IRenderer *)_7hamster_g_aSingletons[4])->DrawIfReady();
	((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SuperRegionBufferUnLockWhenFree();
	m_eCurrentState = eShuttingDown;
	GameCamera::GetInstance()->Reset(true);
}

// 0x175908 CGameState_VEdit::OnLeaveState
void CGameState_VEdit::OnLeaveState() {
  GameCamera *this_00;
  
  _12garage_store_bDontPlayAcceptSound = false;
  ((CAmbientSoundManager *)(_7hamster_g_aSingletons[ESingletonType_AmbientSoundManager]))->EnableMusic(true);
  ((CGameMusicManager *)(_7hamster_g_aSingletons[ESingletonType_GameMusicManager]))->Activate(this->m_oldList, this->m_oldFlags);
  g_bMenuSFXDrawOverride = true;
  ((VisualsInputManager *)(_7hamster_g_aSingletons[ESingletonType_InputManager_Visuals]))->EnableAction(EInputAction_Camera_Thrill_Toggle);
  ((FrontendInputManager *)(_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend]))->EnableAction(EInputAction_Jukebox_NextTrack);
  ((FrontendInputManager *)(_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend]))->EnableAction(EInputAction_Jukebox_PrevTrack);
  ((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->EnableOverlays(true);
  ((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->EnableOverheadMap(true);
  if ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer) != nullptr) {
    ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::ResetSpeedo();
  }
  _12garage_store_bInGarageMode = false;
  this_00 = GameCamera::GetInstance();
  this_00->UpdateMatrix();
  ((CSkyManager *)(_7hamster_g_aSingletons[ESingletonType_SkyManager]))->TeleportReset();
  return;
}

// 0x1759d0 CGameState_VEdit::Step
void CGameState_VEdit::Step() {
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	SpoolableResourceManager *spoolResources = (SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c];

	HandleNoControllerDetection();
	if (m_showMenus) {
		menuManager->Step((EMenu)6);
	}
	if (m_bNoController) {
		return;
	}

	// tutorial start delay
	int tutorialDelay = m_nTutorialStartDelay - 1;
	if (m_nTutorialStartDelay >= 1) {
		m_nTutorialStartDelay = tutorialDelay;
		if (tutorialDelay < 1 && !m_bTutorialRunthroughEnded) {
			menuManager->EnableInput(false);
			ProcessTutorialCommand((char *)"ve_tut_speech1", (char *)"", eBuyGroup_None);
		}
	}
	_12garage_store_bDontPlayAcceptSound = 0.008333334f < m_SelectVehicleTimer;

	int enableInputCountDown = m_nEnableInputCountDown - 1;
	if (m_nEnableInputCountDown > 0) {
		m_nEnableInputCountDown = enableInputCountDown;
		if (enableInputCountDown < 1) {
			menuManager->EnableInput(true);
		}
	}
	if (m_bLaunchOverwriteScreen) {
		menuManager->AddScreen((EMenu)6, (char *)"Overwrite", true);
		EnterConfirmOrCancelDialog((char *)"ve_overwrite", (char *)"");
		m_bLaunchOverwriteScreen = false;
	}
	if (m_eCurrentState != eRunning) {
		return;
	}

	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer != nullptr) {
			character.m_pPointer->SetLodHint(ELodHint_DontDraw);
		}
	}
	GameCamera::GetInstance()->Step();
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Step();
	spoolResources->Step(false);

	// count down the vehicle selection timer; when it expires check the display vehicle is the selected one
	bool timerExpired = false;
	if (m_SelectVehicleTimer > 0.0f) {
		m_SelectVehicleTimer = m_SelectVehicleTimer - 0.008333334f;
		if (m_SelectVehicleTimer <= 0.0f) {
			m_SelectVehicleTimer = 0.0f;
			timerExpired = true;
		}
	}
	if (timerExpired) {
		bool needRespawn = true;
		if (m_piDisplayVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			needRespawn = m_SelectedVehicle != ((CVehicleSpecification *)displaySpec.m_pPointer)->GetVehicleType();
		}
		if (needRespawn) {
			UnSpawnDisplayVehicle();
			tVehicleModelUID selected = m_SelectedVehicle;
			if (selected != tVehicleModelUID_Invalid) {
				if (m_LastVehicleLoaded != tVehicleModelUID_Invalid) {
					spoolResources->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)m_LastVehicleLoaded, nullptr, ESpoolPriority_Required);
					m_LastVehicleLoaded = tVehicleModelUID_Invalid;
				}
				spoolResources->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)selected, nullptr, ESpoolPriority_Required);
				m_LastVehicleLoaded = selected;
			}
		}
		if (m_piDisplayVehicle.m_pPointer != nullptr && m_SelectedVehicle == m_EntryVehicleType && profile->m_vedit.sGarage.vehicles[0].make_ID != 0xc9) {
			UnSpawnDisplayVehicle();
			tVehicleModelUID selected = m_SelectedVehicle;
			if (selected != tVehicleModelUID_Invalid) {
				if (m_LastVehicleLoaded != tVehicleModelUID_Invalid) {
					spoolResources->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)m_LastVehicleLoaded, nullptr, ESpoolPriority_Required);
					m_LastVehicleLoaded = tVehicleModelUID_Invalid;
				}
				spoolResources->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)selected, nullptr, ESpoolPriority_Required);
				m_LastVehicleLoaded = selected;
			}
		}
	}

	// no display vehicle: spawn the selected one once it is loaded
	if (m_piDisplayVehicle.m_pPointer == nullptr && m_SelectedVehicle != tVehicleModelUID_Invalid) {
		if (!((CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1])->IsVehicleLoaded(m_SelectedVehicle)) {
			if (!m_bLoadingOn) {
				menuManager->AddScreen((EMenu)6, (char *)"Loading", true);
				m_bLoadingOn = true;
			}
		} else {
			MAreal heading = veditGarage__GetGarageDisplayHeading(m_Garage);
			MAv4 position = veditGarage__GetGarageDisplayPosition(m_Garage);
			SpawnDisplayVehicle(m_SelectedVehicle, position, heading * 0.017453294f);
			if (m_bLoadingOn) {
				menuManager->DropBack((EMenu)6, true);
				m_bLoadingOn = false;
			}
		}
	}

	if (m_nEnableInputCountDown < 1 && !_12garage_store_bTutorial) {
		menuManager->EnableInput(!m_bLoadingOn);
	}

	// pad input rotates and tilts the display vehicle
	if (m_piDisplayVehicle.m_pPointer != nullptr) {
		CGamepad *gamepad = (CGamepad *)_7hamster_g_aSingletons[0x20];
		float stickX = gamepad->GetStickF(GAMEPAD1, STICK_RIGHT_HORZ);
		if (0.125f < stickX) {
			m_DisplayRotate = m_DisplayRotate + (stickX - 0.125f) * 0.014959967f;
		}
		if (stickX < -0.125f) {
			m_DisplayRotate = m_DisplayRotate - (fabsf(stickX) - 0.125f) * 0.014959967f;
		}
		float rotate = m_DisplayRotate;
		if (6.2831855f < rotate) {
			do {
				rotate = rotate - 6.2831855f;
			} while (6.2831855f < rotate);
			m_DisplayRotate = rotate;
		}
		rotate = m_DisplayRotate;
		if (rotate < -6.2831855f) {
			do {
				rotate = rotate + 6.2831855f;
			} while (rotate < -6.2831855f);
			m_DisplayRotate = rotate;
		}

		float stickY = gamepad->GetStickF(GAMEPAD1, STICK_RIGHT_VERT);
		if (fabsf(stickY) < 0.125f) {
			float elevate = m_DisplayElevate;
			if (0.01745f < fabsf(elevate)) {
				float scale = 0.0f;
				float direction = 0.0f;
				if (elevate < 0.0f) {
					direction = 1.0f;
					scale = -elevate * 10.185916f;
				}
				if (0.0f < elevate) {
					direction = -1.0f;
					scale = elevate * 2.546479f;
				}
				stickY = stickY + direction * 0.125f + (scale * 0.15625f + 0.03125f) * direction;
			}
		}
		if (0.125f < stickY) {
			m_DisplayElevate = m_DisplayElevate + (stickY - 0.125f) * 0.014959967f;
		} else if (stickY < -0.125f) {
			m_DisplayElevate = m_DisplayElevate - (fabsf(stickY) - 0.125f) * 0.014959967f;
		}
		float elevate = m_DisplayElevate;
		if (!(-0.09817477f < elevate)) {
			elevate = -0.09817477f;
		}
		if (!(elevate < 0.3926991f)) {
			elevate = 0.3926991f;
		}
		m_GarageCam.m_EO = elevate;
		m_DisplayElevate = elevate;
		m_GarageCam.RecalculateMatrix();
		m_GarageCam.m_HO = m_DisplayRotate;
		m_GarageCam.RecalculateMatrix();
	}

	if (m_bModsChanged) {
		garage_store__RefreshModVehicle();
	}
	bool triggerPlaylist = m_bTriggerPlaylist;
	m_bModsChanged = false;
	if (triggerPlaylist && !_12garage_store_bTutorial) {
		m_nCurSpeechIndex = 0;
		m_bTriggerPlaylist = false;
		CGameMusicManager *music = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
		music->SetPlayList(EPlayList_VEditMusic, &m_playList);
		music->Activate(EPlayList_VEditMusic, 1);
	}
	((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Step(false);
}

// 0x176188 CGameState_VEdit::GetPanelFromMenuString
ePartSubType CGameState_VEdit::GetPanelFromMenuString(char *pstr) {
	// locals in the PS2 build (incl. inlined callees):
	// char *str;
  ePartSubType eVar1;
  ulong uVar2;
  uint64_t uVar3;
  long lVar4;
  
  uVar2 = strlen((char *)"base");
  uVar3 = 0x20;
  if (uVar2 < 0x21) {
    uVar3 = strlen((char *)"base");
  }
  lVar4 = strncasecmp(pstr,(char *)"base",uVar3);
  if (lVar4 == 0) {
    eVar1 = PST_NONE;
  }
  else {
    uVar2 = strlen((char *)"fbumper");
    uVar3 = 0x20;
    if (uVar2 < 0x21) {
      uVar3 = strlen((char *)"fbumper");
    }
    lVar4 = strncasecmp(pstr,(char *)"fbumper",uVar3);
    if (lVar4 != 0) {
      uVar2 = strlen((char *)"fspoiler");
      uVar3 = 0x20;
      if (uVar2 < 0x21) {
        uVar3 = strlen((char *)"fspoiler");
      }
      lVar4 = strncasecmp(pstr,(char *)"fspoiler",uVar3);
      if (lVar4 != 0) {
        uVar2 = strlen((char *)"rspoiler");
        uVar3 = 0x20;
        if (uVar2 < 0x21) {
          uVar3 = strlen((char *)"rspoiler");
        }
        lVar4 = strncasecmp(pstr,(char *)"rspoiler",uVar3);
        if (lVar4 == 0) {
          return PST_BSPOILER;
        }
        uVar2 = strlen((char *)"skirts");
        uVar3 = 0x20;
        if (uVar2 < 0x21) {
          uVar3 = strlen((char *)"skirts");
        }
        lVar4 = strncasecmp(pstr,(char *)"skirts",uVar3);
        if (lVar4 == 0) {
          return PST_LSKIRTS;
        }
        uVar2 = strlen((char *)"rbumper");
        uVar3 = 0x20;
        if (uVar2 < 0x21) {
          uVar3 = strlen((char *)"rbumper");
        }
        lVar4 = strncasecmp(pstr,(char *)"rbumper",uVar3);
        if (lVar4 == 0) {
          return PST_BBUMPER;
        }
        uVar2 = strlen((char *)"bonnet");
        uVar3 = 0x20;
        if (uVar2 < 0x21) {
          uVar3 = strlen((char *)"bonnet");
        }
        lVar4 = strncasecmp(pstr,(char *)"bonnet",uVar3);
        eVar1 = PST_INVALID;
        if (lVar4 == 0) {
          eVar1 = PST_BONNET;
        }
        return eVar1;
      }
    }
    eVar1 = PST_FBUMPER;
  }
  return eVar1;
}

// newlib's sscanf %f converts in software (round to nearest); the PC FPU runs round-toward-zero
static int ps2_sscanf_float(const char *s, const char *fmt, float *out) {
	ps2_round_nearest rn;
	return sscanf(s, fmt, out);
}

// 0x1763a8 CGameState_VEdit::GetColourFromMenuMessage
bool CGameState_VEdit::GetColourFromMenuMessage(char *pstr, struct MAv4 &col) {
	float component = 1.0f;
	char *found = strstr(pstr, "r=");
	if (found != nullptr && ps2_sscanf_float(found, "r=%f", &component) == 1) {
		AP_F4(col.m_Vector)[0] = component * 0.003921569f;
	}
	found = strstr(pstr, "g=");
	if (found != nullptr && ps2_sscanf_float(found, "g=%f", &component) == 1) {
		AP_F4(col.m_Vector)[1] = component * 0.003921569f;
	}
	found = strstr(pstr, "b=");
	if (found != nullptr && ps2_sscanf_float(found, "b=%f", &component) == 1) {
		AP_F4(col.m_Vector)[2] = component * 0.003921569f;
	}
	return true;
}

// 0x1764d8 CGameState_VEdit::GetModVehiclePerformance
MAreal CGameState_VEdit::GetModVehiclePerformance(eVPropID prop) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal f1;
	// MAreal f2;
	// MAreal f3;
	// MAreal f4;
	// eVPropID id;
	// eVPropID prop;
	// uint i;
	// MAreal x;
	// MAreal y;
  cVehicleProperties *pcVar1;
  eVPropID id;
  uint i;
  float fVar3;
  MAreal MVar4;
  float fVar5;
  float fVar6;
  float bITCAST;
  
  if (((_12garage_store_pModBaseVO3 == nullptr) || (_12garage_store_piModVehicle.m_pPointer == nullptr)) || (pcVar1 = ((_12garage_store_piModVehicle.m_pPointer))->GetVehicleProperties(), pcVar1 == nullptr) ) {
    MVar4 = 0.0f;
  }
  else {
    i = 0;
    bITCAST = BITCAST(float,_12garage_store_pModBaseVO3->m_TweakVals[prop].data);
    pcVar1 = ((_12garage_store_piModVehicle.m_pPointer))->GetVehicleProperties();
    fVar6 = BITCAST(float,pcVar1->m_TweakVals[prop].data);
    while ((i < 5 && (id = sGetTuningLimits::Match(i), id != eVPropTerminator))) {
      id = sGetTuningLimits::Match(i);
      if (id == prop) goto LAB_001765a8;
      i = i + 1;
    }
    i = 0;
LAB_001765a8:
    fVar5 = 0.0f;
    fVar3 = (this->m_TuningLimits).limits[i];
    if ((1e-05f < ABS(bITCAST)) && (1e-05f < ABS(fVar3))) {
      fVar6 = fVar6 / bITCAST;
      fVar5 = BITCAST(float,BITCAST(int,fVar6) * (uint)(0.0f < fVar6)) / fVar3;
    }
    fVar5 = BITCAST(float,BITCAST(int,fVar5) * (uint)(0.0f < fVar5));
    MVar4 = BITCAST(MAreal,BITCAST(int,fVar5) * (uint)(fVar5 < 1.0f) | (uint)(fVar5 >= 1.0f) * 0x3f800000);
  }
  return MVar4;
}

// 0x176648 CGameState_VEdit::UpdateVehicleNameIfNecessary
void CGameState_VEdit::UpdateVehicleNameIfNecessary() {
	// locals in the PS2 build (incl. inlined callees):
	// uint base_vehicle_UID;
  UTF16 *pUVar1;
  tVehicleModelUID index;
  
  index = (tVehicleModelUID)(this->m_SelectedVehicle & 0xfff);
  if (index != this->m_VehicleInNameBuffer) {
    pUVar1 = ((CGenericStringManager *)(_7hamster_g_aSingletons[0xa3]))->CGenericStringManager::GetString(EGenericTextID_VehicleNames, index);
    this->m_VName = pUVar1;
  }
  this->m_VehicleInNameBuffer = (tVehicleModelUID)(this->m_SelectedVehicle & 0xfff);
  return;
}

// 0x176698 CGameState_VEdit::GetCurrentColourComponent
uint8 CGameState_VEdit::GetCurrentColourComponent(uint index) {
	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	uint8 component;
	if (m_CurPST == PST_INVALID) {
		component = 0;
	} else if (m_CurPST == PST_NONE) {
		component = (customCar == nullptr) ? 0 : customCar->basetint.rgb[index];
	} else {
		// find the damage part of the panel being edited
		int damagePartRef = -1;
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
			SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
			SNewVehicleHierarchyPart *end = part + part->m_nskip;
			while (part < end) {
				if (part->m_eType == 1 && part->m_eSubType == (uint)m_CurPST) {
					damagePartRef = part->m_DamagePartRef;
					break;
				}
				uint skip = 1;
				if ((part->m_ChildTypes & 1) == 0) {
					skip = part->m_nskip;
				}
				part = part + skip;
			}
		}
		component = 0;
		if (damagePartRef != -1 && customCar != nullptr) {
			component = customCar->panelcolour[damagePartRef].rgb[index];
		}
	}
	return component;
}

// 0x176848 CGameState_VEdit::RestoreColour
void CGameState_VEdit::RestoreColour(struct sCustomCar *pmods) {
	if (!m_bColourSaved) {
		return;
	}
	int panel = m_PanelColourSaved;
	if (panel == -1) {
		pmods->basetint.rgb[0] = m_SavedColour.rgb[0];
		pmods->basetint.rgb[1] = m_SavedColour.rgb[1];
		pmods->basetint.rgb[2] = m_SavedColour.rgb[2];
		sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
		msg.msgid = eMsgRefreshTintFromCustomData;
		_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
		return;
	}
	pmods->panelcolour[panel].rgb[0] = m_SavedColour.rgb[0];
	pmods->panelcolour[panel].rgb[1] = m_SavedColour.rgb[1];
	pmods->panelcolour[panel].rgb[2] = m_SavedColour.rgb[2];
	// find the damage part of the panel being edited
	int damagePartRef = -1;
	if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
		SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
		SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
		SNewVehicleHierarchyPart *end = part + part->m_nskip;
		while (part < end) {
			if (part->m_eType == 1 && part->m_eSubType == (uint)m_CurPST) {
				damagePartRef = part->m_DamagePartRef;
				break;
			}
			uint skip = 1;
			if ((part->m_ChildTypes & 1) == 0) {
				skip = part->m_nskip;
			}
			part = part + skip;
		}
	}
	if (damagePartRef != -1 && m_bSaveNoTint) {
		pmods->panelversion[damagePartRef] = pmods->panelversion[damagePartRef] & 0x7f;
	}
}

// 0x176a08 ModVehicleHasPart
bool ModVehicleHasPart(eVPropID group, eGarageOptionFlags option) {
  bool bVar1;
  bool bVar2;
  sCustomCar *psVar3;
  
  bVar1 = false;
  if (((group != eVProp_PerformancePartsAvailable) && (group != eVProp_PaintOptionsAvailable)) && (group != eVProp_ModelOptionsAvailable)) {
    bVar1 = group != eVProp_MiscOptionsAvailable;
  }
  bVar2 = false;
  if (((!bVar1) && (bVar2 = false, _12garage_store_piModVehicle.m_pPointer != nullptr)) && (psVar3 = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData(), psVar3 != nullptr)) {
    psVar3 = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData();
    bVar2 = psVar3->HasPart(group, option);
  }
  return bVar2;
}

// 0x176ad8 CarDoesNotHaveOption
bool CarDoesNotHaveOption(eVPropID group, eGarageOptionFlags option) {
  bool bVar1;
  
  bVar1 = false;
  if (((group != eVProp_PerformancePartsAvailable) && (group != eVProp_PaintOptionsAvailable)) && (group != eVProp_ModelOptionsAvailable)) {
    bVar1 = group != eVProp_MiscOptionsAvailable;
  }
  if (bVar1) {
    return false;
  }
  if (_12garage_store_pModBaseVO3 == nullptr) {
    return false;
  }
  return (_12garage_store_pModBaseVO3->m_TweakVals[group].data & option) == 0;
}

// 0x176b40 PartsIsFactoryFitted
bool PartsIsFactoryFitted(eVPropID group, eGarageOptionFlags option) {
  bool bVar1;
  
  bVar1 = false;
  if ((group != eVProp_PerformancePartsFitted) && (group != eVProp_ModelOptionsFitted)) {
    bVar1 = group != eVProp_MiscOptionsFitted;
  }
  if (bVar1) {
    return false;
  }
  if (_12garage_store_pModBaseVO3 == nullptr) {
    return false;
  }
  return (_12garage_store_pModBaseVO3->m_TweakVals[group].data & option) == eGOF_Bonnet1;
}

// 0x176ba0 GetPartsAvailability
EPartsAvailability GetPartsAvailability(eVPropID group, eGarageOptionFlags option) {
  bool bVar1;
  eVPropID group_00;
  
  bVar1 = false;
  if (((group != eVProp_PerformancePartsAvailable) && (group != eVProp_PaintOptionsAvailable)) && (group != eVProp_ModelOptionsAvailable)) {
    bVar1 = group != eVProp_MiscOptionsAvailable;
  }
  if (bVar1) {
    return ePartsAvailability_Error;
  }
  if (_12garage_store_pModBaseVO3 == (cVehicleProperties *)0x0) {
    return ePartsAvailability_Error;
  }
  if ((g_bEngStage2Swap) && (group == eVProp_PerformancePartsAvailable)) {
    if (option == eGOF_FrontSpoilerRespray) {
      option = eGOF_BonnetRespray;
    }
    else if (option == eGOF_BonnetRespray) {
      option = eGOF_FrontSpoilerRespray;
    }
  }
  if (group == eVProp_PaintOptionsAvailable) {
    group = eVProp_PaintOptionsAvailable;
    goto LAB_00176cc0;
  }
  if ((uint)group < 0xf2) {
    if (group == eVProp_PerformancePartsAvailable) {
      group_00 = eVProp_PerformancePartsFitted;
      goto LAB_00176c84;
    }
  }
  else {
    if (group == eVProp_ModelOptionsAvailable) {
      group_00 = eVProp_ModelOptionsFitted;
    }
    else {
      if (group != eVProp_MiscOptionsAvailable) goto LAB_00176ca8;
      group_00 = eVProp_MiscOptionsFitted;
    }
LAB_00176c84:
    bVar1 = PartsIsFactoryFitted(group_00,option);
    if (bVar1) {
      return ePartsAvailability_FactoryFitted;
    }
  }
LAB_00176ca8:
  bVar1 = ModVehicleHasPart(group,option);
  if (bVar1) {
    return ePartsAvailability_BeenBought;
  }
LAB_00176cc0:
  bVar1 = CarDoesNotHaveOption(group,option);
  return (EPartsAvailability)((uint)!bVar1);
}

// 0x176ce0 CGameState_VEdit::ShouldRepairOptionBeDisabled
bool CGameState_VEdit::ShouldRepairOptionBeDisabled() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  CAutoPtr_IVehicle_int_ CVar1;
  bool bVar2;
  bool bVar3;
  eWheelIndex i;
  MAreal MVar5;
  
  bVar2 = veditGarage__IsGarageOptionEnabled(eGarageOptions_Repair);
  bVar3 = true;
  if (bVar2) {
    bVar2 = this->EnterGarageOnFoot();
    CVar1 = _12garage_store_piModVehicle;
    bVar3 = true;
    if (!bVar2) {
      if (_12garage_store_piModVehicle.m_pPointer == (IVehicle *)0x0) {
        bVar3 = true;
      }
      else {
        i = eWheelFR;
        while( true ) {
          bVar2 = ((_12garage_store_piModVehicle.m_pPointer))->IsWheelShot(i);
          i = (eWheelIndex)(i + eWheelBR);
          if (bVar2) break;
          if (eWheelMR2 < i) {
            bVar2 = false;
            goto LAB_00176d74;
          }
        }
        bVar2 = true;
LAB_00176d74:
        if (bVar2) {
          bVar3 = false;
        }
        else {
          MVar5 = ((_12garage_store_piModVehicle.m_pPointer))->QueryVehicleDamage(false);
          bVar3 = true;
          if (MVar5 != 0.0f) {
            bVar3 = false;
          }
        }
      }
    }
  }
  return bVar3;
}

// 0x176dd0 CGameState_VEdit::ProcessCommand
void CGameState_VEdit::ProcessCommand(char *szCommand, char *szParameters) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	// leave the garage (used by "exit" and "testrun")
	auto leaveGarage = [this, menuManager]() {
		menuManager->DeActivateMenu((EMenu)6);
		StartExitSequence();
		SaveWeaponAmmo();
		((CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe])->RequestAutoSave(EAutoSaveType_All);
		GetParentStateHandler()->GoToPreviouslySetState();
	};

	if (m_bNoController) {
		ProcessNoControllerCommand(szCommand, szParameters);
		return;
	}
	if (strlen(szCommand) == 0) {
		return;
	}
	if (matches(szCommand, "ve_tut_")) {
		ProcessTutorialCommand(szCommand, szParameters, eBuyGroup_None);
		return;
	}
	if (!matches(szCommand, "ve_")) {
		return;
	}

	char *command = szCommand + 3;
	bool isdisplaymsg = matches(command, "stat_");
	if (isdisplaymsg) {
		command = szCommand + 8;
	} else if (matches(command, "enable_input")) {
		m_nEnableInputCountDown = 0xf;
	} else if (matches(command, "quit_oncancel")) {
		menuManager->AddScreen((EMenu)6, (char *)"Dialog", true);
		CAutoPtr_IUserCommand_int_ noSender;
		noSender.m_pPointer = nullptr;
		((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ve_exit", noSender);
	} else if (matches(command, "val_credit")) {
		menuLink->SetValue(profile->m_current.sGameSettings.iMoney);
	} else if (matches(command, "txt_vehname")) {
		UpdateVehicleNameIfNecessary();
		menuLink->SetText(m_VName);
	}

	if (matches(command, "overwrite")) {
		if (isdisplaymsg) {
			return;
		}
		CAutoPtr_IVehicle_int_ vehicle;
		vehicle.m_pPointer = m_piDisplayVehicle.m_pPointer;
		if (vehicle.m_pPointer == nullptr) {
			return;
		}
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		uint garageSlot = GarageSlotFromVehicleID(vehicleType, true);
		garage_store__SetCurrentModCar(vehicle, garageSlot, true);
		profile->m_vedit.sGarage.vehicles[0].make_ID = 0xc9;
		m_EntryVehicleSlot = garageSlot;
		return;
	}
	if (matches(command, "exit")) {
		if (isdisplaymsg) {
			return;
		}
		if (!m_bDialogReturn) {
			strncpy(m_DialogTriggerMessage, szCommand, 0x40);
			return;
		}
		if (_12garage_store_bTutorial) {
			m_bTutorialRunthroughEnded = false;
			m_bDurationOver = false;
			((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Deactivate();
		}
		m_showMenus = false;
		leaveGarage();
		return;
	}
	if (matches(command, "save")) {
		if (!isdisplaymsg) {
			if (!m_bDialogReturn) {
				strncpy(m_DialogTriggerMessage, szCommand, 0x40);
				return;
			}
			CAutoPtr_IUserCommand_int_ noSender;
			noSender.m_pPointer = nullptr;
			((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ve_overwrite", noSender);
			return;
		}
		if (!EnterGarageOnFoot()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "buyparts")) {
		if (!isdisplaymsg) {
			return;
		}
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_Bodywork) ||
			veditGarage__IsGarageOptionEnabled(eGarageOptions_PerformanceParts) ||
			veditGarage__IsGarageOptionEnabled(eGarageOptions_Accessories) ||
			veditGarage__IsGarageOptionEnabled(eGarageOptions_Respray)) {
			if (!EnterGarageOnFoot()) {
				if (IsBodyworkOptionAvailable()) {
					return;
				}
				if (IsResprayOptionAvailable()) {
					return;
				}
				if (IsPerformancePartsOptionAvailable()) {
					return;
				}
				if (IsAccessoriesOptionAvailable()) {
					return;
				}
			}
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "testrun")) {
		if (!isdisplaymsg) {
			if (!m_bDialogReturn) {
				strncpy(m_DialogTriggerMessage, szCommand, 0x40);
				return;
			}
			_12garage_store_bTTA = true;
			_11veditGarage_g_veditInfo.m_bTestTrackActive = true;
			m_showMenus = false;
			leaveGarage();
			return;
		}
		// the test run is only offered for the selected, undamaged vehicle
		bool disabled = true;
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_TestTrack) && m_piDisplayVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
			if (vehicleType == m_SelectedVehicle) {
				disabled = !(_12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false) < 1.0f);
			}
		}
		if (!disabled) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "repair")) {
		if (!isdisplaymsg) {
			if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_Repair, 0, ePriceTag_Repair);
			}
			return;
		}
		if (!ShouldRepairOptionBeDisabled()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "maskid")) {
		if (!isdisplaymsg) {
			if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_MaskId, 0, ePriceTag_MaskId);
			}
			return;
		}
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_MaskID)) {
			if (!EnterGarageOnFoot() && _12garage_store_piModVehicle.m_pPointer != nullptr) {
				CAutoPtr_const_IVehicle_int_ vehicle;
				vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
				float felony = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetVehicleFelonyLevel(vehicle, (AIFelonySystemPatrolCarTypeEnum)0);
				if (0.0f < felony) {
					return;
				}
			}
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}

	// answers to the confirmation dialog
	bool answeredNo = matches(command, "no");
	if (matches(command, "yes") && !isdisplaymsg) {
		m_bDialogReturn = true;
		ProcessCommand(m_DialogTriggerMessage, (char *)"");
		m_bDialogReturn = false;
		if (!matches(m_DialogTriggerMessage, "ve_exit")) {
			if (_12garage_store_bTutorial) {
				m_DialogTriggerMessage[0] = '\0';
				return;
			}
			menuManager->DropBack((EMenu)6, true);
		}
		m_DialogTriggerMessage[0] = '\0';
		return;
	}
	if ((answeredNo && !isdisplaymsg) || matches(command, "dropback")) {
		if (_12garage_store_bTutorial) {
			return;
		}
		menuManager->DropBack((EMenu)6, true);
		return;
	}
	if (matches(command, "dialog_title_")) {
		if (!isdisplaymsg) {
			return;
		}
		if (!matches(command + 0xd, "exit_testru")) {
			return;
		}
		if (matches(m_DialogTriggerMessage, "ve_exit")) {
			menuLink->SetState(eMenuState_On);
		} else if (matches(m_DialogTriggerMessage, "ve_testrun")) {
			menuLink->SetState(eMenuState_Off);
		} else if (matches(m_DialogTriggerMessage, "ve_save")) {
			menuLink->SetState(eMenuState_Disabled);
		}
		return;
	}
	if (matches(command, "backtomain")) {
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		return;
	}
	if (matches(command, "progress_")) {
		ProcessProgressBarsCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "vsel_")) {
		ProcessVehicleSelectCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "cat")) {
		ProcessCategoryIconsCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "tint_")) {
		ProcessResprayCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "custom_")) {
		ProcessCustomResprayCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "buy_")) {
		ProcessBuyCommand(command, szParameters);
	} else if (matches(command, "custombody")) {
		ProcessCustomBodyCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "acc_")) {
		ProcessAccessoriesCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "pp_")) {
		ProcessPerformancePartsCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "ammo_")) {
		ProcessAmmoCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "tel_")) {
		ProcessTeleportCommand(command, szParameters, isdisplaymsg);
	}
}

// 0x177ea8 CGameState_VEdit::ProcessCategoryIconsCommand
void CGameState_VEdit::ProcessCategoryIconsCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	if (!isdisplaymsg) {
		return;
	}
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	// default: category icon disabled
	EMenuState state = eMenuState_Disabled;
	if (m_piDisplayVehicle.m_pPointer != nullptr) {
		tVSCTEntry *entry = ((CVSCTManager *)_7hamster_g_aSingletons[0xc3])->GetVSCTEntry(m_SelectedVehicle);
		if (entry != nullptr) {
			uint8 group = entry->vehicleGroup;
			switch (atoi(szParameters)) {
			case 0:
				if (group == 0) {
					state = eMenuState_On;
				} else if (group == 1) {
					state = eMenuState_Off;
				}
				break;
			case 1:
				if (group == 5) {
					state = eMenuState_On;
				} else if (group == 4) {
					state = eMenuState_Off;
				}
				break;
			case 2:
				if (group == 3) {
					state = eMenuState_On;
				} else if (group == 6) {
					state = eMenuState_Off;
				}
				break;
			case 3:
				if (group == 7) {
					state = eMenuState_On;
				} else if (group == 2) {
					state = eMenuState_Off;
				}
				break;
			default:
				break;
			}
		}
	}
	menuLink->SetState(state);
}

// 0x178018 CGameState_VEdit::ProcessVehicleSelectCommand
void CGameState_VEdit::ProcessVehicleSelectCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	char *in = szCommand + 5;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(in, "start")) {
		if (isdisplaymsg) {
			if (veditGarage__IsGarageOptionEnabled(eGarageOptions_VehicleSelect)) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		menuManager->AddScreen((EMenu)6, (char *)(IsAnyCarStored() ? "VehSel" : "NoCar"), true);
		return;
	}
	if (matches(in, "entry")) {
		if (isdisplaymsg) {
			return;
		}
		if (EnterGarageOnFoot()) {
			menuManager->AddScreen((EMenu)6, (char *)"NoEntry", true);
		} else {
			if (!m_bEntryVehicleSelected) {
				m_bEntryVehicleSelected = true;
				m_SelectVehicleTimer = 1.5f;
				m_SelectedVehicle = m_EntryVehicleType;
				return;
			}
			if (_12garage_store_bTutorial) {
				return;
			}
			menuManager->AddScreen((EMenu)6, (char *)"Already", true);
		}
		return;
	}

	// vehicle category selection
	static const struct {
		const char *name;
		const char *screen;
		Type_info category;
	} categories[] = {
		{"commercial", "vCommer", Commercial},
		{"utility", "vUtilit", Utility},
		{"sports", "vSports", Sports},
		{"2doors", "v2Doors", TwoDoorSaloon},
		{"4doors", "v4Doors", FourDoorSaloon},
		{"motorbikes", "vMotorB", Bike},
		{"race", "vRace", Race},
		{"muscle", "vMuscle", Muscle},
	};
	for (const auto &entry : categories) {
		if (!matches(in, entry.name)) {
			continue;
		}
		if (!isdisplaymsg) {
			if (!EnterBodykitOrVehicleSelectScreen()) {
				return;
			}
			menuManager->AddScreen((EMenu)6, (char *)entry.screen, true);
			m_bDroppingBack = false;
			return;
		}
		if (IsAnyCarStoredinThisCategory(entry.category)) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}

	if (matches(in, "accept")) {
		if (0.008333334f < m_SelectVehicleTimer) {
			return;
		}
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		return;
	}
	if (matches(in, "restore")) {
		ExitBodykitOrVehicleSelectScreen();
		m_bDroppingBack = true;
		return;
	}
	if (m_bDroppingBack) {
		return;
	}
	tVehicleModelUID vehicle = GetVehicleIDFromPartialNameInsensitive(in);
	if (!isdisplaymsg) {
		return;
	}
	uint garageSlot = FindCarInGarage(vehicle);
	if (vehicle != tVehicleModelUID_Invalid && garageSlot != 0) {
		if (menuLink->GetState() != eMenuState_On) {
			return;
		}
		if (!m_bEntryVehicleSelected || m_EntryVehicleSlot != 0) {
			if (vehicle == (tVehicleModelUID)(m_SelectedVehicle & 0xfff)) {
				return;
			}
		}
		m_bEntryVehicleSelected = garageSlot == m_EntryVehicleSlot;
		m_SelectedVehicle = (tVehicleModelUID)profile->m_vedit.sGarage.vehicles[(int)garageSlot].make_ID;
		m_SelectVehicleTimer = 1.5f;
		return;
	}
	menuLink->SetState(eMenuState_Disabled);
}

// 0x178788 CGameState_VEdit::ProcessProgressBarsCommand
void CGameState_VEdit::ProcessProgressBarsCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	float value = 0.0f;
	cVehicleProperties *props = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		props = _12garage_store_piModVehicle.m_pPointer->GetVehicleProperties();
	}
	char *name = szCommand + 9;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	auto clamp01 = [](float f) {
		f = f < 1.0f ? f : 1.0f;
		return 0.0f < f ? f : 0.0f;
	};
	auto isBike = [](eVehicleType vehicleClass) {
		return vehicleClass == eVehicleType_Bike || vehicleClass == eVehicleType_RoadBike || vehicleClass == eVehicleType_Moped;
	};

	if (matches(name, "handling")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			float frontFriction = GetModVehiclePerformance(eVProp_Flfriction);
			float rearFriction = GetModVehiclePerformance(eVProp_Rlfriction);
			value = (frontFriction + rearFriction) * BITCAST(float, _12garage_store_pModBaseVO3->m_TweakVals[0x11b].data) * 0.5f;
			value = clamp01(value);
		}
		menuLink->SetFloatValue(value * 100.0f);
		return;
	}
	if (matches(name, "speed")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			if (isBike(((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass())) {
				MAcubic cubic;
				cubic.a = BITCAST(float, props->m_TweakVals[0x61].data) * -0.0473f;
				cubic.c = BITCAST(float, props->m_TweakVals[0x60].data);
				cubic.d = BITCAST(float, props->m_TweakVals[0x2b].data) * 19.444445f;
				cubic.nroots = -1;
				cubic.b = 0.0f;
				maSolveCubic(&cubic);
				if (cubic.nroots == 1) {
					value = cubic.roots[0] * 0.96f;
				}
			} else {
				float power = BITCAST(float, props->m_TweakVals[0x12].data);
				value = (power + power) / BITCAST(float, props->m_TweakVals[0xd].data);
			}
			value = value * BITCAST(float, _12garage_store_pModBaseVO3->m_TweakVals[0x11c].data) * 0.018487934f;
			value = clamp01(value);
		}
		menuLink->SetFloatValue(value * 100.0f);
		return;
	}
	if (matches(name, "accel")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			float scale;
			float power;
			if (isBike(((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass())) {
				scale = 0.77309626f;
				power = BITCAST(float, props->m_TweakVals[0x2b].data);
			} else {
				power = BITCAST(float, props->m_TweakVals[0x12].data);
				scale = 2.8888888f;
			}
			value = (power / BITCAST(float, props->m_TweakVals[0].data)) * scale * BITCAST(float, _12garage_store_pModBaseVO3->m_TweakVals[0x11d].data);
			value = clamp01(value);
		}
		menuLink->SetFloatValue(value * 100.0f);
		return;
	}
	int colourIndex = -1;
	if (matches(name, "red")) {
		colourIndex = 0;
	} else if (matches(name, "green")) {
		colourIndex = 1;
	} else if (matches(name, "blue")) {
		colourIndex = 2;
	}
	if (colourIndex != -1) {
		if (isdisplaymsg) {
			return;
		}
		uint8 component = GetCurrentColourComponent(colourIndex);
		int percent = (int)((float)component * 0.3921569f);
		if (percent < 0) {
			percent = 0;
		}
		if (percent > 100) {
			percent = 100;
		}
		menuLink->SetFloatValue((float)percent);
		return;
	}
	if (matches(name, "felony")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_piModVehicle.m_pPointer == nullptr || _12garage_store_pModBaseVO3 == nullptr) {
			return;
		}
		CAutoPtr_const_IVehicle_int_ vehicle;
		vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
		float felony = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetVehicleFelonyLevel(vehicle, (AIFelonySystemPatrolCarTypeEnum)0);
		menuLink->SetFloatValue(clamp01(felony) * 100.0f);
		return;
	}
	if (matches(name, "damage")) {
		if (isdisplaymsg) {
			return;
		}
		if (_12garage_store_piModVehicle.m_pPointer == nullptr || _12garage_store_pModBaseVO3 == nullptr) {
			return;
		}
		float damage = _12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false);
		menuLink->SetFloatValue(clamp01(1.0f - damage) * 100.0f);
		return;
	}
	if (matches(name, "nitro")) {
		if (isdisplaymsg) {
			return;
		}
		if (customCar == nullptr) {
			return;
		}
		float nitroScale = 1.0f;
		if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->IsCheatActive(eCheat_DoubleNitro)) {
			nitroScale = 2.0f;
		}
		float nitro = customCar->nitro * (1.0f / (nitroScale * 40.0f));
		menuLink->SetFloatValue(clamp01(nitro) * 100.0f);
		return;
	}
}

// 0x178f78 CGameState_VEdit::ProcessCustomResprayCommand
void CGameState_VEdit::ProcessCustomResprayCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	char *command = szCommand + 7;
	int channel = -1;
	if (matches(command, "red_")) {
		command = szCommand + 0xb;
		channel = 0;
	} else if (matches(command, "green_")) {
		command = szCommand + 0xd;
		channel = 1;
	} else if (matches(command, "blue_")) {
		command = szCommand + 0xc;
		channel = 2;
	} else if (matches(command, "enter")) {
		m_bCustomColourMode = true;
	} else if (matches(command, "exit")) {
		m_bCustomColourMode = false;
	}
	if (channel == -1 || m_CurPST == PST_INVALID) {
		return;
	}
	int step = 0;
	if (matches(command, "inc")) {
		step = 1;
	} else if (matches(command, "dec")) {
		step = -1;
	}
	if (m_CurPST == PST_NONE) {
		// base tint of the whole vehicle
		if (customCar == nullptr) {
			return;
		}
		unsigned char *component = customCar->basetint.rgb + channel;
		int value = *component + step * 2;
		m_bSaveNoTint = false;
		if (value > 0xff) {
			value = 0xff;
		}
		if (value < 0) {
			value = 0;
		}
		if (!m_bColourSaved) {
			m_PanelColourSaved = -1;
			m_SavedColour.rgb[0] = customCar->basetint.rgb[0];
			m_SavedColour.rgb[1] = customCar->basetint.rgb[1];
			m_SavedColour.rgb[2] = customCar->basetint.rgb[2];
			m_bColourSaved = true;
		}
		*component = (unsigned char)value;
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
			msg.msgid = eMsgRefreshTintFromCustomData;
			_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
		}
		return;
	}
	// find the damage part of the panel being edited
	int damagePartRef = -1;
	if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
		SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
		SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
		SNewVehicleHierarchyPart *end = part + part->m_nskip;
		while (part < end) {
			if (part->m_eType == 1 && part->m_eSubType == (uint)m_CurPST) {
				damagePartRef = part->m_DamagePartRef;
				break;
			}
			uint skip = 1;
			if ((part->m_ChildTypes & 1) == 0) {
				skip = part->m_nskip;
			}
			part = part + skip;
		}
	}
	if (!isdisplaymsg && damagePartRef != -1 && customCar != nullptr) {
		int value = customCar->panelcolour[damagePartRef].rgb[channel] + step * 2;
		m_bSaveNoTint = false;
		if (value > 0xff) {
			value = 0xff;
		}
		if (value < 0) {
			value = 0;
		}
		if (!m_bColourSaved) {
			m_PanelColourSaved = damagePartRef;
			if ((signed char)customCar->panelversion[damagePartRef] < 0) {
				m_SavedColour.rgb[0] = customCar->panelcolour[damagePartRef].rgb[0];
				m_SavedColour.rgb[1] = customCar->panelcolour[damagePartRef].rgb[1];
				m_SavedColour.rgb[2] = customCar->panelcolour[damagePartRef].rgb[2];
			} else {
				m_bSaveNoTint = true;
				m_SavedColour.rgb[0] = customCar->basetint.rgb[0];
				m_SavedColour.rgb[1] = customCar->basetint.rgb[1];
				m_SavedColour.rgb[2] = customCar->basetint.rgb[2];
			}
			m_bColourSaved = true;
		}
		customCar->panelcolour[damagePartRef].rgb[channel] = (unsigned char)value;
		customCar->panelversion[damagePartRef] = customCar->panelversion[damagePartRef] | 0x80;
	}
}

// 0x179498 CGameState_VEdit::ProcessResprayCommand
void CGameState_VEdit::ProcessResprayCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 5;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	auto clamp01 = [](float f) {
		f = f < 1.0f ? f : 1.0f;
		return 0.0f < f ? f : 0.0f;
	};
	// damage part index of the panel being edited, -1 when there is none
	auto findDamagePart = [this](ePartSubType panel) {
		int damagePartRef = -1;
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
			SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
			SNewVehicleHierarchyPart *end = part + part->m_nskip;
			while (part < end) {
				if (part->m_eType == 1 && part->m_eSubType == (uint)panel) {
					damagePartRef = part->m_DamagePartRef;
					break;
				}
				uint skip = 1;
				if ((part->m_ChildTypes & 1) == 0) {
					skip = part->m_nskip;
				}
				part = part + skip;
			}
		}
		return damagePartRef;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			float damage = _12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false);
			menuManager->AddScreen((EMenu)6, (char *)(0.0f < damage ? "Damaged" : "PS_Resp"), true);
			return;
		}
		if (IsResprayOptionAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "accept")) {
		if (isdisplaymsg) {
			return;
		}
		if (m_CurPST == PST_NONE) {
			EnterBuyConfirmScreen(eBuyGroup_Respray, 0, ePriceTag_BaseColourPalette);
			return;
		}
		EnterBuyConfirmScreen(eBuyGroup_Respray, m_CurPST, ePriceTag_PartsColourPalette);
		return;
	}
	if (matches(command, "restore_colour")) {
		if (mods == nullptr) {
			return;
		}
		RestoreColour(mods);
		m_bColourSaved = false;
		return;
	}
	if (matches(command, "val_parts")) {
		int value;
		if (m_CurPST == PST_BONNET) {
			value = 4;
		} else if (m_CurPST == PST_NONE) {
			value = 0;
		} else if (m_CurPST == PST_FBUMPER) {
			value = 5;
		} else if (m_CurPST == PST_BBUMPER) {
			value = 1;
		} else {
			value = 6;
		}
		menuLink->SetValue(value);
		return;
	}

	ePartSubType panel = GetPanelFromMenuString(command);
	if (panel == PST_INVALID) {
		// a colour message for the panel being edited
		if (isdisplaymsg) {
			return;
		}
		MAv4 colour;
		if (m_CurPST == PST_NONE) {
			AP_F4(colour.m_Vector)[0] = clamp01((float)mods->basetint.rgb[0] * 0.003921569f);
			AP_F4(colour.m_Vector)[1] = clamp01((float)mods->basetint.rgb[1] * 0.003921569f);
			AP_F4(colour.m_Vector)[2] = clamp01((float)mods->basetint.rgb[2] * 0.003921569f);
			AP_F4(colour.m_Vector)[3] = 1.0f;
			if (!GetColourFromMenuMessage(command, colour)) {
				return;
			}
			if (mods == nullptr) {
				return;
			}
			mods->basetint.rgb[2] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[2]) * 255.0f);
			mods->basetint.rgb[0] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[0]) * 255.0f);
			mods->basetint.rgb[1] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[1]) * 255.0f);
			if (_12garage_store_piModVehicle.m_pPointer == nullptr) {
				return;
			}
			sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
			msg.msgid = eMsgRefreshTintFromCustomData;
			_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
			return;
		}
		int damagePartRef = findDamagePart(m_CurPST);
		if (damagePartRef == -1) {
			return;
		}
		AP_F4(colour.m_Vector)[0] = clamp01((float)mods->panelcolour[damagePartRef].rgb[0] * 0.003921569f);
		AP_F4(colour.m_Vector)[1] = clamp01((float)mods->panelcolour[damagePartRef].rgb[1] * 0.003921569f);
		AP_F4(colour.m_Vector)[2] = clamp01((float)mods->panelcolour[damagePartRef].rgb[2] * 0.003921569f);
		AP_F4(colour.m_Vector)[3] = 1.0f;
		if (GetColourFromMenuMessage(command, colour)) {
			if (mods == nullptr) {
				return;
			}
			mods->panelcolour[damagePartRef].rgb[2] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[2]) * 255.0f);
			mods->panelcolour[damagePartRef].rgb[0] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[0]) * 255.0f);
			mods->panelcolour[damagePartRef].rgb[1] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[1]) * 255.0f);
			mods->panelversion[damagePartRef] = mods->panelversion[damagePartRef] | 0x80;
		}
		return;
	}

	// selecting a panel to respray
	m_CurPST = panel;
	if (!isdisplaymsg) {
		if (mods == nullptr) {
			return;
		}
		if (panel != PST_BONNET) {
			if ((int)panel < 5) {
				if (panel != PST_NONE) {
					return;
				}
				if (GetPartsAvailability(eVProp_PaintOptionsAvailable, eGOF_Bonnet1) != ePartsAvailability_Available) {
					return;
				}
				m_bColourSaved = false;
				m_PanelColourSaved = -1;
				m_bSaveNoTint = false;
				m_SavedColour.rgb[0] = mods->basetint.rgb[0];
				m_SavedColour.rgb[1] = mods->basetint.rgb[1];
				m_SavedColour.rgb[2] = mods->basetint.rgb[2];
				m_bColourSaved = true;
				menuManager->AddScreen((EMenu)6, (char *)"PS_Colo", true);
				return;
			}
			if ((int)panel > 0x24 || (int)panel < 0x23) {
				return;
			}
		}
		int damagePartRef = -1;
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			damagePartRef = findDamagePart(m_CurPST);
		}
		m_bColourSaved = false;
		m_bSaveNoTint = false;
		m_PanelColourSaved = damagePartRef;
		if (damagePartRef == -1) {
			m_SavedColour.rgb[0] = mods->basetint.rgb[0];
			m_SavedColour.rgb[1] = mods->basetint.rgb[1];
			m_SavedColour.rgb[2] = mods->basetint.rgb[2];
		} else if ((signed char)mods->panelversion[damagePartRef] < 0) {
			m_SavedColour.rgb[0] = mods->panelcolour[damagePartRef].rgb[0];
			m_SavedColour.rgb[1] = mods->panelcolour[damagePartRef].rgb[1];
			m_SavedColour.rgb[2] = mods->panelcolour[damagePartRef].rgb[2];
		} else {
			m_bSaveNoTint = true;
			m_SavedColour.rgb[0] = mods->basetint.rgb[0];
			m_SavedColour.rgb[1] = mods->basetint.rgb[1];
			m_SavedColour.rgb[2] = mods->basetint.rgb[2];
		}
		m_bColourSaved = true;
		menuManager->AddScreen((EMenu)6, (char *)"PS_Colo", true);
		return;
	}

	// display message: grey the option out when the panel cannot be resprayed
	if (mods == nullptr) {
		return;
	}
	if (panel == PST_BONNET) {
		if (IsPanelExistedAndResprayable(eGOF_BonnetRespray, mods)) {
			return;
		}
	} else if ((int)panel < 5) {
		if (panel != PST_NONE) {
			return;
		}
		if (GetPartsAvailability(eVProp_PaintOptionsAvailable, eGOF_Bonnet1) == ePartsAvailability_Available) {
			return;
		}
	} else if (panel == PST_FBUMPER) {
		if (IsPanelExistedAndResprayable(eGOF_FrontBumperRespray, mods)) {
			return;
		}
	} else {
		if (panel != PST_BBUMPER) {
			return;
		}
		if (IsPanelExistedAndResprayable(eGOF_FrontBumper1, mods)) {
			return;
		}
	}
	menuLink->SetState(eMenuState_Disabled);
}

// 0x179ed0 CGameState_VEdit::ProcessCustomBodyCommand
void CGameState_VEdit::ProcessCustomBodyCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 0xb;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(command, "enter")) {
		if (isdisplaymsg) {
			if (IsBodyworkOptionAvailable()) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		if (!IsAnyBodyworkAvailableForThisVehicle(m_SelectedVehicle)) {
			return;
		}
		if (_12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false) <= 0.0f) {
			if (EnterBodykitOrVehicleSelectScreen()) {
				menuManager->AddScreen((EMenu)6, (char *)"Bodywor", true);
				m_nCurrentSelectedKit = -1;
				CAutoPtr_IUserCommand_int_ noSender;
				noSender.m_pPointer = nullptr;
				((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ve_custombody next", noSender);
				CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
				tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
				m_nVariationOnEnter = vehicleType >> 0xc & 0xf;
			}
			return;
		}
		menuManager->AddScreen((EMenu)6, (char *)"Damaged", true);
		return;
	}
	if (matches(command, "std_accepted")) {
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		return;
	}
	if (matches(command, "restore")) {
		ExitBodykitOrVehicleSelectScreen();
		return;
	}
	if (!matches(command, "accept")) {
		// previous / next bodykit
		if (isdisplaymsg) {
			uint variation = atoi(szParameters);
			if (IsThisBodyworkAvailableForThisVehicle(variation, m_SelectedVehicle)) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		bool changed = false;
		if (matches(szParameters, "prev")) {
			int kit = m_nCurrentSelectedKit;
			while (true) {
				m_nCurrentSelectedKit = kit - 1;
				if (kit - 1 < 0) {
					m_nCurrentSelectedKit = 4;
				}
				if (IsThisBodyworkAvailableForThisVehicle(m_nCurrentSelectedKit, m_SelectedVehicle)) {
					break;
				}
				kit = m_nCurrentSelectedKit;
			}
			changed = true;
		} else if (matches(szParameters, "next")) {
			int kit = m_nCurrentSelectedKit;
			while (true) {
				m_nCurrentSelectedKit = kit + 1;
				if (4 < kit + 1) {
					m_nCurrentSelectedKit = 0;
				}
				if (IsThisBodyworkAvailableForThisVehicle(m_nCurrentSelectedKit, m_SelectedVehicle)) {
					break;
				}
				kit = m_nCurrentSelectedKit;
			}
			changed = true;
		}
		if (!changed) {
			return;
		}
		tVehicleModelUID selected = m_SelectedVehicle;
		if (selected != tVehicleModelUID_Invalid && (int)(selected >> 0xc & 0xf) != m_nCurrentSelectedKit) {
			m_SelectVehicleTimer = 1.5f;
			m_SelectedVehicle = (tVehicleModelUID)((m_nCurrentSelectedKit & 0xfu) << 0xc | selected & 0xfff);
		}
		return;
	}

	// accept the chosen bodykit
	if (0.008333334f < m_SelectVehicleTimer) {
		return;
	}
	int variation = atoi(szParameters);
	if (isdisplaymsg) {
		return;
	}
	if (mods == nullptr) {
		return;
	}
	if (m_nVariationOnEnter == variation) {
		menuManager->AddScreen((EMenu)6, (char *)"OnAlrea", true);
		return;
	}
	if (0 < variation) {
		EnterBuyConfirmScreen(eBuyGroup_CustomBody, variation, (EPriceTag)(variation + ePriceTag_LargeNitro));
		return;
	}
	menuManager->AddScreen((EMenu)6, (char *)"StdBody", true);
}

// 0x17a428 CGameState_VEdit::ProcessPerformancePartsCommand
void CGameState_VEdit::ProcessPerformancePartsCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 3;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	// parts that cannot be bought (or are already fitted) disable the menu entry
	auto isUnavailable = [](EPartsAvailability availability) {
		return availability == ePartsAvailability_Error || availability == ePartsAvailability_NotAvailable ||
			availability == ePartsAvailability_FactoryFitted || availability == ePartsAvailability_BeenBought;
	};
	// a tick box is on once the part has been bought
	auto tickBox = [&](eGarageOptionFlags option, eVPropID group) {
		bool bought = GetPartsAvailability(group, option) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
	};
	// buy button: disabled when unavailable, otherwise opens the buy screen
	auto buyButton = [&](eGarageOptionFlags option, EBuyGroup buyGroup, int parts, EPriceTag priceTag) {
		if (isdisplaymsg) {
			if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, option))) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		if (mods != nullptr) {
			EnterBuyConfirmScreen(buyGroup, parts, priceTag);
		}
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			menuManager->AddScreen((EMenu)6, (char *)"Perform", true);
			return;
		}
		if (IsPerformancePartsOptionAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}

	if (matches(command, "sus_")) {
		command = szCommand + 7;
		if (matches(command, "enter")) {
			if (!isdisplaymsg) {
				menuManager->AddScreen((EMenu)6, (char *)"P_Suspe", true);
				return;
			}
			if (!HaveAllSuspensionPartsBeenBoughtOrFactoryFitted()) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
		} else if (matches(command, "tick_springs")) {
			tickBox(eGOF_Bonnet1, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tick_dampers")) {
			tickBox(eGOF_Bonnet2, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tick_rideh")) {
			tickBox(eGOF_Bonnet3, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tick_brakes")) {
			tickBox(eGOF_BulletproofTyres, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "springs")) {
			buyButton(eGOF_Bonnet1, eBuyGroup_TuningParts, 0, ePriceTag_Springs);
		} else if (matches(command, "dampers")) {
			buyButton(eGOF_Bonnet2, eBuyGroup_TuningParts, 3, ePriceTag_Dampers);
		} else if (matches(command, "rideheight")) {
			buyButton(eGOF_Bonnet3, eBuyGroup_TuningParts, 4, ePriceTag_RideHeight);
		} else if (matches(command, "brakes")) {
			buyButton(eGOF_BulletproofTyres, eBuyGroup_TuningParts, 5, ePriceTag_UpratedBrake);
		}
		return;
	}

	if (matches(command, "eng_")) {
		command = szCommand + 7;
		if (matches(command, "enter")) {
			if (!isdisplaymsg) {
				menuManager->AddScreen((EMenu)6, (char *)"P_Engin", true);
				g_bEngStage2Swap = IsGapBetweenEngineStages();
				return;
			}
			if (!HaveAllEnginePartsBeenBoughtOrFactoryFitted()) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
		} else if (matches(command, "t1")) {
			tickBox(eGOF_FrontSpoiler2, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "t2")) {
			tickBox(eGOF_BonnetRespray, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "t3")) {
			tickBox(eGOF_FrontSpoilerRespray, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tnitro")) {
			tickBox(eGOF_PerformanceNitroKit, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "nitro")) {
			if (isdisplaymsg) {
				if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, eGOF_PerformanceNitroKit))) {
					menuLink->SetState(eMenuState_Disabled);
				}
				return;
			}
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 0, ePriceTag_NitroKit);
			}
		} else if (matches(command, "stage")) {
			char stage = szCommand[0xc];
			if (stage == '1') {
				buyButton(eGOF_FrontSpoiler2, eBuyGroup_PhysicalKitPart, 1, ePriceTag_EngineS1);
			} else if (stage == '2') {
				if (!isdisplaymsg) {
					if (mods != nullptr) {
						EnterBuyConfirmScreen(eBuyGroup_PhysicalKitPart, 2, ePriceTag_EngineS2);
					}
					return;
				}
				if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, eGOF_BonnetRespray))) {
					menuLink->SetState(eMenuState_Disabled);
				}
				if (CarDoesNotHaveOption(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2)) {
					return;
				}
				if (ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2)) {
					return;
				}
				menuLink->SetState(eMenuState_Disabled);
			} else if (stage == '3') {
				if (!isdisplaymsg) {
					if (mods != nullptr) {
						EnterBuyConfirmScreen(eBuyGroup_PhysicalKitPart, 3, ePriceTag_EngineS3);
					}
					return;
				}
				if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, eGOF_FrontSpoilerRespray))) {
					menuLink->SetState(eMenuState_Disabled);
				}
				if (!CarDoesNotHaveOption(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2) &&
					!ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2)) {
					menuLink->SetState(eMenuState_Disabled);
					return;
				}
				if (CarDoesNotHaveOption(eVProp_PerformancePartsAvailable, eGOF_BonnetRespray)) {
					return;
				}
				if (ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_BonnetRespray)) {
					return;
				}
				menuLink->SetState(eMenuState_Disabled);
			}
		}
		return;
	}

	if (!matches(command, "nit_")) {
		return;
	}
	command = szCommand + 7;
	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			menuManager->AddScreen((EMenu)6, (char *)"P_Nitro", true);
			return;
		}
		if (!ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_PerformanceNitroKit)) {
			menuLink->SetState(eMenuState_Disabled);
		}
		if (!AllNitroBottlesNotAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	uint bottle;
	if (matches(command, "small")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_NitroShots, 0, ePriceTag_SmallNitro);
			}
			return;
		}
		bottle = 0;
	} else if (matches(command, "med")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_NitroShots, 1, ePriceTag_MediumNitro);
			}
			return;
		}
		bottle = 1;
	} else if (matches(command, "large")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_NitroShots, 2, ePriceTag_LargeNitro);
			}
			return;
		}
		bottle = 2;
	} else {
		return;
	}
	if (CheckNitroBottleAvailabilty(mods, bottle)) {
		return;
	}
	menuLink->SetState(eMenuState_Disabled);
}

// 0x17b148 CGameState_VEdit::ProcessAccessoriesCommand
void CGameState_VEdit::ProcessAccessoriesCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 4;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	// parts that cannot be bought (or are already fitted) disable the menu entry
	auto isUnavailable = [](EPartsAvailability availability) {
		return availability == ePartsAvailability_Error || availability == ePartsAvailability_NotAvailable ||
			availability == ePartsAvailability_FactoryFitted || availability == ePartsAvailability_BeenBought;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)6, (char *)"Accesso", true);
			return;
		}
		if (IsAccessoriesOptionAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "tick_prooftyres")) {
		bool bought = GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_BulletproofTyres) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
		return;
	}
	if (matches(command, "tick_tintedglass")) {
		bool bought = GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet3) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
		return;
	}
	if (matches(command, "tick_proofglass")) {
		bool bought = GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet2) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
		return;
	}
	if (matches(command, "tintedglass")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 3, ePriceTag_TintedGlass);
			}
			return;
		}
		if (isUnavailable(GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet3))) {
			menuLink->SetState(eMenuState_Disabled);
		}
		return;
	}
	if (matches(command, "bulletproofglass")) {
		if (isdisplaymsg) {
			if (isUnavailable(GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet2))) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		if (mods != nullptr) {
			EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 2, ePriceTag_BulletProofGlass);
		}
		return;
	}
	if (matches(command, "bulletprooftyres")) {
		if (isdisplaymsg) {
			if (isUnavailable(GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_BulletproofTyres))) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		if (mods != nullptr) {
			EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 1, ePriceTag_BulletProofTyres);
		}
		return;
	}
}

// 0x17b580 CGameState_VEdit::GetCost
int32 CGameState_VEdit::GetCost(EPriceTag ePart) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 nCost;
	// float fTemp;
  bool bVar1;
  MAreal queryVehicleDamage;
  int nCost;
  
  bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_FreeMods);
  nCost = 0;
  if (!bVar1) {
    bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_ZeroCost);
    nCost = 0;
    if ((!bVar1) && (_12garage_store_bTutorial == false)) {
      if (ePart == ePriceTag_Repair) {
        queryVehicleDamage = ((_12garage_store_piModVehicle.m_pPointer))->QueryVehicleDamage(false);
        nCost = (int)((float)g_nPriceTag[2] * queryVehicleDamage * 100.0f);
        if (nCost < 0x32) {
          nCost = 0x32;
        }
        else if (200 < nCost) {
          nCost = 200;
        }
      }
      else {
        nCost = g_nPriceTag[ePart];
      }
      if (this->m_bModernEra != false) {
        nCost = nCost * 10;
      }
    }
  }
  return nCost;
}

// 0x17b688 CGameState_VEdit::EnterBuyConfirmScreen
void CGameState_VEdit::EnterBuyConfirmScreen(EBuyGroup eGroup, int32 nParts, EPriceTag ePriceTag) {
  char *pcVar1;
  MAreal MVar2;
  
  this->m_ePriceToConfirm = ePriceTag;
  this->m_eBuyGroupToConfirm = eGroup;
  if ((eGroup == eBuyGroup_PhysicalKitPart) && (g_bEngStage2Swap != false)) {
    if (nParts == 3) {
      this->m_nPartsToConfirm = 2;
    }
    else if (nParts == 2) {
      this->m_nPartsToConfirm = 3;
    }
    else {
      this->m_nPartsToConfirm = nParts;
    }
  }
  else {
    this->m_nPartsToConfirm = nParts;
  }
  if (_12garage_store_bTutorial == false) {
    if (((3 < (int)eGroup) && (((int)eGroup < 7 || (eGroup == eBuyGroup_Ammo)))) || (MVar2 = ((_12garage_store_piModVehicle.m_pPointer))->QueryVehicleDamage(false), MVar2 <= 0.0f)) {
      pcVar1 = (char *)"BuyConf";
    }
    else {
      this->m_ePriceToConfirm = ePriceTag_None;
      this->m_nPartsToConfirm = -1;
      this->m_eBuyGroupToConfirm = eBuyGroup_None;
      pcVar1 = (char *)"Damaged";
    }
    ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->AddScreen((EMenu)(6), pcVar1, 1);
  }
  else {
    this->m_bModernEra = false;
  }
  return;
}

// 0x17b7a8 CGameState_VEdit::ProcessBuyCommand
void CGameState_VEdit::ProcessBuyCommand(char *szCommand, char *szParameters) {
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (!matches(szCommand, "buy_yes")) {
		if (!matches(szCommand, "buy_no") && !matches(szCommand, "buy_continue")) {
			if (matches(szCommand, "buy_refuse")) {
				m_eBuyGroupToConfirm = eBuyGroup_None;
				m_nPartsToConfirm = -1;
			} else if (matches(szCommand, "buy_price")) {
				((CGameMenuLink *)_7hamster_g_aSingletons[0x51])->SetValue(GetCost(m_ePriceToConfirm));
			}
			return;
		}
		if (_12garage_store_bTutorial && m_eBuyGroupToConfirm == eBuyGroup_Respray) {
			ProcessTutorialCommand((char *)"ve_tut_speech7", szParameters, eBuyGroup_None);
		}
		m_eBuyGroupToConfirm = eBuyGroup_None;
		m_nPartsToConfirm = -1;
		menuManager->DropBack((EMenu)6, true);
		return;
	}

	// the purchase was confirmed
	if (_12garage_store_bTutorial) {
		const char *tutorialCommand = nullptr;
		switch (m_eBuyGroupToConfirm) {
		case eBuyGroup_PhysicalKitPart:
			tutorialCommand = "ve_tut_speech7";
			break;
		case eBuyGroup_SpecialParts:
			tutorialCommand = "ve_tut_speech5";
			break;
		case eBuyGroup_Repair:
			tutorialCommand = "ve_tut_speech2";
			break;
		case eBuyGroup_MaskId:
			tutorialCommand = "ve_tut_speech3";
			break;
		case eBuyGroup_Respray:
			ProcessTutorialCommand((char *)"ve_tut_speech6", szParameters, eBuyGroup_None);
			break;
		default:
			break;
		}
		if (tutorialCommand != nullptr) {
			ProcessTutorialCommand((char *)tutorialCommand, szParameters, eBuyGroup_None);
		}
	}
	int remainingMoney = profile->m_current.sGameSettings.iMoney - GetCost(m_ePriceToConfirm);
	if (remainingMoney < 0) {
		menuManager->DropBack((EMenu)6, true);
		menuManager->AddScreen((EMenu)6, (char *)"NotEnou", true);
		return;
	}
	profile->SetMoney(remainingMoney);
	m_cSound.Trigger(0, 5, 1.0f, 1.0f);

	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	switch (m_eBuyGroupToConfirm) {
	case eBuyGroup_PhysicalKitPart:
		if (customCar != nullptr) {
			customCar->KitParts = customCar->KitParts | 1 << (m_nPartsToConfirm & 0x1f);
			m_bModsChanged = true;
		}
		break;
	case eBuyGroup_TuningParts:
		if (customCar != nullptr) {
			customCar->KitParts = customCar->KitParts | 1 << ((m_nPartsToConfirm + 6) & 0x1f);
			m_bModsChanged = true;
		}
		break;
	case eBuyGroup_SpecialParts:
		if (customCar != nullptr) {
			customCar->KitParts = customCar->KitParts | 1 << ((m_nPartsToConfirm + 0xc) & 0x1f);
			m_bModsChanged = true;
		}
		break;
	case eBuyGroup_NitroShots: {
		float nitroShot = 0.0f;
		if (m_nPartsToConfirm == 1) {
			nitroShot = 20.0f;
		} else if (m_nPartsToConfirm == 0) {
			nitroShot = 10.0f;
		} else if (m_nPartsToConfirm == 2) {
			nitroShot = 40.0f;
		}
		if (customCar != nullptr) {
			float nitroScale = 1.0f;
			if (profile->IsCheatActive(eCheat_DoubleNitro)) {
				nitroScale = 2.0f;
				nitroShot = nitroShot * 2.0f;
			} else {
				nitroShot = nitroShot * 1.0f;
			}
			float nitro = customCar->nitro + nitroShot;
			float nitroMax = nitroScale * 40.0f;
			customCar->nitro = nitroMax < nitro ? nitroMax : nitro;
		}
		break;
	}
	case eBuyGroup_Repair:
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			_12garage_store_piModVehicle.m_pPointer->ResetDamage();
			sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
			msg.msgid = eMsgRefreshTintFromCustomData;
			_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
			UpdateDisplayVehicleTransform();
			_12garage_store_piModVehicle.m_pPointer->SaveCreationData(profile->m_vedit.sGarage.vehicles[(int)_12garage_store_MVgarageslot].damage_state, 0x80, 1);
			MAreal heading = veditGarage__GetGarageDisplayHeading(m_Garage);
			MAv4 position = veditGarage__GetGarageDisplayPosition(m_Garage);
			SpawnDisplayVehicle(m_SelectedVehicle, position, heading * 0.017453294f);
		}
		break;
	case eBuyGroup_MaskId:
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicle_int_ vehicle;
			vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetVehicleFelonyLevel(vehicle, 0.0f, (AIFelonySystemPatrolCarTypeEnum)0);
			profile->m_vedit.sGarage.vehicles[(int)_12garage_store_MVgarageslot].felony = 0.0f;
		}
		break;
	case eBuyGroup_Respray:
		if (customCar != nullptr) {
			if (m_CurPST == PST_NONE) {
				m_bColourSaved = false;
				m_PanelColourSaved = -1;
				m_bSaveNoTint = false;
				m_SavedColour.rgb[0] = customCar->basetint.rgb[0];
				m_SavedColour.rgb[1] = customCar->basetint.rgb[1];
				m_SavedColour.rgb[2] = customCar->basetint.rgb[2];
				m_bColourSaved = true;
			} else {
				// find the damage part of the panel being edited
				int damagePartRef = -1;
				if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
					CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
					SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
					SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
					SNewVehicleHierarchyPart *end = part + part->m_nskip;
					while (part < end) {
						if (part->m_eType == 1 && part->m_eSubType == (uint)m_CurPST) {
							damagePartRef = part->m_DamagePartRef;
							break;
						}
						uint skip = 1;
						if ((part->m_ChildTypes & 1) == 0) {
							skip = part->m_nskip;
						}
						part = part + skip;
					}
				}
				if (damagePartRef != -1) {
					m_bColourSaved = false;
					m_bSaveNoTint = false;
					m_PanelColourSaved = damagePartRef;
					if ((signed char)customCar->panelversion[damagePartRef] < 0) {
						m_SavedColour.rgb[0] = customCar->panelcolour[damagePartRef].rgb[0];
						m_SavedColour.rgb[1] = customCar->panelcolour[damagePartRef].rgb[1];
						m_SavedColour.rgb[2] = customCar->panelcolour[damagePartRef].rgb[2];
					} else {
						m_bSaveNoTint = true;
						m_SavedColour.rgb[0] = customCar->basetint.rgb[0];
						m_SavedColour.rgb[1] = customCar->basetint.rgb[1];
						m_SavedColour.rgb[2] = customCar->basetint.rgb[2];
					}
					m_bColourSaved = true;
				}
			}
			if (!_12garage_store_bTutorial) {
				menuManager->DropBack((EMenu)6, true);
			}
			if (m_bCustomColourMode) {
				if (!_12garage_store_bTutorial) {
					menuManager->DropBack((EMenu)6, true);
				}
				m_bCustomColourMode = false;
			}
		}
		break;
	case eBuyGroup_CustomBody:
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		if (m_bEntryVehicleSelected) {
			m_EntryVehicleType = m_SelectedVehicle;
		}
		return;
	case eBuyGroup_Ammo: {
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
		CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour = player->GetDriverBehaviour();
		CAutoPtr_CCharacterWeapons_int_ gunBelt = driverBehaviour.m_pPointer->GetGunBelt();
		EWeapons weaponType = ConvertEAmmoToEWeapons((EAmmo)m_nPartsToConfirm);
		CAutoPtr_IWeapon_int_ weapon = gunBelt.m_pPointer->FindSpecificWeapon(weaponType);
		weapon.m_pPointer->AddClip(1);
		break;
	}
	default:
		break;
	}
	if (_12garage_store_bTutorial) {
		return;
	}
	menuManager->DropBack((EMenu)6, true);
}

// 0x17c148 CGameState_VEdit::ProcessAmmoCommand
void CGameState_VEdit::ProcessAmmoCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	char *command = szCommand + 5;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)6, (char *)"BuyAmmo", true);
			return;
		}
		if (!IsAnyWeaponCarriedAtAll()) {
			menuLink->SetState(eMenuState_Disabled);
		}
		return;
	}

	static const struct {
		const char *valueCommand;
		const char *buyCommand;
		EAmmo ammo;
		EPriceTag priceTag;
	} ammoTypes[] = {
		{"val_magnum", "magnum", eAmmo_Magnum, ePriceTag_Magnum},
		{"val_ar10", "ar10", eAmmo_AR10, ePriceTag_AR10},
		{"val_service9", "service9", eAmmo_Service9, ePriceTag_Service9},
		{"val_shotgun", "shotgun", eAmmo_Shotgun, ePriceTag_Shotgun},
		{"val_grenade", "grenade", eAmmo_Grenade, ePriceTag_Grenade},
		{"val_deserteagle", "deserteagle", eAmmo_DesertEagle, ePriceTag_DesertEagle},
		{"val_p90", "p90", eAmmo_P90, ePriceTag_P90},
		{"val_mp7", "mp7", eAmmo_MP7, ePriceTag_MP7},
		{"val_styeraug", "styeraug", eAmmo_StyerAug, ePriceTag_StyerAug},
		{"val_nowshotgun", "nowshotgun", eAmmo_NowShotgun, ePriceTag_NowShotgun},
		{"val_rpgs", "rpgs", eAmmo_RPGs, ePriceTag_RPGs},
		{"val_minigunmagazine", "minigunmagazine", eAmmo_MiniGunMagazine, ePriceTag_MiniGunMagazine},
	};
	// magazine size shown in the menu
	for (const auto &entry : ammoTypes) {
		if (matches(command, entry.valueCommand)) {
			menuLink->SetValue(GetAmmoShotsPerMagazine(entry.ammo));
			return;
		}
	}
	// buying ammo, or greying the entry out when the weapon is not carried
	for (const auto &entry : ammoTypes) {
		if (matches(command, entry.buyCommand)) {
			if (!isdisplaymsg) {
				AddScreenAccordingAmmoAvailability(entry.ammo, entry.priceTag);
				return;
			}
			if (!IsWeaponCarried(entry.ammo)) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
	}
}

// 0x17cb10 CGameState_VEdit::ProcessTutorialCommand
void CGameState_VEdit::ProcessTutorialCommand(char *szCommand, char *szParameters, EBuyGroup _eBuyGroup) {
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	IMenuGUI *menuGui = menuManager->GetGUIPointer((EMenu)6).m_pPointer;

	if (strncmp(szCommand, "ve_tut_begin_timer", 0x12) == 0) {
		m_nTutorialStartDelay = 0x1e;
		if (!m_bTutorialRunthroughEnded) {
			m_fStartTime = menuGui->GetFrameTime();
		}
		return;
	}
	if (strncmp(szCommand, "ve_tut_fake_damage", 0x12) == 0) {
		menuLink->SetFloatValue(10.0f);
		return;
	}
	if (strncmp(szCommand, "ve_tut_timer_", 0xd) == 0) {
		int start = atoi(szCommand + 0xd);
		int duration = atoi(szParameters);
		float elapsed = menuGui->GetFrameTime() - m_fStartTime;
		if ((float)start < elapsed && elapsed < (float)(int)((uint)duration + (uint)start)) {
			menuLink->SetState(eMenuState_On);
			m_bTutorialRunthroughEnded = true;
			return;
		}
		menuLink->SetState(eMenuState_Off);
		return;
	}
	if (strncmp(szCommand, "ve_tut_first_button_", 0x14) == 0) {
		int start = atoi(szCommand + 0x14);
		float elapsed = menuGui->GetFrameTime() - m_fStartTime;
		if (!(elapsed < (float)start)) {
			if (!m_bDurationOver) {
				menuManager->EnableInput(true);
				menuLink->SetState(eMenuState_On);
				m_bDurationOver = true;
			}
			return;
		}
		if (m_bDurationOver) {
			return;
		}
		menuManager->EnableInput(false);
		menuLink->SetState(eMenuState_Off);
		return;
	}
	if (strncmp(szCommand, "ve_tut_replay", 0xd) == 0) {
		menuManager->ResetScreen((EMenu)6);
		m_bTutorialRunthroughEnded = false;
		m_bDurationOver = false;
		ProcessTutorialCommand((char *)"ve_tut_begin_timer", szParameters, eBuyGroup_None);
		return;
	}

	// the PS2 builds the playlist entry in a stack temporary (type word cleared, file name copied) and copies it in
	auto setSpeechEntry = [this](const char *speech) {
		SPlayListEntry entry;
		memset(&entry, 0, sizeof(entry));
		entry.eType = EEntryType_Game;
		strcpy(entry.sData.sGameTrack.szFilename, speech);
		m_entry[0] = entry;
	};
	auto startPlayList = [this]() {
		m_playList.nCurrent = 0;
		m_playList.nEntries = 1;
		m_playList.pEntries = m_entry;
		m_playList.GeneratePlayOrder(false);
		m_playList.playOrder[m_playList.nEntries] = 0xff;
		CGameMusicManager *musicManager = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
		musicManager->SetPlayList(_12garage_store_bTutorial ? EPlayList_VEditTut : EPlayList_VEditMusic, &m_playList);
		musicManager = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
		musicManager->Activate(_12garage_store_bTutorial ? EPlayList_VEditTut : EPlayList_VEditMusic, 1);
	};
	auto subtitlesOn = []() {
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		return (profile->m_current.sGameplay.flags >> 6 & 1) != 0;
	};

	if (strncmp(szCommand, "ve_tut_invalidchoice_", 0x15) != 0) {
		if (strncmp(szCommand, "ve_tut_speech", 0xd) != 0) {
			return;
		}
		uint speechIndex = (uint)atoi(szCommand + 0xd);
		m_nCurSpeechIndex = (int)speechIndex;
		if (speechIndex >= 0xe) {
			return;
		}
		if (speechIndex == 0) {
			// PS2 reads m_szSpeech[-1] (= m_nCurSpeechIndex, just set to 0) and strcpy faults on that null pointer
			return;
		}
		setSpeechEntry(m_szSpeech[speechIndex - 1]);
		startPlayList();
		if (!subtitlesOn()) {
			return;
		}
		strcpy(m_cSubtitleText, "MUSIC\\01_2_TUT_0");
		strcat(m_cSubtitleText, szCommand + 0xd);
		((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Activate(m_cSubtitleText);
		return;
	}

	// nagging when the wrong choice is made, cycling through three samples
	CInGameSubtitles *subtitles = (CInGameSubtitles *)_7hamster_g_aSingletons[0x82];
	if (strncmp(szCommand + 0x15, "a", 1) == 0) {
		setSpeechEntry(m_szSpeech[m_nNegativeSpeechCycle + 8]);
		if (subtitlesOn()) {
			if (m_nNegativeSpeechCycle == 1) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_01B");
			} else if (m_nNegativeSpeechCycle == 0) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_01A");
			} else if (m_nNegativeSpeechCycle == 2) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_01C");
			}
		}
	} else {
		setSpeechEntry(m_szSpeech[m_nNegativeSpeechCycle + 0xb]);
		if (subtitlesOn()) {
			if (m_nNegativeSpeechCycle == 1) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_02B");
			} else if (m_nNegativeSpeechCycle == 0) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_02A");
			} else if (m_nNegativeSpeechCycle == 2) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_02C");
			}
		}
	}
	m_nNegativeSpeechCycle = m_nNegativeSpeechCycle + 1;
	if (m_nNegativeSpeechCycle >= 3) {
		m_nNegativeSpeechCycle = 0;
	}
	startPlayList();
}

// 0x17d1f0 CGameState_VEdit::ProcessTeleportCommand
void CGameState_VEdit::ProcessTeleportCommand(char *szCommand, char *szParameters, bool isdisplaymsg) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	char *command = szCommand + 4;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)6, (char *)"Telepor", true);
			return;
		}
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_Teleport)) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "safehouse")) {
		if (isdisplaymsg) {
			if (veditGarage__IsGarageOptionEnabled(eGarageOptions_Safehouse)) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageSafehouse;
	} else if (matches(command, "hunts")) {
		if (isdisplaymsg) {
			if (m_Garage == eGarageHuntsPoint) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageHuntsPoint;
	} else if (matches(command, "jersey")) {
		if (isdisplaymsg) {
			if (m_Garage == eGarageJersey) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageJersey;
	} else if (matches(command, "laguardia")) {
		if (isdisplaymsg) {
			if (m_Garage == eGarageLaGuardia) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageLaGuardia;
	} else {
		return;
	}

	// leave the garage to teleport
	m_showMenus = false;
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->DeActivateMenu((EMenu)6);
	StartExitSequence();
	SaveWeaponAmmo();
	((CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe])->RequestAutoSave(EAutoSaveType_All);
	GetParentStateHandler()->GoToPreviouslySetState();
}

// 0x17d528 CGameState_VEdit::HandleNoControllerDetection
void CGameState_VEdit::HandleNoControllerDetection() {
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	if (!m_bNoController && ((CGamepad *)_7hamster_g_aSingletons[0x20])->IsPressed(GAMEPAD1, BUTTON_NOCONTROLLER) && !menuManager->IsScreenDeactivating()) {
		m_bNoController = true;
		menuManager->AddScreen((EMenu)6, (char *)"NoContr", true);
		((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Pause();
		((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->Pause();
		((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Pause();
	}
}

// 0x17d5e8 CGameState_VEdit::ProcessNoControllerCommand
void CGameState_VEdit::ProcessNoControllerCommand(char *szCommand, char *szParameters) {
	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	menuManager->EnableInput(true);
	if (matches(szCommand, "ve_ctrl_insert")) {
		m_bNoController = false;
		menuManager->DropBack((EMenu)6, true);
		((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->UnPause();
		((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->UnPause();
		((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->UnPause();
		return;
	}
	if (!matches(szCommand, "stat_territory")) {
		return;
	}
	int territory = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetTerritory();
	if (territory == 1) {
		menuLink->SetState(eMenuState_Off);
	} else if (territory < 2) {
		menuLink->SetState(eMenuState_On);
	} else if (territory < 4) {
		menuLink->SetState(eMenuState_Disabled);
	} else {
		menuLink->SetState(eMenuState_On);
	}
}

// 0x17d7a8 CGameState_VEdit::IsAnyCarStoredinThisCategory
bool CGameState_VEdit::IsAnyCarStoredinThisCategory(Type_info eCat) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// int garageID;
	// tVSCTEntry *pVSCT;
  tVSCTEntry *pVSCT;
  tVehicleModelUID *ptVar2;
  uint uVar3;
  
  uVar3 = 1;
  ptVar2 = ((tVehicleModelUID *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_vedit.sGarage.vehicles[1].make_ID);
  while (((*ptVar2 == tVehicleModelUID_Invalid || (pVSCT = ((CVSCTManager *)(_7hamster_g_aSingletons[ESingletonType_VSCTManager]))->GetVSCTEntry(*ptVar2), pVSCT == nullptr)) || (eCat != pVSCT->vehicleGroup))) {
    uVar3 = uVar3 + 1;
    ptVar2 = ptVar2 + 0x42;
    if (0x7f < uVar3) {
      return false;
    }
  }
  return true;
}

// 0x17d848 CGameState_VEdit::EnterBodykitOrVehicleSelectScreen
bool CGameState_VEdit::EnterBodykitOrVehicleSelectScreen() {
  cVehicleProperties *pcVar1;
  bool bVar2;
  sCustomCar *psVar3;
  
  bVar2 = false;
  if (this->m_SelectVehicleTimer <= 0.008333334f) {
    this->m_bSavedEntryVehicleSelectedOnEnter = this->m_bEntryVehicleSelected;
    this->m_SavedSelectedVehicleOnEnter = this->m_SelectedVehicle;
    pcVar1 = _12garage_store_pModBaseVO3;
    this->m_SavedSelectedSlotOnEnter = _12garage_store_MVgarageslot;
    this->m_SavedModKitPartsOnEnter = 0;
    if (pcVar1 != nullptr) {
      if (_12garage_store_piModVehicle.m_pPointer == nullptr) {
        return true;
      }
      psVar3 = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData();
      if (psVar3 != nullptr) {
        psVar3 = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData();
        this->m_SavedModKitPartsOnEnter = psVar3->KitParts;
      }
    }
    bVar2 = true;
  }
  return bVar2;
}

// 0x17d908 CGameState_VEdit::HaveAllSuspensionPartsBeenBoughtOrFactoryFitted
bool CGameState_VEdit::HaveAllSuspensionPartsBeenBoughtOrFactoryFitted() {
  EPartsAvailability EVar1;
  
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet1);
  if (((EVar1 != ePartsAvailability_BeenBought) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet1), EVar1 != ePartsAvailability_FactoryFitted)) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet1), EVar1 != ePartsAvailability_NotAvailable)) {
    return false;
  }
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet2);
  if (((EVar1 != ePartsAvailability_BeenBought) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet2), EVar1 != ePartsAvailability_FactoryFitted)) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet2), EVar1 != ePartsAvailability_NotAvailable)) {
    return false;
  }
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet3);
  if (((EVar1 != ePartsAvailability_BeenBought) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet3), EVar1 != ePartsAvailability_FactoryFitted)) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_Bonnet3), EVar1 != ePartsAvailability_NotAvailable)) {
    return false;
  }
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_BulletproofTyres);
  if (((EVar1 == ePartsAvailability_BeenBought) || (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_BulletproofTyres), EVar1 == ePartsAvailability_FactoryFitted)) || (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_BulletproofTyres), EVar1 == ePartsAvailability_NotAvailable)) {
    return true;
  }
  return false;
}

// 0x17da10 CGameState_VEdit::HaveAllEnginePartsBeenBoughtOrFactoryFitted
bool CGameState_VEdit::HaveAllEnginePartsBeenBoughtOrFactoryFitted() {
  EPartsAvailability EVar1;
  
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_PerformanceNitroKit);
  if (((EVar1 != ePartsAvailability_BeenBought) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_PerformanceNitroKit), EVar1 != ePartsAvailability_FactoryFitted)) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_PerformanceNitroKit), EVar1 != ePartsAvailability_NotAvailable)) {
    return false;
  }
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontSpoiler2);
  if (((EVar1 != ePartsAvailability_BeenBought) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontSpoiler2), EVar1 != ePartsAvailability_FactoryFitted)) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontSpoiler2), EVar1 != ePartsAvailability_NotAvailable)) {
    return false;
  }
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_BonnetRespray);
  if (((EVar1 != ePartsAvailability_BeenBought) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_BonnetRespray), EVar1 != ePartsAvailability_FactoryFitted)) && (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_BonnetRespray), EVar1 != ePartsAvailability_NotAvailable)) {
    return false;
  }
  EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontSpoilerRespray);
  if (((EVar1 == ePartsAvailability_BeenBought) || (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontSpoilerRespray), EVar1 == ePartsAvailability_FactoryFitted)) || (EVar1 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontSpoilerRespray), EVar1 == ePartsAvailability_NotAvailable)) {
    return true;
  }
  return false;
}

// 0x17db18 CGameState_VEdit::IsPanelExistedAndResprayable
bool CGameState_VEdit::IsPanelExistedAndResprayable(eGarageOptionFlags eOption, struct sCustomCar *pMods) {
	if (GetPartsAvailability(eVProp_PaintOptionsAvailable, eOption) == ePartsAvailability_NotAvailable) {
		return false;
	}
	// find the damage part of the panel being edited
	int damagePartRef = -1;
	if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
		SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
		SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
		SNewVehicleHierarchyPart *end = part + part->m_nskip;
		while (part < end) {
			if (part->m_eType == 1 && part->m_eSubType == (uint)m_CurPST) {
				damagePartRef = part->m_DamagePartRef;
				break;
			}
			uint skip = 1;
			if ((part->m_ChildTypes & 1) == 0) {
				skip = part->m_nskip;
			}
			part = part + skip;
		}
	}
	if (damagePartRef == -1 || pMods == nullptr) {
		return false;
	}
	m_bColourSaved = false;
	m_bSaveNoTint = false;
	m_PanelColourSaved = damagePartRef;
	if ((signed char)pMods->panelversion[damagePartRef] < 0) {
		m_SavedColour.rgb[0] = pMods->panelcolour[damagePartRef].rgb[0];
		m_SavedColour.rgb[1] = pMods->panelcolour[damagePartRef].rgb[1];
		m_SavedColour.rgb[2] = pMods->panelcolour[damagePartRef].rgb[2];
	} else {
		m_bSaveNoTint = true;
		m_SavedColour.rgb[0] = pMods->basetint.rgb[0];
		m_SavedColour.rgb[1] = pMods->basetint.rgb[1];
		m_SavedColour.rgb[2] = pMods->basetint.rgb[2];
	}
	m_bColourSaved = true;
	return true;
}

// 0x17dcc8 CGameState_VEdit::IsWeaponCarried
bool CGameState_VEdit::IsWeaponCarried(EAmmo eAmmo) {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons eWeapon;
	// struct IPlayer *piPlayer;
	// EAmmo eAmmo;
  bool bVar1;
  IPlayer *piPlayer;
  CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour;
  CAutoPtr_CCharacterWeapons_int_ this_00;
  CAutoPtr_IWeapon_int_ findSpecificWeapon;
  EWeapons eWeaponType;
  
  switch(eAmmo) {
  case eAmmo_Magnum:
    eWeaponType = eWeapon70_Magnum;
    break;
  case eAmmo_AR10:
    eWeaponType = eWeapon70_AR10;
    break;
  case eAmmo_Service9:
    eWeaponType = eWeapon70_Uzi;
    break;
  case eAmmo_Shotgun:
    eWeaponType = eWeapon70_Shotgun;
    break;
  case eAmmo_Grenade:
    eWeaponType = eWeapon70_GrenadeLauncher;
    break;
  case eAmmo_DesertEagle:
    eWeaponType = eWeapon00_DesertEagle;
    break;
  case eAmmo_P90:
    eWeaponType = eWeapon00_P90;
    break;
  case eAmmo_MP7:
    eWeaponType = eWeapon00_MP7;
    break;
  case eAmmo_StyerAug:
    eWeaponType = eWeapon00_Styer;
    break;
  case eAmmo_NowShotgun:
    eWeaponType = eWeapon00_Bullpup;
    break;
  case eAmmo_RPGs:
    eWeaponType = eWeapon00_HK69;
    break;
  case eAmmo_MiniGunMagazine:
    eWeaponType = eWeapon00_MiniGun;
    break;
  default:
    eWeaponType = eWeapon_Invalid;
  }
  if (eWeaponType == eWeapon_Invalid) {
    bVar1 = false;
  }
  else {
    piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayer(EPlayer1);
    driverBehaviour = (piPlayer)->GetDriverBehaviour();
    this_00 = ((driverBehaviour.m_pPointer))->GetGunBelt();
    findSpecificWeapon = ((CCharacterWeapons *)(this_00.m_pPointer))->FindSpecificWeapon(eWeaponType);
    bVar1 = findSpecificWeapon.m_pPointer != nullptr;
  }
  return bVar1;
}

// 0x17ddc8 CGameState_VEdit::IsAnyWeaponCarriedAtAll
bool CGameState_VEdit::IsAnyWeaponCarriedAtAll() {
  bool bVar1;
  bool bVar2;
  
  if (this->m_bModernEra == false) {
    bVar1 = this->IsWeaponCarried(eAmmo_Magnum);
    bVar2 = true;
    if (!bVar1) {
      bVar1 = this->IsWeaponCarried(eAmmo_AR10);
      bVar2 = true;
      if (!bVar1) {
        bVar1 = this->IsWeaponCarried(eAmmo_Service9);
        bVar2 = true;
        if (!bVar1) {
          bVar1 = this->IsWeaponCarried(eAmmo_Shotgun);
          if (bVar1) {
            bVar2 = true;
          }
          else {
            bVar1 = this->IsWeaponCarried(eAmmo_Grenade);
            bVar2 = true;
            if (!bVar1) {
              bVar2 = false;
            }
          }
        }
      }
    }
  }
  else {
    bVar1 = this->IsWeaponCarried(eAmmo_DesertEagle);
    bVar2 = true;
    if (!bVar1) {
      bVar1 = this->IsWeaponCarried(eAmmo_P90);
      bVar2 = true;
      if (!bVar1) {
        bVar1 = this->IsWeaponCarried(eAmmo_MP7);
        bVar2 = true;
        if (!bVar1) {
          bVar1 = this->IsWeaponCarried(eAmmo_StyerAug);
          bVar2 = true;
          if (!bVar1) {
            bVar1 = this->IsWeaponCarried(eAmmo_NowShotgun);
            bVar2 = true;
            if (!bVar1) {
              bVar1 = this->IsWeaponCarried(eAmmo_RPGs);
              bVar2 = true;
              if (!bVar1) {
                bVar1 = this->IsWeaponCarried(eAmmo_MiniGunMagazine);
                bVar2 = false;
                if (bVar1) {
                  bVar2 = true;
                }
              }
            }
          }
        }
      }
    }
  }
  return bVar2;
}

// 0x17def0 CGameState_VEdit::AddScreenAccordingAmmoAvailability
void CGameState_VEdit::AddScreenAccordingAmmoAvailability(EAmmo eAmmo, EPriceTag ePriceTag) {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons eWeapon;
	// struct IPlayer *piPlayer;
	// struct CAutoPtr_IWeapon_int_ w;
	// EAmmo eAmmo;
  IPlayer *piPlayer;
  CAutoPtr_IPlayerDriverBehaviour_int_ CVar2;
  CAutoPtr_CCharacterWeapons_int_ this_00;
  CAutoPtr_IWeapon_int_ CVar3;
  uint32 uVar4;
  uint32 uVar5;
  uint32 uVar6;
  EWeapons eWeaponType;
  
  switch(eAmmo) {
  case eAmmo_Magnum:
    eWeaponType = eWeapon70_Magnum;
    break;
  case eAmmo_AR10:
    eWeaponType = eWeapon70_AR10;
    break;
  case eAmmo_Service9:
    eWeaponType = eWeapon70_Uzi;
    break;
  case eAmmo_Shotgun:
    eWeaponType = eWeapon70_Shotgun;
    break;
  case eAmmo_Grenade:
    eWeaponType = eWeapon70_GrenadeLauncher;
    break;
  case eAmmo_DesertEagle:
    eWeaponType = eWeapon00_DesertEagle;
    break;
  case eAmmo_P90:
    eWeaponType = eWeapon00_P90;
    break;
  case eAmmo_MP7:
    eWeaponType = eWeapon00_MP7;
    break;
  case eAmmo_StyerAug:
    eWeaponType = eWeapon00_Styer;
    break;
  case eAmmo_NowShotgun:
    eWeaponType = eWeapon00_Bullpup;
    break;
  case eAmmo_RPGs:
    eWeaponType = eWeapon00_HK69;
    break;
  case eAmmo_MiniGunMagazine:
    eWeaponType = eWeapon00_MiniGun;
    break;
  default:
    eWeaponType = eWeapon_Invalid;
  }
  piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
  CVar2 = (piPlayer)->GetDriverBehaviour()
  ;
  this_00 = ((CVar2.m_pPointer))->GetGunBelt();
  CVar3 = ((CCharacterWeapons *)(this_00.m_pPointer))->CCharacterWeapons::FindSpecificWeapon(eWeaponType);
  uVar4 = ((CVar3.m_pPointer))->totalAmmo();
  uVar5 = ((CVar3.m_pPointer))->GetClipSize();
  uVar6 = ((CVar3.m_pPointer))->GetMaxAmmoCarryable();
  if (uVar6 < uVar4 + uVar5) {
    ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->AddScreen((EMenu)(6), (char *)"MaxAmmo", 1);
  }
  else {
    this->EnterBuyConfirmScreen(eBuyGroup_Ammo, eAmmo, ePriceTag);
  }
  return;
}

// 0x17e0a8 CGameState_VEdit::GetAmmoShotsPerMagazine
int32 CGameState_VEdit::GetAmmoShotsPerMagazine(EAmmo eAmmo) {
	// locals in the PS2 build (incl. inlined callees):
	// EWeapons eWeapon;
	// struct IPlayer *piPlayer;
	// struct CAutoPtr_IWeapon_int_ w;
	// EAmmo eAmmo;
  IPlayer *piPlayer;
  CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour;
  CAutoPtr_CCharacterWeapons_int_ this_00;
  CAutoPtr_IWeapon_int_ findSpecificWeapon;
  uint32 uVar4;
  EWeapons eWeaponType;
  
  switch(eAmmo) {
  case eAmmo_Magnum:
    eWeaponType = eWeapon70_Magnum;
    break;
  case eAmmo_AR10:
    eWeaponType = eWeapon70_AR10;
    break;
  case eAmmo_Service9:
    eWeaponType = eWeapon70_Uzi;
    break;
  case eAmmo_Shotgun:
    eWeaponType = eWeapon70_Shotgun;
    break;
  case eAmmo_Grenade:
    eWeaponType = eWeapon70_GrenadeLauncher;
    break;
  case eAmmo_DesertEagle:
    eWeaponType = eWeapon00_DesertEagle;
    break;
  case eAmmo_P90:
    eWeaponType = eWeapon00_P90;
    break;
  case eAmmo_MP7:
    eWeaponType = eWeapon00_MP7;
    break;
  case eAmmo_StyerAug:
    eWeaponType = eWeapon00_Styer;
    break;
  case eAmmo_NowShotgun:
    eWeaponType = eWeapon00_Bullpup;
    break;
  case eAmmo_RPGs:
    eWeaponType = eWeapon00_HK69;
    break;
  case eAmmo_MiniGunMagazine:
    eWeaponType = eWeapon00_MiniGun;
    break;
  default:
    eWeaponType = eWeapon_Invalid;
  }
  if (eWeaponType == eWeapon_Invalid) {
    uVar4 = 0;
  }
  else {
    piPlayer = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayer(EPlayer1);
    driverBehaviour = (piPlayer)->GetDriverBehaviour();
    this_00 = ((driverBehaviour.m_pPointer))->GetGunBelt();
    findSpecificWeapon = ((CCharacterWeapons *)(this_00.m_pPointer))->FindSpecificWeapon(eWeaponType);
    uVar4 = ((findSpecificWeapon.m_pPointer))->GetClipSize();
  }
  return uVar4;
}

// 0x17e1b8 CGameState_VEdit::SaveWeaponAmmo
void CGameState_VEdit::SaveWeaponAmmo() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IPlayerDriverBehaviour_int_ pDB;
	// struct CAutoPtr_CCharacterWeapons_int_ gb;
	// int i;
	// struct CAutoPtr_IWeapon_int_ pW;
  void *this_00;
  IPlayer *pIVar1;
  CAutoPtr_IPlayerDriverBehaviour_int_ CVar2;
  CAutoPtr_CCharacterWeapons_int_ gb;
  CAutoPtr_IWeapon_int_ CVar3;
  uint32 ammo;
  EWeapons eWeaponType;
  
  this_00 = _7hamster_g_aSingletons[0xa1];
  eWeaponType = eWeapon70_Revolver;
  pIVar1 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
  CVar2 = (pIVar1)->GetDriverBehaviour()
  ;
  gb = ((CVar2.m_pPointer))->GetGunBelt();
  do {
    CVar3 = ((CCharacterWeapons *)(gb.m_pPointer))->CCharacterWeapons::FindSpecificWeapon(eWeaponType);
    if (CVar3.m_pPointer != (IWeapon *)0x0) {
      ((CProfileSettings *)(this_00))->CProfileSettings::UnlockWeapon(eWeaponType, true);
      ammo = ((CVar3.m_pPointer))->totalAmmo();
      ((CProfileSettings *)(this_00))->CProfileSettings::SetWeaponAmmo(eWeaponType, ammo);
    }
    eWeaponType = (EWeapons)(eWeaponType + eWeapon70_Glock);
  } while (eWeaponType < eWeapon70_Grenade);
  return;
}

// 0x17e298 CGameState_VEdit::CheckNitroBottleAvailabilty
bool CGameState_VEdit::CheckNitroBottleAvailabilty(struct sCustomCar *pMods, uint nIndex) {
  float fVar1;
  bool bVar2;
  EPartsAvailability EVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  
  if (pMods == nullptr) {
    return false;
  }
  if ((pMods->KitParts >> 0xc & 1) == 0) {
LAB_0017e35c:
    bVar2 = false;
  }
  else {
    bVar2 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_DoubleNitro);
    fVar6 = 1.0f;
    if (bVar2) {
      fVar6 = 2.0f;
    }
    fVar5 = 40.0f;
    if (fVar6 * 40.0f <= pMods->nitro) {
      return false;
    }
    if (nIndex == 1) {
      EVar3 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontBumper1);
      if (EVar3 != ePartsAvailability_Available) {
        return false;
      }
      fVar6 = 1.0f;
      bVar2 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_DoubleNitro);
      if (bVar2) {
        fVar6 = 2.0f;
      }
      bVar2 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_DoubleNitro);
      fVar1 = 1.0f;
      if (bVar2) {
        fVar1 = 2.0f;
      }
      fVar4 = pMods->nitro;
      fVar6 = fVar6 * 20.0f;
    }
    else {
      if (nIndex == 0) {
        EVar3 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontBumperRespray);
        if (EVar3 == ePartsAvailability_Available) {
          return true;
        }
        goto LAB_0017e35c;
      }
      if (nIndex != 2) {
        return false;
      }
      EVar3 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontBumper2);
      if (EVar3 != ePartsAvailability_Available) {
        return false;
      }
      fVar6 = 1.0f;
      bVar2 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_DoubleNitro);
      if (bVar2) {
        fVar6 = 2.0f;
      }
      bVar2 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_DoubleNitro);
      fVar1 = 1.0f;
      fVar6 = fVar6 * fVar5;
      if (bVar2) {
        fVar1 = 2.0f;
      }
      fVar4 = pMods->nitro;
    }
    bVar2 = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_DoubleNitro);
    if (bVar2) {
      fVar5 = fVar5 * 2.0f;
    }
    else {
      fVar5 = fVar5 * 1.0f;
    }
    bVar2 = false;
    if ((fVar4 + fVar6) - fVar1 * 10.0f <= fVar5) {
      bVar2 = true;
    }
  }
  return bVar2;
}

// 0x17e4b0 CGameState_VEdit::IsPerformancePartsOptionAvailable
bool CGameState_VEdit::IsPerformancePartsOptionAvailable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCustomCar *pmods;
  bool bVar1;
  bool bVar2;
  sCustomCar *pMods;
  
  bVar1 = veditGarage__IsGarageOptionEnabled(eGarageOptions_PerformanceParts);
  if (!bVar1) {
    return false;
  }
  bVar1 = this->HaveAllSuspensionPartsBeenBoughtOrFactoryFitted();
  if (!bVar1) {
    return true;
  }
  bVar1 = this->HaveAllEnginePartsBeenBoughtOrFactoryFitted();
  if (!bVar1) {
    return true;
  }
  pMods = nullptr;
  if ((_12garage_store_piModVehicle.m_pPointer != nullptr) && (_12garage_store_pModBaseVO3 != nullptr)) {
    pMods = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData();
  }
  if (pMods != nullptr) {
    bVar2 = this->CheckNitroBottleAvailabilty(pMods, 0);
    bVar1 = false;
    if (bVar2) goto LAB_0017e578;
    bVar2 = this->CheckNitroBottleAvailabilty(pMods, 1);
    bVar1 = false;
    if (bVar2) goto LAB_0017e578;
    bVar2 = this->CheckNitroBottleAvailabilty(pMods, 2);
    bVar1 = false;
    if (bVar2) goto LAB_0017e578;
  }
  bVar1 = true;
LAB_0017e578:
  if (bVar1) {
    return false;
  }
  return true;
}

// 0x17e5a0 CGameState_VEdit::IsResprayOptionAvailable
bool CGameState_VEdit::IsResprayOptionAvailable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCustomCar *pmods;
  bool bVar1;
  sCustomCar *pMods;
  EPartsAvailability partsAvailability;
  
  bVar1 = veditGarage__IsGarageOptionEnabled(eGarageOptions_Respray);
  if ((!bVar1) || (_12garage_store_piModVehicle.m_pPointer == nullptr)) {
    return false;
  }
  if (_12garage_store_pModBaseVO3 == nullptr) {
    return false;
  }
  pMods = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData();
  bVar1 = this->IsPanelExistedAndResprayable(eGOF_BonnetRespray, pMods);
  if (bVar1) {
    return true;
  }
  bVar1 = this->IsPanelExistedAndResprayable(eGOF_FrontBumperRespray, pMods);
  if (bVar1) {
    return true;
  }
  bVar1 = this->IsPanelExistedAndResprayable(eGOF_FrontBumper1, pMods);
  if (bVar1) {
    return true;
  }
  partsAvailability = GetPartsAvailability(eVProp_PaintOptionsAvailable,eGOF_Bonnet1);
  if (partsAvailability == ePartsAvailability_Available) {
    return true;
  }
  return false;
}

// 0x17e7c8 MenuSFXDrawOverride
bool MenuSFXDrawOverride() {
  return g_bMenuSFXDrawOverride;
}

// 0x17e7d0 garage_store::InGarageMode
bool garage_store__InGarageMode() {
	return _12garage_store_bInGarageMode;
}

// 0x17e7d8 garage_store::SaveModVehicleDamage
void garage_store__SaveModVehicleDamage() {
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		_12garage_store_piModVehicle.m_pPointer->SaveCreationData(profile->m_vedit.sGarage.vehicles[(int)_12garage_store_MVgarageslot].damage_state, 0x80, 1);
	}
}

// 0x17e838 garage_store::TestTrackActive
bool garage_store__TestTrackActive() {
	return _12garage_store_bTTA;
}

// 0x17e840 garage_store::SetTestTrackActive
void garage_store__SetTestTrackActive(bool b) {
  _12garage_store_bTTA = b;
  _11veditGarage_g_veditInfo.m_bTestTrackActive = b;
  return;
}

// 0x17e850 garage_store::SetTutorial
void garage_store__SetTutorial(bool b) {
  _12garage_store_bTutorial = b;
  return;
}

// 0x17e858 garage_store::SetFreeOfCharge
void garage_store__SetFreeOfCharge(bool b) {
  _12garage_store_bFreeOfCharge = b;
  return;
}

// 0x17e860 garage_store::IsTutorial
bool garage_store__IsTutorial() {
	return _12garage_store_bTutorial;
}

// 0x17e868 garage_store::UnlockAllVehiclesInGarage
void garage_store__UnlockAllVehiclesInGarage() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 id;
  bool bVar1;
  tVehicleModelUID id;
  
  id = tVehicleModelUID_First;
  do {
    bVar1 = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[0x4c]))->SpoolableResourceManager::IsEntityPresent(SpooledPackageType_Vehicles, (SpooledEntryID)id);
    if (bVar1) {
      veditGarage__AddVehicleToGarage(id);
    }
    id = (tVehicleModelUID)(id + 1);
  } while ((int)id < 200);
  return;
}

// 0x17e8c8 garage_store::SetSoftSavedVehicle
void garage_store__SetSoftSavedVehicle(struct CAutoPtr_IVehicle_int_ piSSV) {
  if (piSSV.m_pPointer == _12garage_store_piModVehicle.m_pPointer) {
    _12garage_store_SSgarageslot = _12garage_store_MVgarageslot;
    return;
  }
  _12garage_store_SSgarageslot = -1;
  return;
}

// 0x17e900 sGetTuningLimits::Match
eVPropID sGetTuningLimits::Match(uint i) {
	return sGetTuningLimits__Match__match[(int)i]; // PS2: 32-bit address maths, i = 0xffffffff reads the word before the table
}

// 0x17e918 CGameState_VEdit::~CGameState_VEdit
CGameState_VEdit::~CGameState_VEdit() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  return;
}

// 0x17e9a0 CGameState_VEdit::SpawnDisplayVehicle
void CGameState_VEdit::SpawnDisplayVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal facing;
	MAreal facing = veditGarage__GetGarageDisplayHeading(m_Garage) * 0.017453294f;
	MAv4 pos = veditGarage__GetGarageDisplayPosition(m_Garage);
	SpawnDisplayVehicle(m_SelectedVehicle, AP_VEC<MAv4ref>(pos.m_Vector), facing);
}

// 0x17ea08 CGameState_VEdit::CloseDoor
void CGameState_VEdit::CloseDoor(struct CAutoPtr_IVehicle_int_ piVehicle, EVehicleDoor door) {
  return;
}

// 0x17ea28 CGameState_VEdit::EnterConfirmOrCancelDialog
bool CGameState_VEdit::EnterConfirmOrCancelDialog(char *szCommand, char *szParameters) {
  bool bVar1;
  
  bVar1 = this->m_bDialogReturn == false;
  if (bVar1) {
    strncpy(this->m_DialogTriggerMessage,szCommand,0x40);
  }
  return bVar1;
}

// 0x17ea60 SetGarageMenuOptionEnable
void SetGarageMenuOptionEnable(eVPropID group, eGarageOptionFlags option, struct CAutoPtr_IGameMenuLink_Actions_int_ piLink) {
  EPartsAvailability partsAvailability;
  
  partsAvailability = GetPartsAvailability(group,option);
  switch(partsAvailability) {
  case ePartsAvailability_Error:
  case ePartsAvailability_NotAvailable:
  case ePartsAvailability_FactoryFitted:
  case ePartsAvailability_BeenBought:
    ((piLink.m_pPointer))->SetState(eMenuState_Disabled);
  }
  return;
}

// 0x17ead8 CGameState_VEdit::EnterGarageOnFoot
bool CGameState_VEdit::EnterGarageOnFoot() {
  bool bVar1;
  
  bVar1 = false;
  if (((this->m_piEntryVehicle).m_pPointer == nullptr) && (bVar1 = true, _12garage_store_pModBaseVO3 != nullptr)) {
    bVar1 = false;
  }
  return bVar1;
}

// 0x17eb00 CGameState_VEdit::IsAnyCarStored
bool CGameState_VEdit::IsAnyCarStored() {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// int garageID;
  int *piVar1;
  uint uVar2;
  
  uVar2 = 1;
  piVar1 = ((int *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_vedit.sGarage.vehicles[1].make_ID);
  do {
    uVar2 = uVar2 + 1;
    if (*piVar1 != 0xc9) {
      return true;
    }
    piVar1 = piVar1 + 0x42;
  } while (uVar2 < 0x80);
  return false;
}

// 0x17eb40 CGameState_VEdit::ExitBodykitOrVehicleSelectScreen
void CGameState_VEdit::ExitBodykitOrVehicleSelectScreen() {
	m_bEntryVehicleSelected = m_bSavedEntryVehicleSelectedOnEnter;
	uint garageSlot = _12garage_store_MVgarageslot;
	m_SelectedVehicle = m_SavedSelectedVehicleOnEnter;
	m_SelectVehicleTimer = 0.008333334f;
	if (m_SavedSelectedSlotOnEnter == garageSlot) {
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		profile->m_vedit.sGarage.vehicles[(int)m_SavedSelectedSlotOnEnter].mod_state.KitParts = m_SavedModKitPartsOnEnter;
	}
}

// 0x17eb98 CGameState_VEdit::IsAnyBodyworkAvailableForThisVehicle
bool CGameState_VEdit::IsAnyBodyworkAvailableForThisVehicle(tVehicleModelUID nID) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
  bool isThisBodyworkAvailableForThisVehicle;
  uint nVariation;
  
  nVariation = 1;
  do {
    isThisBodyworkAvailableForThisVehicle = this->IsThisBodyworkAvailableForThisVehicle(nVariation, nID);
    if (isThisBodyworkAvailableForThisVehicle) {
      return true;
    }
    nVariation = nVariation + 1;
  } while (nVariation < 5);
  return false;
}

// 0x17ec00 CGameState_VEdit::IsThisBodyworkAvailableForThisVehicle
bool CGameState_VEdit::IsThisBodyworkAvailableForThisVehicle(uint nVariation, tVehicleModelUID nID) {
  bool isEntityPresent;
  
  isEntityPresent = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->IsEntityPresent(SpooledPackageType_Vehicles, (ushort)(nVariation << 0xc) | (ushort)nID & 0xfff);
  return isEntityPresent;
}

// 0x17ec38 CGameState_VEdit::ConvertEAmmoToEWeapons
EWeapons CGameState_VEdit::ConvertEAmmoToEWeapons(EAmmo eAmmo) {
	static const EWeapons weapons[12] = {
		eWeapon70_Magnum, eWeapon70_AR10, eWeapon70_Uzi, eWeapon70_Shotgun,
		eWeapon70_GrenadeLauncher, eWeapon00_DesertEagle, eWeapon00_P90, eWeapon00_MP7,
		eWeapon00_Styer, eWeapon00_Bullpup, eWeapon00_HK69, eWeapon00_MiniGun,
	};
	if ((unsigned)eAmmo < (unsigned)eAmmo_End) {
		return weapons[eAmmo];
	}
	return eWeapon_Invalid;
}

// 0x17ecc8 CGameState_VEdit::AllNitroBottlesNotAvailable
bool CGameState_VEdit::AllNitroBottlesNotAvailable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCustomCar *pmods;
  bool bVar1;
  bool bVar2;
  sCustomCar *pMods;
  
  pMods = nullptr;
  if ((_12garage_store_piModVehicle.m_pPointer != nullptr) && (_12garage_store_pModBaseVO3 != nullptr)) {
    pMods = ((_12garage_store_piModVehicle.m_pPointer))->GetCustomCarData();
  }
  if (pMods == nullptr) {
    bVar1 = true;
  }
  else {
    bVar2 = this->CheckNitroBottleAvailabilty(pMods, 0);
    bVar1 = false;
    if (!bVar2) {
      bVar2 = this->CheckNitroBottleAvailabilty(pMods, 1);
      if (bVar2) {
        bVar1 = false;
      }
      else {
        bVar2 = this->CheckNitroBottleAvailabilty(pMods, 2);
        bVar1 = true;
        if (bVar2) {
          bVar1 = false;
        }
      }
    }
  }
  return bVar1;
}

// 0x17ed88 CGameState_VEdit::IsGapBetweenEngineStages
bool CGameState_VEdit::IsGapBetweenEngineStages() {
  bool bVar1;
  EPartsAvailability EVar2;
  
  g_bEngStage2Swap = false;
  EVar2 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_BonnetRespray);
  if (EVar2 == ePartsAvailability_Available) {
LAB_0017edfc:
    bVar1 = false;
  }
  else {
    if (EVar2 < ePartsAvailability_FactoryFitted) {
      if (EVar2 != ePartsAvailability_NotAvailable) {
        return false;
      }
    }
    else if (EVar2 != ePartsAvailability_FactoryFitted) goto LAB_0017edfc;
    EVar2 = GetPartsAvailability(eVProp_PerformancePartsAvailable,eGOF_FrontSpoilerRespray);
    if ((EVar2 == ePartsAvailability_Available) || (bVar1 = false, EVar2 == ePartsAvailability_BeenBought)) {
      bVar1 = true;
    }
  }
  return bVar1;
}

// 0x17ee10 CGameState_VEdit::IsAccessoriesOptionAvailable
bool CGameState_VEdit::IsAccessoriesOptionAvailable() {
  bool veditGarage__IsGarageOptionEnabled2;
  EPartsAvailability EVar2;
  
  veditGarage__IsGarageOptionEnabled2 = veditGarage__IsGarageOptionEnabled(eGarageOptions_Accessories);
  if (veditGarage__IsGarageOptionEnabled2) {
    EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_Bonnet3);
    if (((EVar2 != ePartsAvailability_BeenBought) && (EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_Bonnet3), EVar2 != ePartsAvailability_NotAvailable)) && (EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_Bonnet3), EVar2 != ePartsAvailability_FactoryFitted)) {
      return true;
    }
    EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_Bonnet2);
    if (((EVar2 != ePartsAvailability_BeenBought) && (EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_Bonnet2), EVar2 != ePartsAvailability_NotAvailable)) && (EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_Bonnet2), EVar2 != ePartsAvailability_FactoryFitted)) {
      return true;
    }
    EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_BulletproofTyres);
    if (((EVar2 != ePartsAvailability_BeenBought) && (EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_BulletproofTyres), EVar2 != ePartsAvailability_NotAvailable)) && (EVar2 = GetPartsAvailability(eVProp_MiscOptionsAvailable,eGOF_BulletproofTyres), EVar2 != ePartsAvailability_FactoryFitted)) {
      return true;
    }
  }
  return false;
}

// 0x17eee8 CGameState_VEdit::IsBodyworkOptionAvailable
bool CGameState_VEdit::IsBodyworkOptionAvailable() {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID nID;
	// uint i;
  tVehicleModelUID nID;
  bool bVar1;
  uint nVariation;
  
  bVar1 = veditGarage__IsGarageOptionEnabled(eGarageOptions_Bodywork);
  if (bVar1) {
    nID = this->m_SelectedVehicle;
    nVariation = 1;
    do {
      bVar1 = this->IsThisBodyworkAvailableForThisVehicle(nVariation, nID);
      nVariation = nVariation + 1;
      if (bVar1) {
        return true;
      }
    } while (nVariation < 5);
  }
  return false;
}

// 0x39edc8 cGarageCamera::~cGarageCamera
cGarageCamera::~cGarageCamera() {

  return;
}

// 0x39edf8 cGarageCamera::Initialise
void cGarageCamera::Initialise(eGarages garage) {
  this->m_Garage = garage;
  this->SetVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(0x0)});
  this->SyncCoords();
  this->m_EO = 0.0f;
  this->m_HO = 0.0f;
  this->RecalculateMatrix();
  return;
}

// 0x39ee40 cGarageCamera::GetMatrix
struct MAm4 cGarageCamera::GetMatrix() {
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[0])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], AP_F4((this->m_CacheMat).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[1])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[1], AP_F4((this->m_CacheMat).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[2])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], AP_F4((this->m_CacheMat).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[3])[3];
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], AP_F4((this->m_CacheMat).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return __ret;
}

// 0x39ee68 cGarageCamera::Step
void cGarageCamera::Step() {
  float fVar1;
  
  if ((0.0f < this->m_Frac) && ((this->m_piVehicle).m_pPointer != nullptr)) {
    fVar1 = this->m_Frac - 0.008333334f;
    this->m_Frac = fVar1;
    if (fVar1 <= 0.0f) {
      this->SyncCoords();
    }
    this->RecalculateMatrix();
  }
  return;
}

// 0x39eee0 cGarageCamera::Draw
void cGarageCamera::Draw(struct SCameraDrawData &data) {
  float fVar1;
  float fVar2;
  float fVar3;
  
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[0])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[0])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[0])[3];
  AP_SET4((data.matrix).m_Matrix.col[0], AP_F4((this->m_CacheMat).m_Matrix.col[0])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[1])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[1])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[1])[3];
  AP_SET4((data.matrix).m_Matrix.col[1], AP_F4((this->m_CacheMat).m_Matrix.col[1])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[2])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[2])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[2])[3];
  AP_SET4((data.matrix).m_Matrix.col[2], AP_F4((this->m_CacheMat).m_Matrix.col[2])[0], fVar1, fVar2, fVar3);
  fVar1 = AP_F4((this->m_CacheMat).m_Matrix.col[3])[1];
  fVar2 = AP_F4((this->m_CacheMat).m_Matrix.col[3])[2];
  fVar3 = AP_F4((this->m_CacheMat).m_Matrix.col[3])[3];
  AP_SET4((data.matrix).m_Matrix.col[3], AP_F4((this->m_CacheMat).m_Matrix.col[3])[0], fVar1, fVar2, fVar3);
  return;
}

// 0x39ef08 cGarageCamera::SyncCoords
void cGarageCamera::SyncCoords() {
  float tOrigin_y;
  float tOrigin_z;
  float tOrigin_w;
  MAreal tE;
  MAreal tH;
  MAreal tZ;
  
  tOrigin_y = AP_F4((this->m_tOrigin).m_Vector)[1];
  tOrigin_z = AP_F4((this->m_tOrigin).m_Vector)[2];
  tOrigin_w = AP_F4((this->m_tOrigin).m_Vector)[3];
  tH = this->m_tH;
  tE = this->m_tE;
  tZ = this->m_tZ;
  AP_SET4((this->m_Origin).m_Vector, AP_F4((this->m_tOrigin).m_Vector)[0], tOrigin_y, tOrigin_z, tOrigin_w);
  this->m_H = tH;
  this->m_E = tE;
  this->m_Z = tZ;
  this->m_Frac = 0.0f;
  return;
}

// 0x39ef68 CGameState_VEdit::DeletionNotification
void CGameState_VEdit::DeletionNotification(uint observer) {
  if (observer == 0) {
    if ((this->m_piDisplayVehicle).m_pPointer == (this->m_piEntryVehicle).m_pPointer) {
      ((cGarageCamera *)(&this->m_GarageCam))->cGarageCamera::SetVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(0x0)});
      (this->m_piDisplayVehicle).m_pPointer = (IVehicle *)0x0;
      (this->m_piEntryVehicle).m_pPointer = (IVehicle *)0x0;
    }
    else {
      (this->m_piEntryVehicle).m_pPointer = (IVehicle *)0x0;
    }
  }
  else if (observer == 1) {
    (this->m_piDisplayVehicle).m_pPointer = (IVehicle *)0x0;
    ((cGarageCamera *)(&this->m_GarageCam))->cGarageCamera::SetVehicle(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(0x0)});
  }
  return;
}

// 0x39f000 garage_store::cCatchModVehicleDeletion::~cCatchModVehicleDeletion
garage_store__cCatchModVehicleDeletion::~garage_store__cCatchModVehicleDeletion() {

  return;
}

// 0x39f030 garage_store::cCatchModVehicleDeletion::DeletionNotification
void garage_store__cCatchModVehicleDeletion::DeletionNotification(unsigned int unused0) {
  _12garage_store_piModVehicle.m_pPointer = nullptr;
  _12garage_store_pModBaseVO3 = nullptr;
  _12garage_store_MVgarageslot = 0;
  return;
}

