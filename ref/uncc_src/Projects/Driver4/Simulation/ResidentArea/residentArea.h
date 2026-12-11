// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_RESIDENTAREA_RESIDENTAREA_H
#define PROJECTS_DRIVER4_SIMULATION_RESIDENTAREA_RESIDENTAREA_H

typedef ResidentAreaDependantInterface *ResidentAreaDependantAutoPtrClass;
typedef ResidentAreaChangedEventInterface *ResidentAreaChangedEventAutoPtrClass;
typedef ResidentAreaDependantEventInterface *ResidentAreaDependantEventAutoPtrClass;
typedef ResidentAreaClass *ResidentAreaAutoPtrClass;

// warning: multiple differing types with the same name (enum constant not equal)
enum Enum {
	entered = 0,
	left = 1,
	numberOf = 2
};

struct ResidentAreaDependantDataClass {
private:
	ResidentAreaDependantAutoPtrClass m_residentAreaDependantAutoPtr;
	ResidentAreaDependantEventAutoPtrClass m_residentAreaDependantEventAutoPtr;
	float m_leaveResidentAreaRadius;
	float m_enterResidentAreaRadius;
	bool m_resident;
	Enum m_callBack;
	
public:
	ResidentAreaDependantDataClass& operator=();
	ResidentAreaDependantDataClass(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr, ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr, float leaveResidentAreaRadius, float enterResidentAreaRadius, bool resident, Enum callBack);
	ResidentAreaDependantDataClass();
	ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr();
	ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr();
	ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr();
	ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr();
	float leaveResidentAreaRadius();
	float enterResidentAreaRadius();
	bool resident();
	void setResident();
	void clearResident();
	Enum callBack();
	void setCallBack();
};

typedef fixed_list<ResidentAreaDependantDataClass,256,ri::fuz_container_failure_policy> ResidentAreaDependantDataListClass;

struct fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[24];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static ResidentAreaChangedEventAutoPtrClass& get_node_value(/* parameters unknown */);
	static ResidentAreaChangedEventAutoPtrClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<ResidentAreaChangedEventInterface *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<ResidentAreaChangedEventInterface *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<ResidentAreaChangedEventInterface *,8,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<ResidentAreaChangedEventInterface *,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	ResidentAreaChangedEventAutoPtrClass& front();
	ResidentAreaChangedEventAutoPtrClass& front();
	ResidentAreaChangedEventAutoPtrClass& back();
	ResidentAreaChangedEventAutoPtrClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<ResidentAreaChangedEventInterface *,8,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_list<ResidentAreaDependantDataClass,256,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<ResidentAreaDependantDataClass,256,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	ResidentAreaDependantDataClass& front();
	ResidentAreaDependantDataClass& front();
	ResidentAreaDependantDataClass& back();
	ResidentAreaDependantDataClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<ResidentAreaDependantDataClass,256,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct ResidentAreaClass {
private:
	unsigned int m_changeStepFilter;
	unsigned int m_changeSpoolManagerNumberOfSpoolCentres;
	MAv2 m_changeSpoolManagerSpoolCentrePosition[8];
	float m_changeSpoolManagerSpoolCentreRadius[8];
	fixed_list<ResidentAreaChangedEventInterface *,8,ri::fuz_container_failure_policy> m_changedEventAutoPtrList;
	unsigned int m_dependantStepFilter;
	ResidentAreaDependantDataListClass m_residentAreaDependantDataList;
	MAv2 m_previousSpoolCentrePosition[8];
	MAv2 m_spoolCentreVelocity[8];
	float m_spoolCentreSpeed[8];
	float m_spoolCentreReciprocalSpeed[8];
	MAv2 m_spoolCentrePositionChangeDirectionUnit[8];
	
public:
	ResidentAreaClass& operator=();
	ResidentAreaClass();
	ResidentAreaClass(ResidentAreaClass*, int, void);
	ResidentAreaClass();
	void residentAreaInitialise();
	bool residentAreaResident(MAv2ref position, float radius, float residentAreaRadius);
	void residentAreaStep(bool forceChangeStep);
	void residentAreaResidentAreaChangedStep(bool numberOfSpoolCentreChanged);
	void residentAreaCheckDependantsStep();
	bool residentAreaAddResidentAreaChangedEventPossible();
	void residentAreaAddResidentAreaChangedEvent(ResidentAreaChangedEventAutoPtrClass residentAreaChangedEventAutoPtr);
	void residentAreaRemoveResidentAreaChangedEvent(ResidentAreaChangedEventAutoPtrClass residentAreaChangedEventAutoPtr);
	bool residentAreaAddResidentAreaDependantPossible();
	void residentAreaAddResidentAreaDependant(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr, ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr, float leaveResidentAreaRadius, float enterResidentAreaRadius, bool resident);
	void residentAreaRemoveResidentAreaDependant(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr, ResidentAreaDependantEventAutoPtrClass residentAreaDependantEventAutoPtr);
	MAv2 residentAreaSpoolCentreVelocity(unsigned int index);
	float residentAreaSpoolCentreSpeed(unsigned int index);
	float residentAreaSpoolCentreReciprocalSpeed(unsigned int index);
	MAv2 residentAreaSpoolCentrePositionChangeDirectionUnit(unsigned int index);
	MAv2 residentAreaPrimarySpoolCentreVelocity();
	float residentAreaPrimarySpoolCentreSpeed();
	float residentAreaPrimarySpoolCentreReciprocalSpeed();
	MAv2 residentAreaPrimarySpoolCentrePositionChangeDirectionUnit();
	ResidentAreaDependantDataListClass& residentAreaDependantDataList();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<ResidentAreaChangedEventInterface *,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<ResidentAreaDependantDataClass,fuz::fixed_list_node_pointers> *data;
};

extern CSingleton<ResidentAreaClass,ESingletonType_residentArea,ECageType_End> ResidentAreaSingleton;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void residentAreaDependantDataInOrOut(ResidentAreaDependantDataClass &residentAreaDependantData);
void ResidentAreaClass::~ResidentAreaClass(int __in_chrg);
ResidentAreaAutoPtrClass residentAreaGetSingleton();
ResidentAreaAutoPtrClass residentAreaNew();
void residentAreaDelete(ResidentAreaAutoPtrClass &residentAreaAutoPtr);
void residentAreaChangedEventAutoPtrListForEach(ResidentAreaChangedEventAutoPtrClass &residentAreaChangedEventAutoPtr);
void residentAreaDependantDataOut(ResidentAreaDependantDataClass &residentAreaDependantData);
void (*)(/* parameters unknown */) void (*) for_each<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *, 8, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, void (*)>(fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaChangedEventInterface *,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, void (*__f)(/* parameters unknown */));
void (*)(/* parameters unknown */) void (*) for_each<fuz::fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass, 256, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >, void (*)>(fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first, fixed_list_iterator<fuz::fixed_node_allocator<ResidentAreaDependantDataClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last, void (*__f)(/* parameters unknown */));
creator_function_return_type hamster::CHamsterObjectCreator<ResidentAreaClass, ResidentAreaClass>::Create();
void fuz::fixed_list<ResidentAreaChangedEventInterface *, 8, ri::fuz_container_failure_policy>::remove(ResidentAreaChangedEventAutoPtrClass &val);
void void hamster::DeleteSingletonObjectVar<ResidentAreaClass>(ESingletonType eSingletonType);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_ResidentArea_residentArea.cppJGaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_RESIDENTAREA_RESIDENTAREA_H
