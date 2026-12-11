// STATUS: PORTED note: SetupMarkerIcon/SetupTrainIcon differ on 2-3 trials only through garbage results of mocked actor queries (unmappable pointer / garbage-vtable position); matches asm
// bucket: manual   PS2 file: Projects/Driver4/Life/TargetManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/TargetManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>

// PS2 cvt.w.s truncates toward zero and saturates; sb stores the low byte.
static uint8_t ps2_colour_byte(float c) {
	float v = c * 255.0f;
	int32_t i;
	if (v >= 2147483648.0f) i = 0x7fffffff;
	else if (v < -2147483648.0f) i = (int32_t)0x80000000;
	else i = (int32_t)v;
	return (uint8_t)i;
}
static void set_identity(MAm4 &m) {
	float e[4][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
	memcpy(&m.m_Matrix.col, e, sizeof(e));
}
static void set_col3(MAm4 &m, const MAv4 &v) {
	memcpy(&m.m_Matrix.col[3], &v.m_Vector, 16);
}
static float &col3_y(MAm4 &m) {
	return ((float *)&m.m_Matrix.col[3])[1];
}
static void set_vec(MAv4 &dst, const MAv4 &v) {
	memcpy(&dst.m_Vector, &v.m_Vector, 16);
}
static float colour_lane(const MAv4 &c, int i) {
	float f[4];
	memcpy(f, &c.m_Vector, 16);
	return f[i];
}
static MAv4 vehicle_inst_position(ILifeInstance_Vehicle *i) {
	return static_cast<QueryGameInterface_IGetPosition_ *>(static_cast<VehicleInstanceActorInterfaces *>(i))->GetPosition();
}
static MAv4 character_inst_position(ILifeInstance_Character *i) {
	return static_cast<QueryGameInterface_IGetPosition_ *>(static_cast<CharacterInstanceActorInterfaces *>(i))->GetPosition();
}
static IMovingObject *vehicle_inst_moving(ILifeInstance_Vehicle *i) {
	return static_cast<IMovingObject *>(static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<VehicleInstanceActorInterfaces *>(i)));
}
static IMovingObject *character_inst_moving(ILifeInstance_Character *i) {
	return static_cast<IMovingObject *>(static_cast<QueryGameInterface_IMovingObject_ *>(static_cast<CharacterInstanceActorInterfaces *>(i)));
}
// QueryInterface(EActorInterface_GetPosition) -> QueryGameInterface<IGetPosition> (result - 4 on the PS2, null stays null)
static QueryGameInterface_IGetPosition_ *query_get_position(ILifeActor *actor) {
	IQueryActorInterface *q = actor->QueryInterface(EActorInterface_GetPosition).m_pPointer;
	return (q == nullptr) ? nullptr : static_cast<QueryGameInterface_IGetPosition_ *>(q);
}
static MAv4 train_position(ILifeActor *actor) {
	return static_cast<QueryGameInterface_IGetPosition_ *>(static_cast<CLifeActor_Train *>(actor))->GetPosition();
}
static void set_target_colour(SMapItem &item, const SObjectiveIcon &o) {
	// SMapTarget layout: eMapIcon, r, g, b, a, bUseColour
	item.subItem.target.r = ps2_colour_byte(colour_lane(o.m_colour, 0));
	item.subItem.target.g = ps2_colour_byte(colour_lane(o.m_colour, 1));
	item.subItem.target.a = 0xff;
	item.subItem.target.b = ps2_colour_byte(colour_lane(o.m_colour, 2));
	item.subItem.target.bUseColour = o.m_bUseColour;
}

