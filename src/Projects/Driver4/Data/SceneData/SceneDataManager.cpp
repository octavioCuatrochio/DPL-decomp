// STATUS: PORTED untested: 0x163a90 0x163c28 (PS2 CreateObject crashes in the test world) 0x163b00 (PS2 crashes on garbage vectors); reviewed vs asm
// note (regression 2026-12-11): DeleteInteriorSceneDataModule FAILs only on the singleton deleter-list global (create_node...node.next): PS2 first-use guard is a random global in the test, the port guard a function static (see singleton.hpp)
// bucket: auto   PS2 file: Projects/Driver4/Data/SceneData/SceneDataManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/SceneData/SceneDataManager.cpp
#include "dpl.h"

// 0x163a90 SceneDataManager::CreateSceneDataModule
struct CAutoPtr_IChunkDataModule_int_ SceneDataManager::CreateSceneDataModule() {
	void *created = hamster__CreateObject(EFactoryType_SceneDataModule);
	hamster__GetFactoryName(EFactoryType_SceneDataModule);
	// m_scene_data.push_back(created) (inlined, no capacity check), then return back()
	auto &vec = this->m_scene_data;
	vec.m_array[(uint32_t)vec.m_size].m_pPointer = (struct SceneDataModule *)created;
	vec.m_size = (uint32_t)vec.m_size + 1;
	struct CAutoPtr_IChunkDataModule_int_ result;
	result.m_pPointer = static_cast<struct IChunkDataModule *>(vec.m_array[(uint32_t)vec.m_size - 1].m_pPointer);
	return result;
}

// 0x163b00 SceneDataManager::DeleteSceneDataModule
void SceneDataManager::DeleteSceneDataModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	auto &vec = this->m_scene_data;
	struct CAutoPtr_SceneDataModule_int_ *first = &vec.m_array[0];
	random_access_iterator_tag tag{};
	struct CAutoPtr_SceneDataModule_int_ *it = find_hamster__CAutoPtr_SceneDataModule__int_____hamster__CAutoPtr_IChunkDataModule__int___(first, first + (uint32_t)vec.m_size, module, tag);
	if (it != first + (uint32_t)vec.m_size) {
		// erase(it): shift the following elements down (count = m_size - index - 1)
		int count = (int)((uint32_t)vec.m_size - (uint32_t)(it - first) - 2);
		for (struct CAutoPtr_SceneDataModule_int_ *dst = it; count != -1; count--, dst++) {
			dst->m_pPointer = (dst + 1)->m_pPointer;
		}
	}
	vec.m_size = (uint32_t)vec.m_size - 1;   // also when module was not found (PS2 behaviour)
	struct void_hamster__SHamsterDelete d;
	d.operator()(module.m_pPointer);
}

// 0x163c28 SceneDataManager::CreateInteriorSceneDataModule
struct CAutoPtr_IChunkDataModule_int_ SceneDataManager::CreateInteriorSceneDataModule() {
	struct InteriorSceneDataModule *created = (struct InteriorSceneDataModule *)hamster__CreateObject(EFactoryType_InteriorSceneDataModule);
	hamster__GetFactoryName(EFactoryType_InteriorSceneDataModule);
	this->m_interior_scene_data.m_pPointer = created;
	struct CAutoPtr_IChunkDataModule_int_ result;
	result.m_pPointer = (struct IChunkDataModule *)created;
	return result;
}

// 0x163c70 SceneDataManager::DeleteInteriorSceneDataModule
void SceneDataManager::DeleteInteriorSceneDataModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	this->m_interior_scene_data.m_pPointer = (struct InteriorSceneDataModule *)0;
	struct void_hamster__SHamsterDelete d;
	d.operator()(module.m_pPointer);
}
