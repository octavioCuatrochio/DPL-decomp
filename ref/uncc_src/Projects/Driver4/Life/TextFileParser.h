// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_TEXTFILEPARSER_H
#define PROJECTS_DRIVER4_LIFE_TEXTFILEPARSER_H

enum CHAR_CODE {
	CC_EOF = 0,
	CC_WHITESPACE = 1,
	CC_NUMERIC = 2,
	CC_CHARACTER = 3,
	CC_QUOTE = 4,
	CC_SEPARATOR = 5,
	CC_COMMENT = 6,
	CC_SPECIAL = 7,
	CC_DECIMALPOINT = 8,
	CC_EXCLAMATIONMARK = 9
};

struct CTextFileParser : ITask {
	char *m_buffer;
	uint32 m_fileSize;
	int32 m_fileHandle;
	
	CTextFileParser& operator=();
	CTextFileParser();
	CTextFileParser();
	/* vtable[1] */ virtual CTextFileParser(CTextFileParser*, int, void);
	void Initialise();
	char* OpenFile(char *filename);
	void Close();
	/* vtable[2] */ virtual bool AreYouDoneYet();
	void SkipLine(char *&file);
	void SkipWhiteSpace(char *&file);
	CHAR_CODE GetCharCode(char *&file);
	bool ScanWord(char *pszTarget, char *&file, uint32 uMaxLength);
	bool ScanString(char *pszTarget, char *&file, uint32 uMaxLength);
	bool ScanFloat(MAreal *pTarget, char *&file);
	bool ScanMAv4(MAv4 *pTarget, char *&file);
	bool ScanUINT(uint *pTarget, char *&file);
	bool ScanINT(int *pTarget, char *&file);
};

extern __vtbl_ptr_type CTextFileParser virtual table[4];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;
extern __vtbl_ptr_type IInterface virtual table[3];

void CTextFileParser::~CTextFileParser(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_TEXTFILEPARSER_H
