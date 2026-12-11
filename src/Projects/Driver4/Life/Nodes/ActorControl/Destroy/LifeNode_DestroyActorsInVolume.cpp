// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Destroy/LifeNode_DestroyActorsInVolume.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Destroy/LifeNode_DestroyActorsInVolume.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c8a08 CLifeNode_DestroyActorsInVolume::OnEnable
void CLifeNode_DestroyActorsInVolume::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeActor_Vehicle_int_ playerVehicle;
	// struct LifeActorIterator actorIterator;
	// bool bDelete;
	// EFactoryType type;
	// struct CAutoPtr_QueryGameInterface_IGetPosition__int_ piActorPosition;
	// struct QueryGameInterface_IGetPosition_ *result;
	// struct MAv4 actorPosition;
	if (!IsEnabled()) {
		CAutoPtr_IQueryActorInterface_int_ zoneQuery = m_pActor.m_pPointer->QueryInterface(EActorInterface_Zone);
		IZone *zone = static_cast<IZone *>(zoneQuery.m_pPointer);
		CAutoPtr_ILifeActor_int_ playerActor = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayerActor();
		CAutoPtr_CLifeActor_Vehicle_int_ playerVehicle = static_cast<CLifeActor_Character *>(playerActor.m_pPointer)->actorVehiclePtr();
		CLifeEventData *eventData = m_pOwner.m_pPointer->m_dataObjects.m_lifeEventData.m_pPointer;
		if (eventData != nullptr) {
			LifeActorIterator actorIterator(CAutoPtr_ILifeActorCollection_int_{eventData->m_dataObjects.m_actors.m_pPointer->m_pCollection});
			while (!actorIterator.IsDone()) {
				ILifeActor *actor = actorIterator.GetActor();
				if (actor != nullptr && actor != playerActor.m_pPointer && actor != (ILifeActor *)playerVehicle.m_pPointer) {
					bool bDelete = false;
					EFactoryType type = actor->hamsterFactoryType();
					ISpoolableMissionObject *instance = nullptr;
					bool haveInstance = false;
					if (type == EFactoryType_LifeActor_Vehicle) {
						instance = static_cast<ISpoolableMissionObject *>(static_cast<CLifeActor_Vehicle *>(actor)->m_piVehicleInstance.m_pPointer);
						haveInstance = true;
					} else if (type == EFactoryType_LifeActor_Character) {
						instance = static_cast<ISpoolableMissionObject *>(static_cast<CLifeActor_Character *>(actor)->m_piCharacterInstance.m_pPointer);
						haveInstance = true;
					}
					if (haveInstance) {
						bool created = false;
						if (instance != nullptr) created = instance->IsCreated();
						if (created) bDelete = true;
					}
					if (bDelete) {
						CAutoPtr_IQueryActorInterface_int_ posQuery = actor->QueryInterface(EActorInterface_GetPosition);
						QueryGameInterface_IGetPosition_ *piActorPosition = static_cast<QueryGameInterface_IGetPosition_ *>(posQuery.m_pPointer);
						if (piActorPosition != nullptr) {
							MAv4 actorPosition = static_cast<IGetPosition *>(piActorPosition)->GetPosition();
							if (zone->Inside(actorPosition)) {
								actor->Delete();
							}
						}
					}
				}
				++actorIterator;
			}
		}
		enabled = false;
		wireToFire = eWire_Success;
	}
}

// 0x1c8c68 CLifeNode_DestroyActorsInVolume::OnInitialise
void CLifeNode_DestroyActorsInVolume::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  this->m_pActor.m_pPointer = 0;
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Volume", *(((CAutoPtr_ILifeActor_int_ *)&this->m_pActor)))
  ;
  return;
}

// 0x1c8c98 CLifeNode_DestroyActorsInVolume::OnDisable
void CLifeNode_DestroyActorsInVolume::OnDisable() {
                    /* end of inlined section */
  return;
}

// 0x1c8ca0 CLifeNode_DestroyActorsInVolume::OnUpdate
int CLifeNode_DestroyActorsInVolume::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

