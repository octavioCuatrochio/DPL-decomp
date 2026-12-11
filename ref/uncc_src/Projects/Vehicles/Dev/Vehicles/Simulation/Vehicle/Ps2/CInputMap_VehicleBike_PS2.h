// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_PS2_CINPUTMAP_VEHICLEBIKE_PS2_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_PS2_CINPUTMAP_VEHICLEBIKE_PS2_H

typedef fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> TInputVector;

struct fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy> {
private:
	a4 m_array[16];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	TValueType& at();
	TValueType& at();
	TValueType& operator[]();
	TValueType& operator[]();
	TValueType* begin();
	TValueType* begin();
	TValueType* end();
	TValueType* end();
	reverse_iterator<hamster::CAutoPtr<IInput,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<IInput,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<IInput,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<IInput,int> *> rend();
	TValueType& front();
	TValueType& front();
	TValueType& back();
	TValueType& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<IInput,int>,16,ri::fuz_container_failure_policy>& operator=();
	void assign();
	TValueType* erase();
	TValueType* erase();
	void clear();
	TValueType* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	TValueType* typed_array();
	TValueType* typed_array();
	TValueType* indexed_pointer();
	TValueType* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CAutoPtr<IRegisterInputMap,int> {
	IRegisterInputMap *m_pPointer;
	
	CAutoPtr<IRegisterInputMap,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IRegisterInputMap,int>& operator=();
	IRegisterInputMap* operator->();
	IRegisterInputMap* operator IRegisterInputMap *();
	bool operator<();
};

struct CGetInput_Button {
private:
	TInputVector m_vInputs;
};

struct CGetInput_Stick {
private:
	TInputVector m_vInputs;
};

struct RemappedInput {
private:
	CAutoPtr<const Input_impl,int> impl_;
	
public:
	RemappedInput& operator=();
	RemappedInput();
	RemappedInput();
	bool IsPressed();
	float GetValue();
	void Step();
};

struct CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> {
private:
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > stick;
	float m_fValue;
	float m_fPreviousValue;
	
public:
	CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput>& operator=();
	CInputModifier_DigitalSteerBike();
	CInputModifier_DigitalSteerBike();
	float GetValue();
	void Enable();
	void Step();
};

struct CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> {
private:
	CInputModifier_Scale<RemappedInput> m_first;
	RemappedInput m_second;
	
public:
	CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput>& operator=();
	CInputModifier_Either();
	CInputModifier_Either();
	float GetValue();
	bool IsPressed();
	void Enable();
	void Step();
};

extern typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t;
extern __vtbl_ptr_type CInputMap_VehicleBike virtual table[4];
extern CFactory<CInputMap_VehicleBike,EFactoryType_InputMap_VehicleBike,ECageType_InputMaps> factory_InputMap_VehicleBike;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> > virtual table[6];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > > virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > > virtual table[5];

void CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput>::Step();
CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node();
void CInputMap_VehicleBike::~CInputMap_VehicleBike(int __in_chrg);
deleter_node*& ri_detail::singleton::deleter_list_begin();
void RegisterLeanFBAction(CAutoPtr<IRegisterInputMap,int> piInputMap, CGetInput_Stick &getStick);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >(CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> > &input);
CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >(CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> &input);
CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> InputModifier_DigitalSteerBike<RemappedInput, RemappedInput>(RemappedInput &left, RemappedInput &right);
void ri::singleton<NHamsterInput::CAllocation>::destroy_node();
CInputModifier_AnalogueSteer<RemappedInput> CInputModifier_AnalogueSteer<RemappedInput> InputModifier_AnalogueSteer<RemappedInput>(RemappedInput &stick);
CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> > CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > InputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> >(CInputModifier_AnalogueSteer<RemappedInput> &first, CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> &second);
CInputModifier_Scale<RemappedInput> CInputModifier_Scale<RemappedInput> InputModifier_Scale<RemappedInput>(RemappedInput &input, float fScale);
CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> InputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput>(CInputModifier_Scale<RemappedInput> &first, RemappedInput &second);
creator_function_return_type hamster::CCagedObjectCreator<CInputMap_VehicleBike, IDefineInputMap, 27>::Create();
float CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput>::GetValue();
void CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> >::Step();
void ri_detail::singleton::delete_all();
CAllocation& ri::singleton<NHamsterInput::CAllocation>::get();
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >(CInputModifier_Either<RemappedInput,CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> > &input);
void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::~CStickWrapper(int __in_chrg);
void NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::~CButtonWrapper(int __in_chrg);
CInputModifier_Either<RemappedInput,CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> > CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > InputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> >(RemappedInput &first, CInputModifier_DigitalSteerBike<RemappedInput,RemappedInput> &second);
float NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::GetValue();
void NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::Step();
bool NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::IsPressed();
float NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::GetValue();
void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::Step();
void NHamsterInput::CStickWrapper<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::~CStickWrapper(int __in_chrg);
float NHamsterInput::CStickWrapper<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::GetValue();
void NHamsterInput::CStickWrapper<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::Step();
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_Ps2_CInputMap_VehicleBike_PS2.cpp2Gaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_PS2_CINPUTMAP_VEHICLEBIKE_PS2_H
