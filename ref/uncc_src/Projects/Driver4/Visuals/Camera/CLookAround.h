// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_CLOOKAROUND_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_CLOOKAROUND_H

struct CAngle {
private:
	float m_fAngle;
	
public:
	CAngle& operator=();
	CAngle();
	CAngle();
	CAngle();
	CAngle& operator+=();
	CAngle& operator-=();
	CAngle& operator*=();
	CAngle& operator/=();
	float get_float();
	CAngle lerp();
private:
	static float MakeBetweenPiAndMinusPi(/* parameters unknown */);
};

struct CCatchUp<NDriver3Utilities::CAngle> : SCatchUp<NDriver3Utilities::CAngle> {
	CCatchUp<NDriver3Utilities::CAngle>& operator=();
	CCatchUp();
	CCatchUp();
	void SetTarget();
	void Snap();
};

struct CLookAround {
private:
	CCatchUp<NDriver3Utilities::CAngle> m_fHeading;
	CAngle m_fPreviousHeading;
	bool m_bSwitch;
	
public:
	CLookAround& operator=();
	CLookAround(IInputMap *piInputMap);
	CLookAround();
	void Step(IInputMap *piInputMap);
	float GetHeading();
	bool ShouldSwitch();
private:
	CAngle GetAngle(IInputMap *piInputMap);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_CLOOKAROUND_H