// 0x18e338 CTargetManager::~CTargetManager
CTargetManager::~CTargetManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t sVar2;
  size_t size2;
  int iVar4;
  
  size2 = (this->m_objectiveIcons).m_size;
  if (size2 == 0) {
    size2 = (this->m_vTargets).m_size;
  }
  else {
    iVar4 = size2 - 2;
    do {
      bVar1 = iVar4 != -1;
      iVar4 = iVar4 + -1;
    } while (bVar1);
    size2 = (this->m_vTargets).m_size;
  }
  sVar2 = (this->m_targetableCharacters).m_size;
  if (size2 != 0) {
    iVar4 = size2 - 2;
    do {
      bVar1 = iVar4 != -1;
      iVar4 = iVar4 + -1;
    } while (bVar1);
  }
  size2 = (this->m_targetableHelicopters).m_size;
  if (size2 == 0) {
    size2 = (this->m_targetableProps).m_size;
  }
  else {
    iVar4 = size2 - 2;
    do {
      bVar1 = iVar4 != -1;
      iVar4 = iVar4 + -1;
    } while (bVar1);
    size2 = (this->m_targetableProps).m_size;
  }
  if (size2 == 0) {
    size2 = (this->m_targetableVehicles).m_size;
  }
  else {
    iVar4 = size2 - 2;
    do {
      bVar1 = iVar4 != -1;
      iVar4 = iVar4 + -1;
    } while (bVar1);
    size2 = (this->m_targetableVehicles).m_size;
  }
  iVar4 = size2 - 2;
  if (size2 != 0) {
    do {
      bVar1 = iVar4 != -1;
      iVar4 = iVar4 + -1;
    } while (bVar1);
  }
  if (sVar2 != 0) {
    for (iVar4 = sVar2 - 2; iVar4 != -1; iVar4 = iVar4 + -1) {
    }
  }
  return;
}

// 0x18e4d8 CTargetManager::AddObjectiveIcon
void CTargetManager::AddObjectiveIcon(struct SObjectiveIcon &objectiveIcon, bool particleEffect) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObjectiveIcon *itCurrent;
	// size_t index;
	// struct SObjectiveIcon *remove;
	// struct SObjectiveIcon *to;
	// struct SObjectiveIcon *from;
	// size_t size;
	// struct SObjectiveIcon &val;
	// struct SObjectiveIcon &from;
	auto &icons = this->m_objectiveIcons;
	for (size_t index = 0; index != icons.m_size; ++index) {
		if (icons.m_array[index].m_pTarget.m_pPointer == objectiveIcon.m_pTarget.m_pPointer) {
			if (objectiveIcon.m_activity != 2) return;
			if (icons.m_array[index].m_bParticleEffect == true) {
				this->RemoveParticleEffect(icons.m_array[index]);
			}
			// erase: shift the following icons down by one
			for (size_t j = index; j + 1 < icons.m_size; ++j) {
				icons.m_array[j] = icons.m_array[j + 1];
			}
			icons.m_size = icons.m_size - 1;
			return;
		}
	}
	if (objectiveIcon.m_activity == 1) {
		if (particleEffect) {
			this->CreateParticleEffect(objectiveIcon);
			objectiveIcon.m_bParticleEffect = true;
		} else {
			objectiveIcon.m_bParticleEffect = false;
		}
		icons.m_array[(uint32)icons.m_size] = objectiveIcon;
		icons.m_size = (uint32)icons.m_size + 1;
	}
}

// 0x18e6c0 CTargetManager::RemoveObjectiveIcon
void CTargetManager::RemoveObjectiveIcon(struct CAutoPtr_ILifeActor_int_ pActor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObjectiveIcon *itCurrent;
	// size_t index;
	// struct SObjectiveIcon *remove;
	// struct SObjectiveIcon *to;
	// struct SObjectiveIcon *from;
	// size_t size;
	auto &icons = this->m_objectiveIcons;
	for (size_t index = 0; index != icons.m_size; ++index) {
		if (icons.m_array[index].m_pTarget.m_pPointer == pActor.m_pPointer) {
			if (icons.m_array[index].m_bParticleEffect == true) {
				this->RemoveParticleEffect(icons.m_array[index]);
			}
			// erase: shift the following icons down by one
			for (size_t j = index; j + 1 < icons.m_size; ++j) {
				icons.m_array[j] = icons.m_array[j + 1];
			}
			icons.m_size = icons.m_size - 1;
			return;
		}
	}
}

