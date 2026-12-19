// STATUS: PORTED (CreateVehicle x2 discard paths now run the virtual destructors; tester gaps listed in the todo BLOCKED reason)
// note (retest 2026-12-11, ticked per OOB/PC-size policy; code matches asm): remaining FAILs are tester/PC-layout gaps: retest 2026-12-11: Draw 0x2fb4e8 rewritten (static sortedVehicleDrawList + guard) now PASS; 78 PASS / 7 FAIL: SetUpVehicleFactoryObjectBuffers, ~CVehicleManager, Initialise raw <bytes> buffers (PS2 vs PC struct sizes), ReleaseVehicleFactoryObjectFromBuffer m_lowestfree PS2 2192 port 1536 (2 trials), GetAnimatingPanelManager 1 trial unmappable return; not yet reviewed whether all are tester gaps
// bucket: manual   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

extern "C" int atexit(void (*function)(void));

// 0x2f8d98 SetUpVehicleFactoryObjectBuffers
void SetUpVehicleFactoryObjectBuffers() {
  cVehicleObjectBufferHolder *this_;
  
  if (gpVehicleObjectBufferHolder == (cVehicleObjectBufferHolder *)0x0) {
    this_ = (cVehicleObjectBufferHolder *)(operator_new(sizeof(cVehicleObjectBufferHolder),(char *)"z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleManager.cpp",0xe1));
    (this_->m_HandlingObjectBuffer).m_nobj = 0x20;
    (this_->m_VehicleProxyObjectBuffer).m_nobj = 6;
    (this_->m_SoundSpecificationObjectBuffer).m_nobj = 0xc;
    gpVehicleObjectBufferHolder = this_;
    (this_->m_VehicleObjectBuffer).m_pObjectBuffer = 0;
    (this_->m_VehicleObjectBuffer).m_ObjectInUse = (bool *)0x0;
    (this_->m_VehicleObjectBuffer).m_nobj = 0x20;
    (this_->m_VehicleObjectBuffer).m_ObjectSize = 0;
    (this_->m_VehicleObjectBuffer).m_BufferSize = 0;
    (this_->m_VehicleProxyObjectBuffer).m_pObjectBuffer = 0;
    (this_->m_VehicleProxyObjectBuffer).m_ObjectInUse = (bool *)0x0;
    (this_->m_VehicleProxyObjectBuffer).m_ObjectSize = 0;
    (this_->m_VehicleProxyObjectBuffer).m_BufferSize = 0;
    (this_->m_HandlingObjectBuffer).m_pObjectBuffer = 0;
    (this_->m_HandlingObjectBuffer).m_ObjectInUse = (bool *)0x0;
    (this_->m_HandlingObjectBuffer).m_ObjectSize = 0;
    (this_->m_HandlingObjectBuffer).m_BufferSize = 0;
    (this_->m_SpecificationObjectBuffer).m_pObjectBuffer = 0;
    (this_->m_SpecificationObjectBuffer).m_ObjectInUse = (bool *)0x0;
    (this_->m_SpecificationObjectBuffer).m_nobj = 0xc;
    (this_->m_SpecificationObjectBuffer).m_ObjectSize = 0;
    (this_->m_SpecificationObjectBuffer).m_BufferSize = 0;
    (this_->m_SoundSpecificationObjectBuffer).m_pObjectBuffer = 0;
    (this_->m_SoundSpecificationObjectBuffer).m_ObjectInUse = (bool *)0x0;
    (this_->m_SoundSpecificationObjectBuffer).m_ObjectSize = 0;
    (this_->m_SoundSpecificationObjectBuffer).m_BufferSize = 0;
    ((cVehicleObjectBufferHolder *)(this_))->cVehicleObjectBufferHolder::Initialise();
  }
  return;
}

// 0x2f8e58 ShutdownVehicleFactoryObjectBuffers
void ShutdownVehicleFactoryObjectBuffers() {
  cVehicleObjectBufferHolder *this_;
  
  this_ = gpVehicleObjectBufferHolder;
  if (gpVehicleObjectBufferHolder != nullptr) {
    ((cVehicleObjectBuffer *)(&gpVehicleObjectBufferHolder->m_SoundSpecificationObjectBuffer))->Shutdown();
    ((cVehicleObjectBuffer *)(&this_->m_SpecificationObjectBuffer))->Shutdown();
    ((cVehicleObjectBuffer *)(&this_->m_HandlingObjectBuffer))->Shutdown();
    ((cVehicleObjectBuffer *)(&this_->m_VehicleProxyObjectBuffer))->Shutdown();
    ((cVehicleObjectBuffer *)(&this_->m_VehicleObjectBuffer))->Shutdown();
    __builtin_delete(this_);
    gpVehicleObjectBufferHolder = nullptr;
  }
  return;
}

// 0x2f8ec0 cVehicleObjectBufferHolder::Initialise
void cVehicleObjectBufferHolder::Initialise() {
	const char *file = "z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cVehicleObjectBuffer.h";
	auto setup = [&](cVehicleObjectBuffer &buf, size_t objectsize) {
		buf.m_lowestfree = 0;
		if (buf.m_nobj != 0) {
			buf.m_ObjectInUse = (bool *)operator_new___(buf.m_nobj, const_cast<char *>(file), 0x3d);
			for (uint i = 0; i < buf.m_nobj; i++) {
				buf.m_ObjectInUse[i] = false;
			}
			buf.m_ObjectSize = objectsize;
			buf.m_pObjectBuffer = operator_new___(((objectsize * buf.m_nobj >> 4) + 1) * 0x10, const_cast<char *>(file), 0x41);
			buf.m_BufferSize = ((objectsize * buf.m_nobj >> 4) + 1) * 0x10;
		}
	};
	setup(m_VehicleObjectBuffer, sizeof_cvehicle);
	size_t proxysize = sizeof_catrailer;
	if (proxysize < sizeof_catruck) {
		proxysize = sizeof_catruck;
	}
	if (proxysize < sizeof_CTank) {
		proxysize = sizeof_CTank;
	}
	if (proxysize < sizeof_CTowTruck) {
		proxysize = sizeof_CTowTruck;
	}
	setup(m_VehicleProxyObjectBuffer, proxysize);
	size_t handlingsize = sizeof_ccarhandling;
	if (handlingsize <= sizeof_cbikehandling) {
		handlingsize = sizeof_cbikehandling;
	}
	setup(m_HandlingObjectBuffer, handlingsize);
	setup(m_SpecificationObjectBuffer, sizeof_cvehiclespecification);
	setup(m_SoundSpecificationObjectBuffer, sizeof_cvehiclesoundspecification);
}

// 0x2f9390 cVehicleObjectBufferHolder::ReleaseVehicleFactoryObjectFromBuffer
void cVehicleObjectBufferHolder::ReleaseVehicleFactoryObjectFromBuffer(void *pObj) {
	cVehicleObjectBuffer *buffers[] = {
		&m_VehicleObjectBuffer,
		&m_VehicleProxyObjectBuffer,
		&m_HandlingObjectBuffer,
		&m_SpecificationObjectBuffer,
		&m_SoundSpecificationObjectBuffer,
	};
	// PS2: all address maths is 32-bit (signed compares, wrapping adds, divu: x/0 = 0xffffffff),
	// done here on the offset of pObj from the buffer base.
	for (cVehicleObjectBuffer *buf : buffers) {
		uint8_t *base = (uint8_t *)buf->m_pObjectBuffer;
		uint8_t *ptr = (uint8_t *)pObj;
		if (base == nullptr || ptr < base) {
			continue;
		}
		int32_t d = (int32_t)(ptr - base);
		uint32_t size = (uint32_t)buf->m_ObjectSize;
		if (d > (int32_t)(uint32_t)buf->m_BufferSize) {
			continue;
		}
		uint32_t i = (size == 0) ? 0xffffffffu : (uint32_t)d / size;
		uint32_t eoff = i * size;
		while (i < buf->m_nobj) {
			if (!(d < (int32_t)eoff) && d < (int32_t)(eoff + size)) {
				buf->m_ObjectInUse[i] = false;
				if (i < buf->m_lowestfree) {
					buf->m_lowestfree = i;
				}
				return;
			}
			i++;
			eoff += size;
		}
	}
}

// 0x2f9728 cVehicleObjectBufferHolder::MakeVehicleFactoryObjectFromBuffer
void *cVehicleObjectBufferHolder::MakeVehicleFactoryObjectFromBuffer(EFactoryType type) {
	// Take the first free slot of a buffer (searching from m_lowestfree) and mark it in use.
	auto allocSlot = [](cVehicleObjectBuffer &buf) -> void * {
		if (buf.m_pObjectBuffer == nullptr) {
			return nullptr;
		}
		uint i = buf.m_lowestfree;
		uint8_t *slot = (uint8_t *)buf.m_pObjectBuffer + (size_t)i * buf.m_ObjectSize;
		while (i < buf.m_nobj) {
			if (!buf.m_ObjectInUse[i]) {
				buf.m_ObjectInUse[i] = true;
				buf.m_lowestfree = i + 1;
				return slot;
			}
			i++;
			slot += buf.m_ObjectSize;
		}
		return nullptr;
	};
	// Proxy objects (trailers, trucks...) are only handed out while a vehicle slot is still free.
	auto allocProxy = [&]() -> void * {
		bool vehicleSlotFree = false;
		if (m_VehicleObjectBuffer.m_pObjectBuffer != nullptr) {
			for (uint i = 0; i < m_VehicleObjectBuffer.m_nobj; i++) {
				if (!m_VehicleObjectBuffer.m_ObjectInUse[i]) {
					vehicleSlotFree = true;
					break;
				}
			}
		}
		if (!vehicleSlotFree) {
			return nullptr;
		}
		return allocSlot(m_VehicleProxyObjectBuffer);
	};
	void *pmemory = nullptr;
	switch (type) {
	case EFactoryType_VehicleSpecification:
		pmemory = allocSlot(m_SpecificationObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CVehicleSpecification(pmemory);
		}
		break;
	case EFactoryType_Bike_Handling:
		pmemory = allocSlot(m_HandlingObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CBikeHandling(pmemory);
		}
		break;
	case EFactoryType_VehicleSoundSpecification:
		pmemory = allocSlot(m_SoundSpecificationObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CVehicleSoundSpecification(pmemory);
		}
		break;
	case EFactoryType_Vehicle:
		pmemory = allocSlot(m_VehicleObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CVehicle(pmemory);
		}
		break;
	case EFactoryType_Car_Handling:
		pmemory = allocSlot(m_HandlingObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CCarHandling(pmemory);
		}
		break;
	case EFactoryType_ATrailer:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CATrailer(pmemory);
		}
		break;
	case EFactoryType_ATruck:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CATruck(pmemory);
		}
		break;
	case EFactoryType_TowTruck:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CTowTruck(pmemory);
		}
		break;
	case EFactoryType_Tank:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CTank(pmemory);
		}
		break;
	default:
		break;
	}
	return pmemory;
}

// 0x2f9eb8 cVehiclePreferredLoadManager::Step
void cVehiclePreferredLoadManager::Step(float time) {
	CIVehicleManager *manager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	if (m_state == ePushing) {
		bool done = false;
		if (m_pushee != tVehicleModelUID_Invalid) {
			if (manager->CIVehicleManager::NoInstancesRemaining(m_pushee)) {
				done = nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(m_pushee);
			}
		}
		if (done) {
			g_DebugDodgyVehicleUse = m_pushee;
			nVehicleGameSpoolingStubs__SignalReadyForPreferredLoad();
			Edge(eWaitingForPreferredRegistration);
			return;
		}
		bool required = false;
		if (m_pushee != tVehicleModelUID_Invalid) {
			required = manager->CIVehicleManager::IsRequired(m_pushee);
		}
		if (!required) {
			if (TimerStep(time)) {
				Edge(ePushing);
			}
			return;
		}
	} else {
		if (m_state != eWaiting) {
			return;
		}
		CVehicleManager *impl = manager->m_pI;
		if ((uint)(impl->m_Available.list.m_pNext - impl->m_Available.list.m_Stack) < 3 &&
		    !nVehicleGameSpoolingStubs__AnyRareVehicleIsLoadedAsPreferred()) {
			return;
		}
		if (!TimerStep(time)) {
			return;
		}
	}
	Edge(ePushing);
}

// 0x2fa020 cVehiclePreferredLoadManager::FindVehicleToPush
void cVehiclePreferredLoadManager::FindVehicleToPush() {
	tVehicleModelUID buffy[12];
	CIVehicleManager *manager = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	uint num = ((CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1])->GetLoadedVehiclesList(buffy, 0xc);
	if (num == 0) {
		return;
	}
	// Age (seconds) of the pending request that would bring in 'model', or 0 if there is none.
	auto requestAge = [&](tVehicleModelUID model) -> float {
		CVehicleManager__tRequestList *list = &manager->m_pI->m_Available;
		uint idx = list->FindIncoming(model);
		return idx == 0xffffffff ? 0.0f : list->list.m_Stack[idx].age;
	};
	CVehicleManager__tRequestList *available = &manager->m_pI->m_Available;
	uint youngest = available->FindYoungestRequest();
	tVehicleModelUID notme = tVehicleModelUID_Invalid;
	if (youngest != 0xffffffff) {
		notme = available->list.m_Stack[youngest].incoming;
	}
	for (uint i = 0; i < num; i++) {
		if (notme == buffy[i]) {
			continue;
		}
		if (manager->CIVehicleManager::IsRequired(buffy[i])) {
			continue;
		}
		if (manager->CIVehicleManager::IsNominated(buffy[i])) {
			continue;
		}
		if (manager->CIVehicleManager::NoInstancesRemaining(buffy[i]) &&
		    nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(buffy[i])) {
			if (3.0f < requestAge(buffy[i])) {
				SetPushingVehicle(buffy[i]);
				return;
			}
		}
	}
	tVehicleModelUID gamechoice = nVehicleGameSpoolingStubs__GameNominateVehicleToPush(buffy, num, notme);
	bool usegamechoice = false;
	if (gamechoice != tVehicleModelUID_Invalid && notme != gamechoice && m_pushee != gamechoice) {
		if ((gamechoice >> 0xc & 0xf) == 0 ||
		    nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(gamechoice)) {
			usegamechoice = 3.0f < requestAge(gamechoice);
		}
	}
	if (usegamechoice) {
		SetPushingVehicle(gamechoice);
		return;
	}
	float rnd = manager->CIVehicleManager::GetRandom();
	uint r = (uint)(int)floorf(rnd * (float)num) % num;
	uint rch = r;
	do {
		if (!manager->CIVehicleManager::IsRequired(buffy[r]) && !manager->CIVehicleManager::IsNominated(buffy[r]) &&
		    notme != buffy[r]) {
			// the original tests the age of 'gamechoice' here, not of the candidate
			if (3.0f < requestAge(gamechoice)) {
				SetPushingVehicle(buffy[r]);
				return;
			}
		}
		r = (r + 1) % num;
	} while (r != rch);
	SetPushingVehicle(tVehicleModelUID_Invalid);
}

