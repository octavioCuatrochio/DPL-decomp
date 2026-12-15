// STATUS: PORTED (retest 2026-12-11: RESULT OK; earlier tester-gap notes resolved) untested: 0x284268 0x285c88 (reviewed vs asm)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/LightingEnvironment/LightingEnvironment.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LightingEnvironment/LightingEnvironment.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>

// ---------------------------------------------------------------------------------------------------------------
// helpers (PS2 32-bit integer maths, vector lanes)

static inline int le_sub32(int a, int b) {
	return (int)((uint32_t)a - (uint32_t)b);
}

static inline int le_add32(int a, int b) {
	return (int)((uint32_t)a + (uint32_t)b);
}

// bltzl + negu: |v| with 32-bit wraparound (INT_MIN stays INT_MIN)
static inline int le_abs32(int v) {
	if (v < 0) {
		v = (int)(0u - (uint32_t)v);
	}
	return v;
}

// grid cell index: (z * 7 + y) * 31 + x, 32-bit wraparound
static inline int le_grid_index(const WSGridLocation &l) {
	uint32_t i = (uint32_t)l.m_z * 7u + (uint32_t)l.m_y;
	i = i * 31u + (uint32_t)l.m_x;
	return (int)i;
}

// the inlined "diff < (16, 4, 16)" test of a world grid location against the grid centre
static inline bool le_in_grid(const WSGridLocation &l, const WSGridLocation &centre) {
	int dx = le_abs32(le_sub32(l.m_x, centre.m_x));
	int dy = le_abs32(le_sub32(l.m_y, centre.m_y));
	int dz = le_abs32(le_sub32(l.m_z, centre.m_z));
	bool in = false;
	if (dx < 0x10 && dy < 4) {
		in = dz < 0x10;
	}
	return in;
}

static inline void le_get4(float out[4], const void *v) {
	memcpy(out, v, 16);
}

static inline void le_set4(void *v, const float in[4]) {
	memcpy(v, in, 16);
}

static inline void le_zero4(void *v) {
	float z[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	memcpy(v, z, 16);
}

static inline float le_inv255() {
	return BITCAST(float, 0x3b808081u); // 1/255
}

// the inlined clear of the grid (memset + every sample invalid) used by Step/ResetGrid/SetEnvironmentConstants/OnDataEvent
static void le_clear_grid(LightingEnvironment *env) {
	memset(env->m_grid, 0xff, 0x1a47);
	for (lighting_env__Sample *s = env->m_sample_table; s != &env->m_zero_sample; s++) {
		s->m_is_valid = false;
	}
}

// inlined StackSample(const Sample &) conversion
static void le_to_stack_sample(StackSample &out, lighting_env__Sample &s) {
	float k = le_inv255();
	memcpy(&out.m_direction, &s.m_direction, 16);
	float c[4];
	c[0] = (float)s.m_colour.r * k;
	c[1] = (float)s.m_colour.g * k;
	c[2] = (float)s.m_colour.b * k;
	c[3] = (float)s.m_colour.a * k;
	le_set4(&out.m_colour, c);
	out.m_grid_location.m_x = s.m_grid_location.m_x;
	out.m_grid_location.m_y = s.m_grid_location.m_y;
	out.m_grid_location.m_z = s.m_grid_location.m_z;
	out.m_intensity = s.m_intensity;
	out.m_is_valid = s.m_is_valid;
}

// The finder / accessor objects have reference members (no constructor in dpl.h). They are built by copying a
// layout-identical prototype (references stored as pointers) through the implicit copy constructor, which also
// installs the PC vtable. Never destroyed: the PS2 inlines their (empty) destructors.
struct LightSourceFinderProto {
	void *vptr;
	struct __vtbl_ptr_type *__vtable;
	TLightSources *m_source;
	TLightVolumes *m_volumes;
	struct LightSourceFinderPred m_pred;
	struct MAv4 m_search_centre;
	unsigned int m_crc;
	bool m_is_night_time;
	bool m_sources_is_sorted;
	bool m_volumes_is_sorted;
};
static_assert(sizeof(LightSourceFinderProto) == sizeof(lighting_env__LightSourceFinder), "finder layout");

struct StreetLightAccessorProto {
	void *vptr;
	struct __vtbl_ptr_type *__vtable;
	ICollector *m_collector;
	struct static_inst__Region *m_region;
};
static_assert(sizeof(StreetLightAccessorProto) == sizeof(attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___), "accessor layout");

struct AlwaysTrueAccessorProto {
	void *vptr;
	struct __vtbl_ptr_type *__vtable;
	ICollector *m_collector;
	unsigned char m_pred;
};
static_assert(sizeof(AlwaysTrueAccessorProto) == sizeof(attractor__AccessorObject_attractor__pred__AlwaysTrue_), "accessor layout");

// ---------------------------------------------------------------------------------------------------------------
// SGI STL algorithms instantiated with LightSourceFinderPred (lhs.dist < rhs.dist):
// __introsort_loop (0x3b9e40 / 0x3ba820), __final_insertion_sort (0x3ba1e0 / 0x3bac98), __lower_bound (0x3bb5a0 / 0x3bb618)

static inline float le_key(const LightSource &l) {
	return l.m_2d_distSq_to_centre;
}

static inline float le_key(const LightVolume &v) {
	return v.m_3d_distSq_to_centre;
}

template <class T>
static inline bool le_less(const T &a, const T &b) {
	return le_key(a) < le_key(b);
}

template <class T>
static inline void le_copy(T &dst, const T &src) {
	memcpy((void *)&dst, (const void *)&src, sizeof(T));
}

template <class T>
static void le_push_heap(T *first, int holeIndex, int topIndex, const T &value) {
	int parent = (holeIndex - 1) / 2;
	while (holeIndex > topIndex && le_less(first[parent], value)) {
		le_copy(first[holeIndex], first[parent]);
		holeIndex = parent;
		parent = (holeIndex - 1) / 2;
	}
	le_copy(first[holeIndex], value);
}

template <class T>
static void le_adjust_heap(T *first, int holeIndex, int len, const T &value) {
	int topIndex = holeIndex;
	int secondChild = 2 * holeIndex + 2;
	while (secondChild < len) {
		if (le_less(first[secondChild], first[secondChild - 1])) {
			secondChild--;
		}
		le_copy(first[holeIndex], first[secondChild]);
		holeIndex = secondChild;
		secondChild = 2 * (secondChild + 1);
	}
	if (secondChild == len) {
		le_copy(first[holeIndex], first[secondChild - 1]);
		holeIndex = secondChild - 1;
	}
	le_push_heap(first, holeIndex, topIndex, value);
}

// __partial_sort(first, last, last): make_heap + sort_heap
template <class T>
static void le_partial_sort(T *first, T *last) {
	int len = (int)(last - first);
	if (len >= 2) {
		int parent = (len - 2) / 2;
		while (true) {
			T value;
			le_copy(value, first[parent]);
			le_adjust_heap(first, parent, len, value);
			if (parent == 0) {
				break;
			}
			parent--;
		}
	}
	while (last - first > 1) {
		--last;
		T value;
		le_copy(value, *last);
		le_copy(*last, *first);
		le_adjust_heap(first, 0, (int)(last - first), value);
	}
}

template <class T>
static T *le_median(T *a, T *b, T *c) {
	if (le_less(*a, *b)) {
		if (le_less(*b, *c)) {
			return b;
		}
		if (le_less(*a, *c)) {
			return c;
		}
		return a;
	}
	if (le_less(*a, *c)) {
		return a;
	}
	if (le_less(*b, *c)) {
		return c;
	}
	return b;
}

template <class T>
static T *le_unguarded_partition(T *first, T *last, const T &pivot) {
	while (true) {
		while (le_less(*first, pivot)) {
			++first;
		}
		--last;
		while (le_less(pivot, *last)) {
			--last;
		}
		if (!(first < last)) {
			return first;
		}
		T tmp;
		le_copy(tmp, *first);
		le_copy(*first, *last);
		le_copy(*last, tmp);
		++first;
	}
}

template <class T>
static void le_introsort_loop(T *first, T *last, int depth_limit) {
	while (last - first > 16) {
		if (depth_limit == 0) {
			le_partial_sort(first, last);
			return;
		}
		--depth_limit;
		T pivot;
		le_copy(pivot, *le_median(first, first + (last - first) / 2, last - 1));
		T *cut = le_unguarded_partition(first, last, pivot);
		le_introsort_loop(cut, last, depth_limit);
		last = cut;
	}
}

template <class T>
static void le_unguarded_linear_insert(T *last, const T &val) {
	T *next = last - 1;
	while (le_less(val, *next)) {
		le_copy(*last, *next);
		last = next;
		--next;
	}
	le_copy(*last, val);
}

template <class T>
static void le_insertion_sort(T *first, T *last) {
	if (first == last) {
		return;
	}
	for (T *i = first + 1; i != last; ++i) {
		T val;
		le_copy(val, *i);
		if (le_less(val, *first)) {
			for (T *p = i; p != first; --p) {
				le_copy(*p, *(p - 1));
			}
			le_copy(*first, val);
		} else {
			le_unguarded_linear_insert(i, val);
		}
	}
}

template <class T>
static void le_final_insertion_sort(T *first, T *last) {
	if (last - first > 16) {
		le_insertion_sort(first, first + 16);
		for (T *i = first + 16; i != last; ++i) {
			T val;
			le_copy(val, *i);
			le_unguarded_linear_insert(i, val);
		}
	} else {
		le_insertion_sort(first, last);
	}
}

// inlined std::sort(first, last, LightSourceFinderPred())
template <class T>
static void le_sort(T *first, T *last) {
	if (first != last) {
		int n = (int)(last - first);
		int k = 0;
		while (n != 1) {
			n = n >> 1;
			k++;
		}
		le_introsort_loop(first, last, k * 2);
		le_final_insertion_sort(first, last);
	}
}

template <class T>
static T *le_lower_bound(T *first, T *last, const float &val) {
	int len = (int)(last - first);
	while (len > 0) {
		int half = len >> 1;
		T *middle = first + half;
		if (le_key(*middle) < val) {
			first = middle + 1;
			len = len - half - 1;
		} else {
			len = half;
		}
	}
	return first;
}

// ---------------------------------------------------------------------------------------------------------------

// 0x284130 LightingEnvironment::LightingEnvironment
LightingEnvironment::LightingEnvironment() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// struct lighting_env__Sample *s;
	// struct link_lighting_env__Sample_ri__chain__impl__DefaultGroupId_ &what;
	le_zero4(&this->m_ambient_colour);
	this->m_is_night_time = false;
	this->m_light_source_crc = 0;
	this->m_light_source.m_size = 0;
	for (int i = 0; i < 20; i++) {
		this->m_dynamic_light[i].m_issue = 0;
	}
	this->m_light_volume.m_size = 0;
	this->m_dyn_lights_active = false;
	for (int i = 0; i < 255; i++) {
		lighting_env__Sample *s = &this->m_sample_table[i];
		s->m_prev = s;
		s->m_next = s;
	}
	this->m_zero_sample.m_prev = &this->m_zero_sample;
	this->m_zero_sample.m_next = &this->m_zero_sample;
	this->m_recent_access.m_prev = &this->m_recent_access;
	this->m_recent_access.m_next = &this->m_recent_access;
	for (lighting_env__Sample *s = this->m_sample_table; s != &this->m_zero_sample; s++) {
		s->m_is_valid = false;
		void_ri__chain__insert_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(this->m_recent_access, *s);
	}
	this->m_zero_sample.m_colour.a = 0xff;
	le_zero4(&this->m_zero_sample.m_direction);
	this->m_zero_sample.m_is_valid = true;
	this->m_zero_sample.m_colour.b = 0;
	this->m_zero_sample.m_colour.g = 0;
	this->m_zero_sample.m_colour.r = 0;
}

