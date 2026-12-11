// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_AUDIOVIDEO_SOURCE_AUDIOVIDEO_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_AUDIOVIDEO_SOURCE_AUDIOVIDEO_H

typedef void (*SoundCallback)(/* parameters unknown */);

enum ESoundMode {
	eSoundMode_Mono = 0,
	eSoundMode_Stereo = 1,
	eSoundMode_Surround = 2,
	eSoundMode_Surround_2CH = 3
};

typedef struct {
	uint nSamples;
	SNDSample samples[16];
} SNDBank;

typedef struct {
	uint32 status;
	uint8 *pIOPBuffer;
	uint32 bufferSize;
	unsigned char unused[4];
} XAStatus;

struct SSifDataBuffer {
	int32 *pBuffer;
	int bufferPos;
	int cmdCount;
};

struct CCmdPacket {
private:
	bool m_bInitialised;
	CRPCClient *m_pRPCClient;
	int8 *m_pSoundStatus[2];
	SSifDataBuffer m_sdb[2];
	int m_index;
	
public:
	CCmdPacket& operator=();
	CCmdPacket();
	CCmdPacket();
	CCmdPacket(CCmdPacket*, int, void);
	bool Initialise(CRPCClient *pRPC);
	void Release();
	void AddCommand(int cmd);
	int8* Step();
};

struct CSlew<float> {
private:
	float value;
	float target;
	float incStep;
	float decStep;
	
public:
	CSlew<float>& operator=();
	CSlew();
	CSlew();
	CSlew();
	void SetTarget();
	void SetToTarget();
	void SetStepRate();
	void Setup();
	void Step();
	float operator float();
	float operator=();
	float GetTarget();
};

struct CSoundChannel {
private:
	MAv4 m_position;
	MAv4 m_velocity;
	CSlew<float> m_proxyVol;
	CSound *m_pSnd;
	MAv4 *m_pPosition;
	MAv4 *m_pVelocity;
	SoundCallback m_pCallback;
	uint32 m_flags;
	uint32 m_time;
	int32 m_uParam;
	int32 m_lastSide;
	float m_pitch;
	float m_volume;
	float m_dscale;
	short int m_voll[2];
	short int m_volr[2];
	short int m_negAng[2];
	short int m_lastAng[2];
	int16 m_bank;
	int8 m_sample;
	uint8 m_swapSide;
	uint8 m_priority;
	uint8 m_id;
	uint8 m_id2;
	uint8 m_silentCount;
	uint8 m_waitingCount;
	bool m_bJustPlayed;
	bool m_bIsAudible;
	bool m_bNoYield;
	static VolumeTable m_PL2Volumes[360];
	static VolumeTable m_StereoVolumes[181];
	static unsigned char m_StereoAngleLookup[360];
public:
	__vtbl_ptr_type *$vf13382;
	
	CSoundChannel& operator=();
	CSoundChannel();
private:
	void Initialise(CSound *pObj, bool bYield);
	bool Allocate(EChannelMode mode, int32 bank, int32 sample);
	void Update();
	void SendEvent(ESoundCallbackCause cause);
	void AudioSettingsChanged();
	void DoStuff();
	void LostHWChannel();
	void CalculateVolume();
	float VolumeFromDistance(float volume, MAv4 &pos, MAv4 &ear, float &dist, int &angle);
	bool InUse();
	bool IsLooping();
	bool IsPaused();
	bool IsReserved();
	uint8 GetPriority();
	void ForcePitchUpdate();
	void ForceVolumeUpdate();
	int MakePS2Volume(int volume, bool negate);
public:
	CSoundChannel();
	/* vtable[1] */ virtual CSoundChannel(CSoundChannel*, int, void);
	void Release();
	void Play(float fPitch, float fVolume, MAv4 *pPos, MAv4 *pVel);
	void Play();
	void Pause();
	void UnPause();
	void SetCallback(SoundCallback callback, int userParam);
	void Play();
	void SetPosition(MAv4 *pPos);
	void SetVelocity(MAv4 *pVel);
	void SetVolume(float fVolume);
	void SetPitch(float p);
	bool ChangeLoopingSample(int sample);
};

struct ChannelStatus {
	CSoundChannel *pChannel;
	uint16 uPriority;
	uint8 delayCount;
	uint8 flags;
};

