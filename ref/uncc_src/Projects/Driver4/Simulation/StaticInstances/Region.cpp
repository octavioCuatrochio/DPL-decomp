// STATUS: NOT STARTED

#include "Region.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void static_inst::Region::StartAnimatedObjects(uint32_t container_id) {
	uint32_t index;
	Instance *first;
	Instance *last;
	InstanceDataHeader *this;
	InstanceDataHeader *this;
	InstanceDataHeader *this;
}

void static_inst::Region::AnimateInstanceIfContinuous(Instance *inst, uint32_t index, uint32_t container_id) {
	AnimData *anim_obj_data;
	Region *this;
	uint32_t instance_index;
	unsigned int bit;
	Instance *this;
	uint16_t handle;
	unsigned int nContainerID;
	Instance *this;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	AnimData *this;
	RuntimeInstRef inst_ref;
	Handle h;
}

void static_inst::Region::Draw(DrawScene &draw_scene) {
	MAm4 *this;
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	QuadTree *this;
	InteriorFrustum frustum;
	MAm4 *this;
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	int d;
	MAv4 start_point;
	uint32_t start_room;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	DrawScene *this;
	uint32_t room_index;
}

void static_inst::Region::DrawThisAndKids(Node *node) {
	ELodType lod;
	MAreal nearest_point;
	QuadTree *this;
	QuadTree *this;
	uint32_t instance_base;
	uint32_t num_instances;
	Node *quad_tree;
	SubList *this;
	SubList *this;
	uint32_t i;
	uint32_t instance_index;
	QuadTree *this;
	Flags<4096> *this;
	unsigned int bit;
	QuadTree *this;
	uint32_t *c;
	uint32_t *c_end;
}

void static_inst::Region::NavigateInteriorPortals(uint32_t room_index, InteriorFrustum &frustum) {
	InteriorFrustum *this;
	SInteriorHeader *this;
	uint32 room_index;
	SInteriorRoom *room;
	SInteriorPortal *portal;
	MAm4 portal_corners;
	InteriorFrustum intersection;
	buffer<ri_detail::type_traits::type_with_alignment::impl<16>::type,128> boundingBoxData;
}

void static_inst::Region::DrawInteriorRooms() {
	uint32_t room_index;
	ELodType lod;
	uint32_t num_instance_indices;
	DrawScene *this;
	uint32_t room_index;
	uint32_t room_index;
	SInteriorHeader *this;
	uint32 room_index;
	uint32_t i;
	uint32_t instance_index;
	SInteriorHeader *this;
	uint32 room_index;
	uint32 index;
	Flags<4096> *this;
	unsigned int bit;
}

void static_inst::Region::DrawInstance(uint32_t instance_index, ELodType lod, MAreal nearest_point, uint32_t room_index) {
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	SLitStaticInstance lit_instance;
	uint128_t t2;
	uint128_t t1;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	ELodType lhs;
	MAreal lerp;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	uint16_t handle;
	unsigned int nContainerID;
	unsigned int nId;
	ELodType lhs;
}

bool static_inst::Region::FindInstancesThisAndKids(Node *node) {
	MAv3 *this;
	QuadTree *this;
	Node *node;
	float dim;
	float cell_zmax;
	float cell_xmax;
	float cell_zmin;
	float cell_xmin;
	QuadTree *this;
	QuadTree *this;
	Node *quad_tree;
	uint32_t instance_base;
	uint32_t num_instances;
	QuadTree *this;
	SubList *this;
	SubList *this;
	uint32_t i;
	uint32_t instance_index;
	MAm4 instance_to_world;
	MAreal dx;
	MAreal dz;
	MAreal dist_sq;
	QuadTree *this;
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	MAreal approximate_size;
	RuntimeInstRef inst_ref;
	QuadTree *this;
	QuadTree *this;
}

bool static_inst::Region::FindInstancesInInterior() {
	uint32_t instance_index;
	uint32_t i_end;
	InstanceDataHeader *this;
	MAm4 instance_to_world;
	MAreal dx;
	MAreal dz;
	MAreal dist_sq;
	Region *this;
	uint32_t instance_index;
	uint32_t index;
	InstanceDataHeader *this;
	RuntimeInstRef inst_ref;
}

MAm4 static_inst::Instance::GetRotationOnlyTransform() {
	float cos_a;
	float sin_a;
	MAv4 position;
	Instance *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal col0_0;
	MAreal col0_2;
	MAreal col2_2;
	MAm4 result;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

MAm4 SInteriorPortal::GetPortalCorners() {
	MAm4 *this;
	MAreal col0_0;
	MAreal col1_0;
	MAreal col2_0;
	MAreal col3_0;
	MAreal col0_1;
	MAreal col1_1;
	MAreal col2_1;
	MAreal col3_1;
	MAreal col0_2;
	MAreal col1_2;
	MAreal col2_2;
	MAreal col3_2;
	MAreal col3_2;
	MAreal col2_2;
	MAreal col1_2;
	MAreal col0_2;
	MAreal col3_1;
	MAreal col2_1;
	MAreal col1_1;
	MAreal col0_1;
	MAreal col3_0;
	MAreal col2_0;
	MAreal col1_0;
	MAreal col0_0;
	MAm4 result;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
	MAreal x;
	MAreal y;
	MAreal z;
	uint128_t t2;
	uint128_t t1;
}

uint32 SInteriorHeader::GetNextRoomPointIsIn(MAv4 &point, uint32 current_room) {
	MAv4 radius;
	uint32 room_index;
	uint32 c;
	MAm4 toCameraBoxSpace;
	MAv4 &v0;
	uint128_t t1;
	uint128_t t2;
	uint64_t x80000000twice;
	uint64_t tmp64;
	uint128_t tmp;
}

Region* static_inst::Region::Region() {
	RegionConfig *this;
}

void static_inst::Region::~Region(int __in_chrg) {}

void static_inst::Region::Initialise(RegionConfig &region_config) {
	RegionId &lhs;
	RegionId &lhs;
}

bool static_inst::Region::IsInFrustum(MAreal cell_size, Node *node, ELodType &lod, MAreal &nearest_point) {
	uint128_t t1;
	uint128_t t2;
}

bool static_inst::Region::FindInstances(MAv4ref where, MAreal radius, IFindInstances &find_results) {
	QuadTree *this;
}

void static_inst::Region::ReenableInstances() {}

void static_inst::RegionConfig::Clear() {}
