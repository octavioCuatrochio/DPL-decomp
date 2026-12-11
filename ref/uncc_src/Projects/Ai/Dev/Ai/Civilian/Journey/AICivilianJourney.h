// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_CIVILIAN_JOURNEY_AICIVILIANJOURNEY_H
#define PROJECTS_AI_DEV_AI_CIVILIAN_JOURNEY_AICIVILIANJOURNEY_H

enum SegmentTypeEnum {
	SegmentTypeRoadNormalLane = 0,
	SegmentTypeRoadNormalLaneJunctionExit = 1,
	SegmentTypeNumberOf = 2
};

struct SegmentClass {
	__vtbl_ptr_type *$vf13074;
	
	SegmentClass& operator=();
	SegmentClass();
	SegmentClass();
	/* vtable[1] */ virtual float length();
	/* vtable[2] */ virtual float reciprocalLength();
	/* vtable[3] */ virtual MAv4 position();
	/* vtable[4] */ virtual MAv4 position();
	/* vtable[5] */ virtual MAv4 tangentDirectionUnit();
	/* vtable[6] */ virtual void coordinateFrame();
	/* vtable[7] */ virtual void coordinateFrame();
	/* vtable[8] */ virtual float closestParameter();
};

struct RoadNormalLaneSegmentClass : SegmentClass {
private:
	Class *m_roadNormalLanePtr;
	AIDirectionEnum m_direction;
	
public:
	RoadNormalLaneSegmentClass& operator=();
	RoadNormalLaneSegmentClass();
	RoadNormalLaneSegmentClass();
	/* vtable[1] */ virtual float length();
	/* vtable[2] */ virtual float reciprocalLength();
	/* vtable[3] */ virtual MAv4 position(AIExtremityEnum extremity);
	/* vtable[4] */ virtual MAv4 position();
	/* vtable[5] */ virtual MAv4 tangentDirectionUnit(AIExtremityEnum extremity);
	/* vtable[6] */ virtual void coordinateFrame(AIExtremityEnum extremity, MAv4 &tangentDirectionUnit, MAv4 &normalDirectionUnit, MAv4 &binormalDirectionUnit);
	/* vtable[7] */ virtual void coordinateFrame();
	/* vtable[8] */ virtual float closestParameter(MAv4ref position, float &distanceSquared, MAv4 &closestPosition);
	Class* roadNormalLanePtr();
	AIDirectionEnum direction();
};

struct RoadNormalLaneJunctionExitSegmentClass : SegmentClass {
private:
	Class *m_roadNormalLaneJunctionExitPtr;
	float m_atTime;
	bool m_proceed;
	float m_haltTime;
	
public:
	RoadNormalLaneJunctionExitSegmentClass& operator=();
	RoadNormalLaneJunctionExitSegmentClass();
	RoadNormalLaneJunctionExitSegmentClass();
	/* vtable[1] */ virtual float length();
	/* vtable[2] */ virtual float reciprocalLength();
	/* vtable[3] */ virtual MAv4 position(AIExtremityEnum extremity);
	/* vtable[4] */ virtual MAv4 position();
	/* vtable[5] */ virtual MAv4 tangentDirectionUnit(AIExtremityEnum extremity);
	/* vtable[6] */ virtual void coordinateFrame(AIExtremityEnum extremity, MAv4 &tangentDirectionUnit, MAv4 &normalDirectionUnit, MAv4 &binormalDirectionUnit);
	/* vtable[7] */ virtual void coordinateFrame();
	/* vtable[8] */ virtual float closestParameter(MAv4ref position, float &distanceSquared, MAv4 &closestPosition);
	Class* roadNormalLaneJunctionExitPtr();
	void setAtTime();
	float atTime();
	void setProceed();
	void clearProceed();
	bool proceed();
	void setHaltTime();
	float haltTime();
};

typedef fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> RoadNormalLaneSegmentListClass;
typedef fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> RoadNormalLaneJunctionExitSegmentListClass;
typedef fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> SegmentTypeListClass;
typedef fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> SegmentPtrListClass;

struct fixed_node<AI::Civilian::Journey::RoadNormalLaneSegmentClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	RoadNormalLaneSegmentClass value;
};

struct fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[80];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static RoadNormalLaneSegmentClass& get_node_value(/* parameters unknown */);
	static RoadNormalLaneSegmentClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Civilian::Journey::RoadNormalLaneSegmentClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Civilian::Journey::RoadNormalLaneSegmentClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	RoadNormalLaneSegmentClass& front();
	RoadNormalLaneSegmentClass& front();
	RoadNormalLaneSegmentClass& back();
	RoadNormalLaneSegmentClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,fuz::fixed_list_node_pointers> : fixed_list_node_pointers {
	RoadNormalLaneJunctionExitSegmentClass value;
};

struct fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[112];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static RoadNormalLaneJunctionExitSegmentClass& get_node_value(/* parameters unknown */);
	static RoadNormalLaneJunctionExitSegmentClass& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	RoadNormalLaneJunctionExitSegmentClass& front();
	RoadNormalLaneJunctionExitSegmentClass& front();
	RoadNormalLaneJunctionExitSegmentClass& back();
	RoadNormalLaneJunctionExitSegmentClass& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SegmentTypeEnum& get_node_value(/* parameters unknown */);
	static SegmentTypeEnum& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Civilian::Journey::SegmentTypeEnum,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Civilian::Journey::SegmentTypeEnum,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SegmentTypeEnum& front();
	SegmentTypeEnum& front();
	SegmentTypeEnum& back();
	SegmentTypeEnum& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

struct fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	fixed_list_node_pointers *m_next_free;
	size_t m_num_freed;
	size_t m_size;
	
public:
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy>& operator=();
	fixed_node_allocator();
	static SegmentClass*& get_node_value(/* parameters unknown */);
	static SegmentClass*& get_node_value(/* parameters unknown */);
	fixed_node_allocator();
	size_t size();
	bool empty();
	bool full();
	fixed_list_node_pointers* allocate();
	void deallocate();
private:
	fixed_node<AI::Civilian::Journey::SegmentClass *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_node<AI::Civilian::Journey::SegmentClass *,fuz::fixed_list_node_pointers>* typed_array();
	fixed_list_node_pointers*& next_free();
	static void validate_container_full(/* parameters unknown */);
};

struct fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> {
private:
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> m_allocator;
	fixed_list_node_pointers m_end;
	
public:
	fixed_list();
	fixed_list();
	fixed_list(fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t max_size();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > begin();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > end();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rbegin();
	reverse_iterator<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	reverse_iterator<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > rend();
	SegmentClass*& front();
	SegmentClass*& front();
	SegmentClass*& back();
	SegmentClass*& back();
	void push_front();
	void pop_front();
	void push_back();
	void pop_back();
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy>& operator=();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > insert();
	void clear();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > erase();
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

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	RoadNormalLaneSegmentListClass m_roadNormalLaneSegmentList;
	RoadNormalLaneJunctionExitSegmentListClass m_roadNormalLaneJunctionExitSegmentList;
	SegmentTypeListClass m_segmentTypeList;
	SegmentPtrListClass m_segmentPtrList;
	float m_length;
	float m_reciprocalLength;
	
public:
	Class(Class*, int, void);
	Class();
	Class();
	Class& operator=();
private:
	void swap(Class &rhs);
public:
	RoadNormalLaneSegmentListClass& roadNormalLaneSegmentList();
	RoadNormalLaneJunctionExitSegmentListClass& roadNormalLaneJunctionExitSegmentList();
	SegmentTypeListClass& segmentTypeList();
	SegmentPtrListClass& segmentPtrList();
	bool addPossible();
private:
	void add(float length);
public:
	bool addRoadNormalLanePossible();
	void addRoadNormalLane(Class &roadNormalLane, bool oppositeDirection);
	bool addRoadNormalLaneJunctionExitPossible();
	void addRoadNormalLaneJunctionExit(Class &roadNormalLaneJunctionExit);
	void popOriginSegment();
	void segmentStep(float timeSinceLastSegmentStep, float closestParameter);
	unsigned int numberOfSegments();
	SegmentTypeEnum segmentType();
	float segmentLength();
	unsigned int numberOfRoadNormalLaneSegments();
	Class* roadNormalLaneSegmentRoadNormalLanePtr();
	AIDirectionEnum roadNormalLaneSegmentDirection();
	unsigned int numberOfRoadNormalLaneJunctionExitSegments();
	Class* roadNormalLaneJunctionExitSegmentRoadNormalLaneJunctionExitPtr();
	float roadNormalLaneJunctionExitSegmentAtTime();
	bool roadNormalLaneJunctionExitSegmentProceed();
	Class* closestRoadNormalLanePtr(MAv4 &position, AIDirectionEnum &returnClosestRoadNormalLaneDirection, float &returnClosestRoadNormalLaneParameter, float &returnClosestRoadNormalLaneDistanceSquared, MAv4 &returnClosestRoadNormalLanePosition);
	float length();
	float reciprocalLength();
	MAv4 position();
	void coordinateFrame();
	float closestParameter();
	bool laterThanOriginSegment();
	unsigned int segmentIndex(float parameter);
	float segmentParameter(float parameter);
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	RoadNormalLaneSegmentClass& operator*();
	RoadNormalLaneSegmentClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	RoadNormalLaneJunctionExitSegmentClass& operator*();
	RoadNormalLaneJunctionExitSegmentClass* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SegmentTypeEnum& operator*();
	SegmentTypeEnum* operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_iterator();
	fixed_list_iterator();
	SegmentClass*& operator*();
	SegmentClass** operator->();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> >();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SegmentTypeEnum& operator*();
	SegmentTypeEnum* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	SegmentClass*& operator*();
	SegmentClass** operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	RoadNormalLaneSegmentClass& operator*();
	RoadNormalLaneSegmentClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	RoadNormalLaneJunctionExitSegmentClass& operator*();
	RoadNormalLaneJunctionExitSegmentClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

extern __vtbl_ptr_type AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass virtual table[10];
extern __vtbl_ptr_type AI::Civilian::Journey::RoadNormalLaneSegmentClass virtual table[10];
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;

fixed_list_node_pointers* fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(RoadNormalLaneSegmentClass &val);
fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass, 16, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> &rhs);
fixed_list_node_pointers* fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass, 16, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(RoadNormalLaneJunctionExitSegmentClass &val);
fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass, 16, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> &rhs);
void fuz::fixed_list<AI::Civilian::Journey::SegmentTypeEnum, 32, ri::fuz_container_failure_policy>::push_back(SegmentTypeEnum &val);
fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy>& fuz::fixed_list<AI::Civilian::Journey::SegmentTypeEnum, 32, ri::fuz_container_failure_policy>::operator=(fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> &rhs);
void fuz::fixed_list<AI::Civilian::Journey::SegmentClass *, 32, ri::fuz_container_failure_policy>::push_back(SegmentClass *&val);

#endif // PROJECTS_AI_DEV_AI_CIVILIAN_JOURNEY_AICIVILIANJOURNEY_H