// 0x284268 LightingEnvironment::~LightingEnvironment
LightingEnvironment::~LightingEnvironment() {
	// locals in the PS2 build (incl. inlined callees):
	// struct LightingEnvironment *pToCopy;
	// struct LightingEnvironment *from;
	// struct LightingEnvironment *p;
	// struct IDataObserver *from;
	// size_t size;
	// int __in_chrg;
	static_cast<DataObservee_33_ *>((PropManager *)_7hamster_g_aSingletons[ESingletonType_PropManager])
		->UnregisterObserver(CAutoPtr_IDataObserver_int_{this});
	void_ri__chain__unlink_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(this->m_recent_access);
	void_ri__chain__unlink_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(this->m_zero_sample);
	lighting_env__Sample *s = &this->m_zero_sample;
	while (s != this->m_sample_table) {
		--s;
		void_ri__chain__unlink_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(*s);
	}
	// fixed_vector destructors (empty loops) and the deleting-destructor delete: nothing to do on the PC
}

// 0x2843b0 LightingEnvironment::GetGridCentre
struct WSGridLocation &LightingEnvironment::GetGridCentre(struct WSGridLocation &ws_grid_location) {
	// locals in the PS2 build (incl. inlined callees):
	// struct WSGridLocation &ws_grid_location;
	// MAreal result;
	GameCamera *camera = GameCamera::GetInstance();
	MAm4 camera_matrix = camera->GetCameraMatrix();
	float pos[4];
	le_get4(pos, &camera_matrix.m_Matrix.col[3]);
	le_set4(&this->m_centre, pos);
	ws_grid_location.m_x = (int)floorf(pos[0] * 0.25f);
	ws_grid_location.m_y = (int)floorf(pos[1] * 0.25f);
	ws_grid_location.m_z = (int)floorf(pos[2] * 0.25f);
	return ws_grid_location;
}

