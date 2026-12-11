// STATUS: NOT STARTED

#include "LifeEntityManager.h"

struct SHamsterObject_OnHeap<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager> {
	SHamsterObject_OnHeap<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager>,hamster::SHamsterObject_InCage<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager,ECageType_End> > : SHamsterObject_OnHeap<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager> {
};

struct CHamsterObject<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager>,hamster::SHamsterObject_InCage<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager,ECageType_End> > {
};

struct CSingleton<CLifeEntityManager,ESingletonType_LifeEntityManager,ECageType_End> : CHamsterObject<CLifeEntityManager,hamster::ESingletonType,ESingletonType_LifeEntityManager,CLifeEntityManager,ECageType_End> {
};

CSingleton<CLifeEntityManager,ESingletonType_LifeEntityManager,ECageType_End> singleton_MissionEntityManager;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeEntityManager::~CLifeEntityManager(int __in_chrg) {
	size_t size;
	size_t size;
	size_t size;
	size_t size;
}

void CLifeEntityManager::Render(CAutoPtr<IViewport_Draw,int> viewport) {
	CAutoPtr<ILifeEntity,int> *iterator;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeEntity,int> *this;
	CAutoPtr<ILifeEntity,int> *iterator;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CLifeEntityManager::Update() {
	CAutoPtr<ILifeEntity,int> *iterator;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeEntity,int> *this;
	CAutoPtr<ILifeEntity,int> *iterator;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CLifeEntityManager::UnregisterUpdate(CAutoPtr<ILifeEntity,int> entity) {
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeEntity,int> *iterator;
	size_t index;
	CAutoPtr<ILifeEntity,int> &lhs;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeEntity,int> *remove;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
}

void CLifeEntityManager::InternalUnregisterRender(CAutoPtr<ILifeEntity,int> entity) {
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeEntity,int> *iterator;
	size_t index;
	CAutoPtr<ILifeEntity,int> &lhs;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeEntity,int> *remove;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeEntityManager* CLifeEntityManager::CLifeEntityManager() {}

void CLifeEntityManager::Flush() {
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CLifeEntityManager::Initialise() {}

void CLifeEntityManager::RegisterUpdate(CAutoPtr<ILifeEntity,int> entity) {
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
}

void CLifeEntityManager::RegisterRender(CAutoPtr<ILifeEntity,int> entity) {}

void CLifeEntityManager::UnregisterRender(CAutoPtr<ILifeEntity,int> entity) {}

void CLifeEntityManager::InternalRegisterRender(CAutoPtr<ILifeEntity,int> entity) {
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> *this;
}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeEntityManager, CLifeEntityManager>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_LifeEntityManager.cppDQaaaa() {}