struct CSound : ITimeFrame {
private:
	MAv4 m_cameraPosition;
	MAv4 m_cameraVelocity;
	CSlew<float> m_fVolumeFactor;
	ChannelStatus m_cnlstat[48];
	CSoundChannel m_cnl[150];
	SNDBank m_banks[352];
	CCmdPacket m_cCmdPacket;
	CRPCClient *m_pRPCClient;
	CRPCClient *m_pRPCClient2;
	ESoundMode m_eOutputMode;
	float m_volumes[4];
	float m_cameraAngle;
	float m_tscale;
	int m_nextID;
	int m_cameraVelocityDelay;
	bool m_bInitialised;
	
public:
	CSound& operator=();
	CSound();
private:
	ESoundMode GetOutputMode();
	int GetUniqueID();
	int GetFreeChannel(CSoundChannel *pOwner, uint priority, bool looping);
	int GetVocalChannel(CSoundChannel *pOwner);
	void ReleaseChannel(int ch);
	/* vtable[2] */ virtual void Step();
public:
	CSound();
	/* vtable[1] */ virtual CSound();
	bool Initialise();
	void Release();
	void SetTimeFactor(float factor);
	void SetCameraMatrix(MAm4 *pCameraMatrix, MAv4 *pCameraVelocity);
	void CameraChanged();
	bool Pause();
	bool UnPause();
	void StopAllSounds();
	bool SetVolume(ESoundSource source, float fVolume);
	float GetVolume(ESoundSource source);
	bool SetReverb(EReverbMode mode, float fDepth, float fDelay, float fFeedback);
	bool SetMode(ESoundMode mode);
	bool SetHeadphones();
	bool LoadBank(int bank, SNDSampleInfo *pInfo);
	void ClearBank(int bank);
	CAutoPtr<ISound2D,int> Get2DChannel(int bank, int sample);
	CAutoPtr<ISound3D,int> Get3DChannel(int bank, int sample);
	CAutoPtr<ISound2D,int> GetVocalChannel();
	CAutoPtr<ISound2D,int> GetMusicChannel(int bank, int sample);
	int GetNumDevices();
	UTF16* GetDeviceName();
	bool SetActiveDevice(int deviceNum);
};

struct CAutoPtr<ISound3D,int> {
	CSoundChannel *m_pPointer;
	
	CAutoPtr<ISound3D,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ISound3D,int>& operator=();
	CSoundChannel* operator->();
	CSoundChannel* operator CSoundChannel *();
	bool operator<();
};

struct CAutoPtr<ISound2D,int> {
	CSoundChannel *m_pPointer;
	
	CAutoPtr<ISound2D,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ISound2D,int>& operator=();
	CSoundChannel* operator->();
	CSoundChannel* operator CSoundChannel *();
	bool operator<();
};

struct IFilePS2 : IFile {
	IFilePS2& operator=();
	IFilePS2();
	IFilePS2();
	/* vtable[1] */ virtual IFilePS2(IFilePS2*, int, void);
	/* vtable[8] */ virtual bool ReadIOP();
	/* vtable[9] */ virtual bool EndOfFile();
	/* vtable[10] */ virtual void SetHighPriority();
};

typedef struct {
	void *pSrc;
	void *pDest;
	unsigned char pad[56];
} RPCMemCopyInfo;

struct CIOPFile : IFilePS2 {
private:
	CRPCClient *m_pRPCClient;
	RPCMemCopyInfo *m_pCopyInfo;
	char *m_pAddr;
	uint32 m_bytesRemaining;
	
public:
	CIOPFile& operator=();
	CIOPFile();
private:
	/* vtable[2] */ virtual bool Open(char *szName, OPENMODE mode);
	/* vtable[3] */ virtual bool Close();
	/* vtable[4] */ virtual bool Read(void *addr, uint32 length);
	/* vtable[5] */ virtual int32 Seek(int32 offset, SEEKMODE mode);
	/* vtable[6] */ virtual int32 GetSize();
	/* vtable[8] */ virtual bool ReadIOP(void *addr, uint32 length);
	/* vtable[9] */ virtual bool EndOfFile();
	/* vtable[10] */ virtual void SetHighPriority();
public:
	CIOPFile();
	/* vtable[1] */ virtual CIOPFile(CIOPFile*, int, void);
	bool Write(void *addr, uint32 length);
	/* vtable[7] */ virtual bool HasIOCompleted();
	uint32 GetWriteSize();
	void SetCompleted();
};

