// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_LIFE_LOCALISEDSTRING_H
#define PROJECTS_DRIVER4_LIFE_LOCALISEDSTRING_H

struct LocalisedString {
private:
	int m_Index;
	char *m_nonLocalisedText;
	int m_missionID;
	
protected:
	LocalisedString(char *nonLocalisedString);
public:
	LocalisedString();
	LocalisedString();
	LocalisedString();
	LocalisedString(LocalisedString*, int, void);
	bool IsValid();
	uint32 GetTextID();
	void SetMissionID(int id);
	int GetMissionID();
	LocalisedString& operator=(LocalisedString &other);
	void SetNonLocalisedString(char *nonLocalisedString);
	void SetUTFString(UTF16 *UTFString);
	bool operator==(LocalisedString &other);
	bool operator!=(LocalisedString &other);
	char* GetNonLocalisedString();
	UTF16* GetUTFString();
	bool IsLocalised();
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void LocalisedString::~LocalisedString(int __in_chrg);

#endif // PROJECTS_DRIVER4_LIFE_LOCALISEDSTRING_H
