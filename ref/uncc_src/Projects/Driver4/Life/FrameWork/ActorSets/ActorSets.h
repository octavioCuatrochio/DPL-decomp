// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORSETS_ACTORSETS_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORSETS_ACTORSETS_H

struct CActorSets {
private:
	size_t m_DataLength;
	void *m_pDataBlock;
	CAutoPtr<CLifeActorFactory,int> m_pActorFactory;
	
public:
	CActorSets& operator=();
	CActorSets();
	CActorSets();
	CActorSets(CActorSets*, int, void);
	void Initialise(void *pData, size_t length);
	void Release();
	bool GetCollection(int index, CActorSetCollection &set);
	void SetActorFactory(CAutoPtr<CLifeActorFactory,int> pFactory);
};

extern CFactory<CActorSets,EFactoryType_ActorSets,ECageType_End> factory_actorSets;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CActorSets::~CActorSets(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CActorSets, CActorSets>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorSets_ActorSets.cpp2Kaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORSETS_ACTORSETS_H
