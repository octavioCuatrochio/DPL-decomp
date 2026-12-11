// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_OVERLAYS_CBARFILLER_H
#define PROJECTS_DRIVER4_OVERLAYS_CBARFILLER_H

struct CBarFiller {
private:
	SGameOverlayGraphic *m_pGraphic;
	SGameOverlayText *m_pText;
	CAutoPtr<ILifeActor,int> m_piActor;
	float m_fValue;
	float m_fMaxWidth;
	
public:
	CBarFiller& operator=();
	CBarFiller();
	CBarFiller();
	void Initialise(COverlays *pcOverlays, int *pIDs, int groupID);
	void Release();
	void Activate(CAutoPtr<ILifeActor,int> piActor);
	void Deactivate();
	void Update();
	bool IsActive();
	void SetValue(int32 iVal);
	float GetValue();
};

extern typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node();
FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void ri::singleton<SLifeEventDebugging>::destroy_node();
void ri_detail::singleton::delete_all();
SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get();

#endif // PROJECTS_DRIVER4_OVERLAYS_CBARFILLER_H