// 0x2fa3c8 CVehicleManager::~CVehicleManager
CVehicleManager::~CVehicleManager() {
	ShutdownVehicleSpooling();
	if (m_vVehicles.m_size != 0) {
		size_t i = 0;
		do {
			SVehicleData &data = m_vVehicles.m_array[i];
			if (data.bHasVultures) {
				FeedTheVultures(CAutoPtr_const_IVehicle_int_{data.piVehicle.m_pPointer});
			}
			void_DeleteVehicle_IHandlingInternal__IVehicle_(data.piHandling, data.piVehicle);
			i++;
		} while (i != m_vVehicles.m_size);
	}
	while (m_FreeHolders.m_pNext - m_FreeHolders.m_Stack != 0) {
		void *holder = m_FreeHolders.m_pNext[-1];
		if (holder != nullptr) {
			__builtin_vec_delete(holder);
		}
		m_FreeHolders.m_pNext--;
	}
	for (int i = 0; i < 2; i++) {
		while (m_FreeModels[i].m_pNext - m_FreeModels[i].m_Stack != 0) {
			cQuadDecalBucket *bucket = m_FreeModels[i].m_pNext[-1];
			if (bucket != nullptr) {
				bucket->~cQuadDecalBucket();
				__builtin_delete(bucket);
			}
			m_FreeModels[i].m_pNext--;
		}
		if (m_piVRTMMC[i].m_pPointer != nullptr) {
			CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleManager.cpp"), 0x5b8);
			IModelContainer *container = m_piVRTMMC[i].m_pPointer;
			new (task) CDeleteRuntimeModelContainer();
			task->m_piContainer.m_pPointer = container;
			container->UnRegisterData();
			((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
			m_piVRTMMC[i].m_pPointer = nullptr;
		}
	}
	if (_7hamster_g_aSingletons[0x6c] != nullptr) {
		((CISFXServer *)_7hamster_g_aSingletons[0x6c])->CISFXServer::VehicleManagerShutdownNotice();
	}
	m_pref.SetPushingVehicle(tVehicleModelUID_Invalid);
	m_WheelPairs.Shutdown();
	m_AnimatingPanelManagers.Shutdown();
	m_CollisionShapeHolders.Shutdown();
	m_MovingPartHolders.Shutdown();
	m_DamageSectionHolders.Shutdown();
}

// 0x2fa7b8 CVehicleManager::Initialise
void CVehicleManager::Initialise() {
	static const ushort containerIDs[2] = {0x43d, 0x43e};
	const char *managerFile = "z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleManager.cpp";
	const char *bufferFile = "z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cVehicleObjectBuffer.h";
	VehicleDayNightCycleStubs__Reset();
	nVehicleCollisionRecords__ResetCollisionRecords();
	m_PanelMultiTokens = 10;
	m_pref.m_pushee = tVehicleModelUID_Invalid;
	m_HighRequests.list.m_pNext = m_HighRequests.list.m_Stack;
	m_LowRequests.list.m_pNext = m_LowRequests.list.m_Stack;
	m_Available.list.m_pNext = m_Available.list.m_Stack;
	m_pref.m_state = eWaiting;
	m_pref.m_timer = 0.0f;
	m_MultisInUse = 0;
	m_bMultiLock = false;
	m_DrawHigh = 0;
	m_Rand.m_index = 0;
	int seed = 1;
	for (int i = 0; i < 17; i++) {
		m_Rand.m_state[i] = seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0; i < 20; i++) {
		m_Rand.asInt32();
	}
	for (int i = 0; i < 3; i++) {
		void *holder = operator_new___(((sizeof_sbulletholder >> 4) + 1) * 0x10, const_cast<char *>(managerFile), 0x631);
		*m_FreeHolders.m_pNext = holder;
		m_FreeHolders.m_pNext++;
	}
	auto setup = [&](cVehicleObjectBuffer &buf, size_t objectsize) {
		buf.m_lowestfree = 0;
		if (buf.m_nobj != 0) {
			buf.m_ObjectInUse = (bool *)operator_new___(buf.m_nobj, const_cast<char *>(bufferFile), 0x3d);
			for (uint i = 0; i < buf.m_nobj; i++) {
				buf.m_ObjectInUse[i] = false;
			}
			buf.m_ObjectSize = objectsize;
			buf.m_pObjectBuffer = operator_new___(((objectsize * buf.m_nobj >> 4) + 1) * 0x10, const_cast<char *>(bufferFile), 0x41);
			buf.m_BufferSize = ((objectsize * buf.m_nobj >> 4) + 1) * 0x10;
		}
	};
	setup(m_DamageSectionHolders, sizeof_cdamagesectionholder);
	setup(m_MovingPartHolders, sizeof_cmovingpartholder);
	setup(m_CollisionShapeHolders, sizeof_cmutablecollisionshape);
	setup(m_AnimatingPanelManagers, sizeof_canimatingpanelmanager);
	setup(m_WheelPairs, sizeof(sWheelPair));
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	for (int i = 0; i < 2; i++) {
		SRTModel createmodel;
		m_piVRTMMC[i].m_pPointer = nullptr;
		m_FreeModels[i].m_pNext = m_FreeModels[i].m_Stack;
		createmodel.nNumRTModels = i == 1 ? 4 : 0x10;
		createmodel.eType = ST_QUAD_LIST;
		createmodel.nModelContainerID = containerIDs[i];
		createmodel.nNumVerticesPerRTModel = 0x40;
		createmodel.hMaterial.handle_m = i == 0 ? 0x3b000a : 0x3b000c;
		PI_MATERIAL_HANDLE hMat = createmodel.hMaterial;
		m_piVRTMMC[i].m_pPointer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &createmodel).m_pPointer;
		if (m_piVRTMMC[i].m_pPointer != nullptr) {
			int numModels = i == 1 ? 4 : 0x10;
			for (int n = 0; n < numModels; n++) {
				PI_MODEL_HANDLE hModel;
				hModel.handle_m = (uint)containerIDs[i] << 0x10 | n;
				void *mem = operator_new(sizeof(cQuadDecalBucket), const_cast<char *>(managerFile), 0x691);
				cQuadDecalBucket *bucket = new (mem) cQuadDecalBucket(0x10, hModel, hMat, m_piVRTMMC[i], nullptr);
				*m_FreeModels[i].m_pNext = bucket;
				m_FreeModels[i].m_pNext++;
			}
		}
	}
	StartupVehicleSpooling();
}

// 0x2faec8 CVehicleManager::GetNearbyVehicles
unsigned int CVehicleManager::GetNearbyVehicles(struct MAv4 &v4Position, struct CAutoPtr_IVehicle_int_ *pVehicles, unsigned int nMaxVehiclesToReturn, float fRadius) {
	TVehicleAndDistanceVector vDistances;
	vDistances.m_size = 0;
	float radiusSquared = fRadius * fRadius;
	for (size_t i = 0; i != m_vVehicles.m_size; i++) {
		IVehicle *vehicle = m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (vehicle == nullptr) {
			continue;
		}
		MAv4 position = vehicle->GetPosition();
		float dx = AP_F4(position.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dz = AP_F4(position.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float distanceSquared = dx * dx + dz * dz;
		if (fRadius == 0.0f || distanceSquared < radiusSquared) {
			SVehicleAndDistance entry;
			entry.piVehicle.m_pPointer = vehicle;
			entry.fDistanceSquared = distanceSquared;
			// first element that is further away than the new one (keeps the list sorted by distance)
			SVehicleAndDistance *at = &vDistances.m_array[0];
			SVehicleAndDistance *end = at + vDistances.m_size;
			while (at != end && !(entry.fDistanceSquared < at->fDistanceSquared)) {
				at++;
			}
			if (vDistances.m_size == nMaxVehiclesToReturn) {
				if (at != end) {
					vDistances.m_size = vDistances.m_size - 1;
					vDistances.insert(at, entry);
				}
			} else {
				vDistances.insert(at, entry);
			}
		}
	}
	for (size_t i = 0; i != vDistances.m_size; i++) {
		pVehicles[i] = vDistances.m_array[i].piVehicle;
	}
	return vDistances.m_size;
}

// 0x2fb0b0 CVehicleManager::Step
void CVehicleManager::Step() {
	uint &stepcount = CVehicleManager__Step__stepcount;   // 0x40b66c: the game's static (divu: unsigned)
	garage_store__SaveModVehicleFelonyToSlot();
	if (m_vHitlist.m_size != 0) {
		int attempts = 0x1f;
		while (true) {
			CAutoPtr_IVehicle_int_ piVehicle = m_vHitlist.m_array[m_vHitlist.m_size - 1];
			nVehicleGameSpoolingStubs__Game_EmergencyGetRidOfVehicle(piVehicle);
			// remove every entry for this vehicle (swap-with-last)
			for (int idx = (int)m_vHitlist.m_size - 1; idx >= 0; idx--) {
				if (m_vHitlist.m_array[idx].m_pPointer == piVehicle.m_pPointer) {
					m_vHitlist.m_array[idx] = m_vHitlist.m_array[m_vHitlist.m_size - 1];
					m_vHitlist.m_size = m_vHitlist.m_size - 1;
				}
			}
			attempts--;
			if (m_vHitlist.m_size == 0 || attempts == 0) {
				break;
			}
		}
	}
	for (size_t i = 0; i != m_vVehicles.m_size; i++) {
		IVehicle *vehicle = m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (vehicle != nullptr) {
			vehicle->Step(0);   // vtable slot 16 (0x80/0x84): CVehicle::Step(uint)
		}
	}
	UpdateSpoolingFun();
	m_HighRequests.AgeRequests(0.008333334f);
	m_LowRequests.AgeRequests(0.008333334f);
	m_Available.AgeRequests(0.008333334f);
	uint i = (uint)(m_Available.list.m_pNext - m_Available.list.m_Stack);
	while (i != 0) {
		i--;
		tVehicleModelUID type = m_Available.list.m_Stack[i].incoming;
		if (!((CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1])->IsVehicleLoaded(type) || IsNominated(type)) {
			m_Available.RemoveRequest(i);
		}
		if (((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->SpoolableResourceManager::IsRequiredEntity(SpooledPackageType_Vehicles, (SpooledEntryID)type) != 0) {
			m_Available.RemoveRequest(i);
		}
	}
	m_pref.Step(0.008333334f);
	uint phase = stepcount % 0x78u;
	stepcount = stepcount + 1;
	if (phase == 0) {
		nCVehicleDebug__UpdateVehicleDebug();
	}
}

// 0x2fb338 CVehicleManager::InformOfDeletion
bool CVehicleManager::InformOfDeletion(struct CAutoPtr_IInformOnDeletion_int_ piInformee, struct CAutoPtr_const_IVehicle_int_ piSubject, uint id) {
	if (m_vVultures.m_size < 0x40) {
		for (size_t i = 0; i != m_vVehicles.m_size; i++) {
			SVehicleData &data = m_vVehicles.m_array[i];
			if (data.piVehicle.m_pPointer == piSubject.m_pPointer) {
				data.bHasVultures = true;
				sVultureData &vulture = m_vVultures.m_array[m_vVultures.m_size];
				vulture.piVehicle.m_pPointer = piSubject.m_pPointer;
				vulture.piVulture.m_pPointer = piInformee.m_pPointer;
				vulture.IODid = id;
				m_vVultures.m_size = m_vVultures.m_size + 1;
				return true;
			}
		}
	}
	return false;
}

// 0x2fb3f8 CVehicleManager::CancelInformOfDeletion
bool CVehicleManager::CancelInformOfDeletion(struct CAutoPtr_IInformOnDeletion_int_ piInformee, struct CAutoPtr_const_IVehicle_int_ piSubject, uint id) {
	for (size_t n = m_vVultures.m_size; n != 0; n--) {
		sVultureData &vulture = m_vVultures.m_array[n - 1];
		if (vulture.piVehicle.m_pPointer == piSubject.m_pPointer && vulture.piVulture.m_pPointer == piInformee.m_pPointer &&
		    vulture.IODid == id) {
			// swap-with-last removal
			vulture = m_vVultures.m_array[m_vVultures.m_size - 1];
			m_vVultures.m_size = m_vVultures.m_size - 1;
		}
	}
	return true;
}

// 0x2fb4a8 __tcf_0
// same signature as 0x113370 (__tcf_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x2fb4e8 CVehicleManager::Draw
void CVehicleManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piDraw) {
	// Hand-written from the asm (0x2fb4e8). Vehicles of rendering priority 1..2 draw first; the rest
	// draw nearest-first (squared distance to the camera), skipping those behind the camera unless
	// the camera is inside their bounding radius (compared against the squared distance, as on the
	// PS2). The PS2 sorts through a function-local static fuz::fixed_list (sortedVehicleDrawList),
	// cleared on entry (the dpl.h global CVehicleManager__Draw__sortedVehicleDrawList, as on the PS2).
	this->m_DrawHigh = 0;
	for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		uint32 p = (uint32)v->GetRenderingPriority();
		if (p <= 2 && p != 0) {
			this->m_vVehicles.m_array[k].piVehicle.m_pPointer->Draw(piDraw);
		}
	}
	float facing[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	float campos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
	GameCamera *gc = GameCamera::GetInstance();
	if (gc != nullptr) {
		MAm4 m = gc->GetCameraMatrix();
		const float *c2 = AP_F4(m.m_Matrix.col[2]);
		const float *c3 = AP_F4(m.m_Matrix.col[3]);
		for (int c = 0; c < 4; c++) {
			facing[c] = c2[c] * -1.0f;
			campos[c] = c3[c];
		}
	}
	// Function-local static fuz::fixed_list<pair<float,CAutoPtr<IVehicle>>,32> (0x4851f8).
	auto &list = CVehicleManager__Draw__sortedVehicleDrawList;
	auto &alloc = list.m_allocator;
	struct fixed_list_node_pointers *end = &list.m_end;
	if (CVehicleManager__Draw__sortedVehicleDrawList__guard == 0) {
		list.m_end.prev = end;
		CVehicleManager__Draw__sortedVehicleDrawList__guard = 1;
		alloc.m_num_freed = 0;
		alloc.m_size = 0;
		alloc.m_next_free = reinterpret_cast<struct fixed_list_node_pointers *>(&alloc.m_array[0]);
		list.m_end.next = end;
		atexit(__tcf_0);
	}
	// Inlined clear(): pop_back m_size times, pushing each node onto the free list (linked via prev).
	for (size_t left = alloc.m_size; left != 0; left--) {
		struct fixed_list_node_pointers *node = list.m_end.prev;
		struct fixed_list_node_pointers *prev = node->prev;
		node->prev = alloc.m_next_free;
		alloc.m_next_free = node;
		alloc.m_num_freed++;
		alloc.m_size--;
		prev->next = end;
		list.m_end.prev = prev;
	}
	for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		uint32 p = (uint32)v->GetRenderingPriority();
		if (p <= 2 && p != 0) {
			continue;
		}
		MAv4 pos = v->GetPosition();
		const float *pp = AP_F4(pos.m_Vector);
		float d[4] = {pp[0] - campos[0], pp[1] - campos[1], pp[2] - campos[2], pp[3] - campos[3]};
		float dot = d[0] * facing[0];
		dot = dot + d[1] * facing[1];
		dot = dot + d[2] * facing[2];
		dot = dot + d[3] * facing[3];
		float d2 = d[0] * d[0];
		d2 = d2 + d[1] * d[1];
		d2 = d2 + d[2] * d[2];
		d2 = d2 + d[3] * d[3];
		if (!(0.0f < dot)) {
			if (!(d2 < v->GetBoundingRadius())) {
				continue;
			}
		}
		// Sorted insert: before the first node whose distance is not below d2. (The PS2 also reads
		// a "distance" past m_end when it reaches the end, but stops there either way.)
		struct fixed_list_node_pointers *it = list.m_end.next;
		while (it != end && reinterpret_cast<struct fixed_list_node_pair_float_hamster__CAutoPtr_IVehicle_int____ *>(it)->value.first < d2) {
			it = it->next;
		}
		struct fixed_list_node_pair_float_hamster__CAutoPtr_IVehicle_int____ *node =
		    reinterpret_cast<struct fixed_list_node_pair_float_hamster__CAutoPtr_IVehicle_int____ *>(alloc.m_next_free);
		if (alloc.m_num_freed != 0) {
			struct fixed_list_node_pointers *nextFree = node->pointers.prev;
			node->value.first = d2;
			node->value.second.m_pPointer = v;
			alloc.m_next_free = nextFree;
			alloc.m_num_freed--;
		} else {
			node->value.first = d2;
			node->value.second.m_pPointer = v;
			alloc.m_next_free = reinterpret_cast<struct fixed_list_node_pointers *>(node + 1);
		}
		alloc.m_size++;
		struct fixed_list_node_pointers *before = it->prev;
		node->pointers.next = it;
		node->pointers.prev = before;
		it->prev = &node->pointers;
		before->next = &node->pointers;
	}
	for (struct fixed_list_node_pointers *n = list.m_end.next; n != end; n = n->next) {
		reinterpret_cast<struct fixed_list_node_pair_float_hamster__CAutoPtr_IVehicle_int____ *>(n)->value.second.m_pPointer->Draw(piDraw);
	}
}

// 0x2fb940 CVehicleManager::CreateVehicle
struct CAutoPtr_IVehicle_int_ CVehicleManager::CreateVehicle(tVehicleModelUID eType, struct MAv4 position, MAreal fHeading, bool bsnapterrain, bool bsnapphysics, bool bnetworkpublish) {
	// Hand-written from the asm (0x2fb940). Orientation is a quaternion about an axis (world up by
	// default; the terrain or physics hit normal when snapping) by fHeading, built with the VU0
	// sine/cosine microprograms (vcallms 0x478 / 0x530).
	CAutoPtr_IVehicle_int_ none = {nullptr};
	float half = fHeading * 0.5f;
	float s = vu0_sin(half);
	float c = vu0_cos(half);
	float pos[4];
	memcpy(pos, AP_F4(position.m_Vector), sizeof(pos));
	MAq q;
	float *qf = AP_F4(q.m_Quaternion);
	qf[0] = 0.0f; qf[1] = vu0_add(0.0f, s); qf[2] = 0.0f; qf[3] = c;   // vaddx.y vf0+ (asm 0x2fb9e4)
	auto axisQuat = [&](const float axis[4]) {
		float l2 = axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2];
		float rs = 1.0f / __builtin_sqrtf(l2);   // vrsqrt
		float n[4] = {axis[0] * rs, axis[1] * rs, axis[2] * rs, axis[3] * rs};
		float ss = vu0_sin(half);
		float cc = vu0_cos(half);
		qf[0] = n[0] * ss; qf[1] = n[1] * ss; qf[2] = n[2] * ss; qf[3] = cc;
	};
	auto stuff = this->CreateUninitialisedVehicle(eType);
	IHandlingInternal *hand = stuff.second.first.m_pPointer;
	IVehicle *veh = stuff.first.m_pPointer;
	CVehicleSpecification *spec = (CVehicleSpecification *)stuff.second.second.m_pPointer;
	// asm 0x2fbe1c: each factory object is destroyed through its virtual destructor (vtable slot 1,
	// in-charge 2: no delete) before its buffer is given back.
	auto discard = [&]() {
		if (hand != nullptr) {
			hand->~IHandlingInternal();
			if (gpVehicleObjectBufferHolder != nullptr) {
				gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(hand);
			}
		}
		if (veh != nullptr) {
			veh->~IVehicle();
			if (gpVehicleObjectBufferHolder != nullptr) {
				gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(veh);
			}
		}
	};
	if (hand == nullptr || veh == nullptr || spec == nullptr) {
		discard();
		return none;
	}
	float waterY = 0.0f;
	bool onWater = false;
	bool snapPhysics = true;
	if (spec->GetHandlingType() == (EFactoryType)0x13f) {   // boat
		float fWaterHeight = 0.0f;
		float seaLevel = 0.0f;
		MAv2 at;
		at.m_Vector.v[0] = vu0_add(0.0f, pos[0]);   // vadd vf0+ (asm 0x2fba5c)
		at.m_Vector.v[1] = vu0_add(0.0f, pos[2]);
		CWaterManager *water = (CWaterManager *)_7hamster_g_aSingletons[0x41];
		if (water->IsWaterPresent(at, fWaterHeight)) {
			seaLevel = ((CWaterManager *)_7hamster_g_aSingletons[0x41])->GetSeaLevel();
		}
		if (__builtin_fabsf(pos[1] - seaLevel) <= 10.0f) {
			waterY = seaLevel;
			onWater = true;
		}
	}
	if (bsnapterrain) {
		STerrainInformation *pResult = nullptr;
		MAv4 where;
		memcpy(AP_F4(where.m_Vector), pos, sizeof(pos));
		((CTerrainSearch *)_7hamster_g_aSingletons[0x5b])->GetTerrainInformation(where, pResult);
		float rh = spec->GetRestHeight(true);
		if (__builtin_fabsf(pos[1] - pResult->fHeight) <= 10.0f) {
			pos[1] = pResult->fHeight;
			const float *nrm = AP_F4(pResult->v4Normal.m_Vector);
			for (int k = 0; k < 4; k++) {
				pos[k] = pos[k] + nrm[k] * rh;
			}
			float axis[4] = {vu0_add(0.0f, nrm[0]), vu0_add(0.0f, nrm[1]), vu0_add(0.0f, nrm[2]), 0.0f};   // vadd vf0+ (asm 0x2fbb84)
			axisQuat(axis);
			snapPhysics = false;
		}
	}
	if (bsnapphysics && snapPhysics) {
		PHLineCollisionParameters params;
		memset(&params, 0, sizeof(params));
		params.exclude = nullptr;
		float *pt = AP_F4(params.point.m_Vector);
		// vadd vf0+ (asm 0x2fbc30)
		pt[0] = vu0_add(0.0f, pos[0]); pt[1] = pos[1] + 1.0f; pt[2] = vu0_add(0.0f, pos[2]); pt[3] = 0.0f;
		float *dir = AP_F4(params.direction.m_Vector);
		dir[0] = 0.0f; dir[1] = -1.0f; dir[2] = 0.0f; dir[3] = 0.0f;
		params.length = 6.0f;
		params.lineCheck = 0x20;
		PHLineCollisionResult result;
		memset(&result, 0, sizeof(result));
		phLineCollision(g_physics_engine, &params, &result, 1, 0.0f, nullptr, nullptr, 4);
		if ((int)result.result == 2) {
			pos[1] = (pos[1] + 1.0f) - result.intercept;
			const float *nrm = AP_F4(result.normal.m_Vector);
			float n2[4] = {nrm[0], nrm[1], nrm[2], 0.0f};
			float rh = spec->GetRestHeight(true);
			for (int k = 0; k < 4; k++) {
				pos[k] = pos[k] + n2[k] * rh;
			}
			axisQuat(nrm);
		}
	}
	if (onWater && pos[1] < waterY) {
		pos[1] = waterY;
		float up[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		axisQuat(up);
	}
	MAv4 finalPos;
	memcpy(AP_F4(finalPos.m_Vector), pos, sizeof(pos));
	if (hand->Initialise(finalPos, q, stuff.second.second) != true) {
		discard();
		return none;
	}
	veh->Initialise(CAutoPtr_IHandling_int_{(IHandling *)hand}, stuff.second.second);
	SVehicleData &slot = this->m_vVehicles.m_array[this->m_vVehicles.m_size];
	slot.piVehicle.m_pPointer = veh;
	slot.piHandling.m_pPointer = hand;
	slot.bHasVultures = false;
	this->m_vVehicles.m_size = this->m_vVehicles.m_size + 1;
	hand->SetVehicle(CAutoPtr_IVehicle_int_{veh});
	veh->SetNetworkHandle(0);
	if (bnetworkpublish) {
		// PublishVehicle(veh): empty on the PS2 (Network/D4RemoveNetwork.cpp), not declared for the PC
	}
	return stuff.first;
}

// 0x2fbf88 CVehicleManager::CreateVehicle
struct CAutoPtr_IVehicle_int_ CVehicleManager::CreateVehicle(void *pData, tVehicleModelUID eType) {
	// Hand-written from the asm (0x2fbf88). pData is a creation blob: three self-relative uint16
	// offsets at +2/+4/+6 (0xffff = absent) must all be present.
	CAutoPtr_IVehicle_int_ none = {nullptr};
	char *blob = (char *)pData;
	auto section = [blob](int at) -> char * {
		uint16 off;
		memcpy(&off, blob + at, 2);
		return off == 0xffff ? nullptr : blob + off;
	};
	bool valid = false;
	if (section(2) != nullptr && section(4) != nullptr && section(6) != nullptr) {
		valid = true;
	}
	if (!valid) {
		return none;
	}
	auto stuff = this->CreateUninitialisedVehicle(eType);
	IHandlingInternal *hand = stuff.second.first.m_pPointer;
	IVehicle *veh = stuff.first.m_pPointer;
	// asm 0x2fc04c: each factory object is destroyed through its virtual destructor (vtable slot 1,
	// in-charge 2: no delete) before its buffer is given back.
	auto discard = [&]() {
		if (hand != nullptr) {
			hand->~IHandlingInternal();
			if (gpVehicleObjectBufferHolder != nullptr) {
				gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(hand);
			}
			stuff.second.first.m_pPointer = nullptr;
		}
		if (veh != nullptr) {
			veh->~IVehicle();
			if (gpVehicleObjectBufferHolder != nullptr) {
				gpVehicleObjectBufferHolder->ReleaseVehicleFactoryObjectFromBuffer(veh);
			}
			stuff.first.m_pPointer = nullptr;
		}
	};
	if (hand == nullptr || veh == nullptr || stuff.second.second.m_pPointer == nullptr) {
		discard();
		return none;
	}
	if (hand->Initialise(pData, stuff.second.second) != true) {
		discard();
		return none;
	}
	veh->Initialise(pData, CAutoPtr_IHandling_int_{(IHandling *)hand}, stuff.second.second);
	SVehicleData &slot = this->m_vVehicles.m_array[this->m_vVehicles.m_size];
	slot.piVehicle.m_pPointer = veh;
	slot.piHandling.m_pPointer = hand;
	slot.bHasVultures = false;
	this->m_vVehicles.m_size = this->m_vVehicles.m_size + 1;
	hand->SetVehicle(CAutoPtr_IVehicle_int_{veh});
	return stuff.first;
}

// 0x2fc200 CVehicleManager::DeleteObject
void CVehicleManager::DeleteObject(struct CAutoPtr_const_IVehicle_int_ &rpiVehicle) {
	// Hand-written from the asm (0x2fc200). RemoveVehicle (Network/D4RemoveNetwork.cpp, 0x1eea68) is an
	// empty function on the PS2 and is not declared for the PC: only its argument is still evaluated.
	CAutoPtr_const_IVehicle_int_ rpiVI = rpiVehicle;
	SVehicleData *begin = &this->m_vVehicles.m_array[0];
	SVehicleData *end = begin + this->m_vVehicles.m_size;
	SVehicleData *it = begin;
	while (it != end && (const IVehicle *)it->piVehicle.m_pPointer != rpiVI.m_pPointer) {
		it++;
	}
	if (it == begin + this->m_vVehicles.m_size) {
		return;
	}
	(void)it->piVehicle.m_pPointer->GetNetworkHandle();   // RemoveVehicle(handle): no-op
	IVehicle *gone = it->piVehicle.m_pPointer;
	for (int32 i = (int32)this->m_vHitlist.m_size - 1; i >= 0; i--) {
		if (this->m_vHitlist.m_array[i].m_pPointer == gone) {
			this->m_vHitlist.m_array[i] = this->m_vHitlist.m_array[this->m_vHitlist.m_size - 1];
			this->m_vHitlist.m_size = this->m_vHitlist.m_size - 1;
		}
	}
	CAutoPtr_IHandlingInternal_int_ rpiHandling = it->piHandling;
	if (it->bHasVultures) {
		this->FeedTheVultures(rpiVI);
	}
	// erase: shift the following entries down
	if (it != begin + this->m_vVehicles.m_size) {
		size_t idx = (size_t)(it - begin);
		for (size_t k = idx; k + 1 < this->m_vVehicles.m_size; k++) {
			this->m_vVehicles.m_array[k] = this->m_vVehicles.m_array[k + 1];
		}
	}
	this->m_vVehicles.m_size = this->m_vVehicles.m_size - 1;
	rpiVehicle.m_pPointer = nullptr;
	void_DeleteVehicle_IHandlingInternal__IVehicle_(rpiHandling, rpiVI);
}

// 0x2fc3f0 CVehicleManager::CreateUninitialisedVehicle
struct pair_hamster__CAutoPtr_IVehicle_int__pair_hamster__CAutoPtr_IHandlingInternal_int__hamster__CAutoPtr_const_IVehicleSpecification_int_____ CVehicleManager::CreateUninitialisedVehicle(tVehicleModelUID &eType) {
	// Hand-written from the asm (0x2fc3f0).
	pair_hamster__CAutoPtr_IVehicle_int__pair_hamster__CAutoPtr_IHandlingInternal_int__hamster__CAutoPtr_const_IVehicleSpecification_int_____ result;
	result.first.m_pPointer = nullptr;
	result.second.first.m_pPointer = nullptr;
	result.second.second.m_pPointer = nullptr;
	IVehicleSpecification *spec = ((IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1])->GetVehicleSpecification(eType).m_pPointer;
	if (spec == nullptr) {
		return result;
	}
	CVehicleSpecification *cspec = (CVehicleSpecification *)spec;
	eType = cspec->GetVehicleType();
	if (this->IsDeprecated(eType) && (int)this->m_pref.m_state == 2) {
		return result;
	}
	if (phObjectFindFree(g_physics_engine) != 2) {
		return result;
	}
	EFactoryType objType = cspec->GetObjectType();
	void *veh = gpVehicleObjectBufferHolder != nullptr ? gpVehicleObjectBufferHolder->MakeVehicleFactoryObjectFromBuffer(objType) : nullptr;
	EFactoryType handlingType = cspec->GetHandlingType();
	void *hand = gpVehicleObjectBufferHolder != nullptr ? gpVehicleObjectBufferHolder->MakeVehicleFactoryObjectFromBuffer(handlingType) : nullptr;
	result.second.first.m_pPointer = (IHandlingInternal *)hand;
	result.second.second.m_pPointer = spec;
	result.first.m_pPointer = (IVehicle *)veh;
	return result;
}

// 0x2fc548 CVehicleManager::GetMultibody
PHmulti *CVehicleManager::GetMultibody(struct CAutoPtr_IVehicle_int_ piVehicle, PHobject *pObj) {
	// Hand-written from the asm (0x2fc548): at most two multibodies at once; when none is free, a
	// vehicle of lower physics priority is asked to dissolve its own.
	if (this->m_bMultiLock) {
		return nullptr;
	}
	eVehicleControl pri = piVehicle.m_pPointer->GetPhysicsPriority();
	PHmulti *pMulti = nullptr;
	if (this->m_MultisInUse < 2) {
		phObjectMakeMulti(pObj, &pMulti);
	}
	if (pMulti != nullptr) {
		this->m_MultisInUse = this->m_MultisInUse + 1;
		return pMulti;
	}
	for (size_t i = 0; i < this->m_vVehicles.m_size; i++) {
		IVehicle *v = this->m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		if ((uint32)pri < (uint32)v->GetPhysicsPriority() && v->DissolveMulti(false)) {
			break;
		}
	}
	if (this->m_MultisInUse < 2) {
		phObjectMakeMulti(pObj, &pMulti);
	}
	if (pMulti == nullptr) {
		return nullptr;
	}
	this->m_MultisInUse = this->m_MultisInUse + 1;
	return pMulti;
}

// 0x2fc6c8 CVehicleManager::GetBulletholeRTModel
struct cQuadDecalBucket *CVehicleManager::GetBulletholeRTModel(eVehicleRTModel type, eVehicleControl unused1, struct CAutoPtr_IVehicle_int_ unused2, struct MAv4 &pos) {
	// Hand-written from the asm (0x2fc6c8): pop a free decal bucket; when none is left, the vehicle
	// holding run-time models that is furthest from pos gives one back first.
	cFixedStack_cQuadDecalBucket___16_ &stack = this->m_FreeModels[type];
	// PS2: (bytes >> 2) of the unsigned byte difference, then a signed > 0 test
	auto count = [&stack]() -> int32 { return (int32)((uint32)((stack.m_pNext - stack.m_Stack) * 4) >> 2); };
	if (!(count() > 0)) {
		float best = 0.0f;
		IVehicle *victim = nullptr;
		const float *pp = AP_F4(pos.m_Vector);
		for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
			IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
			if (v == nullptr || v->NumRTModelsHeld() == 0) {
				continue;
			}
			MAv4 vpos = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->GetPosition();
			const float *vp = AP_F4(vpos.m_Vector);
			float d[4] = {vp[0] - pp[0], vp[1] - pp[1], vp[2] - pp[2], vp[3] - pp[3]};
			float d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
			if (best < d2) {
				victim = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
				best = d2;
			}
		}
		if (victim != nullptr) {
			victim->ReleaseRTModel(pos);   // $5 = pos
		}
		if (!(count() > 0)) {
			return nullptr;
		}
	}
	stack.m_pNext = stack.m_pNext - 1;
	cQuadDecalBucket *b = *stack.m_pNext;
	b->m_Next = 0;
	b->m_nQuads = 0;
	return b;
}

// 0x2fc898 CVehicleManager::GetBulletHolder
void *CVehicleManager::GetBulletHolder(struct MAv4 &pos) {
	// Hand-written from the asm (0x2fc898): pop a free bullet holder; when none is left, the vehicle
	// with the fewest bullet holes gives its holder back (if it has fewer than 64), else the one
	// furthest from pos.
	cFixedStack_void___3_ &stack = this->m_FreeHolders;
	auto count = [&stack]() -> int32 { return (int32)((uint32)((stack.m_pNext - stack.m_Stack) * 4) >> 2); };
	if (!(count() > 0)) {
		float best = 0.0f;
		IVehicle *far = nullptr;
		IVehicle *least = nullptr;
		uint minHeld = 0xffffffffu;
		const float *pp = AP_F4(pos.m_Vector);
		for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
			IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
			if (v == nullptr || v->BulletHolder() == nullptr) {
				continue;
			}
			MAv4 vpos = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->GetPosition();
			const float *vp = AP_F4(vpos.m_Vector);
			float d[4] = {vp[0] - pp[0], vp[1] - pp[1], vp[2] - pp[2], vp[3] - pp[3]};
			float d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
			if (best < d2) {
				far = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
				best = d2;
			}
			uint held = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->BulletsHeld();
			if (held < minHeld) {
				least = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
				minHeld = held;
			}
		}
		if (least != nullptr && minHeld < 0x40) {
			least->ReleaseBulletHolder();
		} else if (far != nullptr) {
			far->ReleaseBulletHolder();
		}
		if (!(count() > 0)) {
			return nullptr;
		}
	}
	stack.m_pNext = stack.m_pNext - 1;
	return *stack.m_pNext;
}

// 0x2fca90 CVehicleManager::GetDamageSectionHolder
void *CVehicleManager::GetDamageSectionHolder(struct CAutoPtr_IVehicle_int_ piApplicant) {
	// Hand-written from the asm (0x2fca90): take the lowest free damage-section holder; when the pool
	// is full, take one from the damaged vehicle furthest from the camera (behind the camera counts as
	// 500 further) among those of at least the applicant's priority, and remember it on the hit list.
	auto alloc = [this]() -> void * {
		cVehicleObjectBuffer &pool = this->m_DamageSectionHolders;
		if (pool.m_pObjectBuffer == nullptr) {
			return nullptr;
		}
		uint i = pool.m_lowestfree;
		char *obj = (char *)pool.m_pObjectBuffer + (size_t)i * pool.m_ObjectSize;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += pool.m_ObjectSize) {
			if (!pool.m_ObjectInUse[i]) {
				pool.m_ObjectInUse[i] = true;
				pool.m_lowestfree = i + 1;
				return obj;
			}
		}
		return nullptr;
	};
	void *ptr = alloc();
	if (ptr != nullptr) {
		return ptr;
	}
	IVehicle *victim = nullptr;
	uint32 pri = (uint32)piApplicant.m_pPointer->GetPhysicsPriority();
	MAm4 cam = Game_GetCameraMatrix();
	const float *campos = AP_F4(cam.m_Matrix.col[3]);
	const float *camfwd = AP_F4(cam.m_Matrix.col[2]);
	MAv4 apos = piApplicant.m_pPointer->GetPosition();
	const float *ap = AP_F4(apos.m_Vector);
	float best;
	{
		float d[4] = {campos[0] - ap[0], campos[1] - ap[1], campos[2] - ap[2], campos[3] - ap[3]};
		best = __builtin_sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
	}
	for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		uint32 p = (uint32)v->GetPhysicsPriority();
		if (p == 6 || p == 1 || p < pri) {
			continue;
		}
		if (v->GetDamagePart(0) == nullptr) {   // $5 = 0 in the delay slot
			continue;
		}
		MAv4 vpos = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->GetPosition();
		const float *vp = AP_F4(vpos.m_Vector);
		float d[4] = {campos[0] - vp[0], campos[1] - vp[1], campos[2] - vp[2], 0.0f};
		float dist = __builtin_sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
		if (1e-05f < __builtin_fabsf(dist)) {
			float inv = 1.0f / dist;
			for (int c = 0; c < 4; c++) {
				d[c] = d[c] * inv;
			}
		}
		float dot = d[0] * camfwd[0] + d[1] * camfwd[1] + d[2] * camfwd[2] + d[3] * camfwd[3];
		if (dot <= 0.5f && 10.0f < dist) {
			dist = dist + 500.0f;
		}
		if (best < dist) {
			victim = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
			best = dist;
		}
	}
	if (victim != nullptr && victim->ReleaseDamageSectionHolder()) {
		ptr = alloc();
	}
	if (ptr != nullptr && victim != nullptr && this->m_vHitlist.m_size < 32) {
		this->m_vHitlist.m_array[this->m_vHitlist.m_size].m_pPointer = victim;
		this->m_vHitlist.m_size = this->m_vHitlist.m_size + 1;
	}
	return ptr;
}

