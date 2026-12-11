// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_NODES_BASELIFENODE_H
#define PROJECTS_DRIVER4_LIFE_NODES_BASELIFENODE_H

typedef long int int64_t;
typedef int64_t int64;

struct BaseLifeNode : ILifeNode {
protected:
	CAutoPtr<CLifeEventData,int> m_pOwner;
private:
	uint64 m_UID;
	WireCollection m_wireCollection;
	uint8 m_eState;
	bool m_bEnabled;
	
public:
	BaseLifeNode();
	/* vtable[1] */ virtual BaseLifeNode(BaseLifeNode*, int, void);
	/* vtable[6] */ virtual bool IsEnabled();
	bool IsReusable();
	/* vtable[2] */ virtual int Update();
	/* vtable[4] */ virtual void Enable();
	/* vtable[5] */ virtual void Disable();
	/* vtable[3] */ virtual void Render();
	/* vtable[7] */ virtual void Initialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pO, uint64 uid);
	/* vtable[8] */ virtual void SetNodeName();
	/* vtable[9] */ virtual char* GetNodeName();
	/* vtable[10] */ virtual int GetOwnerID();
	/* vtable[11] */ virtual int64 GetUID();
	CAutoPtr<CLifeEventData,int> GetOwner();
protected:
	void InternalEnable();
	void InternalDisable();
private:
	BaseLifeNode();
	BaseLifeNode& operator=();
	void FireWire(int wireType);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate();
	/* vtable[17] */ virtual int OnUpdate();
};

extern __vtbl_ptr_type BaseLifeNode virtual table[19];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
void BaseLifeNode::~BaseLifeNode(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_NODES_BASELIFENODE_H
