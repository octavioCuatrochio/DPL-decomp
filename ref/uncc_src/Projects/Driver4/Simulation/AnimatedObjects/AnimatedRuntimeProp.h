// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMATEDRUNTIMEPROP_H
#define PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMATEDRUNTIMEPROP_H

struct CAutoPtr<PropManager,int> {
	PropManager *m_pPointer;
	
	CAutoPtr<PropManager,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<PropManager,int>& operator=();
	PropManager* operator->();
	PropManager* operator PropManager *();
	bool operator<();
};

struct AnimProp : link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> {
private:
	MAm4 m_initial_prop_to_world;
	Context m_anim_context;
	Handle m_prop_handle;
	uint32_t m_issue_number;
	bool m_owns_prop;
	CAutoPtr<PropManager,int> m_prop_manager;
	
public:
	AnimProp& operator=();
	AnimProp();
private:
	AnimProp();
	AnimProp(AnimProp*, int, void);
	Handle Create(AnimData &anim_data, Handle prop_handle, bool owns_prop);
	void Clear();
	void Step(MAv2ref spool_centre, float spool_radiusSq);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void anim_obj::AnimProp::~AnimProp(int __in_chrg);
void void ri::chain::unlink<anim_obj::AnimProp, ri::chain::impl::DefaultGroupId>(link<anim_obj::AnimProp,ri::chain::impl::DefaultGroupId> &what);

#endif // PROJECTS_DRIVER4_SIMULATION_ANIMATEDOBJECTS_ANIMATEDRUNTIMEPROP_H
