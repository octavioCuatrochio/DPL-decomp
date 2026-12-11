// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_RUMBLE_CRUMBLE_H
#define PROJECTS_DRIVER4_SIMULATION_RUMBLE_CRUMBLE_H

struct CAutoPtr<IGamepad,int> {
	CGamepad *m_pPointer;
	
	CAutoPtr<IGamepad,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IGamepad,int>& operator=();
	CGamepad* operator->();
	CGamepad* operator CGamepad *();
	bool operator<();
};

struct CRumble {
private:
	CAutoPtr<IGamepad,int> m_piGamepad;
	static float m_highshake[0];
	static float m_medshake[0];
	static float m_lowshake[0];
	static float m_grass1[0];
	static float m_grass2[0];
	static float m_grass3[0];
	static float m_copaware[0];
	static float m_shot[0];
	static float m_shoot[0];
	bool m_bEnabled;
	
public:
	CRumble& operator=();
	CRumble();
	CRumble();
	void Initialise();
	void Release();
	void EnableRumble();
	void SetRumbleStrength(EPlayer player, float strength);
	void SetImpact(EPlayer player, float impact);
	void SetShot(EPlayer player);
	void SetCopAware(EPlayer player);
	void SetBumpyRoad(EPlayer player, float intensity);
	void SetShoot(EPlayer player);
private:
	void SendEffect(EPlayer player, EForceHandle handle, GAMEPAD_EFFECT &effect);
};

enum EPlayer {
	EPlayer1 = 0,
	EPlayer2 = 1,
	EPlayer3 = 2,
	EPlayer4 = 3
};

extern float CRumble::m_highshake[20];
extern float CRumble::m_medshake[12];
extern float CRumble::m_lowshake[9];
extern float CRumble::m_grass1[3];
extern float CRumble::m_grass2[3];
extern float CRumble::m_grass3[3];
extern float CRumble::m_copaware[14];
extern float CRumble::m_shoot[4];
extern float CRumble::m_shot[6];
extern CSingleton<CRumble,ESingletonType_Rumble,ECageType_End> singleton_Rumble;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

creator_function_return_type hamster::CHamsterObjectCreator<CRumble, CRumble>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_Rumble_CRumble.cpptUaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_RUMBLE_CRUMBLE_H
