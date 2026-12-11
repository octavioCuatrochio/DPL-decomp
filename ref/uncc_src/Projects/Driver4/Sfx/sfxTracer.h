// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFXTRACER_H
#define PROJECTS_DRIVER4_SFX_SFXTRACER_H

typedef struct {
	MAv4 vecStart;
	MAv4 vecEnd;
	float fLifeRemaining;
	float fDisplacement;
	bool bActive;
	bool bFat;
} sTracer;

struct CSfxTracer {
private:
	CAutoPtr<IRuntimeModelModule,int> m_RuntimeQuads;
	sTracer m_a_Tracers[32];
	
public:
	CSfxTracer& operator=();
	CSfxTracer();
private:
	CSfxTracer();
	CSfxTracer(CSfxTracer*, int, void);
	void Initialise();
	void Shutdown();
	void Step();
	void Draw(CAutoPtr<IViewport_Draw,int> piViewport);
	void SetVert(SStripVertexPNTC &vert, MAv4ref pos, MAv4ref norm, MAreal u, MAreal v, MAv4ref colour, int iTreeType);
public:
	void AddTracer(MAv4 vecStart, MAv4 vecEnd, bool bFatTracer);
};

extern float g_fTracerLength;
extern float g_fTracerSize;
extern float g_fTracerSizeFat;
extern float g_fTracerVelocity;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfxTracer::~CSfxTracer(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFXTRACER_H
