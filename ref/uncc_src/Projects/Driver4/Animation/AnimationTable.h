// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_ANIMATION_ANIMATIONTABLE_H
#define PROJECTS_DRIVER4_ANIMATION_ANIMATIONTABLE_H

struct sPerAnim {
	uint32 m_hashCode;
	eAnimType m_animtype;
};

struct sPerFolder {
	int m_numAnims;
	sPerAnim *m_anims;
};

extern sPerFolder *TheCharacterEnumToHashTable[2][175][3];
extern sPerFolder *TheVehicleEnumToHashTable[2][14][3][7];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_ANIMATION_ANIMATIONTABLE_H
