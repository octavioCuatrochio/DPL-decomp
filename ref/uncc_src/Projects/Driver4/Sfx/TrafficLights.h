// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_TRAFFICLIGHTS_H
#define PROJECTS_DRIVER4_SFX_TRAFFICLIGHTS_H

struct CTrafficLightManager : IDataObserver {
private:
	CAutoPtr<IRuntimeModelModule,int> m_piRTTrafficLights;
	float m_fLightOffset;
	bool m_bVertsPresent;
	
public:
	CTrafficLightManager& operator=();
	CTrafficLightManager();
	CTrafficLightManager();
	/* vtable[1] */ virtual CTrafficLightManager(CTrafficLightManager*, int, void);
	void Step();
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	void Initialise();
protected:
	/* vtable[2] */ virtual void OnDataEvent(void *event_data, void *user_data);
	void SearchForTrafficLights();
private:
	void CreateTrafficLightVert(uint32_t uiVertexNum, MAm4ref m4Transform, float fXOffset, float fYOffset, float fZOffset, float fU, float fV, float fR, float fG, float fB);
};

extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> > virtual table[3];
extern __vtbl_ptr_type attractor::ArrayInserter<SAttractorTrafficLight> virtual table[4];
extern __vtbl_ptr_type CTrafficLightManager virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CTrafficLightManager,ESingletonType_TrafficLightManager,ECageType_End> singleton_trafficlightManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IDataObserver virtual table[4];

SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val);
void attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorTrafficLight> >::AddResult(Base &attractor, float distSq);
void CTrafficLightManager::~CTrafficLightManager(int __in_chrg);
void attractor::ArrayInserter<SAttractorTrafficLight>::~ArrayInserter(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CTrafficLightManager, CTrafficLightManager>::Create();
void IDataObserver::~IDataObserver(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Sfx_TrafficLights.cppuJaaaa();

#endif // PROJECTS_DRIVER4_SFX_TRAFFICLIGHTS_H
