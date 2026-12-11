// STATUS: NOT STARTED

#include "source_input.h"

struct SButton {
	CAutoPtr<IButtonInput,int> piInput;
	bool bWasPressed;
};

struct pair<const int,int> {
	int first;
	int second;
};

struct fixed_node<pair<const int,int>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const int,int> value;
};

struct fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[4];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const int,int>& get_node_value(/* parameters unknown */);
	static pair<const int,int>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const int,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const int,int>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const int,int>& front();
	pair<const int,int>& front();
	pair<const int,int>& back();
	pair<const int,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct binary_function<int,int,bool> {
};

struct less<int> : binary_function<int,int,bool> {
	less<int>& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<int,int,1,less<int>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> m_list;
	less<int> m_compare;
	
public:
	fixed_map(fixed_map<int,int,1,less<int>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<int,int,1,less<int>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	int& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<int> key_comp();
	value_compare value_comp();
};

struct pair<const EInputAction,CInputMap::SButton> {
	EInputAction first;
	SButton second;
};

struct fixed_node<pair<const EInputAction,CInputMap::SButton>,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const EInputAction,CInputMap::SButton> value;
};

struct fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[80];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const EInputAction,CInputMap::SButton>& get_node_value(/* parameters unknown */);
	static pair<const EInputAction,CInputMap::SButton>& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const EInputAction,CInputMap::SButton>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const EInputAction,CInputMap::SButton>,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const EInputAction,CInputMap::SButton>& front();
	pair<const EInputAction,CInputMap::SButton>& front();
	pair<const EInputAction,CInputMap::SButton>& back();
	pair<const EInputAction,CInputMap::SButton>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct binary_function<EInputAction,EInputAction,bool> {
};

struct less<EInputAction> : binary_function<EInputAction,EInputAction,bool> {
	less<EInputAction>& operator=();
	less();
	less();
	bool operator()();
};

struct fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> m_list;
	less<EInputAction> m_compare;
	
public:
	fixed_map(fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	SButton& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<EInputAction> key_comp();
	value_compare value_comp();
};

struct pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> > {
	EInputAction first;
	CAutoPtr<IStickInput,int> second;
};

struct fixed_node<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> > value;
};

struct fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& get_node_value(/* parameters unknown */);
	static pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& front();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& front();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& back();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> m_list;
	less<EInputAction> m_compare;
	
public:
	fixed_map(fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	CAutoPtr<IStickInput,int>& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<EInputAction> key_comp();
	value_compare value_comp();
};

struct pair<const EInputAction,hamster::CAutoPtr<IInput,int> > {
	EInputAction first;
	CAutoPtr<IInput,int> second;
};

struct fixed_node<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> > value;
};

struct fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[64];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& get_node_value(/* parameters unknown */);
	static pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& front();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& front();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& back();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> {
private:
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> m_list;
	less<EInputAction> m_compare;
	
public:
	fixed_map(fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy>*, int, void);
	fixed_map();
	fixed_map();
	fixed_map();
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy>& operator=();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,bool> insert();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	CAutoPtr<IInput,int>& operator[]();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
	size_t erase();
	size_t count();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lower_bound();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > upper_bound();
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > equal_range();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > find();
	less<EInputAction> key_comp();
	value_compare value_comp();
};

struct CAutoPtr<IDefineInputMap,int> {
	IDefineInputMap *m_pPointer;
	
	CAutoPtr<IDefineInputMap,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IDefineInputMap,int>& operator=();
	IDefineInputMap* operator->();
	IDefineInputMap* operator IDefineInputMap *();
	bool operator<();
};

struct CAutoPtr<IInputManager_detail,int> {
	IInputManager_detail *m_pPointer;
	
	CAutoPtr<IInputManager_detail,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IInputManager_detail,int>& operator=();
	IInputManager_detail* operator->();
	IInputManager_detail* operator IInputManager_detail *();
	bool operator<();
};

struct CInputMap : IRegisterInputMap {
private:
	fixed_map<int,int,1,less<int>,ri::fuz_container_failure_policy> test;
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> m_mButtons;
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> m_mSticks;
	fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> m_mGeneric;
	CAutoPtr<IDefineInputMap,int> m_piDefine;
	GAMEPAD_ID m_ePadID;
	CGetInput_Button m_getButton;
	CGetInput_Stick m_getStick;
	CAutoPtr<IInputManager_detail,int> m_piManager;
	
public:
	CInputMap& operator=();
	CInputMap();
	CInputMap();
	/* vtable[1] */ virtual CInputMap(CInputMap*, int, void);
	/* vtable[2] */ virtual bool IsPressed(EInputAction eAction);
	/* vtable[3] */ virtual bool WasPressed(EInputAction eAction);
	/* vtable[4] */ virtual float GetValue(EInputAction eAction);
	/* vtable[5] */ virtual GAMEPAD_ID GetPadID();
	/* vtable[6] */ virtual void Step();
	/* vtable[7] */ virtual void Initialise(GAMEPAD_ID ePadID, EFactoryType eDefineInputMap);
	/* vtable[8] */ virtual void RegisterInputAction(CAutoPtr<IInput,int> piInput, EInputAction eAction);
	/* vtable[9] */ virtual void RegisterInputAction();
	/* vtable[10] */ virtual void RegisterInputAction();
	/* vtable[11] */ virtual void RegisterInputAction();
	void RegisterInputAction();
	/* vtable[12] */ virtual void RegisterAction(EInputAction eAction);
	/* vtable[13] */ virtual void SetManager(ESingletonType e);
	bool JustPressed(EInputAction eAction);
private:
	SButton GetButton(EInputAction eAction);
	CAutoPtr<const IStickInput,int> GetStick(EInputAction eAction);
	CAutoPtr<const IInput,int> GetInput(EInputAction eAction);
};

struct CAutoPtr<const IInputManager_detail,int> {
	IInputManager_detail *m_pPointer;
	
	CAutoPtr<const IInputManager_detail,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IInputManager_detail,int>& operator=();
	IInputManager_detail* operator->();
	IInputManager_detail* operator IInputManager_detail *();
	bool operator<();
};

