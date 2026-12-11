// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CGENERICVIEWPORT_H
#define PROJECTS_DRIVER4_VISUALS_CGENERICVIEWPORT_H

struct CAutoPtr<IDrawToViewport,int> {
	IDrawToViewport *m_pPointer;
	
	CAutoPtr<IDrawToViewport,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IDrawToViewport,int>& operator=();
	IDrawToViewport* operator->();
	IDrawToViewport* operator IDrawToViewport *();
	bool operator<();
};

struct IDrawToViewport : IInterface {
	IDrawToViewport& operator=();
	IDrawToViewport();
	IDrawToViewport();
	/* vtable[1] */ virtual IDrawToViewport(IDrawToViewport*, int, void);
	/* vtable[2] */ virtual void Draw();
};

struct arg<1> {
};

struct IGenericViewport : IInterface {
	IGenericViewport& operator=();
	IGenericViewport();
	IGenericViewport();
	/* vtable[1] */ virtual IGenericViewport(IGenericViewport*, int, void);
	/* vtable[2] */ virtual void RegisterViewport();
	/* vtable[3] */ virtual void UnregisterViewport();
};

extern __vtbl_ptr_type CGenericViewport::IUserCommand virtual table[4];
extern __vtbl_ptr_type CGenericViewport::IDrawToViewport virtual table[4];
extern __vtbl_ptr_type CGenericViewport virtual table[5];
extern __vtbl_ptr_type IInterface virtual table[3];
extern CSingleton<CGenericViewport,ESingletonType_GenericViewport,ECageType_End> singleton_GenericViewport;
extern arg<1> {anonymous}::_1;
extern arg<2> {anonymous}::_2;
extern arg<3> {anonymous}::_3;
extern arg<4> {anonymous}::_4;
extern arg<5> {anonymous}::_5;
extern arg<6> {anonymous}::_6;
extern arg<7> {anonymous}::_7;
extern arg<8> {anonymous}::_8;
extern arg<9> {anonymous}::_9;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CGenericViewport::~CGenericViewport(int __in_chrg);
CAutoPtr<IDrawToViewport,int>* hamster::CAutoPtr<IDrawToViewport, int> * find<hamster::CAutoPtr<IDrawToViewport, int> *, hamster::CAutoPtr<IDrawToViewport, int> >(CAutoPtr<IDrawToViewport,int> *__first, CAutoPtr<IDrawToViewport,int> *__last, CAutoPtr<IDrawToViewport,int> &__val);
creator_function_return_type hamster::CHamsterObjectCreator<CGenericViewport, IGenericViewport>::Create();
bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > boost::_bi::bind_t<void, boost::_mfi::cmf1<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int> >, boost::_bi::list_av_2<boost::arg<1>, hamster::CAutoPtr<IViewport, int> >::type> boost::bind<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int>, boost::arg<1>, hamster::CAutoPtr<IViewport, int> >(struct {
	short int __delta;
	short int __index;
	union {
		void (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} f, arg<1> a1, CAutoPtr<IViewport,int> a2);
bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > boost::_bi::bind_t<void, boost::_mfi::cmf1<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int> >, boost::_bi::list2<boost::arg<1>, boost::_bi::value<hamster::CAutoPtr<IViewport, int> > > > for_each<hamster::CAutoPtr<IDrawToViewport, int> *, boost::_bi::bind_t<void, boost::_mfi::cmf1<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int> >, boost::_bi::list2<boost::arg<1>, boost::_bi::value<hamster::CAutoPtr<IViewport, int> > > > >(CAutoPtr<IDrawToViewport,int> *__first, CAutoPtr<IDrawToViewport,int> *__last, bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > __f);
void _GLOBAL_$I$z__Projects_Driver4_Visuals_CGenericViewport.cppiVaaaa();

#endif // PROJECTS_DRIVER4_VISUALS_CGENERICVIEWPORT_H
