// STATUS: PORTED untested: 0x1a52d8(PS2 did not return in emulator; reviewed twice vs asm)
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/NodeFactory.cpp
#include "dpl.h"

// 0x1a52d8 CLifeNodeFactory::CreateNodes
void CLifeNodeFactory::CreateNodes() {
	void *pCollection = hamster__CreateObject(EFactoryType_LifeNodeCollection);
	hamster__GetFactoryName(EFactoryType_LifeNodeCollection);
	this->m_pCollection = (struct ILifeNodeCollection *)pCollection;
	// raw_data<SNodeDefinitionsHeader, NodeEntry>: int count header, then 12-byte entries
	char *base = (char *)this->m_pData;
	struct NodeEntry *entry = (struct NodeEntry *)(base + 4);
	// PS2 keeps the m_pData pointer read once (stack 0x0) and re-reads only the count each pass (asm 0x1a5354)
	while (entry != (struct NodeEntry *)(base + *(int *)base * 12 + 4)) {
		this->CreateNode(*entry);
		entry = entry + 1;
	}
}

// 0x1a5388 CLifeNodeFactory::InitialiseNodes
void CLifeNodeFactory::InitialiseNodes(struct CLifePropertyStream *pPropertyStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	pPropertyStream->Reset();
	struct CAutoPtr_ILifeNodeCollection_int_ coll;
	coll.m_pPointer = this->m_pCollection;
	struct LifeNodeIterator iterator(coll);
	char *data = (char *)this->m_pData;
	while (!iterator.IsDone()) {
		struct CAutoPtr_ILifeNode_int_ node;
		node.m_pPointer = iterator.GetNode();
		if (iterator.GetNode() != (struct ILifeNode *)0) {
			struct NodeEntry *e = (struct NodeEntry *)(data + 4 + iterator.m_uCurrent * 12);
			uint64 uid = ((uint64)(uint32)e->objectKey[0] << 32) | (uint32)e->objectKey[1];
			g_nodeBeingInitialised = node;
			struct CAutoPtr_CLifePropertyStream_int_ stream;
			stream.m_pPointer = pPropertyStream;
			iterator.operator->()->Initialise(stream, pOwningLifeEvent, uid);
			g_nodeBeingInitialised.m_pPointer = (struct ILifeNode *)0;
		}
		pPropertyStream->NextObject();
		++iterator;
	}
}