// 0x284470 LightingEnvironment::FindLightSources
bool LightingEnvironment::FindLightSources(struct WSGridLocation &grid_centre) {
	// locals in the PS2 build (incl. inlined callees):
	// struct lighting_env__LightSourceFinder finder;
	// struct WSGridLocation location;
	// uint128_t t1;
	// uint128_t t2;
	// size_t size;
	// struct Search search;
	// struct attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___ accessor;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	WSGridLocation location = grid_centre;
	float centre[4];
	centre[0] = (float)location.m_x * 4.0f;
	centre[1] = (float)location.m_y * 4.0f;
	centre[2] = (float)location.m_z * 4.0f;
	centre[3] = 1.0f;
	// clear() of both fixed_vectors (trivial element destructors)
	this->m_light_source.m_size = 0;
	this->m_light_volume.m_size = 0;

	alignas(16) unsigned char finder_proto_buf[sizeof(lighting_env__LightSourceFinder)] = {};
	LightSourceFinderProto *finder_proto = (LightSourceFinderProto *)finder_proto_buf;
	finder_proto->m_source = &this->m_light_source;
	finder_proto->m_volumes = &this->m_light_volume;
	le_set4(&finder_proto->m_search_centre, centre);
	finder_proto->m_crc = 0xffffffffu;
	finder_proto->m_is_night_time = this->m_is_night_time;
	finder_proto->m_sources_is_sorted = false;
	finder_proto->m_volumes_is_sorted = false;
	alignas(16) unsigned char finder_buf[sizeof(lighting_env__LightSourceFinder)];
	lighting_env__LightSourceFinder &finder = *new (finder_buf)
		lighting_env__LightSourceFinder(*reinterpret_cast<lighting_env__LightSourceFinder *>(finder_proto_buf));

	AttractorManager *attractors = (AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager];

	Search search;
	le_set4(&search.m_where, centre);
	search.m_type = EAttractorType_StreetLight;
	search.m_radius = 60.0f;
	search.m_search_static_structures = true;
	search.m_search_runtime_structures = false;
	alignas(16) unsigned char street_proto_buf[sizeof(attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___)] = {};
	StreetLightAccessorProto *street_proto = (StreetLightAccessorProto *)street_proto_buf;
	street_proto->m_collector = &finder;
	street_proto->m_region = nullptr;
	alignas(16) unsigned char street_buf[sizeof(attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___)];
	attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___ &street_accessor = *new (street_buf)
		attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___(
			*reinterpret_cast<attractor__AccessorObject_attractor__pred__IgnoreSmashed_SAttractorStreetLight___ *>(street_proto_buf));
	attractors->FindAttractors(search, street_accessor);

	search.m_type = EAttractorType_EnvironmentLight;
	le_set4(&search.m_where, centre);
	search.m_radius = 200.0f;
	search.m_search_static_structures = true;
	search.m_search_runtime_structures = false;
	alignas(16) unsigned char env_proto_buf[sizeof(attractor__AccessorObject_attractor__pred__AlwaysTrue_)] = {};
	AlwaysTrueAccessorProto *env_proto = (AlwaysTrueAccessorProto *)env_proto_buf;
	env_proto->m_collector = &finder;
	alignas(16) unsigned char env_buf[sizeof(attractor__AccessorObject_attractor__pred__AlwaysTrue_)];
	attractor__AccessorObject_attractor__pred__AlwaysTrue_ &env_accessor = *new (env_buf)
		attractor__AccessorObject_attractor__pred__AlwaysTrue_(
			*reinterpret_cast<attractor__AccessorObject_attractor__pred__AlwaysTrue_ *>(env_proto_buf));
	attractors->FindAttractors(search, env_accessor);

	bool changed = this->m_light_source_crc != finder.m_crc;
	if (changed) {
		this->m_light_source_crc = finder.m_crc;
	}
	return changed;
}

// 0x2846c0 LightingEnvironment::Step
void LightingEnvironment::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct WSGridLocation new_grid_centre;
	// struct WSGridLocation diff;
	// struct WSGridLocation &grid_centre;
	// struct lighting_env__Sample *s_end;
	// struct lighting_env__Sample *s;
	// struct LightSource *l;
	// struct LightSource *light;
	// uint32_t issue;
	WSGridLocation new_grid_centre;
	this->GetGridCentre(new_grid_centre);
	WSGridLocation diff;
	diff.m_x = le_abs32(le_sub32(new_grid_centre.m_x, this->m_grid_centre.m_x));
	diff.m_y = le_abs32(le_sub32(new_grid_centre.m_y, this->m_grid_centre.m_y));
	diff.m_z = le_abs32(le_sub32(new_grid_centre.m_z, this->m_grid_centre.m_z));
	if (diff.m_x > 0 || diff.m_y > 0 || diff.m_z > 0) {
		bool sources_changed = this->FindLightSources(new_grid_centre);
		if (!sources_changed && diff.m_x < 0x20 && diff.m_y < 8 && diff.m_z < 0x20) {
			this->ReCentreGrid(new_grid_centre);
		} else {
			le_clear_grid(this);
			this->m_grid_centre = new_grid_centre;
		}
	}
	this->m_dyn_lights_active = false;
	for (LightSource *l = this->m_dynamic_light; l != this->m_dynamic_light + 20; l++) {
		if (l->m_power == 0.0f) {
			continue;
		}
		this->m_dyn_lights_active = true;
		float power = l->m_power - l->m_decay;
		l->m_power = power;
		if (power <= 0.0f) {
			Handle__10_33240 handle;
			handle.m_light = l;
			handle.m_issue = l->m_issue;
			this->DeleteLight(handle);
		}
	}
}

// 0x284898 LightingEnvironment::ReCentreGrid
void LightingEnvironment::ReCentreGrid(struct WSGridLocation &grid_centre) {
	// locals in the PS2 build (incl. inlined callees):
	// struct lighting_env__Sample *s;
	// struct lighting_env__Sample *s_end;
	// struct WSGridLocation ws_location;
	// struct WSGridLocation location;
	// struct WSGridLocation &grid_centre;
	// struct WSGridLocation diff;
	// struct WSGridLocation &rhs;
	// GridIndex index;
	for (lighting_env__Sample *s = this->m_sample_table; s != &this->m_zero_sample; s++) {
		if (!s->m_is_valid) {
			continue;
		}
		WSGridLocation ws_location;
		ws_location.m_x = le_add32(this->m_grid_centre.m_x, (int)s->m_grid_location.m_x);
		ws_location.m_y = le_add32(this->m_grid_centre.m_y, (int)s->m_grid_location.m_y);
		ws_location.m_z = le_add32(this->m_grid_centre.m_z, (int)s->m_grid_location.m_z);
		if (!le_in_grid(ws_location, grid_centre)) {
			WSGridLocation location = ws_location;
			this->GetWSGridLocationModulus(location, location);
			this->m_grid[le_grid_index(location)] = 0xff;
			s->m_is_valid = false;
		} else {
			s->m_grid_location.m_x = (GridCoord)le_sub32(ws_location.m_x, grid_centre.m_x);
			s->m_grid_location.m_y = (GridCoord)le_sub32(ws_location.m_y, grid_centre.m_y);
			s->m_grid_location.m_z = (GridCoord)le_sub32(ws_location.m_z, grid_centre.m_z);
		}
	}
	this->m_grid_centre = grid_centre;
}

