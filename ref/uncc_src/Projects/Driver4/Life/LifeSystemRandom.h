// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LIFESYSTEMRANDOM_H
#define PROJECTS_DRIVER4_LIFE_LIFESYSTEMRANDOM_H

struct CLifeSystemRandom {
private:
	HamsterRandomClass m_rand;
	
public:
	CLifeSystemRandom& operator=();
	CLifeSystemRandom();
	CLifeSystemRandom();
	CLifeSystemRandom(CLifeSystemRandom*, int, void);
	CLifeSystemRandom* Initialise();
	int32 asInt32();
	bool asBool();
	uint32 asUInt32();
	float asFloat();
};

extern CSingleton<CLifeSystemRandom,ESingletonType_LifeSystemRandom,ECageType_End> singleton_missionRandom;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeSystemRandom::~CLifeSystemRandom(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeSystemRandom, CLifeSystemRandom>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_LifeSystemRandom.cppQEaaaa();

#endif // PROJECTS_DRIVER4_LIFE_LIFESYSTEMRANDOM_H
