// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMATEDOBJECTMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMATEDOBJECTMANAGER_H

struct ICallbackReceiver {
	__vtbl_ptr_type *$vf26322;
	
	ICallbackReceiver& operator=();
	ICallbackReceiver();
	ICallbackReceiver();
	/* vtable[1] */ virtual ICallbackReceiver(ICallbackReceiver*, int, void);
	/* vtable[2] */ virtual void OnRuntimePropCreate();
	/* vtable[3] */ virtual void OnRuntimePropBehaviourChange();
	/* vtable[4] */ virtual void OnRuntimePropDelete();
	/* vtable[5] */ virtual bool OnRuntimePropCollision();
	/* vtable[6] */ virtual void OnRuntimePropSmashed();
};

struct RuntimeInstRef {
	Region *m_region;
	uint32_t m_index;
};

struct CreationData {
	MAm4 m_instance_to_world;
	MAv4 m_velocity;
	MAv4 m_ang_velocity;
	PI_MODEL_HANDLE m_model_handle;
	RegionId m_region_id;
	Overrides m_overrides;
	ICallbackReceiver *m_callback_receiver;
	void *m_user_data;
	uint32_t m_creation_flags;
};

// warning: multiple differing types with the same name (name not equal)
struct Handle {
private:
	AnimProp *m_anim_prop;
	uint32_t m_issue_number;
};

struct link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> {
private:
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *m_next;
	link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> *m_prev;
};

struct head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> : link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> {
	head(head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId>*, int, void);
	head();
	const_iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> begin();
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> begin();
	const_iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> end();
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> end();
	AnimProp& front();
	AnimProp& front();
	AnimProp& back();
	AnimProp& back();
	bool empty();
	void clear();
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> insert();
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> insert();
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> erase();
	iterator<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> erase();
	size_t size();
	void push_front();
	void push_back();
	void splice();
	void splice();
private:
	head();
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId>& operator=();
};

struct AnimatedObjectManager : ICallbackReceiver {
private:
	AnimProp m_anim_object[30];
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> m_free_anim_objects;
	head<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> m_used_anim_objects;
	
public:
	AnimatedObjectManager& operator=();
	AnimatedObjectManager();
	AnimatedObjectManager();
	/* vtable[1] */ virtual AnimatedObjectManager(AnimatedObjectManager*, int, void);
	void Initialise();
	void Step();
	bool FindAnimatedObjectData(PI_MODEL_HANDLE model_handle, AnimData *&anim_object_data);
	Handle CreateAnimatedProp(CreationData &prop_creation_data);
	Handle CreateAnimatedProp();
	Handle CreateAnimatedProp();
	Handle CreateAnimatedProp();
	Handle CreateAnimatedProp();
	Handle CreateAnimatedProp();
	bool IsValidAnimObjectHandle(Handle anim_obj_handle);
	void DeleteAnimatedProp(AnimProp &anim_prop);
	Handle GetAnimatedObjectPropHandle(Handle anim_obj_handle);
	float GetAnimTime(Handle anim_obj_handle);
	void SetAnimTime(Handle anim_obj_handle, float anim_time, EComponent component);
	void SetAnimSpeed(Handle anim_obj_handle, float multiplier);
	void SetInverted(Handle anim_obj_handle, bool invert);
	void Play(Handle anim_obj_handle);
	void Pause(Handle anim_obj_handle);
private:
	void DeleteAnimatedProp();
	/* vtable[4] */ virtual void OnRuntimePropDelete(Handle prop_handle, void *user_data);
	void ClearAnimatedObjects();
	bool IsAnimObjectPointer(void *pointer);
};

enum EComponent {
	EComponent_Translation = 1,
	EComponent_Rotation = 2,
	EComponent_Both = 3
};

extern __vtbl_ptr_type AnimatedObjectManager virtual table[8];
extern CSingleton<AnimatedObjectManager,ESingletonType_AnimatedObjectManager,ECageType_End> singleton_AnimatedObjectManager;
extern Handle anim_obj::InvalidHandle;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type prop::ICallbackReceiver virtual table[8];

void AnimatedObjectManager::~AnimatedObjectManager(int __in_chrg);
void void ri::chain::insert<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>(link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &where, link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what);
creator_function_return_type hamster::CHamsterObjectCreator<AnimatedObjectManager, AnimatedObjectManager>::Create();
void prop::ICallbackReceiver::~ICallbackReceiver(int __in_chrg);
void void ri::chain::unlink<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>(link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_AnimatedObjects_AnimatedObjectManager.cpp5Eaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMATEDOBJECTMANAGER_H
