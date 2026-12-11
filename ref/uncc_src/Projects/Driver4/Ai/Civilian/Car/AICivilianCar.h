// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_CIVILIAN_CAR_AICIVILIANCAR_H
#define PROJECTS_DRIVER4_AI_CIVILIAN_CAR_AICIVILIANCAR_H

enum AICivilianCarIndicateEnum {
	AICivilianCarIndicateOff = 0,
	AICivilianCarIndicateLeft = 1,
	AICivilianCarIndicateRight = 2,
	AICivilianCarIndicateNumberOf = 3
};

struct AICivilianCarClass {
private:
	AIVehicleAutoPtrClass m_AIVehicleAutoPtr;
	Class m_journey;
	float m_closestJourneyParameter;
	unsigned int m_closestJourneyParameterFilter;
	float m_closestJourneyDistanceSquared;
	MAv4 m_closestJourneyPosition;
	MAv4 m_closestJourneyTangentDirectionUnit;
	MAv4 m_closestJourneyNormalDirectionUnit;
	MAv4 m_closestJourneyBinormalDirectionUnit;
	MAv4 m_moderatedBinormalDirectionUnit;
	Class *m_blockageLanePtr;
	bool m_useHorn;
	bool m_horn;
	float m_hornTime;
	float m_hornStationaryTime;
	bool m_approximateWheelGroundHeight;
	float m_indicateTime;
	bool m_indicateOn;
	float m_changeLaneTime;
	float m_changingLaneTime;
	AICivilianCarIndicateEnum m_changeLaneIndicate;
	bool m_changeLaneAwayFromJourneyTestHiatus;
	float m_personalityDesiredSpeedMultiplier;
	int32 m_rJPUpdateTimer;
	MAreal m_rWithinLaneOffset;
	AICivilianCarIndicateEnum m_eSuggestedLaneChange;
	bool m_bJourneyUpdatesAreRequired;
	
public:
	AICivilianCarClass& operator=();
	AICivilianCarClass(AICivilianCarClass &_ctor_arg);
	AICivilianCarClass(AICivilianCarClass*, int, void);
	AICivilianCarClass();
	AICivilianCarClass();
	AICivilianCarClass();
	void initialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, bool useHorn);
	void initialise();
	void initialise();
	AIVehicleAutoPtrClass GetAIVehiclePtr();
	void AIVehicleSetBorrowed();
	void AIVehicleClearBorrowed();
	bool AIVehicleBorrowed();
	bool AIVehicleEverBeenBorrowed();
	bool AIVehiclePostCollisionCallBacked();
	float AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared();
	void AIVehicleSetDriverIsDead();
	void AIVehicleClearDriverIsDead();
	bool AIVehicleDriverIsDead();
	CAutoPtr<ICharacter,int> AIVehicleClimbingCharacter();
	void AIVehicleSetClimbingCharacter(CAutoPtr<ICharacter,int> characterAutoPtr);
	bool AIVehicleRandomAsBool();
	unsigned int AIVehicleRandomAsUnsignedInt();
	float AIVehicleRandomAsFloat();
	void updateClosestJourneyParameterInSyncWithHandling(bool approximateWheelGroundHeight);
	void manageJourney(AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr);
	void journeySegmentStep(float timeSinceLastJourneySegmentStep);
	float closestJourneyParameter();
	float closestJourneyDistanceSquared();
	MAv4 closestJourneyPosition();
	MAv4 closestJourneyTangentDirectionUnit();
	MAv4 closestJourneyNormalDirectionUnit();
	MAv4 closestJourneyBinormalDirectionUnit();
	Class& GetJourney();
	Class* GetJourney();
	float journeyLength();
	float journeyReciprocalLength();
	float journeyClosestParameter();
	MAv4 journeyPosition();
	unsigned int journeyNumberOfSegments();
	SegmentTypeEnum journeySegmentType();
	float journeySegmentLength();
	unsigned int journeyNumberOfLaneSegments();
	Class* journeyLaneSegmentLanePtr();
	AIDirectionEnum journeyLaneSegmentDirection();
	unsigned int journeyNumberOfJunctionLaneSegments();
	Class* journeyJunctionLaneSegmentJunctionLanePtr();
	float journeyJunctionLaneSegmentAtTime();
	bool journeyJunctionLaneSegmentProceed();
	unsigned int journeySegmentIndex();
	float journeySegmentParameter();
	void journeyPopOriginSegment();
	void journeyAddRoadNormalLane(Class &lanePtr, bool oppositeDirection);
	void journeyAddRoadNormalLaneJunctionExit(Class &roadNormalLaneJunctionExit);
	void journeyRecalculateParameters();
	void journeyChangeLane(Class *lanePtr, bool oppositeDirection);
	void stepHorn(float timeSinceLastStepHorn, bool hornObstacle, bool hornBrake);
	float hornVolume();
	bool AICivilianApproximateWheelGroundHeight();
	void AICivilianSetApproximateWheelGroundHeight();
	void indicateStep(float timeSinceLastIndicateStep);
	Class* closestLanePtr();
	Class* blockageLanePtr();
	void setBlockageLanePtr(Class *lanePtr);
	float changeLaneTime();
	void setChangeLaneTime(float changeLaneTime);
	float changingLaneTime();
	void setChangingLaneTime(float changingLaneTime);
	void setChangeLaneIndicate(AICivilianCarIndicateEnum indicate);
	AICivilianCarIndicateEnum GetChangeLaneIndicate();
	void AIVehicleActivateLamp(ePartSubType type, bool b, bool override);
	MAv4 position();
	float speed();
	float heading();
	float width();
	float length();
	float height();
	float radius();
	PHobject* AIVehiclePhysicsObjectPtr();
	bool AIVehicleVehicleIsMovingObject(CAutoPtr<const IMovingObject,int> movingObjectPtr);
	void AIVehicleSendManipulationPacket(SVehicleManipulationPacket &vehicleManipulationPacket);
	bool AIVehicleIsVehicle(CAutoPtr<const IVehicle,int> vehicleAutoPtr);
	bool AIVehicleBike();
	MAv4 AIVehicleFrontWheelPosition();
	bool isAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr);
	bool AIVehicleWeaponDischargedTowards();
	bool AIVehicleFailedHijack();
	float burnOutTime();
	void setBurnOutTime();
	bool AIVehicleAwayFromJourney();
	float personalityDesiredSpeedMultiplier();
	MAreal GetWithinLaneOffset();
	void SetWithinLaneOffset();
	AICivilianCarIndicateEnum GetSuggestedLaneChange();
	void SetSuggestedLaneChange();
	bool GetJourneyUpdatesAreRequired();
	void SetJourneyUpdatesAreRequired();
	bool GetDriver();
};

extern CFactory<AICivilianCarClass,EFactoryType_AICivilianCar,ECageType_End> AICivilianCarFactory;
extern bool boost::mpl::bool_<false>::value;
extern bool boost::mpl::bool_<true>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

bool AICivilianCarNewPossible();
creator_function_return_type hamster::CHamsterObjectCreator<AICivilianCarClass, AICivilianCarClass>::Create();
void _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_Car_AICivilianCar.cppPQaaaa();

#endif // PROJECTS_DRIVER4_AI_CIVILIAN_CAR_AICIVILIANCAR_H
