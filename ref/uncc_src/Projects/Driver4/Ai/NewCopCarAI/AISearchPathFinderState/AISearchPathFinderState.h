// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERSTATE_AISEARCHPATHFINDERSTATE_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERSTATE_AISEARCHPATHFINDERSTATE_H

struct AISearchPathFinderStateClass {
private:
	AIVector2FloatClass m_PositionVector;
	AIVector2U32Class m_CellMapCoords;
	int32 m_uiRegionIndex;
	uint8 m_uiHeightLevel;
	uint8 m_uiHeadingDirection;
	int8 m_iParentTurning;
	uint8 m_ui8PortalIndex;
	
public:
	AISearchPathFinderStateClass();
	AISearchPathFinderStateClass();
	AISearchPathFinderStateClass();
	AISearchPathFinderStateClass();
	AISearchPathFinderStateClass();
	AIVector2FloatClass& GetPositionVector();
	MAreal GetPositionVectorXCoord();
	MAreal GetPositionVectorZCoord();
	int32 GetRegionIndex();
	AIVector2U32Class GetCellMapCoords();
	uint32 GetCellMapXCoord();
	uint32 GetCellMapZCoord();
	uint8 GetHeightLevel();
	void SetHeightLevel();
	uint8 GetHeadingDirection();
	MAreal GetHeadingDirectionAngle();
	AIVector2FloatClass GetHeadingDirectionUnitVector();
	void SetHeadingDirection();
	int8 GetParentTurning();
	void SetParentTurning();
	uint8 GetPortalIndex();
	void SetPortalIndex();
	bool IsSameState();
	uint8 IsOnOffsetColumn();
	AISearchPathFinderStateClass& operator=(AISearchPathFinderStateClass &rhs);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERSTATE_AISEARCHPATHFINDERSTATE_H
