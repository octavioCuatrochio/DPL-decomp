// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_DEBUG_LIFESYSTEMDEBUG_H
#define PROJECTS_DRIVER4_LIFE_DEBUG_LIFESYSTEMDEBUG_H

struct SLifeEventFingerprint {
	bool m_bFingerprintFound;
	uint16 m_eventID;
	unsigned char m_pStructureKey[16];
	unsigned char m_pNodePropertiesKey[16];
	unsigned char m_pActorPropertiesKey[16];
};

struct CLifeDebug {
private:
	FILE *m_hFile;
	RI_HFILE m_hLogFile;
	bool m_abortAnyMoreAttempts;
	int m_fileHandle;
	int m_cp;
	char m_buffer[4000];
	
public:
	CLifeDebug& operator=();
	CLifeDebug();
	CLifeDebug();
	CLifeDebug(CLifeDebug*, int, void);
	void Initialise(int mission_id, SLifeEventFingerprint &fingerprint);
	void Release();
	void Step();
	void Draw(CAutoPtr<IViewport,int> pViewport);
	void Clear();
	void AddMessage(char *szExpression);
	void AddErrorMessage(char *szExpression);
	void AddLogMessage();
	void AddLogMessage();
	void AddNodeLogMessage(uint64 uid, char *detail, char *event);
	void AddNodeDebugMessage(uint64 uid, char *message);
	void AddActorLogMessage(uint64 uid, char *detail, char *event);
	void AddCounterLogMessage(char *name, char *event, int value);
private:
	void CreateLogIfNecessary(char *filename);
	void WriteSummaryEvent(SLifeEventFingerprint &fingerprint);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

int lifeOpenFile(char *name, bool create);
void lifeCloseFile(int hfile);
bool lifeFileOk(int hfile);
void lifeWriteFile(int hfile, char *outString);
int lifeGetFilePosition(int hfile);
void CLifeDebug::~CLifeDebug(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_DEBUG_LIFESYSTEMDEBUG_H
