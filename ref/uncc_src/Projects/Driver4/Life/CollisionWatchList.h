// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_COLLISIONWATCHLIST_H
#define PROJECTS_DRIVER4_LIFE_COLLISIONWATCHLIST_H

typedef MAv3 PHv3;

enum ECollisionWatchType {
	ECollisionWatchType_Normal = 0,
	ECollisionWatchType_Bullet = 1
};

struct CAutoPtr<IWatchPhysicsObject,int> {
	IWatchPhysicsObject *m_pPointer;
	
	CAutoPtr<IWatchPhysicsObject,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IWatchPhysicsObject,int>& operator=();
	IWatchPhysicsObject* operator->();
	IWatchPhysicsObject* operator IWatchPhysicsObject *();
	bool operator<();
};

struct fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[15];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<IWatchPhysicsObject,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<IWatchPhysicsObject,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<const hamster::CAutoPtr<IWatchPhysicsObject,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<const hamster::CAutoPtr<IWatchPhysicsObject,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<IWatchPhysicsObject,int>& front();
	CAutoPtr<IWatchPhysicsObject,int>& front();
	CAutoPtr<IWatchPhysicsObject,int>& back();
	CAutoPtr<IWatchPhysicsObject,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	void remove();
	void reverse();
	void splice();
private:
	fixed_list_node_pointers* get_front_ptr();
	void set_front_ptr();
	fixed_list_node_pointers* get_back_ptr();
	void set_back_ptr();
	fixed_list_node_pointers* get_end_ptr();
	fixed_list_node_pointers* get_end_ptr();
	void construct();
	static void validate_container_full(/* parameters unknown */);
};

struct CCollisionWatchList {
private:
	fixed_list<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,ri::fuz_container_failure_policy> m_watchTargets;
	
public:
	CCollisionWatchList& operator=();
	CCollisionWatchList();
	CCollisionWatchList();
	CCollisionWatchList(CCollisionWatchList*, int, void);
	void Initialise();
	void Step();
	void AddCollision(PHbaseObj *pObject, PHbaseObj *pObject2, PHv3 *v3Impulse, ECollisionWatchType eType);
	void RegisterPhysicsWatch(CAutoPtr<IWatchPhysicsObject,int> pWatch);
	void UnRegisterPhysicsWatch(CAutoPtr<IWatchPhysicsObject,int> pWatch);
};

struct IWatchPhysicsObject : IGetPhysicsObject {
	IWatchPhysicsObject& operator=();
	IWatchPhysicsObject();
	IWatchPhysicsObject();
	/* vtable[1] */ virtual IWatchPhysicsObject(IWatchPhysicsObject*, int, void);
	/* vtable[3] */ virtual void CollisionCallback();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<IWatchPhysicsObject,int>& operator*();
	CAutoPtr<IWatchPhysicsObject,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWatchPhysicsObject, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<IWatchPhysicsObject,int>& operator*();
	CAutoPtr<IWatchPhysicsObject,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const hamster::CAutoPtr<IWatchPhysicsObject,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern CSingleton<CCollisionWatchList,ESingletonType_CollisionWatchList,ECageType_End> singleton_collisionWatchList;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

creator_function_return_type hamster::CHamsterObjectCreator<CCollisionWatchList, CCollisionWatchList>::Create();
void fuz::fixed_list<hamster::CAutoPtr<IWatchPhysicsObject, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<IWatchPhysicsObject,int> &val);
void _GLOBAL_$I$z__Projects_Driver4_Life_CollisionWatchList.cpp8Laaaa();

#endif // PROJECTS_DRIVER4_LIFE_COLLISIONWATCHLIST_H
