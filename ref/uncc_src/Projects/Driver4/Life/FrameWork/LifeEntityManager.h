// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEENTITYMANAGER_H
#define PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEENTITYMANAGER_H

struct ILifeEntity : IInterface {
	ILifeEntity& operator=();
	ILifeEntity();
	ILifeEntity();
	/* vtable[1] */ virtual ILifeEntity(ILifeEntity*, int, void);
	/* vtable[2] */ virtual int Update();
	/* vtable[3] */ virtual void Render();
};

struct CAutoPtr<ILifeEntity,int> {
	ILifeEntity *m_pPointer;
	
	CAutoPtr<ILifeEntity,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<ILifeEntity,int>& operator=();
	ILifeEntity* operator->();
	ILifeEntity* operator ILifeEntity *();
	bool operator<();
};

struct fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> {
private:
	a4 m_array[128];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<ILifeEntity,int>& at();
	CAutoPtr<ILifeEntity,int>& at();
	CAutoPtr<ILifeEntity,int>& operator[]();
	CAutoPtr<ILifeEntity,int>& operator[]();
	CAutoPtr<ILifeEntity,int>* begin();
	CAutoPtr<ILifeEntity,int>* begin();
	CAutoPtr<ILifeEntity,int>* end();
	CAutoPtr<ILifeEntity,int>* end();
	reverse_iterator<hamster::CAutoPtr<ILifeEntity,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<ILifeEntity,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<ILifeEntity,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<ILifeEntity,int> *> rend();
	CAutoPtr<ILifeEntity,int>& front();
	CAutoPtr<ILifeEntity,int>& front();
	CAutoPtr<ILifeEntity,int>& back();
	CAutoPtr<ILifeEntity,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<ILifeEntity,int>* erase();
	CAutoPtr<ILifeEntity,int>* erase();
	void clear();
	CAutoPtr<ILifeEntity,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<ILifeEntity,int>* typed_array();
	CAutoPtr<ILifeEntity,int>* typed_array();
	CAutoPtr<ILifeEntity,int>* indexed_pointer();
	CAutoPtr<ILifeEntity,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CLifeEntityManager {
private:
	bool m_bUpdating;
	bool m_bRendering;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> m_UpdatedEntities;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> m_RenderedEntities;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> m_RemoveUpdated;
	fixed_vector<hamster::CAutoPtr<ILifeEntity,int>,128,ri::fuz_container_failure_policy> m_RemoveRendered;
	
public:
	CLifeEntityManager& operator=();
	CLifeEntityManager();
	CLifeEntityManager();
	CLifeEntityManager(CLifeEntityManager*, int, void);
	void Flush();
	void Initialise();
	void Update();
	void Render(CAutoPtr<IViewport_Draw,int> viewport);
	void RegisterUpdate(CAutoPtr<ILifeEntity,int> entity);
	void RegisterRender(CAutoPtr<ILifeEntity,int> entity);
	void UnregisterUpdate(CAutoPtr<ILifeEntity,int> entity);
	void UnregisterRender(CAutoPtr<ILifeEntity,int> entity);
private:
	void InternalRegisterRender(CAutoPtr<ILifeEntity,int> entity);
	void InternalUnregisterRender(CAutoPtr<ILifeEntity,int> entity);
};

extern CSingleton<CLifeEntityManager,ESingletonType_LifeEntityManager,ECageType_End> singleton_MissionEntityManager;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CLifeEntityManager::~CLifeEntityManager(int __in_chrg);
creator_function_return_type hamster::CHamsterObjectCreator<CLifeEntityManager, CLifeEntityManager>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Life_FrameWork_LifeEntityManager.cppDQaaaa();

#endif // PROJECTS_DRIVER4_LIFE_FRAMEWORK_LIFEENTITYMANAGER_H
