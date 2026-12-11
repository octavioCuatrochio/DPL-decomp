// STATUS: NOT STARTED

#include "CGenericViewport.h"

struct fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> {
private:
	a4 m_array[8];
	size_t m_size;
	
public:
	fixed_vector();
	fixed_vector();
	fixed_vector();
	fixed_vector(fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy>*, int, void);
	size_t size();
	bool empty();
	size_t capacity();
	size_t max_size();
	CAutoPtr<IDrawToViewport,int>& at();
	CAutoPtr<IDrawToViewport,int>& at();
	CAutoPtr<IDrawToViewport,int>& operator[]();
	CAutoPtr<IDrawToViewport,int>& operator[]();
	CAutoPtr<IDrawToViewport,int>* begin();
	CAutoPtr<IDrawToViewport,int>* begin();
	CAutoPtr<IDrawToViewport,int>* end();
	CAutoPtr<IDrawToViewport,int>* end();
	reverse_iterator<hamster::CAutoPtr<IDrawToViewport,int> *> rbegin();
	reverse_iterator<const hamster::CAutoPtr<IDrawToViewport,int> *> rbegin();
	reverse_iterator<hamster::CAutoPtr<IDrawToViewport,int> *> rend();
	reverse_iterator<const hamster::CAutoPtr<IDrawToViewport,int> *> rend();
	CAutoPtr<IDrawToViewport,int>& front();
	CAutoPtr<IDrawToViewport,int>& front();
	CAutoPtr<IDrawToViewport,int>& back();
	CAutoPtr<IDrawToViewport,int>& back();
	void push_back();
	void pop_back();
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy>& operator=();
	void assign();
	CAutoPtr<IDrawToViewport,int>* erase();
	CAutoPtr<IDrawToViewport,int>* erase();
	void clear();
	CAutoPtr<IDrawToViewport,int>* insert();
	void insert();
	void resize();
	void reserve();
	void swap();
private:
	CAutoPtr<IDrawToViewport,int>* typed_array();
	CAutoPtr<IDrawToViewport,int>* typed_array();
	CAutoPtr<IDrawToViewport,int>* indexed_pointer();
	CAutoPtr<IDrawToViewport,int>* indexed_pointer();
	static void validate_container_index(/* parameters unknown */);
	static void validate_container_full(/* parameters unknown */);
	bool equal();
	bool less();
};

struct CGenericViewport : IGenericViewport, IDrawToViewport, IUserCommand {
private:
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> m_vViewports;
	CAutoPtr<IViewport,int> m_piViewport;
	
public:
	CGenericViewport& operator=();
	CGenericViewport();
	CGenericViewport();
	/* vtable[1] */ virtual CGenericViewport(CGenericViewport*, int, void);
	/* vtable[2] */ virtual void RegisterViewport(CAutoPtr<IDrawToViewport,int> piViewport);
	/* vtable[3] */ virtual void UnregisterViewport(CAutoPtr<IDrawToViewport,int> piViewport);
	/* vtable[2] */ virtual void ProcessCommand(char *szCommand);
	/* vtable[2] */ virtual void Draw(CAutoPtr<IViewport,int> piViewport);
};

struct SHamsterObject_OnHeap<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport> {
	SHamsterObject_OnHeap<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport>,hamster::SHamsterObject_InCage<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport,ECageType_End> > : SHamsterObject_OnHeap<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport> {
};

struct CHamsterObject<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport>,hamster::SHamsterObject_InCage<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport,ECageType_End> > {
};

struct CSingleton<CGenericViewport,ESingletonType_GenericViewport,ECageType_End> : CHamsterObject<CGenericViewport,hamster::ESingletonType,ESingletonType_GenericViewport,IGenericViewport,ECageType_End> {
};

struct value<hamster::CAutoPtr<IViewport,int> > {
private:
	CAutoPtr<IViewport,int> t_;
	
public:
	value<hamster::CAutoPtr<IViewport,int> >& operator=();
	value();
	value();
	CAutoPtr<IViewport,int>& get();
	CAutoPtr<IViewport,int>& get();
};

struct list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > {
private:
	arg<1> a1_;
	value<hamster::CAutoPtr<IViewport,int> > a2_;
	
public:
	list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > >& operator=();
	list2();
	list2();
	arg<1> operator[]();
	value<hamster::CAutoPtr<IViewport,int> > operator[]();
	arg<1> operator[]();
	value<hamster::CAutoPtr<IViewport,int> > operator[]();
};

struct cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> > {
private:
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} f_;
	
public:
	cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >& operator=();
	cmf1();
	cmf1();
	void operator()();
};

struct bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > {
private:
	cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> > f_;
	list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > l_;
	
public:
	bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > >& operator=();
	bind_t();
	bind_t();
	void operator()();
	void operator()();
};

