// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_VISUALS_CAMERA_SCAMERADRAWDATA_H
#define PROJECTS_DRIVER4_VISUALS_CAMERA_SCAMERADRAWDATA_H

struct SCameraLod {
	ILodHint *ptr;
	ELodHint hint;
};

struct SCameraDrawData {
	MAm4 matrix;
	float fov;
	float blur;
	float speed_multiplier;
	SCameraLod blend_from_lod;
	SCameraLod blend_to_lod;
	SCameraLod fixed_lod;
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

SCameraDrawData* SCameraDrawData::SCameraDrawData();

#endif // PROJECTS_DRIVER4_VISUALS_CAMERA_SCAMERADRAWDATA_H
