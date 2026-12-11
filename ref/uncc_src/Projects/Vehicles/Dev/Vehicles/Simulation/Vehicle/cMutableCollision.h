// STATUS: NOT STARTED

#ifndef PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CMUTABLECOLLISION_H
#define PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CMUTABLECOLLISION_H

typedef float PHreal;

struct sMotion {
	MAv4 vel;
	MAv4 avel;
};

struct cMutableCollisionShape {
protected:
	unsigned char m_CopySpace[1552];
	sMotion m_RelativeMotion[6];
	float m_Bounds[4];
	MAm4 m_BITrans;
	uint m_OriginalCount;
	PHcollisionModel *m_pOverride;
	
public:
	cMutableCollisionShape& operator=();
	cMutableCollisionShape();
	cMutableCollisionShape();
	cMutableCollisionShape(cMutableCollisionShape*, int, void);
	void InitialiseBaseShape(PHcollisionModel *pCol);
	void ResetExtraPrims();
	void AddPrimitive(PHprimitive *pPrim, MAm4 &trans, MAv4ref vel, MAv4ref avel);
	void Update(PHobject *pPhys);
	PHcollisionModel* GetPhysicsModel();
	bool GetRelativeMotion(uint primitive, MAv4 &pos, MAv4 &vel, MAv4 &avel);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void cMutableCollisionShape::~cMutableCollisionShape(int __in_chrg);

#endif // PROJECTS_VEHICLES_DEV_VEHICLES_SIMULATION_VEHICLE_CMUTABLECOLLISION_H
