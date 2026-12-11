// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_INPUT_SOURCE_INPUT_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_INPUT_SOURCE_INPUT_H

struct IInput : IInterface {
	IInput& operator=();
	IInput();
	IInput();
	/* vtable[1] */ virtual IInput(IInput*, int, void);
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
};

struct CAutoPtr<IInput,int> {
	IInput *m_pPointer;
	
	CAutoPtr<IInput,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IInput,int>& operator=();
	IInput* operator->();
	IInput* operator IInput *();
	bool operator<();
};

enum EInputAction {
	EInputAction_Pause = 0,
	EInputAction_NoController = 1,
	EInputAction_Camera_LookLeftRight = 2,
	EInputAction_Camera_LookForwardBack = 3,
	EInputAction_Frontend_Begin = 4,
	EInputAction_Menu_Up = 5,
	EInputAction_Menu_Down = 6,
	EInputAction_Menu_Left = 7,
	EInputAction_Menu_Right = 8,
	EInputAction_Menu_Select = 9,
	EInputAction_Menu_Cancel = 10,
	EInputAction_Menu_Start = 11,
	EInputAction_Menu_ExtraFirst = 12,
	EInputAction_Menu_ExtraSecond = 13,
	EInputAction_Pause_MapOrientation = 14,
	EInputAction_Pause_MapZoomIn = 15,
	EInputAction_Pause_MapZoomOut = 16,
	EInputAction_Pause_MapMoveLeft = 17,
	EInputAction_Pause_MapMoveRight = 18,
	EInputAction_Pause_MapMoveUp = 19,
	EInputAction_Pause_MapMoveDown = 20,
	EInputAction_Pause_MapRotateCW = 21,
	EInputAction_Pause_MapRotateCCW = 22,
	EInputAction_Pause_MapNextItem = 23,
	EInputAction_Pause_MapPrevItem = 24,
	EInputAction_Pause_MapShowLastItem = 25,
	EInputAction_Pause_MapDescribeInterest = 26,
	EInputAction_Pause_MapMarker = 27,
	EInputAction_Pause_Character_Teleport = 28,
	EInputAction_Movie_Skip = 29,
	EInputAction_Jukebox_NextTrack = 30,
	EInputAction_Jukebox_PrevTrack = 31,
	EInputAction_Frontend_End = 32,
	EInputAction_Simulation_Begin = 33,
	EInputAction_ActionButton = 34,
	EInputAction_SkipButton = 35,
	EInputAction_Vehicle_Steer = 36,
	EInputAction_Vehicle_Digital_Steer_Left = 37,
	EInputAction_Vehicle_Digital_Steer_Right = 38,
	EInputAction_Vehicle_Accelerate = 39,
	EInputAction_Vehicle_Accelerate_Alt = 40,
	EInputAction_Vehicle_BurnOut = 41,
	EInputAction_Vehicle_BurnOut_Alt = 42,
	EInputAction_Vehicle_HandBrake = 43,
	EInputAction_Vehicle_Reverse = 44,
	EInputAction_Vehicle_Reverse_Alt = 45,
	EInputAction_Vehicle_Horn = 46,
	EInputAction_Vehicle_Nitro = 47,
	EInputAction_Vehicle_Action1 = 48,
	EInputAction_Vehicle_LeanFB = 49,
	EInputAction_Vehicle_Digital_Lean_Forward = 50,
	EInputAction_Vehicle_Digital_Lean_Back = 51,
	EInputAction_Vehicle_Crane_RotateCab = 52,
	EInputAction_Vehicle_Crane_LiftArm = 53,
	EInputAction_Vehicle_Crane_ExtendArm = 54,
	EInputAction_Vehicle_Crane_ExtendMagnet = 55,
	EInputAction_Vehicle_Crane_ActivateMagnet = 56,
	EInputAction_Vehicle_Tank_RotateTurret = 57,
	EInputAction_Vehicle_Tank_LiftGun = 58,
	EInputAction_Vehicle_Tank_Fire = 59,
	EInputAction_Vehicle_GetOut = 60,
	EInputAction_Vehicle_Shoot = 61,
	EInputAction_Vehicle_LockOn = 62,
	EInputAction_Vehicle_Reload = 63,
	EInputAction_Vehicle_SwapWeapon = 64,
	EInputAction_Vehicle_SwapPrevWeapon = 65,
	EInputAction_Character_Walk_BackForward = 66,
	EInputAction_Character_Turn_LeftRight = 67,
	EInputAction_Character_Look_LeftRight = 68,
	EInputAction_Character_Look_UpDown = 69,
	EInputAction_Character_Draw_Holster_Gun = 70,
	EInputAction_Character_PreviousTarget = 71,
	EInputAction_Character_NextTarget = 72,
	EInputAction_Character_LockOn = 73,
	EInputAction_Character_Crouch = 74,
	EInputAction_Character_SwapWeapon = 75,
	EInputAction_Character_SwapPrevWeapon = 76,
	EInputAction_Character_Reload = 77,
	EInputAction_Character_FreeAim = 78,
	EInputAction_Character_ForceHolster = 79,
	EInputAction_Character_CentreCamera = 80,
	EInputAction_Character_AimUpDown = 81,
	EInputAction_Character_GetIntoAVehicle = 82,
	EInputAction_Character_Shoot = 83,
	EInputAction_RestartMission = 84,
	EInputAction_Simulation_End = 85,
	EInputAction_Visuals_Begin = 86,
	EInputAction_Camera_Change = 87,
	EInputAction_Camera_Thrill_Pressure = 88,
	EInputAction_Camera_Thrill_Toggle = 89,
	EInputAction_Camera_Thrill_Switch = 90,
	EInputAction_Camera_LookLeft = 91,
	EInputAction_Camera_LookRight = 92,
	EInputAction_Camera_LookForward = 93,
	EInputAction_Camera_LookBack = 94,
	EInputAction_Visuals_End = 95,
	EInputAction_Camera_SecondSpeed = 96,
	EInputAction_Camera_Move_BackForward = 97,
	EInputAction_Camera_Move_LeftRight = 98,
	EInputAction_Camera_Move_UpDown = 99,
	EInputAction_Camera_Rotate_LeftRight = 100,
	EInputAction_Camera_Rotate_UpDown = 101,
	EInputAction_Camera_Rotate_Z = 102,
	EInputAction_PhysicsPrimitiveDebugRendering = 103,
	EInputAction_no_comma = 104
};

