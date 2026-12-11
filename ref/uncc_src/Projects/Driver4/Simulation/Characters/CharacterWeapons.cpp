// STATUS: NOT STARTED

#include "CharacterWeapons.h"

struct binary_function<hamster::CAutoPtr<IWeapon,int>,hamster::CAutoPtr<IWeapon,int>,bool> {
};

struct SWeaponPriority : binary_function<hamster::CAutoPtr<IWeapon,int>,hamster::CAutoPtr<IWeapon,int>,bool> {
	SWeaponPriority& operator=();
	SWeaponPriority();
	SWeaponPriority();
	bool operator()();
};

struct iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> {
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int>& operator=();
	iterator_facade();
	iterator_facade();
private:
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >& derived();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >& derived();
public:
	CAutoPtr<IWeapon,int>& operator*();
	CAutoPtr<IWeapon,int>* operator->();
	operator_brackets_proxy<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > > operator[]();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >& operator++();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > operator++();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >& operator--();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > operator--();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >& operator+=();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >& operator-=();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > operator-();
};

struct iterator_adaptor<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,boost::use_default,boost::use_default,boost::use_default,boost::use_default> : iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> {
private:
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > m_iterator;
	
public:
	iterator_adaptor<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,boost::use_default,boost::use_default,boost::use_default,boost::use_default>& operator=();
	iterator_adaptor();
	iterator_adaptor();
	iterator_adaptor();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& base();
protected:
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& base_reference();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& base_reference();
private:
	CAutoPtr<IWeapon,int>& dereference();
	void advance();
	void increment();
	void decrement();
};

struct reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > : iterator_adaptor<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,boost::use_default,boost::use_default,boost::use_default,boost::use_default> {
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >& operator=();
	reverse_iterator();
	reverse_iterator();
	reverse_iterator();
private:
	CAutoPtr<IWeapon,int>& dereference();
	void increment();
	void decrement();
	void advance();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<IWeapon,int>& operator*();
	CAutoPtr<IWeapon,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CCharacterWeapons* CCharacterWeapons::CCharacterWeapons() {
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

void CCharacterWeapons::~CCharacterWeapons(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > weapon_it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	SHamsterDelete d;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void CCharacterWeapons::ClearAllWeapons() {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > weapon_it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	SHamsterDelete d;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

bool CCharacterWeapons::AddWeapon(EWeapons eWeapon, uint32 numClips, bool infiniteAmmo) {
	IWeapon *pWeapon;
	bool bHaveWeapon;
	CAutoPtr<IWeapon,int> piWeapon;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<IWeapon,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<IWeapon,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<IWeapon,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

uint32 CCharacterWeapons::GetWeaponAmmo(EWeapons eWeaponType) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

void CCharacterWeapons::RemoveWeapon() {
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	SHamsterDelete d;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void CCharacterWeapons::RemoveSpecificWeapon(EWeapons eWeaponType) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	SHamsterDelete d;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

EWeapons CCharacterWeapons::ToggleWeapon(bool reverse) {
	EWeapons eW;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > wl_it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	EWeapons eW;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IWeapon,int> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > wl_it;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > wl_itStart;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > __first;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > __last;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > tmp;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

bool CCharacterWeapons::CheckWeaponPriority(EWeapons eWeapon) {
	bool better;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

bool CCharacterWeapons::SetBestWeapon(bool allowAllWeapons) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > weapons_it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

IWeapon* CCharacterWeapons::HaveWeapon(EWeapons eWeapon) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > weapon_it;
	bool bFound;
	IWeapon *pWeapon;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<IWeapon,int> CCharacterWeapons::FindSpecificWeapon(EWeapons eWeaponType) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > __upper_bound<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, hamster::CAutoPtr<IWeapon, int>, SWeaponPriority, int>(fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, CAutoPtr<IWeapon,int> &__val, SWeaponPriority __comp) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __middle;
	ptrdiff_t &__n;
	int &__n;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

void CCharacterWeapons::AddWeapon(CAutoPtr<IWeapon,int> piWeapon) {
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void CCharacterWeapons::AddWeaponAmmo(EWeapons eWeaponType, uint32 numAmmo) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > it;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<IWeapon,int>,12,ri::fuz_container_failure_policy> *this;
}

reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > > find<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon, int>, 12, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >, hamster::CAutoPtr<IWeapon, int> >(reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > __first, reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > __last, CAutoPtr<IWeapon,int> &__val) {
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > &__x;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > &__y;
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> &rhs;
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> &lhs;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > &f1;
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > &f2;
	iterator_adaptor<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,boost::use_default,boost::use_default,boost::use_default,boost::use_default> &x;
	iterator_adaptor<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,boost::use_default,boost::use_default,boost::use_default,boost::use_default> *this;
	iterator_adaptor<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,boost::use_default,boost::use_default,boost::use_default,boost::use_default> *this;
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> *this;
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> *this;
	CAutoPtr<IWeapon,int> &rhs;
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> *this;
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> *this;
	iterator_facade<boost::reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<IWeapon,int>,12,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > >,hamster::CAutoPtr<IWeapon,int>,boost::bidirectional_traversal_tag,hamster::CAutoPtr<IWeapon,int> &,int> *this;
}

bool CCharacterWeapons::SelectWeapon() {
	bool bChanged;
}

void CCharacterWeapons::HolsterWeapon() {}

bool CCharacterWeapons::CheckWeaponChange() {
	bool bCanChange;
}

EWeapons CCharacterWeapons::GetWeaponType() {
	EWeapons eW;
}

EWeapons CCharacterWeapons::GetNextWeaponType() {
	EWeapons eW;
}

CAutoPtr<IWeapon,int> CCharacterWeapons::GetWeapon() {}

CAutoPtr<const IWeapon,int> CCharacterWeapons::GetToggledWeapon() {}

bool CCharacterWeapons::Shoot() {}

bool CCharacterWeapons::Reload() {}

uint32 CCharacterWeapons::GetSelectionRestrictions() {}

void CCharacterWeapons::SetSelectionRestrictions(uint32 restrictions) {}

bool CCharacterWeapons::GunAvailable(CAutoPtr<const IWeapon,int> piWeapon) {
	bool bAvailable;
	bool bRightGunType;
}

void void hamster::SHamsterDelete::operator()<IWeapon>(IWeapon *pPointer) {
	ECageType eCage;
	IWeapon *ptr;
	ECageType eCage;
}
