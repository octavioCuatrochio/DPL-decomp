// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SFX_CBLOBSHADOWS_H
#define PROJECTS_DRIVER4_SFX_CBLOBSHADOWS_H

struct cBlobShadows : IDrawToModelContainer {
private:
	CAutoPtr<IModelContainer,int> m_piRTMMC;
	CAutoPtr<IModelContainer,int> m_piCarRTMMC;
	cQuadDecalBucket *m_pBucket;
	cQuadDecalBucket *m_pCarBucket;
	uint m_nDrawn;
	uint m_nCarDrawn;
	
public:
	cBlobShadows& operator=();
	cBlobShadows();
	/* vtable[2] */ virtual void Draw(CAutoPtr<IModelContainer,int> piMC);
private:
	cBlobShadows();
	/* vtable[1] */ virtual cBlobShadows(cBlobShadows*, int, void);
	void Initialise();
	void Shutdown();
	void Step();
	void PreDraw();
	void Draw();
	bool Valid();
	void AddBlobShadow(sBlobShadow &req);
};

extern __vtbl_ptr_type CDeleteRuntimeModelContainer virtual table[4];
extern __vtbl_ptr_type cBlobShadows virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CDeleteRuntimeModelContainer::~CDeleteRuntimeModelContainer(int __in_chrg);
void cBlobShadows::~cBlobShadows(int __in_chrg);

#endif // PROJECTS_DRIVER4_SFX_CBLOBSHADOWS_H
