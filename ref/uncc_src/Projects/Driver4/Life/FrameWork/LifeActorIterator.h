// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEACTORITERATOR_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEACTORITERATOR_H

struct ILifeActor : IQueryActorInterface {
	ILifeActor& operator=();
	ILifeActor();
	ILifeActor();
	/* vtable[1] */ virtual ILifeActor(ILifeActor*, int, void);
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise();
	/* vtable[3] */ virtual uint64 GetUID();
	/* vtable[4] */ virtual CAutoPtr<ISpoolableMissionObject,int> CreateInstance();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
};

struct CAutoPtr<ILifeActorCollection,int> {
	ILifeActorCollection *m_pPointer;
	
	CAutoPtr<ILifeActorCollection,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeActorCollection,int>& operator=();
	ILifeActorCollection* operator->();
	ILifeActorCollection* operator ILifeActorCollection *();
	bool operator<();
};

struct LifeActorIterator {
private:
	uint32 m_uCurrent;
	CAutoPtr<ILifeActorCollection,int> m_Collection;
	
	LifeActorIterator* operator&();
	LifeActorIterator* operator&();
public:
	LifeActorIterator(CAutoPtr<ILifeActorCollection,int> collection);
	LifeActorIterator();
	LifeActorIterator();
	LifeActorIterator(LifeActorIterator*, int, void);
	void Next();
	void Reset();
	void Remove();
	void DeleteActor();
	bool IsDone();
	LifeActorIterator& operator=(LifeActorIterator &other);
	LifeActorIterator& operator++();
	LifeActorIterator operator++();
	ILifeActor* GetActor();
	ILifeActor* GetActor();
	ILifeActor* operator->();
	ILifeActor* operator->();
	uint32 GetIndex();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void LifeActorIterator::~LifeActorIterator(int __in_chrg);
void void hamster::SHamsterDelete::operator()<ILifeActor>(ILifeActor *pPointer);

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEACTORITERATOR_H
