// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_ACTORS_PATH_LIFEACTOR_PATH_H
#define PROJECTS_DRIVER4_LIFE_ACTORS_PATH_LIFEACTOR_PATH_H

// warning: multiple differing types with the same name (size not equal)
struct Class : ILifeActor {
private:
	CAutoPtr<CLifeEventData,int> m_pOwner;
	uint64 m_UID;
	MAv4 m_startPosition;
	unsigned char m_AISplineLineArraySize;
	LineClass m_AISplineLineArray[31];
	float m_length;
	float m_reciprocalLength;
	
public:
	Class& operator=();
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	Class();
	Class();
	/* vtable[2] */ virtual CAutoPtr<ILifeActor,int> Initialise(CAutoPtr<CLifePropertyStream,int> lifePropertyStreamPtr, uint64 UID, SLifeDataObjects *lifeDataObjectsPtr);
	CAutoPtr<ILifeInstance,int> CreateInstance();
	/* vtable[5] */ virtual bool Create();
	/* vtable[6] */ virtual void Delete();
	/* vtable[7] */ virtual EFactoryType hamsterFactoryType();
	/* vtable[8] */ virtual CAutoPtr<IQueryActorInterface,int> QueryInterface();
	/* vtable[9] */ virtual CAutoPtr<const IQueryActorInterface,int> QueryInterface();
	/* vtable[3] */ virtual uint64 GetUID();
	MAv4& startPosition();
	unsigned char AISplineLineArraySize();
	LineClass* AISplineLineArray();
	LineClass& AISplineLine(unsigned char index);
	float length();
	float reciprocalLength();
	MAv4 position();
	MAv4 position();
	MAv4 tangentDirectionUnit();
	MAv4 tangentDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 binormalDirectionUnit();
	MAv4 binormalDirectionUnit();
	void coordinateFrame();
	void coordinateFrame();
	float closestParameter();
	float farthestParameter();
	unsigned int intersectHorizontalCircle();
	unsigned char AISplineLineIndex(float parameter, float &returnAISplineLineParameter, MAv4 &returnAISplineLineStartPosition);
};

extern __vtbl_ptr_type Life::Actor::Path::Class virtual table[11];
extern CFactory<Life::Actor::Path::Class,EFactoryType_LifeActor_Path,ECageType_LifeSystemActors_Medium> Life::Actor::Path::factory;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern size_t boost::mpl::size_t<8>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData);
FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData);
creator_function_return_type hamster::CCagedObjectCreator<Life::Actor::Path::Class, ILifeActor, 31>::Create();
void Life::Actor::Path::Class::~Class(int __in_chrg);
void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Path_LifeActor_Path.cppSIaaaa();

#endif // PROJECTS_DRIVER4_LIFE_ACTORS_PATH_LIFEACTOR_PATH_H