// 0x2fcec0 CVehicleManager::GetMovingPartHolder
void *CVehicleManager::GetMovingPartHolder(struct CAutoPtr_IVehicle_int_ piApplicant) {
	// Hand-written from the asm (0x2fcec0): take the lowest free object of the pool; when the pool is
	// full, ask vehicles of lower physics priority to release theirs until one comes free.
	auto alloc = [this]() -> void * {
		cVehicleObjectBuffer &pool = this->m_MovingPartHolders;
		if (pool.m_pObjectBuffer == nullptr) {
			return nullptr;
		}
		uint i = pool.m_lowestfree;
		char *obj = (char *)pool.m_pObjectBuffer + (size_t)i * pool.m_ObjectSize;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += pool.m_ObjectSize) {
			if (!pool.m_ObjectInUse[i]) {
				pool.m_ObjectInUse[i] = true;
				pool.m_lowestfree = i + 1;
				return obj;
			}
		}
		return nullptr;
	};
	void *ptr = alloc();
	if (ptr != nullptr) {
		return ptr;
	}
	eVehicleControl pri = piApplicant.m_pPointer->GetPhysicsPriority();
	for (size_t k = 0; k < this->m_vVehicles.m_size && ptr == nullptr; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		if ((uint32)pri < (uint32)v->GetPhysicsPriority() && this->m_vVehicles.m_array[k].piVehicle.m_pPointer->ReleaseMovingPartHolder()) {
			ptr = alloc();
		}
	}
	return ptr;
}

