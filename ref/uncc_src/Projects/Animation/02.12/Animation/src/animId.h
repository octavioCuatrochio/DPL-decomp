// STATUS: NOT STARTED

#ifndef PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMID_H
#define PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMID_H

struct Id {
private:
	uint32 m_hashedName;
	
public:
	Id(uint32 hash_code);
private:
	uint32 ClipNameHasher(char *str);
public:
	Id();
	Id();
	Id();
	Id& operator=(Id &other);
	Id& operator=();
	uint32 operator unsigned int();
	char* operator char *();
	char* c_str();
	bool operator<(Id &other);
	bool operator>(Id &other);
	bool operator==(Id &other);
	Id(Id*, int, void);
};

void AnimLib::Id::~Id(int __in_chrg);

#endif // PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMID_H
