// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_PS2_ASCIITOSJIS_H
#define PROJECTS_DRIVER4_MEMORYCARD_PS2_ASCIITOSJIS_H

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void ASCII2SJIS(uint16 *sjis, char *ascii);
void SJIS2ASCII(char *ascii, uint16 *sjis);

#endif // PROJECTS_DRIVER4_MEMORYCARD_PS2_ASCIITOSJIS_H