// 0x2fd0e0 CVehicleManager::GetAnimatingPanelManager
void *CVehicleManager::GetAnimatingPanelManager(struct CAutoPtr_IVehicle_int_ piApplicant) {
	// Hand-written from the asm (0x2fd0e0): take the lowest free object of the pool; when the pool is
	// full, ask vehicles of lower physics priority to release theirs until one comes free.
	auto alloc = [this]() -> void * {
		cVehicleObjectBuffer &pool = this->m_AnimatingPanelManagers;
		if (pool.m_pObjectBuffer == nullptr) {
			return nullptr;
		}
		uint i = pool.m_lowestfree;
		char *obj = (char *)pool.m_pObjectBuffer + (size_t)i * pool.m_ObjectSize;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += pool.m_ObjectSize) {
			if (!pool.m_ObjectInUse[i]) {
				pool.m_ObjectInUse[i] = true;
				pool.m_lowestfree = i + 1;
				return obj;
			}
		}
		return nullptr;
	};
	void *ptr = alloc();
	if (ptr != nullptr) {
		return ptr;
	}
	eVehicleControl pri = piApplicant.m_pPointer->GetPhysicsPriority();
	for (size_t k = 0; k < this->m_vVehicles.m_size && ptr == nullptr; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		if ((uint32)pri < (uint32)v->GetPhysicsPriority() && this->m_vVehicles.m_array[k].piVehicle.m_pPointer->ReleaseAnimatingPanelManager()) {
			ptr = alloc();
		}
	}
	return ptr;
}

