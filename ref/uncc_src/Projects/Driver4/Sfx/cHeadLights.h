// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_CHEADLIGHTS_H
#define PROJECTS_DRIVER4_SFX_CHEADLIGHTS_H

struct cFixedStack<sHeadlightsOnRoad,10> {
private:
	sHeadlightsOnRoad m_Stack[10];
	sHeadlightsOnRoad *m_pNext;
	
public:
	cFixedStack();
	bool empty();
	int size();
	sHeadlightsOnRoad& top();
	void push();
	void pop();
	void pop();
	sHeadlightsOnRoad& operator[]();
	sHeadlightsOnRoad& operator[]();
	void reset();
	void clear();
	sHeadlightsOnRoad* raw();
private:
	cFixedStack();
	cFixedStack<sHeadlightsOnRoad,10>& operator=();
};

struct cHeadLights : IDrawToModelContainer {
private:
	cFixedStack<sHeadlightsOnRoad,10> m_HLReq;
	MAm4 m_lastcam;
	bool m_bHaveValidCamera;
	uint m_cachemaxI;
	float m_cachemaxL;
	cQuadDecalBucket *m_pBucket;
	CAutoPtr<IModelContainer,int> m_piRTMMC;
	float m_intensity;
	
public:
	cHeadLights& operator=();
	cHeadLights();
	/* vtable[2] */ virtual void Draw(CAutoPtr<IModelContainer,int> piMC);
private:
	cHeadLights();
	/* vtable[1] */ virtual cHeadLights(cHeadLights*, int, void);
	void Initialise();
	void Shutdown();
	void Step();
	void PreDraw();
	void Draw();
	bool Valid();
	void AddHeadlights(sHeadlightsOnRoad &req);
	void SetHeadlightsIntensity(float intensity);
};

extern __vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4];
extern __vtbl_ptr_type cHeadLights virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg);
void cHeadLights::~cHeadLights(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_CHEADLIGHTS_H