typedef struct {
	uint32 id;
	uint32 sampleRate;
	uint32 packSize;
	uint32 dataOffset;
	uint32 reserved1;
	uint32 dataSize;
	uint32 reserved2;
	uint32 stereo;
	unsigned char reserved3[2016];
} XAHeader;

// warning: multiple differing types with the same name (enum constant not equal)
enum EMode {
	eMode_Idle = 0,
	eMode_Waiting = 1
};

struct CAutoPtr<IFilePS2,int> {
	IFilePS2 *m_pPointer;
	
	CAutoPtr<IFilePS2,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IFilePS2,int>& operator=();
	IFilePS2* operator->();
	IFilePS2* operator IFilePS2 *();
	bool operator<();
};

struct fixed_node<CMusic::REQUEST,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	REQUEST value;
};

struct queue<CMusic::REQUEST,fuz::fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> > {
protected:
	fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> _M_c;
	
public:
	queue<CMusic::REQUEST,fuz::fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> >& operator=();
	queue();
	queue(queue<CMusic::REQUEST,fuz::fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> >*, int, void);
	queue();
	queue();
	bool empty();
	size_t size();
	REQUEST& front();
	REQUEST& front();
	REQUEST& back();
	REQUEST& back();
	void push();
	void pop();
};

struct CMusic : ITimeFrame {
private:
	CRPCClient *m_pRPCClient;
	CAutoPtr<IFilePS2,int> m_piRealFile;
	CAutoPtr<IFilePS2,int> m_piFile;
	XAHeader *m_pXAHeader;
	XAStatus *m_pInfo;
	queue<CMusic::REQUEST,fuz::fixed_list<CMusic::REQUEST,24,ri::fuz_container_failure_policy> > m_fileRequests;
	uint m_flags;
	uint32 m_dataOffset;
	uint32 m_dataSize;
	uint32 m_currentOffset;
	float m_fVolume;
	EMode m_mode;
	bool m_bHaveFile;
	bool m_bGetMusicInfo;
	bool m_bEmptyQueue;
	bool m_bRandomOffset;
	bool m_bIssued;
	
public:
	CMusic& operator=();
	CMusic();
private:
	void Reset();
	void GetMusicInfo();
	bool GetHeader();
	void CheckFunc();
	void QueueRequest(ECmd cmd, uint32 arg1, uint32 arg2);
	void HandleRequests(bool bUrgent);
public:
	CMusic();
	/* vtable[1] */ virtual CMusic(CMusic*, int, void);
	bool Play();
	void Stop();
	void Pause();
	void UnPause();
	bool IsPlaying();
	void SetVolume(float v);
	float GetVolume();
	bool Open(CIOPFile *pFile, XAVHeader *pHeader);
	void Play();
	/* vtable[2] */ virtual void Step();
};

struct CAutoPtr<IMusic,int> {
	CMusic *m_pPointer;
	
	CAutoPtr<IMusic,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMusic,int>& operator=();
	CMusic* operator->();
	CMusic* operator CMusic *();
	bool operator<();
};

struct CAutoPtr<ICDPlayer,int> {
	CCDPlayer *m_pPointer;
	
	CAutoPtr<ICDPlayer,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ICDPlayer,int>& operator=();
	CCDPlayer* operator->();
	CCDPlayer* operator CCDPlayer *();
	bool operator<();
};

struct CMusicSystem {
private:
	CAutoPtr<IMusic,int> m_piMusic;
	CAutoPtr<ICDPlayer,int> m_piCDPlayer;
	SPlayListEntry m_sEntry;
	SPlayList *m_pList;
	int m_iListPosition;
	bool m_bPlaying;
	bool m_bWasPlaying;
	bool m_bPaused;
	
public:
	CMusicSystem& operator=();
	CMusicSystem();
	CMusicSystem();
	CMusicSystem(CMusicSystem*, int, void);
	void SetPlayList(SPlayList *pList);
	void SetVolume(float fVolume);
	void Play(bool bRandomOffset);
	void Stop();
	void Pause();
	void UnPause();
	void Step();
	bool IsPlaying();
	void NextTrack();
	void PrevTrack();
private:
	bool UpdateTrack();
};

