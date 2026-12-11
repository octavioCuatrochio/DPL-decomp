// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORFACTORY_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORFACTORY_H

struct CLifeActorFactory {
private:
	size_t m_DataLength;
	void *m_pData;
	ILifeActorCollection *m_pCollection;
	
public:
	CLifeActorFactory& operator=();
	CLifeActorFactory();
	CLifeActorFactory();
	CLifeActorFactory(CLifeActorFactory*, int, void);
	void CreateActors();
	void DeleteActors();
	void InitialiseActors(CLifePropertyStream *pPropertyStream, SLifeDataObjects *pDataObjects);
	void Initialise(void *pData, size_t length);
	void Release();
	CAutoPtr<ILifeActor,int> GetActor(uint32 index);
	CAutoPtr<const ILifeActor,int> GetActor();
	CAutoPtr<ILifeActor,int> GetActorByUID(uint64 index);
	ILifeActorCollection* collectionPtr();
private:
	void CreateActor(ActorEntry &entry);
	EFactoryType GetActorFactoryType(uint8 nId);
};

struct ILifeActorCollection : IInterface {
	ILifeActorCollection& operator=();
	ILifeActorCollection();
	ILifeActorCollection();
	/* vtable[1] */ virtual ILifeActorCollection(ILifeActorCollection*, int, void);
	/* vtable[2] */ virtual uint32 GetCount();
	/* vtable[3] */ virtual void Remove();
	/* vtable[4] */ virtual void Remove();
	/* vtable[5] */ virtual void AddActor();
	/* vtable[6] */ virtual ILifeActor* GetActor();
	/* vtable[7] */ virtual ILifeActor* GetActor();
	/* vtable[8] */ virtual ILifeActor* GetActorByUID();
};

extern CFactory<CLifeActorFactory,EFactoryType_LifeActorFactory,ECageType_End> factory_lifeActorFactory;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeActorFactory::~CLifeActorFactory(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeActorFactory, CLifeActorFactory>::Create();
void void hamster::SHamsterDelete::operator()<ILifeActorCollection>(ILifeActorCollection *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_ActorFactory.cppeKaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_ACTORFACTORY_H
