// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_LIGHTINGENVIRONMENT_LIGHTINGENVIRONMENT_H
#define PROJECTS_DRIVER4_SIMULATION_LIGHTINGENVIRONMENT_LIGHTINGENVIRONMENT_H

struct a16 {
};

struct SColour32 {
	uint8_t r;
	uint8_t g;
	uint8_t b;
	uint8_t a;
	
	SColour32& operator=();
	SColour32();
	SColour32();
	static SColour32 construct(/* parameters unknown */);
	void white();
	void black();
	void set();
	SColour32& operator=();
	MAv4 operator MAv4();
};

struct LightSource {
	MAv4 m_position;
	SColour32 m_colour;
	MAreal m_power;
	MAreal m_falloff_constant_a;
	MAreal m_falloff_constant_b;
	MAreal m_max_radiusSq;
	MAreal m_decay;
	MAreal m_2d_distSq_to_centre;
	uint32_t m_issue;
	
	LightSource& operator=();
	LightSource();
	LightSource();
	void SetRadius();
	void SetDecay();
	void Falloff();
	bool IsUnused();
};

// warning: multiple differing types with the same name (name not equal)
struct Handle {
private:
	LightSource *m_light;
	uint32_t m_issue;
};

struct fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> {
private:
	a4 m_array[66];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<SObserverData,33,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	SObserverData& at();
	SObserverData& at();
	SObserverData& operator[]();
	SObserverData& operator[]();
	SObserverData* begin();
	SObserverData* begin();
	SObserverData* end();
	SObserverData* end();
	reverse_iterator<SObserverData *> rbegin();
	reverse_iterator<const SObserverData *> rbegin();
	reverse_iterator<SObserverData *> rend();
	reverse_iterator<const SObserverData *> rend();
	SObserverData& front();
	SObserverData& front();
	SObserverData& back();
	SObserverData& back();
	void push_back();
	void pop_back();
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy>& operator=();
	void assign();
	SObserverData* erase();
	SObserverData* erase();
	void clear();
	SObserverData* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	SObserverData* typed_array();
	SObserverData* typed_array();
	SObserverData* indexed_pointer();
	SObserverData* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct DataObservee<33> {
	fixed_vector<SObserverData,33,ri::fuz_container_failure_policy> m_observers;
	
	DataObservee<33>& operator=();
	DataObservee();
	DataObservee();
	DataObservee(DataObservee<33>*, int, void);
	void RegisterObserver(CAutoPtr<IDataObserver,int> observer);
	void RegisterObserver();
	void RegisterObserver();
	void UnregisterObserver(CAutoPtr<IDataObserver,int> observer);
	void NotifyDataEvent();
};

typedef uint32_t GridIndex;

struct WSGridLocation {
	int m_x;
	int m_y;
	int m_z;
};

struct GridLocation {
	GridCoord m_x;
	GridCoord m_y;
	GridCoord m_z;
};

struct StackSample {
	MAv4 m_direction;
	MAv4 m_colour;
	GridLocation m_grid_location;
	MAreal m_intensity;
	bool m_is_valid;
};

struct link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> {
private:
	link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> *m_next;
	link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> *m_prev;
};

struct Sample : link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> {
	MAv4 m_direction;
	SColour32 m_colour;
	GridLocation m_grid_location;
	MAreal m_intensity;
	bool m_is_valid;
};

typedef head<lighting_env::Sample,ri::chain::impl::DefaultGroupId> TSampleChain;
typedef fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> TLightSources;

struct LightVolume {
	MAm4 m_volume_to_unitcell;
	SColour32 m_ambient;
	MAreal m_3d_distSq_to_centre;
};

typedef fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> TLightVolumes;

struct Illumination {
	MAv4 m_ambient_colour;
	MAv4 m_directional_colour;
	MAv4 m_direction;
};

struct fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy> {
private:
	a16 m_array[60];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	LightSource& at();
	LightSource& at();
	LightSource& operator[]();
	LightSource& operator[]();
	LightSource* begin();
	LightSource* begin();
	LightSource* end();
	LightSource* end();
	reverse_iterator<lighting_env::LightSource *> rbegin();
	reverse_iterator<const lighting_env::LightSource *> rbegin();
	reverse_iterator<lighting_env::LightSource *> rend();
	reverse_iterator<const lighting_env::LightSource *> rend();
	LightSource& front();
	LightSource& front();
	LightSource& back();
	LightSource& back();
	void push_back();
	void pop_back();
	fixed_vector<lighting_env::LightSource,20,ri::fuz_container_failure_policy>& operator=();
	void assign();
	LightSource* erase();
	LightSource* erase();
	void clear();
	LightSource* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	LightSource* typed_array();
	LightSource* typed_array();
	LightSource* indexed_pointer();
	LightSource* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy> {
private:
	a16 m_array[25];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	LightVolume& at();
	LightVolume& at();
	LightVolume& operator[]();
	LightVolume& operator[]();
	LightVolume* begin();
	LightVolume* begin();
	LightVolume* end();
	LightVolume* end();
	reverse_iterator<lighting_env::LightVolume *> rbegin();
	reverse_iterator<const lighting_env::LightVolume *> rbegin();
	reverse_iterator<lighting_env::LightVolume *> rend();
	reverse_iterator<const lighting_env::LightVolume *> rend();
	LightVolume& front();
	LightVolume& front();
	LightVolume& back();
	LightVolume& back();
	void push_back();
	void pop_back();
	fixed_vector<lighting_env::LightVolume,5,ri::fuz_container_failure_policy>& operator=();
	void assign();
	LightVolume* erase();
	LightVolume* erase();
	void clear();
	LightVolume* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	LightVolume* typed_array();
	LightVolume* typed_array();
	LightVolume* indexed_pointer();
	LightVolume* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct head<lighting_env::Sample,ri::chain::impl::DefaultGroupId> : link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> {
	head(head<lighting_env::Sample,ri::chain::impl::DefaultGroupId>*, int, void);
	head();
	const_iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> begin();
	iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> begin();
	const_iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> end();
	iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> end();
	Sample& front();
	Sample& front();
	Sample& back();
	Sample& back();
	bool empty();
	void clear();
	iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> insert();
	iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> insert();
	iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> erase();
	iterator<lighting_env::Sample,ri::chain::impl::DefaultGroupId> erase();
	size_t size();
	void push_front();
	void push_back();
	void splice();
	void splice();
private:
	head();
	head<lighting_env::Sample,ri::chain::impl::DefaultGroupId>& operator=();
};

struct LightingEnvironment : IDataObserver {
private:
	MAv4 m_ambient_colour;
	bool m_is_night_time;
	MAv4 m_centre;
	WSGridLocation m_grid_centre;
	unsigned int m_light_source_crc;
	TLightSources m_light_source;
	LightSource m_dynamic_light[20];
	TLightVolumes m_light_volume;
	bool m_dyn_lights_active;
	Sample m_sample_table[255];
	Sample m_zero_sample;
	TSampleChain m_recent_access;
	unsigned char m_grid[6727];
	
public:
	LightingEnvironment& operator=();
	LightingEnvironment();
	LightingEnvironment();
	/* vtable[1] */ virtual LightingEnvironment(LightingEnvironment*, int, void);
	void Initialise();
	void Step();
	void SetEnvironmentConstants(MAv4 ambient, bool is_night_time);
	void Illuminate(MAv4ref where, SLitStaticInstance &instance);
	Illumination& Illuminate();
	MAv4ref GetMoodAmbient();
	Handle CreateLight(DynamicLightSettings &create);
	void UpdateLight(Handle handle, DynamicLightSettings &new_settings);
	void UpdateLightPosition(Handle handle, MAv4ref position);
	void UpdateLightColour(Handle handle, MAv4ref colour);
	void UpdateLightPower(Handle handle, MAreal power);
	void UpdateLightRadius(Handle handle, MAreal radius);
	void UpdateLightDecay(Handle handle, MAreal decay_time);
	void DeleteLight(Handle handle);
	bool IsValidHandle(Handle handle);
private:
	/* vtable[2] */ virtual void OnDataEvent(void *event_data, void *user_data);
	GridIndex GetGridIndex(WSGridLocation location);
	WSGridLocation& GetWSGridLocation(MAv4ref where, WSGridLocation &ws_grid_location);
	bool IsWithinGrid(WSGridLocation location, WSGridLocation &grid_centre);
	WSGridLocation& GetWSGridLocationModulus(WSGridLocation &location, WSGridLocation &ws_grid_location);
	MAv4 GetWSPosition(WSGridLocation location);
	WSGridLocation& GetGridCentre(WSGridLocation &ws_grid_location);
	bool FindLightSources(WSGridLocation &grid_centre);
	void ResetGrid(WSGridLocation &grid_centre);
	void ReCentreGrid(WSGridLocation &grid_centre);
	Sample& GetSample(int x, int y, int z);
	Sample& BlendedSample(MAv4ref where, Sample &sample);
	bool TakeSample(MAv4ref where, StackSample &sample, LightSource *first, LightSource *last);
	void AddInfluenceFromDynamicLights(MAv4ref where, StackSample &sample);
	void ApplyLightVolumes(Illumination &illumination, MAv4ref where);
	StackSample& Lerp(StackSample &result, MAreal t, StackSample &lhs, StackSample &rhs);
	MAreal Fade(MAreal t);
};

struct DynamicLightSettings {
	MAv4 m_position;
	MAv4 m_colour;
	MAreal m_power;
	MAreal m_radius;
	MAreal m_decay_time;
};

extern float lighting_env::g_light_radius;
extern float lighting_env::g_light_power;
extern float lighting_env::g_light_fadeout_time;
extern CrcTable _Q29ri_detail33crc2__H1Zv_9ri_detailPCvUiUi_Ui.0$s_table;
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> > virtual table[3];
extern __vtbl_ptr_type LightingEnvironment virtual table[4];
extern __vtbl_ptr_type lighting_env::LightSourceFinder virtual table[4];
extern __vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3];
extern __vtbl_ptr_type IDataObserver virtual table[4];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<LightingEnvironment,ESingletonType_LightingEnvironment,ECageType_End> singleton_LightingEnvironment;
extern Handle lighting_env::InvalidHandle;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void LightingEnvironment::~LightingEnvironment(int __in_chrg);
unsigned int unsigned int ri_detail::crc2<void>(void *data, unsigned int data_size, unsigned int initial_value);
SObserverData* SObserverData * find<SObserverData *, SObserverData>(SObserverData *__first, SObserverData *__last, SObserverData &__val);
void void __adjust_heap<lighting_env::LightSource *, int, lighting_env::LightSource, lighting_env::LightSourceFinderPred>(LightSource *__first, int __holeIndex, int __len, LightSource __value, LightSourceFinderPred __comp);
void void __partial_sort<lighting_env::LightSource *, lighting_env::LightSource, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__middle, LightSource *__last, LightSourceFinderPred __comp);
void void __introsort_loop<lighting_env::LightSource *, lighting_env::LightSource, int, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__last, int __depth_limit, LightSourceFinderPred __comp);
void void __linear_insert<lighting_env::LightSource *, lighting_env::LightSource, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__last, LightSourceFinderPred __comp);
void void __final_insertion_sort<lighting_env::LightSource *, lighting_env::LightSourceFinderPred>(LightSource *__first, LightSource *__last, LightSourceFinderPred __comp);
void void __adjust_heap<lighting_env::LightVolume *, int, lighting_env::LightVolume, lighting_env::LightSourceFinderPred>(LightVolume *__first, int __holeIndex, int __len, LightVolume __value, LightSourceFinderPred __comp);
void void __partial_sort<lighting_env::LightVolume *, lighting_env::LightVolume, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__middle, LightVolume *__last, LightSourceFinderPred __comp);
void void __introsort_loop<lighting_env::LightVolume *, lighting_env::LightVolume, int, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__last, int __depth_limit, LightSourceFinderPred __comp);
void void __linear_insert<lighting_env::LightVolume *, lighting_env::LightVolume, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__last, LightSourceFinderPred __comp);
void void __final_insertion_sort<lighting_env::LightVolume *, lighting_env::LightSourceFinderPred>(LightVolume *__first, LightVolume *__last, LightSourceFinderPred __comp);
void attractor::AccessorObject<attractor::pred::IgnoreSmashed<SAttractorStreetLight> >::AddResult(Base &attractor, float distSq);
void IDataObserver::~IDataObserver(int __in_chrg);
SColour32 ri::operator*(SColour32 &lhs, MAreal s);
void lighting_env::LightSourceFinder::~LightSourceFinder(int __in_chrg);
Sample& lighting_env::Sample::operator=(StackSample &sam);
LightSource* fuz::fixed_vector<lighting_env::LightSource, 20, ri::fuz_container_failure_policy>::insert(LightSource *at, LightSource &val);
LightVolume* fuz::fixed_vector<lighting_env::LightVolume, 5, ri::fuz_container_failure_policy>::insert(LightVolume *at, LightVolume &val);
void void ri::chain::unlink<lighting_env::Sample, ri::chain::impl::DefaultGroupId>(link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> &what);
void void ri::chain::insert<lighting_env::Sample, ri::chain::impl::DefaultGroupId>(link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> &where, link<lighting_env::Sample,ri::chain::impl::DefaultGroupId> &what);
LightSource* lighting_env::LightSource * __lower_bound<lighting_env::LightSource *, float, lighting_env::LightSourceFinderPred, int>(LightSource *__first, LightSource *__last, float &__val, LightSourceFinderPred __comp);
LightVolume* lighting_env::LightVolume * __lower_bound<lighting_env::LightVolume *, float, lighting_env::LightSourceFinderPred, int>(LightVolume *__first, LightVolume *__last, float &__val, LightSourceFinderPred __comp);
void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq);
creator_function_return_type hamster::CHamsterObjectCreator<LightingEnvironment, LightingEnvironment>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Simulation_LightingEnvironment_LightingEnvironment.cpp1Caaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_LIGHTINGENVIRONMENT_LIGHTINGENVIRONMENT_H
