// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFEINSTANCES_H
#define PROJECTS_DRIVER4_LIFE_LIFEINSTANCES_H

struct CAutoPtr<ISpoolableMissionObject,int> {
	ISpoolableMissionObject *m_pPointer;
	
	CAutoPtr<ISpoolableMissionObject,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ISpoolableMissionObject,int>& operator=();
	ISpoolableMissionObject* operator->();
	ISpoolableMissionObject* operator ISpoolableMissionObject *();
	bool operator<();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<ISpoolableMissionObject,int>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<CLifeInstances::SCreationInfo,fuz::fixed_list_node_pointers> *data;
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern __vtbl_ptr_type CLifeSystem_SoftSaveVehicle::ResidentAreaDependantInterface virtual table[5];
extern __vtbl_ptr_type CLifeSystem_SoftSaveVehicle virtual table[5];
extern CLifeInstances g_lifeInstances;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern size_t boost::mpl::size_t<2>::value;
extern __vtbl_ptr_type IInterface virtual table[3];
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
CLifeInstances& getLifeInstanceManager();
void CLifeSystem_SoftSaveVehicle::~CLifeSystem_SoftSaveVehicle(int __in_chrg);
void ri::singleton<SLifeEventDebugging>::destroy_node();
void void hamster::SHamsterDelete::operator()<ISpoolableMissionObject>(ISpoolableMissionObject *pPointer);
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeInstances.cppoSaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFEINSTANCES_H
