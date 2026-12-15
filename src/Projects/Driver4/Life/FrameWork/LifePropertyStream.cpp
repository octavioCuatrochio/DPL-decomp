// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/LifePropertyStream.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/LifePropertyStream.cpp
#include <cstring>
#include <strings.h>
#include "dpl.h"

// Inlined in the PS2 build: first property of the current list whose name matches (case-insensitive).
// Stops at the first property without a name string.
static struct PROPERTY *FindProperty(CLifePropertyStream *stream, char *pszName) {
	LifeProperties__CPropertyList list(stream->m_pCurrent);
	for (uint32 index = 0; index < list.GetPropertyCount(); index++) {
		struct PROPERTY &property = list.GetProperty(index);
		char *name = stream->m_pStringCollection->GetString((uint32_t)(int)property.iString);
		if (name == nullptr) {
			break;
		}
		if (strcasecmp(name, pszName) == 0) {
			return &property;
		}
	}
	return nullptr;
}

static CLifeSystem *LifeSystem() {
	return (CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem];
}

// 0x1a42d8 CLifePropertyStream::GetGenericProperty
bool CLifePropertyStream::GetGenericProperty(char *pszName, unsigned int type, void *pTarget, size_t length) {
	struct PROPERTY *property = FindProperty(this, pszName);
	if (property == nullptr) {
		return false;
	}
	if (type == 4) {
		unsigned char boolean;
		memcpy(&boolean, property + 1, property->length != 0 ? 1 : 0);
		*(bool *)pTarget = boolean != 0;
	} else {
		size_t count = length <= property->length ? length : property->length;
		memcpy(pTarget, property + 1, count);
	}
	return true;
}

// 0x1a4430 CLifePropertyStream::GetActor
bool CLifePropertyStream::GetActor(char *pszName, struct CAutoPtr_ILifeActor_int_ &actor) {
	struct PROPERTY *property = FindProperty(this, pszName);
	if (property == nullptr || property->type != 7) {
		return false;
	}
	int index;
	memcpy(&index, property + 1, 4);
	struct CAutoPtr_ILifeActor_int_ found = {};   // null: GetActor-style out-params leave it unwritten on a miss
	if (index < 0) {
		if (index != -2) {
			return false;
		}
		found = LifeSystem()->GetPlayerActor();
	} else {
		found = m_pActorFactory->GetActor(index);
	}
	actor.m_pPointer = found.m_pPointer;
	return found.m_pPointer != nullptr;
}

// 0x1a4560 CLifePropertyStream::GetOptionalActor
bool CLifePropertyStream::GetOptionalActor(char *pszName, struct CAutoPtr_ILifeActor_int_ &actor) {
	struct PROPERTY *property = FindProperty(this, pszName);
	if (property == nullptr || property->type != 7) {
		return false;
	}
	int index;
	memcpy(&index, property + 1, 4);
	if (index < 0) {
		if (index == -2) {
			actor.m_pPointer = LifeSystem()->GetPlayerActor().m_pPointer;
		} else {
			actor.m_pPointer = nullptr;
		}
	} else {
		actor.m_pPointer = m_pActorFactory->GetActor(index).m_pPointer;
	}
	return true;
}

// 0x1a4690 CLifePropertyStream::GetPath
bool CLifePropertyStream::GetPath(char *pszName, struct SPathData &property) {
	// Original does not check for a missing property.
	struct PROPERTY *found = FindProperty(this, pszName);
	const unsigned char *data = (const unsigned char *)(found + 1);
	int8 count = *(const int8 *)data;
	const float *source = (const float *)(data + 4);
	property.size = (uint32)(int)count;
	if (count != 0) {
		uint32 i = 0;
		do {
			float *point = (float *)&property.points.m_array[i];
			point[0] = source[0];
			point[1] = source[1];
			point[2] = source[2];
			point[3] = source[3];
			source += 4;
			i++;
		} while (i < property.size);
	}
	return true;
}

// 0x1a47b8 CLifePropertyStream::GetAssetDensitys
bool CLifePropertyStream::GetAssetDensitys(char *pszName, struct SAssetDensity &property) {
	struct PROPERTY *found = FindProperty(this, pszName);
	if (found == nullptr) {
		return false;
	}
	const unsigned char *data = (const unsigned char *)(found + 1);
	int8 count = *(const int8 *)data;
	const int32_t *ids = (const int32_t *)(data + 4);
	property.m_size = (uint)(int)count;
	if (count != 0) {
		uint i = 0;
		do {
			property.m_assetIDs[i] = *ids++;
			i++;
		} while (i < property.m_size);
	}
	if (property.m_size != 0) {
		const float *densities = (const float *)ids;
		uint i = 0;
		do {
			property.m_densities[i] = *densities++;
			i++;
		} while (i < property.m_size);
	}
	return true;
}

// 0x1a4970 CLifePropertyStream::~CLifePropertyStream
CLifePropertyStream::~CLifePropertyStream() {
	// empty in original
}

// 0x1a4998 CLifePropertyStream::Initialise
void CLifePropertyStream::Initialise(void *pData, size_t length, struct CStringCollection *pStringCollection) {
	m_pData = pData;
	m_DataLength = length;
	m_pStringCollection = pStringCollection;
	Reset();
}

// 0x1a49c0 CLifePropertyStream::Reset
void CLifePropertyStream::Reset() {
	m_iCurrent = 0;
	int objects = *(int *)m_pData;
	m_pCurrent = (struct PropertyListHeader *)((int *)m_pData + 1);
	m_nObjects = objects;
}

// 0x1a49e0 CLifePropertyStream::NextObject
bool CLifePropertyStream::NextObject() {
	int next = m_iCurrent + 1;
	bool more = next < m_nObjects;
	m_iCurrent = next;
	if (more) {
		LifeProperties__CPropertyList list(m_pCurrent);
		m_pCurrent = list.GetNextListHeader();
	} else {
		m_pCurrent = nullptr;
	}
	return more;
}

// 0x1a4a58 CLifePropertyStream::GetVector3
bool CLifePropertyStream::GetVector3(char *pszName, struct MAv4 &property) {
	return GetGenericProperty(pszName, 0x11, &property, 0x10);
}

// 0x1a4a80 CLifePropertyStream::GetVector4
bool CLifePropertyStream::GetVector4(char *pszName, struct MAv4 &property) {
	return GetGenericProperty(pszName, 10, &property, 0x10);
}

// 0x1a4aa8 CLifePropertyStream::GetInteger
bool CLifePropertyStream::GetInteger(char *pszName, int &property) {
	return GetGenericProperty(pszName, 1, &property, 4);
}

// 0x1a4ad8 CLifePropertyStream::GetEnum
bool CLifePropertyStream::GetEnum(char *pszName, int &property) {
	return GetGenericProperty(pszName, 6, &property, 4);
}

// 0x1a4b00 CLifePropertyStream::GetLocalisedString
bool CLifePropertyStream::GetLocalisedString(char *pszName, struct LocalisedString &property) {
	int index;
	bool found = GetGenericProperty(pszName, 0x14, &index, 4);
	if (found) {
		{
			struct LocalisedString temp(index);
			property = temp;
		}
		property.SetMissionID(m_eventID);
	}
	return found;
}

// 0x1a4b80 CLifePropertyStream::GetFlags
bool CLifePropertyStream::GetFlags(char *pszName, int &property) {
	return GetGenericProperty(pszName, 9, &property, 4);
}

// 0x1a4ba8 CLifePropertyStream::GetScalar
bool CLifePropertyStream::GetScalar(char *pszName, float &property) {
	return GetGenericProperty(pszName, 2, &property, 4);
}

// 0x1a4bd0 CLifePropertyStream::GetBoolean
bool CLifePropertyStream::GetBoolean(char *pszName, bool &property) {
	return GetGenericProperty(pszName, 4, &property, 1);
}

