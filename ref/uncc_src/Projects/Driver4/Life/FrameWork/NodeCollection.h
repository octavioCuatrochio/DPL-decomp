// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_NODECOLLECTION_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_NODECOLLECTION_H

struct CAutoPtr<ILifeNode,int> {
	ILifeNode *m_pPointer;
	
	CAutoPtr<ILifeNode,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeNode,int>& operator=();
	ILifeNode* operator->();
	ILifeNode* operator ILifeNode *();
	bool operator<();
};

extern CFactory<CLifeNodeCollection<1024>,EFactoryType_LifeNodeCollection,ECageType_LifeNodeCollection> entire_node_collection;
extern CFactory<CLifeNodeCollection<1024>,EFactoryType_ActiveLifeNodeCollection,ECageType_LifeNodeCollection> active_node_collection;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type CLifeNodeCollection<1024> virtual table[11];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CCagedObjectCreator<CLifeNodeCollection<1024>, ILifeNodeCollection, 29>::Create();
void CLifeNodeCollection<1024>::~CLifeNodeCollection(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NodeCollection.cppRJaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_NODECOLLECTION_H
