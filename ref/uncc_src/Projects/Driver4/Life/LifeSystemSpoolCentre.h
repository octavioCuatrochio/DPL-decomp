// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFESYSTEMSPOOLCENTRE_H
#define PROJECTS_DRIVER4_LIFE_LIFESYSTEMSPOOLCENTRE_H

struct CLifeSystemSpoolCentre {
private:
	SpoolCentre *m_pSpoolCentre;
	IGetPosition *m_pCentre;
	
public:
	CLifeSystemSpoolCentre& operator=();
	CLifeSystemSpoolCentre();
	CLifeSystemSpoolCentre();
	CLifeSystemSpoolCentre(CLifeSystemSpoolCentre*, int, void);
	CLifeSystemSpoolCentre* Initialise();
	void SetInitialSpoolCentre(MAv4ref pos);
	void SetPlayerSpoolCentre(IGetPosition *piGetPosition);
	void SetSpoolCentre(float x, float z);
	void Step();
	void Reset();
};

extern CSingleton<CLifeSystemSpoolCentre,ESingletonType_LifeSystemSpoolCentre,ECageType_End> singleton_missionSpoolCentre;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;

MAv2 LifeSystem::XZ(MAv4ref v4Position);
void CLifeSystemSpoolCentre::~CLifeSystemSpoolCentre(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystemSpoolCentre, CLifeSystemSpoolCentre>::Create();
void void hamster::SHamsterDelete::operator()<SpoolCentre>(SpoolCentre *pPointer);
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemSpoolCentre.cppBLaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFESYSTEMSPOOLCENTRE_H
