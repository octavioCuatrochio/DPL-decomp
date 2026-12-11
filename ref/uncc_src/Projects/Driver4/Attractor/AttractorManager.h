// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_ATTRACTOR_ATTRACTORMANAGER_H
#define PROJECTS_DRIVER4_ATTRACTOR_ATTRACTORMANAGER_H

struct CAutoPtr<AttractorRegionDataModule,int> {
	AttractorRegionDataModule *m_pPointer;
	
	CAutoPtr<AttractorRegionDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AttractorRegionDataModule,int>& operator=();
	AttractorRegionDataModule* operator->();
	AttractorRegionDataModule* operator AttractorRegionDataModule *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> {
private:
	a4 m_array[10];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<AttractorRegionDataModule,int>& at();
	CAutoPtr<AttractorRegionDataModule,int>& at();
	CAutoPtr<AttractorRegionDataModule,int>& operator[]();
	CAutoPtr<AttractorRegionDataModule,int>& operator[]();
	CAutoPtr<AttractorRegionDataModule,int>* begin();
	CAutoPtr<AttractorRegionDataModule,int>* begin();
	CAutoPtr<AttractorRegionDataModule,int>* end();
	CAutoPtr<AttractorRegionDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<AttractorRegionDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<AttractorRegionDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<AttractorRegionDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<AttractorRegionDataModule,int> *> rend();
	CAutoPtr<AttractorRegionDataModule,int>& front();
	CAutoPtr<AttractorRegionDataModule,int>& front();
	CAutoPtr<AttractorRegionDataModule,int>& back();
	CAutoPtr<AttractorRegionDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<AttractorRegionDataModule,int>* erase();
	CAutoPtr<AttractorRegionDataModule,int>* erase();
	void clear();
	CAutoPtr<AttractorRegionDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<AttractorRegionDataModule,int>* typed_array();
	CAutoPtr<AttractorRegionDataModule,int>* typed_array();
	CAutoPtr<AttractorRegionDataModule,int>* indexed_pointer();
	CAutoPtr<AttractorRegionDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct const_iterator_var {
	Base *m_iter;
	
	const_iterator_var& operator=();
	const_iterator_var();
	const_iterator_var();
	const_iterator_var();
	Base* operator->();
	Base& operator*();
};

struct CAutoPtr<AttractorSuperRegionDataModule,int> {
	AttractorSuperRegionDataModule *m_pPointer;
	
	CAutoPtr<AttractorSuperRegionDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AttractorSuperRegionDataModule,int>& operator=();
	AttractorSuperRegionDataModule* operator->();
	AttractorSuperRegionDataModule* operator AttractorSuperRegionDataModule *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> {
private:
	a4 m_array[5];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<AttractorSuperRegionDataModule,int>& at();
	CAutoPtr<AttractorSuperRegionDataModule,int>& at();
	CAutoPtr<AttractorSuperRegionDataModule,int>& operator[]();
	CAutoPtr<AttractorSuperRegionDataModule,int>& operator[]();
	CAutoPtr<AttractorSuperRegionDataModule,int>* begin();
	CAutoPtr<AttractorSuperRegionDataModule,int>* begin();
	CAutoPtr<AttractorSuperRegionDataModule,int>* end();
	CAutoPtr<AttractorSuperRegionDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<AttractorSuperRegionDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<AttractorSuperRegionDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<AttractorSuperRegionDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<AttractorSuperRegionDataModule,int> *> rend();
	CAutoPtr<AttractorSuperRegionDataModule,int>& front();
	CAutoPtr<AttractorSuperRegionDataModule,int>& front();
	CAutoPtr<AttractorSuperRegionDataModule,int>& back();
	CAutoPtr<AttractorSuperRegionDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<AttractorSuperRegionDataModule,int>* erase();
	CAutoPtr<AttractorSuperRegionDataModule,int>* erase();
	void clear();
	CAutoPtr<AttractorSuperRegionDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<AttractorSuperRegionDataModule,int>* typed_array();
	CAutoPtr<AttractorSuperRegionDataModule,int>* typed_array();
	CAutoPtr<AttractorSuperRegionDataModule,int>* indexed_pointer();
	CAutoPtr<AttractorSuperRegionDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct AttractorManager {
private:
	fixed_vector<hamster::CAutoPtr<AttractorSuperRegionDataModule,int>,5,ri::fuz_container_failure_policy> m_super_region;
	fixed_vector<hamster::CAutoPtr<AttractorRegionDataModule,int>,10,ri::fuz_container_failure_policy> m_region;
	DynamicMap m_dynamic_map;
	
public:
	AttractorManager& operator=();
	AttractorManager();
	AttractorManager();
	AttractorManager(AttractorManager*, int, void);
	void Initialise();
	CAutoPtr<IChunkDataModule,int> CreateSuperRegionModule();
	void DeleteSuperRegionModule(CAutoPtr<IChunkDataModule,int> &piModule);
	CAutoPtr<IChunkDataModule,int> CreateRegionModule();
	void DeleteRegionModule(CAutoPtr<IChunkDataModule,int> &piModule);
	void FindAttractors(Search &search, AccessorObjectBase &access);
	bool GetModelAttractors(PI_MODEL_HANDLE model_handle, const_iterator_var &begin, const_iterator_var &end);
	AttractorHandle CreateAttractor();
	void UpdateAttractor();
	void DeleteAttractor();
	Base& GetDynamicAttractor();
private:
	void FindAttractors();
};

struct AttractorSuperRegionDataManager : IChunkDataManager {
	AttractorSuperRegionDataManager& operator=();
	AttractorSuperRegionDataManager();
	AttractorSuperRegionDataManager();
	/* vtable[1] */ virtual AttractorSuperRegionDataManager(AttractorSuperRegionDataManager*, int, void);
private:
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule);
};

struct AttractorRegionDataManager : IChunkDataManager {
	AttractorRegionDataManager& operator=();
	AttractorRegionDataManager();
	AttractorRegionDataManager();
	/* vtable[1] */ virtual AttractorRegionDataManager(AttractorRegionDataManager*, int, void);
private:
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &piModule);
};

extern CSingleton<AttractorManager,ESingletonType_AttractorManager,ECageType_End> singleton_AttractorManager;
extern CSingleton<AttractorSuperRegionDataManager,ESingletonType_AttractorSuperRegionDataManager,ECageType_End> singleton_AttractorSuperRegionDataManager;
extern CSingleton<AttractorRegionDataManager,ESingletonType_AttractorRegionDataManager,ECageType_End> singleton_AttractorRegionDataManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type AttractorRegionDataManager virtual table[7];
extern __vtbl_ptr_type AttractorSuperRegionDataManager virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];

CAutoPtr<AttractorSuperRegionDataModule,int>* hamster::CAutoPtr<AttractorSuperRegionDataModule, int> * find<hamster::CAutoPtr<AttractorSuperRegionDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<AttractorSuperRegionDataModule,int> *__first, CAutoPtr<AttractorSuperRegionDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
CAutoPtr<AttractorRegionDataModule,int>* hamster::CAutoPtr<AttractorRegionDataModule, int> * find<hamster::CAutoPtr<AttractorRegionDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<AttractorRegionDataModule,int> *__first, CAutoPtr<AttractorRegionDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void attractor::DynamicMap::~DynamicMap(int __in_chrg);
void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<AttractorManager, AttractorManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<AttractorSuperRegionDataManager, AttractorSuperRegionDataManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<AttractorRegionDataManager, AttractorRegionDataManager>::Create();
void AttractorSuperRegionDataManager::~AttractorSuperRegionDataManager(int __in_chrg);
void AttractorRegionDataManager::~AttractorRegionDataManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Attractor_AttractorManager.cppaJaaaa();

#endif // PROJECTS_DRIVER4_ATTRACTOR_ATTRACTORMANAGER_H