// 0x18e810 CTargetManager::Draw
void CTargetManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	CTargetManager *tm = this;
	size_t iconCount = tm->m_objectiveIcons.m_size;
	for (size_t n = 0; n != iconCount; ++n) {
		struct SObjectiveIcon *objective = &tm->m_objectiveIcons.m_array[n];
		if (objective->m_visibility == 3 || objective->m_bParticleEffect != false) continue;
		MAm4 matrix;
		set_identity(matrix);
		bool draw = true;
		if (objective->m_bRotate != false) {
			matrix.setYRotation(objective->m_rotation);
		}
		ILifeActor *actor = objective->m_pTarget.m_pPointer;
		switch (actor->hamsterFactoryType()) {
		case EFactoryType_LifeActor_Vehicle: {
			ILifeInstance_Vehicle *inst = ((CLifeActor_Vehicle *)actor)->m_piVehicleInstance.m_pPointer;
			if (inst != nullptr) {
				set_col3(matrix, vehicle_inst_position(inst));
				float h = vehicle_inst_moving(inst)->movingObjectHeight();
				col3_y(matrix) = col3_y(matrix) + h;
			}
			break;
		}
		case EFactoryType_LifeActor_Character: {
			ILifeInstance_Character *inst = ((CLifeActor_Character *)actor)->m_piCharacterInstance.m_pPointer;
			set_col3(matrix, character_inst_position(inst));
			col3_y(matrix) = col3_y(matrix) + 1.8f;
			break;
		}
		case EFactoryType_LifeActor_TestVolume:
		case EFactoryType_LifeActor_Collectable: {
			QueryGameInterface_IGetPosition_ *piGetPosition = query_get_position(actor);
			set_col3(matrix, piGetPosition->GetPosition());
			break;
		}
		case EFactoryType_LifeActor_Marker:
			set_col3(matrix, ((CLifeActor_Marker *)actor)->GetPosition());
			break;
		case EFactoryType_LifeActor_Helicopter: {
			CLifeActor_Helicopter *heli = (CLifeActor_Helicopter *)actor;
			if (heli == nullptr) {
				draw = false;
			} else if (heli->GetAIHelicopterObject().m_pPointer == nullptr) {
				draw = false;
			} else {
				AIHelicopterClass *ai = heli->GetAIHelicopterObject().m_pPointer;
				MAm4 rotor = ai->GetCurrentMainRotorMatrix();
				memcpy(&matrix.m_Matrix.col[3], &rotor.m_Matrix.col[3], 16);
				col3_y(matrix) = col3_y(matrix) + 1.0f;
			}
			break;
		}
		case EFactoryType_LifeActor_Train:
			set_col3(matrix, train_position(actor));
			break;
		default:
			break;
		}
		if (draw) {
			col3_y(matrix) = col3_y(matrix) + objective->m_heightOffset;
			this->RenderObjectiveIcon(matrix, piViewport, *objective);
		}
	}
	for (size_t n = 0; n != this->m_vTargets.m_size; ++n) {
		this->m_vTargets.m_array[n].pTarget.m_pPointer->Draw(piViewport);
	}
}

// 0x18eb48 CTargetManager::AddTargetsToOverheadMap
void CTargetManager::AddTargetsToOverheadMap(struct CAutoPtr_IOverheadMap_int_ piMap) {
	struct SMapItem target;
	memset(&target, 0, sizeof(target));
	target.type = EMapItem_Uninitialised;
	target.utfDescription = nullptr;
	size_t iconCount = this->m_objectiveIcons.m_size;
	for (size_t n = 0; n != iconCount; ++n) {
		struct SObjectiveIcon *objective = &this->m_objectiveIcons.m_array[n];
		if (objective->m_bRotate != false) {
			objective->m_rotation = objective->m_rotation + 0.008333334f;
		}
		if (objective->m_visibility == 2) continue;
		switch (objective->m_pTarget.m_pPointer->hamsterFactoryType()) {
		case EFactoryType_LifeActor_Vehicle:
			SetupVehicleIcon(target, *objective);
			piMap.m_pPointer->AddItem(target);
			break;
		case EFactoryType_LifeActor_Character:
			SetupCharacterIcon(target, *objective);
			piMap.m_pPointer->AddItem(target);
			break;
		case EFactoryType_LifeActor_TestVolume:
		case EFactoryType_LifeActor_Collectable:
			SetupTestVolumeIcon(target, *objective);
			piMap.m_pPointer->AddItem(target);
			break;
		case EFactoryType_LifeActor_Marker:
			SetupMarkerIcon(target, *objective);
			piMap.m_pPointer->AddItem(target);
			break;
		case EFactoryType_LifeActor_Helicopter:
			SetupHelicopterIcon(target, *objective);
			piMap.m_pPointer->AddItem(target);
			break;
		case EFactoryType_LifeActor_Train:
			SetupTrainIcon(target, *objective);
			piMap.m_pPointer->AddItem(target);
			break;
		default:
			break;
		}
	}
	for (size_t n = 0; n != this->m_vTargets.m_size; ++n) {
		struct STarget &t = this->m_vTargets.m_array[n];
		if ((uint32_t)((int)t.eItemType - 5) < 2) {
			ILifeActor *missionActor = t.pTarget.m_pPointer->GetMissionActor().m_pPointer;
			if (missionActor != nullptr) {
				IQueryActorInterface *q = missionActor->QueryInterface(EActorInterface_MovingObject).m_pPointer;
				QueryGameInterface_IMovingObject_ *piMoving = (q == nullptr) ? nullptr : static_cast<QueryGameInterface_IMovingObject_ *>(q);
				if (piMoving != nullptr) {
					target.orientation = static_cast<IMovingObject *>(piMoving)->GetHeading();
				}
			}
		}
		if ((int)t.eItemType == 5) {
			target.subItem.target.eMapIcon = EMapIcon_CircuitRace;
		} else if ((int)t.eItemType == 7) {
			target.subItem.target.bShowArrow = t.bShowArrow;
			target.subItem.target.eMapIcon = EMapIcon_Default;
			target.subItem.target.bUseColour = false;
		}
		target.type = t.eItemType;
		set_vec(target.position, t.pTarget.m_pPointer->GetPosition());
		target.utfDescription = nullptr;
		piMap.m_pPointer->AddItem(target);
	}
}

