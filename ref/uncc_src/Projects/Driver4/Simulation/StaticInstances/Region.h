// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_REGION_H
#define PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_REGION_H

struct SubList {
private:
	uint16 m_listbase_and_length;
	
public:
	SubList& operator=();
	SubList();
	SubList();
	uint32 Length();
	uint32 Base();
	void Set();
};

// warning: multiple differing types with the same name (size not equal)
struct Node {
	SubList m_instance_sublist;
	uint16 m_level;
	uint16 m_indexX;
	uint16 m_indexZ;
	short unsigned int m_quad[4];
};

struct SInteriorPortal {
	float m_corners[4][3];
	uint32 m_target_room;
	
	SInteriorPortal& operator=();
	SInteriorPortal();
	SInteriorPortal();
	MAm4 GetPortalCorners();
};

enum ERegionType {
	ERegionType_Normal = 0,
	ERegionType_Global = 1,
	ERegionType_Interior = 2,
	ERegionType_NumberOf = 3,
	ERegionType_Uninitialised = 4
};

struct InstanceState {
	TInstanceFlags m_disabled;
	InstanceDataHeader *m_instance_data;
};

struct Region {
private:
	RegionConfig m_config;
	ERegionType m_region_type;
	InstanceState m_instance_state;
	DrawScene *m_draw_scene;
	
public:
	Region& operator=();
	Region();
	Region();
	Region(Region*, int, void);
	void Initialise(RegionConfig &region_config);
	void Draw(DrawScene &draw_scene);
	void StartAnimatedObjects(uint32_t container_id);
	bool FindInstances(MAv4ref where, MAreal radius, IFindInstances &find_results);
	void ReenableInstances();
	bool Intersects(MAv4ref where, MAreal radius);
	MAv4 GetCentre();
	Instance& GetInstance();
	bool GetInstRef();
	bool GetRuntimeInstRef();
	RegionId GetRegionId();
	bool IsInterior();
	void DisableInstance();
	void EnableInstance();
	bool IsInstanceDisabled();
	bool IsInstanceSmashable();
	bool IsInstanceAnimateable();
	bool IsInstanceStatic();
private:
	void AnimateInstanceIfContinuous(Instance *inst, uint32_t index, uint32_t container_id);
	void DrawThisAndKids(Node *node);
	bool IsInFrustum(MAreal cell_size, Node *node, ELodType &lod, MAreal &nearest_point);
	void NavigateInteriorPortals(uint32_t room_index, InteriorFrustum &frustum);
	void DrawInteriorRooms();
	void DrawInstance(uint32_t instance_index, ELodType lod, MAreal nearest_point, uint32_t room_index);
	bool FindInstancesThisAndKids(Node *node);
	bool FindInstancesInInterior();
};

struct IFindInstances {
	__vtbl_ptr_type *$vf10251;
	
	IFindInstances& operator=();
	IFindInstances();
	IFindInstances();
	/* vtable[1] */ virtual IFindInstances(IFindInstances*, int, void);
	/* vtable[2] */ virtual bool AddResult();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void static_inst::Region::~Region(int __in_chrg);

#endif // PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_REGION_H
