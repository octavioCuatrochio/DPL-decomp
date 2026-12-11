// STATUS: NOT STARTED

#include "NetworkVariable.h"

struct NetworkVariable {
	char m_Name[32];
	int m_iVal;
	static unsigned char m_NumVars;
	
	NetworkVariable& operator=();
	NetworkVariable();
	NetworkVariable();
	NetworkVariable(NetworkVariable*, int, void);
	static void ResetVars(/* parameters unknown */);
	static NetworkVariable* AddVar(/* parameters unknown */);
	static NetworkVariable* Find(/* parameters unknown */);
	int GetVal();
	void SetVal(int _val);
	void Update();
};

unsigned char NetworkVariable::m_NumVars;
NetworkVariable g_NetworkVarPool[32];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

NetworkVariable* NetworkVariable::NetworkVariable() {}

void NetworkVariable::~NetworkVariable(int __in_chrg) {}

void NetworkVariable::ResetVars() {}

NetworkVariable* NetworkVariable::AddVar(char *_name) {}

NetworkVariable* NetworkVariable::Find(char *_name) {
	int i;
}

int NetworkVariable::GetVal() {}

void NetworkVariable::SetVal(int _val) {}

void NetworkVariable::Update() {}

void _GLOBAL_$I$z__Projects_Driver4_Network_GameObjects_NetworkVariable.cppWLaaaa() {}
