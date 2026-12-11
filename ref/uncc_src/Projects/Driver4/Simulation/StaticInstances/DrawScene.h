// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_DRAWSCENE_H
#define PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_DRAWSCENE_H

struct DrawScene : SDrawHelper {
	BatchAddInstances m_inst_batch;
	MAv4 m_region_origin;
	unsigned int m_child_order[4];
	unsigned int m_room[80];
	uint32_t m_draw_depth;
	uint32_t m_room_drawn_mask;
	bool m_shadows_only;
	
	DrawScene& operator=();
	DrawScene(MAm4ref camera_to_world, CAutoPtr<IViewport_Draw,int> viewport);
	DrawScene(DrawScene*, int, void);
	DrawScene();
	void SetQuadTreeChildOrder();
	void ClearInteriorData();
	void SetRoomToDraw(uint32_t room_index, float distance);
	float RoomDistance();
	bool DrawRoom();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_SIMULATION_STATICINSTANCES_DRAWSCENE_H