// 0x18ee18 CTargetManager::SetupCharacterIcon
void CTargetManager::SetupCharacterIcon(struct SMapItem &item, struct SObjectiveIcon &objective) {
	ILifeInstance_Character *inst = ((CLifeActor_Character *)objective.m_pTarget.m_pPointer)->m_piCharacterInstance.m_pPointer;
	if (inst == nullptr) return;
	if (objective.m_displayType == 2) {
		item.type = EMapItem_VEditGarage;
	} else if (objective.m_displayAsCop == false) {
		item.type = EMapItem_Character;
		item.subItem.character.r = ps2_colour_byte(colour_lane(objective.m_colour, 0));
		item.subItem.character.g = ps2_colour_byte(colour_lane(objective.m_colour, 1));
		item.subItem.character.b = ps2_colour_byte(colour_lane(objective.m_colour, 2));
		item.subItem.character.a = 0xff;
		item.subItem.character.bUseColour = objective.m_bUseColour;
		item.subItem.character.bShowArrow = objective.m_minimapDisplayArrow;
	} else {
		item.type = EMapItem_CopCar;
		item.subItem.target.eMapIcon = EMapIcon_SafeHouse;
	}
	set_vec(item.position, character_inst_position(inst));
	item.orientation = character_inst_moving(inst)->GetHeading();
	item.utfDescription = nullptr;
}

// 0x18ef58 CTargetManager::SetupVehicleIcon
void CTargetManager::SetupVehicleIcon(struct SMapItem &item, struct SObjectiveIcon &objective) {
	CLifeActor_Vehicle *actor = (CLifeActor_Vehicle *)objective.m_pTarget.m_pPointer;
	ILifeInstance_Vehicle *inst = actor->m_piVehicleInstance.m_pPointer;
	if (inst == nullptr) {
		item.orientation = 0.0f;
	} else {
		item.orientation = vehicle_inst_moving(inst)->GetHeading();
	}
	if (objective.m_displayAsCop == false) {
		item.type = EMapItem_Vehicle;
		set_vec(item.position, actor->GetPosition());
		item.utfDescription = nullptr;
		item.subItem.vehicle.r = ps2_colour_byte(colour_lane(objective.m_colour, 0));
		item.subItem.vehicle.g = ps2_colour_byte(colour_lane(objective.m_colour, 1));
		item.subItem.vehicle.b = ps2_colour_byte(colour_lane(objective.m_colour, 2));
		item.subItem.vehicle.a = 0xff;
		item.subItem.vehicle.bUseColour = objective.m_bUseColour;
		item.subItem.vehicle.bShowArrow = objective.m_minimapDisplayArrow;
	} else {
		item.type = EMapItem_CopCar;
		set_vec(item.position, actor->GetPosition());
		item.subItem.target.eMapIcon = EMapIcon_CircuitRace;
		item.utfDescription = nullptr;
	}
}