// 0x284a98 LightingEnvironment::Illuminate
struct Illumination &LightingEnvironment::Illuminate(MAv4ref where, struct Illumination &illumination) {
	// locals in the PS2 build (incl. inlined callees):
	// struct WSGridLocation ws_grid_where;
	// MAreal result;
	// struct WSGridLocation location;
	// struct WSGridLocation diff;
	// struct lighting_env__Sample sample;
	// uint128_t t1;
	// uint128_t t2;
	memcpy(&illumination.m_ambient_colour, &this->m_ambient_colour, 16);
	bool lit = false;
	if (this->m_light_source.m_size != 0 || this->m_dyn_lights_active) {
		float w[4];
		le_get4(w, &where.m_Vector);
		WSGridLocation ws_grid_where;
		ws_grid_where.m_x = (int)floorf(w[0] * 0.25f);
		ws_grid_where.m_y = (int)floorf(w[1] * 0.25f);
		ws_grid_where.m_z = (int)floorf(w[2] * 0.25f);
		lit = le_in_grid(ws_grid_where, this->m_grid_centre);
	}
	if (lit) {
		lighting_env__Sample sample;
		sample.m_next = &sample;
		sample.m_prev = &sample;
		this->BlendedSample(where, sample);
		float k = le_inv255();
		memcpy(&illumination.m_direction, &sample.m_direction, 16);
		float c[4];
		c[0] = (float)sample.m_colour.r * k;
		c[1] = (float)sample.m_colour.g * k;
		c[2] = (float)sample.m_colour.b * k;
		c[3] = (float)sample.m_colour.a * k;
		le_set4(&illumination.m_directional_colour, c);
		void_ri__chain__unlink_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(sample);
	} else {
		le_zero4(&illumination.m_directional_colour);
		le_zero4(&illumination.m_direction);
	}
	if (this->m_light_volume.m_size != 0) {
		this->ApplyLightVolumes(illumination, where);
	}
	return illumination;
}

// 0x284cd0 LightingEnvironment::UpdateLight
void LightingEnvironment::UpdateLight(struct Handle__10_33240 handle, struct DynamicLightSettings &new_settings) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle__10_33240 handle;
	// MAreal result;
	// MAreal radius;
	// MAreal decay_time;
	// inlined IsValidHandle
	bool valid = false;
	if (handle.m_light != nullptr) {
		valid = handle.m_light->m_issue == handle.m_issue;
	}
	if (!valid) {
		return;
	}
	LightSource *light = handle.m_light;
	memcpy(&light->m_position, &new_settings.m_position, 16);
	float c[4];
	le_get4(c, &new_settings.m_colour);
	light->m_colour.r = (uint8_t)(int)(c[0] * 255.0f);
	light->m_colour.g = (uint8_t)(int)(c[1] * 255.0f);
	light->m_colour.b = (uint8_t)(int)(c[2] * 255.0f);
	light->m_colour.a = (uint8_t)(int)(c[3] * 255.0f);
	light->m_power = new_settings.m_power;
	float radius = new_settings.m_radius;
	float radiusSq = radius * radius;
	light->m_max_radiusSq = radiusSq;
	// PS2 FPU: sqrt.s of a negative operand returns sqrt(|x|)
	float a = (sqrtf(fabsf(radiusSq + radius * 4.0f)) - radius) * 0.5f;
	light->m_falloff_constant_a = a;
	light->m_falloff_constant_b = 1.0f - 1.0f / a;
	float decay_time = new_settings.m_decay_time;
	if (decay_time == 0.0f) {
		light->m_decay = 0.0f;
	} else {
		light->m_decay = light->m_power / (decay_time * 120.0f);
	}
	this->m_dyn_lights_active = true;
}

// 0x284e68 LightingEnvironment::BlendedSample
struct lighting_env__Sample &LightingEnvironment::BlendedSample(MAv4ref where, struct lighting_env__Sample &sample) {
	// locals in the PS2 build (incl. inlined callees):
	// struct StackSample result;
	// MAreal blend_out;
	// MAreal dx;
	// MAreal dy;
	// MAreal dz;
	// MAreal x;
	// MAreal y;
	// MAreal z;
	// int grid_x;
	// int grid_y;
	// int grid_z;
	// MAreal weight_x;
	// MAreal weight_y;
	// MAreal weight_z;
	// struct StackSample s000;
	// struct StackSample s001;
	// struct StackSample s010;
	// struct StackSample s011;
	// struct StackSample s100;
	// struct StackSample s101;
	// struct StackSample s110;
	// struct StackSample s111;
	// struct StackSample zero_sample;
	// MAreal result;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal t;
	float w[4];
	le_get4(w, &where.m_Vector);
	StackSample result;
	memset((void *)&result, 0, sizeof(result)); // PS2: grid/valid of the Lerp result are stack garbage
	if (this->m_light_source.m_size == 0) {
		le_to_stack_sample(result, this->m_zero_sample);
	} else {
		float c[4];
		le_get4(c, &this->m_centre);
		float dx = 60.0f - fabsf(w[0] - c[0]);
		float dy = 12.0f - fabsf(w[1] - c[1]);
		float dz = 60.0f - fabsf(w[2] - c[2]);
		if (dx < 0.0f || dy < 0.0f || dz < 0.0f) {
			void_ri__chain__insert_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(this->m_zero_sample, sample);
			memcpy(&sample.m_direction, &this->m_zero_sample.m_direction, 16);
			sample.m_colour = this->m_zero_sample.m_colour;
			sample.m_grid_location.m_x = this->m_zero_sample.m_grid_location.m_x;
			sample.m_grid_location.m_y = this->m_zero_sample.m_grid_location.m_y;
			sample.m_grid_location.m_z = this->m_zero_sample.m_grid_location.m_z;
			sample.m_intensity = this->m_zero_sample.m_intensity;
			sample.m_is_valid = this->m_zero_sample.m_is_valid;
			return sample;
		}
		float blend_out = 0.0f;
		if (dx < 10.0f) {
			blend_out = 1.0f - dx * BITCAST(float, 0x3dcccccdu);
		} else if (dy < 4.0f) {
			blend_out = 1.0f - dy * 0.25f;
		} else if (dz < 10.0f) {
			blend_out = 1.0f - dz * BITCAST(float, 0x3dcccccdu);
		}
		float x = w[0] * 0.25f;
		float y = w[1] * 0.25f;
		float z = w[2] * 0.25f;
		int grid_x = (int)floorf(x);
		int grid_y = (int)floorf(y);
		int grid_z = (int)floorf(z);
		float weight_x = x - (float)grid_x;
		float weight_y = y - (float)grid_y;
		float weight_z = z - (float)grid_z;
		int grid_x1 = le_add32(grid_x, 1);
		int grid_y1 = le_add32(grid_y, 1);
		int grid_z1 = le_add32(grid_z, 1);
		StackSample s000, s100, s010, s110, s001, s101, s011, s111, zero_sample;
		le_to_stack_sample(s000, this->GetSample(grid_x, grid_y, grid_z));
		le_to_stack_sample(s100, this->GetSample(grid_x1, grid_y, grid_z));
		le_to_stack_sample(s010, this->GetSample(grid_x, grid_y1, grid_z));
		le_to_stack_sample(s110, this->GetSample(grid_x1, grid_y1, grid_z));
		le_to_stack_sample(s001, this->GetSample(grid_x, grid_y, grid_z1));
		le_to_stack_sample(s101, this->GetSample(grid_x1, grid_y, grid_z1));
		le_to_stack_sample(s011, this->GetSample(grid_x, grid_y1, grid_z1));
		le_to_stack_sample(s111, this->GetSample(grid_x1, grid_y1, grid_z1));
		le_to_stack_sample(zero_sample, this->m_zero_sample);
		StackSample &a = this->Lerp(s000, weight_x, s000, s100);
		StackSample &b = this->Lerp(s010, weight_x, s010, s110);
		StackSample &ab = this->Lerp(s000, weight_y, a, b);
		StackSample &d = this->Lerp(s001, weight_x, s001, s101);
		StackSample &e = this->Lerp(s011, weight_x, s011, s111);
		StackSample &de = this->Lerp(s001, weight_y, d, e);
		StackSample &blended = this->Lerp(s000, weight_z, ab, de);
		this->Lerp(result, blend_out, blended, zero_sample);
	}
	if (this->m_dyn_lights_active) {
		this->AddInfluenceFromDynamicLights(where, result);
	}
	float v[4];
	le_get4(v, &result.m_direction);
	float lenSq = ((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]) + v[3] * v[3];
	if (!(lenSq < BITCAST(float, 0x2edbe6feu))) {
		float len3Sq = (v[0] * v[0] + v[1] * v[1]) + v[2] * v[2];
		float q = 1.0f / sqrtf(len3Sq); // vrsqrt
		v[0] = v[0] * q;
		v[1] = v[1] * q;
		v[2] = v[2] * q;
		v[3] = v[3] * q;
		le_set4(&result.m_direction, v);
	}
	float col[4];
	le_get4(col, &result.m_colour);
	col[3] = 1.0f;
	le_set4(&result.m_colour, col);
	sample = result;
	return sample;
}

