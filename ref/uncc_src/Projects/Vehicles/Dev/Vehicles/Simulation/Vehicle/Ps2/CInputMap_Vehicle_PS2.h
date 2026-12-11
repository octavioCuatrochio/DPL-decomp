// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_PS2_CINPUTMAP_VEHICLE_PS2_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_PS2_CINPUTMAP_VEHICLE_PS2_H

struct CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > {
private:
	CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> m_input;
	float m_fScale;
	
public:
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> >& operator=();
	CInputModifier_Scale();
	CInputModifier_Scale();
	float GetValue();
	bool IsPressed();
	void Enable();
	void Step();
};

struct CInputModifier_DigitalSteer<RemappedInput,RemappedInput> {
private:
	CInputModifier_Scale<CInputModifier_TwoButtonsToStick<RemappedInput,RemappedInput> > stick;
	float m_fValue;
	float m_fPreviousValue;
	
public:
	CInputModifier_DigitalSteer<RemappedInput,RemappedInput>& operator=();
	CInputModifier_DigitalSteer();
	CInputModifier_DigitalSteer();
	float GetValue();
	void Enable();
	void Step();
};

struct CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > {
private:
	CInputModifier_AnalogueSteer<RemappedInput> m_first;
	CInputModifier_DigitalSteer<RemappedInput,RemappedInput> m_second;
	
public:
	CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> >& operator=();
	CInputModifier_Either();
	CInputModifier_Either();
	float GetValue();
	bool IsPressed();
	void Enable();
	void Step();
};

struct CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> > : IButtonInput {
private:
	CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> m_input;
	
public:
	CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> >& operator=();
	CButtonWrapper();
	/* vtable[1] */ virtual CButtonWrapper(CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> >*, int, void);
	CButtonWrapper();
	/* vtable[4] */ virtual bool IsPressed();
	bool WasPressed();
	/* vtable[2] */ virtual float GetValue();
	/* vtable[3] */ virtual void Step();
	static void* operator new(/* parameters unknown */);
	static void operator delete(/* parameters unknown */);
};

extern typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t;
extern __vtbl_ptr_type CInputMap_Vehicle virtual table[4];
extern CFactory<CInputMap_Vehicle,EFactoryType_InputMap_Vehicle,ECageType_InputMaps> factory_InputMap_Vehicle;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> > virtual table[6];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > > virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;

void CInputModifier_DigitalSteer<RemappedInput, RemappedInput>::Step();
CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node();
void CInputMap_Vehicle::~CInputMap_Vehicle(int __in_chrg);
deleter_node*& ri_detail::singleton::deleter_list_begin();
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >(CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > &input);
CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >(CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> &input);
CInputModifier_AnalogueSteer<RemappedInput> CInputModifier_AnalogueSteer<RemappedInput> InputModifier_AnalogueSteer<RemappedInput>(RemappedInput &stick);
CInputModifier_DigitalSteer<RemappedInput,RemappedInput> CInputModifier_DigitalSteer<RemappedInput, RemappedInput> InputModifier_DigitalSteer<RemappedInput, RemappedInput>(RemappedInput &left, RemappedInput &right);
CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>,CInputModifier_DigitalSteer<RemappedInput,RemappedInput> > CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > InputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >(CInputModifier_AnalogueSteer<RemappedInput> &first, CInputModifier_DigitalSteer<RemappedInput,RemappedInput> &second);
void ri::singleton<NHamsterInput::CAllocation>::destroy_node();
CInputModifier_Scale<RemappedInput> CInputModifier_Scale<RemappedInput> InputModifier_Scale<RemappedInput>(RemappedInput &input, float fScale);
CInputModifier_Either<CInputModifier_Scale<RemappedInput>,RemappedInput> CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> InputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput>(CInputModifier_Scale<RemappedInput> &first, RemappedInput &second);
creator_function_return_type hamster::CCagedObjectCreator<CInputMap_Vehicle, IDefineInputMap, 27>::Create();
float CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput>::GetValue();
void CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >::Step();
void ri_detail::singleton::delete_all();
void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::~CStickWrapper(int __in_chrg);
CAllocation& ri::singleton<NHamsterInput::CAllocation>::get();
void NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::~CButtonWrapper(int __in_chrg);
float NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::GetValue();
void NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::Step();
bool NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::IsPressed();
float NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::GetValue();
void NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::Step();
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end);
void _GLOBAL_$I$z__Projects_Vehicles_Dev_Vehicles_Simulation_Vehicle_Ps2_CInputMap_Vehicle_PS2.cppbyaaaa();

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_PS2_CINPUTMAP_VEHICLE_PS2_H
