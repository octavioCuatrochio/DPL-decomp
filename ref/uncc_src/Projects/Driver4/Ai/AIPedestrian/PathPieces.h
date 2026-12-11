// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_AIPEDESTRIAN_PATHPIECES_H
#define PROJECTS_DRIVER4_AI_AIPEDESTRIAN_PATHPIECES_H

enum GenericPavementWrapper_WrappedType {
	WrappedType_None = 0,
	WrappedType_Road = 1,
	WrappedType_Segment = 2,
	WrappedType_NumberOf = 3
};

struct CAutoPtr<const AI::Road::PavementLane::Class,int> {
	Class *m_pPointer;
	
	CAutoPtr<const AI::Road::PavementLane::Class,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const AI::Road::PavementLane::Class,int>& operator=();
	Class* operator->();
	Class* operator AI::Road::PavementLane::Class *();
	bool operator<();
};

struct GenericPavementWrapper {
private:
	CAutoPtr<const PavementPiece,int> pPavementSegment;
	CAutoPtr<const AI::Road::PavementLane::Class,int> pPavementLane;
	MAreal m_rStartParameter;
	MAreal m_rLowParamaterBlockage;
	MAreal m_rHighParamaterBlockage;
	GenericPavementWrapper_WrappedType eRoadSegmentType;
	bool m_bDirectionWith;
	
public:
	GenericPavementWrapper& operator=();
	GenericPavementWrapper();
	GenericPavementWrapper();
	GenericPavementWrapper(GenericPavementWrapper*, int, void);
	void initialise(GenericPavementWrapper_WrappedType INeRoadSegmentType, CAutoPtr<const PavementPiece,int> INpPavementSegment, CAutoPtr<const AI::Road::PavementLane::Class,int> INpPavementLane, bool INbDirectionWith, MAreal INrStartParameter);
	void release();
	GenericPavementWrapper_WrappedType GetRoadSegmentType();
	CAutoPtr<const PavementPiece,int> GetPavementSegment();
	CAutoPtr<const AI::Road::PavementLane::Class,int> GetPavementLane();
	bool GetDirectionWith();
	void SetDirectionWith();
	MAreal StartParameter();
	void SetStartParameter();
	MAreal LowParamaterBlockage();
	MAreal HighParamaterBlockage();
	MAreal closestParameter(MAv4 CurrentPosition, MAreal &DistanceSquared, MAv4 &ClosestNextLanePosition);
	MAv4 tangentDirectionUnit(MAreal parameter);
	MAv4 tangentDirectionUnit();
	MAv4 normalDirectionUnit(MAreal parameter);
	MAv4 normalDirectionUnit();
	MAv4 position(MAreal parameter);
	MAv4 position();
	MAreal length();
	MAreal reciprocalLength();
	AIExtremityEnum TravelAlignedSegmentExtremity();
	MAv4 TravelAlignedTangent(MAreal rParameter);
	MAv4 TravelAlignedTangent();
	MAv4 TravelAlignedNormal(MAreal rParameter);
	MAv4 TravelAlignedNormal();
	void addBlockage(MAreal rStartBlock, MAreal rEndBlock, MAreal rCurrentPedestrianParameter, bool directionWith);
	void clearBlockages();
};

enum TurnDirectionEnum {
	TurnDirectionClockwise = 0,
	TurnDirectionAntiClockwise = 1,
	TurnDirectionNumberOf = 2
};

struct ChamferArc : PavementPiece {
private:
	MAv4 m_v4StartPosition;
	MAv4 m_v4EndPosition;
	MAv4 m_v4TurnFulcrum;
public:
	TurnDirectionEnum m_eTurnDirection;
private:
	MAreal m_rRadius;
	MAreal m_rLength;
	MAreal m_rreciprocalLength;
	
public:
	ChamferArc& operator=();
	ChamferArc();
	ChamferArc();
	bool initialise(TurnDirectionEnum eInTurnDirection, MAreal rInRadius, MAv4 v4InStartPosition, MAv4 v4InEndPosition, MAv4 v4InTurnFulcrum);
	/* vtable[1] */ virtual MAreal closestParameter(MAv4 INCurrentPosition, MAreal &DistanceSquared, MAv4 &ClosestNextLanePosition);
	/* vtable[6] */ virtual MAreal length();
	/* vtable[7] */ virtual MAreal reciprocalLength();
	/* vtable[2] */ virtual MAv4 tangentDirectionUnit(MAreal parameter);
	/* vtable[3] */ virtual MAv4 normalDirectionUnit(MAreal parameter);
	/* vtable[4] */ virtual MAv4 position(MAreal parameter);
	/* vtable[5] */ virtual MAv4 position();
};

struct StraightSection : PavementPiece {
private:
	MAv4 m_v4ExtremityStart;
	MAv4 m_v4Tangent;
	MAreal m_rLength;
	MAreal m_rreciprocalLength;
	
public:
	StraightSection& operator=();
	StraightSection();
	StraightSection();
	bool initialise(MAv4 v4Start, MAv4 v4End);
	/* vtable[1] */ virtual MAreal closestParameter(MAv4 CurrentPosition, MAreal &DistanceSquared, MAv4 &ClosestNextLanePosition);
	/* vtable[6] */ virtual MAreal length();
	/* vtable[7] */ virtual MAreal reciprocalLength();
	/* vtable[2] */ virtual MAv4 tangentDirectionUnit(MAreal parameter);
	/* vtable[3] */ virtual MAv4 normalDirectionUnit(MAreal parameter);
	/* vtable[4] */ virtual MAv4 position(MAreal parameter);
	/* vtable[5] */ virtual MAv4 position();
};

extern __vtbl_ptr_type StraightSection virtual table[9];
extern __vtbl_ptr_type ChamferArc virtual table[9];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void void hamster::SHamsterDelete::operator()<PavementPiece>(PavementPiece *pPointer);

#endif // PROJECTS_DRIVER4_AI_AIPEDESTRIAN_PATHPIECES_H
