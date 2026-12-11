// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_STATUSWATCH_H
#define PROJECTS_DRIVER4_LIFE_NODES_STATUSWATCH_H

struct CLifeNodeStateChangeHelper {
private:
	bool m_bInitialised;
	bool m_state;
	
public:
	CLifeNodeStateChangeHelper& operator=();
	CLifeNodeStateChangeHelper();
	CLifeNodeStateChangeHelper();
	void Initialise();
	bool HasStateChangedAndSet();
};

extern __vtbl_ptr_type CStatusWatchNode virtual table[19];
extern CFactory<CStatusWatchNode,EFactoryType_StatusWatchNode,ECageType_MissionNodes_Small> factory_statusWatchNode;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CStatusWatchNode::~CStatusWatchNode(int __in_chrg);
creator_function_return_type hamster::CCagedObjectCreator<CStatusWatchNode, ILifeNode, 38>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_StatusWatch.cpp5laaaa();

#endif // PROJECTS_DRIVER4_LIFE_NODES_STATUSWATCH_H