// 0x2fd300 CVehicleManager::GetMutableCollisionShape
void *CVehicleManager::GetMutableCollisionShape(struct CAutoPtr_IVehicle_int_ piApplicant) {
	// Hand-written from the asm (0x2fd300): take the lowest free object of the pool; when the pool is
	// full, ask vehicles of lower physics priority to release theirs until one comes free.
	auto alloc = [this]() -> void * {
		cVehicleObjectBuffer &pool = this->m_CollisionShapeHolders;
		if (pool.m_pObjectBuffer == nullptr) {
			return nullptr;
		}
		uint i = pool.m_lowestfree;
		char *obj = (char *)pool.m_pObjectBuffer + (size_t)i * pool.m_ObjectSize;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += pool.m_ObjectSize) {
			if (!pool.m_ObjectInUse[i]) {
				pool.m_ObjectInUse[i] = true;
				pool.m_lowestfree = i + 1;
				return obj;
			}
		}
		return nullptr;
	};
	void *ptr = alloc();
	if (ptr != nullptr) {
		return ptr;
	}
	eVehicleControl pri = piApplicant.m_pPointer->GetPhysicsPriority();
	for (size_t k = 0; k < this->m_vVehicles.m_size && ptr == nullptr; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		if ((uint32)pri < (uint32)v->GetPhysicsPriority() && this->m_vVehicles.m_array[k].piVehicle.m_pPointer->ReleaseCollisionShape()) {
			ptr = alloc();
		}
	}
	return ptr;
}

// 0x2fd520 CVehicleManager::GetWheelPair
struct sWheelPair *CVehicleManager::GetWheelPair() {
	// Hand-written from the asm (0x2fd520): take the lowest free object of the wheel-pair pool and
	// construct its two HAwheel members.
	cVehicleObjectBuffer &pool = this->m_WheelPairs;
	sWheelPair *result = nullptr;
	if (pool.m_pObjectBuffer != nullptr) {
		uint i = pool.m_lowestfree;
		char *obj = (char *)pool.m_pObjectBuffer + (size_t)i * pool.m_ObjectSize;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += pool.m_ObjectSize) {
			if (!pool.m_ObjectInUse[i]) {
				pool.m_ObjectInUse[i] = true;
				pool.m_lowestfree = i + 1;
				result = (sWheelPair *)obj;
				break;
			}
		}
	}
	if (result != nullptr) {
		for (int k = 0; k < 2; k++) {
			::new ((void *)&result->wheel[k]) HAwheel();
		}
	}
	return result;
}

// 0x2fd630 CVehicleManager::NominateReleaseEntryID
uint16_t CVehicleManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool immediate_release) {
	// Hand-written from the asm (0x2fd630): pick a loaded vehicle model to unload so that
	// pendingLoadEntryID can be spooled in, and queue the swap request. Inlined helpers below keep the
	// PS2 call order (IsVehicleLoaded, FindOutgoing High/Low, FindIncoming / IsNominated /
	// IsRequiredEntity).
	const tVehicleModelUID kInvalid = tVehicleModelUID_Invalid;   // 0xc9
	IVehicleSpecificationManager *specs = (IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1];
	CVehicleManager__tRequestList &avail = this->m_Available;
	auto requested = [this](tVehicleModelUID t) -> bool {
		if (this->m_HighRequests.FindOutgoing(t) != 0xffffffffu) {
			return true;
		}
		return this->m_LowRequests.FindOutgoing(t) != 0xffffffffu;
	};
	// true = this model must stay: not offered (neither available nor nominated) or still required
	auto locked = [this, &avail](tVehicleModelUID t) -> bool {
		if (avail.FindIncoming(t) != 0xffffffffu || this->IsNominated(t)) {
			return ((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->IsRequiredEntity(SpooledPackageType_Vehicles, (SpooledEntryID)t) != 0;
		}
		return true;
	};
	auto availCount = [&avail]() -> uint { return (uint)(avail.list.m_pNext - avail.list.m_Stack); };
	if (pendingLoadPriority == ESpoolPriority_Preferred && immediate_release &&
	    this->m_pref.m_state != eWaitingForPreferredRegistration) {
		return 0xffff;
	}
	// drop offers that can no longer be taken (walk from the back; holes are filled by the last entry)
	if (availCount() != 0) {
		sChunkRequest *begin = avail.list.m_Stack;
		sChunkRequest *cur = begin + availCount();
		do {
			cur--;
			tVehicleModelUID t = cur->incoming;
			bool drop;
			if (!specs->IsVehicleLoaded(t)) {
				drop = true;
			} else if (requested(t)) {
				drop = true;
			} else {
				drop = locked(cur->incoming);
			}
			if (drop) {
				*cur = avail.list.m_pNext[-1];
				avail.list.m_pNext = avail.list.m_pNext - 1;
			}
		} while (cur != begin);
	}
	tVehicleModelUID t = kInvalid;
	bool pushee = false;
	if (this->m_pref.m_state == eWaitingForPreferredRegistration && this->m_pref.m_pushee != kInvalid) {
		pushee = nVehicleGameSpoolingStubs__GameHasNoInstancesRemaining(this->m_pref.m_pushee);
	}
	if (pushee) {
		t = this->m_pref.m_pushee;
		if (t != kInvalid) {
			bool reject;
			if (!specs->IsVehicleLoaded(t)) {
				reject = true;
			} else if (locked(t)) {
				reject = true;
			} else {
				reject = requested(t);
			}
			if (reject) {
				this->m_pref.Edge(eWaiting);
				return 0xffff;
			}
		}
	}
	if (t == kInvalid) {
		t = nVehicleGameSpoolingStubs__Game_NominateReleaseEntryID_Vehicle(pendingLoadEntryID, pendingLoadPriority, immediate_release);
		if (t != kInvalid) {
			bool reject;
			if (!specs->IsVehicleLoaded(t)) {
				reject = true;
			} else if (locked(t)) {
				reject = true;
			} else {
				reject = requested(t);
			}
			if (reject) {
				t = kInvalid;
			}
		}
		if (t == kInvalid && pendingLoadPriority != ESpoolPriority_Preferred) {
			// the offer that has waited least (smallest age, the last one on ties)
			int32 idx = -1;
			if ((int32)availCount() > 0) {
				float best = 3.4028235e38f;   // .rodata 0x44d06c = FLT_MAX
				idx = 0;
				for (uint i = 0; i < availCount(); i++) {
					if (avail.list.m_Stack[i].age <= best) {
						best = avail.list.m_Stack[i].age;
						idx = (int32)i;
					}
				}
			}
			if (idx != -1) {
				t = avail.list.m_Stack[idx].incoming;
			}
		}
	}
	if (t != kInvalid && (requested(t) || locked(t))) {
		t = kInvalid;
	}
	if (t != kInvalid && specs->IsVehicleLoaded(t)) {
		CVehicleManager__tRequestList &rl = pendingLoadPriority == ESpoolPriority_Required ? this->m_HighRequests : this->m_LowRequests;
		if ((int32)(rl.list.m_pNext - rl.list.m_Stack) < 0xc) {
			sChunkRequest *r = rl.list.m_pNext;
			r->outgoing = t;
			r->incoming = (tVehicleModelUID)(uint32)pendingLoadEntryID;
			r->age = 0.0f;
			rl.list.m_pNext = r + 1;
			for (uint i = 0; i < availCount(); i++) {
				if (t == avail.list.m_Stack[i].incoming) {
					avail.list.m_Stack[i] = avail.list.m_pNext[-1];
					avail.list.m_pNext = avail.list.m_pNext - 1;
					break;
				}
			}
		}
	}
	if (t == kInvalid) {
		return 0xffff;
	}
	return (uint16_t)t;
}

// 0x2fdd08 CVehicleManager::RemoveFromAllLists
void CVehicleManager::RemoveFromAllLists(tVehicleModelUID removeme) {
	// Hand-written from the asm (0x2fdd08): purge a model from the three request lists (inlined
	// FindOutgoing / FindIncoming + RemoveRequest: the last entry is moved into the hole).
	auto purge = [removeme](CVehicleManager__tRequestList &rl, bool byIncoming) {
		for (;;) {
			int32 idx = -1;
			uint n = (uint)(rl.list.m_pNext - rl.list.m_Stack);
			for (uint i = 0; i < n; i++) {
				tVehicleModelUID v = byIncoming ? rl.list.m_Stack[i].incoming : rl.list.m_Stack[i].outgoing;
				if (removeme == v) {
					idx = (int32)i;
					break;
				}
			}
			if (idx == -1) {
				return;
			}
			rl.list.m_Stack[idx] = rl.list.m_pNext[-1];
			rl.list.m_pNext = rl.list.m_pNext - 1;
		}
	};
	purge(this->m_HighRequests, false);
	purge(this->m_LowRequests, false);
	purge(this->m_Available, true);
}

// 0x2fe080 CVehicleManager::SetEntityPriority
void CVehicleManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {
	// Hand-written from the asm (0x2fe080). Request lists: Available (incoming = spoolable model not
	// yet requested), Low and High priority (incoming = model to load). Inlined helpers below.
	tVehicleModelUID id = (tVehicleModelUID)(uint32)entryID;
	auto count = [](CVehicleManager__tRequestList &rl) -> uint { return (uint)(rl.list.m_pNext - rl.list.m_Stack); };
	auto findIncoming = [&count, id](CVehicleManager__tRequestList &rl) -> uint {
		for (uint i = 0; i < count(rl); i++) {
			if (id == rl.list.m_Stack[i].incoming) {
				return i;
			}
		}
		return 0xffffffffu;
	};
	auto removeAt = [](CVehicleManager__tRequestList &rl, uint i) {
		rl.list.m_Stack[i] = rl.list.m_pNext[-1];
		rl.list.m_pNext = rl.list.m_pNext - 1;
	};
	// move entry i of `from` to the end of `to` (if `to` has room), then drop it from `from`
	auto moveTo = [&count, &removeAt](CVehicleManager__tRequestList &from, uint i, CVehicleManager__tRequestList &to) {
		if ((int32)count(to) < 0xc) {
			*to.list.m_pNext = from.list.m_Stack[i];
			to.list.m_pNext = to.list.m_pNext + 1;
		}
		removeAt(from, i);
	};
	if (priority == ESpoolPriority_Required) {
		for (uint i = findIncoming(this->m_Available); i != 0xffffffffu; i = findIncoming(this->m_Available)) {
			removeAt(this->m_Available, i);
		}
		uint i = findIncoming(this->m_LowRequests);
		if (i != 0xffffffffu) {
			moveTo(this->m_LowRequests, i, this->m_HighRequests);
		}
		if (id == this->m_pref.m_pushee) {
			this->m_pref.Edge(ePushing);
		}
		return;
	}
	if (((IVehicleSpecificationManager *)_7hamster_g_aSingletons[0xc1])->IsVehicleLoaded(id)) {
		if (findIncoming(this->m_Available) == 0xffffffffu) {
			bool requested = this->m_HighRequests.FindOutgoing(id) != 0xffffffffu;
			if (!requested) {
				requested = this->m_LowRequests.FindOutgoing(id) != 0xffffffffu;
			}
			if (!requested && (int32)count(this->m_Available) < 0xc) {
				sChunkRequest *r = this->m_Available.list.m_pNext;
				r->outgoing = (tVehicleModelUID)0xc9;
				r->incoming = id;
				r->age = 0.0f;
				this->m_Available.list.m_pNext = r + 1;
			}
		}
	}
	uint i = findIncoming(this->m_HighRequests);
	if (i != 0xffffffffu) {
		moveTo(this->m_HighRequests, i, this->m_LowRequests);
	}
}

// 0x2fe620 MakeVehicleFactoryObjectFromBuffer
void *MakeVehicleFactoryObjectFromBuffer(EFactoryType type) {
  void *pvVar1;
  
                    /* end of inlined section */
  if (gpVehicleObjectBufferHolder == nullptr) {
    pvVar1 = 0;
  }
  else {
    pvVar1 = ((cVehicleObjectBufferHolder *)(gpVehicleObjectBufferHolder))->MakeVehicleFactoryObjectFromBuffer(type);
  }
  return pvVar1;
}

// 0x2fe658 ReleaseVehicleFactoryObjectFromBuffer
void ReleaseVehicleFactoryObjectFromBuffer(void *pObj) {
  if (gpVehicleObjectBufferHolder != nullptr) {
    ((cVehicleObjectBufferHolder *)(gpVehicleObjectBufferHolder))->ReleaseVehicleFactoryObjectFromBuffer(pObj);
  }
  return;
}

// 0x2fe690 cVehiclePreferredLoadManager::Edge
void cVehiclePreferredLoadManager::Edge(eState__702_30194 newstate) {
  eState__702_30194 state;
  
  state = this->m_state;
  if (((-1 < (int)state) && (1 < (int)state)) && (state == eWaitingForPreferredRegistration)) {
    g_DebugDodgyVehicleUse = tVehicleModelUID_Invalid;
  }
  if (newstate == ePushing) {
    this->FindVehicleToPush();
    this->m_timer = 10.0f;
  }
  else if ((int)newstate < 2) {
    if (newstate != eWaiting) {
      this->m_state = newstate;
      return;
    }
    this->m_timer = 0.0f;
  }
  else {
    if (newstate != eWaitingForPreferredRegistration) {
      this->m_state = newstate;
      return;
    }
    this->m_timer = 150.0f;
  }
  this->m_state = newstate;
  return;
}

// 0x2fe748 cVehiclePreferredLoadManager::TimerStep
bool cVehiclePreferredLoadManager::TimerStep(float dt) {
  float fVar1;
  
  fVar1 = this->m_timer - dt;
  this->m_timer = fVar1;
  if (fVar1 <= 0.0f) {
    this->m_timer = 0.0f;
    return true;
  }
  return false;
}

// 0x2fe778 cVehiclePreferredLoadManager::SetPushingVehicle
void cVehiclePreferredLoadManager::SetPushingVehicle(tVehicleModelUID newpushee) {
  bool bVar1;
  
  if ((newpushee != tVehicleModelUID_Invalid) && (bVar1 = ((CIVehicleManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleManager]))->IsRequired(newpushee), bVar1)) {
    newpushee = tVehicleModelUID_Invalid;
  }
  this->m_pushee = newpushee;
  return;
}

// 0x2fe7d0 CVehicleManager::PublishAll
void CVehicleManager::PublishAll() {
	// Hand-written from the asm (0x2fe7d0). PublishVehicle (Network/D4RemoveNetwork.cpp, 0x1eea60) is an
	// empty function on the PS2 (jr ra) and is not declared for the PC, so the loop only walks the list.
	for (size_t i = 0; i < this->m_vVehicles.m_size; i++) {
		if (this->m_vVehicles.m_array[i].piVehicle.m_pPointer != nullptr) {
			// PublishVehicle(this->m_vVehicles.m_array[i].piVehicle): no-op
		}
	}
}

// 0x2fe8b0 CVehicleManager::StartupVehicleSpooling
void CVehicleManager::StartupVehicleSpooling() {
  return;
}

// 0x2fe8b8 CVehicleManager::ShutdownVehicleSpooling
void CVehicleManager::ShutdownVehicleSpooling() {
  return;
}

// 0x2fe8c0 CVehicleManager::UpdateSpoolingFun
void CVehicleManager::UpdateSpoolingFun() {
  return;
}

// 0x2fe8d8 CVehicleManager::IsNominated
bool CVehicleManager::IsNominated(tVehicleModelUID type) {
  bool bVar1;
  uint uVar2;
  
  uVar2 = ((CVehicleManager__tRequestList *)(&this->m_HighRequests))->FindOutgoing(type);
  bVar1 = true;
  if (uVar2 == 0xffffffff) {
    uVar2 = ((CVehicleManager__tRequestList *)(&this->m_LowRequests))->FindOutgoing(type);
    bVar1 = true;
    if (uVar2 == 0xffffffff) {
      bVar1 = false;
    }
  }
  return bVar1;
}

// 0x2fe940 CVehicleManager::IsDeprecated
bool CVehicleManager::IsDeprecated(tVehicleModelUID type) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID type;
  bool bVar1;
  byte bVar2;
  uint uVar3;
  
  if ((this->m_pref).m_pushee == type) {
    bVar2 = 1;
  }
  else {
    uVar3 = ((CVehicleManager__tRequestList *)(&this->m_HighRequests))->FindOutgoing(type);
    bVar1 = true;
    if (uVar3 == 0xffffffff) {
      uVar3 = ((CVehicleManager__tRequestList *)(&this->m_LowRequests))->FindOutgoing(type);
      bVar1 = true;
      if (uVar3 == 0xffffffff) {
        bVar1 = false;
      }
    }
    if (bVar1) {
      bVar2 = 1;
    }
    else {
      bVar2 = ((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[ESingletonType_VehicleSpecificationManager]))->IsVehicleLoaded(type);
      bVar2 = bVar2 ^ 1;
    }
  }
  return (bool)bVar2;
}