enum EReverbMode {
	REVERB_None = -1,
	REVERB_Room_Room = 0,
	REVERB_Room_Hallway = 1,
	REVERB_Room_Auditorium = 2,
	REVERB_City_Alley = 3,
	REVERB_City_ParkingLot = 4,
	REVERB_City_Streets = 5,
	REVERB_City_Subway = 6,
	REVERB_City_Underpass = 7,
	REVERB_InCar_Racer = 8,
	REVERB_InCar_Sports = 9,
	REVERB_InCar_Luxury = 10,
	REVERB_Factory_SmallRoom = 11,
	REVERB_Factory_MediumRoom = 12,
	REVERB_Factory_LargeRoom = 13,
	REVERB_Pipe_Sewer = 14,
	REVERB_Water_Underwater = 15
};

struct CAutoPtr<ISound,int> {
	CSound *m_pPointer;
	
	CAutoPtr<ISound,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ISound,int>& operator=();
	CSound* operator->();
	CSound* operator CSound *();
	bool operator<();
};

struct CRPCManager {
private:
	CRPCClient *m_pClients[4];
	
public:
	CRPCManager& operator=();
	CRPCManager();
	CRPCManager();
	CRPCManager(CRPCManager*, int, void);
	CRPCClient* GetClient(uint32 requestID);
};

struct _sif_client_data {
	_sif_rpc_data rpcd;
	unsigned int command;
	void *buff;
	void *gp;
	sceSifEndFunc func;
	void *para;
	_sif_serve_data *serve;
};

typedef _sif_client_data sceSifClientData;

struct _sif_serve_data {
	unsigned int command;
	sceSifRpcFunc func;
	void *buff;
	int size;
	sceSifRpcFunc cfunc;
	void *cbuff;
	int csize;
	sceSifClientData *client;
	void *paddr;
	unsigned int fno;
	void *receive;
	int rsize;
	int rmode;
	unsigned int rid;
	_sif_serve_data *link;
	_sif_serve_data *next;
	_sif_queue_data *base;
};

struct _sif_queue_data {
	int key;
	int active;
	_sif_serve_data *link;
	_sif_serve_data *start;
	_sif_serve_data *end;
	_sif_queue_data *next;
};

struct CRPCClient {
private:
	sceSifClientData *m_pClientData;
	uint8 *m_pSBuff;
	uint32 m_requestID;
	bool m_bBlocked;
	int m_lastRes;
	
public:
	CRPCClient& operator=();
	CRPCClient(uint32 requestID);
	CRPCClient();
	CRPCClient(CRPCClient*, int, void);
	int Send(ERPCMode mode, uint32 command, void *sendData, uint32 sendSize, void *recvData, uint32 recvSize);
	int Send();
	int Send();
	int Send();
	bool IsBusy();
	void WaitForCompletion();
	int GetResult();
	int* IOPData();
private:
	uint32 GetRequestID();
	int SendIt(ERPCMode mode, uint32 command, void *sendData, uint32 sendSize, void *recvData, uint32 recvSize);
	static void rpc_end_func(/* parameters unknown */);
};

struct IGetMovieDetails : IInterface {
	IGetMovieDetails& operator=();
	IGetMovieDetails();
	IGetMovieDetails();
	/* vtable[1] */ virtual IGetMovieDetails(IGetMovieDetails*, int, void);
	/* vtable[2] */ virtual bool GetMovieDetails();
};

struct RGBA {
	uint8 r;
	uint8 g;
	uint8 b;
	uint8 a;
};

struct SUBTITLE {
	float fBegin;
	float fEnd;
	uint32 uTextID_Effects_Justification_Language;
	RGBA fgColour;
	float xScale;
	float yScale;
};

struct SBN_BLOCK {
	uint32 nSubtitles;
	uint32 iCurrentSub;
	SUBTITLE subtitles[1];
};

struct CAutoPtr<IGetMovieDetails,int> {
	IGetMovieDetails *m_pPointer;
	
	CAutoPtr<IGetMovieDetails,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGetMovieDetails,int>& operator=();
	IGetMovieDetails* operator->();
	IGetMovieDetails* operator IGetMovieDetails *();
	bool operator<();
};