// 0x18f098 CTargetManager::SetupHelicopterIcon
void CTargetManager::SetupHelicopterIcon(struct SMapItem &item, struct SObjectiveIcon &objective) {
	CLifeActor_Helicopter *heli = (CLifeActor_Helicopter *)objective.m_pTarget.m_pPointer;
	AIHelicopterClass *rotorSrc = heli->GetAIHelicopterObject().m_pPointer;
	MAm4 rotor = rotorSrc->GetCurrentMainRotorMatrix();
	memcpy(&item.position.m_Vector, &rotor.m_Matrix.col[3], 16);
	item.orientation = heli->GetAIHelicopterObject().m_pPointer->GetHeading();
	if (objective.m_displayAsCop == false) {
		item.utfDescription = nullptr;
		item.type = EMapItem_Target;
		item.subItem.target.eMapIcon = EMapIcon_Default;
		set_target_colour(item, objective);
		item.subItem.target.bShowArrow = objective.m_minimapDisplayArrow;
	} else {
		item.subItem.target.eMapIcon = EMapIcon_CircuitRace;
		item.type = EMapItem_CopCar;
		item.utfDescription = nullptr;
	}
}

// 0x18f1d0 CTargetManager::SetupMarkerIcon
void CTargetManager::SetupMarkerIcon(struct SMapItem &item, struct SObjectiveIcon &objective) {
	CLifeActor_Marker *marker = (CLifeActor_Marker *)objective.m_pTarget.m_pPointer;
	if (marker == nullptr) return;
	set_vec(item.position, marker->GetPosition());
	item.orientation = 0.0f;
	item.utfDescription = nullptr;
	if (objective.m_localisedString != nullptr) {
		ISpoolingTextManager *spooling = (ISpoolingTextManager *)_7hamster_g_aSingletons[0x49];
		RI_HTEXT textHandle = spooling->GetTextHandle((uint16)(objective.m_localisedString->GetMissionID() & 0xffff));
		if (textHandle != -1) {
			ITextManager *textManager = (ITextManager *)_7hamster_g_aSingletons[0xb];
			item.utfDescription = textManager->GetString(textHandle, objective.m_localisedString->GetTextID());
		}
	}
	bool showArrow = true;
	switch (objective.m_displayType) {
	case 2:
		item.type = EMapItem_VEditGarage;
		showArrow = false;
		break;
	case 3:
		item.type = EMapItem_Target;
		item.subItem.target.eMapIcon = EMapIcon_TimeTravel;
		break;
	case 5:
		item.type = EMapItem_Target;
		item.subItem.target.eMapIcon = EMapIcon_CircuitRace;
		break;
	case 6:
		item.type = EMapItem_Target;
		item.subItem.target.eMapIcon = EMapIcon_06_Hitman;
		break;
	case 10:
		item.type = EMapItem_Target;
		item.subItem.target.eMapIcon = EMapIcon_Repoman;
		break;
	case 0xb:
		item.type = EMapItem_SafeHouse;
		showArrow = false;
		break;
	case 0xd:
		item.type = EMapItem_Target;
		item.subItem.target.eMapIcon = EMapIcon_StreetRace;
		break;
	case 0xf:
		item.subItem.target.eMapIcon = EMapIcon_78_LoanShark;
		item.type = EMapItem_Target;
		break;
	default:
		item.subItem.target.eMapIcon = EMapIcon_Default;
		item.type = EMapItem_Target;
		break;
	}
	if (showArrow) {
		item.subItem.target.bShowArrow = objective.m_minimapDisplayArrow;
	}
	if (item.type == EMapItem_Target) {
		set_target_colour(item, objective);
	}
}

// 0x18f410 CTargetManager::SetupTrainIcon
void CTargetManager::SetupTrainIcon(struct SMapItem &item, struct SObjectiveIcon &objective) {
	ILifeActor *actor = objective.m_pTarget.m_pPointer;
	if (actor == nullptr) return;
	item.type = EMapItem_Target;
	set_vec(item.position, train_position(actor));
	item.orientation = 0.0f;
	item.utfDescription = nullptr;
	item.subItem.target.eMapIcon = EMapIcon_Default;
	item.subItem.target.bShowArrow = objective.m_minimapDisplayArrow;
	set_target_colour(item, objective);
}

// 0x18f510 CTargetManager::SetupTestVolumeIcon
void CTargetManager::SetupTestVolumeIcon(struct SMapItem &item, struct SObjectiveIcon &objective) {
	QueryGameInterface_IGetPosition_ *piGetPosition = query_get_position(objective.m_pTarget.m_pPointer);
	if (piGetPosition == nullptr) return;
	item.type = EMapItem_Target;
	set_vec(item.position, piGetPosition->GetPosition());
	item.orientation = 0.0f;
	item.utfDescription = nullptr;
	item.subItem.target.eMapIcon = EMapIcon_Default;
	item.subItem.target.bShowArrow = objective.m_minimapDisplayArrow;
	set_target_colour(item, objective);
}

