// STATUS: NOT STARTED

#include "hamster.h"

typedef creator_function_return_type (*leaf_creator_function_type)(/* parameters unknown */);
typedef creator_function_return_type (*wrapper_creator_function_type)(/* parameters unknown */);
typedef void *singleton_storage_array[199];

struct memory_tracker {
};

struct cage_data {
	void *m_cage_ptr;
	void *m_next_free;
	size_t m_num_freed;
	size_t m_object_size;
	size_t m_capacity;
	size_t m_size;
};

struct size_alignment_pair {
	size_t size;
	size_t alignment;
};

struct cage_object_registration {
	size_alignment_pair size_alignment;
	size_t cage;
};

struct cage_object_registration_refcount {
	cage_object_registration registration;
	size_t count;
};

struct cage_object_registration_refcount_sort {
	cage_object_registration_refcount_sort& operator=();
	cage_object_registration_refcount_sort();
	cage_object_registration_refcount_sort();
	bool operator()();
};

struct cage_object_registration_cage_sort {
	cage_object_registration_cage_sort& operator=();
	cage_object_registration_cage_sort();
	cage_object_registration_cage_sort();
	bool operator()();
};

struct cage_handler_data {
	cage_data data[48];
};

typedef fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> cage_registration_container;

struct singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> > {
	singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> >& operator=();
	singleton();
	singleton();
	static cage_registration_container& get(/* parameters unknown */);
private:
	static cage_registration_container* create_node(/* parameters unknown */);
	static void destroy_node(/* parameters unknown */);
};

