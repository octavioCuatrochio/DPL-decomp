// STATUS: NOT STARTED

#include "VEdit.h"

enum eKitPartPhysicsEffect {
	eFThrust = 0,
	eRThrust = 1,
	eCoGh = 2,
	eTopSpeed = 3,
	eEngineHeat = 4,
	eEngineCool = 5,
	eFTraction = 6,
	eRTraction = 7,
	eSoftness = 8,
	eBrakesLock = 9,
	eNumKitPartPhysicsEffects = 10
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

eKitPartPhysicsEffect MatchKitPartPhysicsEffectName(char *Token) {}

void ReadVVars() {
	CTextFileParser fileParser;
	char *buffer;
	ePhysicalKitPart KP;
	char Token[32];
	ePhysicalKitPart newKP;
	eKitPartPhysicsEffect newKPPE;
	char *temp;
	float fval;
}

ePhysicalKitPart MatchKitPartName(char *Token) {}