// 0x18f630 CTargetManager::RenderObjectiveIcon
void CTargetManager::RenderObjectiveIcon(MAm4ref matrix, struct CAutoPtr_IViewport_Draw_int_ piViewport, struct SObjectiveIcon &objective) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStaticInstance instance;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int nContainerID;
	// unsigned int nId;
	auto *objective__p = &objective;
  ushort uVar1;
  SStaticInstance instance;
  
  uVar1 = (objective__p->m_modelHandle).handle_m;
  instance.whichSubstance = objective__p->m_material;
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[0] = AP_F4((matrix.m_Matrix).col[3])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[1] = AP_F4((matrix.m_Matrix).col[3])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[2] = AP_F4((matrix.m_Matrix).col[3])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[3] = AP_F4((matrix.m_Matrix).col[3])[3];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[0] = AP_F4((matrix.m_Matrix).col[0])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[1] = AP_F4((matrix.m_Matrix).col[0])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[2] = AP_F4((matrix.m_Matrix).col[0])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[0])[3] = AP_F4((matrix.m_Matrix).col[0])[3];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[0] = AP_F4((matrix.m_Matrix).col[1])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[1] = AP_F4((matrix.m_Matrix).col[1])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[2] = AP_F4((matrix.m_Matrix).col[1])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[1])[3] = AP_F4((matrix.m_Matrix).col[1])[3];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[0] = AP_F4((matrix.m_Matrix).col[2])[0];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[1] = AP_F4((matrix.m_Matrix).col[2])[1];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[2] = AP_F4((matrix.m_Matrix).col[2])[2];
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[2])[3] = AP_F4((matrix.m_Matrix).col[2])[3];
  instance.hModel.handle_m = (uint)(uVar1 >> 10) << 0x10 | uVar1 & 0x3ff;
  AP_F4(instance.colour.m_Vector)[0] = 1.0f;
  AP_F4(instance.colour.m_Vector)[1] = 1.0f;
  AP_F4(instance.colour.m_Vector)[2] = 1.0f;
  AP_F4(instance.colour.m_Vector)[3] = 0.0f;
  instance.distanceFromCamera = 0.0f;
  instance.eLOD = (ELodType)(LT_3|LT_2|LT_1|LT_HIGH);
  instance.fAlpha = 1.0f;
  instance.roomMask = 0xffffffff;
  ((CPS2Viewport *)(piViewport.m_pPointer))->CPS2Viewport::AddStaticInstance(&instance);
  return;
}

// 0x18f6d8 CTargetManager::CreateParticleEffect
void CTargetManager::CreateParticleEffect(struct SObjectiveIcon &objectiveIcon) {
	MAm4 matrix;
	set_identity(matrix);
	ILifeActor *actor = objectiveIcon.m_pTarget.m_pPointer;
	switch (actor->hamsterFactoryType()) {
	case EFactoryType_LifeActor_Vehicle: {
		ILifeInstance_Vehicle *inst = ((CLifeActor_Vehicle *)actor)->m_piVehicleInstance.m_pPointer;
		if (inst != nullptr) {
			set_col3(matrix, vehicle_inst_position(inst));
		}
		break;
	}
	case EFactoryType_LifeActor_Character: {
		ILifeInstance_Character *inst = ((CLifeActor_Character *)actor)->m_piCharacterInstance.m_pPointer;
		set_col3(matrix, character_inst_position(inst));
		col3_y(matrix) = col3_y(matrix) + 1.8f;
		break;
	}
	case EFactoryType_LifeActor_TestVolume:
	case EFactoryType_LifeActor_Collectable: {
		QueryGameInterface_IGetPosition_ *piGetPosition = query_get_position(actor);
		set_col3(matrix, piGetPosition->GetPosition());
		break;
	}
	case EFactoryType_LifeActor_Marker:
		set_col3(matrix, ((CLifeActor_Marker *)actor)->GetPosition());
		break;
	case EFactoryType_LifeActor_Helicopter: {
		CLifeActor_Helicopter *heli = (CLifeActor_Helicopter *)actor;
		if (heli != nullptr && heli->GetAIHelicopterObject().m_pPointer != nullptr) {
			AIHelicopterClass *ai = heli->GetAIHelicopterObject().m_pPointer;
			MAm4 rotor = ai->GetCurrentMainRotorMatrix();
			memcpy(&matrix.m_Matrix.col[3], &rotor.m_Matrix.col[3], 16);
			col3_y(matrix) = col3_y(matrix) + 1.0f;
		}
		break;
	}
	case EFactoryType_LifeActor_Train:
		set_col3(matrix, train_position(actor));
		break;
	default:
		break;
	}
	objectiveIcon.m_ParticleEffectHandle = ((CParticleEffectManager *)_7hamster_g_aSingletons[0x7a])->AddContinuousParticleEffect(objectiveIcon.m_ParticleEffectType, matrix);
}

