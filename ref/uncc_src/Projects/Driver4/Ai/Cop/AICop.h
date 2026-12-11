// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_COP_AICOP_H
#define PROJECTS_DRIVER4_AI_COP_AICOP_H

// warning: multiple differing types with the same name (descriptor not equal)
typedef int32 time;

// warning: multiple differing types with the same name (descriptor not equal)
struct time {
private:
	time time_;
};

struct fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[24];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static Class*& get_node_value(/* parameters unknown */);
	static Class*& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<const AI::Cop::Character::Class *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	Class*& front();
	Class*& front();
	Class*& back();
	Class*& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<AI::Cop::Felon::Anonymous::Class,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Class& operator*();
	Class* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class, 4, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	Class*& operator*();
	Class** operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class *, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	Class*& operator*();
	Class** operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<const AI::Cop::Character::Class *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern __vtbl_ptr_type IInterface virtual table[3];
extern Class AI::Cop::manager;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;
extern size_t boost::mpl::size_t<8>::value;

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
unsigned int AI::Cop::getNumberOfStepsUntilSound(HamsterRandomClass &hamsterRandom);
fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class, 4, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > find_if<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class, 4, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, AI::Cop::FelonAnonymousPositionApproxEqualClass>(fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<AI::Cop::Felon::Anonymous::Class,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, FelonAnonymousPositionApproxEqualClass __pred);
void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::push_front(Class &val);
bool AI::Cop::felonAnonymousCharacterPtrListEmpty(Class &felonAnonymous);
bool AI::Cop::felonSuspectCharacterDataListEmpty(Class &felonSuspect);
void void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::remove_if<bool (*)>(bool (*pred)(/* parameters unknown */));
void fuz::fixed_node_allocator<AI::Cop::Felon::Suspect::Class, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::deallocate(fixed_list_node_pointers *ptr);
fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy>* fuz::fixed_list<AI::Cop::Character::Class *, 8, ri::fuz_container_failure_policy>::fixed_list(fixed_list<const AI::Cop::Character::Class *,8,ri::fuz_container_failure_policy> &rhs);
void fuz::fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class, 10, ri::fuz_container_failure_policy>::push_back(Class &val);
void _GLOBAL_$I$z__Projects_Driver4_Ai_Cop_AICop.cppSzaaaa();

#endif // PROJECTS_DRIVER4_AI_COP_AICOP_H