// 0x2859c0 LightingEnvironment::GetSample
struct lighting_env__Sample &LightingEnvironment::GetSample(int x, int y, int z) {
	// locals in the PS2 build (incl. inlined callees):
	// struct WSGridLocation location;
	// GridIndex index;
	// struct WSGridLocation diff;
	// SampleIndex sample_index;
	// struct StackSample sam;
	// struct WSGridLocation sample_location;
	// uint128_t t1;
	// uint128_t t2;
	WSGridLocation location;
	location.m_x = x;
	location.m_y = y;
	location.m_z = z;
	if (!le_in_grid(location, this->m_grid_centre)) {
		return this->m_zero_sample;
	}
	WSGridLocation modulus = location;
	this->GetWSGridLocationModulus(modulus, modulus);
	int index = le_grid_index(modulus);
	unsigned char &cell = this->m_grid[index];
	if (cell == 0xff) {
		// least recently used sample
		lighting_env__Sample *s = (lighting_env__Sample *)this->m_recent_access.m_prev;
		uint32_t byte_offset = (uint32_t)((uintptr_t)s - (uintptr_t)this->m_sample_table);
		uint8_t sample_index = (uint8_t)((int)(byte_offset * 0xaaaaaaabu) >> 4);
		if (s->m_is_valid) {
			WSGridLocation sample_location;
			sample_location.m_x = le_add32(this->m_grid_centre.m_x, (int)s->m_grid_location.m_x);
			sample_location.m_y = le_add32(this->m_grid_centre.m_y, (int)s->m_grid_location.m_y);
			sample_location.m_z = le_add32(this->m_grid_centre.m_z, (int)s->m_grid_location.m_z);
			WSGridLocation old_cell = sample_location;
			this->GetWSGridLocationModulus(old_cell, old_cell);
			this->m_grid[le_grid_index(old_cell)] = cell;
			s->m_is_valid = false;
		}
		float where[4];
		where[0] = (float)location.m_x * 4.0f;
		where[1] = (float)location.m_y * 4.0f;
		where[2] = (float)location.m_z * 4.0f;
		where[3] = 1.0f;
		MAv4 where_v;
		le_set4(&where_v, where);
		StackSample sam;
		memset((void *)&sam, 0, sizeof(sam)); // PS2: m_is_valid is stack garbage (overwritten below)
		LightSource *first = (LightSource *)this->m_light_source.m_array;
		this->TakeSample(where_v, sam, first, first + this->m_light_source.m_size);
		*s = sam;
		cell = sample_index;
		s->m_is_valid = true;
	}
	lighting_env__Sample &result = this->m_sample_table[this->m_grid[index]];
	void_ri__chain__insert_lighting_env__Sample__ri__chain__impl__DefaultGroupId_(*this->m_recent_access.m_next, result);
	return result;
}