struct fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> {
private:
	a4 m_array[512];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	cage_object_registration_refcount& at();
	cage_object_registration_refcount& at();
	cage_object_registration_refcount& operator[]();
	cage_object_registration_refcount& operator[]();
	cage_object_registration_refcount* begin();
	cage_object_registration_refcount* begin();
	cage_object_registration_refcount* end();
	cage_object_registration_refcount* end();
	reverse_iterator<hamster::cage_detail::cage_object_registration_refcount *> rbegin();
	reverse_iterator<const hamster::cage_detail::cage_object_registration_refcount *> rbegin();
	reverse_iterator<hamster::cage_detail::cage_object_registration_refcount *> rend();
	reverse_iterator<const hamster::cage_detail::cage_object_registration_refcount *> rend();
	cage_object_registration_refcount& front();
	cage_object_registration_refcount& front();
	cage_object_registration_refcount& back();
	cage_object_registration_refcount& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy>& operator=();
	void assign();
	cage_object_registration_refcount* erase();
	cage_object_registration_refcount* erase();
	void clear();
	cage_object_registration_refcount* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	cage_object_registration_refcount* typed_array();
	cage_object_registration_refcount* typed_array();
	cage_object_registration_refcount* indexed_pointer();
	cage_object_registration_refcount* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> {
	cage_object_registration_refcount *first;
	cage_object_registration_refcount *second;
};

struct fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> {
private:
	a4 m_array[3];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	wrapper_creator_function_type& at();
	wrapper_creator_function_type& at();
	wrapper_creator_function_type& operator[]();
	wrapper_creator_function_type& operator[]();
	wrapper_creator_function_type* begin();
	wrapper_creator_function_type* begin();
	wrapper_creator_function_type* end();
	wrapper_creator_function_type* end();
	reverse_iterator<void * (**)(void *)> rbegin();
	reverse_iterator<void * (*const *)(void *)> rbegin();
	reverse_iterator<void * (**)(void *)> rend();
	reverse_iterator<void * (*const *)(void *)> rend();
	wrapper_creator_function_type& front();
	wrapper_creator_function_type& front();
	wrapper_creator_function_type& back();
	wrapper_creator_function_type& back();
	void push_back();
	void pop_back();
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy>& operator=();
	void assign();
	wrapper_creator_function_type* erase();
	wrapper_creator_function_type* erase();
	void clear();
	wrapper_creator_function_type* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	wrapper_creator_function_type* typed_array();
	wrapper_creator_function_type* typed_array();
	wrapper_creator_function_type* indexed_pointer();
	wrapper_creator_function_type* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct creators_type {
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> wrappers;
	leaf_creator_function_type leaf;
};

typedef int enum_integral_type;
typedef singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> > CFactoryObjectHandler;

struct singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> > {
	singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> >& operator=();
	singleton();
	singleton();
	static CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>& get(/* parameters unknown */);
private:
	static CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>* create_node(/* parameters unknown */);
	static void destroy_node(/* parameters unknown */);
};

struct CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> {
private:
	creators_type m_creators[334];
	
public:
	CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>& operator=();
	CWrappableObjectHandler();
	CWrappableObjectHandler();
	CWrappableObjectHandler(CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>*, int, void);
	void RegisterObject();
	void UnregisterObject(CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>*, int, void);
	void RegisterWrapper();
	void UnregisterWrapper();
	creator_function_return_type CreateObject();
};

struct registration_pair {
	uint32_t selector_type_selector_pair;
	void (*reg)(/* parameters unknown */);
	void (*unreg)(/* parameters unknown */);
};

typedef fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> registration_pair_container;

struct fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> {
private:
	a4 m_array[96];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	registration_pair& at();
	registration_pair& at();
	registration_pair& operator[]();
	registration_pair& operator[]();
	registration_pair* begin();
	registration_pair* begin();
	registration_pair* end();
	registration_pair* end();
	reverse_iterator<hamster::registration_pair *> rbegin();
	reverse_iterator<const hamster::registration_pair *> rbegin();
	reverse_iterator<hamster::registration_pair *> rend();
	reverse_iterator<const hamster::registration_pair *> rend();
	registration_pair& front();
	registration_pair& front();
	registration_pair& back();
	registration_pair& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy>& operator=();
	void assign();
	registration_pair* erase();
	registration_pair* erase();
	void clear();
	registration_pair* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	registration_pair* typed_array();
	registration_pair* typed_array();
	registration_pair* indexed_pointer();
	registration_pair* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

typedef pair<hamster::registration_pair *,hamster::registration_pair *> registration_pair_range;
typedef fixed_vector<int,8,ri::fuz_container_failure_policy> current_selector_container;

struct registration_pair_singleton {
	registration_pair_container container;
};

struct fixed_vector<int,8,ri::fuz_container_failure_policy> {
private:
	a4 m_array[8];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<int,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	int& at();
	int& at();
	int& operator[]();
	int& operator[]();
	int* begin();
	int* begin();
	int* end();
	int* end();
	reverse_iterator<int *> rbegin();
	reverse_iterator<const int *> rbegin();
	reverse_iterator<int *> rend();
	reverse_iterator<const int *> rend();
	int& front();
	int& front();
	int& back();
	int& back();
	void push_back();
	void pop_back();
	fixed_vector<int,8,ri::fuz_container_failure_policy>& operator=();
	void assign();
	int* erase();
	int* erase();
	void clear();
	int* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	int* typed_array();
	int* typed_array();
	int* indexed_pointer();
	int* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct current_selector_singleton {
	current_selector_container container;
};

struct pair<hamster::registration_pair *,hamster::registration_pair *> {
	registration_pair *first;
	registration_pair *second;
};

typedef singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> > CSingletonObjectHandler;

struct singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> > {
	singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> >& operator=();
	singleton();
	singleton();
	static CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>& get(/* parameters unknown */);
private:
	static CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>* create_node(/* parameters unknown */);
	static void destroy_node(/* parameters unknown */);
};

struct CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> {
private:
	creators_type m_creators[199];
	
public:
	CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>& operator=();
	CWrappableObjectHandler();
	CWrappableObjectHandler();
	CWrappableObjectHandler(CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>*, int, void);
	void RegisterObject();
	void UnregisterObject(CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>*, int, void);
	void RegisterWrapper();
	void UnregisterWrapper();
	creator_function_return_type CreateObject();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,1152> {
	type x[288];
};

struct typed_node<hamster::cage_detail::cage_handler_data> {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,1152> type;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,2052> {
	type x[513];
};

struct typed_node<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> > {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,2052> type;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,6680> {
	type x[1670];
};

struct typed_node<hamster::CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> > {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,6680> type;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,36> {
	type x[9];
};

struct typed_node<hamster::current_selector_singleton> {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,36> type;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,388> {
	type x[97];
};

struct typed_node<hamster::registration_pair_singleton> {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,388> type;
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,3980> {
	type x[995];
};

struct typed_node<hamster::CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> > {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,3980> type;
};

char *hamster::g_aSingletonNames[198] = {
	/* [0] = */ 0x443f18,
	/* [1] = */ 0x443f30,
	/* [2] = */ 0x443f50,
	/* [3] = */ 0x443f70,
	/* [4] = */ 0x443f90,
	/* [5] = */ 0x443fb0,
	/* [6] = */ 0x443fd0,
	/* [7] = */ 0x443ff8,
	/* [8] = */ 0x444018,
	/* [9] = */ 0x444038,
	/* [10] = */ 0x444058,
	/* [11] = */ 0x444078,
	/* [12] = */ 0x444098,
	/* [13] = */ 0x4440b0,
	/* [14] = */ 0x4440e0,
	/* [15] = */ 0x4440f8,
	/* [16] = */ 0x444120,
	/* [17] = */ 0x444140,
	/* [18] = */ 0x444160,
	/* [19] = */ 0x444180,
	/* [20] = */ 0x4441a0,
	/* [21] = */ 0x4441c0,
	/* [22] = */ 0x4441e0,
	/* [23] = */ 0x444200,
	/* [24] = */ 0x444228,
	/* [25] = */ 0x444248,
	/* [26] = */ 0x444268,
	/* [27] = */ 0x444288,
	/* [28] = */ 0x4442a8,
	/* [29] = */ 0x4442c0,
	/* [30] = */ 0x4442e0,
	/* [31] = */ 0x4442f8,
	/* [32] = */ 0x444310,
	/* [33] = */ 0x444328,
	/* [34] = */ 0x444348,
	/* [35] = */ 0x444360,
	/* [36] = */ 0x444378,
	/* [37] = */ 0x444390,
	/* [38] = */ 0x4443a8,
	/* [39] = */ 0x4443d0,
	/* [40] = */ 0x4443f8,
	/* [41] = */ 0x444420,
	/* [42] = */ 0x444440,
	/* [43] = */ 0x444460,
	/* [44] = */ 0x444480,
	/* [45] = */ 0x4444a8,
	/* [46] = */ 0x4444d0,
	/* [47] = */ 0x4444f0,
	/* [48] = */ 0x444508,
	/* [49] = */ 0x444528,
	/* [50] = */ 0x444548,
	/* [51] = */ 0x444568,
	/* [52] = */ 0x444598,
	/* [53] = */ 0x4445c0,
	/* [54] = */ 0x4445e8,
	/* [55] = */ 0x444610,
	/* [56] = */ 0x444638,
	/* [57] = */ 0x444668,
	/* [58] = */ 0x444688,
	/* [59] = */ 0x4446b8,
	/* [60] = */ 0x4446e8,
	/* [61] = */ 0x444710,
	/* [62] = */ 0x444740,
	/* [63] = */ 0x444760,
	/* [64] = */ 0x444788,
	/* [65] = */ 0x4447a8,
	/* [66] = */ 0x4447c8,
	/* [67] = */ 0x4447e8,
	/* [68] = */ 0x444808,
	/* [69] = */ 0x444828,
	/* [70] = */ 0x444858,
	/* [71] = */ 0x444880,
	/* [72] = */ 0x4448b0,
	/* [73] = */ 0x4448e0,
	/* [74] = */ 0x444908,
	/* [75] = */ 0x444938,
	/* [76] = */ 0x444958,
	/* [77] = */ 0x444980,
	/* [78] = */ 0x4449a0,
	/* [79] = */ 0x4449c8,
	/* [80] = */ 0x4449e8,
	/* [81] = */ 0x444a08,
	/* [82] = */ 0x444a28,
	/* [83] = */ 0x444a48,
	/* [84] = */ 0x444a68,
	/* [85] = */ 0x444a88,
	/* [86] = */ 0x444aa8,
	/* [87] = */ 0x444ac0,
	/* [88] = */ 0x444ae8,
	/* [89] = */ 0x444b08,
	/* [90] = */ 0x444b28,
	/* [91] = */ 0x444b50,
	/* [92] = */ 0x444b70,
	/* [93] = */ 0x444b98,
	/* [94] = */ 0x444bb8,
	/* [95] = */ 0x444bd8,
	/* [96] = */ 0x444c00,
	/* [97] = */ 0x444c28,
	/* [98] = */ 0x444c50,
	/* [99] = */ 0x444c78,
	/* [100] = */ 0x444c98,
	/* [101] = */ 0x444cc0,
	/* [102] = */ 0x444ce8,
	/* [103] = */ 0x444d10,
	/* [104] = */ 0x444d30,
	/* [105] = */ 0x444d50,
	/* [106] = */ 0x444d78,
	/* [107] = */ 0x444d98,
	/* [108] = */ 0x444db8,
	/* [109] = */ 0x444dd8,
	/* [110] = */ 0x444df8,
	/* [111] = */ 0x444e20,
	/* [112] = */ 0x444e48,
	/* [113] = */ 0x444e60,
	/* [114] = */ 0x444e80,
	/* [115] = */ 0x444ea8,
	/* [116] = */ 0x444ed0,
	/* [117] = */ 0x444ef8,
	/* [118] = */ 0x444f20,
	/* [119] = */ 0x444f48,
	/* [120] = */ 0x444f68,
	/* [121] = */ 0x444f90,
	/* [122] = */ 0x444fb8,
	/* [123] = */ 0x444fe0,
	/* [124] = */ 0x445010,
	/* [125] = */ 0x445038,
	/* [126] = */ 0x445068,
	/* [127] = */ 0x445080,
	/* [128] = */ 0x4450a0,
	/* [129] = */ 0x4450c8,
	/* [130] = */ 0x4450f0,
	/* [131] = */ 0x445110,
	/* [132] = */ 0x445120,
	/* [133] = */ 0x445138,
	/* [134] = */ 0x445150,
	/* [135] = */ 0x445168,
	/* [136] = */ 0x445188,
	/* [137] = */ 0x4451a0,
	/* [138] = */ 0x4451b8,
	/* [139] = */ 0x4451d8,
	/* [140] = */ 0x4451f0,
	/* [141] = */ 0x445210,
	/* [142] = */ 0x445220,
	/* [143] = */ 0x445238,
	/* [144] = */ 0x445250,
	/* [145] = */ 0x445268,
	/* [146] = */ 0x445280,
	/* [147] = */ 0x4452a0,
	/* [148] = */ 0x4452b8,
	/* [149] = */ 0x4452d0,
	/* [150] = */ 0x4452e8,
	/* [151] = */ 0x445300,
	/* [152] = */ 0x445318,
	/* [153] = */ 0x445330,
	/* [154] = */ 0x445348,
	/* [155] = */ 0x445358,
	/* [156] = */ 0x445370,
	/* [157] = */ 0x445398,
	/* [158] = */ 0x4453b8,
	/* [159] = */ 0x4453d8,
	/* [160] = */ 0x4453f8,
	/* [161] = */ 0x445418,
	/* [162] = */ 0x445438,
	/* [163] = */ 0x445458,
	/* [164] = */ 0x445480,
	/* [165] = */ 0x4454a0,
	/* [166] = */ 0x4454c0,
	/* [167] = */ 0x4454e8,
	/* [168] = */ 0x445518,
	/* [169] = */ 0x445538,
	/* [170] = */ 0x445560,
	/* [171] = */ 0x445590,
	/* [172] = */ 0x4455b0,
	/* [173] = */ 0x4455e0,
	/* [174] = */ 0x445600,
	/* [175] = */ 0x445620,
	/* [176] = */ 0x445640,
	/* [177] = */ 0x445660,
	/* [178] = */ 0x445680,
	/* [179] = */ 0x4456a0,
	/* [180] = */ 0x4456c8,
	/* [181] = */ 0x4456f0,
	/* [182] = */ 0x445710,
	/* [183] = */ 0x445738,
	/* [184] = */ 0x445760,
	/* [185] = */ 0x445780,
	/* [186] = */ 0x445798,
	/* [187] = */ 0x4457b8,
	/* [188] = */ 0x4457d8,
	/* [189] = */ 0x445800,
	/* [190] = */ 0x445828,
	/* [191] = */ 0x445848,
	/* [192] = */ 0x445870,
	/* [193] = */ 0x445890,
	/* [194] = */ 0x4458c0,
	/* [195] = */ 0x4458e0,
	/* [196] = */ 0x445900,
	/* [197] = */ 0x4528d8
};

char *hamster::g_aFactoryNames[333] = {
	/* [0] = */ 0x445920,
	/* [1] = */ 0x445938,
	/* [2] = */ 0x445958,
	/* [3] = */ 0x445970,
	/* [4] = */ 0x445990,
	/* [5] = */ 0x4459b0,
	/* [6] = */ 0x4459c8,
	/* [7] = */ 0x4459e8,
	/* [8] = */ 0x445a00,
	/* [9] = */ 0x445a18,
	/* [10] = */ 0x445a30,
	/* [11] = */ 0x445a48,
	/* [12] = */ 0x445a70,
	/* [13] = */ 0x445a90,
	/* [14] = */ 0x445ab0,
	/* [15] = */ 0x445ad0,
	/* [16] = */ 0x445af0,
	/* [17] = */ 0x445b08,
	/* [18] = */ 0x445b20,
	/* [19] = */ 0x445b38,
	/* [20] = */ 0x445b58,
	/* [21] = */ 0x445b80,
	/* [22] = */ 0x445ba0,
	/* [23] = */ 0x445bc0,
	/* [24] = */ 0x445be0,
	/* [25] = */ 0x445c00,
	/* [26] = */ 0x445c20,
	/* [27] = */ 0x445c40,
	/* [28] = */ 0x445c68,
	/* [29] = */ 0x445c88,
	/* [30] = */ 0x445ca8,
	/* [31] = */ 0x445cc8,
	/* [32] = */ 0x445cf0,
	/* [33] = */ 0x445d08,
	/* [34] = */ 0x445d28,
	/* [35] = */ 0x445d48,
	/* [36] = */ 0x445d70,
	/* [37] = */ 0x445d88,
	/* [38] = */ 0x445da8,
	/* [39] = */ 0x445dc8,
	/* [40] = */ 0x445de0,
	/* [41] = */ 0x445e08,
	/* [42] = */ 0x445e30,
	/* [43] = */ 0x445e50,
	/* [44] = */ 0x445e80,
	/* [45] = */ 0x445eb0,
	/* [46] = */ 0x445ee0,
	/* [47] = */ 0x445f08,
	/* [48] = */ 0x445f28,
	/* [49] = */ 0x445f48,
	/* [50] = */ 0x445f70,
	/* [51] = */ 0x445f98,
	/* [52] = */ 0x445fb8,
	/* [53] = */ 0x445fe8,
	/* [54] = */ 0x446010,
	/* [55] = */ 0x446030,
	/* [56] = */ 0x446058,
	/* [57] = */ 0x446080,
	/* [58] = */ 0x4460a8,
	/* [59] = */ 0x4460c8,
	/* [60] = */ 0x4460e8,
	/* [61] = */ 0x446108,
	/* [62] = */ 0x446120,
	/* [63] = */ 0x446138,
	/* [64] = */ 0x446158,
	/* [65] = */ 0x446178,
	/* [66] = */ 0x4461a8,
	/* [67] = */ 0x4461d0,
	/* [68] = */ 0x446200,
	/* [69] = */ 0x446228,
	/* [70] = */ 0x446240,
	/* [71] = */ 0x446260,
	/* [72] = */ 0x446278,
	/* [73] = */ 0x446298,
	/* [74] = */ 0x4462b8,
	/* [75] = */ 0x4462d8,
	/* [76] = */ 0x4462f8,
	/* [77] = */ 0x446318,
	/* [78] = */ 0x446338,
	/* [79] = */ 0x446360,
	/* [80] = */ 0x446390,
	/* [81] = */ 0x4463b8,
	/* [82] = */ 0x4463d8,
	/* [83] = */ 0x4463f8,
	/* [84] = */ 0x446420,
	/* [85] = */ 0x446440,
	/* [86] = */ 0x446458,
	/* [87] = */ 0x446480,
	/* [88] = */ 0x4464a8,
	/* [89] = */ 0x4464c8,
	/* [90] = */ 0x4464e8,
	/* [91] = */ 0x446508,
	/* [92] = */ 0x446528,
	/* [93] = */ 0x446548,
	/* [94] = */ 0x446570,
	/* [95] = */ 0x446590,
	/* [96] = */ 0x4465b8,
	/* [97] = */ 0x4465e0,
	/* [98] = */ 0x446610,
	/* [99] = */ 0x446638,
	/* [100] = */ 0x446660,
	/* [101] = */ 0x446688,
	/* [102] = */ 0x4466a0,
	/* [103] = */ 0x4466c0,
	/* [104] = */ 0x4466e0,
	/* [105] = */ 0x446708,
	/* [106] = */ 0x446730,
	/* [107] = */ 0x446758,
	/* [108] = */ 0x446780,
	/* [109] = */ 0x4467a0,
	/* [110] = */ 0x4467c8,
	/* [111] = */ 0x4467f8,
	/* [112] = */ 0x446818,
	/* [113] = */ 0x446838,
	/* [114] = */ 0x446860,
	/* [115] = */ 0x446888,
	/* [116] = */ 0x4468b0,
	/* [117] = */ 0x4468d8,
	/* [118] = */ 0x446900,
	/* [119] = */ 0x446928,
	/* [120] = */ 0x446948,
	/* [121] = */ 0x446970,
	/* [122] = */ 0x446990,
	/* [123] = */ 0x4469b8,
	/* [124] = */ 0x4469e0,
	/* [125] = */ 0x446a00,
	/* [126] = */ 0x446a28,
	/* [127] = */ 0x446a50,
	/* [128] = */ 0x446a78,
	/* [129] = */ 0x446a98,
	/* [130] = */ 0x446ab8,
	/* [131] = */ 0x446ad8,
	/* [132] = */ 0x446b00,
	/* [133] = */ 0x446b20,
	/* [134] = */ 0x446b48,
	/* [135] = */ 0x446b70,
	/* [136] = */ 0x446b98,
	/* [137] = */ 0x446bc0,
	/* [138] = */ 0x446be0,
	/* [139] = */ 0x446c08,
	/* [140] = */ 0x446c30,
	/* [141] = */ 0x446c58,
	/* [142] = */ 0x446c80,
	/* [143] = */ 0x446ca8,
	/* [144] = */ 0x446cd0,
	/* [145] = */ 0x446cf8,
	/* [146] = */ 0x446d28,
	/* [147] = */ 0x446d50,
	/* [148] = */ 0x446d80,
	/* [149] = */ 0x446da8,
	/* [150] = */ 0x446dd8,
	/* [151] = */ 0x446e08,
	/* [152] = */ 0x446e30,
	/* [153] = */ 0x446e58,
	/* [154] = */ 0x446e80,
	/* [155] = */ 0x446eb0,
	/* [156] = */ 0x446ed8,
	/* [157] = */ 0x446f00,
	/* [158] = */ 0x446f30,
	/* [159] = */ 0x446f60,
	/* [160] = */ 0x446f98,
	/* [161] = */ 0x446fc0,
	/* [162] = */ 0x446ff0,
	/* [163] = */ 0x447010,
	/* [164] = */ 0x447030,
	/* [165] = */ 0x447058,
	/* [166] = */ 0x447080,
	/* [167] = */ 0x4470a8,
	/* [168] = */ 0x4470d0,
	/* [169] = */ 0x4470f8,
	/* [170] = */ 0x447118,
	/* [171] = */ 0x447140,
	/* [172] = */ 0x447168,
	/* [173] = */ 0x447188,
	/* [174] = */ 0x4471b0,
	/* [175] = */ 0x4471d8,
	/* [176] = */ 0x4471f8,
	/* [177] = */ 0x447218,
	/* [178] = */ 0x447238,
	/* [179] = */ 0x447260,
	/* [180] = */ 0x447288,
	/* [181] = */ 0x4472a8,
	/* [182] = */ 0x4472d0,
	/* [183] = */ 0x4472f8,
	/* [184] = */ 0x447320,
	/* [185] = */ 0x447340,
	/* [186] = */ 0x447360,
	/* [187] = */ 0x447388,
	/* [188] = */ 0x4473b0,
	/* [189] = */ 0x4473d8,
	/* [190] = */ 0x447400,
	/* [191] = */ 0x447428,
	/* [192] = */ 0x447450,
	/* [193] = */ 0x447470,
	/* [194] = */ 0x447490,
	/* [195] = */ 0x4474b8,
	/* [196] = */ 0x4474d8,
	/* [197] = */ 0x4474f8,
	/* [198] = */ 0x447518,
	/* [199] = */ 0x447538,
	/* [200] = */ 0x447558,
	/* [201] = */ 0x447580,
	/* [202] = */ 0x4475b0,
	/* [203] = */ 0x4475d8,
	/* [204] = */ 0x447608,
	/* [205] = */ 0x447630,
	/* [206] = */ 0x447658,
	/* [207] = */ 0x447678,
	/* [208] = */ 0x447698,
	/* [209] = */ 0x4476c0,
	/* [210] = */ 0x4476e8,
	/* [211] = */ 0x447710,
	/* [212] = */ 0x447738,
	/* [213] = */ 0x447760,
	/* [214] = */ 0x447790,
	/* [215] = */ 0x4477b8,
	/* [216] = */ 0x4477e0,
	/* [217] = */ 0x447810,
	/* [218] = */ 0x447830,
	/* [219] = */ 0x447858,
	/* [220] = */ 0x447878,
	/* [221] = */ 0x4478a0,
	/* [222] = */ 0x4478c8,
	/* [223] = */ 0x4478f0,
	/* [224] = */ 0x447918,
	/* [225] = */ 0x447940,
	/* [226] = */ 0x447968,
	/* [227] = */ 0x447990,
	/* [228] = */ 0x4479b8,
	/* [229] = */ 0x4479e8,
	/* [230] = */ 0x447a18,
	/* [231] = */ 0x447a48,
	/* [232] = */ 0x447a70,
	/* [233] = */ 0x447a98,
	/* [234] = */ 0x447ac0,
	/* [235] = */ 0x447ae8,
	/* [236] = */ 0x447b10,
	/* [237] = */ 0x447b38,
	/* [238] = */ 0x447b60,
	/* [239] = */ 0x447b88,
	/* [240] = */ 0x447bb0,
	/* [241] = */ 0x447bd8,
	/* [242] = */ 0x447c00,
	/* [243] = */ 0x447c28,
	/* [244] = */ 0x447c48,
	/* [245] = */ 0x447c70,
	/* [246] = */ 0x447c98,
	/* [247] = */ 0x447cc0,
	/* [248] = */ 0x447ce8,
	/* [249] = */ 0x447d10,
	/* [250] = */ 0x447d30,
	/* [251] = */ 0x447d58,
	/* [252] = */ 0x447d78,
	/* [253] = */ 0x447da0,
	/* [254] = */ 0x447dc8,
	/* [255] = */ 0x447df0,
	/* [256] = */ 0x447e10,
	/* [257] = */ 0x447e30,
	/* [258] = */ 0x447e58,
	/* [259] = */ 0x447e80,
	/* [260] = */ 0x447ea0,
	/* [261] = */ 0x447ed0,
	/* [262] = */ 0x447ef8,
	/* [263] = */ 0x447f28,
	/* [264] = */ 0x447f48,
	/* [265] = */ 0x447f68,
	/* [266] = */ 0x447f88,
	/* [267] = */ 0x447fb0,
	/* [268] = */ 0x447fd0,
	/* [269] = */ 0x448000,
	/* [270] = */ 0x448030,
	/* [271] = */ 0x448058,
	/* [272] = */ 0x448080,
	/* [273] = */ 0x4480b0,
	/* [274] = */ 0x4480e0,
	/* [275] = */ 0x448108,
	/* [276] = */ 0x448128,
	/* [277] = */ 0x448148,
	/* [278] = */ 0x448170,
	/* [279] = */ 0x4481a0,
	/* [280] = */ 0x4481d0,
	/* [281] = */ 0x448200,
	/* [282] = */ 0x448230,
	/* [283] = */ 0x448258,
	/* [284] = */ 0x448290,
	/* [285] = */ 0x4482c0,
	/* [286] = */ 0x4482e8,
	/* [287] = */ 0x448310,
	/* [288] = */ 0x448338,
	/* [289] = */ 0x448360,
	/* [290] = */ 0x448388,
	/* [291] = */ 0x4483b0,
	/* [292] = */ 0x4483d8,
	/* [293] = */ 0x4483f0,
	/* [294] = */ 0x448418,
	/* [295] = */ 0x448430,
	/* [296] = */ 0x448450,
	/* [297] = */ 0x448478,
	/* [298] = */ 0x4484a0,
	/* [299] = */ 0x4484c0,
	/* [300] = */ 0x4484e8,
	/* [301] = */ 0x448510,
	/* [302] = */ 0x448530,
	/* [303] = */ 0x448550,
	/* [304] = */ 0x448570,
	/* [305] = */ 0x448598,
	/* [306] = */ 0x4485b0,
	/* [307] = */ 0x4485c8,
	/* [308] = */ 0x4485e8,
	/* [309] = */ 0x448610,
	/* [310] = */ 0x448630,
	/* [311] = */ 0x448650,
	/* [312] = */ 0x448680,
	/* [313] = */ 0x4486a8,
	/* [314] = */ 0x4486d8,
	/* [315] = */ 0x448700,
	/* [316] = */ 0x448728,
	/* [317] = */ 0x448750,
	/* [318] = */ 0x448780,
	/* [319] = */ 0x4487a0,
	/* [320] = */ 0x4487c0,
	/* [321] = */ 0x4487d8,
	/* [322] = */ 0x448800,
	/* [323] = */ 0x448820,
	/* [324] = */ 0x448848,
	/* [325] = */ 0x448860,
	/* [326] = */ 0x448878,
	/* [327] = */ 0x448890,
	/* [328] = */ 0x4488b0,
	/* [329] = */ 0x4488c8,
	/* [330] = */ 0x4488e0,
	/* [331] = */ 0x4488f8,
	/* [332] = */ 0x4528d8
};

char *hamster::g_aCageNames[47] = {
	/* [0] = */ 0x448910,
	/* [1] = */ 0x448920,
	/* [2] = */ 0x448938,
	/* [3] = */ 0x448958,
	/* [4] = */ 0x448970,
	/* [5] = */ 0x448988,
	/* [6] = */ 0x4489a0,
	/* [7] = */ 0x4489c0,
	/* [8] = */ 0x4489d8,
	/* [9] = */ 0x4489f8,
	/* [10] = */ 0x448a18,
	/* [11] = */ 0x448a38,
	/* [12] = */ 0x448a58,
	/* [13] = */ 0x448a70,
	/* [14] = */ 0x448a88,
	/* [15] = */ 0x448aa8,
	/* [16] = */ 0x448ac0,
	/* [17] = */ 0x448ae0,
	/* [18] = */ 0x448af8,
	/* [19] = */ 0x448b18,
	/* [20] = */ 0x448b30,
	/* [21] = */ 0x448b50,
	/* [22] = */ 0x448b68,
	/* [23] = */ 0x448b80,
	/* [24] = */ 0x448ba0,
	/* [25] = */ 0x448bc8,
	/* [26] = */ 0x448be0,
	/* [27] = */ 0x448bf8,
	/* [28] = */ 0x448c10,
	/* [29] = */ 0x448c30,
	/* [30] = */ 0x448c50,
	/* [31] = */ 0x448c78,
	/* [32] = */ 0x448ca0,
	/* [33] = */ 0x448cc8,
	/* [34] = */ 0x448cf0,
	/* [35] = */ 0x448d18,
	/* [36] = */ 0x448d40,
	/* [37] = */ 0x448d68,
	/* [38] = */ 0x448d90,
	/* [39] = */ 0x448db0,
	/* [40] = */ 0x448dd0,
	/* [41] = */ 0x448df0,
	/* [42] = */ 0x448e10,
	/* [43] = */ 0x448e30,
	/* [44] = */ 0x448e50,
	/* [45] = */ 0x448e68,
	/* [46] = */ 0x4528d8
};

char ri_detail::temp_string::buffer_container<char, ri_detail::temp_string::default_string_context>::buffer[256];
__wchar_t ri_detail::temp_string::buffer_container<wchar_t, ri_detail::temp_string::default_string_context>::buffer[256];

typed_node<hamster::cage_detail::cage_handler_data> _Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data75create_node__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data.0$t = {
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
			}
		}
	}
};

typed_node<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> > _Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy155create_node__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy.0$t = {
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
			}
		}
	}
};

char ri_detail::temp_string::buffer_container<char, hamster::memory_tracker>::buffer[256];

typed_node<hamster::CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> > _Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_125create_node__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334.0$t = {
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
			},
			/* [1604] = */ {
				/* .a = */ 0
			},
			/* [1605] = */ {
				/* .a = */ 0
			},
			/* [1606] = */ {
				/* .a = */ 0
			},
			/* [1607] = */ {
				/* .a = */ 0
			},
			/* [1608] = */ {
				/* .a = */ 0
			},
			/* [1609] = */ {
				/* .a = */ 0
			},
			/* [1610] = */ {
				/* .a = */ 0
			},
			/* [1611] = */ {
				/* .a = */ 0
			},
			/* [1612] = */ {
				/* .a = */ 0
			},
			/* [1613] = */ {
				/* .a = */ 0
			},
			/* [1614] = */ {
				/* .a = */ 0
			},
			/* [1615] = */ {
				/* .a = */ 0
			},
			/* [1616] = */ {
				/* .a = */ 0
			},
			/* [1617] = */ {
				/* .a = */ 0
			},
			/* [1618] = */ {
				/* .a = */ 0
			},
			/* [1619] = */ {
				/* .a = */ 0
			},
			/* [1620] = */ {
				/* .a = */ 0
			},
			/* [1621] = */ {
				/* .a = */ 0
			},
			/* [1622] = */ {
				/* .a = */ 0
			},
			/* [1623] = */ {
				/* .a = */ 0
			},
			/* [1624] = */ {
				/* .a = */ 0
			},
			/* [1625] = */ {
				/* .a = */ 0
			},
			/* [1626] = */ {
				/* .a = */ 0
			},
			/* [1627] = */ {
				/* .a = */ 0
			},
			/* [1628] = */ {
				/* .a = */ 0
			},
			/* [1629] = */ {
				/* .a = */ 0
			},
			/* [1630] = */ {
				/* .a = */ 0
			},
			/* [1631] = */ {
				/* .a = */ 0
			},
			/* [1632] = */ {
				/* .a = */ 0
			},
			/* [1633] = */ {
				/* .a = */ 0
			},
			/* [1634] = */ {
				/* .a = */ 0
			},
			/* [1635] = */ {
				/* .a = */ 0
			},
			/* [1636] = */ {
				/* .a = */ 0
			},
			/* [1637] = */ {
				/* .a = */ 0
			},
			/* [1638] = */ {
				/* .a = */ 0
			},
			/* [1639] = */ {
				/* .a = */ 0
			},
			/* [1640] = */ {
				/* .a = */ 0
			},
			/* [1641] = */ {
				/* .a = */ 0
			},
			/* [1642] = */ {
				/* .a = */ 0
			},
			/* [1643] = */ {
				/* .a = */ 0
			},
			/* [1644] = */ {
				/* .a = */ 0
			},
			/* [1645] = */ {
				/* .a = */ 0
			},
			/* [1646] = */ {
				/* .a = */ 0
			},
			/* [1647] = */ {
				/* .a = */ 0
			},
			/* [1648] = */ {
				/* .a = */ 0
			},
			/* [1649] = */ {
				/* .a = */ 0
			},
			/* [1650] = */ {
				/* .a = */ 0
			},
			/* [1651] = */ {
				/* .a = */ 0
			},
			/* [1652] = */ {
				/* .a = */ 0
			},
			/* [1653] = */ {
				/* .a = */ 0
			},
			/* [1654] = */ {
				/* .a = */ 0
			},
			/* [1655] = */ {
				/* .a = */ 0
			},
			/* [1656] = */ {
				/* .a = */ 0
			},
			/* [1657] = */ {
				/* .a = */ 0
			},
			/* [1658] = */ {
				/* .a = */ 0
			},
			/* [1659] = */ {
				/* .a = */ 0
			},
			/* [1660] = */ {
				/* .a = */ 0
			},
			/* [1661] = */ {
				/* .a = */ 0
			},
			/* [1662] = */ {
				/* .a = */ 0
			},
			/* [1663] = */ {
				/* .a = */ 0
			},
			/* [1664] = */ {
				/* .a = */ 0
			},
			/* [1665] = */ {
				/* .a = */ 0
			},
			/* [1666] = */ {
				/* .a = */ 0
			},
			/* [1667] = */ {
				/* .a = */ 0
			},
			/* [1668] = */ {
				/* .a = */ 0
			},
			/* [1669] = */ {
				/* .a = */ 0
			}
		}
	}
};

typed_node<hamster::current_selector_singleton> _Q32rit9singleton1ZQ27hamster26current_selector_singleton71create_node__Q22rit9singleton1ZQ27hamster26current_selector_singleton.0$t;
typed_node<hamster::registration_pair_singleton> _Q32rit9singleton1ZQ27hamster27registration_pair_singleton72create_node__Q22rit9singleton1ZQ27hamster27registration_pair_singleton.0$t;

typed_node<hamster::CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> > _Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_129create_node__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199.0$t = {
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
			}
		}
	}
};

deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
cage_registration_container *_Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy147get__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy.0$node;
current_selector_singleton *_Q32rit9singleton1ZQ27hamster26current_selector_singleton63get__Q22rit9singleton1ZQ27hamster26current_selector_singleton.0$node;
registration_pair_singleton *_Q32rit9singleton1ZQ27hamster27registration_pair_singleton64get__Q22rit9singleton1ZQ27hamster27registration_pair_singleton.0$node;
singleton_storage_array hamster::g_aSingletons;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
cage_handler_data *_Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data67get__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data.0$node;
CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> *_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_117get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334.0$node;
CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> *_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_121get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199.0$node;

size_alignment_pair hamster::cage_detail::get_registered_size_and_alignment(ECageType eCage) {
	cage_object_registration_refcount reg;
	pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> er;
	size_alignment_pair result;
	size_t index;
}

void hamster::cage_detail::UnregisterCagedType(ECageType eCage, size_t size, size_t alignment) {
	cage_object_registration_refcount reg;
	cage_registration_container &cont;
	pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> er;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	cage_object_registration_refcount *remove;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	cage_object_registration_refcount *from;
	size_t size;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
}

void hamster::wrappable_object_handler_detail::UnregisterWrapper(creators_type *creators, wrapper_creator_function_type pCreator, enum_integral_type id) {
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> &rWrapperContainer;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	wrapper_creator_function_type *from;
	size_t size;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
}