struct IInputManager_detail : IInterface {
	IInputManager_detail& operator=();
	IInputManager_detail();
	IInputManager_detail();
	/* vtable[1] */ virtual IInputManager_detail(IInputManager_detail*, int, void);
	/* vtable[2] */ virtual CAutoPtr<const Input_impl,int> get_input();
	/* vtable[3] */ virtual void Reconnect();
	/* vtable[4] */ virtual void Reconnect();
};

struct Input_impl {
private:
	float value_;
	bool debounce_;
	
public:
	Input_impl& operator=();
	Input_impl(DataUnion *&datum, DataUnion *check);
	Input_impl();
	void Update(DataUnion *&datum, DataUnion *check);
	void Reconnect(DataUnion *&datum, DataUnion *check);
	bool IsPressed();
	float GetValue();
};

struct CAutoPtr<const Input_impl,int> {
	Input_impl *m_pPointer;
	
	CAutoPtr<const Input_impl,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const Input_impl,int>& operator=();
	Input_impl* operator->();
	Input_impl* operator Input_impl *();
	bool operator<();
};

// warning: multiple differing types with the same name (name not equal)
struct Header {
	uint number_of_actions;
};

struct Action {
	uint8 is_signed;
	uint8 number_of_inputs;
};

// warning: multiple differing types with the same name (size not equal)
struct Input {
	uint16 enum_value;
	uint8 type;
	uint8 direction;
};

