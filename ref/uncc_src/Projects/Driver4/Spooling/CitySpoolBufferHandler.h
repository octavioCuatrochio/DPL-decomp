// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SPOOLING_CITYSPOOLBUFFERHANDLER_H
#define PROJECTS_DRIVER4_SPOOLING_CITYSPOOLBUFFERHANDLER_H

struct SpoolManagerBufferHandler {
private:
	CAutoPtr<CitySpoolBuffer,int> m_piBuffer;
	int m_size;
	SpoolableEntity *m_ownedBy;
	bool m_ditching;
	bool m_loadFailed;
	bool m_active;
	
public:
	SpoolManagerBufferHandler& operator=();
	SpoolManagerBufferHandler();
	SpoolManagerBufferHandler();
	void Initialise(ESpoolType eSpoolType, int nSize);
	void Release();
	bool IsFree();
	void StartLoading(SpoolableEntity *pThingToLoad);
	void DitchContents();
	int GetSize();
	float TTN();
	void UpdateActivationState();
	bool ContainsAnInteriorInt();
	int LockBuffer();
	int UnlockBuffer();
	bool IsBufferLocked();
	void* GetData();
	SpoolableEntity* GetEntity();
};

extern int _registerunregistercount;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SPOOLING_CITYSPOOLBUFFERHANDLER_H
