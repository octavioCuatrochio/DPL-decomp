// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_DATA_SCENEDATA_SCENEDATAMANAGER_H
#define PROJECTS_DRIVER4_DATA_SCENEDATA_SCENEDATAMANAGER_H

struct CAutoPtr<SceneDataModule,int> {
	SceneDataModule *m_pPointer;
	
	CAutoPtr<SceneDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<SceneDataModule,int>& operator=();
	SceneDataModule* operator->();
	SceneDataModule* operator SceneDataModule *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy> {
private:
	a4 m_array[13];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<SceneDataModule,int>& at();
	CAutoPtr<SceneDataModule,int>& at();
	CAutoPtr<SceneDataModule,int>& operator[]();
	CAutoPtr<SceneDataModule,int>& operator[]();
	CAutoPtr<SceneDataModule,int>* begin();
	CAutoPtr<SceneDataModule,int>* begin();
	CAutoPtr<SceneDataModule,int>* end();
	CAutoPtr<SceneDataModule,int>* end();
	reverse_iterator<hamster::CAutoPtr<SceneDataModule,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<SceneDataModule,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<SceneDataModule,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<SceneDataModule,int> *> rend();
	CAutoPtr<SceneDataModule,int>& front();
	CAutoPtr<SceneDataModule,int>& front();
	CAutoPtr<SceneDataModule,int>& back();
	CAutoPtr<SceneDataModule,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<SceneDataModule,int>* erase();
	CAutoPtr<SceneDataModule,int>* erase();
	void clear();
	CAutoPtr<SceneDataModule,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<SceneDataModule,int>* typed_array();
	CAutoPtr<SceneDataModule,int>* typed_array();
	CAutoPtr<SceneDataModule,int>* indexed_pointer();
	CAutoPtr<SceneDataModule,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAutoPtr<InteriorSceneDataModule,int> {
	InteriorSceneDataModule *m_pPointer;
	
	CAutoPtr<InteriorSceneDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<InteriorSceneDataModule,int>& operator=();
	InteriorSceneDataModule* operator->();
	InteriorSceneDataModule* operator InteriorSceneDataModule *();
	bool operator<();
};

struct SceneDataManager : DataObservee<1> {
private:
	fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy> m_scene_data;
	CAutoPtr<InteriorSceneDataModule,int> m_interior_scene_data;
	
public:
	SceneDataManager& operator=();
	SceneDataManager();
	SceneDataManager(SceneDataManager*, int, void);
	SceneDataManager();
	fixed_vector<hamster::CAutoPtr<SceneDataModule,int>,13,ri::fuz_container_failure_policy>& GetSceneData();
	CAutoPtr<const InteriorSceneDataModule,int> GetInteriorSceneData();
	CAutoPtr<IChunkDataModule,int> CreateSceneDataModule();
	CAutoPtr<IChunkDataModule,int> CreateInteriorSceneDataModule();
	void DeleteSceneDataModule(CAutoPtr<IChunkDataModule,int> &module);
	void DeleteInteriorSceneDataModule(CAutoPtr<IChunkDataModule,int> &module);
	void RegisterData();
	void UnregisterData();
};

struct CAutoPtr<const InteriorSceneDataModule,int> {
	InteriorSceneDataModule *m_pPointer;
	
	CAutoPtr<const InteriorSceneDataModule,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const InteriorSceneDataModule,int>& operator=();
	InteriorSceneDataModule* operator->();
	InteriorSceneDataModule* operator InteriorSceneDataModule *();
	bool operator<();
};

struct SceneDataReceiver : IChunkDataManager {
	SceneDataReceiver& operator=();
	SceneDataReceiver();
	SceneDataReceiver();
	/* vtable[1] */ virtual SceneDataReceiver(SceneDataReceiver*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
};

struct InteriorSceneDataReceiver : IChunkDataManager {
	InteriorSceneDataReceiver& operator=();
	InteriorSceneDataReceiver();
	InteriorSceneDataReceiver();
	/* vtable[1] */ virtual InteriorSceneDataReceiver(InteriorSceneDataReceiver*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule(CAutoPtr<IChunkDataModule,int> &module);
};

extern CSingleton<SceneDataManager,ESingletonType_SceneDataManager,ECageType_End> singleton_SceneDataManager;
extern CSingleton<SceneDataReceiver,ESingletonType_SceneDataReceiver,ECageType_End> singleton_SceneDataReceiver;
extern CSingleton<InteriorSceneDataReceiver,ESingletonType_InteriorSceneDataReceiver,ECageType_End> singleton_InteriorSceneDataReceiver;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type InteriorSceneDataReceiver virtual table[7];
extern __vtbl_ptr_type SceneDataReceiver virtual table[7];
extern __vtbl_ptr_type IInterface virtual table[3];

CAutoPtr<SceneDataModule,int>* hamster::CAutoPtr<SceneDataModule, int> * find<hamster::CAutoPtr<SceneDataModule, int> *, hamster::CAutoPtr<IChunkDataModule, int> >(CAutoPtr<SceneDataModule,int> *__first, CAutoPtr<SceneDataModule,int> *__last, CAutoPtr<IChunkDataModule,int> &__val);
void void hamster::SHamsterDelete::operator()<IChunkDataModule>(IChunkDataModule *pPointer);
creator_function_return_type hamster::CHamsterObjectCreator<SceneDataManager, SceneDataManager>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<SceneDataReceiver, SceneDataReceiver>::Create();
creator_function_return_type hamster::CHamsterObjectCreator<InteriorSceneDataReceiver, InteriorSceneDataReceiver>::Create();
void SceneDataReceiver::~SceneDataReceiver(int __in_chrg);
void InteriorSceneDataReceiver::~InteriorSceneDataReceiver(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Data_SceneData_SceneDataManager.cppGIaaaa();

#endif // PROJECTS_DRIVER4_DATA_SCENEDATA_SCENEDATAMANAGER_H
