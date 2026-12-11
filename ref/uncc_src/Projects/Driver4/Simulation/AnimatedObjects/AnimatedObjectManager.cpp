// STATUS: NOT STARTED

#include "AnimatedObjectManager.h"

struct SHamsterObject_OnHeap<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager> {
	SHamsterObject_OnHeap<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager>,hamster::SHamsterObject_InCage<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager,ECageType_End> > : SHamsterObject_OnHeap<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager> {
};

struct CHamsterObject<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager>,hamster::SHamsterObject_InCage<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager,ECageType_End> > {
};

struct CSingleton<AnimatedObjectManager,ESingletonType_AnimatedObjectManager,ECageType_End> : CHamsterObject<AnimatedObjectManager,hamster::ESingletonType,ESingletonType_AnimatedObjectManager,AnimatedObjectManager,ECageType_End> {
};

struct iterator_common<anim_obj::AnimProp,anim_obj::AnimProp,ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > {
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<anim_obj::AnimProp,anim_obj::AnimProp,ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	AnimProp* operator->();
	AnimProp& operator*();
	iterator_common<anim_obj::AnimProp,anim_obj::AnimProp,ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<anim_obj::AnimProp,anim_obj::AnimProp,ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<anim_obj::AnimProp,anim_obj::AnimProp,ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<anim_obj::AnimProp,anim_obj::AnimProp,ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > operator--();
};

struct iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> : iterator_common<anim_obj::AnimProp,anim_obj::AnimProp,ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > {
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId>& operator=();
	iterator();
	iterator();
	iterator();
	const_iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> operator ri::chain::impl::const_iterator<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>();
};

struct iterator_common<anim_obj::AnimProp,const anim_obj::AnimProp,const ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > {
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *m_elem;
	