struct SHamsterObject_InCage<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap,ECageType_HamsterInputMaps> {
	SHamsterObject_InCage<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap,ECageType_HamsterInputMaps>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap>,hamster::SHamsterObject_InCage<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap,ECageType_HamsterInputMaps> > : SHamsterObject_InCage<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap,ECageType_HamsterInputMaps> {
};

struct CHamsterObject<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap,ECageType_HamsterInputMaps> : iif_c<false,hamster::SHamsterObject_OnHeap<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap>,hamster::SHamsterObject_InCage<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap,ECageType_HamsterInputMaps> > {
};

struct CFactory<CInputMap,EFactoryType_InputMap,ECageType_HamsterInputMaps> : CHamsterObject<CInputMap,hamster::EFactoryType,EFactoryType_InputMap,IInputMap,ECageType_HamsterInputMaps> {
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const int,int>,fuz::fixed_list_node_pointers> *data;
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const int,int>& operator*();
	pair<const int,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<int, int>, 1, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const EInputAction,CInputMap::SButton>& operator*();
	pair<const EInputAction,CInputMap::SButton>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<EInputAction, CInputMap::SButton>, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& operator*();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<EInputAction, hamster::CAutoPtr<IStickInput, int> >, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& operator*();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<EInputAction, hamster::CAutoPtr<IInput, int> >, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct CAutoPtr<const IInput,int> {
	IInput *m_pPointer;
	
	CAutoPtr<const IInput,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IInput,int>& operator=();
	IInput* operator->();
	IInput* operator IInput *();
	bool operator<();
};

struct helper<NHamsterInput::CButtonWrapper<NHamsterInput::CButton> *> {
	helper<NHamsterInput::CButtonWrapper<NHamsterInput::CButton> *>& operator=();
	helper();
	helper();
	static CButtonWrapper<NHamsterInput::CButton>* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct CButtonWrapper<NHamsterInput::CButton> : IButtonInput {
private:
	CButton m_input;
	
public:
	CButtonWrapper<NHamsterInput::CButton>& operator=();
	CButtonWrapper();
	/* vtable[1] */ virtual CButtonWrapper(CButtonWrapper<NHamsterInput::CButton>*, int, void);
	CButtonWrapper();
	/* vtable[4] */ virtual bool IsPressed();
	bool WasPressed();
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct helper<NHamsterInput::CStickWrapper<NHamsterInput::CStick> *> {
	helper<NHamsterInput::CStickWrapper<NHamsterInput::CStick> *>& operator=();
	helper();
	helper();
	static CStickWrapper<NHamsterInput::CStick>* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct CStickWrapper<NHamsterInput::CStick> : IStickInput {
private:
	CStick m_input;
	
public:
	CStickWrapper<NHamsterInput::CStick>& operator=();
	CStickWrapper();
	/* vtable[1] */ virtual CStickWrapper(CStickWrapper<NHamsterInput::CStick>*, int, void);
	CStickWrapper();
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct helper<NHamsterInput::CButtonWrapper<RemappedInput> *> {
	helper<NHamsterInput::CButtonWrapper<RemappedInput> *>& operator=();
	helper();
	helper();
	static CButtonWrapper<RemappedInput>* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

struct CButtonWrapper<RemappedInput> : IButtonInput {
private:
	RemappedInput m_input;
	
public:
	CButtonWrapper<RemappedInput>& operator=();
	CButtonWrapper();
	/* vtable[1] */ virtual CButtonWrapper(CButtonWrapper<RemappedInput>*, int, void);
	CButtonWrapper();
	/* vtable[4] */ virtual bool IsPressed();
	bool WasPressed();
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const EInputAction,CInputMap::SButton>& operator*();
	pair<const EInputAction,CInputMap::SButton>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >& operator*();
	pair<const EInputAction,hamster::CAutoPtr<IInput,int> >* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct CAutoPtr<const IStickInput,int> {
	IStickInput *m_pPointer;
	
	CAutoPtr<const IStickInput,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const IStickInput,int>& operator=();
	IStickInput* operator->();
	IStickInput* operator IStickInput *();
	bool operator<();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >& operator*();
	pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > first;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > second;
};

struct read_signed_action {
	float value;
	
	read_signed_action& operator=();
	read_signed_action();
	read_signed_action();
	void operator()();
};

struct skip_signed_action {
	skip_signed_action& operator=();
	skip_signed_action();
	skip_signed_action();
	void operator()();
};

struct read_unsigned_input {
	float value;
	
	read_unsigned_input& operator=();
	read_unsigned_input();
	read_unsigned_input();
	void operator()();
};

struct skip_unsigned_input {
	skip_unsigned_input& operator=();
	skip_unsigned_input();
	skip_unsigned_input();
	void operator()();
};

typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			},
			/* [65] = */ {
				/* .a = */ 0
			},
			/* [66] = */ {
				/* .a = */ 0
			},
			/* [67] = */ {
				/* .a = */ 0
			},
			/* [68] = */ {
				/* .a = */ 0
			},
			/* [69] = */ {
				/* .a = */ 0
			},
			/* [70] = */ {
				/* .a = */ 0
			},
			/* [71] = */ {
				/* .a = */ 0
			},
			/* [72] = */ {
				/* .a = */ 0
			},
			/* [73] = */ {
				/* .a = */ 0
			},
			/* [74] = */ {
				/* .a = */ 0
			},
			/* [75] = */ {
				/* .a = */ 0
			},
			/* [76] = */ {
				/* .a = */ 0
			},
			/* [77] = */ {
				/* .a = */ 0
			},
			/* [78] = */ {
				/* .a = */ 0
			},
			/* [79] = */ {
				/* .a = */ 0
			},
			/* [80] = */ {
				/* .a = */ 0
			},
			/* [81] = */ {
				/* .a = */ 0
			},
			/* [82] = */ {
				/* .a = */ 0
			},
			/* [83] = */ {
				/* .a = */ 0
			},
			/* [84] = */ {
				/* .a = */ 0
			},
			/* [85] = */ {
				/* .a = */ 0
			},
			/* [86] = */ {
				/* .a = */ 0
			},
			/* [87] = */ {
				/* .a = */ 0
			},
			/* [88] = */ {
				/* .a = */ 0
			},
			/* [89] = */ {
				/* .a = */ 0
			},
			/* [90] = */ {
				/* .a = */ 0
			},
			/* [91] = */ {
				/* .a = */ 0
			},
			/* [92] = */ {
				/* .a = */ 0
			},
			/* [93] = */ {
				/* .a = */ 0
			},
			/* [94] = */ {
				/* .a = */ 0
			},
			/* [95] = */ {
				/* .a = */ 0
			},
			/* [96] = */ {
				/* .a = */ 0
			},
			/* [97] = */ {
				/* .a = */ 0
			},
			/* [98] = */ {
				/* .a = */ 0
			},
			/* [99] = */ {
				/* .a = */ 0
			},
			/* [100] = */ {
				/* .a = */ 0
			},
			/* [101] = */ {
				/* .a = */ 0
			},
			/* [102] = */ {
				/* .a = */ 0
			},
			/* [103] = */ {
				/* .a = */ 0
			},
			/* [104] = */ {
				/* .a = */ 0
			},
			/* [105] = */ {
				/* .a = */ 0
			},
			/* [106] = */ {
				/* .a = */ 0
			},
			/* [107] = */ {
				/* .a = */ 0
			},
			/* [108] = */ {
				/* .a = */ 0
			},
			/* [109] = */ {
				/* .a = */ 0
			},
			/* [110] = */ {
				/* .a = */ 0
			},
			/* [111] = */ {
				/* .a = */ 0
			},
			/* [112] = */ {
				/* .a = */ 0
			},
			/* [113] = */ {
				/* .a = */ 0
			},
			/* [114] = */ {
				/* .a = */ 0
			},
			/* [115] = */ {
				/* .a = */ 0
			},
			/* [116] = */ {
				/* .a = */ 0
			},
			/* [117] = */ {
				/* .a = */ 0
			},
			/* [118] = */ {
				/* .a = */ 0
			},
			/* [119] = */ {
				/* .a = */ 0
			},
			/* [120] = */ {
				/* .a = */ 0
			},
			/* [121] = */ {
				/* .a = */ 0
			},
			/* [122] = */ {
				/* .a = */ 0
			},
			/* [123] = */ {
				/* .a = */ 0
			},
			/* [124] = */ {
				/* .a = */ 0
			},
			/* [125] = */ {
				/* .a = */ 0
			},
			/* [126] = */ {
				/* .a = */ 0
			},
			/* [127] = */ {
				/* .a = */ 0
			},
			/* [128] = */ {
				/* .a = */ 0
			},
			/* [129] = */ {
				/* .a = */ 0
			},
			/* [130] = */ {
				/* .a = */ 0
			},
			/* [131] = */ {
				/* .a = */ 0
			},
			/* [132] = */ {
				/* .a = */ 0
			},
			/* [133] = */ {
				/* .a = */ 0
			},
			/* [134] = */ {
				/* .a = */ 0
			},
			/* [135] = */ {
				/* .a = */ 0
			},
			/* [136] = */ {
				/* .a = */ 0
			},
			/* [137] = */ {
				/* .a = */ 0
			},
			/* [138] = */ {
				/* .a = */ 0
			},
			/* [139] = */ {
				/* .a = */ 0
			},
			/* [140] = */ {
				/* .a = */ 0
			},
			/* [141] = */ {
				/* .a = */ 0
			},
			/* [142] = */ {
				/* .a = */ 0
			},
			/* [143] = */ {
				/* .a = */ 0
			},
			/* [144] = */ {
				/* .a = */ 0
			},
			/* [145] = */ {
				/* .a = */ 0
			},
			/* [146] = */ {
				/* .a = */ 0
			},
			/* [147] = */ {
				/* .a = */ 0
			},
			/* [148] = */ {
				/* .a = */ 0
			},
			/* [149] = */ {
				/* .a = */ 0
			},
			/* [150] = */ {
				/* .a = */ 0
			},
			/* [151] = */ {
				/* .a = */ 0
			},
			/* [152] = */ {
				/* .a = */ 0
			},
			/* [153] = */ {
				/* .a = */ 0
			},
			/* [154] = */ {
				/* .a = */ 0
			},
			/* [155] = */ {
				/* .a = */ 0
			},
			/* [156] = */ {
				/* .a = */ 0
			},
			/* [157] = */ {
				/* .a = */ 0
			},
			/* [158] = */ {
				/* .a = */ 0
			},
			/* [159] = */ {
				/* .a = */ 0
			},
			/* [160] = */ {
				/* .a = */ 0
			},
			/* [161] = */ {
				/* .a = */ 0
			},
			/* [162] = */ {
				/* .a = */ 0
			},
			/* [163] = */ {
				/* .a = */ 0
			},
			/* [164] = */ {
				/* .a = */ 0
			},
			/* [165] = */ {
				/* .a = */ 0
			},
			/* [166] = */ {
				/* .a = */ 0
			},
			/* [167] = */ {
				/* .a = */ 0
			},
			/* [168] = */ {
				/* .a = */ 0
			},
			/* [169] = */ {
				/* .a = */ 0
			},
			/* [170] = */ {
				/* .a = */ 0
			},
			/* [171] = */ {
				/* .a = */ 0
			},
			/* [172] = */ {
				/* .a = */ 0
			},
			/* [173] = */ {
				/* .a = */ 0
			},
			/* [174] = */ {
				/* .a = */ 0
			},
			/* [175] = */ {
				/* .a = */ 0
			},
			/* [176] = */ {
				/* .a = */ 0
			},
			/* [177] = */ {
				/* .a = */ 0
			},
			/* [178] = */ {
				/* .a = */ 0
			},
			/* [179] = */ {
				/* .a = */ 0
			},
			/* [180] = */ {
				/* .a = */ 0
			},
			/* [181] = */ {
				/* .a = */ 0
			},
			/* [182] = */ {
				/* .a = */ 0
			},
			/* [183] = */ {
				/* .a = */ 0
			},
			/* [184] = */ {
				/* .a = */ 0
			},
			/* [185] = */ {
				/* .a = */ 0
			},
			/* [186] = */ {
				/* .a = */ 0
			},
			/* [187] = */ {
				/* .a = */ 0
			},
			/* [188] = */ {
				/* .a = */ 0
			},
			/* [189] = */ {
				/* .a = */ 0
			},
			/* [190] = */ {
				/* .a = */ 0
			},
			/* [191] = */ {
				/* .a = */ 0
			},
			/* [192] = */ {
				/* .a = */ 0
			},
			/* [193] = */ {
				/* .a = */ 0
			},
			/* [194] = */ {
				/* .a = */ 0
			},
			/* [195] = */ {
				/* .a = */ 0
			},
			/* [196] = */ {
				/* .a = */ 0
			},
			/* [197] = */ {
				/* .a = */ 0
			},
			/* [198] = */ {
				/* .a = */ 0
			},
			/* [199] = */ {
				/* .a = */ 0
			},
			/* [200] = */ {
				/* .a = */ 0
			},
			/* [201] = */ {
				/* .a = */ 0
			},
			/* [202] = */ {
				/* .a = */ 0
			},
			/* [203] = */ {
				/* .a = */ 0
			},
			/* [204] = */ {
				/* .a = */ 0
			},
			/* [205] = */ {
				/* .a = */ 0
			},
			/* [206] = */ {
				/* .a = */ 0
			},
			/* [207] = */ {
				/* .a = */ 0
			},
			/* [208] = */ {
				/* .a = */ 0
			},
			/* [209] = */ {
				/* .a = */ 0
			},
			/* [210] = */ {
				/* .a = */ 0
			},
			/* [211] = */ {
				/* .a = */ 0
			},
			/* [212] = */ {
				/* .a = */ 0
			},
			/* [213] = */ {
				/* .a = */ 0
			},
			/* [214] = */ {
				/* .a = */ 0
			},
			/* [215] = */ {
				/* .a = */ 0
			},
			/* [216] = */ {
				/* .a = */ 0
			},
			/* [217] = */ {
				/* .a = */ 0
			},
			/* [218] = */ {
				/* .a = */ 0
			},
			/* [219] = */ {
				/* .a = */ 0
			},
			/* [220] = */ {
				/* .a = */ 0
			},
			/* [221] = */ {
				/* .a = */ 0
			},
			/* [222] = */ {
				/* .a = */ 0
			},
			/* [223] = */ {
				/* .a = */ 0
			},
			/* [224] = */ {
				/* .a = */ 0
			},
			/* [225] = */ {
				/* .a = */ 0
			},
			/* [226] = */ {
				/* .a = */ 0
			},
			/* [227] = */ {
				/* .a = */ 0
			},
			/* [228] = */ {
				/* .a = */ 0
			},
			/* [229] = */ {
				/* .a = */ 0
			},
			/* [230] = */ {
				/* .a = */ 0
			},
			/* [231] = */ {
				/* .a = */ 0
			},
			/* [232] = */ {
				/* .a = */ 0
			},
			/* [233] = */ {
				/* .a = */ 0
			},
			/* [234] = */ {
				/* .a = */ 0
			},
			/* [235] = */ {
				/* .a = */ 0
			},
			/* [236] = */ {
				/* .a = */ 0
			},
			/* [237] = */ {
				/* .a = */ 0
			},
			/* [238] = */ {
				/* .a = */ 0
			},
			/* [239] = */ {
				/* .a = */ 0
			},
			/* [240] = */ {
				/* .a = */ 0
			},
			/* [241] = */ {
				/* .a = */ 0
			},
			/* [242] = */ {
				/* .a = */ 0
			},
			/* [243] = */ {
				/* .a = */ 0
			},
			/* [244] = */ {
				/* .a = */ 0
			},
			/* [245] = */ {
				/* .a = */ 0
			},
			/* [246] = */ {
				/* .a = */ 0
			},
			/* [247] = */ {
				/* .a = */ 0
			},
			/* [248] = */ {
				/* .a = */ 0
			},
			/* [249] = */ {
				/* .a = */ 0
			},
			/* [250] = */ {
				/* .a = */ 0
			},
			/* [251] = */ {
				/* .a = */ 0
			},
			/* [252] = */ {
				/* .a = */ 0
			},
			/* [253] = */ {
				/* .a = */ 0
			},
			/* [254] = */ {
				/* .a = */ 0
			},
			/* [255] = */ {
				/* .a = */ 0
			},
			/* [256] = */ {
				/* .a = */ 0
			},
			/* [257] = */ {
				/* .a = */ 0
			},
			/* [258] = */ {
				/* .a = */ 0
			},
			/* [259] = */ {
				/* .a = */ 0
			},
			/* [260] = */ {
				/* .a = */ 0
			},
			/* [261] = */ {
				/* .a = */ 0
			},
			/* [262] = */ {
				/* .a = */ 0
			},
			/* [263] = */ {
				/* .a = */ 0
			},
			/* [264] = */ {
				/* .a = */ 0
			},
			/* [265] = */ {
				/* .a = */ 0
			},
			/* [266] = */ {
				/* .a = */ 0
			},
			/* [267] = */ {
				/* .a = */ 0
			},
			/* [268] = */ {
				/* .a = */ 0
			},
			/* [269] = */ {
				/* .a = */ 0
			},
			/* [270] = */ {
				/* .a = */ 0
			},
			/* [271] = */ {
				/* .a = */ 0
			},
			/* [272] = */ {
				/* .a = */ 0
			},
			/* [273] = */ {
				/* .a = */ 0
			},
			/* [274] = */ {
				/* .a = */ 0
			},
			/* [275] = */ {
				/* .a = */ 0
			},
			/* [276] = */ {
				/* .a = */ 0
			},
			/* [277] = */ {
				/* .a = */ 0
			},
			/* [278] = */ {
				/* .a = */ 0
			},
			/* [279] = */ {
				/* .a = */ 0
			},
			/* [280] = */ {
				/* .a = */ 0
			},
			/* [281] = */ {
				/* .a = */ 0
			},
			/* [282] = */ {
				/* .a = */ 0
			},
			/* [283] = */ {
				/* .a = */ 0
			},
			/* [284] = */ {
				/* .a = */ 0
			},
			/* [285] = */ {
				/* .a = */ 0
			},
			/* [286] = */ {
				/* .a = */ 0
			},
			/* [287] = */ {
				/* .a = */ 0
			},
			/* [288] = */ {
				/* .a = */ 0
			},
			/* [289] = */ {
				/* .a = */ 0
			},
			/* [290] = */ {
				/* .a = */ 0
			},
			/* [291] = */ {
				/* .a = */ 0
			},
			/* [292] = */ {
				/* .a = */ 0
			},
			/* [293] = */ {
				/* .a = */ 0
			},
			/* [294] = */ {
				/* .a = */ 0
			},
			/* [295] = */ {
				/* .a = */ 0
			},
			/* [296] = */ {
				/* .a = */ 0
			},
			/* [297] = */ {
				/* .a = */ 0
			},
			/* [298] = */ {
				/* .a = */ 0
			},
			/* [299] = */ {
				/* .a = */ 0
			},
			/* [300] = */ {
				/* .a = */ 0
			},
			/* [301] = */ {
				/* .a = */ 0
			},
			/* [302] = */ {
				/* .a = */ 0
			},
			/* [303] = */ {
				/* .a = */ 0
			},
			/* [304] = */ {
				/* .a = */ 0
			},
			/* [305] = */ {
				/* .a = */ 0
			},
			/* [306] = */ {
				/* .a = */ 0
			},
			/* [307] = */ {
				/* .a = */ 0
			},
			/* [308] = */ {
				/* .a = */ 0
			},
			/* [309] = */ {
				/* .a = */ 0
			},
			/* [310] = */ {
				/* .a = */ 0
			},
			/* [311] = */ {
				/* .a = */ 0
			},
			/* [312] = */ {
				/* .a = */ 0
			},
			/* [313] = */ {
				/* .a = */ 0
			},
			/* [314] = */ {
				/* .a = */ 0
			},
			/* [315] = */ {
				/* .a = */ 0
			},
			/* [316] = */ {
				/* .a = */ 0
			},
			/* [317] = */ {
				/* .a = */ 0
			},
			/* [318] = */ {
				/* .a = */ 0
			},
			/* [319] = */ {
				/* .a = */ 0
			},
			/* [320] = */ {
				/* .a = */ 0
			},
			/* [321] = */ {
				/* .a = */ 0
			},
			/* [322] = */ {
				/* .a = */ 0
			},
			/* [323] = */ {
				/* .a = */ 0
			},
			/* [324] = */ {
				/* .a = */ 0
			},
			/* [325] = */ {
				/* .a = */ 0
			},
			/* [326] = */ {
				/* .a = */ 0
			},
			/* [327] = */ {
				/* .a = */ 0
			},
			/* [328] = */ {
				/* .a = */ 0
			},
			/* [329] = */ {
				/* .a = */ 0
			},
			/* [330] = */ {
				/* .a = */ 0
			},
			/* [331] = */ {
				/* .a = */ 0
			},
			/* [332] = */ {
				/* .a = */ 0
			},
			/* [333] = */ {
				/* .a = */ 0
			},
			/* [334] = */ {
				/* .a = */ 0
			},
			/* [335] = */ {
				/* .a = */ 0
			},
			/* [336] = */ {
				/* .a = */ 0
			},
			/* [337] = */ {
				/* .a = */ 0
			},
			/* [338] = */ {
				/* .a = */ 0
			},
			/* [339] = */ {
				/* .a = */ 0
			},
			/* [340] = */ {
				/* .a = */ 0
			},
			/* [341] = */ {
				/* .a = */ 0
			},
			/* [342] = */ {
				/* .a = */ 0
			},
			/* [343] = */ {
				/* .a = */ 0
			},
			/* [344] = */ {
				/* .a = */ 0
			},
			/* [345] = */ {
				/* .a = */ 0
			},
			/* [346] = */ {
				/* .a = */ 0
			},
			/* [347] = */ {
				/* .a = */ 0
			},
			/* [348] = */ {
				/* .a = */ 0
			},
			/* [349] = */ {
				/* .a = */ 0
			},
			/* [350] = */ {
				/* .a = */ 0
			},
			/* [351] = */ {
				/* .a = */ 0
			},
			/* [352] = */ {
				/* .a = */ 0
			},
			/* [353] = */ {
				/* .a = */ 0
			},
			/* [354] = */ {
				/* .a = */ 0
			},
			/* [355] = */ {
				/* .a = */ 0
			},
			/* [356] = */ {
				/* .a = */ 0
			},
			/* [357] = */ {
				/* .a = */ 0
			},
			/* [358] = */ {
				/* .a = */ 0
			},
			/* [359] = */ {
				/* .a = */ 0
			},
			/* [360] = */ {
				/* .a = */ 0
			},
			/* [361] = */ {
				/* .a = */ 0
			},
			/* [362] = */ {
				/* .a = */ 0
			},
			/* [363] = */ {
				/* .a = */ 0
			},
			/* [364] = */ {
				/* .a = */ 0
			},
			/* [365] = */ {
				/* .a = */ 0
			},
			/* [366] = */ {
				/* .a = */ 0
			},
			/* [367] = */ {
				/* .a = */ 0
			},
			/* [368] = */ {
				/* .a = */ 0
			},
			/* [369] = */ {
				/* .a = */ 0
			},
			/* [370] = */ {
				/* .a = */ 0
			},
			/* [371] = */ {
				/* .a = */ 0
			},
			/* [372] = */ {
				/* .a = */ 0
			},
			/* [373] = */ {
				/* .a = */ 0
			},
			/* [374] = */ {
				/* .a = */ 0
			},
			/* [375] = */ {
				/* .a = */ 0
			},
			/* [376] = */ {
				/* .a = */ 0
			},
			/* [377] = */ {
				/* .a = */ 0
			},
			/* [378] = */ {
				/* .a = */ 0
			},
			/* [379] = */ {
				/* .a = */ 0
			},
			/* [380] = */ {
				/* .a = */ 0
			},
			/* [381] = */ {
				/* .a = */ 0
			},
			/* [382] = */ {
				/* .a = */ 0
			},
			/* [383] = */ {
				/* .a = */ 0
			},
			/* [384] = */ {
				/* .a = */ 0
			},
			/* [385] = */ {
				/* .a = */ 0
			},
			/* [386] = */ {
				/* .a = */ 0
			},
			/* [387] = */ {
				/* .a = */ 0
			},
			/* [388] = */ {
				/* .a = */ 0
			},
			/* [389] = */ {
				/* .a = */ 0
			},
			/* [390] = */ {
				/* .a = */ 0
			},
			/* [391] = */ {
				/* .a = */ 0
			},
			/* [392] = */ {
				/* .a = */ 0
			},
			/* [393] = */ {
				/* .a = */ 0
			},
			/* [394] = */ {
				/* .a = */ 0
			},
			/* [395] = */ {
				/* .a = */ 0
			},
			/* [396] = */ {
				/* .a = */ 0
			},
			/* [397] = */ {
				/* .a = */ 0
			},
			/* [398] = */ {
				/* .a = */ 0
			},
			/* [399] = */ {
				/* .a = */ 0
			},
			/* [400] = */ {
				/* .a = */ 0
			},
			/* [401] = */ {
				/* .a = */ 0
			},
			/* [402] = */ {
				/* .a = */ 0
			},
			/* [403] = */ {
				/* .a = */ 0
			},
			/* [404] = */ {
				/* .a = */ 0
			},
			/* [405] = */ {
				/* .a = */ 0
			},
			/* [406] = */ {
				/* .a = */ 0
			},
			/* [407] = */ {
				/* .a = */ 0
			},
			/* [408] = */ {
				/* .a = */ 0
			},
			/* [409] = */ {
				/* .a = */ 0
			},
			/* [410] = */ {
				/* .a = */ 0
			},
			/* [411] = */ {
				/* .a = */ 0
			},
			/* [412] = */ {
				/* .a = */ 0
			},
			/* [413] = */ {
				/* .a = */ 0
			},
			/* [414] = */ {
				/* .a = */ 0
			},
			/* [415] = */ {
				/* .a = */ 0
			},
			/* [416] = */ {
				/* .a = */ 0
			},
			/* [417] = */ {
				/* .a = */ 0
			},
			/* [418] = */ {
				/* .a = */ 0
			},
			/* [419] = */ {
				/* .a = */ 0
			},
			/* [420] = */ {
				/* .a = */ 0
			},
			/* [421] = */ {
				/* .a = */ 0
			},
			/* [422] = */ {
				/* .a = */ 0
			},
			/* [423] = */ {
				/* .a = */ 0
			},
			/* [424] = */ {
				/* .a = */ 0
			},
			/* [425] = */ {
				/* .a = */ 0
			},
			/* [426] = */ {
				/* .a = */ 0
			},
			/* [427] = */ {
				/* .a = */ 0
			},
			/* [428] = */ {
				/* .a = */ 0
			},
			/* [429] = */ {
				/* .a = */ 0
			},
			/* [430] = */ {
				/* .a = */ 0
			},
			/* [431] = */ {
				/* .a = */ 0
			},
			/* [432] = */ {
				/* .a = */ 0
			},
			/* [433] = */ {
				/* .a = */ 0
			},
			/* [434] = */ {
				/* .a = */ 0
			},
			/* [435] = */ {
				/* .a = */ 0
			},
			/* [436] = */ {
				/* .a = */ 0
			},
			/* [437] = */ {
				/* .a = */ 0
			},
			/* [438] = */ {
				/* .a = */ 0
			},
			/* [439] = */ {
				/* .a = */ 0
			},
			/* [440] = */ {
				/* .a = */ 0
			},
			/* [441] = */ {
				/* .a = */ 0
			},
			/* [442] = */ {
				/* .a = */ 0
			},
			/* [443] = */ {
				/* .a = */ 0
			},
			/* [444] = */ {
				/* .a = */ 0
			},
			/* [445] = */ {
				/* .a = */ 0
			},
			/* [446] = */ {
				/* .a = */ 0
			},
			/* [447] = */ {
				/* .a = */ 0
			},
			/* [448] = */ {
				/* .a = */ 0
			},
			/* [449] = */ {
				/* .a = */ 0
			},
			/* [450] = */ {
				/* .a = */ 0
			},
			/* [451] = */ {
				/* .a = */ 0
			},
			/* [452] = */ {
				/* .a = */ 0
			},
			/* [453] = */ {
				/* .a = */ 0
			},
			/* [454] = */ {
				/* .a = */ 0
			},
			/* [455] = */ {
				/* .a = */ 0
			},
			/* [456] = */ {
				/* .a = */ 0
			},
			/* [457] = */ {
				/* .a = */ 0
			},
			/* [458] = */ {
				/* .a = */ 0
			},
			/* [459] = */ {
				/* .a = */ 0
			},
			/* [460] = */ {
				/* .a = */ 0
			},
			/* [461] = */ {
				/* .a = */ 0
			},
			/* [462] = */ {
				/* .a = */ 0
			},
			/* [463] = */ {
				/* .a = */ 0
			},
			/* [464] = */ {
				/* .a = */ 0
			},
			/* [465] = */ {
				/* .a = */ 0
			},
			/* [466] = */ {
				/* .a = */ 0
			},
			/* [467] = */ {
				/* .a = */ 0
			},
			/* [468] = */ {
				/* .a = */ 0
			},
			/* [469] = */ {
				/* .a = */ 0
			},
			/* [470] = */ {
				/* .a = */ 0
			},
			/* [471] = */ {
				/* .a = */ 0
			},
			/* [472] = */ {
				/* .a = */ 0
			},
			/* [473] = */ {
				/* .a = */ 0
			},
			/* [474] = */ {
				/* .a = */ 0
			},
			/* [475] = */ {
				/* .a = */ 0
			},
			/* [476] = */ {
				/* .a = */ 0
			},
			/* [477] = */ {
				/* .a = */ 0
			},
			/* [478] = */ {
				/* .a = */ 0
			},
			/* [479] = */ {
				/* .a = */ 0
			},
			/* [480] = */ {
				/* .a = */ 0
			},
			/* [481] = */ {
				/* .a = */ 0
			},
			/* [482] = */ {
				/* .a = */ 0
			},
			/* [483] = */ {
				/* .a = */ 0
			},
			/* [484] = */ {
				/* .a = */ 0
			},
			/* [485] = */ {
				/* .a = */ 0
			},
			/* [486] = */ {
				/* .a = */ 0
			},
			/* [487] = */ {
				/* .a = */ 0
			},
			/* [488] = */ {
				/* .a = */ 0
			},
			/* [489] = */ {
				/* .a = */ 0
			},
			/* [490] = */ {
				/* .a = */ 0
			},
			/* [491] = */ {
				/* .a = */ 0
			},
			/* [492] = */ {
				/* .a = */ 0
			},
			/* [493] = */ {
				/* .a = */ 0
			},
			/* [494] = */ {
				/* .a = */ 0
			},
			/* [495] = */ {
				/* .a = */ 0
			},
			/* [496] = */ {
				/* .a = */ 0
			},
			/* [497] = */ {
				/* .a = */ 0
			},
			/* [498] = */ {
				/* .a = */ 0
			},
			/* [499] = */ {
				/* .a = */ 0
			},
			/* [500] = */ {
				/* .a = */ 0
			},
			/* [501] = */ {
				/* .a = */ 0
			},
			/* [502] = */ {
				/* .a = */ 0
			},
			/* [503] = */ {
				/* .a = */ 0
			},
			/* [504] = */ {
				/* .a = */ 0
			},
			/* [505] = */ {
				/* .a = */ 0
			},
			/* [506] = */ {
				/* .a = */ 0
			},
			/* [507] = */ {
				/* .a = */ 0
			},
			/* [508] = */ {
				/* .a = */ 0
			},
			/* [509] = */ {
				/* .a = */ 0
			},
			/* [510] = */ {
				/* .a = */ 0
			},
			/* [511] = */ {
				/* .a = */ 0
			},
			/* [512] = */ {
				/* .a = */ 0
			},
			/* [513] = */ {
				/* .a = */ 0
			},
			/* [514] = */ {
				/* .a = */ 0
			},
			/* [515] = */ {
				/* .a = */ 0
			},
			/* [516] = */ {
				/* .a = */ 0
			},
			/* [517] = */ {
				/* .a = */ 0
			},
			/* [518] = */ {
				/* .a = */ 0
			},
			/* [519] = */ {
				/* .a = */ 0
			},
			/* [520] = */ {
				/* .a = */ 0
			},
			/* [521] = */ {
				/* .a = */ 0
			},
			/* [522] = */ {
				/* .a = */ 0
			},
			/* [523] = */ {
				/* .a = */ 0
			},
			/* [524] = */ {
				/* .a = */ 0
			},
			/* [525] = */ {
				/* .a = */ 0
			},
			/* [526] = */ {
				/* .a = */ 0
			},
			/* [527] = */ {
				/* .a = */ 0
			},
			/* [528] = */ {
				/* .a = */ 0
			},
			/* [529] = */ {
				/* .a = */ 0
			},
			/* [530] = */ {
				/* .a = */ 0
			},
			/* [531] = */ {
				/* .a = */ 0
			},
			/* [532] = */ {
				/* .a = */ 0
			},
			/* [533] = */ {
				/* .a = */ 0
			},
			/* [534] = */ {
				/* .a = */ 0
			},
			/* [535] = */ {
				/* .a = */ 0
			},
			/* [536] = */ {
				/* .a = */ 0
			},
			/* [537] = */ {
				/* .a = */ 0
			},
			/* [538] = */ {
				/* .a = */ 0
			},
			/* [539] = */ {
				/* .a = */ 0
			},
			/* [540] = */ {
				/* .a = */ 0
			},
			/* [541] = */ {
				/* .a = */ 0
			},
			/* [542] = */ {
				/* .a = */ 0
			},
			/* [543] = */ {
				/* .a = */ 0
			},
			/* [544] = */ {
				/* .a = */ 0
			},
			/* [545] = */ {
				/* .a = */ 0
			},
			/* [546] = */ {
				/* .a = */ 0
			},
			/* [547] = */ {
				/* .a = */ 0
			},
			/* [548] = */ {
				/* .a = */ 0
			},
			/* [549] = */ {
				/* .a = */ 0
			},
			/* [550] = */ {
				/* .a = */ 0
			},
			/* [551] = */ {
				/* .a = */ 0
			},
			/* [552] = */ {
				/* .a = */ 0
			},
			/* [553] = */ {
				/* .a = */ 0
			},
			/* [554] = */ {
				/* .a = */ 0
			},
			/* [555] = */ {
				/* .a = */ 0
			},
			/* [556] = */ {
				/* .a = */ 0
			},
			/* [557] = */ {
				/* .a = */ 0
			},
			/* [558] = */ {
				/* .a = */ 0
			},
			/* [559] = */ {
				/* .a = */ 0
			},
			/* [560] = */ {
				/* .a = */ 0
			},
			/* [561] = */ {
				/* .a = */ 0
			},
			/* [562] = */ {
				/* .a = */ 0
			},
			/* [563] = */ {
				/* .a = */ 0
			},
			/* [564] = */ {
				/* .a = */ 0
			},
			/* [565] = */ {
				/* .a = */ 0
			},
			/* [566] = */ {
				/* .a = */ 0
			},
			/* [567] = */ {
				/* .a = */ 0
			},
			/* [568] = */ {
				/* .a = */ 0
			},
			/* [569] = */ {
				/* .a = */ 0
			},
			/* [570] = */ {
				/* .a = */ 0
			},
			/* [571] = */ {
				/* .a = */ 0
			},
			/* [572] = */ {
				/* .a = */ 0
			},
			/* [573] = */ {
				/* .a = */ 0
			},
			/* [574] = */ {
				/* .a = */ 0
			},
			/* [575] = */ {
				/* .a = */ 0
			},
			/* [576] = */ {
				/* .a = */ 0
			},
			/* [577] = */ {
				/* .a = */ 0
			},
			/* [578] = */ {
				/* .a = */ 0
			},
			/* [579] = */ {
				/* .a = */ 0
			},
			/* [580] = */ {
				/* .a = */ 0
			},
			/* [581] = */ {
				/* .a = */ 0
			},
			/* [582] = */ {
				/* .a = */ 0
			},
			/* [583] = */ {
				/* .a = */ 0
			},
			/* [584] = */ {
				/* .a = */ 0
			},
			/* [585] = */ {
				/* .a = */ 0
			},
			/* [586] = */ {
				/* .a = */ 0
			},
			/* [587] = */ {
				/* .a = */ 0
			},
			/* [588] = */ {
				/* .a = */ 0
			},
			/* [589] = */ {
				/* .a = */ 0
			},
			/* [590] = */ {
				/* .a = */ 0
			},
			/* [591] = */ {
				/* .a = */ 0
			},
			/* [592] = */ {
				/* .a = */ 0
			},
			/* [593] = */ {
				/* .a = */ 0
			},
			/* [594] = */ {
				/* .a = */ 0
			},
			/* [595] = */ {
				/* .a = */ 0
			},
			/* [596] = */ {
				/* .a = */ 0
			},
			/* [597] = */ {
				/* .a = */ 0
			},
			/* [598] = */ {
				/* .a = */ 0
			},
			/* [599] = */ {
				/* .a = */ 0
			},
			/* [600] = */ {
				/* .a = */ 0
			},
			/* [601] = */ {
				/* .a = */ 0
			},
			/* [602] = */ {
				/* .a = */ 0
			},
			/* [603] = */ {
				/* .a = */ 0
			},
			/* [604] = */ {
				/* .a = */ 0
			},
			/* [605] = */ {
				/* .a = */ 0
			},
			/* [606] = */ {
				/* .a = */ 0
			},
			/* [607] = */ {
				/* .a = */ 0
			},
			/* [608] = */ {
				/* .a = */ 0
			},
			/* [609] = */ {
				/* .a = */ 0
			},
			/* [610] = */ {
				/* .a = */ 0
			},
			/* [611] = */ {
				/* .a = */ 0
			},
			/* [612] = */ {
				/* .a = */ 0
			},
			/* [613] = */ {
				/* .a = */ 0
			},
			/* [614] = */ {
				/* .a = */ 0
			},
			/* [615] = */ {
				/* .a = */ 0
			},
			/* [616] = */ {
				/* .a = */ 0
			},
			/* [617] = */ {
				/* .a = */ 0
			},
			/* [618] = */ {
				/* .a = */ 0
			},
			/* [619] = */ {
				/* .a = */ 0
			},
			/* [620] = */ {
				/* .a = */ 0
			},
			/* [621] = */ {
				/* .a = */ 0
			},
			/* [622] = */ {
				/* .a = */ 0
			},
			/* [623] = */ {
				/* .a = */ 0
			},
			/* [624] = */ {
				/* .a = */ 0
			},
			/* [625] = */ {
				/* .a = */ 0
			},
			/* [626] = */ {
				/* .a = */ 0
			},
			/* [627] = */ {
				/* .a = */ 0
			},
			/* [628] = */ {
				/* .a = */ 0
			},
			/* [629] = */ {
				/* .a = */ 0
			},
			/* [630] = */ {
				/* .a = */ 0
			},
			/* [631] = */ {
				/* .a = */ 0
			},
			/* [632] = */ {
				/* .a = */ 0
			},
			/* [633] = */ {
				/* .a = */ 0
			},
			/* [634] = */ {
				/* .a = */ 0
			},
			/* [635] = */ {
				/* .a = */ 0
			},
			/* [636] = */ {
				/* .a = */ 0
			},
			/* [637] = */ {
				/* .a = */ 0
			},
			/* [638] = */ {
				/* .a = */ 0
			},
			/* [639] = */ {
				/* .a = */ 0
			},
			/* [640] = */ {
				/* .a = */ 0
			},
			/* [641] = */ {
				/* .a = */ 0
			},
			/* [642] = */ {
				/* .a = */ 0
			},
			/* [643] = */ {
				/* .a = */ 0
			},
			/* [644] = */ {
				/* .a = */ 0
			},
			/* [645] = */ {
				/* .a = */ 0
			},
			/* [646] = */ {
				/* .a = */ 0
			},
			/* [647] = */ {
				/* .a = */ 0
			},
			/* [648] = */ {
				/* .a = */ 0
			},
			/* [649] = */ {
				/* .a = */ 0
			},
			/* [650] = */ {
				/* .a = */ 0
			},
			/* [651] = */ {
				/* .a = */ 0
			},
			/* [652] = */ {
				/* .a = */ 0
			},
			/* [653] = */ {
				/* .a = */ 0
			},
			/* [654] = */ {
				/* .a = */ 0
			},
			/* [655] = */ {
				/* .a = */ 0
			},
			/* [656] = */ {
				/* .a = */ 0
			},
			/* [657] = */ {
				/* .a = */ 0
			},
			/* [658] = */ {
				/* .a = */ 0
			},
			/* [659] = */ {
				/* .a = */ 0
			},
			/* [660] = */ {
				/* .a = */ 0
			},
			/* [661] = */ {
				/* .a = */ 0
			},
			/* [662] = */ {
				/* .a = */ 0
			},
			/* [663] = */ {
				/* .a = */ 0
			},
			/* [664] = */ {
				/* .a = */ 0
			},
			/* [665] = */ {
				/* .a = */ 0
			},
			/* [666] = */ {
				/* .a = */ 0
			},
			/* [667] = */ {
				/* .a = */ 0
			},
			/* [668] = */ {
				/* .a = */ 0
			},
			/* [669] = */ {
				/* .a = */ 0
			},
			/* [670] = */ {
				/* .a = */ 0
			},
			/* [671] = */ {
				/* .a = */ 0
			},
			/* [672] = */ {
				/* .a = */ 0
			},
			/* [673] = */ {
				/* .a = */ 0
			},
			/* [674] = */ {
				/* .a = */ 0
			},
			/* [675] = */ {
				/* .a = */ 0
			},
			/* [676] = */ {
				/* .a = */ 0
			},
			/* [677] = */ {
				/* .a = */ 0
			},
			/* [678] = */ {
				/* .a = */ 0
			},
			/* [679] = */ {
				/* .a = */ 0
			},
			/* [680] = */ {
				/* .a = */ 0
			},
			/* [681] = */ {
				/* .a = */ 0
			},
			/* [682] = */ {
				/* .a = */ 0
			},
			/* [683] = */ {
				/* .a = */ 0
			},
			/* [684] = */ {
				/* .a = */ 0
			},
			/* [685] = */ {
				/* .a = */ 0
			},
			/* [686] = */ {
				/* .a = */ 0
			},
			/* [687] = */ {
				/* .a = */ 0
			},
			/* [688] = */ {
				/* .a = */ 0
			},
			/* [689] = */ {
				/* .a = */ 0
			},
			/* [690] = */ {
				/* .a = */ 0
			},
			/* [691] = */ {
				/* .a = */ 0
			},
			/* [692] = */ {
				/* .a = */ 0
			},
			/* [693] = */ {
				/* .a = */ 0
			},
			/* [694] = */ {
				/* .a = */ 0
			},
			/* [695] = */ {
				/* .a = */ 0
			},
			/* [696] = */ {
				/* .a = */ 0
			},
			/* [697] = */ {
				/* .a = */ 0
			},
			/* [698] = */ {
				/* .a = */ 0
			},
			/* [699] = */ {
				/* .a = */ 0
			},
			/* [700] = */ {
				/* .a = */ 0
			},
			/* [701] = */ {
				/* .a = */ 0
			},
			/* [702] = */ {
				/* .a = */ 0
			},
			/* [703] = */ {
				/* .a = */ 0
			},
			/* [704] = */ {
				/* .a = */ 0
			},
			/* [705] = */ {
				/* .a = */ 0
			},
			/* [706] = */ {
				/* .a = */ 0
			},
			/* [707] = */ {
				/* .a = */ 0
			},
			/* [708] = */ {
				/* .a = */ 0
			},
			/* [709] = */ {
				/* .a = */ 0
			},
			/* [710] = */ {
				/* .a = */ 0
			},
			/* [711] = */ {
				/* .a = */ 0
			},
			/* [712] = */ {
				/* .a = */ 0
			},
			/* [713] = */ {
				/* .a = */ 0
			},
			/* [714] = */ {
				/* .a = */ 0
			},
			/* [715] = */ {
				/* .a = */ 0
			},
			/* [716] = */ {
				/* .a = */ 0
			},
			/* [717] = */ {
				/* .a = */ 0
			},
			/* [718] = */ {
				/* .a = */ 0
			},
			/* [719] = */ {
				/* .a = */ 0
			},
			/* [720] = */ {
				/* .a = */ 0
			},
			/* [721] = */ {
				/* .a = */ 0
			},
			/* [722] = */ {
				/* .a = */ 0
			},
			/* [723] = */ {
				/* .a = */ 0
			},
			/* [724] = */ {
				/* .a = */ 0
			},
			/* [725] = */ {
				/* .a = */ 0
			},
			/* [726] = */ {
				/* .a = */ 0
			},
			/* [727] = */ {
				/* .a = */ 0
			},
			/* [728] = */ {
				/* .a = */ 0
			},
			/* [729] = */ {
				/* .a = */ 0
			},
			/* [730] = */ {
				/* .a = */ 0
			},
			/* [731] = */ {
				/* .a = */ 0
			},
			/* [732] = */ {
				/* .a = */ 0
			},
			/* [733] = */ {
				/* .a = */ 0
			},
			/* [734] = */ {
				/* .a = */ 0
			},
			/* [735] = */ {
				/* .a = */ 0
			},
			/* [736] = */ {
				/* .a = */ 0
			},
			/* [737] = */ {
				/* .a = */ 0
			},
			/* [738] = */ {
				/* .a = */ 0
			},
			/* [739] = */ {
				/* .a = */ 0
			},
			/* [740] = */ {
				/* .a = */ 0
			},
			/* [741] = */ {
				/* .a = */ 0
			},
			/* [742] = */ {
				/* .a = */ 0
			},
			/* [743] = */ {
				/* .a = */ 0
			},
			/* [744] = */ {
				/* .a = */ 0
			},
			/* [745] = */ {
				/* .a = */ 0
			},
			/* [746] = */ {
				/* .a = */ 0
			},
			/* [747] = */ {
				/* .a = */ 0
			},
			/* [748] = */ {
				/* .a = */ 0
			},
			/* [749] = */ {
				/* .a = */ 0
			},
			/* [750] = */ {
				/* .a = */ 0
			},
			/* [751] = */ {
				/* .a = */ 0
			},
			/* [752] = */ {
				/* .a = */ 0
			},
			/* [753] = */ {
				/* .a = */ 0
			},
			/* [754] = */ {
				/* .a = */ 0
			},
			/* [755] = */ {
				/* .a = */ 0
			},
			/* [756] = */ {
				/* .a = */ 0
			},
			/* [757] = */ {
				/* .a = */ 0
			},
			/* [758] = */ {
				/* .a = */ 0
			},
			/* [759] = */ {
				/* .a = */ 0
			},
			/* [760] = */ {
				/* .a = */ 0
			},
			/* [761] = */ {
				/* .a = */ 0
			},
			/* [762] = */ {
				/* .a = */ 0
			},
			/* [763] = */ {
				/* .a = */ 0
			},
			/* [764] = */ {
				/* .a = */ 0
			},
			/* [765] = */ {
				/* .a = */ 0
			},
			/* [766] = */ {
				/* .a = */ 0
			},
			/* [767] = */ {
				/* .a = */ 0
			},
			/* [768] = */ {
				/* .a = */ 0
			},
			/* [769] = */ {
				/* .a = */ 0
			},
			/* [770] = */ {
				/* .a = */ 0
			},
			/* [771] = */ {
				/* .a = */ 0
			},
			/* [772] = */ {
				/* .a = */ 0
			},
			/* [773] = */ {
				/* .a = */ 0
			},
			/* [774] = */ {
				/* .a = */ 0
			},
			/* [775] = */ {
				/* .a = */ 0
			},
			/* [776] = */ {
				/* .a = */ 0
			},
			/* [777] = */ {
				/* .a = */ 0
			},
			/* [778] = */ {
				/* .a = */ 0
			},
			/* [779] = */ {
				/* .a = */ 0
			},
			/* [780] = */ {
				/* .a = */ 0
			},
			/* [781] = */ {
				/* .a = */ 0
			},
			/* [782] = */ {
				/* .a = */ 0
			},
			/* [783] = */ {
				/* .a = */ 0
			},
			/* [784] = */ {
				/* .a = */ 0
			},
			/* [785] = */ {
				/* .a = */ 0
			},
			/* [786] = */ {
				/* .a = */ 0
			},
			/* [787] = */ {
				/* .a = */ 0
			},
			/* [788] = */ {
				/* .a = */ 0
			},
			/* [789] = */ {
				/* .a = */ 0
			},
			/* [790] = */ {
				/* .a = */ 0
			},
			/* [791] = */ {
				/* .a = */ 0
			},
			/* [792] = */ {
				/* .a = */ 0
			},
			/* [793] = */ {
				/* .a = */ 0
			},
			/* [794] = */ {
				/* .a = */ 0
			},
			/* [795] = */ {
				/* .a = */ 0
			},
			/* [796] = */ {
				/* .a = */ 0
			},
			/* [797] = */ {
				/* .a = */ 0
			},
			/* [798] = */ {
				/* .a = */ 0
			},
			/* [799] = */ {
				/* .a = */ 0
			},
			/* [800] = */ {
				/* .a = */ 0
			},
			/* [801] = */ {
				/* .a = */ 0
			},
			/* [802] = */ {
				/* .a = */ 0
			},
			/* [803] = */ {
				/* .a = */ 0
			},
			/* [804] = */ {
				/* .a = */ 0
			},
			/* [805] = */ {
				/* .a = */ 0
			},
			/* [806] = */ {
				/* .a = */ 0
			},
			/* [807] = */ {
				/* .a = */ 0
			},
			/* [808] = */ {
				/* .a = */ 0
			},
			/* [809] = */ {
				/* .a = */ 0
			},
			/* [810] = */ {
				/* .a = */ 0
			},
			/* [811] = */ {
				/* .a = */ 0
			},
			/* [812] = */ {
				/* .a = */ 0
			},
			/* [813] = */ {
				/* .a = */ 0
			},
			/* [814] = */ {
				/* .a = */ 0
			},
			/* [815] = */ {
				/* .a = */ 0
			},
			/* [816] = */ {
				/* .a = */ 0
			},
			/* [817] = */ {
				/* .a = */ 0
			},
			/* [818] = */ {
				/* .a = */ 0
			},
			/* [819] = */ {
				/* .a = */ 0
			},
			/* [820] = */ {
				/* .a = */ 0
			},
			/* [821] = */ {
				/* .a = */ 0
			},
			/* [822] = */ {
				/* .a = */ 0
			},
			/* [823] = */ {
				/* .a = */ 0
			},
			/* [824] = */ {
				/* .a = */ 0
			},
			/* [825] = */ {
				/* .a = */ 0
			},
			/* [826] = */ {
				/* .a = */ 0
			},
			/* [827] = */ {
				/* .a = */ 0
			},
			/* [828] = */ {
				/* .a = */ 0
			},
			/* [829] = */ {
				/* .a = */ 0
			},
			/* [830] = */ {
				/* .a = */ 0
			},
			/* [831] = */ {
				/* .a = */ 0
			},
			/* [832] = */ {
				/* .a = */ 0
			},
			/* [833] = */ {
				/* .a = */ 0
			},
			/* [834] = */ {
				/* .a = */ 0
			},
			/* [835] = */ {
				/* .a = */ 0
			},
			/* [836] = */ {
				/* .a = */ 0
			},
			/* [837] = */ {
				/* .a = */ 0
			},
			/* [838] = */ {
				/* .a = */ 0
			},
			/* [839] = */ {
				/* .a = */ 0
			},
			/* [840] = */ {
				/* .a = */ 0
			},
			/* [841] = */ {
				/* .a = */ 0
			},
			/* [842] = */ {
				/* .a = */ 0
			},
			/* [843] = */ {
				/* .a = */ 0
			},
			/* [844] = */ {
				/* .a = */ 0
			},
			/* [845] = */ {
				/* .a = */ 0
			},
			/* [846] = */ {
				/* .a = */ 0
			},
			/* [847] = */ {
				/* .a = */ 0
			},
			/* [848] = */ {
				/* .a = */ 0
			},
			/* [849] = */ {
				/* .a = */ 0
			},
			/* [850] = */ {
				/* .a = */ 0
			},
			/* [851] = */ {
				/* .a = */ 0
			},
			/* [852] = */ {
				/* .a = */ 0
			},
			/* [853] = */ {
				/* .a = */ 0
			},
			/* [854] = */ {
				/* .a = */ 0
			},
			/* [855] = */ {
				/* .a = */ 0
			},
			/* [856] = */ {
				/* .a = */ 0
			},
			/* [857] = */ {
				/* .a = */ 0
			},
			/* [858] = */ {
				/* .a = */ 0
			},
			/* [859] = */ {
				/* .a = */ 0
			},
			/* [860] = */ {
				/* .a = */ 0
			},
			/* [861] = */ {
				/* .a = */ 0
			},
			/* [862] = */ {
				/* .a = */ 0
			},
			/* [863] = */ {
				/* .a = */ 0
			},
			/* [864] = */ {
				/* .a = */ 0
			},
			/* [865] = */ {
				/* .a = */ 0
			},
			/* [866] = */ {
				/* .a = */ 0
			},
			/* [867] = */ {
				/* .a = */ 0
			},
			/* [868] = */ {
				/* .a = */ 0
			},
			/* [869] = */ {
				/* .a = */ 0
			},
			/* [870] = */ {
				/* .a = */ 0
			},
			/* [871] = */ {
				/* .a = */ 0
			},
			/* [872] = */ {
				/* .a = */ 0
			},
			/* [873] = */ {
				/* .a = */ 0
			},
			/* [874] = */ {
				/* .a = */ 0
			},
			/* [875] = */ {
				/* .a = */ 0
			},
			/* [876] = */ {
				/* .a = */ 0
			},
			/* [877] = */ {
				/* .a = */ 0
			},
			/* [878] = */ {
				/* .a = */ 0
			},
			/* [879] = */ {
				/* .a = */ 0
			},
			/* [880] = */ {
				/* .a = */ 0
			},
			/* [881] = */ {
				/* .a = */ 0
			},
			/* [882] = */ {
				/* .a = */ 0
			},
			/* [883] = */ {
				/* .a = */ 0
			},
			/* [884] = */ {
				/* .a = */ 0
			},
			/* [885] = */ {
				/* .a = */ 0
			},
			/* [886] = */ {
				/* .a = */ 0
			},
			/* [887] = */ {
				/* .a = */ 0
			},
			/* [888] = */ {
				/* .a = */ 0
			},
			/* [889] = */ {
				/* .a = */ 0
			},
			/* [890] = */ {
				/* .a = */ 0
			},
			/* [891] = */ {
				/* .a = */ 0
			},
			/* [892] = */ {
				/* .a = */ 0
			},
			/* [893] = */ {
				/* .a = */ 0
			},
			/* [894] = */ {
				/* .a = */ 0
			},
			/* [895] = */ {
				/* .a = */ 0
			},
			/* [896] = */ {
				/* .a = */ 0
			},
			/* [897] = */ {
				/* .a = */ 0
			},
			/* [898] = */ {
				/* .a = */ 0
			},
			/* [899] = */ {
				/* .a = */ 0
			},
			/* [900] = */ {
				/* .a = */ 0
			},
			/* [901] = */ {
				/* .a = */ 0
			},
			/* [902] = */ {
				/* .a = */ 0
			},
			/* [903] = */ {
				/* .a = */ 0
			},
			/* [904] = */ {
				/* .a = */ 0
			},
			/* [905] = */ {
				/* .a = */ 0
			},
			/* [906] = */ {
				/* .a = */ 0
			},
			/* [907] = */ {
				/* .a = */ 0
			},
			/* [908] = */ {
				/* .a = */ 0
			},
			/* [909] = */ {
				/* .a = */ 0
			},
			/* [910] = */ {
				/* .a = */ 0
			},
			/* [911] = */ {
				/* .a = */ 0
			},
			/* [912] = */ {
				/* .a = */ 0
			},
			/* [913] = */ {
				/* .a = */ 0
			},
			/* [914] = */ {
				/* .a = */ 0
			},
			/* [915] = */ {
				/* .a = */ 0
			},
			/* [916] = */ {
				/* .a = */ 0
			},
			/* [917] = */ {
				/* .a = */ 0
			},
			/* [918] = */ {
				/* .a = */ 0
			},
			/* [919] = */ {
				/* .a = */ 0
			},
			/* [920] = */ {
				/* .a = */ 0
			},
			/* [921] = */ {
				/* .a = */ 0
			},
			/* [922] = */ {
				/* .a = */ 0
			},
			/* [923] = */ {
				/* .a = */ 0
			},
			/* [924] = */ {
				/* .a = */ 0
			},
			/* [925] = */ {
				/* .a = */ 0
			},
			/* [926] = */ {
				/* .a = */ 0
			},
			/* [927] = */ {
				/* .a = */ 0
			},
			/* [928] = */ {
				/* .a = */ 0
			},
			/* [929] = */ {
				/* .a = */ 0
			},
			/* [930] = */ {
				/* .a = */ 0
			},
			/* [931] = */ {
				/* .a = */ 0
			},
			/* [932] = */ {
				/* .a = */ 0
			},
			/* [933] = */ {
				/* .a = */ 0
			},
			/* [934] = */ {
				/* .a = */ 0
			},
			/* [935] = */ {
				/* .a = */ 0
			},
			/* [936] = */ {
				/* .a = */ 0
			},
			/* [937] = */ {
				/* .a = */ 0
			},
			/* [938] = */ {
				/* .a = */ 0
			},
			/* [939] = */ {
				/* .a = */ 0
			},
			/* [940] = */ {
				/* .a = */ 0
			},
			/* [941] = */ {
				/* .a = */ 0
			},
			/* [942] = */ {
				/* .a = */ 0
			},
			/* [943] = */ {
				/* .a = */ 0
			},
			/* [944] = */ {
				/* .a = */ 0
			},
			/* [945] = */ {
				/* .a = */ 0
			},
			/* [946] = */ {
				/* .a = */ 0
			},
			/* [947] = */ {
				/* .a = */ 0
			},
			/* [948] = */ {
				/* .a = */ 0
			},
			/* [949] = */ {
				/* .a = */ 0
			},
			/* [950] = */ {
				/* .a = */ 0
			},
			/* [951] = */ {
				/* .a = */ 0
			},
			/* [952] = */ {
				/* .a = */ 0
			},
			/* [953] = */ {
				/* .a = */ 0
			},
			/* [954] = */ {
				/* .a = */ 0
			},
			/* [955] = */ {
				/* .a = */ 0
			},
			/* [956] = */ {
				/* .a = */ 0
			},
			/* [957] = */ {
				/* .a = */ 0
			},
			/* [958] = */ {
				/* .a = */ 0
			},
			/* [959] = */ {
				/* .a = */ 0
			},
			/* [960] = */ {
				/* .a = */ 0
			},
			/* [961] = */ {
				/* .a = */ 0
			},
			/* [962] = */ {
				/* .a = */ 0
			},
			/* [963] = */ {
				/* .a = */ 0
			},
			/* [964] = */ {
				/* .a = */ 0
			},
			/* [965] = */ {
				/* .a = */ 0
			},
			/* [966] = */ {
				/* .a = */ 0
			},
			/* [967] = */ {
				/* .a = */ 0
			},
			/* [968] = */ {
				/* .a = */ 0
			},
			/* [969] = */ {
				/* .a = */ 0
			},
			/* [970] = */ {
				/* .a = */ 0
			},
			/* [971] = */ {
				/* .a = */ 0
			},
			/* [972] = */ {
				/* .a = */ 0
			},
			/* [973] = */ {
				/* .a = */ 0
			},
			/* [974] = */ {
				/* .a = */ 0
			},
			/* [975] = */ {
				/* .a = */ 0
			},
			/* [976] = */ {
				/* .a = */ 0
			},
			/* [977] = */ {
				/* .a = */ 0
			},
			/* [978] = */ {
				/* .a = */ 0
			},
			/* [979] = */ {
				/* .a = */ 0
			},
			/* [980] = */ {
				/* .a = */ 0
			},
			/* [981] = */ {
				/* .a = */ 0
			},
			/* [982] = */ {
				/* .a = */ 0
			},
			/* [983] = */ {
				/* .a = */ 0
			},
			/* [984] = */ {
				/* .a = */ 0
			},
			/* [985] = */ {
				/* .a = */ 0
			},
			/* [986] = */ {
				/* .a = */ 0
			},
			/* [987] = */ {
				/* .a = */ 0
			},
			/* [988] = */ {
				/* .a = */ 0
			},
			/* [989] = */ {
				/* .a = */ 0
			},
			/* [990] = */ {
				/* .a = */ 0
			},
			/* [991] = */ {
				/* .a = */ 0
			},
			/* [992] = */ {
				/* .a = */ 0
			},
			/* [993] = */ {
				/* .a = */ 0
			},
			/* [994] = */ {
				/* .a = */ 0
			},
			/* [995] = */ {
				/* .a = */ 0
			},
			/* [996] = */ {
				/* .a = */ 0
			},
			/* [997] = */ {
				/* .a = */ 0
			},
			/* [998] = */ {
				/* .a = */ 0
			},
			/* [999] = */ {
				/* .a = */ 0
			},
			/* [1000] = */ {
				/* .a = */ 0
			},
			/* [1001] = */ {
				/* .a = */ 0
			},
			/* [1002] = */ {
				/* .a = */ 0
			},
			/* [1003] = */ {
				/* .a = */ 0
			},
			/* [1004] = */ {
				/* .a = */ 0
			},
			/* [1005] = */ {
				/* .a = */ 0
			},
			/* [1006] = */ {
				/* .a = */ 0
			},
			/* [1007] = */ {
				/* .a = */ 0
			},
			/* [1008] = */ {
				/* .a = */ 0
			},
			/* [1009] = */ {
				/* .a = */ 0
			},
			/* [1010] = */ {
				/* .a = */ 0
			},
			/* [1011] = */ {
				/* .a = */ 0
			},
			/* [1012] = */ {
				/* .a = */ 0
			},
			/* [1013] = */ {
				/* .a = */ 0
			},
			/* [1014] = */ {
				/* .a = */ 0
			},
			/* [1015] = */ {
				/* .a = */ 0
			},
			/* [1016] = */ {
				/* .a = */ 0
			},
			/* [1017] = */ {
				/* .a = */ 0
			},
			/* [1018] = */ {
				/* .a = */ 0
			},
			/* [1019] = */ {
				/* .a = */ 0
			},
			/* [1020] = */ {
				/* .a = */ 0
			},
			/* [1021] = */ {
				/* .a = */ 0
			},
			/* [1022] = */ {
				/* .a = */ 0
			},
			/* [1023] = */ {
				/* .a = */ 0
			},
			/* [1024] = */ {
				/* .a = */ 0
			},
			/* [1025] = */ {
				/* .a = */ 0
			},
			/* [1026] = */ {
				/* .a = */ 0
			},
			/* [1027] = */ {
				/* .a = */ 0
			},
			/* [1028] = */ {
				/* .a = */ 0
			},
			/* [1029] = */ {
				/* .a = */ 0
			},
			/* [1030] = */ {
				/* .a = */ 0
			},
			/* [1031] = */ {
				/* .a = */ 0
			},
			/* [1032] = */ {
				/* .a = */ 0
			},
			/* [1033] = */ {
				/* .a = */ 0
			},
			/* [1034] = */ {
				/* .a = */ 0
			},
			/* [1035] = */ {
				/* .a = */ 0
			},
			/* [1036] = */ {
				/* .a = */ 0
			},
			/* [1037] = */ {
				/* .a = */ 0
			},
			/* [1038] = */ {
				/* .a = */ 0
			},
			/* [1039] = */ {
				/* .a = */ 0
			},
			/* [1040] = */ {
				/* .a = */ 0
			},
			/* [1041] = */ {
				/* .a = */ 0
			},
			/* [1042] = */ {
				/* .a = */ 0
			},
			/* [1043] = */ {
				/* .a = */ 0
			},
			/* [1044] = */ {
				/* .a = */ 0
			},
			/* [1045] = */ {
				/* .a = */ 0
			},
			/* [1046] = */ {
				/* .a = */ 0
			},
			/* [1047] = */ {
				/* .a = */ 0
			},
			/* [1048] = */ {
				/* .a = */ 0
			},
			/* [1049] = */ {
				/* .a = */ 0
			},
			/* [1050] = */ {
				/* .a = */ 0
			},
			/* [1051] = */ {
				/* .a = */ 0
			},
			/* [1052] = */ {
				/* .a = */ 0
			},
			/* [1053] = */ {
				/* .a = */ 0
			},
			/* [1054] = */ {
				/* .a = */ 0
			},
			/* [1055] = */ {
				/* .a = */ 0
			},
			/* [1056] = */ {
				/* .a = */ 0
			},
			/* [1057] = */ {
				/* .a = */ 0
			},
			/* [1058] = */ {
				/* .a = */ 0
			},
			/* [1059] = */ {
				/* .a = */ 0
			},
			/* [1060] = */ {
				/* .a = */ 0
			},
			/* [1061] = */ {
				/* .a = */ 0
			},
			/* [1062] = */ {
				/* .a = */ 0
			},
			/* [1063] = */ {
				/* .a = */ 0
			},
			/* [1064] = */ {
				/* .a = */ 0
			},
			/* [1065] = */ {
				/* .a = */ 0
			},
			/* [1066] = */ {
				/* .a = */ 0
			},
			/* [1067] = */ {
				/* .a = */ 0
			},
			/* [1068] = */ {
				/* .a = */ 0
			},
			/* [1069] = */ {
				/* .a = */ 0
			},
			/* [1070] = */ {
				/* .a = */ 0
			},
			/* [1071] = */ {
				/* .a = */ 0
			},
			/* [1072] = */ {
				/* .a = */ 0
			},
			/* [1073] = */ {
				/* .a = */ 0
			},
			/* [1074] = */ {
				/* .a = */ 0
			},
			/* [1075] = */ {
				/* .a = */ 0
			},
			/* [1076] = */ {
				/* .a = */ 0
			},
			/* [1077] = */ {
				/* .a = */ 0
			},
			/* [1078] = */ {
				/* .a = */ 0
			},
			/* [1079] = */ {
				/* .a = */ 0
			},
			/* [1080] = */ {
				/* .a = */ 0
			},
			/* [1081] = */ {
				/* .a = */ 0
			},
			/* [1082] = */ {
				/* .a = */ 0
			},
			/* [1083] = */ {
				/* .a = */ 0
			},
			/* [1084] = */ {
				/* .a = */ 0
			},
			/* [1085] = */ {
				/* .a = */ 0
			},
			/* [1086] = */ {
				/* .a = */ 0
			},
			/* [1087] = */ {
				/* .a = */ 0
			},
			/* [1088] = */ {
				/* .a = */ 0
			},
			/* [1089] = */ {
				/* .a = */ 0
			},
			/* [1090] = */ {
				/* .a = */ 0
			},
			/* [1091] = */ {
				/* .a = */ 0
			},
			/* [1092] = */ {
				/* .a = */ 0
			},
			/* [1093] = */ {
				/* .a = */ 0
			},
			/* [1094] = */ {
				/* .a = */ 0
			},
			/* [1095] = */ {
				/* .a = */ 0
			},
			/* [1096] = */ {
				/* .a = */ 0
			},
			/* [1097] = */ {
				/* .a = */ 0
			},
			/* [1098] = */ {
				/* .a = */ 0
			},
			/* [1099] = */ {
				/* .a = */ 0
			},
			/* [1100] = */ {
				/* .a = */ 0
			},
			/* [1101] = */ {
				/* .a = */ 0
			},
			/* [1102] = */ {
				/* .a = */ 0
			},
			/* [1103] = */ {
				/* .a = */ 0
			},
			/* [1104] = */ {
				/* .a = */ 0
			},
			/* [1105] = */ {
				/* .a = */ 0
			},
			/* [1106] = */ {
				/* .a = */ 0
			},
			/* [1107] = */ {
				/* .a = */ 0
			},
			/* [1108] = */ {
				/* .a = */ 0
			},
			/* [1109] = */ {
				/* .a = */ 0
			},
			/* [1110] = */ {
				/* .a = */ 0
			},
			/* [1111] = */ {
				/* .a = */ 0
			},
			/* [1112] = */ {
				/* .a = */ 0
			},
			/* [1113] = */ {
				/* .a = */ 0
			},
			/* [1114] = */ {
				/* .a = */ 0
			},
			/* [1115] = */ {
				/* .a = */ 0
			},
			/* [1116] = */ {
				/* .a = */ 0
			},
			/* [1117] = */ {
				/* .a = */ 0
			},
			/* [1118] = */ {
				/* .a = */ 0
			},
			/* [1119] = */ {
				/* .a = */ 0
			},
			/* [1120] = */ {
				/* .a = */ 0
			},
			/* [1121] = */ {
				/* .a = */ 0
			},
			/* [1122] = */ {
				/* .a = */ 0
			},
			/* [1123] = */ {
				/* .a = */ 0
			},
			/* [1124] = */ {
				/* .a = */ 0
			},
			/* [1125] = */ {
				/* .a = */ 0
			},
			/* [1126] = */ {
				/* .a = */ 0
			},
			/* [1127] = */ {
				/* .a = */ 0
			},
			/* [1128] = */ {
				/* .a = */ 0
			},
			/* [1129] = */ {
				/* .a = */ 0
			},
			/* [1130] = */ {
				/* .a = */ 0
			},
			/* [1131] = */ {
				/* .a = */ 0
			},
			/* [1132] = */ {
				/* .a = */ 0
			},
			/* [1133] = */ {
				/* .a = */ 0
			},
			/* [1134] = */ {
				/* .a = */ 0
			},
			/* [1135] = */ {
				/* .a = */ 0
			},
			/* [1136] = */ {
				/* .a = */ 0
			},
			/* [1137] = */ {
				/* .a = */ 0
			},
			/* [1138] = */ {
				/* .a = */ 0
			},
			/* [1139] = */ {
				/* .a = */ 0
			},
			/* [1140] = */ {
				/* .a = */ 0
			},
			/* [1141] = */ {
				/* .a = */ 0
			},
			/* [1142] = */ {
				/* .a = */ 0
			},
			/* [1143] = */ {
				/* .a = */ 0
			},
			/* [1144] = */ {
				/* .a = */ 0
			},
			/* [1145] = */ {
				/* .a = */ 0
			},
			/* [1146] = */ {
				/* .a = */ 0
			},
			/* [1147] = */ {
				/* .a = */ 0
			},
			/* [1148] = */ {
				/* .a = */ 0
			},
			/* [1149] = */ {
				/* .a = */ 0
			},
			/* [1150] = */ {
				/* .a = */ 0
			},
			/* [1151] = */ {
				/* .a = */ 0
			},
			/* [1152] = */ {
				/* .a = */ 0
			},
			/* [1153] = */ {
				/* .a = */ 0
			},
			/* [1154] = */ {
				/* .a = */ 0
			},
			/* [1155] = */ {
				/* .a = */ 0
			},
			/* [1156] = */ {
				/* .a = */ 0
			},
			/* [1157] = */ {
				/* .a = */ 0
			},
			/* [1158] = */ {
				/* .a = */ 0
			},
			/* [1159] = */ {
				/* .a = */ 0
			},
			/* [1160] = */ {
				/* .a = */ 0
			},
			/* [1161] = */ {
				/* .a = */ 0
			},
			/* [1162] = */ {
				/* .a = */ 0
			},
			/* [1163] = */ {
				/* .a = */ 0
			},
			/* [1164] = */ {
				/* .a = */ 0
			},
			/* [1165] = */ {
				/* .a = */ 0
			},
			/* [1166] = */ {
				/* .a = */ 0
			},
			/* [1167] = */ {
				/* .a = */ 0
			},
			/* [1168] = */ {
				/* .a = */ 0
			},
			/* [1169] = */ {
				/* .a = */ 0
			},
			/* [1170] = */ {
				/* .a = */ 0
			},
			/* [1171] = */ {
				/* .a = */ 0
			},
			/* [1172] = */ {
				/* .a = */ 0
			},
			/* [1173] = */ {
				/* .a = */ 0
			},
			/* [1174] = */ {
				/* .a = */ 0
			},
			/* [1175] = */ {
				/* .a = */ 0
			},
			/* [1176] = */ {
				/* .a = */ 0
			},
			/* [1177] = */ {
				/* .a = */ 0
			},
			/* [1178] = */ {
				/* .a = */ 0
			},
			/* [1179] = */ {
				/* .a = */ 0
			},
			/* [1180] = */ {
				/* .a = */ 0
			},
			/* [1181] = */ {
				/* .a = */ 0
			},
			/* [1182] = */ {
				/* .a = */ 0
			},
			/* [1183] = */ {
				/* .a = */ 0
			},
			/* [1184] = */ {
				/* .a = */ 0
			},
			/* [1185] = */ {
				/* .a = */ 0
			},
			/* [1186] = */ {
				/* .a = */ 0
			},
			/* [1187] = */ {
				/* .a = */ 0
			},
			/* [1188] = */ {
				/* .a = */ 0
			},
			/* [1189] = */ {
				/* .a = */ 0
			},
			/* [1190] = */ {
				/* .a = */ 0
			},
			/* [1191] = */ {
				/* .a = */ 0
			},
			/* [1192] = */ {
				/* .a = */ 0
			},
			/* [1193] = */ {
				/* .a = */ 0
			},
			/* [1194] = */ {
				/* .a = */ 0
			},
			/* [1195] = */ {
				/* .a = */ 0
			},
			/* [1196] = */ {
				/* .a = */ 0
			},
			/* [1197] = */ {
				/* .a = */ 0
			},
			/* [1198] = */ {
				/* .a = */ 0
			},
			/* [1199] = */ {
				/* .a = */ 0
			},
			/* [1200] = */ {
				/* .a = */ 0
			},
			/* [1201] = */ {
				/* .a = */ 0
			},
			/* [1202] = */ {
				/* .a = */ 0
			},
			/* [1203] = */ {
				/* .a = */ 0
			},
			/* [1204] = */ {
				/* .a = */ 0
			},
			/* [1205] = */ {
				/* .a = */ 0
			},
			/* [1206] = */ {
				/* .a = */ 0
			},
			/* [1207] = */ {
				/* .a = */ 0
			},
			/* [1208] = */ {
				/* .a = */ 0
			},
			/* [1209] = */ {
				/* .a = */ 0
			},
			/* [1210] = */ {
				/* .a = */ 0
			},
			/* [1211] = */ {
				/* .a = */ 0
			},
			/* [1212] = */ {
				/* .a = */ 0
			},
			/* [1213] = */ {
				/* .a = */ 0
			},
			/* [1214] = */ {
				/* .a = */ 0
			},
			/* [1215] = */ {
				/* .a = */ 0
			},
			/* [1216] = */ {
				/* .a = */ 0
			},
			/* [1217] = */ {
				/* .a = */ 0
			},
			/* [1218] = */ {
				/* .a = */ 0
			},
			/* [1219] = */ {
				/* .a = */ 0
			},
			/* [1220] = */ {
				/* .a = */ 0
			},
			/* [1221] = */ {
				/* .a = */ 0
			},
			/* [1222] = */ {
				/* .a = */ 0
			},
			/* [1223] = */ {
				/* .a = */ 0
			},
			/* [1224] = */ {
				/* .a = */ 0
			},
			/* [1225] = */ {
				/* .a = */ 0
			},
			/* [1226] = */ {
				/* .a = */ 0
			},
			/* [1227] = */ {
				/* .a = */ 0
			},
			/* [1228] = */ {
				/* .a = */ 0
			},
			/* [1229] = */ {
				/* .a = */ 0
			},
			/* [1230] = */ {
				/* .a = */ 0
			},
			/* [1231] = */ {
				/* .a = */ 0
			},
			/* [1232] = */ {
				/* .a = */ 0
			},
			/* [1233] = */ {
				/* .a = */ 0
			},
			/* [1234] = */ {
				/* .a = */ 0
			},
			/* [1235] = */ {
				/* .a = */ 0
			},
			/* [1236] = */ {
				/* .a = */ 0
			},
			/* [1237] = */ {
				/* .a = */ 0
			},
			/* [1238] = */ {
				/* .a = */ 0
			},
			/* [1239] = */ {
				/* .a = */ 0
			},
			/* [1240] = */ {
				/* .a = */ 0
			},
			/* [1241] = */ {
				/* .a = */ 0
			},
			/* [1242] = */ {
				/* .a = */ 0
			},
			/* [1243] = */ {
				/* .a = */ 0
			},
			/* [1244] = */ {
				/* .a = */ 0
			},
			/* [1245] = */ {
				/* .a = */ 0
			},
			/* [1246] = */ {
				/* .a = */ 0
			},
			/* [1247] = */ {
				/* .a = */ 0
			},
			/* [1248] = */ {
				/* .a = */ 0
			},
			/* [1249] = */ {
				/* .a = */ 0
			},
			/* [1250] = */ {
				/* .a = */ 0
			},
			/* [1251] = */ {
				/* .a = */ 0
			},
			/* [1252] = */ {
				/* .a = */ 0
			},
			/* [1253] = */ {
				/* .a = */ 0
			},
			/* [1254] = */ {
				/* .a = */ 0
			},
			/* [1255] = */ {
				/* .a = */ 0
			},
			/* [1256] = */ {
				/* .a = */ 0
			},
			/* [1257] = */ {
				/* .a = */ 0
			},
			/* [1258] = */ {
				/* .a = */ 0
			},
			/* [1259] = */ {
				/* .a = */ 0
			},
			/* [1260] = */ {
				/* .a = */ 0
			},
			/* [1261] = */ {
				/* .a = */ 0
			},
			/* [1262] = */ {
				/* .a = */ 0
			},
			/* [1263] = */ {
				/* .a = */ 0
			},
			/* [1264] = */ {
				/* .a = */ 0
			},
			/* [1265] = */ {
				/* .a = */ 0
			},
			/* [1266] = */ {
				/* .a = */ 0
			},
			/* [1267] = */ {
				/* .a = */ 0
			},
			/* [1268] = */ {
				/* .a = */ 0
			},
			/* [1269] = */ {
				/* .a = */ 0
			},
			/* [1270] = */ {
				/* .a = */ 0
			},
			/* [1271] = */ {
				/* .a = */ 0
			},
			/* [1272] = */ {
				/* .a = */ 0
			},
			/* [1273] = */ {
				/* .a = */ 0
			},
			/* [1274] = */ {
				/* .a = */ 0
			},
			/* [1275] = */ {
				/* .a = */ 0
			},
			/* [1276] = */ {
				/* .a = */ 0
			},
			/* [1277] = */ {
				/* .a = */ 0
			},
			/* [1278] = */ {
				/* .a = */ 0
			},
			/* [1279] = */ {
				/* .a = */ 0
			},
			/* [1280] = */ {
				/* .a = */ 0
			},
			/* [1281] = */ {
				/* .a = */ 0
			},
			/* [1282] = */ {
				/* .a = */ 0
			},
			/* [1283] = */ {
				/* .a = */ 0
			},
			/* [1284] = */ {
				/* .a = */ 0
			},
			/* [1285] = */ {
				/* .a = */ 0
			},
			/* [1286] = */ {
				/* .a = */ 0
			},
			/* [1287] = */ {
				/* .a = */ 0
			},
			/* [1288] = */ {
				/* .a = */ 0
			},
			/* [1289] = */ {
				/* .a = */ 0
			},
			/* [1290] = */ {
				/* .a = */ 0
			},
			/* [1291] = */ {
				/* .a = */ 0
			},
			/* [1292] = */ {
				/* .a = */ 0
			},
			/* [1293] = */ {
				/* .a = */ 0
			},
			/* [1294] = */ {
				/* .a = */ 0
			},
			/* [1295] = */ {
				/* .a = */ 0
			},
			/* [1296] = */ {
				/* .a = */ 0
			},
			/* [1297] = */ {
				/* .a = */ 0
			},
			/* [1298] = */ {
				/* .a = */ 0
			},
			/* [1299] = */ {
				/* .a = */ 0
			},
			/* [1300] = */ {
				/* .a = */ 0
			},
			/* [1301] = */ {
				/* .a = */ 0
			},
			/* [1302] = */ {
				/* .a = */ 0
			},
			/* [1303] = */ {
				/* .a = */ 0
			},
			/* [1304] = */ {
				/* .a = */ 0
			},
			/* [1305] = */ {
				/* .a = */ 0
			},
			/* [1306] = */ {
				/* .a = */ 0
			},
			/* [1307] = */ {
				/* .a = */ 0
			},
			/* [1308] = */ {
				/* .a = */ 0
			},
			/* [1309] = */ {
				/* .a = */ 0
			},
			/* [1310] = */ {
				/* .a = */ 0
			},
			/* [1311] = */ {
				/* .a = */ 0
			},
			/* [1312] = */ {
				/* .a = */ 0
			},
			/* [1313] = */ {
				/* .a = */ 0
			},
			/* [1314] = */ {
				/* .a = */ 0
			},
			/* [1315] = */ {
				/* .a = */ 0
			},
			/* [1316] = */ {
				/* .a = */ 0
			},
			/* [1317] = */ {
				/* .a = */ 0
			},
			/* [1318] = */ {
				/* .a = */ 0
			},
			/* [1319] = */ {
				/* .a = */ 0
			},
			/* [1320] = */ {
				/* .a = */ 0
			},
			/* [1321] = */ {
				/* .a = */ 0
			},
			/* [1322] = */ {
				/* .a = */ 0
			},
			/* [1323] = */ {
				/* .a = */ 0
			},
			/* [1324] = */ {
				/* .a = */ 0
			},
			/* [1325] = */ {
				/* .a = */ 0
			},
			/* [1326] = */ {
				/* .a = */ 0
			},
			/* [1327] = */ {
				/* .a = */ 0
			},
			/* [1328] = */ {
				/* .a = */ 0
			},
			/* [1329] = */ {
				/* .a = */ 0
			},
			/* [1330] = */ {
				/* .a = */ 0
			},
			/* [1331] = */ {
				/* .a = */ 0
			},
			/* [1332] = */ {
				/* .a = */ 0
			},
			/* [1333] = */ {
				/* .a = */ 0
			},
			/* [1334] = */ {
				/* .a = */ 0
			},
			/* [1335] = */ {
				/* .a = */ 0
			},
			/* [1336] = */ {
				/* .a = */ 0
			},
			/* [1337] = */ {
				/* .a = */ 0
			},
			/* [1338] = */ {
				/* .a = */ 0
			},
			/* [1339] = */ {
				/* .a = */ 0
			},
			/* [1340] = */ {
				/* .a = */ 0
			},
			/* [1341] = */ {
				/* .a = */ 0
			},
			/* [1342] = */ {
				/* .a = */ 0
			},
			/* [1343] = */ {
				/* .a = */ 0
			},
			/* [1344] = */ {
				/* .a = */ 0
			},
			/* [1345] = */ {
				/* .a = */ 0
			},
			/* [1346] = */ {
				/* .a = */ 0
			},
			/* [1347] = */ {
				/* .a = */ 0
			},
			/* [1348] = */ {
				/* .a = */ 0
			},
			/* [1349] = */ {
				/* .a = */ 0
			},
			/* [1350] = */ {
				/* .a = */ 0
			},
			/* [1351] = */ {
				/* .a = */ 0
			},
			/* [1352] = */ {
				/* .a = */ 0
			},
			/* [1353] = */ {
				/* .a = */ 0
			},
			/* [1354] = */ {
				/* .a = */ 0
			},
			/* [1355] = */ {
				/* .a = */ 0
			},
			/* [1356] = */ {
				/* .a = */ 0
			},
			/* [1357] = */ {
				/* .a = */ 0
			},
			/* [1358] = */ {
				/* .a = */ 0
			},
			/* [1359] = */ {
				/* .a = */ 0
			},
			/* [1360] = */ {
				/* .a = */ 0
			},
			/* [1361] = */ {
				/* .a = */ 0
			},
			/* [1362] = */ {
				/* .a = */ 0
			},
			/* [1363] = */ {
				/* .a = */ 0
			},
			/* [1364] = */ {
				/* .a = */ 0
			},
			/* [1365] = */ {
				/* .a = */ 0
			},
			/* [1366] = */ {
				/* .a = */ 0
			},
			/* [1367] = */ {
				/* .a = */ 0
			},
			/* [1368] = */ {
				/* .a = */ 0
			},
			/* [1369] = */ {
				/* .a = */ 0
			},
			/* [1370] = */ {
				/* .a = */ 0
			},
			/* [1371] = */ {
				/* .a = */ 0
			},
			/* [1372] = */ {
				/* .a = */ 0
			},
			/* [1373] = */ {
				/* .a = */ 0
			},
			/* [1374] = */ {
				/* .a = */ 0
			},
			/* [1375] = */ {
				/* .a = */ 0
			},
			/* [1376] = */ {
				/* .a = */ 0
			},
			/* [1377] = */ {
				/* .a = */ 0
			},
			/* [1378] = */ {
				/* .a = */ 0
			},
			/* [1379] = */ {
				/* .a = */ 0
			},
			/* [1380] = */ {
				/* .a = */ 0
			},
			/* [1381] = */ {
				/* .a = */ 0
			},
			/* [1382] = */ {
				/* .a = */ 0
			},
			/* [1383] = */ {
				/* .a = */ 0
			},
			/* [1384] = */ {
				/* .a = */ 0
			},
			/* [1385] = */ {
				/* .a = */ 0
			},
			/* [1386] = */ {
				/* .a = */ 0
			},
			/* [1387] = */ {
				/* .a = */ 0
			},
			/* [1388] = */ {
				/* .a = */ 0
			},
			/* [1389] = */ {
				/* .a = */ 0
			},
			/* [1390] = */ {
				/* .a = */ 0
			},
			/* [1391] = */ {
				/* .a = */ 0
			},
			/* [1392] = */ {
				/* .a = */ 0
			},
			/* [1393] = */ {
				/* .a = */ 0
			},
			/* [1394] = */ {
				/* .a = */ 0
			},
			/* [1395] = */ {
				/* .a = */ 0
			},
			/* [1396] = */ {
				/* .a = */ 0
			},
			/* [1397] = */ {
				/* .a = */ 0
			},
			/* [1398] = */ {
				/* .a = */ 0
			},
			/* [1399] = */ {
				/* .a = */ 0
			},
			/* [1400] = */ {
				/* .a = */ 0
			},
			/* [1401] = */ {
				/* .a = */ 0
			},
			/* [1402] = */ {
				/* .a = */ 0
			},
			/* [1403] = */ {
				/* .a = */ 0
			},
			/* [1404] = */ {
				/* .a = */ 0
			},
			/* [1405] = */ {
				/* .a = */ 0
			},
			/* [1406] = */ {
				/* .a = */ 0
			},
			/* [1407] = */ {
				/* .a = */ 0
			},
			/* [1408] = */ {
				/* .a = */ 0
			},
			/* [1409] = */ {
				/* .a = */ 0
			},
			/* [1410] = */ {
				/* .a = */ 0
			},
			/* [1411] = */ {
				/* .a = */ 0
			},
			/* [1412] = */ {
				/* .a = */ 0
			},
			/* [1413] = */ {
				/* .a = */ 0
			},
			/* [1414] = */ {
				/* .a = */ 0
			},
			/* [1415] = */ {
				/* .a = */ 0
			},
			/* [1416] = */ {
				/* .a = */ 0
			},
			/* [1417] = */ {
				/* .a = */ 0
			},
			/* [1418] = */ {
				/* .a = */ 0
			},
			/* [1419] = */ {
				/* .a = */ 0
			},
			/* [1420] = */ {
				/* .a = */ 0
			},
			/* [1421] = */ {
				/* .a = */ 0
			},
			/* [1422] = */ {
				/* .a = */ 0
			},
			/* [1423] = */ {
				/* .a = */ 0
			},
			/* [1424] = */ {
				/* .a = */ 0
			},
			/* [1425] = */ {
				/* .a = */ 0
			},
			/* [1426] = */ {
				/* .a = */ 0
			},
			/* [1427] = */ {
				/* .a = */ 0
			},
			/* [1428] = */ {
				/* .a = */ 0
			},
			/* [1429] = */ {
				/* .a = */ 0
			},
			/* [1430] = */ {
				/* .a = */ 0
			},
			/* [1431] = */ {
				/* .a = */ 0
			},
			/* [1432] = */ {
				/* .a = */ 0
			},
			/* [1433] = */ {
				/* .a = */ 0
			},
			/* [1434] = */ {
				/* .a = */ 0
			},
			/* [1435] = */ {
				/* .a = */ 0
			},
			/* [1436] = */ {
				/* .a = */ 0
			},
			/* [1437] = */ {
				/* .a = */ 0
			},
			/* [1438] = */ {
				/* .a = */ 0
			},
			/* [1439] = */ {
				/* .a = */ 0
			},
			/* [1440] = */ {
				/* .a = */ 0
			},
			/* [1441] = */ {
				/* .a = */ 0
			},
			/* [1442] = */ {
				/* .a = */ 0
			},
			/* [1443] = */ {
				/* .a = */ 0
			},
			/* [1444] = */ {
				/* .a = */ 0
			},
			/* [1445] = */ {
				/* .a = */ 0
			},
			/* [1446] = */ {
				/* .a = */ 0
			},
			/* [1447] = */ {
				/* .a = */ 0
			},
			/* [1448] = */ {
				/* .a = */ 0
			},
			/* [1449] = */ {
				/* .a = */ 0
			},
			/* [1450] = */ {
				/* .a = */ 0
			},
			/* [1451] = */ {
				/* .a = */ 0
			},
			/* [1452] = */ {
				/* .a = */ 0
			},
			/* [1453] = */ {
				/* .a = */ 0
			},
			/* [1454] = */ {
				/* .a = */ 0
			},
			/* [1455] = */ {
				/* .a = */ 0
			},
			/* [1456] = */ {
				/* .a = */ 0
			},
			/* [1457] = */ {
				/* .a = */ 0
			},
			/* [1458] = */ {
				/* .a = */ 0
			},
			/* [1459] = */ {
				/* .a = */ 0
			},
			/* [1460] = */ {
				/* .a = */ 0
			},
			/* [1461] = */ {
				/* .a = */ 0
			},
			/* [1462] = */ {
				/* .a = */ 0
			},
			/* [1463] = */ {
				/* .a = */ 0
			},
			/* [1464] = */ {
				/* .a = */ 0
			},
			/* [1465] = */ {
				/* .a = */ 0
			},
			/* [1466] = */ {
				/* .a = */ 0
			},
			/* [1467] = */ {
				/* .a = */ 0
			},
			/* [1468] = */ {
				/* .a = */ 0
			},
			/* [1469] = */ {
				/* .a = */ 0
			},
			/* [1470] = */ {
				/* .a = */ 0
			},
			/* [1471] = */ {
				/* .a = */ 0
			},
			/* [1472] = */ {
				/* .a = */ 0
			},
			/* [1473] = */ {
				/* .a = */ 0
			},
			/* [1474] = */ {
				/* .a = */ 0
			},
			/* [1475] = */ {
				/* .a = */ 0
			},
			/* [1476] = */ {
				/* .a = */ 0
			},
			/* [1477] = */ {
				/* .a = */ 0
			},
			/* [1478] = */ {
				/* .a = */ 0
			},
			/* [1479] = */ {
				/* .a = */ 0
			},
			/* [1480] = */ {
				/* .a = */ 0
			},
			/* [1481] = */ {
				/* .a = */ 0
			},
			/* [1482] = */ {
				/* .a = */ 0
			},
			/* [1483] = */ {
				/* .a = */ 0
			},
			/* [1484] = */ {
				/* .a = */ 0
			},
			/* [1485] = */ {
				/* .a = */ 0
			},
			/* [1486] = */ {
				/* .a = */ 0
			},
			/* [1487] = */ {
				/* .a = */ 0
			},
			/* [1488] = */ {
				/* .a = */ 0
			},
			/* [1489] = */ {
				/* .a = */ 0
			},
			/* [1490] = */ {
				/* .a = */ 0
			},
			/* [1491] = */ {
				/* .a = */ 0
			},
			/* [1492] = */ {
				/* .a = */ 0
			},
			/* [1493] = */ {
				/* .a = */ 0
			},
			/* [1494] = */ {
				/* .a = */ 0
			},
			/* [1495] = */ {
				/* .a = */ 0
			},
			/* [1496] = */ {
				/* .a = */ 0
			},
			/* [1497] = */ {
				/* .a = */ 0
			},
			/* [1498] = */ {
				/* .a = */ 0
			},
			/* [1499] = */ {
				/* .a = */ 0
			},
			/* [1500] = */ {
				/* .a = */ 0
			},
			/* [1501] = */ {
				/* .a = */ 0
			},
			/* [1502] = */ {
				/* .a = */ 0
			},
			/* [1503] = */ {
				/* .a = */ 0
			},
			/* [1504] = */ {
				/* .a = */ 0
			},
			/* [1505] = */ {
				/* .a = */ 0
			},
			/* [1506] = */ {
				/* .a = */ 0
			},
			/* [1507] = */ {
				/* .a = */ 0
			},
			/* [1508] = */ {
				/* .a = */ 0
			},
			/* [1509] = */ {
				/* .a = */ 0
			},
			/* [1510] = */ {
				/* .a = */ 0
			},
			/* [1511] = */ {
				/* .a = */ 0
			},
			/* [1512] = */ {
				/* .a = */ 0
			},
			/* [1513] = */ {
				/* .a = */ 0
			},
			/* [1514] = */ {
				/* .a = */ 0
			},
			/* [1515] = */ {
				/* .a = */ 0
			},
			/* [1516] = */ {
				/* .a = */ 0
			},
			/* [1517] = */ {
				/* .a = */ 0
			},
			/* [1518] = */ {
				/* .a = */ 0
			},
			/* [1519] = */ {
				/* .a = */ 0
			},
			/* [1520] = */ {
				/* .a = */ 0
			},
			/* [1521] = */ {
				/* .a = */ 0
			},
			/* [1522] = */ {
				/* .a = */ 0
			},
			/* [1523] = */ {
				/* .a = */ 0
			},
			/* [1524] = */ {
				/* .a = */ 0
			},
			/* [1525] = */ {
				/* .a = */ 0
			},
			/* [1526] = */ {
				/* .a = */ 0
			},
			/* [1527] = */ {
				/* .a = */ 0
			},
			/* [1528] = */ {
				/* .a = */ 0
			},
			/* [1529] = */ {
				/* .a = */ 0
			},
			/* [1530] = */ {
				/* .a = */ 0
			},
			/* [1531] = */ {
				/* .a = */ 0
			},
			/* [1532] = */ {
				/* .a = */ 0
			},
			/* [1533] = */ {
				/* .a = */ 0
			},
			/* [1534] = */ {
				/* .a = */ 0
			},
			/* [1535] = */ {
				/* .a = */ 0
			},
			/* [1536] = */ {
				/* .a = */ 0
			},
			/* [1537] = */ {
				/* .a = */ 0
			},
			/* [1538] = */ {
				/* .a = */ 0
			},
			/* [1539] = */ {
				/* .a = */ 0
			},
			/* [1540] = */ {
				/* .a = */ 0
			},
			/* [1541] = */ {
				/* .a = */ 0
			},
			/* [1542] = */ {
				/* .a = */ 0
			},
			/* [1543] = */ {
				/* .a = */ 0
			},
			/* [1544] = */ {
				/* .a = */ 0
			},
			/* [1545] = */ {
				/* .a = */ 0
			},
			/* [1546] = */ {
				/* .a = */ 0
			},
			/* [1547] = */ {
				/* .a = */ 0
			},
			/* [1548] = */ {
				/* .a = */ 0
			},
			/* [1549] = */ {
				/* .a = */ 0
			},
			/* [1550] = */ {
				/* .a = */ 0
			},
			/* [1551] = */ {
				/* .a = */ 0
			},
			/* [1552] = */ {
				/* .a = */ 0
			},
			/* [1553] = */ {
				/* .a = */ 0
			},
			/* [1554] = */ {
				/* .a = */ 0
			},
			/* [1555] = */ {
				/* .a = */ 0
			},
			/* [1556] = */ {
				/* .a = */ 0
			},
			/* [1557] = */ {
				/* .a = */ 0
			},
			/* [1558] = */ {
				/* .a = */ 0
			},
			/* [1559] = */ {
				/* .a = */ 0
			},
			/* [1560] = */ {
				/* .a = */ 0
			},
			/* [1561] = */ {
				/* .a = */ 0
			},
			/* [1562] = */ {
				/* .a = */ 0
			},
			/* [1563] = */ {
				/* .a = */ 0
			},
			/* [1564] = */ {
				/* .a = */ 0
			},
			/* [1565] = */ {
				/* .a = */ 0
			},
			/* [1566] = */ {
				/* .a = */ 0
			},
			/* [1567] = */ {
				/* .a = */ 0
			},
			/* [1568] = */ {
				/* .a = */ 0
			},
			/* [1569] = */ {
				/* .a = */ 0
			},
			/* [1570] = */ {
				/* .a = */ 0
			},
			/* [1571] = */ {
				/* .a = */ 0
			},
			/* [1572] = */ {
				/* .a = */ 0
			},
			/* [1573] = */ {
				/* .a = */ 0
			},
			/* [1574] = */ {
				/* .a = */ 0
			},
			/* [1575] = */ {
				/* .a = */ 0
			},
			/* [1576] = */ {
				/* .a = */ 0
			},
			/* [1577] = */ {
				/* .a = */ 0
			},
			/* [1578] = */ {
				/* .a = */ 0
			},
			/* [1579] = */ {
				/* .a = */ 0
			},
			/* [1580] = */ {
				/* .a = */ 0
			},
			/* [1581] = */ {
				/* .a = */ 0
			},
			/* [1582] = */ {
				/* .a = */ 0
			},
			/* [1583] = */ {
				/* .a = */ 0
			},
			/* [1584] = */ {
				/* .a = */ 0
			},
			/* [1585] = */ {
				/* .a = */ 0
			},
			/* [1586] = */ {
				/* .a = */ 0
			},
			/* [1587] = */ {
				/* .a = */ 0
			},
			/* [1588] = */ {
				/* .a = */ 0
			},
			/* [1589] = */ {
				/* .a = */ 0
			},
			/* [1590] = */ {
				/* .a = */ 0
			},
			/* [1591] = */ {
				/* .a = */ 0
			},
			/* [1592] = */ {
				/* .a = */ 0
			},
			/* [1593] = */ {
				/* .a = */ 0
			},
			/* [1594] = */ {
				/* .a = */ 0
			},
			/* [1595] = */ {
				/* .a = */ 0
			},
			/* [1596] = */ {
				/* .a = */ 0
			},
			/* [1597] = */ {
				/* .a = */ 0
			},
			/* [1598] = */ {
				/* .a = */ 0
			},
			/* [1599] = */ {
				/* .a = */ 0
			},
			/* [1600] = */ {
				/* .a = */ 0
			},
			/* [1601] = */ {
				/* .a = */ 0
			},
			/* [1602] = */ {
				/* .a = */ 0
			},
			/* [1603] = */ {
				/* .a = */ 0
			}
		}
	}
};

__vtbl_ptr_type CInputMap virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::~CInputMap,
		/* .__delta2 = */ -5088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::IsPressed,
		/* .__delta2 = */ -2960
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::WasPressed,
		/* .__delta2 = */ -2880
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::GetValue,
		/* .__delta2 = */ -2840
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::GetPadID,
		/* .__delta2 = */ -2792
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::Step,
		/* .__delta2 = */ -4112
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::Initialise,
		/* .__delta2 = */ -2784
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::RegisterInputAction,
		/* .__delta2 = */ -2656
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::RegisterInputAction,
		/* .__delta2 = */ -2512
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::RegisterInputAction,
		/* .__delta2 = */ -2408
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::RegisterInputAction,
		/* .__delta2 = */ -2264
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::RegisterAction,
		/* .__delta2 = */ -2200
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CInputMap::SetManager,
		/* .__delta2 = */ -2080
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CInputMap,EFactoryType_InputMap,ECageType_HamsterInputMaps> factory_InputMap;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;

__vtbl_ptr_type NHamsterInput::CButtonWrapper<RemappedInput> virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<RemappedInput>::~CButtonWrapper,
		/* .__delta2 = */ -22624
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<RemappedInput>::GetValue,
		/* .__delta2 = */ -22552
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<RemappedInput>::Step,
		/* .__delta2 = */ -22536
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<RemappedInput>::IsPressed,
		/* .__delta2 = */ -22528
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type NHamsterInput::CStickWrapper<NHamsterInput::CStick> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<NHamsterInput::CStick>::~CStickWrapper,
		/* .__delta2 = */ -22984
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<NHamsterInput::CStick>::GetValue,
		/* .__delta2 = */ -22496
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CStickWrapper<NHamsterInput::CStick>::Step,
		/* .__delta2 = */ -22488
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type NHamsterInput::CButtonWrapper<NHamsterInput::CButton> virtual table[6] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::~CButtonWrapper,
		/* .__delta2 = */ -23200
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::GetValue,
		/* .__delta2 = */ -22456
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::Step,
		/* .__delta2 = */ -22448
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::IsPressed,
		/* .__delta2 = */ -22416
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

void CInputMap::~CInputMap(int __in_chrg) {
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	SHamsterDelete d;
	TValueType *i;
	size_t index;
	CAutoPtr<IInput,int> &r;
	size_t size;
	TValueType *i;
	size_t index;
	CAutoPtr<IInput,int> &r;
	size_t size;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	IRegisterInputMap *this;
	int __in_chrg;
	int __in_chrg;
	IInputMap *this;
	IInterface *this;
	int __in_chrg;
}

void CInputMap::Step() {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iButton;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iStick;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

SButton CInputMap::GetButton(EInputAction eAction) {
	EInputAction &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	IInput *p;
	IInput *p;
	SButton *this;
	CAutoPtr<IButtonInput,int> *this;
}

CAutoPtr<const IStickInput,int> CInputMap::GetStick(EInputAction eAction) {
	EInputAction &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

CAutoPtr<const IInput,int> CInputMap::GetInput(EInputAction eAction) {
	EInputAction &key;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
}

InputManager* InputManager::InputManager(EInputAction first, DataUnion *data, DataUnion *check) {
	DataUnion *current_datum;
	unsigned int n;
	unsigned int action_count;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
}

float detail::get_current_value(Input data) {
	float value;
	float value;
}

CAllocation* NHamsterInput::CAllocation::CAllocation() {}

CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node() {
	CAllocation *result;
}

CInputMap* CInputMap::CInputMap() {
	IRegisterInputMap *this;
	IInputMap *this;
	IInterface *this;
	fixed_map<int,int,1,less<int>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const int,int>,1,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const int,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

bool CInputMap::JustPressed(EInputAction eAction) {}

bool CInputMap::IsPressed(EInputAction eAction) {}

bool CInputMap::WasPressed(EInputAction eAction) {}

float CInputMap::GetValue(EInputAction eAction) {}

GAMEPAD_ID CInputMap::GetPadID() {}

void CInputMap::Initialise(GAMEPAD_ID ePadID, EFactoryType eDefineInputMap) {
	EFactoryType eFactoryType;
	creator_function_return_type p;
	CInputMap *pToCopy;
	CInputMap *from;
	CInputMap *p;
	IRegisterInputMap *from;
}

void CInputMap::RegisterInputAction(GAMEPAD_BUTTON eButton, EInputAction eAction, unsigned int n) {
	GAMEPAD_ID ePadID;
}

void CInputMap::RegisterInputAction(CAutoPtr<IButtonInput,int> piInput, EInputAction eAction) {}

void CInputMap::RegisterInputAction(GAMEPAD_STICK eStick, EInputAction eAction, unsigned int n) {
	GAMEPAD_ID ePadID;
}

void CInputMap::RegisterInputAction(CAutoPtr<IStickInput,int> piInput, EInputAction eAction) {}

void CInputMap::RegisterInputAction(CAutoPtr<IInput,int> piInput, EInputAction eAction) {}

void CInputMap::RegisterAction(EInputAction eAction) {
	IInputManager_detail *p;
	IInputManager_detail *from;
	EInputAction action;
	CInputMap *this;
	EInputAction eAction;
}

void CInputMap::SetManager(ESingletonType e) {
	void *&r;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	EInputAction &__y;
	EInputAction &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	EInputAction &__y;
	EInputAction &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	EInputAction &__y;
	EInputAction &__x;
	pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void InputManager::~InputManager(int __in_chrg) {
	size_t size;
}

void InputManager::Step() {
	DataUnion *current_datum;
	CAutoObject<Input_impl> *i;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	CAutoObject<Input_impl> *this;
}

void InputManager::Reconnect() {
	DataUnion *current_datum;
	CAutoObject<Input_impl> *i;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	CAutoObject<Input_impl> *this;
}

void InputManager::Reconnect(CAutoPtr<const Input_impl,int> input) {
	DataUnion *current_datum;
	CAutoObject<Input_impl> *i;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	CAutoObject<Input_impl> *this;
}

CAutoPtr<const Input_impl,int> InputManager::get_input(EInputAction action) {
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> *this;
}

float detail::ReadAction(DataUnion *&datum, DataUnion *check) {}

void detail::SkipAction(DataUnion *&datum, DataUnion *check) {}

Input_impl* Input_impl::Input_impl(DataUnion *&datum, DataUnion *check) {
	DataUnion *&datum;
	DataUnion *check;
}

void Input_impl::Update(DataUnion *&datum, DataUnion *check) {
	DataUnion *&datum;
	DataUnion *check;
}

void Input_impl::Reconnect(DataUnion *&datum, DataUnion *check) {
	DataUnion *&datum;
	DataUnion *check;
}

bool Input_impl::IsPressed() {}

void void hamster::SHamsterDelete::operator()<IDefineInputMap>(IDefineInputMap *pPointer) {
	ECageType eCage;
	IDefineInputMap *ptr;
	ECageType eCage;
}

void ri::singleton<NHamsterInput::CAllocation>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CInputMap, IInputMap, 6>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void NHamsterInput::CButton::Step() {}

void NHamsterInput::CStick::Step() {}

CAllocation& ri::singleton<NHamsterInput::CAllocation>::get() {}

CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<NHamsterInput::CButton>(CButton &input) {
	CButton &input;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
}

SButton& fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[](EInputAction &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	EInputAction &__a;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EInputAction,CInputMap::SButton>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EInputAction,CInputMap::SButton>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const EInputAction,CInputMap::SButton>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<NHamsterInput::CStick>(CStick &input) {
	CStick &input;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<IStickInput,int>& fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[](EInputAction &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	EInputAction &__a;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
}

CAutoPtr<IInput,int>& fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[](EInputAction &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	EInputAction &__a;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,fuz::fixed_list_node_pointers> *to;
	void *place;
}

CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<RemappedInput>(RemappedInput &input) {
	RemappedInput &input;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<Input_impl,int> hamster::CAutoPtr<Input_impl, int> hamster::addr<Input_impl>(CAutoObject<Input_impl> &obj) {}

CAutoPtr<const Input_impl,int> hamster::CAutoPtr<Input_impl, int> hamster::addr<Input_impl>(CAutoObject<Input_impl> &obj) {}

read_signed_action detail::read_signed_action detail::process_signed_action<detail::read_signed_action>(DataUnion *&datum, DataUnion *check, read_signed_action f) {}

read_unsigned_input detail::read_unsigned_input detail::process_unsigned_action<detail::read_unsigned_input>(DataUnion *&datum, DataUnion *check, read_unsigned_input f) {
	unsigned int inputs;
	read_unsigned_input *this;
	float &__a;
}

skip_signed_action detail::skip_signed_action detail::process_signed_action<detail::skip_signed_action>(DataUnion *&datum, DataUnion *check, skip_signed_action f) {}

skip_unsigned_input detail::skip_unsigned_input detail::process_unsigned_action<detail::skip_unsigned_input>(DataUnion *&datum, DataUnion *check, skip_unsigned_input f) {
	unsigned int inputs;
}

void* NHamsterInput::CAllocation::Allocate(unsigned int n) {
	void *pAddress;
	Allocator<16,80,4> *this;
	Allocator<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	Allocator<32,32,4> *this;
	Allocator<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	Allocator<64,64,4> *this;
	Allocator<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
}

void NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::~CButtonWrapper(int __in_chrg) {
	IButtonInput *this;
	IInput *this;
	IInterface *this;
	void *address;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,CInputMap::SButton,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,CInputMap::SButton>,16,ri::fuz_container_failure_policy> *this;
	EInputAction &__y;
	EInputAction &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void NHamsterInput::CStickWrapper<NHamsterInput::CStick>::~CStickWrapper(int __in_chrg) {
	IStickInput *this;
	IInput *this;
	IInterface *this;
	void *address;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,hamster::CAutoPtr<IStickInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,ri::fuz_container_failure_policy> *this;
	EInputAction &__y;
	EInputAction &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_map<EInputAction,hamster::CAutoPtr<IInput,int>,16,less<EInputAction>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,ri::fuz_container_failure_policy> *this;
	EInputAction &__y;
	EInputAction &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void NHamsterInput::CButtonWrapper<RemappedInput>::~CButtonWrapper(int __in_chrg) {
	IButtonInput *this;
	IInput *this;
	IInterface *this;
	void *address;
}

float NHamsterInput::CButtonWrapper<RemappedInput>::GetValue() {}

void NHamsterInput::CButtonWrapper<RemappedInput>::Step() {}

bool NHamsterInput::CButtonWrapper<RemappedInput>::IsPressed() {}

float NHamsterInput::CStickWrapper<NHamsterInput::CStick>::GetValue() {}

void NHamsterInput::CStickWrapper<NHamsterInput::CStick>::Step() {}

float NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::GetValue() {}

void NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::Step() {}

bool NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::IsPressed() {}

void NHamsterInput::CAllocation::Deallocate(void *address) {
	bool deallocated;
	Allocator<16,80,4> *this;
	void *address;
	void *address;
	Allocator<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	void *pointer;
	unsigned int end;
	unsigned int begin;
	unsigned int address;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	void *address;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	MemoryBlocks<16,80,4> *this;
	Allocator<32,32,4> *this;
	void *address;
	void *address;
	Allocator<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	void *pointer;
	unsigned int end;
	unsigned int begin;
	unsigned int address;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	void *address;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	MemoryBlocks<32,32,4> *this;
	Allocator<64,64,4> *this;
	void *address;
	void *address;
	Allocator<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	void *pointer;
	unsigned int end;
	unsigned int begin;
	unsigned int address;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	void *address;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
	MemoryBlocks<64,64,4> *this;
}

bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end) {}

void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Input_source_input.cpplsaaaa() {}
