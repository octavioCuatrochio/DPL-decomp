// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_MEMORYCARD_CNAMEENTRY_H
#define PROJECTS_DRIVER4_MEMORYCARD_CNAMEENTRY_H

struct CNameEntry {
private:
	UTF16 *m_pName;
	uint32 m_maxLength;
	uint32 m_charOffset;
	int m_nChars;
	static short unsigned int m_validChars[0];
	
public:
	CNameEntry& operator=();
	CNameEntry();
	CNameEntry();
private:
	bool IsValidCharacter(UTF16 c);
public:
	void Initialise(UTF16 *pName, uint32 maxLength);
	void AddCharacter(UTF16 c);
	void DeleteCharacter();
	bool Accept();
};

extern short unsigned int CNameEntry::m_validChars[37];
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;


#endif // PROJECTS_DRIVER4_MEMORYCARD_CNAMEENTRY_H