// 0x2fe9f0 CVehicleManager::tRequestList::AgeRequests
void CVehicleManager__tRequestList::AgeRequests(float time) {
	// Hand-written from the asm (0x2fe9f0). The element count is re-read every iteration.
	for (uint i = 0; i < (uint)(this->list.m_pNext - this->list.m_Stack); i++) {
		this->list.m_Stack[i].age = this->list.m_Stack[i].age + time;
	}
}

// 0x2fea50 CVehicleManager::tRequestList::FindOutgoing
uint CVehicleManager__tRequestList::FindOutgoing(tVehicleModelUID outgoing) {
	// Hand-written from the asm (0x2fea50).
	uint n = (uint)(this->list.m_pNext - this->list.m_Stack);
	for (uint i = 0; i < n; i++) {
		if (outgoing == this->list.m_Stack[i].outgoing) {
			return i;
		}
	}
	return 0xffffffff;
}

// 0x2feab0 CVehicleManager::tRequestList::FindIncoming
uint CVehicleManager__tRequestList::FindIncoming(tVehicleModelUID incoming) {
	// Hand-written from the asm (0x2feab0).
	uint n = (uint)(this->list.m_pNext - this->list.m_Stack);
	for (uint i = 0; i < n; i++) {
		if (incoming == this->list.m_Stack[i].incoming) {
			return i;
		}
	}
	return 0xffffffff;
}

// 0x2feb18 CVehicleManager::tRequestList::FindYoungestRequest
uint CVehicleManager__tRequestList::FindYoungestRequest() {
	// Hand-written from the asm (0x2feb18): index of the smallest age (the last one on ties).
	uint n = (uint)(this->list.m_pNext - this->list.m_Stack);
	if (!((int)n > 0)) {
		return 0xffffffff;
	}
	float best = 3.4028235e38f;   // .rodata 0x44d0c8 = FLT_MAX
	uint result = 0;
	for (uint i = 0; i < n; i++) {
		if (this->list.m_Stack[i].age <= best) {
			best = this->list.m_Stack[i].age;
			result = i;
		}
	}
	return result;
}

// 0x2feba8 CVehicleManager::tRequestList::RemoveRequest
void CVehicleManager__tRequestList::RemoveRequest(uint i) {
  sChunkRequest *psVar1;
  float age2;
  tVehicleModelUID incoming2;
  sChunkRequest *psVar4;
  
  psVar4 = (this->list).m_Stack + i;
  psVar1 = (this->list).m_pNext;
  incoming2 = psVar1[-1].incoming;
  age2 = psVar1[-1].age;
  psVar4->outgoing = psVar1[-1].outgoing;
  psVar4->incoming = incoming2;
  psVar4->age = age2;
  (this->list).m_pNext = (this->list).m_pNext + -1;
  return;
}

// 0x2febe0 CVehicleManager::CancelNominatedRelease
void CVehicleManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
  sChunkRequest *psVar1;
  long lVar2;
  
  nVehicleGameSpoolingStubs__Game_CancelNominatedRelease_Vehicle(pendingLoadEntryID,pendingLoadPriority,nominatedEntryID);
  if (nominatedEntryID != 0xc9) {
    lVar2 = ((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[0xc1]))->IsVehicleLoaded((tVehicleModelUID)(nominatedEntryID));
    if (lVar2 != 0) {
      this->RemoveFromAllLists((tVehicleModelUID)((uint)(ushort)nominatedEntryID));
      psVar1 = (this->m_Available).list.m_pNext;
      if ((int)((uint32_t)((char *)(psVar1) - (char *)(&this->m_Available)) / 0xcu) < 0xc) {   // asm 0x2fec54: divu
        psVar1->outgoing = (tVehicleModelUID)(0xc9);
        psVar1->incoming = (tVehicleModelUID)((uint)(ushort)nominatedEntryID);
        psVar1->age = 0.0f;
        (this->m_Available).list.m_pNext = psVar1 + 1;
      }
    }
  }
  return;
}

// 0x2feca8 CVehicleManager::NowUnregisteringData
void CVehicleManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
  nVehicleGameSpoolingStubs__Game_EmergencyGetRidOfVehicle(nominatedEntryID);
  this->RemoveFromAllLists((tVehicleModelUID)((uint)(ushort)nominatedEntryID));
  return;
}

// 0x2fece8 CVehicleManager::NowUnregisteringData
void CVehicleManager::NowUnregisteringData(uint16_t entryID) {
  nVehicleGameSpoolingStubs__Game_EmergencyGetRidOfVehicle(entryID);
  this->RemoveFromAllLists((tVehicleModelUID)((uint)(ushort)entryID));
  return;
}

// 0x2fed28 CVehicleManager::RegistrationCompleted
void CVehicleManager::RegistrationCompleted(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority) {
  sChunkRequest *psVar1;
  
  if ((pendingLoadPriority != ESpoolPriority_Required) && (psVar1 = (this->m_Available).list.m_pNext, (int)((uint32_t)((char *)(psVar1) - (char *)(&this->m_Available)) / 0xcu) < 0xc )) {   // asm 0x2fed48: divu, then slti
    psVar1->outgoing = (tVehicleModelUID)(0xc9);
    psVar1->incoming = (tVehicleModelUID)((uint)(ushort)pendingLoadEntryID);
    psVar1->age = 0.0f;
    (this->m_Available).list.m_pNext = psVar1 + 1;
  }
  return;
}

// 0x2fed90 CVehicleManager::ResetPreferredCycle
void CVehicleManager::ResetPreferredCycle() {
  ((cVehiclePreferredLoadManager *)(&this->m_pref))->Edge(eWaiting);
  return;
}

// 0x2fedb0 CIVehicleManager::Initialise
void CIVehicleManager::Initialise() {
  ((CVehicleManager *)(this->m_pI))->Initialise();
  return;
}

// 0x2fedd0 CIVehicleManager::Step
void CIVehicleManager::Step() {
  ((CVehicleManager *)(this->m_pI))->Step();
  return;
}

// 0x2fedf0 CIVehicleManager::PostPhysicsStep
void CIVehicleManager::PostPhysicsStep() {
	// Hand-written from the asm (0x2fedf0). The vehicle count is re-read every iteration.
	CVehicleManager *mgr = this->m_pI;
	for (size_t i = 0; i < mgr->m_vVehicles.m_size; i++) {
		IVehicle *v = mgr->m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (v != nullptr) {
			v->PostPhysicsStep();
		}
	}
	nVehicleCollisionRecords__ResetCollisionRecords();
}

// 0x2fee90 CIVehicleManager::Draw
void CIVehicleManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piVP) {
  ((CVehicleManager *)(this->m_pI))->Draw(piVP);
  return;
}

// 0x2feeb0 CIVehicleManager::FreeVehicles
uint CIVehicleManager::FreeVehicles() {
	// locals in the PS2 build (incl. inlined callees):
	// uint count;
	// uint i;
  uint uVar2;
  uint uVar3;
  bool *pbVar4;
  uint uVar5;
  
  uVar5 = 0;
  if (gpVehicleObjectBufferHolder == nullptr) {
    return 0;
  }
  uVar2 = (gpVehicleObjectBufferHolder->m_VehicleObjectBuffer).m_nobj;
  uVar3 = 0;
  if (uVar2 != 0) {
    pbVar4 = (gpVehicleObjectBufferHolder->m_VehicleObjectBuffer).m_ObjectInUse;
    do {
      unsigned char inUse = *(const unsigned char *)pbVar4;
      uVar5 = uVar5 + 1;
      pbVar4 = pbVar4 + 1;
      if (inUse == 0) {
        uVar3 = uVar3 + 1;
      }
    } while (uVar5 < uVar2);
  }
  return uVar3;
}

// 0x2fef00 CIVehicleManager::InformOfDeletion
bool CIVehicleManager::InformOfDeletion(struct CAutoPtr_IInformOnDeletion_int_ piInformee, struct CAutoPtr_const_IVehicle_int_ piSubject, uint id) {
  bool informOfDeletion;
  
  informOfDeletion = ((CVehicleManager *)(this->m_pI))->InformOfDeletion(piInformee, piSubject, id);
  return informOfDeletion;
}

// 0x2fef20 CIVehicleManager::CancelInformOfDeletion
bool CIVehicleManager::CancelInformOfDeletion(struct CAutoPtr_IInformOnDeletion_int_ piInformee, struct CAutoPtr_const_IVehicle_int_ piSubject, uint id) {
  bool cancelInformOfDeletion;
  
  cancelInformOfDeletion = ((CVehicleManager *)(this->m_pI))->CancelInformOfDeletion(piInformee, piSubject, id);
  return cancelInformOfDeletion;
}

// 0x2fef48 CIVehicleManager::GetNearbyVehicles
unsigned int CIVehicleManager::GetNearbyVehicles(struct MAv4 &v1, struct CAutoPtr_IVehicle_int_ *pFirstVehicle, unsigned int nMaxVehicleToReturn, float fRadius) {
	auto *v1__p = &v1;
  unsigned int uVar1;
  
  uVar1 = ((CVehicleManager *)(this->m_pI))->CVehicleManager::GetNearbyVehicles(*(v1__p), pFirstVehicle, nMaxVehicleToReturn, fRadius);
  return uVar1;
}

// 0x2fef68 CIVehicleManager::GetNumberOfVehicles
unsigned int CIVehicleManager::GetNumberOfVehicles() {
  return (this->m_pI->m_vVehicles).m_size;
}

// 0x2fef78 CIVehicleManager::LockMultiCreation
void CIVehicleManager::LockMultiCreation(bool set) {
  this->m_pI->m_bMultiLock = set;
  return;
}

// 0x2fef88 CIVehicleManager::GetRandom
float CIVehicleManager::GetRandom() {
  CVehicleManager *pI;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  pI = this->m_pI;
  iVar2 = (pI->m_Rand).m_index;
  iVar3 = 0x10;
  if (iVar2 != 0) {
    iVar3 = iVar2 + -1;
  }
  (pI->m_Rand).m_index = iVar3;
  piVar4 = (pI->m_Rand).m_state + iVar3;
  *piVar4 = *piVar4 + (pI->m_Rand).m_state[(iVar3 + 5) % 0x11];
  return (float)(uint)(pI->m_Rand).m_state[(pI->m_Rand).m_index] * 2.3283064e-10f;
}