__vtbl_ptr_type CGenericViewport::IUserCommand virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CGenericViewport::~CGenericViewport,
		/* .__delta2 = */ 28016
	},
	/* [2] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CGenericViewport::ProcessCommand,
		/* .__delta2 = */ 28632
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CGenericViewport::IDrawToViewport virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGenericViewport::~CGenericViewport,
		/* .__delta2 = */ 28016
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CGenericViewport::Draw,
		/* .__delta2 = */ 28856
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CGenericViewport virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGenericViewport::~CGenericViewport,
		/* .__delta2 = */ 28016
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGenericViewport::RegisterViewport,
		/* .__delta2 = */ 28512
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CGenericViewport::UnregisterViewport,
		/* .__delta2 = */ 28272
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CSingleton<CGenericViewport,ESingletonType_GenericViewport,ECageType_End> singleton_GenericViewport;
arg<1> {anonymous}::_1;
arg<2> {anonymous}::_2;
arg<3> {anonymous}::_3;
arg<4> {anonymous}::_4;
arg<5> {anonymous}::_5;
arg<6> {anonymous}::_6;
arg<7> {anonymous}::_7;
arg<8> {anonymous}::_8;
arg<9> {anonymous}::_9;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

CGenericViewport* CGenericViewport::CGenericViewport() {
	IGenericViewport *this;
	IInterface *this;
	IDrawToViewport *this;
	IInterface *this;
	IUserCommand *this;
	IInterface *this;
	CGenericViewport *pToCopy;
	CGenericViewport *from;
	CGenericViewport *p;
	CGenericViewport *pToCopy;
	CGenericViewport *from;
	CGenericViewport *p;
}

void CGenericViewport::~CGenericViewport(int __in_chrg) {
	CGenericViewport *pToCopy;
	CGenericViewport *from;
	CGenericViewport *p;
	size_t size;
	IGenericViewport *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CGenericViewport::UnregisterViewport(CAutoPtr<IDrawToViewport,int> piViewport) {
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<IDrawToViewport,int> *from;
	size_t size;
}

CAutoPtr<IDrawToViewport,int>* hamster::CAutoPtr<IDrawToViewport, int> * find<hamster::CAutoPtr<IDrawToViewport, int> *, hamster::CAutoPtr<IDrawToViewport, int> >(CAutoPtr<IDrawToViewport,int> *__first, CAutoPtr<IDrawToViewport,int> *__last, CAutoPtr<IDrawToViewport,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<IDrawToViewport,int> &lhs;
	CAutoPtr<IDrawToViewport,int> &rhs;
	CAutoPtr<IDrawToViewport,int> &lhs;
	CAutoPtr<IDrawToViewport,int> &rhs;
	CAutoPtr<IDrawToViewport,int> &lhs;
	CAutoPtr<IDrawToViewport,int> &rhs;
	CAutoPtr<IDrawToViewport,int> &lhs;
	CAutoPtr<IDrawToViewport,int> &rhs;
	CAutoPtr<IDrawToViewport,int> &lhs;
	CAutoPtr<IDrawToViewport,int> &rhs;
	CAutoPtr<IDrawToViewport,int> &lhs;
	CAutoPtr<IDrawToViewport,int> &rhs;
	CAutoPtr<IDrawToViewport,int> &lhs;
	CAutoPtr<IDrawToViewport,int> &rhs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CGenericViewport::RegisterViewport(CAutoPtr<IDrawToViewport,int> piViewport) {
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CGenericViewport::ProcessCommand(char *szCommand) {}

void CGenericViewport::Draw(CAutoPtr<IViewport,int> piViewport) {
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<IDrawToViewport,int>,8,ri::fuz_container_failure_policy> *this;
	size_t index;
}

creator_function_return_type hamster::CHamsterObjectCreator<CGenericViewport, IGenericViewport>::Create() {}

bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > boost::_bi::bind_t<void, boost::_mfi::cmf1<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int> >, boost::_bi::list_av_2<boost::arg<1>, hamster::CAutoPtr<IViewport, int> >::type> boost::bind<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int>, boost::arg<1>, hamster::CAutoPtr<IViewport, int> >(struct {
	short int __delta;
	short int __index;
	union {
		void (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} f, arg<1> a1, CAutoPtr<IViewport,int> a2) {
	struct {
		short int __delta;
		short int __index;
		union {
			void (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} f;
	bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > *this;
	cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> > f;
}

bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > boost::_bi::bind_t<void, boost::_mfi::cmf1<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int> >, boost::_bi::list2<boost::arg<1>, boost::_bi::value<hamster::CAutoPtr<IViewport, int> > > > for_each<hamster::CAutoPtr<IDrawToViewport, int> *, boost::_bi::bind_t<void, boost::_mfi::cmf1<void, IDrawToViewport, hamster::CAutoPtr<IViewport, int> >, boost::_bi::list2<boost::arg<1>, boost::_bi::value<hamster::CAutoPtr<IViewport, int> > > > >(CAutoPtr<IDrawToViewport,int> *__first, CAutoPtr<IDrawToViewport,int> *__last, bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > __f) {
	bind_t<void,boost::_mfi::cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> >,boost::_bi::list2<boost::arg<1>,boost::_bi::value<hamster::CAutoPtr<IViewport,int> > > > *this;
	CAutoPtr<IDrawToViewport,int> &a1;
	CAutoPtr<IDrawToViewport,int> &a1;
	cmf1<void,IDrawToViewport,hamster::CAutoPtr<IViewport,int> > f;
	CAutoPtr<IViewport,int> a1;
	CAutoPtr<IViewport,int> &b1;
}

void _GLOBAL_$I$z__Projects_Driver4_Visuals_CGenericViewport.cppiVaaaa() {}
