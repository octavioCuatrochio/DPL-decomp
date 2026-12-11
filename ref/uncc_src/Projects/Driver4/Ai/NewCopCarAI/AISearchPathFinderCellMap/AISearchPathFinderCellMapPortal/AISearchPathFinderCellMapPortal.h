// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPPORTAL_AISEARCHPATHFINDERCELLMAPPORTAL_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPPORTAL_AISEARCHPATHFINDERCELLMAPPORTAL_H

struct AISearchPathFinderCellMapPortalClass {
private:
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> m_PortalStateList;
	uint8 m_ui8PortalIndex;
	
public:
	AISearchPathFinderCellMapPortalClass& operator=();
	AISearchPathFinderCellMapPortalClass();
	AISearchPathFinderCellMapPortalClass(AISearchPathFinderCellMapPortalClass*, int, void);
	AISearchPathFinderCellMapPortalClass();
	void SetPortalIndex();
	uint8 GetPortalIndex();
	void AddPortalState();
	void ClearPortalStateList();
	uint32 GetNumPortalStates();
	bool IsPortalStateListFull();
	AISearchPathFinderStateClass* GetPortalState();
	AISearchPathFinderStateClass* GetEntrancePortalState();
	AISearchPathFinderStateClass* GetExitPortalState();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPPORTAL_AISEARCHPATHFINDERCELLMAPPORTAL_H
