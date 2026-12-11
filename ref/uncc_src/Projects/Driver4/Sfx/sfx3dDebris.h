// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_SFX3DDEBRIS_H
#define PROJECTS_DRIVER4_SFX_SFX3DDEBRIS_H

typedef struct {
	MAm4 mMatrix;
	MAv4 vVelocity;
	int iLife;
	int iSpinIndex;
	short unsigned int sColorR;
	short unsigned int sColorG;
	short unsigned int sColorB;
	short unsigned int sState;
} tCSfx3dDebrisInstance;

struct CSfx3dDebris {
private:
	float m_fGameTime;
	CAutoPtr<IModelContainer,int> m_pModelContainer;
	MAm4 m_SpinMatrixTable[6];
	int m_iSpinMatrixTableIndex;
	tCSfx3dDebrisInstance m_DebrisInstances[50];
	int m_iDebrisInstancesIndex;
	int m_iDebrisNumber;
	MAv4 m_vDebrisVertices[200];
	float m_fColorR;
	float m_fColorG;
	float m_fColorB;
	
public:
	CSfx3dDebris& operator=();
	CSfx3dDebris();
	CSfx3dDebris();
	CSfx3dDebris(CSfx3dDebris*, int, void);
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport, float fDrawTimeFraction);
	void Reset();
	void SetDebrisColor();
	void Smash();
	void Smash();
	void Spin();
	void Spin();
	void Explode();
	void Explode();
private:
	float GetHeightOfGround();
	void SetSpinMatrix(MAm4 *pMatrix, float fX, float fY, float fZ);
	int SpawnDebris(float fPosX, float fPosY, float fPosZ, float fDirX, float fDirY, float fDirZ, float fThrowScale, int iNbFlecks, bool bRandomSpray);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CSfx3dDebris::~CSfx3dDebris(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_SFX3DDEBRIS_H
