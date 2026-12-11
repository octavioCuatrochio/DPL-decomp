// STATUS: NOT STARTED

#include "LifeSceneData.h"

struct CLifeSceneData {
private:
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> m_vModules;
	
public:
	CLifeSceneData& operator=();
	CLifeSceneData();
	CLifeSceneData();
	CLifeSceneData(CLifeSceneData*, int, void);
	CLifeSceneData* Initialise();
	void Activate();
	void Deactivate();
	void RegisterData(CChunk &chunk);
private:
	static IChunkDataManager* GetManager(/* parameters unknown */);
};

struct SHamsterObject_OnHeap<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData> {
	SHamsterObject_OnHeap<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData>,hamster::SHamsterObject_InCage<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData,ECageType_End> > : SHamsterObject_OnHeap<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData> {
};

struct CHamsterObject<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData>,hamster::SHamsterObject_InCage<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData,ECageType_End> > {
};

struct CFactory<CLifeSceneData,EFactoryType_LifeSceneData,ECageType_End> : CHamsterObject<CLifeSceneData,hamster::EFactoryType,EFactoryType_LifeSceneData,CLifeSceneData,ECageType_End> {
};

CFactory<CLifeSceneData,EFactoryType_LifeSceneData,ECageType_End> factory_lifeSceneData;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeSceneData::~CLifeSceneData(int __in_chrg) {
	SModuleAndManager *i;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IChunkDataModule,int> piModule;
	IChunkDataModule *&r;
	IChunkDataModule *pToCopy;
	IChunkDataModule *from;
	IChunkDataModule *p;
	IChunkDataModule *from;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CLifeSceneData::RegisterData(CChunk &chunk) {
	SModuleAndManager mm;
	CChunk *this;
	CChunk *this;
	CChunk *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
}

IChunkDataManager* CLifeSceneData::GetManager(uint32 nChunkID) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeSceneData* CLifeSceneData::Initialise() {}

void CLifeSceneData::Activate() {
	SModuleAndManager *i;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
}

void CLifeSceneData::Deactivate() {
	SModuleAndManager *i;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeSceneData, CLifeSceneData>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Data_LifeSceneData.cppaHaaaa() {}