// 0x285c88 LightingEnvironment::TakeSample
bool LightingEnvironment::TakeSample(MAv4ref where, struct StackSample &sample, struct LightSource *first, struct LightSource *last) {
	// locals in the PS2 build (incl. inlined callees):
	// bool was_lit;
	// struct WSGridLocation ws_grid_where;
	// MAreal light_count;
	// MAreal total_intensity;
	// struct LightSource *l;
	// struct MAv4 light_direction;
	// MAreal result;
	// MAreal dist;
	// MAreal s;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	float w[4];
	le_get4(w, &where.m_Vector);
	le_zero4(&sample.m_colour);
	le_zero4(&sample.m_direction);
	sample.m_intensity = 0.0f;
	bool was_lit = false;
	if (first != last) {
		const float eps = BITCAST(float, 0x3727c5acu); // 1e-5
		float total_intensity = sample.m_intensity;
		float zero = total_intensity;
		float light_count = total_intensity;
		float k = le_inv255();
		for (LightSource *l = first; l != last; l++) {
			float power = l->m_power;
			if (power == zero) {
				continue;
			}
			float p[4];
			le_get4(p, &l->m_position);
			float t0 = p[0] - w[0];
			float t1 = p[1] - w[1];
			float t2 = p[2] - w[2];
			float distSq = (t0 * t0 + t1 * t1) + t2 * t2;
			if (l->m_max_radiusSq < distSq) {
				continue;
			}
			float light_direction[4];
			light_direction[0] = w[0] - p[0];
			light_direction[1] = w[1] - p[1];
			light_direction[2] = w[2] - p[2];
			light_direction[3] = w[3] - p[3];
			float dsq = ((light_direction[0] * light_direction[0] + light_direction[1] * light_direction[1]) +
			             light_direction[2] * light_direction[2]) + 0.0f * 0.0f;
			was_lit = true;
			float dist = sqrtf(dsq);
			float s = power * (1.0f / (dist + l->m_falloff_constant_a) + l->m_falloff_constant_b);
			s = (zero < s) ? s : zero; // max.s
			float dir[4];
			if (dist < eps) {
				dir[0] = 0.0f;
				dir[1] = 0.0f;
				dir[2] = 0.0f;
				dir[3] = 0.0f;
			} else {
				float inv = 1.0f / dist;
				dir[0] = light_direction[0] * inv;
				dir[1] = light_direction[1] * inv;
				dir[2] = light_direction[2] * inv;
				dir[3] = light_direction[3] * inv;
			}
			float sd[4];
			le_get4(sd, &sample.m_direction);
			sd[0] = sd[0] + dir[0] * s;
			sd[1] = sd[1] + dir[1] * s;
			sd[2] = sd[2] + dir[2] * s;
			sd[3] = sd[3] + dir[3] * s;
			le_set4(&sample.m_direction, sd);
			sample.m_intensity = sample.m_intensity + s;
			total_intensity = total_intensity + s;
			light_count = light_count + 1.0f;
			SColour32 colour = ri__operator_(l->m_colour, s);
			float sc[4];
			le_get4(sc, &sample.m_colour);
			sc[0] = sc[0] + (float)colour.r * k;
			sc[1] = sc[1] + (float)colour.g * k;
			sc[2] = sc[2] + (float)colour.b * k;
			sc[3] = sc[3] + (float)colour.a * k;
			le_set4(&sample.m_colour, sc);
		}
		if (eps < total_intensity) {
			sample.m_intensity = sample.m_intensity / light_count;
			float inv = 1.0f / total_intensity;
			float sd[4];
			le_get4(sd, &sample.m_direction);
			sd[0] = sd[0] * inv;
			sd[1] = sd[1] * inv;
			sd[2] = sd[2] * inv;
			sd[3] = sd[3] * inv;
			le_set4(&sample.m_direction, sd);
		} else {
			le_zero4(&sample.m_direction);
			sample.m_intensity = 0.0f;
		}
	}
	WSGridLocation ws_grid_where;
	ws_grid_where.m_x = (int)floorf(w[0] * 0.25f);
	ws_grid_where.m_y = (int)floorf(w[1] * 0.25f);
	ws_grid_where.m_z = (int)floorf(w[2] * 0.25f);
	sample.m_grid_location.m_z = (GridCoord)le_sub32(ws_grid_where.m_z, this->m_grid_centre.m_z);
	float col[4];
	le_get4(col, &sample.m_colour);
	col[3] = 1.0f;
	le_set4(&sample.m_colour, col);
	float dir[4];
	le_get4(dir, &sample.m_direction);
	dir[3] = 0.0f;
	le_set4(&sample.m_direction, dir);
	sample.m_grid_location.m_x = (GridCoord)le_sub32(ws_grid_where.m_x, this->m_grid_centre.m_x);
	sample.m_grid_location.m_y = (GridCoord)le_sub32(ws_grid_where.m_y, this->m_grid_centre.m_y);
	return was_lit;
}

// 0x286060 LightingEnvironment::ApplyLightVolumes
void LightingEnvironment::ApplyLightVolumes(struct Illumination &illumination, MAv4ref where) {
	// locals in the PS2 build (incl. inlined callees):
	// float contrib;
	// struct LightVolume *v;
	// size_t index;
	// struct MAv4 to_volume_scaled;
	// float scaled_dist;
	// float t;
	// int i;
	// MAint i;
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// MAreal dummy;
	float w[4];
	le_get4(w, &where.m_Vector);
	le_zero4(&illumination.m_ambient_colour);
	float contrib = 0.0f;
	float k = le_inv255();
	LightVolume *v = (LightVolume *)this->m_light_volume.m_array;
	LightVolume *v_end = v + this->m_light_volume.m_size;
	for (; v != v_end; v++) {
		float c0[4], c1[4], c2[4], c3[4];
		le_get4(c0, &v->m_volume_to_unitcell.m_Matrix.col[0]);
		le_get4(c1, &v->m_volume_to_unitcell.m_Matrix.col[1]);
		le_get4(c2, &v->m_volume_to_unitcell.m_Matrix.col[2]);
		le_get4(c3, &v->m_volume_to_unitcell.m_Matrix.col[3]);
		float to_volume_scaled[4];
		for (int i = 0; i < 4; i++) {
			to_volume_scaled[i] = ((c0[i] * w[0] + c1[i] * w[1]) + c2[i] * w[2]) + c3[i] * w[3];
		}
		float scaled_dist = 0.0f;
		for (int i = 0; i < 3; i++) {
			float a = fabsf(to_volume_scaled[i]);
			scaled_dist = (scaled_dist < a) ? a : scaled_dist; // max.s
		}
		if (BITCAST(float, 0x3f866666u) < scaled_dist) { // 1.05
			continue;
		}
		float colour[4];
		colour[0] = (float)v->m_ambient.r * k;
		colour[1] = (float)v->m_ambient.g * k;
		colour[2] = (float)v->m_ambient.b * k;
		colour[3] = (float)v->m_ambient.a * k;
		float amb[4];
		le_get4(amb, &illumination.m_ambient_colour);
		if (scaled_dist < BITCAST(float, 0x3f733333u)) { // 0.95
			contrib = contrib + 1.0f;
			for (int i = 0; i < 4; i++) {
				amb[i] = amb[i] + colour[i];
			}
		} else {
			float t = ((scaled_dist + BITCAST(float, 0x3d4ccccdu)) - 1.0f) * 10.0f; // 0.05
			t = (t < 1.0f) ? t : 1.0f;                                              // min.s
			t = (0.0f < t) ? t : 0.0f;                                              // max.s
			t = 1.0f - t;
			for (int i = 0; i < 4; i++) {
				amb[i] = amb[i] + colour[i] * t;
			}
			contrib = contrib + t;
		}
		le_set4(&illumination.m_ambient_colour, amb);
	}
	if (contrib < BITCAST(float, 0x3727c5acu)) { // 1e-5
		memcpy(&illumination.m_ambient_colour, &this->m_ambient_colour, 16);
	} else if (contrib < 1.0f) {
		float base[4], amb[4];
		le_get4(base, &this->m_ambient_colour);
		le_get4(amb, &illumination.m_ambient_colour);
		for (int i = 0; i < 4; i++) {
			amb[i] = base[i] + (amb[i] - base[i]) * contrib;
		}
		le_set4(&illumination.m_ambient_colour, amb);
	} else {
		float inv = 1.0f / contrib;
		float amb[4];
		le_get4(amb, &illumination.m_ambient_colour);
		for (int i = 0; i < 4; i++) {
			amb[i] = amb[i] * inv;
		}
		le_set4(&illumination.m_ambient_colour, amb);
	}
}