// 0x1a54a8 LifeSystem::GetNodeTypeAsString
char *LifeSystem__GetNodeTypeAsString(uint8 nodeIdent) {
  switch(nodeIdent) {
  case '\0':
    return (char *)"MNTYPE_BASE";
  case '\x01':
    return (char *)"MNTYPE_LOGIC_START";
  case '\x02':
    return (char *)"MNTYPE_DEBUG_TEXT";
  case '\x03':
    return (char *)"MNTYPE_TIMER";
  case '\x04':
    return (char *)"MNTYPE_COUNTER_WATCH";
  case '\x05':
    return (char *)"MNTYPE_MISSION_COMPLETE";
  case '\x06':
    return (char *)"MNTYPE_FAIL_MISSION";
  case '\a':
    return (char *)"MNTYPE_COMMENT";
  case '\b':
    return (char *)"MNTYPE_GROUP_BROADCAST";
  case '\t':
    return (char *)"MNTYPE_DEAD_NODE";
  case '\n':
    return (char *)"MNTYPE_RANDOM";
  case '\v':
    return (char *)"MNTYPE_CONVERTER";
  case '\f':
    return (char *)"MNTYPE_AREA_WATCH";
  case '\r':
    return (char *)"MNTYPE_ACTION_BUTTON_WATCH";
  case '\x0e':
    return (char *)"MNTYPE_CAMERA_SELECT";
  case '\x0f':
    return (char *)"MNTYPE_ACCUMULATOR";
  case '\x10':
    return (char *)"MNTYPE_VEHICLE_WATCH";
  case '\x11':
    return (char *)"MNTYPE_COUNTER_CONTROL";
  case '\x12':
    return (char *)"MNTYPE_CHARACTER_CONTROL";
  case '\x13':
    return (char *)"MNTYPE_CHARACTER_WATCH";
  case '\x14':
    return (char *)"MNTYPE_ANIMATION_CONTROL";
  case '\x15':
    return (char *)"MNTYPE_OBJECT_WATCH";
  case '\x16':
    return (char *)"MNTYPE_COLLISION_WATCH";
  case '\x17':
    return (char *)"MNTYPE_OBJECT_CONTROL";
  case '\x18':
    return (char *)"MNTYPE_DISPLAY_MESSAGE";
  case '\x19':
    return (char *)"MNTYPE_FMV_START";
  case '\x1a':
    return (char *)"MNTYPE_HARD_CODED";
  case '\x1b':
    return (char *)"MNTYPE_PLAY_AUDIO";
  case '\x1c':
    return (char *)"MNTYPE_OVERLAY_CLOCK_CONTROL";
  case '\x1d':
    return (char *)"MNTYPE_OVERLAY_CLOCK_WATCH";
  case '\x1e':
    return (char *)"MNTYPE_PROXIMITY_CHECK";
  case '\x1f':
    return (char *)"MNTYPE_ITERATOR";
  case ' ':
    return (char *)"MNTYPE_VOLUME_WATCH";
  case '!':
    return (char *)"MNTYPE_ACTOR_ENABLE_DISABLE";
  case '\"':
    return (char *)"MNTYPE_LOGIC_STOP";
  case '#':
    return (char *)"MNTYPE_TALLY";
  case '$':
    return (char *)"MNTYPE_MISSION_START";
  case '%':
    return (char *)"MNTYPE_ACTOR_SET_ENABLE_DISABLE";
  default:
    return (char *)"Oh bugger!";
  case 'd':
    return (char *)"MNTYPE_CIVILIAN_TRAFFIC_CONTROL";
  case 'e':
    return (char *)"MNTYPE_ACTOR_CREATION";
  case 'f':
    return (char *)"MNTYPE_COP_CONTROL";
  case 'g':
    return (char *)"MNTYPE_CIVILIAN_VEHICLE_TYPE_CONTROL";
  case 'h':
    return (char *)"MNTYPE_GOON_VEHICLE_CONTROL";
  case 'i':
    return (char *)"MNTYPE_PEDESTRIAN_DENSITY_CONTROL";
  case 'j':
    return (char *)"MNTYPE_TRAIN_CONTROL";
  case 'k':
    return (char *)"MNTYPE_VEDIT_CONTROL";
  case 'l':
    return (char *)"MNTYPE_IGCS_MODE_CONTROL";
  case 'm':
    return (char *)"MNTYPE_PLAYER_PROFILE_CONTROL";
  case 'n':
    return (char *)"MNTYPE_PLAYER_PROFILE_WATCH";
  case 'o':
    return (char *)"MNTYPE_PLAY_FMV";
  case 'p':
    return (char *)"MNTYPE_SCREEN_FADE";
  case 'q':
    return (char *)"MNTYPE_TIME_OF_DAY_CONTROL";
  case 'r':
    return (char *)"MNTYPE_TIME_OF_DAY_WATCH";
  case 's':
    return (char *)"MNTYPE_COUNTDOWN_INTRO";
  case 't':
    return (char *)"MNTYPE_HUD_BAR_CONTROL";
  case 'u':
    return (char *)"MNTYPE_HUD_BAR_INITIALISE";
  case 'v':
    return (char *)"MNTYPE_HUD_BAR_WATCH";
  case 'w':
    return (char *)"MNTYPE_HUD_CLOCK_CONTROL";
  case 'x':
    return (char *)"MNTYPE_HUD_CLOCK_WATCH";
  case 'y':
    return (char *)"MNTYPE_HUD_DISTANCE_CONTROL";
  case 'z':
    return (char *)"MNTYPE_INPUT_CONTROL";
  case '{':
    return (char *)"MNTYPE_INPUT_WATCH";
  case '|':
    return (char *)"MNTYPE_MOTION_BLUR";
  case '}':
    return (char *)"MNTYPE_CAMERA_CONTROL";
  case '~':
    return (char *)"MNTYPE_SHELL_SHOCK";
  case '\x7f':
    return (char *)"MNTYPE_REAR_VEHICLE_SHOOTING";
  case 0x80:
    return (char *)"MNTYPE_NETWORK_RESPAWN";
  case 0x81:
    return (char *)"MNTYPE_CAMERA_FLASH";
  case 0x82:
    return (char *)"MNTYPE_AI_CONVOY";
  case 0x83:
    return (char *)"MNTYPE_RANDOM_TIMER";
  case 0x84:
    return (char *)"MNTYPE_NETWORK_END";
  case 0x85:
    return (char *)"MNTYPE_CANDY_TAMPERED_VEHICLE";
  case 0x86:
    return (char *)"MNTYPE_SCREEN_SHAKE_EFFECT";
  case 0x87:
    return (char *)"MNTYPE_PROP_HIDE";
  case 0x88:
    return (char *)"MNTYPE_CIVILIAN_TRAFFIC_OVERRIDE";
  case 0x89:
    return (char *)"MNTYPE_NETWORK_PLAYER_CONTROL";
  case 0x8a:
    return (char *)"MNTYPE_NETWORK_GAME_WATCH";
  case 0x8b:
    return (char *)"MNTYPE_NETWORK_RESULTS";
  case 0x8c:
    return (char *)"MNTYPE_NETWORK_MESSAGE";
  case 0x8d:
    return (char *)"MNTYPE_NETWORK_DEBUG";
  case 0x8e:
    return (char *)"MNTYPE_HUD_ITEM_FLASH";
  case 0x8f:
    return (char *)"MNTYPE_CHASER_WATCH";
  case 0x90:
    return (char *)"MNTYPE_AMBIENT_MUSIC";
  case 0x91:
    return (char *)"MNTYPE_CHARACTER_FACE_DRAW_TARGET";
  case 0x92:
    return (char *)"MNTYPE_CHARACTER_FACE_DRAW_TARGET_SHOOT";
  case 0x93:
    return (char *)"MNTYPE_MISSION_STATUS_WATCH";
  case 0x94:
    return (char *)"MNTYPE_MISSION_STATUS_CONTROL";
  case 0x96:
    return (char *)"MNTYPE_NETWORK_START";
  case 0x97:
    return (char *)"MNTYPE_NETWORK_STATUS_WATCH";
  case 0x98:
    return (char *)"MNTYPE_NETWORK_COUNTER_CONTROL";
  case 0x99:
    return (char *)"MNTYPE_NETWORK_COUNTER_WATCH";
  case 0x9a:
    return (char *)"MNTYPE_NETWORK_DATA_CONTROL";
  case 0x9b:
    return (char *)"MNTYPE_NETWORK_DATA_WATCH";
  case 0x9c:
    return (char *)"MNTYPE_NETWORK_PLAYER_PLAYER_COLLISION";
  case 0x9d:
    return (char *)"MNTYPE_NETWORK_TIMER";
  case 0x9e:
    return (char *)"MNTYPE_CHARACTERPATHMOVE";
  case 0x9f:
    return (char *)"MNTYPE_CHARACTERDRAWWEAPON";
  case 0xa0:
    return (char *)"MNTYPE_CHARACTERSHOOT";
  case 0xa1:
    return (char *)"MNTYPE_CHARACTERGETOUTOFVEHICLE";
  case 0xa2:
    return (char *)"MNTYPE_CHARACTERGETINTOVEHICLE";
  case 0xa3:
    return (char *)"MNTYPE_AI_GOTO";
  case 0xa4:
    return (char *)"MNTYPE_AI_CHASE";
  case 0xa5:
    return (char *)"MNTYPE_AI_AVOID";
  case 0xa6:
    return (char *)"MNTYPE_AI_WANDER";
  case 0xa7:
    return (char *)"MNTYPE_LAUNCH_VEDIT";
  case 0xa8:
    return (char *)"MNTYPE_CHARACTERTARGET";
  case 0xa9:
    return (char *)"MNTYPE_CHARACTERFACE";
  case 0xaa:
    return (char *)"MNTYPE_COLLECTABLE_WATCH";
  case 0xab:
    return (char *)"MNTYPE_PROP_WATCH";
  case 0xac:
    return (char *)"MNTYPE_SWITCH_WATCH";
  case 0xad:
    return (char *)"MNTYPE_CHARACTERCROUCH";
  case 0xae:
    return (char *)"MNTYPE_CHARACTERWATCHWEAPONDRAWN";
  case 0xaf:
    return (char *)"MNTYPE_CHARACTERWATCHCROUCHED";
  case 0xb0:
    return (char *)"MNTYPE_CHARACTERWATCHTARGETEDBYPLAYER";
  case 0xb1:
    return (char *)"MNTYPE_CHARACTERWATCHFACEDBYPLAYER";
  case 0xb2:
    return (char *)"MNTYPE_CHARACTER_WATCH_IS_IN_VEHICLE";
  case 0xb3:
    return (char *)"MNTYPE_CHARACTERROUTEFINDMOVE";
  case 0xb4:
    return (char *)"MNTYPE_VEHICLEPATHMOVE";
  case 0xb5:
    return (char *)"MNTYPE_TUTORIAL_MESSAGE";
  case 0xb6:
    return (char *)"MNTYPE_ATTACH_OBJECT";
  case 0xb7:
    return (char *)"MNTYPE_CHARACTER_HEALTH_CONTROL";
  case 0xb8:
    return (char *)"MNTYPE_FELONY_CONTROL";
  case 0xb9:
    return (char *)"MNTYPE_HELICOPTER_CONTROL";
  case 0xba:
    return (char *)"MNTYPE_OBJECTIVE_CONTROL";
  case 0xbb:
    return (char *)"MNTYPE_PROP_CONTROL";
  case 0xbc:
    return (char *)"MNTYPE_RANDOM_ACTOR_ENABLE";
  case 0xbd:
    return (char *)"MNTYPE_TELEPORT";
  case 0xbe:
    return (char *)"MNTYPE_TRAIN_MOVE";
  case 0xbf:
    return (char *)"MNTYPE_VEHICLE_CONTROL";
  case 0xc0:
    return (char *)"MNTYPE_PROP_MOVE";
  case 0xc1:
    return (char *)"MNTYPE_AI_NEGOTIATOR";
  case 0xc2:
    return (char *)"MNTYPE_AI_PATH";
  case 0xc3:
    return (char *)"MNTYPE_AI_RACETRACK";
  case 0xc4:
    return (char *)"MNTYPE_AI_STOP";
  case 0xc5:
    return (char *)"MNTYPE_CHARACTERPATHATTACK";
  case 0xc6:
    return (char *)"MNTYPE_CHARACTERWATCHLINEOFSIGHT";
  case 199:
    return (char *)"MNTYPE_CHARACTERWATCHRELOADING";
  case 200:
    return (char *)"MNTYPE_CHARACTERWATCH_ALERTED";
  case 0xc9:
    return (char *)"MNTYPE_CHARACTERWATCH_SHOOTING";
  case 0xca:
    return (char *)"MNTYPE_PLAY_STREAMED_AUDIO";
  case 0xcb:
    return (char *)"MNTYPE_NETWORK_PLAYER_WATCH";
  case 0xcc:
    return (char *)"MNTYPE_PEDESTRIAN_DENSITY_OVERRIDE";
  case 0xcd:
    return (char *)"MNTYPE_VEHICLE_PART_CONTROL";
  case 0xce:
    return (char *)"MNTYPE_CHARACTER_ANIMATION_CONTROL";
  case 0xcf:
    return (char *)"MNTYPE_DESTROY_ACTORS_IN_VOLUME";
  case 0xd0:
    return (char *)"MNTYPE_DESTROY_CIVILIAN_TRAFFIC";
  case 0xd1:
    return (char *)"MNTYPE_DESTROY_PEDESTRIANS";
  case 0xd2:
    return (char *)"MNTYPE_HUD_LAP_COUNTER_CONTROL";
  case 0xd3:
    return (char *)"MNTYPE_HUD_LAP_COUNTER_WATCH";
  case 0xd4:
    return (char *)"MNTYPE_CHARACTERATTACK";
  case 0xd5:
    return (char *)"MNTYPE_HELICOPTERPATHMOVE";
  case 0xd6:
    return (char *)"MNTYPE_HELICOPTER_WATCH";
  case 0xd7:
    return (char *)"MNTYPE_CIVILIANEXCLUSION";
  case 0xd8:
    return (char *)"MNTYPE_MUSIC_CONTROL";
  case 0xd9:
    return (char *)"MNTYPE_GIVE_WEAPON_TO_PLAYER";
  case 0xda:
    return (char *)"MNTYPE_CHARACTER_SOUND_CONTROL";
  case 0xdb:
    return (char *)"MNTYPE_COP_DIFFICULTY_CONTROL";
  case 0xdc:
    return (char *)"MNTYPE_MISSION_STATUS_ACTOR_SET_CONTROL";
  case 0xff:
    return (char *)"MNTYPE_INVALID";
  }

}