void hamster::SetSelector(int selector_type_id, int selector) {
	uint32_t id;
	int selector_type_id;
	int selector;
	int selector_type_id;
	size_t index;
	size_t index;
	int selector_type_id;
	registration_pair_range er;
	uint32_t selector_type_selector_pair;
	size_t index;
	uint32_t selector_type_selector_pair;
	registration_pair_range er;
	uint32_t selector_type_selector_pair;
	size_t index;
	uint32_t selector_type_selector_pair;
	registration_pair_range er;
	uint32_t selector_type_selector_pair;
	size_t index;
}

cage_handler_data* ri::singleton<hamster::cage_detail::cage_handler_data>::create_node() {}

cage_registration_container* ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::create_node() {}

pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> pair<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount *> __equal_range<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_cage_sort, int>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_cage_sort __comp) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	cage_object_registration_refcount *__middle;
	int __n;
	int __n;
	cage_object_registration_refcount &rhs;
	cage_object_registration_refcount &lhs;
	cage_object_registration_refcount &__val;
	cage_object_registration_refcount &__val;
	cage_object_registration_refcount *__first;
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	cage_object_registration_refcount &rhs;
	cage_object_registration_refcount &__val;
	cage_object_registration_refcount &__val;
	cage_object_registration_refcount *__first;
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	cage_object_registration_refcount &lhs;
	pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> *this;
	pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> *this;
}

