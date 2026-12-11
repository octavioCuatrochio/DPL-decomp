// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_AIPEDESTRIAN_PEDESTRIANROUTECLASS_H
#define PROJECTS_DRIVER4_AI_AIPEDESTRIAN_PEDESTRIANROUTECLASS_H

struct CAutoPtr<GenericPavementWrapper,int> {
	GenericPavementWrapper *m_pPointer;
	
	CAutoPtr<GenericPavementWrapper,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<GenericPavementWrapper,int>& operator=();
	GenericPavementWrapper* operator->();
	GenericPavementWrapper* operator GenericPavementWrapper *();
	bool operator<();
};

struct fixed_list<hamster::CAutoPtr<GenericPavementWrapper,int>,5,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<hamster::CAutoPtr<GenericPavementWrapper,int>,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	CAutoPtr<GenericPavementWrapper,int>& front();
	CAutoPtr<GenericPavementWrapper,int>& front();
	CAutoPtr<GenericPavementWrapper,int>& back();
	CAutoPtr<GenericPavementWrapper,int>& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<hamster::CAutoPtr<GenericPavementWrapper,int>,5,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct PedestrianRouteClass {
	fixed_list<hamster::CAutoPtr<GenericPavementWrapper,int>,5,ri::fuz_container_failure_policy> m_PavementPiecesList;
	uint8 m_ui8PavementPieceIndex;
	
	PedestrianRouteClass& operator=();
	PedestrianRouteClass();
	PedestrianRouteClass(PedestrianRouteClass*, int, void);
	PedestrianRouteClass();
	void initialise(CAutoPtr<GenericPavementWrapper,int> aGenericWrapper);
	void addPathToJourneyEnd(CAutoPtr<GenericPavementWrapper,int> &pNextGenericSegment);
	void reverseAndAddToBeginingOfRoute(CAutoPtr<GenericPavementWrapper,int> &pNextGenericSegment, MAreal rejoinParameter);
	void reverse(MAreal rejoinParameter);
	CAutoPtr<const GenericPavementWrapper,int> getCurrentGenericPath();
	CAutoPtr<GenericPavementWrapper,int> getCurrentGenericPath_mutable();
	MAreal incrementRoutePath();
	void release();
	uint8 routeSize();
	bool CheckAndRegisterObstruction(CAutoPtr<const IMovingObject,int> pMovingObject, MAreal rCurrentPedestrianParameter);
	bool currentRouteSectionBlockage(MAreal rLaneParameter, MAreal rCheckParameterDistance);
	void clearBlockages();
	bool hasFurtherSections();
	void clearRouteList();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	CAutoPtr<GenericPavementWrapper,int>& operator*();
	CAutoPtr<GenericPavementWrapper,int>* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper, int>, 5, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	CAutoPtr<GenericPavementWrapper,int>& operator*();
	CAutoPtr<GenericPavementWrapper,int>* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct CAutoPtr<const GenericPavementWrapper,int> {
	GenericPavementWrapper *m_pPointer;
	
	CAutoPtr<const GenericPavementWrapper,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const GenericPavementWrapper,int>& operator=();
	GenericPavementWrapper* operator->();
	GenericPavementWrapper* operator GenericPavementWrapper *();
	bool operator<();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void void hamster::SHamsterDelete::operator()<GenericPavementWrapper>(GenericPavementWrapper *pPointer);

#endif // PROJECTS_DRIVER4_AI_AIPEDESTRIAN_PEDESTRIANROUTECLASS_H
