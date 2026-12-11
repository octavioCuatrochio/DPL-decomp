// STATUS: NOT STARTED

#include "CSpooledVehicleSoundModuleList.h"

struct alignment_of_hack<CSpooledVehicleSoundModule *> {
	char c;
	CSpooledVehicleSoundModule *t;
};

struct fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> {
private:
	a4 m_array[12];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CSpooledVehicleSoundModule*& at();
	CSpooledVehicleSoundModule*& at();
	CSpooledVehicleSoundModule*& operator[]();
	CSpooledVehicleSoundModule*& operator[]();
	CSpooledVehicleSoundModule** begin();
	CSpooledVehicleSoundModule** begin();
	CSpooledVehicleSoundModule** end();
	CSpooledVehicleSoundModule** end();
	reverse_iterator<CSpooledVehicleSoundModule **> rbegin();
	reverse_iterator<CSpooledVehicleSoundModule *const *> rbegin();
	reverse_iterator<CSpooledVehicleSoundModule **> rend();
	reverse_iterator<CSpooledVehicleSoundModule *const *> rend();
	CSpooledVehicleSoundModule*& front();
	CSpooledVehicleSoundModule*& front();
	CSpooledVehicleSoundModule*& back();
	CSpooledVehicleSoundModule*& back();
	void push_back();
	void pop_back();
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CSpooledVehicleSoundModule** erase();
	CSpooledVehicleSoundModule** erase();
	void clear();
	CSpooledVehicleSoundModule** insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CSpooledVehicleSoundModule** typed_array();
	CSpooledVehicleSoundModule** typed_array();
	CSpooledVehicleSoundModule** indexed_pointer();
	CSpooledVehicleSoundModule** indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CSpooledVehicleSoundModuleList {
private:
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> m_vModules;
	
public:
	CSpooledVehicleSoundModuleList& operator=();
	CSpooledVehicleSoundModuleList();
	CSpooledVehicleSoundModuleList();
	CSpooledVehicleSoundModuleList(CSpooledVehicleSoundModuleList*, int, void);
	void AddModule(CSpooledVehicleSoundModule *pModule);
	void RemoveModule(CSpooledVehicleSoundModule *pModule);
	CSpooledVehicleSoundModule* FindModuleByBank(CSpooledVehicleSoundModule *pIgnore, int bank, bool bScanAll);
};

CSpooledVehicleSoundModuleList g_CSpooledVehicleSoundModuleList;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CSpooledVehicleSoundModuleList::RemoveModule(CSpooledVehicleSoundModule *pModule) {
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	CSpooledVehicleSoundModule **from;
	size_t size;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CSpooledVehicleSoundModuleList::AddModule(CSpooledVehicleSoundModule *pModule) {
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
}

CSpooledVehicleSoundModule* CSpooledVehicleSoundModuleList::FindModuleByBank(CSpooledVehicleSoundModule *pIgnore, int bank, bool bScanAll) {
	CSpooledVehicleSoundModule **i;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CSpooledVehicleSoundModule *,12,ri::fuz_container_failure_policy> *this;
}

CSpooledVehicleSoundModule** CSpooledVehicleSoundModule ** find<CSpooledVehicleSoundModule **, CSpooledVehicleSoundModule *>(CSpooledVehicleSoundModule **__first, CSpooledVehicleSoundModule **__last, CSpooledVehicleSoundModule *&__val) {
	ptrdiff_t __trip_count;
}

void _GLOBAL_$I$z__Projects_Driver4_Data_Sound_CSpooledVehicleSoundModuleList.cppOAaaaa() {}
