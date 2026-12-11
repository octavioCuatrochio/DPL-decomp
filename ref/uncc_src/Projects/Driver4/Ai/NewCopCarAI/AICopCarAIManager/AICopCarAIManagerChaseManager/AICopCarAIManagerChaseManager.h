// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGERCHASEMANAGER_AICOPCARAIMANAGERCHASEMANAGER_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGERCHASEMANAGER_AICOPCARAIMANAGERCHASEMANAGER_H

struct CAutoPtr<AIChasePursuerClass,int> {
	AIChasePursuerClass *m_pPointer;
	
	CAutoPtr<AIChasePursuerClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIChasePursuerClass,int>& operator=();
	AIChasePursuerClass* operator->();
	AIChasePursuerClass* operator AIChasePursuerClass *();
	bool operator<();
};

struct CAutoPtr<AIChaseTargetClass,int> {
	AIChaseTargetClass *m_pPointer;
	
	CAutoPtr<AIChaseTargetClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIChaseTargetClass,int>& operator=();
	AIChaseTargetClass* operator->();
	AIChaseTargetClass* operator AIChaseTargetClass *();
	bool operator<();
};

struct CAutoPtr<AIChaseAntiTargetClass,int> {
	AIChaseAntiTargetClass *m_pPointer;
	
	CAutoPtr<AIChaseAntiTargetClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AIChaseAntiTargetClass,int>& operator=();
	AIChaseAntiTargetClass* operator->();
	AIChaseAntiTargetClass* operator AIChaseAntiTargetClass *();
	bool operator<();
};

struct CAutoPtr<AICopCarAIClass,int> {
	AICopCarAIClass *m_pPointer;
	
	CAutoPtr<AICopCarAIClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AICopCarAIClass,int>& operator=();
	AICopCarAIClass* operator->();
	AICopCarAIClass* operator AICopCarAIClass *();
	bool operator<();
};

struct pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> > {
	CAutoPtr<AIChasePursuerClass,int> first;
	CAutoPtr<AICopCarAIClass,int> second;
};

struct fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& front();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& front();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& back();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct less<hamster::CAutoPtr<AIChasePursuerClass,int> > : binary_function<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AIChasePursuerClass,int>,bool> {
	less<hamster::CAutoPtr<AIChasePursuerClass,int> >& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,ri::fuz_container_failure_policy> m_list;
	less<hamster::CAutoPtr<AIChasePursuerClass,int> > m_compare;
	
public:
	fixed_map(fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	CAutoPtr<AICopCarAIClass,int>& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<hamster::CAutoPtr<AIChasePursuerClass,int> > key_comp();
	value_compare value_comp();
};

struct CAutoPtr<AICopCarCoordinatorClass,int> {
	AICopCarCoordinatorClass *m_pPointer;
	