struct CSubtitles : ITask {
private:
	CAutoPtr<IGetMovieDetails,int> m_piMovie;
	uint8 *m_pBuffer;
	SBN_BLOCK *m_pSubtitles[12];
	float m_fCurrentTime;
	ELanguage m_eLanguage;
	RI_HTEXT m_hText;
	RI_HFILE m_hFile;
	bool m_bEnabled;
	bool m_bDrawTextBox;
	bool m_bFreeBuffer;
	bool m_bInitialised;
	
public:
	CSubtitles& operator=();
	CSubtitles();
	CSubtitles();
	/* vtable[1] */ virtual CSubtitles(CSubtitles*, int, void);
	bool Initialise(CAutoPtr<IGetMovieDetails,int> piMovie, char *szSBN, char *szTXT);
	bool InitialiseFromMemory(CAutoPtr<IGetMovieDetails,int> piMovie, void *pSBN, void *pTXT);
	bool Release();
	void EnableSubtitles(bool bSubtitle);
	void EnableTextBox(bool bDrawBox);
	void Draw(CAutoPtr<IViewport,int> piViewport);
private:
	/* vtable[2] */ virtual bool AreYouDoneYet();
	void AddSubtitle(CAutoPtr<IViewport,int> piViewport, SUBTITLE *pSub, uint32 line, float time);
	float FrameToTime(int frame);
	float GetY(uint32 line);
};

struct SNDSampleInfo {
	uint32 nSamples;
	unsigned int sampleInfo[16];
	unsigned char unused[12];
};

typedef struct {
	uint32 id;
	uint32 numSpoolBuffers;
	uint32 spoolBufferSize;
	uint32 width;
	uint32 height;
	uint32 nFrames;
	uint32 hasAudio;
	uint32 audioSampleRate;
	uint32 audioPackSize;
	uint32 audioDataSize;
	uint32 audioStereo;
	unsigned char reserved[2004];
} XAVHeader;

struct CBuffer {
private:
	char *m_pBuffer;
	uint32 m_bufferSize;
	uint32 m_offset;
public:
	__vtbl_ptr_type *$vf9769;
	
	CBuffer& operator=();
	CBuffer();
	CBuffer();
	/* vtable[1] */ virtual void SetBufferPointer(void *pBuffer);
	/* vtable[2] */ virtual void SetBufferRefreshed(uint32 bufferSize);
	/* vtable[3] */ virtual uint32 GetBufferBytesRemaining();
	/* vtable[4] */ virtual void* GetBufferPointer();
	/* vtable[5] */ virtual void* GetBufferBytes(uint32 dataSize);
};

typedef void (*MovieDataCallback)(/* parameters unknown */);

struct CIOPBuffer {
private:
	CRPCClient *m_pRPCClient;
	void *m_pIOPBuffer;
	uint32 m_bufferSize;
	uint32 m_offset;
	
public:
	CIOPBuffer& operator=();
	CIOPBuffer();
	CIOPBuffer();
	bool Allocate();
	void Release();
	void SetBufferRefreshed();
	uint32 GetBufferBytesRemaining();
	bool GetBufferBytes();
	bool SkipBufferBytes();
	void* GetBufferPtr();
	void* GetCurrentBufferPtr();
};

typedef struct {
	uint32 chunkID;
	uint32 dataSize;
	uint32 chunkSize;
	uint32 crc;
	int8 streamID;
	uint8 controlID;
	unsigned char unused[46];
} XAVChunk;

struct CAutoPtr<IMusicPS2,int> {
	CMusic *m_pPointer;
	
	CAutoPtr<IMusicPS2,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IMusicPS2,int>& operator=();
	CMusic* operator->();
	CMusic* operator CMusic *();
	bool operator<();
};