union DataUnion {
	Header h;
	Action a;
	Input i;
};

struct IDefineInputMap : IInterface {
	IDefineInputMap& operator=();
	IDefineInputMap();
	IDefineInputMap();
	/* vtable[1] */ virtual IDefineInputMap(IDefineInputMap*, int, void);
	/* vtable[2] */ virtual void DefineInputMap();
};

struct CAutoPtr<Input_impl,int> {
	Input_impl *m_pPointer;
	
	CAutoPtr<Input_impl,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<Input_impl,int>& operator=();
	Input_impl* operator->();
	Input_impl* operator Input_impl *();
	bool operator<();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,8> {
	type x[2];
};

struct CAutoObject<Input_impl> {
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,8> m_type;
	CAutoPtr<Input_impl,int> m_ptr;
	
	CAutoObject();
	CAutoObject();
	CAutoObject<Input_impl>& operator=();
	Input_impl* operator->();
	Input_impl* operator->();
	Input_impl operator Input_impl();
	void swap();
	void swap();
	CAutoObject(CAutoObject<Input_impl>*, int, void);
};

struct fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> {
private:
	a4 m_array[768];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoObject<Input_impl>& at();
	CAutoObject<Input_impl>& at();
	CAutoObject<Input_impl>& operator[]();
	CAutoObject<Input_impl>& operator[]();
	CAutoObject<Input_impl>* begin();
	CAutoObject<Input_impl>* begin();
	CAutoObject<Input_impl>* end();
	CAutoObject<Input_impl>* end();
	reverse_iterator<hamster::CAutoObject<Input_impl> *> rbegin();
	reverse_iterator<const hamster::CAutoObject<Input_impl> *> rbegin();
	reverse_iterator<hamster::CAutoObject<Input_impl> *> rend();
	reverse_iterator<const hamster::CAutoObject<Input_impl> *> rend();
	CAutoObject<Input_impl>& front();
	CAutoObject<Input_impl>& front();
	CAutoObject<Input_impl>& back();
	CAutoObject<Input_impl>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoObject<Input_impl>* erase();
	CAutoObject<Input_impl>* erase();
	void clear();
	CAutoObject<Input_impl>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoObject<Input_impl>* typed_array();
	CAutoObject<Input_impl>* typed_array();
	CAutoObject<Input_impl>* indexed_pointer();
	CAutoObject<Input_impl>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct InputManager {
private:
	EInputAction first_action_;
	DataUnion *mappings_;
	DataUnion *mappings_buffer_end_;
	fixed_vector<hamster::CAutoObject<Input_impl>,256,ri::fuz_container_failure_policy> actions_;
	
public:
	InputManager& operator=();
	InputManager(EInputAction first, DataUnion *data, DataUnion *check);
	InputManager();
	InputManager(InputManager*, int, void);
	void Step();
	void Reconnect(CAutoPtr<const Input_impl,int> input);
	void Reconnect();
	CAutoPtr<const Input_impl,int> get_input(EInputAction action);
};

struct IButtonInput : IInput {
	IButtonInput& operator=();
	IButtonInput();
	IButtonInput();
	/* vtable[1] */ virtual IButtonInput(IButtonInput*, int, void);
	/* vtable[4] */ virtual bool IsPressed();
};

struct CAutoPtr<IButtonInput,int> {
	IButtonInput *m_pPointer;
	
	CAutoPtr<IButtonInput,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IButtonInput,int>& operator=();
	IButtonInput* operator->();
	IButtonInput* operator IButtonInput *();
	bool operator<();
};

struct CButton {
private:
	GAMEPAD_BUTTON m_eButton;
	GAMEPAD_ID m_ePadID;
	float m_fValue;
	
public:
	CButton& operator=();
	CButton();
	CButton();
	bool IsPressed();
	float GetValue();
	void Step();
};

struct CStick {
	GAMEPAD_STICK m_eStick;
	GAMEPAD_ID m_ePadID;
	float m_fValue;
	
