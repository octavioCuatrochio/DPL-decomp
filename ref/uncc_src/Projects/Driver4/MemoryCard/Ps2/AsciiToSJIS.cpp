// STATUS: NOT STARTED

#include "AsciiToSJIS.h"

static short unsigned int ascii_table[3][2] = {
	/* [0] = */ {
		/* [0] = */ 33359,
		/* [1] = */ 48
	},
	/* [1] = */ {
		/* [0] = */ 33376,
		/* [1] = */ 65
	},
	/* [2] = */ {
		/* [0] = */ 33409,
		/* [1] = */ 97
	}
};

static short unsigned int ascii_k_table[33] = {
	/* [0] = */ 33088,
	/* [1] = */ 33097,
	/* [2] = */ 33128,
	/* [3] = */ 33172,
	/* [4] = */ 33168,
	/* [5] = */ 33171,
	/* [6] = */ 33173,
	/* [7] = */ 33126,
	/* [8] = */ 33129,
	/* [9] = */ 33130,
	/* [10] = */ 33174,
	/* [11] = */ 33147,
	/* [12] = */ 33091,
	/* [13] = */ 33148,
	/* [14] = */ 33092,
	/* [15] = */ 33118,
	/* [16] = */ 33094,
	/* [17] = */ 33095,
	/* [18] = */ 33137,
	/* [19] = */ 33153,
	/* [20] = */ 33138,
	/* [21] = */ 33096,
	/* [22] = */ 33175,
	/* [23] = */ 33133,
	/* [24] = */ 33167,
	/* [25] = */ 33134,
	/* [26] = */ 33103,
	/* [27] = */ 33105,
	/* [28] = */ 33125,
	/* [29] = */ 33135,
	/* [30] = */ 33122,
	/* [31] = */ 33136,
	/* [32] = */ 33104
};

static short unsigned int ascii_special_table[33];
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void ASCII2SJIS(uint16 *sjis, char *ascii) {
	int i;
	int stmp;
	int stmp2;
	int sjis_code;
	int ascii_code;
}

void SJIS2ASCII(char *ascii, uint16 *sjis) {
	uint16 c;
}