struct CMovie : INextMovieFrame, IGetMovieDetails {
private:
	CAutoPtr<IFilePS2,int> m_piFile;
	CAutoPtr<IMusicPS2,int> m_piMusic;
	PI_MATERIAL_HANDLE m_materialHandle;
	bool m_bInitialised;
	bool m_bFileOpen;
	bool m_bPlaying;
	bool m_bLooping;
	bool m_bSpooling;
	bool m_bSeekToStart;
	bool m_bSeeking;
	bool m_bNeedHeader;
	bool m_bHoldLastFrame;
	bool m_bHalted;
	uint32 m_nIOPSpoolBuffers;
	uint32 m_IOPSpoolBufferSize;
	CIOPBuffer m_IOPSpoolBuffers[4];
	uint32 m_spoolBufferID;
	uint32 m_dataBufferID;
	CBuffer m_videoBuffers[3];
	unsigned int m_videoBufferSizes[3];
	uint32 m_videoWriteBufferID;
	uint32 m_currentVideoFrame;
	eHaltReason m_haltReason;
	CIOPFile m_audioFileWrapper;
	uint32 m_audioOffset;
	int8 m_audioStreamID;
	bool m_bAudioPlaying;
	bool m_bAudioPaused;
	XAVHeader *m_pXAVHeader;
	XAVChunk *m_pChunkHeader;
	char *m_pData;
	void (*m_pUserCallback)(/* parameters unknown */);
	
public:
	CMovie& operator=();
	CMovie();
private:
	void Reset();
	bool GetSpoolData(void *pData, uint32 dataSize);
	void* GetIOPSpoolDataPointer(uint32 dataSize);
	void StartMusic();
	void StopMusic();
	void PauseMusic();
	void UnPauseMusic();
public:
	CMovie();
	/* vtable[1] */ virtual CMovie(CMovie*, int, void);
	bool Initialise();
	bool Release();
	bool Step();
	bool SetLanguage(ELanguage language);
	bool SetCallback(void *pDataStart, MovieDataCallback pCallback);
	/* vtable[2] */ virtual bool GetMovieDetails(SMovieDetails *pInfo);
	bool Open(char *szFilename);
	bool Close();
	bool Play(bool bLooping, bool bHoldLastFrame);
	/* vtable[2] */ virtual void NextMovieFrame(CAutoPtr<IMovieDecoder,int> piDecoder);
};

typedef struct {
	uint32 headerID;
	int32 nBanks;
	unsigned int bankOffsets[510];
} SNDFileHeader;

struct BankStatus {
	EState eState;
	bool bLoaded;
	int refCnt;
	int offset;
	int length;
	void *pIOPHeader;
	uint uDMA;
	uint ramAddress;
};

struct CBankLoader : ITaskParam {
private:
	bool m_bInitialised;
	CAutoPtr<ISound,int> m_piSound;
	SNDFileHeader *m_pFileHeader;
	BankStatus *m_pBankStatus;
	CAutoPtr<IFilePS2,int> m_piFile;
	CRPCClient *m_pRPCClient;
	
public:
	CBankLoader& operator=();
	CBankLoader();
private:
	/* vtable[2] */ virtual bool AreYouDoneYet(int bankID);
public:
	CBankLoader();
	/* vtable[1] */ virtual CBankLoader(CBankLoader*, int, void);
	bool Initialise(char *szFilename);
	void Release();
	bool LoadBank(int bankID);
	void UnloadBank(int bankID);
	uint AllocateSoundMemory(uint size);
	void ReleaseSoundMemory(uint ramAddress);
	bool LoadBankFromMemory(uint ramAddress, int bankID, void *pData, uint dataSize);
	void UnloadBankFromMemory(int bankID);
	bool IsBankLoadedFromMemoryYet(int bankID);
};

struct CAutoPtr<ISystemConfig,int> {
	ISystemConfig *m_pPointer;
	
	CAutoPtr<ISystemConfig,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ISystemConfig,int>& operator=();
	ISystemConfig* operator->();
	ISystemConfig* operator ISystemConfig *();
	bool operator<();
};

struct CSoundSystem {
private:
	CBankLoader m_cBankLoader;
	CAutoPtr<ISound,int> m_piSound;
	CAutoPtr<ISystemConfig,int> m_piSConf;
	ELanguage m_eLanguage;
	int m_iDevice;
	int m_iMixerRate;
	int m_iLoadingBankFromMemory;
	char m_szFilename[256];
	signed char m_banksLoaded[352];
	signed char m_bankStatus[352];
	bool m_bInitialised;
	bool m_bWantEAX;
	
public:
	CSoundSystem& operator=();
	CSoundSystem();
	CSoundSystem();
	CSoundSystem(CSoundSystem*, int, void);
	bool Initialise(char *szFilename);
	void Release();
	int GetNumDevices();
	UTF16* GetDeviceName();
	bool SetDevice(int iDevice, int iMixerRate, bool bWantEAX);
	bool LoadBank(int bankID);
	void UnloadBank(int bankID);
	bool IsBankLoaded(int bankID);
	void FlushCache();
	uint AllocateSoundMemory(uint size);
	void ReleaseSoundMemory(uint ramAddr);
	bool LoadBankFromMemory(uint ramAddr, int bankID, void *pData, uint dataSize);
	void UnloadBankFromMemory(int bankID);
	bool IsBankLoadedFromMemoryYet(int bankID);
	int8* GetBanksLoaded();
	int8* GetBankStatus();
private:
	void KillOff();
	void Resurrect();
	void CheckAndWaitForAsyncOp();
};

