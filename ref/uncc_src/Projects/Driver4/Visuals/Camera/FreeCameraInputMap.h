// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_FREECAMERAINPUTMAP_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_FREECAMERAINPUTMAP_H

struct BlockIndex {
	unsigned int n;
};

struct yes {
	char a[2];
};

struct IStickInput : IInput {
};

struct singleton<NHamsterInput::CAllocation> {
	singleton<NHamsterInput::CAllocation>& operator=();
	singleton();
	singleton();
	static CAllocation& get(/* parameters unknown */);
private:
	static CAllocation* create_node(/* parameters unknown */);
	static void destroy_node(/* parameters unknown */);
};

struct Allocator<16,80,4> {
private:
	MemoryBlocks<16,80,4> blocks_;
	
public:
	Allocator<16,80,4>& operator=();
	Allocator();
	Allocator();
	void* allocate();
	bool deallocate();
	void* operator()();
	bool operator()();
	bool belongs();
};

struct Allocator<32,32,4> {
private:
	MemoryBlocks<32,32,4> blocks_;
	
public:
	Allocator<32,32,4>& operator=();
	Allocator();
	Allocator();
	void* allocate();
	bool deallocate();
	void* operator()();
	bool operator()();
	bool belongs();
};

struct Allocator<64,64,4> {
private:
	MemoryBlocks<64,64,4> blocks_;
	
public:
	Allocator<64,64,4>& operator=();
	Allocator();
	Allocator();
	void* allocate();
	bool deallocate();
	void* operator()();
	bool operator()();
	bool belongs();
};

struct CAllocation : singleton<NHamsterInput::CAllocation> {
private:
	Allocator<16,80,4> table16_;
	BlockIndex block_index16_;
	Allocator<32,32,4> table32_;
	BlockIndex block_index32_;
	Allocator<64,64,4> table64_;
	BlockIndex block_index64_;
	
public:
	CAllocation& operator=();
	CAllocation();
	CAllocation();
	void* Allocate(unsigned int n);
	void Deallocate(void *address);
};

struct CAutoPtr<IStickInput,int> {
	IStickInput *m_pPointer;
	
	CAutoPtr<IStickInput,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IStickInput,int>& operator=();
	IStickInput* operator->();
	IStickInput* operator IStickInput *();
	bool operator<();
};

struct buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,6416> {
	type x[1604];
};

struct typed_node<NHamsterInput::CAllocation> {
	deleter_node node;
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,6416> type;
};

extern bool camera::g_bExtraControls;
extern typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t;
extern __vtbl_ptr_type camera::CFreeCamera_DefineInputMap virtual table[4];
extern CFactory<camera::CFreeCamera_DefineInputMap,EFactoryType_InputMap_FreeCamera,ECageType_InputMaps> camera::g_cFreeCameraInputMap;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton> virtual table[6];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > > virtual table[5];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > > virtual table[5];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<CInputModifier_Drift<NHamsterInput::CStick> > virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;

IInputMap* camera::CreateFreeCameraInputMap(GAMEPAD_ID ePad, bool bMcKennaOnly);
CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node();
void camera::CFreeCamera_DefineInputMap::~CFreeCamera_DefineInputMap(int __in_chrg);
deleter_node*& ri_detail::singleton::deleter_list_begin();
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Drift<NHamsterInput::CStick> >(CInputModifier_Drift<NHamsterInput::CStick> &input);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >(CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton> > &input);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >(CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton>,NHamsterInput::CStick> > &input);
CAutoPtr<IButtonInput,int> hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<NHamsterInput::CNullButton>(CNullButton &input);
CInputModifier_Drift<NHamsterInput::CStick>* CInputModifier_Drift<NHamsterInput::CStick>::CInputModifier_Drift(CStick &input, float abs_increase_drift_factor, float abs_decrease_drift_factor);
void ri::singleton<NHamsterInput::CAllocation>::destroy_node();
CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton> CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> InputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>(CButton &minus, CButton &plus);
CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton> >* CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> >::CInputModifier_Drift(CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton> &input, float abs_increase_drift_factor, float abs_decrease_drift_factor);
CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton>,NHamsterInput::CStick> CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> InputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick>(CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton> &first, CStick &second);
CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton>,NHamsterInput::CStick> >* CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> >::CInputModifier_Drift(CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton,NHamsterInput::CButton>,NHamsterInput::CStick> &input, float abs_increase_drift_factor, float abs_decrease_drift_factor);
creator_function_return_type hamster::CCagedObjectCreator<camera::CFreeCamera_DefineInputMap, IDefineInputMap, 27>::Create();
void CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> >::Step();
void CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> >::Step();
void ri_detail::singleton::delete_all();
void NHamsterInput::CStickWrapper<CInputModifier_Drift<NHamsterInput::CStick> >::~CStickWrapper(int __in_chrg);
CAllocation& ri::singleton<NHamsterInput::CAllocation>::get();
void NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >::~CStickWrapper(int __in_chrg);
void NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >::~CStickWrapper(int __in_chrg);
void NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::~CButtonWrapper(int __in_chrg);
float NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::GetValue();
void NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::Step();
bool NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::IsPressed();
float NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >::GetValue();
void NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >::Step();
float NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >::GetValue();
void NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >::Step();
float NHamsterInput::CStickWrapper<CInputModifier_Drift<NHamsterInput::CStick> >::GetValue();
void NHamsterInput::CStickWrapper<CInputModifier_Drift<NHamsterInput::CStick> >::Step();
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_FreeCameraInputMap.cppTRaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_FREECAMERAINPUTMAP_H
