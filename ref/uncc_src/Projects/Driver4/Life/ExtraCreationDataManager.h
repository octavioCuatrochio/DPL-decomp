// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_EXTRACREATIONDATAMANAGER_H
#define PROJECTS_DRIVER4_LIFE_EXTRACREATIONDATAMANAGER_H

// warning: multiple differing types with the same name (descriptor not equal)
struct type {
	char a;
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern CSingleton<CExtraCreationDataManager,ESingletonType_ExtraCreationDataManager,ECageType_End> singleton_ecdm;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();
void ri::singleton<SLifeEventDebugging>::destroy_node();
creator_function_return_type hamster::CHamsterObjectCreator<CExtraCreationDataManager, CExtraCreationDataManager>::Create();
void ri_detail::singleton::delete_all();
void _GLOBAL_$I$z__Projects_Driver4_Life_ExtraCreationDataManager.cppywaaaa();

#endif // PROJECTS_DRIVER4_LIFE_EXTRACREATIONDATAMANAGER_H
