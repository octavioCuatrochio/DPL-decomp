// STATUS: NOT STARTED

#include "D4Network.h"

enum ENetworkItemType {
	ENetworkItemType_Flag = 0,
	ENetworkItemType_Text = 1,
	ENetworkItemType_Money = 2
};

struct CNetworkItem {
	PI_HANDLE m_Model;
	static CNetworkItem *m_Head;
	bool m_Carried;
	CNetworkItem *m_Next;
	unsigned char m_UID;
	MAm4 m_CurrentMatrix;
	MAv3 m_CurrentPos;
	MAreal m_CurrentRot;
	MAreal m_Bounce;
	bool m_BounceUp;
	unsigned int m_AttachedPlayer;
	ENetworkItemType m_ENetworkItemType;
	int m_txTimer;
	bool m_Active;
	RemotePlayerMapMarker *m_MapMarker;
	static int m_ActiveItems;
	static int m_MaxItems;
	static float m_Ratio;
	static MAv3 m_SpawnOrigin;
	static float m_SpawnRadius;
	
	CNetworkItem& operator=();
	CNetworkItem();
	CNetworkItem();
	CNetworkItem(CNetworkItem*, int, void);
	static unsigned int AddItem(/* parameters unknown */);
	static void RemoveItem(/* parameters unknown */);
	static CNetworkItem* FindItem(/* parameters unknown */);
	void PickupItem();
	void DropItem();
	void SetPos();
	void ShowItem();
	void HideItem();
	void Respawn();
	void Update();
	void Draw();
	void Release();
	static void DrawAll(/* parameters unknown */);
	static void UpdateAll(/* parameters unknown */);
	static void Clear(/* parameters unknown */);
};

CNetworkPlayer *CNetworkPlayer::m_Head;
CNetworkVehicle *CNetworkVehicle::m_Head = NULL;
CNetworkCharacter *CNetworkCharacter::m_Head = NULL;
CNetworkItem *CNetworkItem::m_Head;
int CNetworkItem::m_ActiveItems;
int CNetworkItem::m_MaxItems;
float CNetworkItem::m_Ratio;
float CNetworkItem::m_SpawnRadius;
MAv3 CNetworkItem::m_SpawnOrigin;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
}

unsigned int GetNumberofAquirableNetworkVehicles() {}

CAutoPtr<IVehicle,int> GetAquirableNetworkVehicle(unsigned int _Idx) {}

bool NetworkAddAIVehicle(AIVehicleClass *_aivehicle) {}

bool NetworkRemoveAIVehicle(AIVehicleClass *_aivehicle) {}

bool NetworkCharacterDamage(CAutoPtr<ICharacter,int> _character, float amount, MAv4 *from, EWeapons *weapon, bool headShot) {}

void PublishVehicle(CAutoPtr<IVehicle,int> _vehicle) {}

void RemoveVehicle(unsigned int _handle) {}

void D4Network::KillLocalPlayer() {}

void D4Network::BufferHostOptions() {}

void D4Network::ApplyHostOptions() {}

UTF16* D4Network::GetSelectedVehicleName(int _playerIndex) {}

void D4Network::SelectNextVehicle() {}

void D4Network::SelectPreviousVehicle() {}

void CNetworkItem::DrawAll(CAutoPtr<IViewport,int> piViewport) {}

void CNetworkItem::UpdateAll() {}

void CNetworkItem::Clear() {}

unsigned int CNetworkItem::AddItem(ENetworkItemType EItemType) {}

void CNetworkItem::RemoveItem(unsigned char _itemID) {}

CNetworkItem* CNetworkItem::FindItem(unsigned int _itemID) {}

void _GLOBAL_$I$z__Projects_Driver4_Network_D4Network.cppQxaaaa() {}