// 0x2ff028 CIVehicleManager::GetVehicleLighting
bool CIVehicleManager::GetVehicleLighting(struct CAutoPtr_const_IVehicle_int_ piv, struct MAm4 &m4w, ELightingConfig &conf, struct MAv4 &ambient, struct SDirLight &lite) {
	// Hand-written from the asm (0x2ff028).
	bool lit = VehicleDayNightCycleStubs__LitInstancesRequired();
	if (lit) {
		Illumination lighting;
		MAv4 where;
		where.m_Vector = m4w.m_Matrix.col[3];
		((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Illuminate(where, lighting);
		conf = (ELightingConfig)1;   // LC_AMDIR2
		ambient = lighting.m_ambient_colour;
		lite.vColour = lighting.m_directional_colour;
		lite.vDir = lighting.m_direction;
	}
	return lit;
}

// 0x2ff0b8 CIVehicleManager::GetVehicleZoneMask
uint32 CIVehicleManager::GetVehicleZoneMask(struct CAutoPtr_const_IVehicle_int_ piv, struct MAm4 &m4w) {
  return 0xffffffff;
}

// 0x2ff0c8 CIVehicleManager::GetHighDetailDrawPermission
bool CIVehicleManager::GetHighDetailDrawPermission() {
  bool bVar1;
  uint uVar2;
  
  uVar2 = this->m_pI->m_DrawHigh + 1;
  bVar1 = uVar2 <= _14nCVehicleDebug_gMaxHigh;
  this->m_pI->m_DrawHigh = uVar2;
  return bVar1;
}

// 0x2ff0f0 CIVehicleManager::GetBulletholeRTModel
struct cQuadDecalBucket *CIVehicleManager::GetBulletholeRTModel(eVehicleRTModel rtm, eVehiclePriority vp, struct CAutoPtr_IVehicle_int_ piv, struct MAv4 &pos) {
	auto *pos__p = &pos;
  cQuadDecalBucket *pcVar1;
  
  pcVar1 = ((CVehicleManager *)(this->m_pI))->CVehicleManager::GetBulletholeRTModel(rtm, vp, CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(piv.m_pPointer)}, *(pos__p));
  return pcVar1;
}

// 0x2ff110 CIVehicleManager::ReleaseRuntimeModel
void CIVehicleManager::ReleaseRuntimeModel(eVehicleRTModel rtm, struct cQuadDecalBucket *&qd) {
	// locals in the PS2 build (incl. inlined callees):
	// struct cQuadDecalBucket *&pModel;
	// struct cQuadDecalBucket *&_Val;
  CVehicleManager *pI;
  cQuadDecalBucket **ppcVar2;
  
  pI = this->m_pI;
  ppcVar2 = pI->m_FreeModels[rtm].m_pNext;
  *ppcVar2 = qd;
  pI->m_FreeModels[rtm].m_pNext = ppcVar2 + 1;
  qd = nullptr;
  return;
}

// 0x2ff140 CIVehicleManager::GetBulletHolder
void *CIVehicleManager::GetBulletHolder(struct MAv4 &v) {
	auto *v__p = &v;
  void *pvVar1;
  
  pvVar1 = ((CVehicleManager *)(this->m_pI))->CVehicleManager::GetBulletHolder(*(v__p));
  return pvVar1;
}

// 0x2ff160 CIVehicleManager::ReleaseBulletHolder
void CIVehicleManager::ReleaseBulletHolder(void *pbh) {
  CVehicleManager *pI;
  void **ppvVar2;
  
  pI = this->m_pI;
  ppvVar2 = (pI->m_FreeHolders).m_pNext;
  *ppvVar2 = pbh;
  (pI->m_FreeHolders).m_pNext = ppvVar2 + 1;
  return;
}

// 0x2ff178 CIVehicleManager::GetDamageSectionHolder
void *CIVehicleManager::GetDamageSectionHolder(struct CAutoPtr_IVehicle_int_ v) {
  void *damageSectionHolder;
  
  damageSectionHolder = ((CVehicleManager *)(this->m_pI))->GetDamageSectionHolder(v);
  return damageSectionHolder;
}

// 0x2ff198 CIVehicleManager::ReleaseDamageSectionHolder
void CIVehicleManager::ReleaseDamageSectionHolder(void *&ptr) {
	// Hand-written from the asm (0x2ff198): give an object back to its fixed-size pool.
	cVehicleObjectBuffer &pool = this->m_pI->m_DamageSectionHolders;
	char *p = (char *)ptr;
	char *buf = (char *)pool.m_pObjectBuffer;
	bool freed = false;
	if (buf != nullptr && !(p < buf) && !(buf + pool.m_BufferSize < p)) {
		size_t size = pool.m_ObjectSize;
		uint i = size != 0 ? (uint)((size_t)(p - buf) / size) : 0xffffffffu;   // divu by 0: LO = -1
		char *obj = buf + (size_t)i * size;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += size) {
			if (!(p < obj) && p < obj + size) {
				freed = true;
				pool.m_ObjectInUse[i] = false;
				if (i < pool.m_lowestfree) {
					pool.m_lowestfree = i;
				}
				break;
			}
		}
	}
	if (freed) {
		ptr = nullptr;
	}
}

// 0x2ff268 CIVehicleManager::GetMovingPartHolder
void *CIVehicleManager::GetMovingPartHolder(struct CAutoPtr_IVehicle_int_ v) {
  void *movingPartHolder;
  
  movingPartHolder = ((CVehicleManager *)(this->m_pI))->GetMovingPartHolder(v);
  return movingPartHolder;
}

// 0x2ff288 CIVehicleManager::ReleaseMovingPartHolder
void CIVehicleManager::ReleaseMovingPartHolder(void *&ptr) {
	// Hand-written from the asm (0x2ff288): give an object back to its fixed-size pool.
	cVehicleObjectBuffer &pool = this->m_pI->m_MovingPartHolders;
	char *p = (char *)ptr;
	char *buf = (char *)pool.m_pObjectBuffer;
	bool freed = false;
	if (buf != nullptr && !(p < buf) && !(buf + pool.m_BufferSize < p)) {
		size_t size = pool.m_ObjectSize;
		uint i = size != 0 ? (uint)((size_t)(p - buf) / size) : 0xffffffffu;   // divu by 0: LO = -1
		char *obj = buf + (size_t)i * size;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += size) {
			if (!(p < obj) && p < obj + size) {
				freed = true;
				pool.m_ObjectInUse[i] = false;
				if (i < pool.m_lowestfree) {
					pool.m_lowestfree = i;
				}
				break;
			}
		}
	}
	if (freed) {
		ptr = nullptr;
	}
}

// 0x2ff358 CIVehicleManager::GetAnimatingPanelManager
void *CIVehicleManager::GetAnimatingPanelManager(struct CAutoPtr_IVehicle_int_ v) {
  void *animatingPanelManager;
  
  animatingPanelManager = ((CVehicleManager *)(this->m_pI))->GetAnimatingPanelManager(v);
  return animatingPanelManager;
}

// 0x2ff378 CIVehicleManager::ReleaseAnimatingPanelManager
void CIVehicleManager::ReleaseAnimatingPanelManager(void *&ptr) {
	// Hand-written from the asm (0x2ff378): give an object back to its fixed-size pool.
	cVehicleObjectBuffer &pool = this->m_pI->m_AnimatingPanelManagers;
	char *p = (char *)ptr;
	char *buf = (char *)pool.m_pObjectBuffer;
	bool freed = false;
	if (buf != nullptr && !(p < buf) && !(buf + pool.m_BufferSize < p)) {
		size_t size = pool.m_ObjectSize;
		uint i = size != 0 ? (uint)((size_t)(p - buf) / size) : 0xffffffffu;   // divu by 0: LO = -1
		char *obj = buf + (size_t)i * size;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += size) {
			if (!(p < obj) && p < obj + size) {
				freed = true;
				pool.m_ObjectInUse[i] = false;
				if (i < pool.m_lowestfree) {
					pool.m_lowestfree = i;
				}
				break;
			}
		}
	}
	if (freed) {
		ptr = nullptr;
	}
}

// 0x2ff448 CIVehicleManager::GetMutableCollisionShape
void *CIVehicleManager::GetMutableCollisionShape(struct CAutoPtr_IVehicle_int_ v) {
  void *mutableCollisionShape;
  
  mutableCollisionShape = ((CVehicleManager *)(this->m_pI))->GetMutableCollisionShape(v);
  return mutableCollisionShape;
}

// 0x2ff468 CIVehicleManager::ReleaseMutableCollisionShape
void CIVehicleManager::ReleaseMutableCollisionShape(void *&ptr) {
	// Hand-written from the asm (0x2ff468): give an object back to its fixed-size pool.
	cVehicleObjectBuffer &pool = this->m_pI->m_CollisionShapeHolders;
	char *p = (char *)ptr;
	char *buf = (char *)pool.m_pObjectBuffer;
	bool freed = false;
	if (buf != nullptr && !(p < buf) && !(buf + pool.m_BufferSize < p)) {
		size_t size = pool.m_ObjectSize;
		uint i = size != 0 ? (uint)((size_t)(p - buf) / size) : 0xffffffffu;   // divu by 0: LO = -1
		char *obj = buf + (size_t)i * size;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += size) {
			if (!(p < obj) && p < obj + size) {
				freed = true;
				pool.m_ObjectInUse[i] = false;
				if (i < pool.m_lowestfree) {
					pool.m_lowestfree = i;
				}
				break;
			}
		}
	}
	if (freed) {
		ptr = nullptr;
	}
}

// 0x2ff538 CIVehicleManager::GetMultibodyPanelToken
bool CIVehicleManager::GetMultibodyPanelToken(struct CAutoPtr_IVehicle_int_ v) {
  uint PanelMultiTokens;
  
  PanelMultiTokens = this->m_pI->m_PanelMultiTokens;
  if (PanelMultiTokens != 0) {
    this->m_pI->m_PanelMultiTokens = PanelMultiTokens - 1;
  }
  return PanelMultiTokens != 0;
}

// 0x2ff560 CIVehicleManager::ReleaseMultibodyPanelToken
void CIVehicleManager::ReleaseMultibodyPanelToken(struct CAutoPtr_IVehicle_int_ v) {
  this->m_pI->m_PanelMultiTokens = this->m_pI->m_PanelMultiTokens + 1;
  return;
}

// 0x2ff578 CIVehicleManager::GetWheelPair
struct sWheelPair *CIVehicleManager::GetWheelPair() {
  sWheelPair *wheelPair;
  
  wheelPair = ((CVehicleManager *)(this->m_pI))->GetWheelPair();
  return wheelPair;
}

// 0x2ff598 CIVehicleManager::ReleaseWheelPair
void CIVehicleManager::ReleaseWheelPair(struct sWheelPair *&ptr) {
	// Hand-written from the asm (0x2ff598): give an object back to its fixed-size pool.
	cVehicleObjectBuffer &pool = this->m_pI->m_WheelPairs;
	char *p = (char *)ptr;
	char *buf = (char *)pool.m_pObjectBuffer;
	bool freed = false;
	if (buf != nullptr && !(p < buf) && !(buf + pool.m_BufferSize < p)) {
		size_t size = pool.m_ObjectSize;
		uint i = size != 0 ? (uint)((size_t)(p - buf) / size) : 0xffffffffu;   // divu by 0: LO = -1
		char *obj = buf + (size_t)i * size;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += size) {
			if (!(p < obj) && p < obj + size) {
				freed = true;
				pool.m_ObjectInUse[i] = false;
				if (i < pool.m_lowestfree) {
					pool.m_lowestfree = i;
				}
				break;
			}
		}
	}
	if (freed) {
		ptr = nullptr;
	}
}

// 0x2ff668 CIVehicleManager::GetMultibody
PHmulti *CIVehicleManager::GetMultibody(struct CAutoPtr_IVehicle_int_ piv, PHobject *pob) {
  PHmulti *multibody;
  
  multibody = ((CVehicleManager *)(this->m_pI))->GetMultibody(piv, pob);
  return multibody;
}

// 0x2ff688 CIVehicleManager::HaveFreedMultibody
void CIVehicleManager::HaveFreedMultibody(struct CAutoPtr_IVehicle_int_ piv) {
  this->m_pI->m_MultisInUse = this->m_pI->m_MultisInUse - 1;
  return;
}

// 0x2ff6a0 CIVehicleManager::NoInstancesRemaining
bool CIVehicleManager::NoInstancesRemaining(tVehicleModelUID t) {
	// Hand-written from the asm (0x2ff6a0). The vehicle count is re-read every iteration.
	CVehicleManager *mgr = this->m_pI;
	for (size_t i = 0; i < mgr->m_vVehicles.m_size; i++) {
		IVehicle *v = mgr->m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (v != nullptr && ((CVehicleSpecification *)v->GetSpecification().m_pPointer)->GetVehicleType() == t) {
			return false;
		}
	}
	return true;
}

// 0x2ff758 CIVehicleManager::IsRequired
bool CIVehicleManager::IsRequired(tVehicleModelUID t) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID type;
  CVehicleManager *this_00;
  bool bVar1;
  uint findIncoming;
  size_t isRequiredEntity;
  
  this_00 = this->m_pI;
  findIncoming = ((CVehicleManager__tRequestList *)(&this_00->m_Available))->FindIncoming(t);
  if ((findIncoming != 0xffffffff) || (bVar1 = this_00->IsNominated(t), bVar1)) {
    isRequiredEntity = ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->IsRequiredEntity(SpooledPackageType_Vehicles, (SpooledEntryID)t);
    bVar1 = true;
    if (isRequiredEntity == 0) {
      bVar1 = false;
    }
  }
  else {
    bVar1 = true;
  }
  return bVar1;
}

// 0x2ff7d8 CIVehicleManager::IsNominated
bool CIVehicleManager::IsNominated(tVehicleModelUID t) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID type;
  CVehicleManager *pCVar1;
  bool bVar2;
  uint uVar3;
  
  pCVar1 = this->m_pI;
  uVar3 = ((CVehicleManager__tRequestList *)(&pCVar1->m_HighRequests))->FindOutgoing(t);
  bVar2 = true;
  if (uVar3 == 0xffffffff) {
    uVar3 = ((CVehicleManager__tRequestList *)(&pCVar1->m_LowRequests))->FindOutgoing(t);
    bVar2 = true;
    if (uVar3 == 0xffffffff) {
      bVar2 = false;
    }
  }
  return bVar2;
}

// 0x2ff840 CIVehicleManager::IsDeprecated
bool CIVehicleManager::IsDeprecated(tVehicleModelUID type) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID type;
  CVehicleManager *pCVar1;
  bool bVar2;
  byte isVehicleLoaded;
  uint uVar4;
  
  pCVar1 = this->m_pI;
  if ((pCVar1->m_pref).m_pushee != type) {
    uVar4 = ((CVehicleManager__tRequestList *)(&pCVar1->m_HighRequests))->FindOutgoing(type);
    bVar2 = true;
    if (uVar4 == 0xffffffff) {
      uVar4 = ((CVehicleManager__tRequestList *)(&pCVar1->m_LowRequests))->FindOutgoing(type);
      bVar2 = true;
      if (uVar4 == 0xffffffff) {
        bVar2 = false;
      }
    }
    if (!bVar2) {
      isVehicleLoaded = ((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[ESingletonType_VehicleSpecificationManager]))->IsVehicleLoaded(type);
      return (bool)(isVehicleLoaded ^ 1);
    }
  }
  return true;
}

