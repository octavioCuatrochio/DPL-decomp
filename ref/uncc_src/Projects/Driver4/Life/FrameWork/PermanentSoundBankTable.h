// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_PERMANENTSOUNDBANKTABLE_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_PERMANENTSOUNDBANKTABLE_H

struct fixed_vector<int,48,ri::fuz_container_failure_policy> {
private:
	a4 m_array[48];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<int,48,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	int32& at();
	int32& at();
	int32& operator[]();
	int32& operator[]();
	int32* begin();
	int32* begin();
	int32* end();
	int32* end();
	reverse_iterator<int *> rbegin();
	reverse_iterator<const int *> rbegin();
	reverse_iterator<int *> rend();
	reverse_iterator<const int *> rend();
	int32& front();
	int32& front();
	int32& back();
	int32& back();
	void push_back();
	void pop_back();
	fixed_vector<int,48,ri::fuz_container_failure_policy>& operator=();
	void assign();
	int32* erase();
	int32* erase();
	void clear();
	int32* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	int32* typed_array();
	int32* typed_array();
	int32* indexed_pointer();
	int32* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CLifePermanentSoundBankTable {
private:
	fixed_vector<int,48,ri::fuz_container_failure_policy> m_vBanks;
	
public:
	CLifePermanentSoundBankTable& operator=();
	CLifePermanentSoundBankTable();
	CLifePermanentSoundBankTable();
	CLifePermanentSoundBankTable(CLifePermanentSoundBankTable*, int, void);
	void Initialise(void *pData);
};

extern CFactory<CLifePermanentSoundBankTable,EFactoryType_LifePermanentSoundBankTable,ECageType_End> factory_lifePermanentSoundBankTable;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifePermanentSoundBankTable::~CLifePermanentSoundBankTable(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifePermanentSoundBankTable, CLifePermanentSoundBankTable>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_PermanentSoundBankTable.cppsKaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_PERMANENTSOUNDBANKTABLE_H