// 0x1a4bf8 CLifePropertyStream::GetString
bool CLifePropertyStream::GetString(char *pszName, char *&property) {
	uint16 nStringId;
	bool found = GetGenericProperty(pszName, 3, &nStringId, 2);
	if (found) {
		property = m_pStringCollection->GetString(nStringId);
	}
	return found;
}

// 0x1a4c68 CLifePropertyStream::GetWireCollection
bool CLifePropertyStream::GetWireCollection(char *pszName, struct WireCollection &property) {
	struct PROPERTY *found = FindProperty(this, pszName);
	if (found == nullptr || found->type != 0x13) {
		return false;
	}
	int ident;
	memcpy(&ident, found + 1, 4);
	bool result = m_pWireManager->GetCollection(ident, property);
	property.m_owningNode.m_pPointer = g_nodeBeingInitialised.m_pPointer;
	return result;
}

// 0x1a4d78 CLifePropertyStream::GetScriptedCounter
bool CLifePropertyStream::GetScriptedCounter(char *pszName, struct ScriptedCounter &counter) {
	struct PROPERTY *found = FindProperty(this, pszName);
	if (found == nullptr || found->type != 1) {
		return false;
	}
	int index;
	memcpy(&index, found + 1, 4);
	struct ScriptedCounter temp = m_pScriptCounters->GetCounter(index);
	counter = temp;
	return true;
}

// 0x1a4e98 CLifePropertyStream::GetAudioClip
bool CLifePropertyStream::GetAudioClip(char *pszName, struct SAudioClipProperty &property) {
	return GetGenericProperty(pszName, 0xb, &property, 8);
}

// 0x1a4ec0 CLifePropertyStream::GetMatrix
bool CLifePropertyStream::GetMatrix(char *pszName, struct MAm4 &property) {
	return GetGenericProperty(pszName, 0x17, &property, 0x40);
}

// 0x1a4ee8 CLifePropertyStream::GetPrimitive
bool CLifePropertyStream::GetPrimitive(char *pszName, struct SPrimitiveData &property) {
	return GetGenericProperty(pszName, 0x18, &property, 0x10);
}

// 0x1a4f10 CLifePropertyStream::GetAssetID
bool CLifePropertyStream::GetAssetID(char *pszName, int &property) {
	return GetGenericProperty(pszName, 0x1c, &property, 4);
}

// 0x1a4f38 CLifePropertyStream::GetActorSet
bool CLifePropertyStream::GetActorSet(char *pszName, struct CActorSetCollection &property) {
	struct PROPERTY *found = FindProperty(this, pszName);
	if (found == nullptr || found->type != 1) {
		return false;
	}
	int ident;
	memcpy(&ident, found + 1, 4);
	return m_pActorSets.m_pPointer->GetCollection(ident, property);
}

// 0x1a5040 CLifePropertyStream::GetMD5Key
bool CLifePropertyStream::GetMD5Key(char *pszName, struct SMD5Key &property) {
	struct PROPERTY *found = FindProperty(this, pszName);
	if (found == nullptr) {
		return false;
	}
	const unsigned char *data = (const unsigned char *)(found + 1);
	struct SMD5Key temp;
	for (int i = 0; i < 16; i++) {
		temp.key[i] = data[i];
	}
	property = temp;
	return true;
}

// 0x1a5168 CLifePropertyStream::Initialise
void CLifePropertyStream::Initialise(int eventID, struct CStringCollection *pStringCollection, struct CWireCollectionManager *pWireManager, struct CScriptCounterCollection *pScriptCounters, struct CLifeActorFactory *pActors, struct CAutoPtr_CActorSets_int_ pActorSets) {
	m_pActorSets.m_pPointer = pActorSets.m_pPointer;
	m_eventID = eventID;
	m_pStringCollection = pStringCollection;
	m_pWireManager = pWireManager;
	m_pScriptCounters = pScriptCounters;
	m_pActorFactory = pActors;
}