// 0x1a5c50 CLifeNodeFactory::CreateNode
void CLifeNodeFactory::CreateNode(struct NodeEntry &entry) {
	EFactoryType eFactoryID = this->GetNodeFactoryType(entry.type);
	struct CAutoPtr_ILifeNode_int_ node;
	if (eFactoryID == EFactoryType_End) {
		node.m_pPointer = (struct ILifeNode *)0;
		this->m_pCollection->AddNode(node);
	} else {
		struct ILifeNode *obj = (struct ILifeNode *)hamster__CreateObject(eFactoryID);
		hamster__GetFactoryName(eFactoryID);
		obj->SetNodeName(LifeSystem__GetNodeTypeAsString(entry.type));
		node.m_pPointer = obj;
		this->m_pCollection->AddNode(node);
	}
}

// 0x1a5d20 CLifeNodeFactory::GetNodeFactoryType
EFactoryType CLifeNodeFactory::GetNodeFactoryType(uint8 nodeIdent) {
  switch(nodeIdent) {
  case '\0':
  case '\a':
  case '\t':
  case '\r':
  case '\x12':
  case '\x15':
  case '\x17':
  case '\x19':
  case '\x1a':
  case '\x1c':
  case '\x1d':
  case '!':
  case 'j':
  case 'z':
  case '}':
  case '~':
  case '\x7f':
  case 0x81:
  case 0x85:
  case 0xb3:
  case 0xb6:
  case 0xdc:
  case 0xff:
    return EFactoryType_End;
  case '\x01':
    return EFactoryType_LifeNode_LogicStart;
  case '\x02':
    return EFactoryType_LifeNode_DebugText;
  case '\x03':
    return EFactoryType_LifeNode_Timer;
  case '\x04':
    return EFactoryType_LifeNode_CounterWatch;
  case '\x05':
    return EFactoryType_LifeNode_MissionComplete;
  case '\x06':
    return EFactoryType_LifeNode_MissionFailed;
  case '\b':
    return EFactoryType_LifeNode_GroupBroadcast;
  case '\n':
    return EFactoryType_LifeNode_Random;
  case '\v':
    return EFactoryType_LifeNode_Converter;
  case '\f':
  case ' ':
    return EFactoryType_LifeNode_VolumeWatch;
  case '\x0e':
    return EFactoryType_LifeNode_CameraSelect;
  case '\x0f':
    return EFactoryType_LifeNode_Accumulator;
  case '\x10':
    return EFactoryType_LifeNode_VehicleWatch;
  case '\x11':
    return EFactoryType_LifeNode_CounterControl;
  case '\x13':
    return EFactoryType_LifeNode_CharacterWatch;
  case '\x14':
    return EFactoryType_LifeNode_PropAnimation;
  case '\x16':
    return EFactoryType_LifeNode_CollisionWatch;
  case '\x18':
    return EFactoryType_LifeNode_DisplayMessage;
  case '\x1b':
    return EFactoryType_LifeNode_PlayAudio;
  case '\x1e':
    return EFactoryType_ProximityCheckLifeNode;
  case '\x1f':
    return EFactoryType_LifeNode_Iterator;
  case '\"':
    return EFactoryType_LifeNode_LogicStop;
  case '#':
    return EFactoryType_LifeNode_Tally;
  case '$':
    return EFactoryType_LifeNode_MissionStart;
  case '%':
    return EFactoryType_LifeNode_ActorSet;
  default:
    return EFactoryType_End;
  case 'd':
    return EFactoryType_LifeNode_CivilianTrafficControl;
  case 'e':
    return EFactoryType_ActorCreationLifeNode;
  case 'f':
    return EFactoryType_LifeNode_CopControl;
  case 'g':
    return EFactoryType_LifeNode_CivilianVehicleTypeControl;
  case 'h':
    return EFactoryType_LifeNode_GoonVehicleControl;
  case 'i':
    return EFactoryType_LifeNode_PedestrianDensity;
  case 'k':
    return EFactoryType_LifeNode_VEditControl;
  case 'l':
    return EFactoryType_LifeNode_IGCS;
  case 'm':
    return EFactoryType_LifeNode_PlayerProfileControl;
  case 'n':
    return EFactoryType_LifeNode_PlayerProfileWatch;
  case 'o':
    return EFactoryType_LifeNode_PlayFMV;
  case 'p':
    return EFactoryType_LifeNode_ScreenFade;
  case 'q':
    return EFactoryType_SetTimeLifeNode;
  case 'r':
    return EFactoryType_TimeWatchNode;
  case 's':
    return EFactoryType_LifeNode_CountdownIntro;
  case 't':
    return EFactoryType_LifeNode_HUDBarControl;
  case 'u':
    return EFactoryType_LifeNode_HUDBarInitialise;
  case 'v':
    return EFactoryType_LifeNode_HUDBarWatch;
  case 'w':
    return EFactoryType_LifeNode_HUDClockControl;
  case 'x':
    return EFactoryType_LifeNode_HUDClockWatch;
  case 'y':
    return EFactoryType_LifeNode_HUDDistanceControl;
  case '{':
    return EFactoryType_LifeNode_InputWatch;
  case '|':
    return EFactoryType_LifeNode_MotionBlur;
  case 0x80:
    return EFactoryType_NetworkRespawnNode;
  case 0x82:
    return EFactoryType_LifeNode_VehicleAIConvoy;
  case 0x83:
    return EFactoryType_LifeNode_RandomTimer;
  case 0x84:
    return EFactoryType_NetworkEndNode;
  case 0x86:
    return EFactoryType_LifeNode_ScreenShake;
  case 0x87:
    return EFactoryType_LifeNode_PropHide;
  case 0x88:
    return EFactoryType_LifeNode_CivilianTrafficOverride;
  case 0x89:
    return EFactoryType_NetworkPlayerControl;
  case 0x8a:
    return EFactoryType_NetworkGameWatch;
  case 0x8b:
    return EFactoryType_NetworkResults;
  case 0x8c:
    return EFactoryType_NetworkMessage;
  case 0x8d:
    return EFactoryType_NetworkDebug;
  case 0x8e:
    return EFactoryType_LifeNode_HUDItemFlash;
  case 0x8f:
    return EFactoryType_LifeNode_ChaserWatch;
  case 0x90:
    return EFactoryType_LifeNode_AmbientMusic;
  case 0x91:
    return EFactoryType_CharacterFaceDrawTargetLifeNode;
  case 0x92:
    return EFactoryType_CharacterFaceDrawTargetShootLifeNode;
  case 0x93:
    return EFactoryType_StatusWatchNode;
  case 0x94:
    return EFactoryType_StatusControlNode;
  case 0x96:
    return EFactoryType_NetworkStartNode;
  case 0x97:
    return EFactoryType_NetworkStatusWatchNode;
  case 0x98:
    return EFactoryType_NetworkCounterControlNode;
  case 0x99:
    return EFactoryType_NetworkCounterWatchNode;
  case 0x9a:
    return EFactoryType_NetworkDataControlNode;
  case 0x9b:
    return EFactoryType_NetworkDataWatchNode;
  case 0x9c:
    return EFactoryType_NetworkPlayerCollisionNode;
  case 0x9d:
    return EFactoryType_NetworkTimerNode;
  case 0x9e:
    return EFactoryType_CharacterPathMoveLifeNode;
  case 0x9f:
    return EFactoryType_CharacterDrawWeaponLifeNode;
  case 0xa0:
    return EFactoryType_CharacterShootLifeNode;
  case 0xa1:
    return EFactoryType_CharacterGetOutOfVehicleLifeNode;
  case 0xa2:
    return EFactoryType_CharacterGetInToVehicleLifeNode;
  case 0xa3:
    return EFactoryType_LifeNode_VehicleAIGoto;
  case 0xa4:
    return EFactoryType_LifeNode_VehicleAIChase;
  case 0xa5:
    return EFactoryType_LifeNode_VehicleAIAvoid;
  case 0xa6:
    return EFactoryType_LifeNode_VehicleAIWander;
  case 0xa7:
    return EFactoryType_LifeNode_VEditLaunch;
  case 0xa8:
    return EFactoryType_CharacterTargetLifeNode;
  case 0xa9:
    return EFactoryType_CharacterFaceLifeNode;
  case 0xaa:
    return EFactoryType_LifeNode_CollectableWatch;
  case 0xab:
    return EFactoryType_LifeNode_PropWatch;
  case 0xac:
    return EFactoryType_LifeNode_SwitchWatch;
  case 0xad:
    return EFactoryType_CharacterCrouchLifeNode;
  case 0xae:
    return EFactoryType_CharacterWatchWeaponDrawn;
  case 0xaf:
    return EFactoryType_CharacterWatchCrouched;
  case 0xb0:
    return EFactoryType_CharacterWatchTargetedByPlayer;
  case 0xb1:
    return EFactoryType_CharacterWatchFacedByPlayer;
  case 0xb2:
    return EFactoryType_LifeNode_IsInVehicle;
  case 0xb4:
  case 0xc2:
    return EFactoryType_VehiclePathMoveLifeNode;
  case 0xb5:
    return EFactoryType_LifeNode_TutorialMessage;
  case 0xb7:
    return EFactoryType_LifeNode_HealthControl;
  case 0xb8:
    return EFactoryType_LifeNode_FelonyControl;
  case 0xb9:
    return EFactoryType_LifeNode_HelicopterControl;
  case 0xba:
    return EFactoryType_LifeNode_ObjectiveControl;
  case 0xbb:
    return EFactoryType_LifeNode_PropControl;
  case 0xbc:
    return EFactoryType_LifeNode_RandomActorEnable;
  case 0xbd:
    return EFactoryType_LifeNode_Teleport;
  case 0xbe:
    return EFactoryType_LifeNode_TrainMove;
  case 0xbf:
    return EFactoryType_LifeNode_VehicleControl;
  case 0xc0:
    return EFactoryType_LifeNode_PropMove;
  case 0xc1:
    return EFactoryType_LifeNode_VehicleAINegotiator;
  case 0xc3:
    return EFactoryType_LifeNode_VehicleAIRacetrack;
  case 0xc4:
    return EFactoryType_LifeNode_VehicleAIStop;
  case 0xc5:
    return EFactoryType_CharacterPathAttackLifeNode;
  case 0xc6:
    return EFactoryType_CharacterLineOfSight;
  case 199:
    return EFactoryType_CharacterReloading;
  case 200:
    return EFactoryType_CharacterAlerted;
  case 0xc9:
    return EFactoryType_CharacterWatchIsShooting;
  case 0xca:
    return EFactoryType_LifeNode_PlayStreamedAudio;
  case 0xcb:
    return EFactoryType_NetworkPlayerWatch;
  case 0xcc:
    return EFactoryType_LifeNode_PedestrianDensityOverride;
  case 0xcd:
    return EFactoryType_LifeNode_VehiclePartControl;
  case 0xce:
    return EFactoryType_CharacterAnimationLifeNode;
  case 0xcf:
    return EFactoryType_LifeNode_DestroyActorsInVolume;
  case 0xd0:
    return EFactoryType_LifeNode_DestroyCivilianTraffic;
  case 0xd1:
    return EFactoryType_LifeNode_DestroyPedestrians;
  case 0xd2:
    return EFactoryType_LifeNode_HUDLapCounterControl;
  case 0xd3:
    return EFactoryType_LifeNode_HUDLapCounterWatch;
  case 0xd4:
    return EFactoryType_CharacterAttackLifeNode;
  case 0xd5:
    return EFactoryType_HelicopterPathMoveLifeNode;
  case 0xd6:
    return EFactoryType_LifeNode_HelicopterWatch;
  case 0xd7:
    return EFactoryType_LifeNode_CivilianExclusion;
  case 0xd8:
    return EFactoryType_LifeNode_MusicControl;
  case 0xd9:
    return EFactoryType_LifeNode_GiveWeapon;
  case 0xda:
    return EFactoryType_CharacterSoundControlLifeNode;
  case 0xdb:
    return EFactoryType_LifeNode_CopDifficultyControl;
  }

}