	CStick& operator=();
	CStick();
	CStick();
	float GetValue();
	void Step();
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const EInputAction,CInputMap::SButton>,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,fuz::fixed_list_node_pointers> *data;
};

// warning: multiple differing types with the same name (type name not equal)
union debug_union {
	fixed_list_node_pointers *ptr;
	fixed_node<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,fuz::fixed_list_node_pointers> *data;
};

extern typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t;
extern __vtbl_ptr_type CInputMap virtual table[15];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CFactory<CInputMap,EFactoryType_InputMap,ECageType_HamsterInputMaps> factory_InputMap;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;
extern __vtbl_ptr_type NHamsterInput::CButtonWrapper<RemappedInput> virtual table[6];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<NHamsterInput::CStick> virtual table[5];
extern __vtbl_ptr_type NHamsterInput::CButtonWrapper<NHamsterInput::CButton> virtual table[6];

void CInputMap::~CInputMap(int __in_chrg);
float detail::get_current_value(Input data);
CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key);
pair<fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_const_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key);
void InputManager::~InputManager(int __in_chrg);
float detail::ReadAction(DataUnion *&datum, DataUnion *check);
void detail::SkipAction(DataUnion *&datum, DataUnion *check);
void void hamster::SHamsterDelete::operator()<IDefineInputMap>(IDefineInputMap *pPointer);
void ri::singleton<NHamsterInput::CAllocation>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CInputMap, IInputMap, 6>::Create();
void ri_detail::singleton::delete_all();
CAllocation& ri::singleton<NHamsterInput::CAllocation>::get();
CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<NHamsterInput::CButton>(CButton &input);
SButton& fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[](EInputAction &key);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<NHamsterInput::CStick>(CStick &input);
CAutoPtr<IStickInput,int>& fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[](EInputAction &key);
CAutoPtr<IInput,int>& fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[](EInputAction &key);
CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<RemappedInput>(RemappedInput &input);
CAutoPtr<Input_impl,int> hamster::CAutoPtr<Input_impl, int> hamster::addr<Input_impl>(CAutoObject<Input_impl> &obj);
CAutoPtr<const Input_impl,int> hamster::CAutoPtr<Input_impl, int> hamster::addr<Input_impl>(CAutoObject<Input_impl> &obj);
read_signed_action detail::read_signed_action detail::process_signed_action<detail::read_signed_action>(DataUnion *&datum, DataUnion *check, read_signed_action f);
read_unsigned_input detail::read_unsigned_input detail::process_unsigned_action<detail::read_unsigned_input>(DataUnion *&datum, DataUnion *check, read_unsigned_input f);
skip_signed_action detail::skip_signed_action detail::process_signed_action<detail::skip_signed_action>(DataUnion *&datum, DataUnion *check, skip_signed_action f);
skip_unsigned_input detail::skip_unsigned_input detail::process_unsigned_action<detail::skip_unsigned_input>(DataUnion *&datum, DataUnion *check, skip_unsigned_input f);
void NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::~CButtonWrapper(int __in_chrg);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,CInputMap::SButton>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key);
void NHamsterInput::CStickWrapper<NHamsterInput::CStick>::~CStickWrapper(int __in_chrg);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IStickInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key);
pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const EInputAction,hamster::CAutoPtr<IInput,int> >,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range(EInputAction &key);
void NHamsterInput::CButtonWrapper<RemappedInput>::~CButtonWrapper(int __in_chrg);
float NHamsterInput::CStickWrapper<NHamsterInput::CStick>::GetValue();
void NHamsterInput::CStickWrapper<NHamsterInput::CStick>::Step();
float NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::GetValue();
void NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::Step();
bool NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::IsPressed();
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end);
void _GLOBAL_$I$z__Projects_Hamster_02.28_d4_Hamster_Input_source_input.cpplsaaaa();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_INPUT_SOURCE_INPUT_H
