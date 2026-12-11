// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPREGION_AISEARCHPATHFINDERCELLMAPREGION_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPREGION_AISEARCHPATHFINDERCELLMAPREGION_H

typedef AIVector2IntegerClassTemplate<unsigned int> AIVector2U32Class;

struct AISearchPathFinderCellMapRegionClass {
private:
	AIVector2FloatClass m_RegionPositionVector;
	int m_iRegionIndex;
	CompressedMap *m_psAssociatedCellMap;
	
public:
	AISearchPathFinderCellMapRegionClass& operator=();
	AISearchPathFinderCellMapRegionClass();
	AISearchPathFinderCellMapRegionClass();
	void SetRegionPositionVector(AIVector2FloatClass &inRegionPosition);
	void SetRegionIndex(int inRegionIndex);
	void SetAssociatedCellMap(CompressedMap &inAssociatedCellMap);
	void SetRegionData(AIVector2FloatClass &inRegionPosition, int inRegionIndex, CompressedMap &inAssociatedCellMap);
	AIVector2FloatClass GetRegionPositionVector();
	int GetRegionIndex();
	CompressedMap* GetAssociatedCellMap();
	bool CheckIfRegionContainsPosition(AIVector2FloatClass &positionVectorToCheck);
	bool CheckIfCellMapContainsPosition(AIVector2FloatClass &positionVectorToCheck);
	bool GetCellMapCoordsFromPositionVector(AIVector2FloatClass &positionVectorToCheck, AIVector2U32Class &returnCoords);
	bool GetPositionVectorFromCellMapCoords(AIVector2U32Class &coordsToCheck, AIVector2FloatClass &returnPositionVector);
};

struct AIVector2IntegerClassTemplate<unsigned int> {
private:
	unsigned int m_s;
	unsigned int m_t;
	
public:
	AIVector2IntegerClassTemplate();
	AIVector2IntegerClassTemplate();
	AIVector2IntegerClassTemplate();
	AIVector2IntegerClassTemplate<unsigned int>& operator=();
	unsigned int s();
	unsigned int t();
	void setS();
	void setT();
	AIVector2IntegerClassTemplate<unsigned int> operator+();
	AIVector2IntegerClassTemplate<unsigned int>& operator+=();
	AIVector2IntegerClassTemplate<unsigned int> operator-();
	AIVector2IntegerClassTemplate<unsigned int>& operator-=();
	AIVector2IntegerClassTemplate<unsigned int> operator-();
	AIVector2IntegerClassTemplate<unsigned int> operator*();
	AIVector2IntegerClassTemplate<unsigned int>& operator*=();
	bool operator==();
	bool operator!=();
	unsigned int norm();
	void convertPointersFromOffsets();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPREGION_AISEARCHPATHFINDERCELLMAPREGION_H
