// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_MOVINGOBJECTMANAGER_MOVINGOBJECTMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_MOVINGOBJECTMANAGER_MOVINGOBJECTMANAGER_H

enum MovingObjectManagerTypeEnum {
	MovingObjectManagerTypePlayer = 0,
	MovingObjectManagerTypeCharacter = 1,
	MovingObjectManagerTypeVehicle = 2,
	MovingObjectManagerTypeLifeActorTestVolume = 3,
	NumberOfMovingObjectManagerTypes = 4
};

struct MovingObjectManagerElementClass {
private:
	MovingObjectManagerTypeEnum m_type;
	CAutoPtr<const IMovingObject,int> m_ptr;
	
public:
	MovingObjectManagerElementClass& operator=();
	MovingObjectManagerElementClass();
	MovingObjectManagerElementClass();
	bool operator==();
	MovingObjectManagerTypeEnum type();
	CAutoPtr<const IMovingObject,int> ptr();
	IMovingObject& movingObject();
};

typedef fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> MovingObjectManagerElementListClass;

struct fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[1024];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static MovingObjectManagerElementClass& get_node_value(/* parameters unknown */);
	static MovingObjectManagerElementClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<MovingObjectManagerElementClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<MovingObjectManagerElementClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	MovingObjectManagerElementClass& front();
	MovingObjectManagerElementClass& front();
	MovingObjectManagerElementClass& back();
	MovingObjectManagerElementClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<MovingObjectManagerElementClass,256,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	MovingObjectManagerElementClass& operator*();
	MovingObjectManagerElementClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass, 256, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	MovingObjectManagerElementClass& operator*();
	MovingObjectManagerElementClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct MovingObjectManagerClass {
private:
	MovingObjectManagerElementListClass m_elementList;
	
public:
	MovingObjectManagerClass& operator=();
	MovingObjectManagerClass();
	MovingObjectManagerClass(MovingObjectManagerClass*, int, void);
	MovingObjectManagerClass();
	MovingObjectManagerClass();
	MovingObjectManagerElementListClass& elementList();
	bool addMovingObjectPossible();
	void addMovingObject(MovingObjectManagerElementClass &element);
	void removeMovingObject(MovingObjectManagerElementClass &element);
	bool locationOccupied(MAv4 position, MAv4 directionUnit, float speed, float radius, float heightTolerance, float time, bool *typesToConciderArray);
	unsigned int inCylinder(MAv4 position, float radiusSquared, float heightTolerance, bool *typesToConciderArray, CAutoPtr<const IMovingObject,int> *inCylinderMovingObjectPtrArray, unsigned int inCylinderMovingObjectPtrArraySize);
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern CSingleton<MovingObjectManagerClass,ESingletonType_movingObjectManager,ECageType_End> MovingObjectManagerSingleton;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
creator_function_return_type hamster::CHamsterObjectCreator<MovingObjectManagerClass, MovingObjectManagerClass>::Create();
void fuz::fixed_list<MovingObjectManagerElementClass, 256, ri::fuz_container_failure_policy>::remove(MovingObjectManagerElementClass &val);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_MovingObjectManager_movingObjectManager.cppKFaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_MOVINGOBJECTMANAGER_MOVINGOBJECTMANAGER_H