	CAutoPtr<AICopCarCoordinatorClass,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<AICopCarCoordinatorClass,int>& operator=();
	AICopCarCoordinatorClass* operator->();
	AICopCarCoordinatorClass* operator AICopCarCoordinatorClass *();
	bool operator<();
};

struct pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> > {
	CAutoPtr<AIChaseTargetClass,int> first;
	CAutoPtr<AICopCarCoordinatorClass,int> second;
};

struct fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& front();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& front();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& back();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct less<hamster::CAutoPtr<AIChaseTargetClass,int> > : binary_function<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AIChaseTargetClass,int>,bool> {
	less<hamster::CAutoPtr<AIChaseTargetClass,int> >& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,ri::fuz_container_failure_policy> m_list;
	less<hamster::CAutoPtr<AIChaseTargetClass,int> > m_compare;
	
public:
	fixed_map(fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	CAutoPtr<AICopCarCoordinatorClass,int>& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<hamster::CAutoPtr<AIChaseTargetClass,int> > key_comp();
	value_compare value_comp();
};

struct fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[18];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static CAutoPtr<AIChaseAntiTargetClass,int>& get_node_value(/* parameters unknown */);
	static CAutoPtr<AIChaseAntiTargetClass,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<AIChaseAntiTargetClass,int>& front();
	CAutoPtr<AIChaseAntiTargetClass,int>& front();
	CAutoPtr<AIChaseAntiTargetClass,int>& back();
	CAutoPtr<AIChaseAntiTargetClass,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct AIChaseManagerClass {
private:
	fixed_map<hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int>,5,less<hamster::CAutoPtr<AIChasePursuerClass,int> >,ri::fuz_container_failure_policy> m_theChaseCarAIMap;
	fixed_map<hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int>,6,less<hamster::CAutoPtr<AIChaseTargetClass,int> >,ri::fuz_container_failure_policy> m_theChaseCarCoordinatorMap;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,ri::fuz_container_failure_policy> m_theChaseCarAntiTargetList;
	uint8 m_ui8NumChaseAIs;
	uint8 m_ui8NumChaseCoordinators;
	
public:
	AIChaseManagerClass& operator=();
	AIChaseManagerClass();
	AIChaseManagerClass();
	AIChaseManagerClass(AIChaseManagerClass*, int, void);
	uint8 UpdateAllCoordinators();
	void UpdateAllChaseCarAIs(uint8 &iterateCount, int8 chaseAIToFlagSafeDevirt, int8 chaseAIToMacroUpdate, int8 chaseAIToMicroUpdate, int8 chaseAIToDriveUpdate);
	void Cleanup();
	void RegisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer);
	void UnregisterChasePursuer(CAutoPtr<AIChasePursuerClass,int> piPursuer);
	void AddChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AICopCarAIClass,int> inBehaviour);
	void RemoveChaseAIBehaviour(CAutoPtr<AIChasePursuerClass,int> piPursuer);
	uint32 GetNumChasePursuers();
	CAutoPtr<AIChasePursuerClass,int> GetChasePursuerPtr(uint32 chasePursuerIndex);
	CAutoPtr<AIChasePursuerClass,int> GetChasePursuerPtr();
	CAutoPtr<AICopCarAIClass,int> GetChaseCarAIPtr(uint32 chasePursuerIndex);
	CAutoPtr<AICopCarAIClass,int> GetChaseCarAIPtr();
	bool IsChasePursuerRegistered();
	bool DoesChaseCarAIMapHaveSpace();
	uint8 GetNumChaseAIs();
	CAutoPtr<const AIChasePursuerClass,int> GetNearestChasePursuer(MAv3 &positionToCheck, MAreal &outDistanceSquared);
	void StartChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer);
	void StopChaseAI(CAutoPtr<AIChasePursuerClass,int> piPursuer);
	void Notify_PursuerBecomingVirtualVehicle(CAutoPtr<AIChasePursuerClass,int> inChasePursuer);
	void Notify_PursuerBecomingCharacter(CAutoPtr<AIChasePursuerClass,int> inChasePursuer);
	void RegisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> inChaseTarget);
	void UnregisterChaseTarget(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr);
	void AddChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr, CAutoPtr<AICopCarCoordinatorClass,int> inCoordinator);
	void RemoveChaseCoordinator(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr);
	uint32 GetNumChaseTargets();
	CAutoPtr<AIChaseTargetClass,int> GetChaseTargetPtr(uint32 chaseTargetIndex);
	CAutoPtr<AICopCarCoordinatorClass,int> GetChaseCoordinatorPtr(uint32 chaseTargetIndex);
	CAutoPtr<AICopCarCoordinatorClass,int> GetChaseCoordinatorPtr();
	bool IsChaseTargetRegistered();
	bool DoesChaseCoordinatorMapHaveSpace();
	uint32 GetNumChaseCoordinators();
	void RegisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inChaseAntiTargetPtr);
	void UnregisterChaseAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inChaseAntiTargetPtr);
	uint32 GetNumChaseAntiTargets();
	CAutoPtr<AIChaseAntiTargetClass,int> GetChaseAntiTargetPtr(uint32 chaseAntiTargetIndex);
	bool IsChaseAntiTargetRegistered();
	bool DoesChaseAntiTargetListHaveSpace();
	CAutoPtr<AICopCarCoordinatorClass,int> AssignChaseAIToCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseTargetClass,int> chaseTargetPtr);
	bool UnassignChaseAIFromCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, bool resetRequired);
	void ReassignChaseAIToNewCoordinator(CAutoPtr<AIChasePursuerClass,int> piPursuer, CAutoPtr<AIChaseTargetClass,int> newChaseTarget);
	void AssignAntiTargetToChaseAI(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTargetPtr, CAutoPtr<AIChasePursuerClass,int> pPursuer);
	void UnassignAntiTargetFromChaseAI(CAutoPtr<AIChaseAntiTargetClass,int> pAntiTargetPtr, CAutoPtr<AIChasePursuerClass,int> pPursuer);
	void AddChaseCarsToMinimap(AIFelonySystemChaseCarTypeEnum chaseCarType);
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >& operator*();
	pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >& operator*();
	pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<AIChaseAntiTargetClass,int>& operator*();
	CAutoPtr<AIChaseAntiTargetClass,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 6, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<AIChaseAntiTargetClass,int>& operator*();
	CAutoPtr<AIChaseAntiTargetClass,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<2>::value;

void AIChaseManagerClass::~AIChaseManagerClass(int __in_chrg);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
void AI::Civilian::Journey::Class::~Class(int __in_chrg);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChasePursuerClass,int>,hamster::CAutoPtr<AICopCarAIClass,int> >,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChasePursuerClass,int> &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const hamster::CAutoPtr<AIChaseTargetClass,int>,hamster::CAutoPtr<AICopCarCoordinatorClass,int> >,6,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::equal_range(CAutoPtr<AIChaseTargetClass,int> &key);
void void hamster::SHamsterDelete::operator()<AICopCarCoordinatorClass>(AICopCarCoordinatorClass *pPointer);
void void hamster::SHamsterDelete::operator()<AICopCarAIClass>(AICopCarAIClass *pPointer);
CAutoPtr<AICopCarAIClass,int>& fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<AIChasePursuerClass,int> &key);
CAutoPtr<AICopCarCoordinatorClass,int>& fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::operator[](CAutoPtr<AIChaseTargetClass,int> &key);
void fuz::fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 6, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIChaseAntiTargetClass,int> &val);
void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAIManager_AICopCarAIManagerChaseManager_AICopCarAIManagerChaseManager.cppdCaaaa();

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AICOPCARAIMANAGER_AICOPCARAIMANAGERCHASEMANAGER_AICOPCARAIMANAGERCHASEMANAGER_H
