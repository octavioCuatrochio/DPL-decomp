// STATUS: NOT STARTED

#include "TextFileParser.h"

__vtbl_ptr_type CTextFileParser virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextFileParser::~CTextFileParser,
		/* .__delta2 = */ 136
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CTextFileParser::AreYouDoneYet,
		/* .__delta2 = */ 288
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CHAR_CODE CTextFileParser::GetCharCode(char *&file) {
	unsigned char character;
}

CTextFileParser* CTextFileParser::CTextFileParser() {
	ITask *this;
	IInterface *this;
}

void CTextFileParser::~CTextFileParser(int __in_chrg) {
	ITask *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CTextFileParser::Initialise() {}

void CTextFileParser::Close() {}

bool CTextFileParser::AreYouDoneYet() {}

char* CTextFileParser::OpenFile(char *filename) {}

bool CTextFileParser::ScanString(char *pszTarget, char *&file, uint32 uMaxLength) {
	CHAR_CODE code;
}

bool CTextFileParser::ScanWord(char *pszTarget, char *&file, uint32 uMaxLength) {
	CHAR_CODE code;
}

bool CTextFileParser::ScanFloat(MAreal *pTarget, char *&file) {
	char text[32];
	int count;
	CHAR_CODE code;
}

bool CTextFileParser::ScanMAv4(MAv4 *pTarget, char *&file) {
	float value;
	int i;
	CTextFileParser *this;
	char *&file;
	CHAR_CODE code;
	int count;
	char text[32];
	MAv4 *this;
	MAint i;
}

bool CTextFileParser::ScanUINT(uint *pTarget, char *&file) {
	char text[32];
	int count;
}

bool CTextFileParser::ScanINT(int *pTarget, char *&file) {
	char text[32];
	int count;
}

void CTextFileParser::SkipWhiteSpace(char *&file) {
	bool bContinue;
}

void CTextFileParser::SkipLine(char *&file) {
	CTextFileParser *this;
	char *&file;
	bool bContinue;
}