// 0x286318 lighting_env::LightSourceFinder::AddResult
void lighting_env__LightSourceFinder::AddResult(struct attractor__Base &attractor, MAreal distSq_2d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct attractor__Base &rhs;
	// struct LightSource *__first;
	// int __n;
	// int __k;
	// size_t index;
	// struct MAm4 orientation;
	// MAreal distSq_3d;
	// struct LightVolume *__first;
	uint32_t type = (uint32_t)attractor.m_flags >> 10;
	if (type == EAttractorType_StreetLight) {
		if (!this->m_is_night_time) {
			if (attractor.GetSubType() != EAttractorSubType_StreetLight_Inside) {
				return;
			}
		}
		SAttractorStreetLight &streetlight = reinterpret_cast<SAttractorStreetLight &>(attractor);
		TLightSources &sources = this->m_source;
		if (sources.m_size != 20) {
			LightSource source = this->GetLightSource(streetlight, distSq_2d);
			LightSource *arr = (LightSource *)this->m_source.m_array;
			le_copy(arr[this->m_source.m_size], source);
			this->m_source.m_size = this->m_source.m_size + 1;
			return;
		}
		if (!this->m_sources_is_sorted) {
			LightSource *first = (LightSource *)sources.m_array;
			le_sort(first, first + 20);
			this->m_sources_is_sorted = true;
		}
		LightSource *arr = (LightSource *)this->m_source.m_array;
		size_t new_size = this->m_source.m_size - 1;
		if (distSq_2d < arr[new_size].m_2d_distSq_to_centre) {
			this->m_source.m_size = new_size;
			LightSource *at = le_lower_bound(arr, arr + this->m_source.m_size, distSq_2d);
			LightSource source = this->GetLightSource(streetlight, distSq_2d);
			this->m_source.insert(at, source);
		}
		return;
	}
	if (type == EAttractorType_EnvironmentLight) {
		// SAttractorEnvironmentLight: Base, CubeVolume at +8, Colour at +0x10
		attractor__CubeVolume *volume = reinterpret_cast<attractor__CubeVolume *>(&attractor + 1);
		attractor__Colour *colour_attr = reinterpret_cast<attractor__Colour *>(&attractor + 2);
		MAv4 position = attractor.GetPosition();
		MAv4 radius = volume->GetAxisLengths();
		MAm4 orientation = volume->m_orientation.GetRotation();
		MAv4 colour = colour_attr->GetColour();
		float p[4], c[4];
		le_get4(p, &position);
		le_get4(c, &this->m_search_centre);
		float tc[4] = {p[0] - c[0], p[1] - c[1], p[2] - c[2], p[3] - c[3]};
		MAv4 to_centre;
		le_set4(&to_centre, tc);
		float distSq_3d = this->FindDistanceSq(orientation, radius, to_centre);
		TLightVolumes &volumes = this->m_volumes;
		if (volumes.m_size != 5) {
			LightVolume light_volume = this->GetLightVolume(orientation, radius, position, colour, distSq_3d);
			LightVolume *arr = (LightVolume *)this->m_volumes.m_array;
			le_copy(arr[this->m_volumes.m_size], light_volume);
			this->m_volumes.m_size = this->m_volumes.m_size + 1;
			return;
		}
		if (!this->m_volumes_is_sorted) {
			LightVolume *first = (LightVolume *)volumes.m_array;
			le_sort(first, first + 5);
			this->m_volumes_is_sorted = true;
		}
		LightVolume *arr = (LightVolume *)this->m_volumes.m_array;
		size_t new_size = this->m_volumes.m_size - 1;
		if (distSq_3d < arr[new_size].m_3d_distSq_to_centre) {
			this->m_volumes.m_size = new_size;
			LightVolume *at = le_lower_bound(arr, arr + this->m_volumes.m_size, distSq_3d);
			LightVolume light_volume = this->GetLightVolume(orientation, radius, position, colour, distSq_3d);
			this->m_volumes.insert(at, light_volume);
		}
	}
}

// 0x286700 lighting_env::LightSourceFinder::FindDistanceSq
MAreal lighting_env__LightSourceFinder::FindDistanceSq(MAm4ref orientation, MAv4ref radius, MAv4ref to_centre) {
	// locals in the PS2 build (incl. inlined callees):
	// float dist[3];
	// float distSq;
	// MAreal result;
	// int i;
	// float d;
	// MAint i;
	float t[4], r[4];
	le_get4(t, &to_centre.m_Vector);
	le_get4(r, &radius.m_Vector);
	float dist[3];
	for (int i = 0; i < 3; i++) {
		float col[4];
		le_get4(col, &orientation.m_Matrix.col[i]);
		dist[i] = fabsf((col[0] * t[0] + col[1] * t[1]) + col[2] * t[2]);
	}
	float distSq = 0.0f;
	for (int i = 0; i < 3; i++) {
		float d = dist[i] - r[i];
		if (0.0f < d) {
			distSq = distSq + d * d;
		}
	}
	return distSq;
}

// 0x2867c8 lighting_env::LightSourceFinder::GetLightSource
struct LightSource lighting_env__LightSourceFinder::GetLightSource(struct SAttractorStreetLight &streetlight, MAreal distSq_2d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct LightSource source;
	// MAreal result;
	// MAreal radius;
	LightSource source;
	memset((void *)&source, 0, sizeof(source));
	source.m_issue = 0;
	source.m_position = streetlight.m_base.GetPosition();
	MAv4 colour_v = streetlight.m_light_colour.GetColour();
	float colour[4];
	le_get4(colour, &colour_v);
	float radius = _12lighting_env_g_light_radius;
	float radiusSq = radius * radius;
	source.m_2d_distSq_to_centre = distSq_2d;
	source.m_power = _12lighting_env_g_light_power;
	source.m_max_radiusSq = radiusSq;
	source.m_decay = 0.0f;
	source.m_colour.r = (uint8_t)(int)(colour[0] * 255.0f);
	source.m_colour.b = (uint8_t)(int)(colour[2] * 255.0f);
	source.m_colour.g = (uint8_t)(int)(colour[1] * 255.0f);
	source.m_colour.a = (uint8_t)(int)(colour[3] * 255.0f);
	// PS2 FPU: sqrt.s of a negative operand returns sqrt(|x|)
	float a = (sqrtf(fabsf(radiusSq + radius * 4.0f)) - radius) * 0.5f;
	source.m_falloff_constant_a = a;
	source.m_falloff_constant_b = 1.0f - 1.0f / a;
	this->m_crc = unsigned_int_ri_detail__crc2_void_(&source, 0x10, this->m_crc);
	return source;
}

// 0x286940 lighting_env::LightSourceFinder::GetLightVolume
struct LightVolume lighting_env__LightSourceFinder::GetLightVolume(MAm4ref orientation, MAv4ref radius, MAv4ref position, MAv4ref colour, float distSq_3d) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 unitcell_to_volume;
	// struct LightVolume volume;
	// MAreal result;
	// MAreal dummy;
	float r[4];
	le_get4(r, &radius.m_Vector);
	MAm4 unitcell_to_volume;
	for (int i = 0; i < 3; i++) {
		float col[4];
		le_get4(col, &orientation.m_Matrix.col[i]);
		for (int j = 0; j < 4; j++) {
			col[j] = col[j] * r[i];
		}
		le_set4(&unitcell_to_volume.m_Matrix.col[i], col);
	}
	memcpy(&unitcell_to_volume.m_Matrix.col[3], &position.m_Vector, 16);
	LightVolume volume;
	memset((void *)&volume, 0, sizeof(volume));
	volume.m_volume_to_unitcell.invertHomogenous(unitcell_to_volume);
	float c[4];
	le_get4(c, &colour.m_Vector);
	volume.m_3d_distSq_to_centre = distSq_3d;
	volume.m_ambient.g = (uint8_t)(int)(c[1] * 255.0f);
	volume.m_ambient.b = (uint8_t)(int)(c[2] * 255.0f);
	volume.m_ambient.r = (uint8_t)(int)(c[0] * 255.0f);
	volume.m_ambient.a = (uint8_t)(int)(c[3] * 255.0f);
	return volume;
}

