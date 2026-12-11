// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_NETWORK_D4NETWORK_H
#define PROJECTS_DRIVER4_NETWORK_D4NETWORK_H

struct CNetworkVehicle {
	static CNetworkVehicle *m_Head;
	CNetworkVehicle *m_Next;
	CNetworkVehicle *m_Last;
	
	CNetworkVehicle& operator=();
	CNetworkVehicle();
	CNetworkVehicle();
	MAv3 GetPosition();
};

struct CNetworkCharacter {
	static CNetworkCharacter *m_Head;
	CNetworkCharacter *m_Next;
	CNetworkCharacter *m_Last;
	
	CNetworkCharacter& operator=();
	CNetworkCharacter();
	CNetworkCharacter();
	MAv4 GetPosition();
};

struct CNetworkPlayer {
	static CNetworkPlayer *m_Head;
	CNetworkPlayer *m_Next;
	CNetworkPlayer *m_Last;
	
	CNetworkPlayer& operator=();
	CNetworkPlayer();
	CNetworkPlayer();
	MAv3 GetPosition();
	unsigned int GetHandle();
	void SetMarkerMode();
	void UpdateNetworkVariable();
	static bool AllPlayersFinished(/* parameters unknown */);
	void SetScore();
	int GetScore();
	void AllowShooting();
	void AllowVehicleExit();
	bool IsReady();
	void MarkReady();
	void MarkOkToGo();
	void UpdatePlayerData();
	void PlayerControl();
	bool CanPickup();
	void AllowPickups();
	void SetItem();
	void DropItem();
	void RespawnItem();
	bool IsDead();
	bool IsInGame();
	bool IsInVehicle();
	bool HasItem();
	static CNetworkPlayer* Find(/* parameters unknown */);
};

struct D4Network {
	CNetworkPlayer *m_LocalPlayer;
	bool m_Server;
	UTF16 *m_TitleText;
	UTF16 *m_BodyText;
	UTF16 *m_ButtonAText;
	UTF16 *m_ButtonBText;
	UTF16 *m_ButtonCText;
	unsigned char m_ButtonStateFlags;
	
	D4Network& operator=();
	D4Network();
private:
	D4Network();
public:
	D4Network(D4Network*, int, void);
	static D4Network* GetInstance(/* parameters unknown */);
	static D4Network* CreateInstance(/* parameters unknown */);
	bool Initialise();
	void Close();
	void ExitSession();
	void Step();
	void StepGame();
	void ProcessInGame();
	void EnterGamePending();
	void GamePending();
	void Launch();
	void ProcessGameSyncWait();
	bool CreateSession();
	void CancelSessionQuery();
	void FindSessions();
	void JoinSession(D4Network*, int, void);
	void ActivateGameSync();
	void SignIn();
	bool PopulateHostGameList();
	void ActivateLobby();
	void ExitLobby();
	void ExitResults();
	tVehicleModelUID GetControlledVehicleID();
	bool AllowGameLogic();
	bool IsValid();
	bool IsInGame();
	bool IsInSession();
	bool GetScriptedGameInfoFromID();
	bool IsSignedIn();
	bool IsServer();
	void SignOut();
	void GameNowRunning();
	void KickPlayer(D4Network*, int, void);
	void CancelOperation();
	void PopulateAccountList();
	void DialogConfirm();
	void CollectCollectible();
	void RespawnCollectible();
	void RespawnLocalPlayer();
	void KillLocalPlayer();
	void SetGameLength();
	float GetGameLength();
	UTF16* GetSelectedVehicleName(int _playerIndex);
	void SelectNextVehicle();
	void SelectPreviousVehicle();
	void FlagGameEnd();
	void EndGame();
	unsigned char GetPlayerState();
	UTF16* GetPlayerTag();
	UTF16* GetHostOptionText();
	void SetHostOptionText();
	void BufferHostOptions();
	void ApplyHostOptions();
	bool BuildScriptedGameInfo();
	bool ReleaseScriptedGameInfo();
	bool GetNewSessionInformation();
	void NetworkLog();
	void Draw();
	void DrawPendingState();
	void DrawGameState();
};

extern CNetworkPlayer *CNetworkPlayer::m_Head;
extern CNetworkVehicle *CNetworkVehicle::m_Head;
extern CNetworkCharacter *CNetworkCharacter::m_Head;
extern CNetworkItem *CNetworkItem::m_Head;
extern int CNetworkItem::m_ActiveItems;
extern int CNetworkItem::m_MaxItems;
extern float CNetworkItem::m_Ratio;
extern float CNetworkItem::m_SpawnRadius;
extern MAv3 CNetworkItem::m_SpawnOrigin;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

unsigned int GetNumberofAquirableNetworkVehicles();
CAutoPtr<IVehicle,int> GetAquirableNetworkVehicle(unsigned int _Idx);
bool NetworkAddAIVehicle(AIVehicleClass *_aivehicle);
bool NetworkRemoveAIVehicle(AIVehicleClass *_aivehicle);
bool NetworkCharacterDamage(CAutoPtr<ICharacter,int> _character, float amount, MAv4 *from, EWeapons *weapon, bool headShot);
void PublishVehicle(CAutoPtr<IVehicle,int> _vehicle);
void RemoveVehicle(unsigned int _handle);
void _GLOBAL_$I$z__Projects_Driver4_Network_D4Network.cppQxaaaa();

#endif // PROJECTS_DRIVER4_NETWORK_D4NETWORK_H
