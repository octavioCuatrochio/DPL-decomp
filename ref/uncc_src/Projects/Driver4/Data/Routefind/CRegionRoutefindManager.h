// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_ROUTEFIND_CREGIONROUTEFINDMANAGER_H
#define PROJECTS_DRIVER4_DATA_ROUTEFIND_CREGIONROUTEFINDMANAGER_H

struct ICopRoutefindMap : IChunkDataManager {
	ICopRoutefindMap& operator=();
	ICopRoutefindMap();
	ICopRoutefindMap();
	/* vtable[1] */ virtual ICopRoutefindMap(ICopRoutefindMap*, int, void);
	/* vtable[6] */ virtual void LoadRoutefindMaps();
	/* vtable[7] */ virtual void RemoveRoutefindMaps();
	/* vtable[8] */ virtual CompressedMap* GetMaplistPointer();
};

struct SRoutefindData {
	uint32_t RegionIndex;
	float RegionPositionXCoord;
	float RegionPositionZCoord;
	CompressedMapPOD CellMap;
};

extern __vtbl_ptr_type CRegionRoutefindManager virtual table[10];
extern CSingleton<CRegionRoutefindManager,ESingletonType_RegionRoutefindManager,ECageType_End> singleton_RegionRoutefindManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CRegionRoutefindManager::~CRegionRoutefindManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CRegionRoutefindManager, ICopRoutefindMap>::Create();
void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Data_Routefind_CRegionRoutefindManager.cppWpaaaa();

#endif // PROJECTS_DRIVER4_DATA_ROUTEFIND_CREGIONROUTEFINDMANAGER_H
