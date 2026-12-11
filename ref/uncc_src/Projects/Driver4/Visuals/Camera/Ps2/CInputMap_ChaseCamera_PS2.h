// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_PS2_CINPUTMAP_CHASECAMERA_PS2_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_PS2_CINPUTMAP_CHASECAMERA_PS2_H

extern typed_node<NHamsterInput::CAllocation> _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$t;
extern __vtbl_ptr_type CInputMap_ChaseCamera virtual table[4];
extern CFactory<CInputMap_ChaseCamera,EFactoryType_InputMap_ChaseCamera,ECageType_InputMaps> factory_InputMap_ChaseCamera;
extern deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > > virtual table[5];
extern __vtbl_ptr_type NHamsterInput::CStickWrapper<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > > virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CAllocation *_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation.0$node;

CAllocation* ri::singleton<NHamsterInput::CAllocation>::create_node();
deleter_node*& ri_detail::singleton::deleter_list_begin();
void CInputMap_ChaseCamera::~CInputMap_ChaseCamera(int __in_chrg);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >(ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>,CInputModifier_Scale<RemappedInput> > &input);
CAutoPtr<IStickInput,int> hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >(ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>,CInputModifier_Scale<RemappedInput> > &input);
CInputModifier_Scale<RemappedInput> CInputModifier_Scale<RemappedInput> InputModifier_Scale<RemappedInput>(RemappedInput &input, float fScale);
void ri::singleton<NHamsterInput::CAllocation>::destroy_node();
creator_function_return_type hamster::CCagedObjectCreator<CInputMap_ChaseCamera, IDefineInputMap, 27>::Create();
void ri_detail::singleton::delete_all();
void NHamsterInput::CStickWrapper<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::~CStickWrapper(int __in_chrg);
CAllocation& ri::singleton<NHamsterInput::CAllocation>::get();
void NHamsterInput::CStickWrapper<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::~CStickWrapper(int __in_chrg);
float NHamsterInput::CStickWrapper<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::GetValue();
void NHamsterInput::CStickWrapper<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::Step();
float NHamsterInput::CStickWrapper<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::GetValue();
void NHamsterInput::CStickWrapper<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::Step();
bool in_range__H1ZUi_15fixed_allocatorRCX01N21_b(unsigned int &test, unsigned int &begin, unsigned int &end);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_Camera_Ps2_CInputMap_ChaseCamera_PS2.cppIDaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_PS2_CINPUTMAP_CHASECAMERA_PS2_H
