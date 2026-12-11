// STATUS: NOT STARTED

#include "CNameEntry.h"

short unsigned int CNameEntry::m_validChars[37] = {
	/* [0] = */ 65,
	/* [1] = */ 66,
	/* [2] = */ 67,
	/* [3] = */ 68,
	/* [4] = */ 69,
	/* [5] = */ 70,
	/* [6] = */ 71,
	/* [7] = */ 72,
	/* [8] = */ 73,
	/* [9] = */ 74,
	/* [10] = */ 75,
	/* [11] = */ 76,
	/* [12] = */ 77,
	/* [13] = */ 78,
	/* [14] = */ 79,
	/* [15] = */ 80,
	/* [16] = */ 81,
	/* [17] = */ 82,
	/* [18] = */ 83,
	/* [19] = */ 84,
	/* [20] = */ 85,
	/* [21] = */ 86,
	/* [22] = */ 87,
	/* [23] = */ 88,
	/* [24] = */ 89,
	/* [25] = */ 90,
	/* [26] = */ 48,
	/* [27] = */ 49,
	/* [28] = */ 50,
	/* [29] = */ 51,
	/* [30] = */ 52,
	/* [31] = */ 53,
	/* [32] = */ 54,
	/* [33] = */ 55,
	/* [34] = */ 56,
	/* [35] = */ 57,
	/* [36] = */ 32
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CNameEntry::Initialise(UTF16 *pName, uint32 maxLength) {
	UTF16 *string;
	unsigned int len;
}

void CNameEntry::AddCharacter(UTF16 c) {}

void CNameEntry::DeleteCharacter() {}

bool CNameEntry::Accept() {
	uint32 i;
}

bool CNameEntry::IsValidCharacter(UTF16 c) {}