// 0x18f900 CTargetManager::UnregisterTargetCharacter
void CTargetManager::UnregisterTargetCharacter(struct CAutoPtr_CLifeInstance_Character_int_ pCharacterActor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeInstance_Character_int_ *itCurrent;
	// size_t index;
	// struct CAutoPtr_CLifeInstance_Character_int_ &lhs;
	// struct CAutoPtr_CLifeInstance_Character_int_ *remove;
	// size_t size;
	auto &vec = this->m_targetableCharacters;
	for (size_t index = 0; index != vec.m_size; ++index) {
		if (vec.m_array[index].m_pPointer == pCharacterActor.m_pPointer) {
			((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->Notify_Deletion((void *)pCharacterActor.m_pPointer, ETarget_LifeSystemCharacter);
			// erase: shift the following elements down by one
			for (size_t j = index; j + 1 < vec.m_size; ++j) {
				vec.m_array[j] = vec.m_array[j + 1];
			}
			vec.m_size = vec.m_size - 1;
			return;
		}
	}
}

// 0x18f9f8 CTargetManager::UnregisterTargetVehicle
void CTargetManager::UnregisterTargetVehicle(struct CAutoPtr_const_CLifeInstance_Vehicle_int_ pVehicleInstance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeInstance_Vehicle_int_ *itCurrent;
	// size_t index;
	// struct CAutoPtr_CLifeInstance_Vehicle_int_ &lhs;
	// struct CAutoPtr_CLifeInstance_Vehicle_int_ *remove;
	// size_t size;
	auto &vec = this->m_targetableVehicles;
	for (size_t index = 0; index != vec.m_size; ++index) {
		if (vec.m_array[index].m_pPointer == pVehicleInstance.m_pPointer) {
			((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->Notify_Deletion((void *)pVehicleInstance.m_pPointer, ETarget_LifeSystemVehicle);
			// erase: shift the following elements down by one
			for (size_t j = index; j + 1 < vec.m_size; ++j) {
				vec.m_array[j] = vec.m_array[j + 1];
			}
			vec.m_size = vec.m_size - 1;
			return;
		}
	}
}

// 0x18faf0 CTargetManager::UnregisterTargetProp
void CTargetManager::UnregisterTargetProp(struct CAutoPtr_ILifeActor_Prop_int_ pPropActor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_Prop_int_ *itCurrent;
	// size_t index;
	// struct CAutoPtr_ILifeActor_Prop_int_ &lhs;
	// struct CAutoPtr_ILifeActor_Prop_int_ *remove;
	// size_t size;
	auto &vec = this->m_targetableProps;
	for (size_t index = 0; index != vec.m_size; ++index) {
		if (vec.m_array[index].m_pPointer == pPropActor.m_pPointer) {
			// erase: shift the following elements down by one
			for (size_t j = index; j + 1 < vec.m_size; ++j) {
				vec.m_array[j] = vec.m_array[j + 1];
			}
			vec.m_size = vec.m_size - 1;
			return;
		}
	}
}

// 0x18fba0 CTargetManager::UnregisterTargetHelicopter
void CTargetManager::UnregisterTargetHelicopter(struct CAutoPtr_CLifeActor_Helicopter_int_ pHelicopterActor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeActor_Helicopter_int_ *itCurrent;
	// size_t index;
	// struct CAutoPtr_CLifeActor_Helicopter_int_ &lhs;
	// struct CAutoPtr_CLifeActor_Helicopter_int_ *remove;
	// size_t size;
	auto &vec = this->m_targetableHelicopters;
	for (size_t index = 0; index != vec.m_size; ++index) {
		if (vec.m_array[index].m_pPointer == pHelicopterActor.m_pPointer) {
			((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->Notify_Deletion((void *)pHelicopterActor.m_pPointer, ETarget_LifeSystemHelicopter);
			// erase: shift the following elements down by one
			for (size_t j = index; j + 1 < vec.m_size; ++j) {
				vec.m_array[j] = vec.m_array[j + 1];
			}
			vec.m_size = vec.m_size - 1;
			return;
		}
	}
}

// 0x18fdd0 CTargetManager::Initialise
void CTargetManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  size_t sVar2;
  int iVar3;
  
  sVar2 = (this->m_objectiveIcons).m_size;
  iVar3 = sVar2 - 2;
  if (sVar2 != 0) {
    do {
      bVar1 = iVar3 != -1;
      iVar3 = iVar3 + -1;
    } while (bVar1);
  }
  (this->m_objectiveIcons).m_size = 0;
  return;
}

// 0x18fe18 CTargetManager::RemoveParticleEffect
void CTargetManager::RemoveParticleEffect(struct SObjectiveIcon &objectiveIcon) {
	auto *objectiveIcon__p = &objectiveIcon;
  CParticleEffectInstance *this_00;
  bool bVar1;
  uint32_t uVar2;
  
  this_00 = (objectiveIcon__p->m_ParticleEffectHandle).m_pEffect;
  bVar1 = false;
  if (this_00 != (CParticleEffectInstance *)0x0) {
    uVar2 = ((CParticleEffectInstance *)(this_00))->CParticleEffectInstance::GetIssueNum();
    bVar1 = false;
    if ((objectiveIcon__p->m_ParticleEffectHandle).m_uiEffectIssueNum == uVar2) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    ((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->CParticleEffectManager::EndParticleEffect(objectiveIcon__p->m_ParticleEffectHandle);
  }
  return;
}

// 0x18fe78 CTargetManager::RegisterTargetCharacter
void CTargetManager::RegisterTargetCharacter(struct CAutoPtr_CLifeInstance_Character_int_ pCharacterActor) {
	if (this->m_targetableCharacters.m_size < 0x20) {
		this->m_targetableCharacters.m_array[(uint32)this->m_targetableCharacters.m_size].m_pPointer = pCharacterActor.m_pPointer;
		this->m_targetableCharacters.m_size = (uint32)this->m_targetableCharacters.m_size + 1;
	}
}

// 0x18fea8 CTargetManager::RegisterTargetVehicle
void CTargetManager::RegisterTargetVehicle(struct CAutoPtr_CLifeInstance_Vehicle_int_ pVehicleInstance) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	if (this->m_targetableVehicles.m_size < 0x20) {
		this->m_targetableVehicles.m_array[(uint32)this->m_targetableVehicles.m_size].m_pPointer = pVehicleInstance.m_pPointer;
		this->m_targetableVehicles.m_size = (uint32)this->m_targetableVehicles.m_size + 1;
	}
}

// 0x18fee0 CTargetManager::RegisterTargetProp
void CTargetManager::RegisterTargetProp(struct CAutoPtr_ILifeActor_Prop_int_ pPropActor) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	if (this->m_targetableProps.m_size < 0x20) {
		this->m_targetableProps.m_array[(uint32)this->m_targetableProps.m_size].m_pPointer = pPropActor.m_pPointer;
		this->m_targetableProps.m_size = (uint32)this->m_targetableProps.m_size + 1;
	}
}

// 0x18ff18 CTargetManager::RegisterTargetHelicopter
void CTargetManager::RegisterTargetHelicopter(struct CAutoPtr_CLifeActor_Helicopter_int_ pHelicopterActor) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	if (this->m_targetableHelicopters.m_size < 1) {
		this->m_targetableHelicopters.m_array[(uint32)this->m_targetableHelicopters.m_size].m_pPointer = pHelicopterActor.m_pPointer;
		this->m_targetableHelicopters.m_size = (uint32)this->m_targetableHelicopters.m_size + 1;
	}
}

// 0x18ff48 CTargetManager::GetTargetableLifeSystemCharacters
TTargetableCharacters &CTargetManager::GetTargetableLifeSystemCharacters() {
  return this->m_targetableCharacters;
}

// 0x18ff50 CTargetManager::GetTargetableLifeSystemVehicles
TTargetableVehicles &CTargetManager::GetTargetableLifeSystemVehicles() {
  return this->m_targetableVehicles;
}

// 0x18ff58 CTargetManager::GetTargetableLifeSystemProps
TTargetableProps &CTargetManager::GetTargetableLifeSystemProps() {
  return this->m_targetableProps;
}

// 0x18ff60 CTargetManager::GetTargetableLifeSystemHelicopters
TTargetableHelicopters &CTargetManager::GetTargetableLifeSystemHelicopters() {
  return this->m_targetableHelicopters;
}

