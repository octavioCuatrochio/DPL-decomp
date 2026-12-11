// STATUS: NOT STARTED

#include "sfxSkidmarks.h"

SRunTimeModelInstance sfx_skidmark::g_instance;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CVSkidmark::Step(MAv4ref position, MAv4ref ground_normal, MAv4 tangent) {
	MAreal segment_length;
	bool add_quads;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal max_distance;
	MAreal result;
	MAreal result;
	MAreal result;
	VertPair *degen;
}

void CVSkidmark::SetVertPair(uint32_t index, MAv4ref Lpos, MAv4ref Rpos, MAv4ref normal, MAreal U, MAv4ref colour) {
	int z;
	int y;
	int x;
	MAreal result;
	MAreal result;
	MAreal result;
	int z;
	int y;
	int x;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
}

void CVSkidmark::AddInitialQuad(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent) {
	VertPair *degen;
	MAreal U;
	CVSkidmark *this;
	CVSkidmark *this;
	CVSkidmark *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	CVSkidmark *this;
	uint128_t t1;
	uint128_t t2;
	CVSkidmark *this;
	CVSkidmark *this;
}

void CVSkidmark::ModifyLastQuad(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent, MAreal segment_length) {
	CVSkidmark *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	CVSkidmark *this;
	uint128_t t1;
	uint128_t t2;
}

void CVSkidmark::AddNewQuads(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent) {
	MAreal segment_length;
	bool direction_change;
	MAreal result;
	CVSkidmark *this;
	CVSkidmark *this;
	MAreal result;
	VertPair &last;
	CVSkidmark *this;
	CVSkidmark *this;
	VertPair *last;
	VertPair *degen;
	CVSkidmark *this;
	CVSkidmark *this;
	CVSkidmark *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	CVSkidmark *this;
	uint128_t t1;
	uint128_t t2;
	CVSkidmark *this;
	MAreal length;
	MAreal dummy;
	CVSkidmark *this;
	MAreal s;
	MAreal s;
	MAreal dummy;
	CVSkidmark *this;
	uint128_t t1;
	uint128_t t2;
	CVSkidmark *this;
	CVSkidmark *this;
}

void CVSkidmark::UpdateSkidModel() {
	SStripVertexPNTC vertices[600];
	SUpdateModel updater;
	uint32_t i;
	MAv4 pos0;
	MAv4 pos1;
	int z;
	int y;
	int x;
	uint128_t t1;
	uint128_t t2;
	int z;
	int y;
	int x;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
}

void sfx_skidmark::Vert::set(MAv4ref pos) {
	int x;
	int y;
	int z;
	MAreal result;
	MAreal result;
	MAreal result;
}

MAv4 sfx_skidmark::Vert::get() {
	int x;
	int y;
	int z;
	uint128_t t2;
	uint128_t t1;
}

CVSkidmark* CVSkidmark::CVSkidmark(PI_MODEL_HANDLE model_handle, CAutoPtr<IModelContainer,int> model_container) {
	uint128_t t1;
	uint128_t t2;
}

void CVSkidmark::Reset(bool clear_old_skids) {}

bool CVSkidmark::IsAvailable() {}

void CVSkidmark::StartMarking() {}

void CVSkidmark::StopMarking(bool fade_out) {}

void CVSkidmark::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {}

void CVSkidmark::SimulationStep(MAreal time) {}

void CVSkidmark::IncrementCounts() {}

MAv4 CVSkidmark::GetSkidColour() {
	uint128_t t2;
	uint128_t t1;
}

void CVSkidmark::GetVertPairPositions(MAv4ref position, MAv4ref ground_normal, MAv4ref tangent, MAv4 &Lposition, MAv4 &Rposition) {
	MAreal s;
	MAreal s;
	MAreal dummy;
}

void CVSkidmark::FillInDegenerate(VertPair *degen) {}

void CVSkidmark::NormaliseU(MAreal &current_u, VertPair &vert_pair) {
	MAreal vert_u;
}

void CVSkidmark::FadeTrailingEdge() {
	int i;
}

void _GLOBAL_$I$z__Projects_Driver4_Sfx_sfxSkidmarks.cppnEaaaa() {}
