// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFENODEITERATOR_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFENODEITERATOR_H

struct ILifeNode : ILifeEntity {
	ILifeNode& operator=();
	ILifeNode();
	ILifeNode();
	/* vtable[1] */ virtual ILifeNode(ILifeNode*, int, void);
	/* vtable[4] */ virtual void Enable();
	/* vtable[5] */ virtual void Disable();
	/* vtable[6] */ virtual bool IsEnabled();
	/* vtable[7] */ virtual void Initialise();
	/* vtable[8] */ virtual void SetNodeName();
	/* vtable[9] */ virtual char* GetNodeName();
	/* vtable[10] */ virtual int GetOwnerID();
	/* vtable[11] */ virtual int64 GetUID();
};

struct CAutoPtr<ILifeNodeCollection,int> {
	ILifeNodeCollection *m_pPointer;
	
	CAutoPtr<ILifeNodeCollection,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeNodeCollection,int>& operator=();
	ILifeNodeCollection* operator->();
	ILifeNodeCollection* operator ILifeNodeCollection *();
	bool operator<();
};

struct LifeNodeIterator {
private:
	uint32 m_uCurrent;
	CAutoPtr<ILifeNodeCollection,int> m_Collection;
	
	LifeNodeIterator* operator&();
	LifeNodeIterator* operator&();
public:
	LifeNodeIterator(CAutoPtr<ILifeNodeCollection,int> collection);
	LifeNodeIterator();
	LifeNodeIterator();
	LifeNodeIterator(LifeNodeIterator*, int, void);
	void Next();
	void Reset();
	void Remove();
	void DeleteNode();
	bool IsDone();
	LifeNodeIterator& operator=(LifeNodeIterator &other);
	LifeNodeIterator& operator++();
	LifeNodeIterator operator++();
	ILifeNode* GetNode();
	ILifeNode* GetNode();
	ILifeNode* operator->();
	ILifeNode* operator->();
	uint32 GetIndex();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void LifeNodeIterator::~LifeNodeIterator(int __in_chrg);
void void hamster::SHamsterDelete::operator()<ILifeNode>(ILifeNode *pPointer);

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFENODEITERATOR_H