cage_object_registration_refcount* hamster::cage_detail::cage_object_registration_refcount * lower_bound<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_refcount_sort>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_refcount_sort __comp) {
	cage_object_registration_refcount *__first;
	cage_object_registration_refcount &__val;
	ptrdiff_t __half;
	ptrdiff_t __len;
	int __n;
	int __n;
	cage_object_registration_refcount &rhs;
}

cage_object_registration_refcount* hamster::cage_detail::cage_object_registration_refcount * upper_bound<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_refcount_sort>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_refcount_sort __comp) {
	cage_object_registration_refcount *__first;
	cage_object_registration_refcount &__val;
	ptrdiff_t __half;
	ptrdiff_t __len;
	int __n;
	int __n;
	cage_object_registration_refcount &lhs;
}

pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> pair<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount *> __equal_range<hamster::cage_detail::cage_object_registration_refcount *, hamster::cage_detail::cage_object_registration_refcount, hamster::cage_detail::cage_object_registration_refcount_sort, int>(cage_object_registration_refcount *__first, cage_object_registration_refcount *__last, cage_object_registration_refcount &__val, cage_object_registration_refcount_sort __comp) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	cage_object_registration_refcount *__middle;
	cage_object_registration_refcount *__left;
	int __n;
	int __n;
	cage_object_registration_refcount &rhs;
	cage_object_registration_refcount &lhs;
	pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> *this;
	pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> *this;
}

CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>* ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::create_node() {}

current_selector_singleton* ri::singleton<hamster::current_selector_singleton>::create_node() {}

registration_pair_singleton* ri::singleton<hamster::registration_pair_singleton>::create_node() {}

pair<hamster::registration_pair *,hamster::registration_pair *> pair<hamster::registration_pair *, hamster::registration_pair *> __equal_range<hamster::registration_pair *, unsigned int, int>(registration_pair *__first, registration_pair *__last, unsigned int &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	registration_pair *__middle;
	int __n;
	int __n;
	uint32_t rhs;
	unsigned int &__val;
	unsigned int &__val;
	registration_pair *__first;
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	uint32_t rhs;
	unsigned int &__val;
	unsigned int &__val;
	registration_pair *__first;
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	uint32_t lhs;
	pair<hamster::registration_pair *,hamster::registration_pair *> *this;
	pair<hamster::registration_pair *,hamster::registration_pair *> *this;
}

CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>* ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::create_node() {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

cage_data& hamster::cage_detail::get_cage_data_ref(size_t nCage) {}

cage_registration_container& ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::get() {}

void hamster::cage_detail::RegisterCagedType(ECageType eCage, size_t size, size_t alignment) {
	cage_object_registration_refcount reg;
	pair<hamster::cage_detail::cage_object_registration_refcount *,hamster::cage_detail::cage_object_registration_refcount *> er;
	size_t index;
}

void* hamster::cage_detail::AllocateCageSlot(ECageType eCage) {
	void *result;
	size_t nCage;
}

void hamster::cage_detail::FreeCageSlot(ECageType eCage, void *ptr) {
	void *slot_ptr;
	size_t nCage;
}

void hamster::CreateCageObject(ECageType eCage, size_t capacity) {
	size_alignment_pair pair;
	memory_tracker hamster_mem_tracker_object;
	size_t nCage;
	unsigned int nAlignment;
}

void hamster::DeleteCageObject(ECageType eCage) {
	size_t nCage;
}

ECageType hamster::FindCageSlot(void *ptr) {
	size_t n;
}

size_t hamster::GetCageFreeSlotCount(ECageType eCage) {
	size_t nCage;
}

void hamster::wrappable_object_handler_detail::RegisterObject(creators_type *creators, leaf_creator_function_type pCreator, enum_integral_type id) {}

void hamster::wrappable_object_handler_detail::UnregisterObject() {}

void hamster::wrappable_object_handler_detail::RegisterWrapper(creators_type *creators, wrapper_creator_function_type pCreator, enum_integral_type id) {
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
}

creator_function_return_type hamster::wrappable_object_handler_detail::CreateObject(creators_type *creators, enum_integral_type id) {
	creator_function_return_type result;
	wrapper_creator_function_type *iWrapper;
	size_t index;
}

creator_function_return_type hamster::CreateObject(EFactoryType eFactoryID) {
	memory_tracker hamster_mem_tracker_object;
	enum_integral_type e;
	enum_integral_type id;
	creator_function_return_type result;
	wrapper_creator_function_type *iWrapper;
	size_t index;
}

void hamster::RegisterObject(leaf_creator_function_type pCreator, EFactoryType eFactoryID) {
	leaf_creator_function_type p;
	enum_integral_type e;
	enum_integral_type id;
	leaf_creator_function_type pCreator;
}

void hamster::UnregisterObject(EFactoryType eFactoryID) {}

void hamster::RegisterWrapper(wrapper_creator_function_type pCreator, EFactoryType eFactoryID) {
	wrapper_creator_function_type p;
	enum_integral_type e;
	enum_integral_type id;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
}

void hamster::UnregisterWrapper(wrapper_creator_function_type pCreator, EFactoryType eFactoryID) {
	wrapper_creator_function_type p;
	enum_integral_type e;
}

char* hamster::GetSingletonName(ESingletonType e) {}

char* hamster::GetFactoryName(EFactoryType e) {}

char* hamster::GetCageName(ECageType e) {}

bool hamster::operator<(registration_pair &lhs, registration_pair &rhs) {}

bool hamster::operator<(registration_pair &lhs, uint32_t rhs) {}

bool hamster::operator<(uint32_t lhs, registration_pair &rhs) {}

uint32_t hamster::MakeSelectorTypeSelectorPair(int selector_type_id, int selector) {}

current_selector_singleton& ri::singleton<hamster::current_selector_singleton>::get() {}

int& hamster::GetCurrentSelectorReference(int selector_type_id) {
	size_t index;
	size_t index;
}

registration_pair_singleton& ri::singleton<hamster::registration_pair_singleton>::get() {}

registration_pair_range hamster::registration_pair_equal_range(uint32_t selector_type_selector_pair) {
	size_t index;
}

void hamster::registration_pair_sorted_insert(registration_pair &pair) {
	size_t index;
	registration_pair &__val;
}

void hamster::RegisterSelectorObjects(uint32_t selector_type_selector_pair) {
	registration_pair_range er;
	uint32_t selector_type_selector_pair;
	size_t index;
}

void hamster::UnregisterSelectorObjects(uint32_t selector_type_selector_pair) {
	registration_pair_range er;
	uint32_t selector_type_selector_pair;
	size_t index;
}

int hamster::GenerateSelectorTypeID() {
	static int id;
	int result;
}

void hamster::RegisterSelectableObject(void (*reg)(/* parameters unknown */), void (*unreg)(/* parameters unknown */), int selector_type_id, int selector) {
	registration_pair new_pair;
	int selector_type_id;
	int selector;
	size_t index;
	int selector_type_id;
	size_t index;
	size_t index;
}

int hamster::GetSelector(int selector_type_id) {
	int selector_type_id;
	size_t index;
	size_t index;
}

bool hamster::IsSelectorUsed(int selector_type_id, int selector) {
	registration_pair_range range;
	uint32_t selector_type_selector_pair;
	size_t index;
}

bool hamster::IsSelectorSet(int selector_type_id, int selector) {
	int selector_type_id;
	size_t index;
	size_t index;
}

creator_function_return_type hamster::CreateObject(ESingletonType eSingletonType) {
	memory_tracker hamster_mem_tracker_object;
	ESingletonType e;
	enum_integral_type e;
	enum_integral_type id;
	creator_function_return_type result;
	wrapper_creator_function_type *iWrapper;
	size_t index;
}

void hamster::RegisterObject(leaf_creator_function_type pCreator, ESingletonType eSingletonType) {
	leaf_creator_function_type p;
	enum_integral_type e;
	enum_integral_type id;
	leaf_creator_function_type pCreator;
}

void hamster::UnregisterObject(ESingletonType eSingletonType) {}

void hamster::RegisterWrapper(wrapper_creator_function_type pCreator, ESingletonType eSingletonType) {
	wrapper_creator_function_type p;
	enum_integral_type e;
	enum_integral_type id;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
}

void hamster::UnregisterWrapper(wrapper_creator_function_type pCreator, ESingletonType eSingletonType) {
	wrapper_creator_function_type p;
	enum_integral_type e;
}

void ri::singleton<hamster::cage_detail::cage_handler_data>::destroy_node() {}

void ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::destroy_node() {
	size_t size;
}

wrapper_creator_function_type* void *(**) find<void *(**), void *(*)>(wrapper_creator_function_type *__first, wrapper_creator_function_type *__last, creator_function_return_type (*&__val)(/* parameters unknown */)) {
	ptrdiff_t __trip_count;
}

void ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::destroy_node() {
	CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334> *this;
	creators_type *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
}

void ri::singleton<hamster::current_selector_singleton>::destroy_node() {}

void ri::singleton<hamster::registration_pair_singleton>::destroy_node() {
	size_t size;
}

void ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::destroy_node() {
	CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199> *this;
	creators_type *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
	fixed_vector<void * (*)(void *),3,ri::fuz_container_failure_policy> *this;
}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

cage_handler_data& ri::singleton<hamster::cage_detail::cage_handler_data>::get() {}

cage_object_registration_refcount* fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy>::insert(cage_object_registration_refcount *at, cage_object_registration_refcount &val) {
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	cage_object_registration_refcount &val;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	cage_object_registration_refcount &from;
	cage_object_registration_refcount *at_ptr;
	size_t num_to_move;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::cage_detail::cage_object_registration_refcount,128,ri::fuz_container_failure_policy> *this;
	cage_object_registration_refcount *from;
	size_t size;
	cage_object_registration_refcount *from;
	cage_object_registration_refcount *to_iterator;
	cage_object_registration_refcount *from_iterator;
}

char* char * ri::temp_string_c<hamster::memory_tracker>(char *format) {
	char *format;
}

CWrappableObjectHandler<hamster::EFactoryType,EFactoryType_File,334>& ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::get() {}

registration_pair* fuz::fixed_vector<hamster::registration_pair, 32, ri::fuz_container_failure_policy>::insert(registration_pair *at, registration_pair &val) {
	fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> *this;
	registration_pair &val;
	fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> *this;
	registration_pair &from;
	registration_pair *at_ptr;
	size_t num_to_move;
	fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::registration_pair,32,ri::fuz_container_failure_policy> *this;
	registration_pair *from;
	size_t size;
	registration_pair *from;
	registration_pair *to_iterator;
	registration_pair *from_iterator;
}

CWrappableObjectHandler<hamster::ESingletonType,ESingletonType_Game,199>& ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::get() {}

registration_pair* hamster::registration_pair * __upper_bound<hamster::registration_pair *, hamster::registration_pair, int>(registration_pair *__first, registration_pair *__last, registration_pair &__val) {
	ptrdiff_t __len;
	ptrdiff_t __half;
	int __n;
	int __n;
	registration_pair &lhs;
}