// 0x286b08 LightingEnvironment::Initialise
void LightingEnvironment::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct WSGridLocation grid_centre;
	// struct LightingEnvironment *pToCopy;
	// struct LightingEnvironment *from;
	// struct LightingEnvironment *p;
	// struct IDataObserver *from;
	// struct LightSource *l;
	// struct LightSource *l_end;
	static_cast<DataObservee_33_ *>((PropManager *)_7hamster_g_aSingletons[ESingletonType_PropManager])
		->RegisterObserver(CAutoPtr_IDataObserver_int_{this});
	WSGridLocation grid_centre;
	WSGridLocation &centre = this->GetGridCentre(grid_centre);
	this->ResetGrid(centre);
	this->FindLightSources(this->m_grid_centre);
	for (LightSource *l = this->m_dynamic_light; l != this->m_dynamic_light + 20; l++) {
		l->m_power = 0.0f;
	}
	this->m_dyn_lights_active = false;
}

// 0x286b98 LightingEnvironment::ResetGrid
void LightingEnvironment::ResetGrid(struct WSGridLocation &grid_centre) {
	// locals in the PS2 build (incl. inlined callees):
	// struct lighting_env__Sample *s;
	// struct lighting_env__Sample *s_end;
	le_clear_grid(this);
	this->m_grid_centre = grid_centre;
}

// 0x286c18 LightingEnvironment::SetEnvironmentConstants
void LightingEnvironment::SetEnvironmentConstants(struct MAv4 ambient, bool is_night_time) {
	// locals in the PS2 build (incl. inlined callees):
	// struct WSGridLocation &grid_centre;
	// struct lighting_env__Sample *s_end;
	// struct lighting_env__Sample *s;
	memcpy(&this->m_ambient_colour, &ambient.m_Vector, 16);
	if (this->m_is_night_time != is_night_time) {
		this->m_is_night_time = is_night_time;
		// inlined ResetGrid(m_grid_centre)
		le_clear_grid(this);
		WSGridLocation centre = this->m_grid_centre;
		this->m_grid_centre = centre;
		this->FindLightSources(this->m_grid_centre);
	}
}

// 0x286cb8 LightingEnvironment::Illuminate
void LightingEnvironment::Illuminate(MAv4ref where, struct SLitStaticInstance &instance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Illumination illumination;
	Illumination illumination;
	this->Illuminate(where, illumination);
	instance.eConfig = LC_AMDIR2;
	memcpy(&instance.ambColour, &illumination.m_ambient_colour, 16);
	memcpy(&instance.light.vDir, &illumination.m_direction, 16);
	memcpy(&instance.light.vColour, &illumination.m_directional_colour, 16);
}

// 0x286d00 LightingEnvironment::CreateLight
struct Handle__10_33240 LightingEnvironment::CreateLight(struct DynamicLightSettings &create) {
	// locals in the PS2 build (incl. inlined callees):
	// struct LightSource *light;
	// struct LightSource *lowest_power;
	// struct LightSource *l;
	// struct LightSource *l_end;
	// uint32_t issue;
	LightSource *light = nullptr;
	LightSource *lowest_power = this->m_dynamic_light;
	for (LightSource *l = this->m_dynamic_light; l != this->m_dynamic_light + 20; l++) {
		if (l->m_power == 0.0f) {
			light = l;
			break;
		}
		if (l->m_power < lowest_power->m_power) {
			lowest_power = l;
		}
	}
	if (light == nullptr) {
		Handle__10_33240 old_handle;
		old_handle.m_light = lowest_power;
		old_handle.m_issue = lowest_power->m_issue;
		light = lowest_power;
		this->DeleteLight(old_handle);
	}
	Handle__10_33240 handle;
	handle.m_light = light;
	handle.m_issue = light->m_issue;
	this->UpdateLight(handle, create);
	Handle__10_33240 result;
	result.m_light = light;
	result.m_issue = light->m_issue;
	return result;
}

// 0x286e08 LightingEnvironment::DeleteLight
void LightingEnvironment::DeleteLight(struct Handle__10_33240 handle) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle__10_33240 handle;
	// inlined IsValidHandle
	bool valid = false;
	if (handle.m_light != nullptr) {
		valid = handle.m_light->m_issue == handle.m_issue;
	}
	if (!valid) {
		return;
	}
	handle.m_light->m_power = 0.0f;
	handle.m_light->m_issue = handle.m_light->m_issue + 1;
}

// 0x286e68 LightingEnvironment::OnDataEvent
void LightingEnvironment::OnDataEvent(void *event_data, void *user_data) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t instance_index;
	// uint32_t index;
	// struct WSGridLocation &grid_centre;
	// struct lighting_env__Sample *s_end;
	// struct lighting_env__Sample *s;
	SmashEvent *event = (SmashEvent *)event_data;
	if (event->m_type != ESmashEvent_SmashStaticInstance) {
		return;
	}
	RuntimeInstRef &ref = event->m_smash_data.m_static->m_instance_ref;
	uint32_t index = ref.m_index;
	static_inst__Instance &instance = dpl_ptr32<static_inst__Instance>(ref.m_region->m_config.m_instance_data->m_instances)[index];
	if (((instance.m_position_x >> 20) & 2) == 0) {
		return;
	}
	// inlined ResetGrid(m_grid_centre)
	le_clear_grid(this);
	WSGridLocation centre = this->m_grid_centre;
	this->m_grid_centre = centre;
}

// 0x286f20 LightingEnvironment::AddInfluenceFromDynamicLights
void LightingEnvironment::AddInfluenceFromDynamicLights(MAv4ref where, struct StackSample &sample) {
	// locals in the PS2 build (incl. inlined callees):
	// struct StackSample dyn_sample;
	StackSample dyn_sample;
	memset((void *)&dyn_sample, 0, sizeof(dyn_sample));
	if (this->TakeSample(where, dyn_sample, this->m_dynamic_light, this->m_dynamic_light + 20)) {
		this->Lerp(sample, dyn_sample.m_intensity / (sample.m_intensity + dyn_sample.m_intensity), sample, dyn_sample);
	}
}

// 0x286f98 LightingEnvironment::Lerp
struct StackSample &LightingEnvironment::Lerp(struct StackSample &result, MAreal t, struct StackSample &lhs, struct StackSample &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 &rhs;
	float l[4], r[4];
	le_get4(l, &lhs.m_colour);
	le_get4(r, &rhs.m_colour);
	for (int i = 0; i < 4; i++) {
		l[i] = l[i] + (r[i] - l[i]) * t;
	}
	le_set4(&result.m_colour, l);
	le_get4(l, &lhs.m_direction);
	le_get4(r, &rhs.m_direction);
	for (int i = 0; i < 4; i++) {
		l[i] = l[i] + (r[i] - l[i]) * t;
	}
	le_set4(&result.m_direction, l);
	float li = lhs.m_intensity;
	result.m_intensity = li + t * (rhs.m_intensity - li);
	return result;
}
