// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_INPUTMAP_VISUALSINPUTMANAGER_H
#define PROJECTS_DRIVER4_SIMULATION_INPUTMAP_VISUALSINPUTMANAGER_H

struct CContainedNonHamsterObject<InputManager> {
private:
	buffer<ri_detail::type_traits::type_with_alignment::impl<4>::type,3088> m_buffer;
	
public:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject(CContainedNonHamsterObject<InputManager>*, int, void);
	InputManager& GetReference();
	InputManager& GetReference();
	InputManager& operator*();
	InputManager& operator*();
	InputManager* operator->();
	InputManager* operator->();
private:
	CContainedNonHamsterObject();
	CContainedNonHamsterObject<InputManager>& operator=();
};

// warning: multiple differing types with the same name (size not equal)
struct impl : IInputManager_detail {
private:
	CContainedNonHamsterObject<InputManager> m_manager;
	
public:
	impl& operator=();
	impl();
	impl();
	/* vtable[1] */ virtual impl(impl*, int, void);
protected:
	void init(EActionMap type);
public:
	void Step();
	/* vtable[3] */ virtual void Reconnect(CAutoPtr<const Input_impl,int> input);
	/* vtable[4] */ virtual void Reconnect();
	/* vtable[2] */ virtual CAutoPtr<const Input_impl,int> get_input(EInputAction eAction);
};

extern CSingleton<VisualsInputManager,ESingletonType_InputManager_Visuals,ECageType_End> inputmanager_visuals;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type VisualsInputManager virtual table[6];
extern __vtbl_ptr_type IInterface virtual table[3];

creator_function_return_type hamster::CHamsterObjectCreator<VisualsInputManager, IInputManager_detail>::Create();
void VisualsInputManager::~VisualsInputManager(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Simulation_InputMap_VisualsInputManager.cppIAaaaa();

#endif // PROJECTS_DRIVER4_SIMULATION_INPUTMAP_VISUALSINPUTMANAGER_H