// 0x2ff8f0 CIVehicleManager::NominateReleaseEntryID
uint16_t CIVehicleManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool immediate_release) {
  uint16_t nominateReleaseEntryID;
  nominateReleaseEntryID = (this->m_pI)->NominateReleaseEntryID(pendingLoadEntryID, pendingLoadPriority, immediate_release);
  return nominateReleaseEntryID;
}

// 0x2ff928 CIVehicleManager::CancelNominatedRelease
void CIVehicleManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
  (this->m_pI)->CancelNominatedRelease(pendingLoadEntryID, pendingLoadPriority, nominatedEntryID);
  return;
}

// 0x2ff960 CIVehicleManager::NowUnregisteringData
void CIVehicleManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
  (this->m_pI)->NowUnregisteringData(pendingLoadEntryID, pendingLoadPriority, nominatedEntryID);
  return;
}

// 0x2ff998 CIVehicleManager::NowUnregisteringData
void CIVehicleManager::NowUnregisteringData(uint16_t entryID) {
  (this->m_pI)->NowUnregisteringData(entryID);
  return;
}

// 0x2ff9d0 CIVehicleManager::RegistrationCompleted
void CIVehicleManager::RegistrationCompleted(uint16_t entryID, ESpoolPriority priority) {
  (this->m_pI)->RegistrationCompleted(entryID, priority);
  return;
}

// 0x2ffa08 CIVehicleManager::SetEntityPriority
void CIVehicleManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {
  (this->m_pI)->SetEntityPriority(entryID, priority);
  return;
}

// 0x2ffa40 CIVehicleManager::ResetPreferredCycle
void CIVehicleManager::ResetPreferredCycle() {
  (this->m_pI)->ResetPreferredCycle();
  return;
}

// 0x3d7e98 void DeleteVehicle<IHandlingInternal, IVehicle>
void void_DeleteVehicle_IHandlingInternal__IVehicle_(struct CAutoPtr_IHandlingInternal_int_ &rpiHandling, struct CAutoPtr_IVehicle_int_ &rpiVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICharacter_int_ piDriver;
	// struct CAutoPtr_ICharacter_int_ chars[8];
	// uint nchars;
	// uint i;
	// struct CAutoPtr_IVehicle_int_ &rcpToCopy;
	// struct CAutoPtr_IVehicle_int_ &from;
	// struct CAutoPtr_IVehicle_int_ &r;
	// struct CAutoPtr_IHandlingInternal_int_ &r;
  bool bVar1;
  CAutoPtr_ICharacter_int_ driver;
  int iVar4;
  uint passengers;
  CAutoPtr_const_IVehicle_int_ piVehicle;
  uint uVar6;
  IHandlingInternal *pIVar7;
  IVehicle *pIVar8;
  CAutoPtr_ICharacter_int_ *pCVar9;
  CAutoPtr_ICharacter_int_ chars [8];
  
  pCVar9 = chars;
  driver = (rpiVehicle.m_pPointer)->GetDriver();
  if (driver.m_pPointer == nullptr) {
    pIVar8 = rpiVehicle.m_pPointer;
  }
  else {
    ((driver.m_pPointer))->ExitVehicleImmediate();
    pIVar8 = rpiVehicle.m_pPointer;
  }
  iVar4 = 6;
  do {
    bVar1 = iVar4 != -1;
    iVar4 = iVar4 + -1;
  } while (bVar1);
  uVar6 = 0;
  passengers = (pIVar8)->GetPassengers(chars, 8);
  if (passengers == 0) {
    piVehicle.m_pPointer = rpiVehicle.m_pPointer;
  }
  else {
    while( true ) {
      uVar6 = uVar6 + 1;
      pCVar9 = pCVar9 + 1;
      ((chars[0].m_pPointer))->ExitVehicleImmediate();
      if ((passengers <= uVar6) || (7 < uVar6)) break;
      chars[0].m_pPointer = pCVar9->m_pPointer;
    }
    piVehicle.m_pPointer = rpiVehicle.m_pPointer;
  }
  if (piVehicle.m_pPointer != nullptr) {
    ((CVehicleSoundManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleSoundManager]))->RemoveVehicle(piVehicle);
  }
  pIVar7 = rpiHandling.m_pPointer;
  if (pIVar7 == nullptr) {
    pIVar8 = rpiVehicle.m_pPointer;
  }
  else {
    (pIVar7)->UnSetVehicle();
    pIVar8 = rpiVehicle.m_pPointer;
  }
  if (pIVar8 == nullptr) {
    pIVar7 = rpiHandling.m_pPointer;
  }
  else {
    (pIVar8)->~IVehicle();
    if (gpVehicleObjectBufferHolder == nullptr) {
      pIVar7 = rpiHandling.m_pPointer;
    }
    else {
      ((cVehicleObjectBufferHolder *)(gpVehicleObjectBufferHolder))->ReleaseVehicleFactoryObjectFromBuffer(pIVar8);
      pIVar7 = rpiHandling.m_pPointer;
    }
  }
  if ((pIVar7 != nullptr) && ((pIVar7)->~IHandlingInternal(), gpVehicleObjectBufferHolder != nullptr)) {
    ((cVehicleObjectBufferHolder *)(gpVehicleObjectBufferHolder))->ReleaseVehicleFactoryObjectFromBuffer(pIVar7);
  }
  return;
}

// 0x3d8058 void DeleteVehicle<IHandlingInternal, IVehicle>
void void_DeleteVehicle_IHandlingInternal__IVehicle_(struct CAutoPtr_IHandlingInternal_int_ &rpiHandling, struct CAutoPtr_const_IVehicle_int_ &rpiVehicle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICharacter_int_ piDriver;
	// struct CAutoPtr_ICharacter_int_ chars[8];
	// uint nchars;
	// uint i;
	// struct CAutoPtr_const_IVehicle_int_ &r;
	// struct CAutoPtr_IHandlingInternal_int_ &r;
  bool bVar1;
  CAutoPtr_ICharacter_int_ driver;
  int iVar4;
  uint passengers;
  CAutoPtr_const_IVehicle_int_ piVehicle;
  uint uVar6;
  IHandlingInternal *pIVar7;
  IVehicle *pIVar8;
  CAutoPtr_ICharacter_int_ *pCVar9;
  CAutoPtr_ICharacter_int_ chars [8];
  
  pCVar9 = chars;
  driver = (rpiVehicle.m_pPointer)->GetDriver();
  if (driver.m_pPointer == nullptr) {
    pIVar8 = rpiVehicle.m_pPointer;
  }
  else {
    ((driver.m_pPointer))->ExitVehicleImmediate();
    pIVar8 = rpiVehicle.m_pPointer;
  }
  iVar4 = 6;
  do {
    bVar1 = iVar4 != -1;
    iVar4 = iVar4 + -1;
  } while (bVar1);
  uVar6 = 0;
  passengers = (pIVar8)->GetPassengers(chars, 8);
  if (passengers == 0) {
    piVehicle.m_pPointer = rpiVehicle.m_pPointer;
  }
  else {
    while( true ) {
      uVar6 = uVar6 + 1;
      pCVar9 = pCVar9 + 1;
      ((chars[0].m_pPointer))->ExitVehicleImmediate();
      if ((passengers <= uVar6) || (7 < uVar6)) break;
      chars[0].m_pPointer = pCVar9->m_pPointer;
    }
    piVehicle.m_pPointer = rpiVehicle.m_pPointer;
  }
  if (piVehicle.m_pPointer != nullptr) {
    ((CVehicleSoundManager *)(_7hamster_g_aSingletons[ESingletonType_VehicleSoundManager]))->RemoveVehicle(piVehicle);
  }
  pIVar7 = rpiHandling.m_pPointer;
  if (pIVar7 == nullptr) {
    pIVar8 = rpiVehicle.m_pPointer;
  }
  else {
    (pIVar7)->UnSetVehicle();
    pIVar8 = rpiVehicle.m_pPointer;
  }
  if (pIVar8 == nullptr) {
    pIVar7 = rpiHandling.m_pPointer;
  }
  else {
    (pIVar8)->~IVehicle();
    if (gpVehicleObjectBufferHolder == nullptr) {
      pIVar7 = rpiHandling.m_pPointer;
    }
    else {
      ((cVehicleObjectBufferHolder *)(gpVehicleObjectBufferHolder))->ReleaseVehicleFactoryObjectFromBuffer(pIVar8);
      pIVar7 = rpiHandling.m_pPointer;
    }
  }
  if ((pIVar7 != nullptr) && ((pIVar7)->~IHandlingInternal(), gpVehicleObjectBufferHolder != nullptr)) {
    ((cVehicleObjectBufferHolder *)(gpVehicleObjectBufferHolder))->ReleaseVehicleFactoryObjectFromBuffer(pIVar7);
  }
  return;
}

// 0x3d83c8 CVehicleManager::CVehicleManager
CVehicleManager::CVehicleManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicleManager *ipI;
  bool bVar1;
  int iVar2;
  cQuadDecalBucket ***pppcVar3;
  cFixedStack_cQuadDecalBucket___16_ *pcVar4;
  
  this->m_pI = nullptr;
  (this->m_vVehicles).m_size = 0;
  (this->m_vVultures).m_size = 0;

  ((HamsterRandomClass *)(&this->m_Rand))->seed(0x1e22b);
  iVar2 = 0;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  pcVar4 = this->m_FreeModels;
  iVar2 = 1;
  pppcVar3 = &this->m_FreeModels[0].m_pNext;
  do {
    *pppcVar3 = pcVar4->m_Stack;
    iVar2 = iVar2 + -1;
    pppcVar3 = pppcVar3 + 0x11;
    pcVar4 = pcVar4 + 1;
  } while (iVar2 != -1);
  (this->m_DamageSectionHolders).m_pObjectBuffer = 0;
  (this->m_DamageSectionHolders).m_ObjectInUse = nullptr;
  (this->m_DamageSectionHolders).m_ObjectSize = 0;
  (this->m_DamageSectionHolders).m_BufferSize = 0;
  (this->m_MovingPartHolders).m_pObjectBuffer = 0;
  (this->m_MovingPartHolders).m_ObjectInUse = nullptr;
  (this->m_MovingPartHolders).m_ObjectSize = 0;
  (this->m_MovingPartHolders).m_BufferSize = 0;
  (this->m_CollisionShapeHolders).m_pObjectBuffer = 0;
  (this->m_CollisionShapeHolders).m_ObjectInUse = nullptr;
  (this->m_CollisionShapeHolders).m_ObjectSize = 0;
  (this->m_CollisionShapeHolders).m_BufferSize = 0;
  (this->m_AnimatingPanelManagers).m_pObjectBuffer = 0;
  (this->m_AnimatingPanelManagers).m_ObjectInUse = nullptr;
  (this->m_AnimatingPanelManagers).m_ObjectSize = 0;
  (this->m_AnimatingPanelManagers).m_BufferSize = 0;
  (this->m_WheelPairs).m_pObjectBuffer = 0;
  (this->m_WheelPairs).m_ObjectInUse = nullptr;
  (this->m_WheelPairs).m_ObjectSize = 0;
  (this->m_WheelPairs).m_BufferSize = 0;
  (this->m_FreeHolders).m_pNext = (this->m_FreeHolders).m_Stack;
  (this->m_DamageSectionHolders).m_nobj = 10;
  (this->m_WheelPairs).m_nobj = 0x50;
  (this->m_AnimatingPanelManagers).m_nobj = 8;
  (this->m_MovingPartHolders).m_nobj = 8;
  (this->m_CollisionShapeHolders).m_nobj = 8;

  ((cVehiclePreferredLoadManager *)(&this->m_pref))->Reset();
  (this->m_vHitlist).m_size = 0;
  this->m_pI = this;
}

// 0x3d8540 CVehicleManager::FeedTheVultures
void CVehicleManager::FeedTheVultures(struct CAutoPtr_const_IVehicle_int_ piOutgoing) {
	// Hand-written from the asm (0x3d8540): walk the vulture list backwards; every vulture waiting on
	// this vehicle is told (DeletionNotification) and removed by moving the last entry into its slot.
	sVultureData *begin = &this->m_vVultures.m_array[0];
	sVultureData *it = begin + this->m_vVultures.m_size;
	while (it != begin) {
		sVultureData *e = it - 1;
		if (e->piVehicle.m_pPointer == piOutgoing.m_pPointer && e->piVulture.m_pPointer != nullptr) {
			e->piVulture.m_pPointer->DeletionNotification(e->IODid);
			*e = this->m_vVultures.m_array[this->m_vVultures.m_size - 1];
			this->m_vVultures.m_size = this->m_vVultures.m_size - 1;
		}
		it = e;
	}
}

// 0x3d8798 cVehiclePreferredLoadManager::Reset
void cVehiclePreferredLoadManager::Reset() {
  this->m_state = eWaiting;
  this->m_pushee = tVehicleModelUID_Invalid;
  this->m_timer = 0.0f;
  return;
}

// 0x3d87b0 CVehicleManager::tRequestList::tRequestList
CVehicleManager__tRequestList::CVehicleManager__tRequestList() {
  sChunkRequest *psVar1;
  int iVar2;
  
  iVar2 = 0xb;
  psVar1 = (sChunkRequest *)this;
  do {
    ((cFixedStack_CVehicleManager__sChunkRequest_12_ *)&psVar1->outgoing)->m_Stack[0].outgoing =
         tVehicleModelUID_Invalid;
    iVar2 = iVar2 + -1;
    psVar1->incoming = tVehicleModelUID_Invalid;
    psVar1->age = 0.0f;
    psVar1 = psVar1 + 1;
  } while (iVar2 != -1);
  (this->list).m_pNext = (sChunkRequest *)this;
  this->Reset();
}

// 0x3d8808 CVehicleManager::tRequestList::Reset
void CVehicleManager__tRequestList::Reset() {
  (this->list).m_pNext = (sChunkRequest *)this;
  return;
}

