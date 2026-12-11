// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_NODEFACTORY_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_NODEFACTORY_H

struct CLifeNodeFactory {
private:
	size_t m_DataLength;
	void *m_pData;
	ILifeNodeCollection *m_pCollection;
	
public:
	CLifeNodeFactory& operator=();
	CLifeNodeFactory();
	CLifeNodeFactory();
	CLifeNodeFactory(CLifeNodeFactory*, int, void);
	void CreateNodes();
	void DeleteNodes();
	void InitialiseNodes(CLifePropertyStream *pPropertyStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	void Initialise(void *pData, size_t length);
	void Release();
	void EnableNode(uint32 index);
	ILifeNode* GetNode(uint32 index);
private:
	void CreateNode(NodeEntry &entry);
	EFactoryType GetNodeFactoryType(uint8 nodeIdent);
};

extern CAutoPtr<ILifeNode,int> g_nodeBeingInitialised;
extern CFactory<CLifeNodeFactory,EFactoryType_LifeNodeFactory,ECageType_End> factory_missionNodeFactory;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* LifeSystem::GetNodeTypeAsString(uint8 nodeIdent);
void CLifeNodeFactory::~CLifeNodeFactory(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeNodeFactory, CLifeNodeFactory>::Create();
void void hamster::SHamsterDelete::operator()<ILifeNodeCollection>(ILifeNodeCollection *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_NodeFactory.cppsNaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_NODEFACTORY_H