enum SEEKMODE {
	SEEKMODE_SET = 0,
	SEEKMODE_CUR = 1,
	SEEKMODE_END = 2,
	SEEKMODE_MASK = 2147483647,
	SEEKMODE_IMMEDIATE = -2147483648
};

enum OPENMODE {
	OPEN_READ = 0,
	OPEN_CACHED = 1
};

extern VolumeTable CSoundChannel::m_PL2Volumes[360];
extern VolumeTable CSoundChannel::m_StereoVolumes[181];
extern unsigned char CSoundChannel::m_StereoAngleLookup[360];
extern __vtbl_ptr_type CSound virtual table[5];
extern __vtbl_ptr_type CSoundChannel virtual table[3];
extern __vtbl_ptr_type CBankLoader virtual table[4];
extern __vtbl_ptr_type CSubtitles virtual table[4];
extern __vtbl_ptr_type CMovie::IGetMovieDetails virtual table[4];
extern __vtbl_ptr_type CMovie virtual table[4];
extern __vtbl_ptr_type CMusic virtual table[5];
extern __vtbl_ptr_type CIOPFile virtual table[12];
extern __vtbl_ptr_type CBuffer virtual table[7];
extern __vtbl_ptr_type ITimeFrame virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CSubtitles,EFactoryType_Subtitles,ECageType_Subtitles> factory_Subtitles;
extern CSingleton<CMusicSystem,ESingletonType_MusicSystem,ECageType_End> singleton_MusicSystem;
extern CSingleton<CSoundSystem,ESingletonType_SoundSystem,ECageType_End> singleton_SoundSystem;
extern CRPCManager g_cRPCManager;
extern CFactory<CMovie,EFactoryType_Movie,ECageType_Movies> factory_Movie;
extern CSingleton<CCDPlayer,ESingletonType_CDPlayer,ECageType_End> singleton_CDPlayer;
extern CSingleton<CMusic,ESingletonType_Music,ECageType_End> singleton_Music;
extern CSingleton<CSound,ESingletonType_Sound,ECageType_End> singleton_Sound;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CMusic::~CMusic(int __in_chrg);
void CSound::~CSound(int __in_chrg);
void ITimeFrame::~ITimeFrame(int __in_chrg);
void CSubtitles::~CSubtitles(int __in_chrg);
void CMusicSystem::~CMusicSystem(int __in_chrg);
void CSoundSystem::~CSoundSystem(int __in_chrg);
void CIOPFile::~CIOPFile(int __in_chrg);
void CRPCManager::~CRPCManager(int __in_chrg);
void CMovie::~CMovie(int __in_chrg);
void CBankLoader::~CBankLoader(int __in_chrg);
void CSoundChannel::~CSoundChannel(int __in_chrg);
void CCmdPacket::~CCmdPacket(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IFilePS2>(IFilePS2 *pPointer);
void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what);
creator_function_return_type hamster::CCagedObjectCreator<CSubtitles, CSubtitles, 5>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CMusicSystem, CMusicSystem>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CSoundSystem, CSoundSystem>::Create();
creator_function_return_type hamster::CCagedObjectCreator<CMovie, CMovie, 4>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CCDPlayer, CCDPlayer>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CMusic, CMusic>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<CSound, CSound>::Create();
void void hamster::DeleteSingletonObjectVar<CCDPlayer>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CMusic>(ESingletonType eSingletonType);
void void hamster::DeleteSingletonObjectVar<CSound>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_AudioVideo_source_AudioVideo.cppMOaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_AUDIOVIDEO_SOURCE_AUDIOVIDEO_H