// 0x1a61c0 CLifeNodeFactory::~CLifeNodeFactory
CLifeNodeFactory::~CLifeNodeFactory() {
	if (this->m_pCollection != (struct ILifeNodeCollection *)0) {
		void_hamster__SHamsterDelete deleter;
		deleter(this->m_pCollection);
	}
}

// 0x1a6218 CLifeNodeFactory::Initialise
void CLifeNodeFactory::Initialise(void *pData, size_t length) {
	this->m_DataLength = length;
	this->m_pData = pData;
	this->m_pCollection = (struct ILifeNodeCollection *)0;
}

// 0x1a6228 CLifeNodeFactory::Release
void CLifeNodeFactory::Release() {
	void_hamster__SHamsterDelete deleter;
	this->m_pData = (void *)0;
	deleter(this->m_pCollection);
	this->m_pCollection = (struct ILifeNodeCollection *)0;
}

// 0x1a6260 CLifeNodeFactory::DeleteNodes
void CLifeNodeFactory::DeleteNodes() {
	void_hamster__SHamsterDelete deleter;
	deleter(this->m_pCollection);
	this->m_pCollection = (struct ILifeNodeCollection *)0;
}

// 0x1a6298 CLifeNodeFactory::EnableNode
void CLifeNodeFactory::EnableNode(uint32 index) {
	// PS2 passes 0 to GetNode (index is ignored)
	this->m_pCollection->GetNode(0)->Enable();
}

// 0x1a62e0 CLifeNodeFactory::GetNode
struct ILifeNode *CLifeNodeFactory::GetNode(uint32 index) {
	return this->m_pCollection->GetNode(index);
}
