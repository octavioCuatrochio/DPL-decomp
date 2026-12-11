// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_DATA_LIFESCENEDATA_H
#define PROJECTS_DRIVER4_LIFE_DATA_LIFESCENEDATA_H

struct fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy> {
private:
	a4 m_array[10];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SModuleAndManager& at();
	SModuleAndManager& at();
	SModuleAndManager& operator[]();
	SModuleAndManager& operator[]();
	SModuleAndManager* begin();
	SModuleAndManager* begin();
	SModuleAndManager* end();
	SModuleAndManager* end();
	reverse_iterator<CLifeSceneData::SModuleAndManager *> rbegin();
	reverse_iterator<const CLifeSceneData::SModuleAndManager *> rbegin();
	reverse_iterator<CLifeSceneData::SModuleAndManager *> rend();
	reverse_iterator<const CLifeSceneData::SModuleAndManager *> rend();
	SModuleAndManager& front();
	SModuleAndManager& front();
	SModuleAndManager& back();
	SModuleAndManager& back();
	void push_back();
	void pop_back();
	fixed_vector<CLifeSceneData::SModuleAndManager,5,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SModuleAndManager* erase();
	SModuleAndManager* erase();
	void clear();
	SModuleAndManager* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SModuleAndManager* typed_array();
	SModuleAndManager* typed_array();
	SModuleAndManager* indexed_pointer();
	SModuleAndManager* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

extern CFactory<CLifeSceneData,EFactoryType_LifeSceneData,ECageType_End> factory_lifeSceneData;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeSceneData::~CLifeSceneData(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeSceneData, CLifeSceneData>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_Data_LifeSceneData.cppaHaaaa();

#endif // PROJECTS_DRIVER4_LIFE_DATA_LIFESCENEDATA_H