	iterator_common<anim_obj::AnimProp,const anim_obj::AnimProp,const ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> >& operator=();
	iterator_common();
	iterator_common();
	iterator_common();
	AnimProp* operator->();
	AnimProp& operator*();
	iterator_common<anim_obj::AnimProp,const anim_obj::AnimProp,const ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> >& operator++();
	iterator_common<anim_obj::AnimProp,const anim_obj::AnimProp,const ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> >& operator--();
	iterator_common<anim_obj::AnimProp,const anim_obj::AnimProp,const ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > operator++();
	iterator_common<anim_obj::AnimProp,const anim_obj::AnimProp,const ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > operator--();
};

struct const_iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> : iterator_common<anim_obj::AnimProp,const anim_obj::AnimProp,const ri::chain::link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> > {
};

__vtbl_ptr_type AnimatedObjectManager virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AnimatedObjectManager::~AnimatedObjectManager,
		/* .__delta2 = */ 12832
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCreate,
		/* .__delta2 = */ 26800
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropBehaviourChange,
		/* .__delta2 = */ 26808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AnimatedObjectManager::OnRuntimePropDelete,
		/* .__delta2 = */ 13408
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCollision,
		/* .__delta2 = */ 26824
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropSmashed,
		/* .__delta2 = */ 26832
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<AnimatedObjectManager,ESingletonType_AnimatedObjectManager,ECageType_End> singleton_AnimatedObjectManager;
Handle anim_obj::InvalidHandle;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type prop::ICallbackReceiver virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::~ICallbackReceiver,
		/* .__delta2 = */ 26752
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCreate,
		/* .__delta2 = */ 26800
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropBehaviourChange,
		/* .__delta2 = */ 26808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropDelete,
		/* .__delta2 = */ 26816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCollision,
		/* .__delta2 = */ 26824
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropSmashed,
		/* .__delta2 = */ 26832
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void AnimatedObjectManager::Step() {
	MAv2 spool_centre;
	float spool_radiusSq;
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> p;
}

bool AnimatedObjectManager::FindAnimatedObjectData(PI_MODEL_HANDLE model_handle, AnimData *&anim_object_data) {
	CAutoPtr<AnimatedObjectDataModule,int> *iter;
	size_t index;
	CAutoPtr<AnimatedObjectDataModule,int> *this;
	CAutoPtr<AnimatedObjectDataModule,int> *this;
	unsigned int nContainerID;
	CAutoPtr<AnimatedObjectDataModule,int> *this;
}

Handle AnimatedObjectManager::CreateAnimatedProp(RuntimeInstRef instance_ref, uint32_t creation_flags) {
	AnimData *anim_object_data;
	CreationData prop_create;
	Handle prop_handle;
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	uint128_t t2;
	uint128_t t1;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	Flags<4096> *this;
}

Handle AnimatedObjectManager::CreateAnimatedProp(CreationData &prop_creation_data, PI_MODEL_HANDLE model_handle, uint32_t creation_flags) {
	AnimData *anim_object_data;
	CreationData prop_create;
	Handle prop_handle;
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
}

Handle AnimatedObjectManager::CreateAnimatedProp(Handle prop_handle) {
	AnimData *anim_object_data;
	Handle prop_handle;
	unsigned int nContainerID;
	unsigned int nId;
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
}

float AnimatedObjectManager::GetAnimTime(Handle anim_obj_handle) {
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

MAm4 static_inst::Instance::GetRotationOnlyTransform() {
	float cos_a;
	float sin_a;
	MAv4 position;
	Instance *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal col0_0;
	MAreal col0_2;
	MAreal col2_2;
	MAm4 result;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

void prop::ICallbackReceiver::OnRuntimePropCreate() {}

void prop::ICallbackReceiver::OnRuntimePropBehaviourChange() {}

bool prop::ICallbackReceiver::OnRuntimePropCollision() {}

void prop::ICallbackReceiver::OnRuntimePropSmashed() {}

Handle AnimatedObjectManager::CreateAnimatedProp(RuntimeInstRef instance_ref) {}

Handle AnimatedObjectManager::CreateAnimatedProp(CreationData &prop_creation_data, PI_MODEL_HANDLE model_handle) {}

Handle AnimatedObjectManager::CreateAnimatedProp(CreationData &prop_creation_data) {}

bool AnimatedObjectManager::IsAnimObjectPointer(void *pointer) {
	size_t offset;
}

bool AnimatedObjectManager::IsValidAnimObjectHandle(Handle anim_obj_handle) {
	void *pointer;
	size_t offset;
}

AnimatedObjectManager* AnimatedObjectManager::AnimatedObjectManager() {
	ICallbackReceiver *this;
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	AnimProp *p;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what;
}

void AnimatedObjectManager::~AnimatedObjectManager(int __in_chrg) {
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	ICallbackReceiver *this;
	int __in_chrg;
}

void AnimatedObjectManager::Initialise() {}

void AnimatedObjectManager::DeleteAnimatedProp(Handle anim_obj_handle) {
	AnimatedObjectManager *this;
	Handle anim_obj_handle;
	void *pointer;
	AnimatedObjectManager *this;
	size_t offset;
}

void AnimatedObjectManager::DeleteAnimatedProp(AnimProp &anim_prop) {
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what;
}

Handle AnimatedObjectManager::GetAnimatedObjectPropHandle(Handle anim_obj_handle) {
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
}

void AnimatedObjectManager::OnRuntimePropDelete(Handle prop_handle, void *user_data) {
	AnimatedObjectManager *this;
}

void AnimatedObjectManager::ClearAnimatedObjects() {
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	AnimatedObjectManager *this;
}

void AnimatedObjectManager::SetAnimTime(Handle anim_obj_handle, float anim_time, EComponent component) {
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
}

void AnimatedObjectManager::SetAnimSpeed(Handle anim_obj_handle, float multiplier) {
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
	float multiplier;
}

void AnimatedObjectManager::SetInverted(Handle anim_obj_handle, bool invert) {
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
}

void AnimatedObjectManager::Play(Handle anim_obj_handle) {
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
}

void AnimatedObjectManager::Pause(Handle anim_obj_handle) {
	Handle anim_obj_handle;
	void *pointer;
	size_t offset;
}

void void ri::chain::insert<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>(link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &where, link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what) {}

creator_function_return_type hamster::CHamsterObjectCreator<AnimatedObjectManager, AnimatedObjectManager>::Create() {
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *this;
	AnimProp *p;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what;
}

void prop::ICallbackReceiver::~ICallbackReceiver(int __in_chrg) {}

void prop::ICallbackReceiver::OnRuntimePropDelete() {}

void void ri::chain::unlink<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>(link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what) {}

void _GLOBAL_$I$z__Projects_Driver4_Simulation_AnimatedObjects_AnimatedObjectManager.cpp5Eaaaa() {}
