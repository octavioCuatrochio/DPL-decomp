// STATUS: NOT STARTED

#ifndef PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMKEYS_H
#define PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMKEYS_H

struct CompressedTimeStamp {
private:
	uint8 m_t;
	
public:
	CompressedTimeStamp(MAreal t);
	CompressedTimeStamp();
	CompressedTimeStamp();
	CompressedTimeStamp();
	CompressedTimeStamp& operator=(MAreal t);
	CompressedTimeStamp& operator=();
	MAreal operator float();
	bool operator==(CompressedTimeStamp &other);
	bool operator!=(CompressedTimeStamp &other);
	bool operator<(CompressedTimeStamp &other);
	bool operator>(CompressedTimeStamp &other);
	CompressedTimeStamp midpoint(CompressedTimeStamp &other);
	CompressedTimeStamp operator-(CompressedTimeStamp &other);
	CompressedTimeStamp operator+(CompressedTimeStamp &other);
	MAreal operator/(CompressedTimeStamp &other);
};

struct CompressedPositionKey {
private:
	int16 m_x;
	int16 m_y;
	int16 m_z;
	
public:
	CompressedPositionKey();
private:
	MAreal fixed_to_float();
	int16 float_to_fixed();
public:
	CompressedPositionKey();
	CompressedPositionKey& operator=(CompressedPositionKey &k);
	MAv4 operator MAv4();
};

struct CompressedRotationKey {
private:
	uint32 m_cq;
	
public:
	CompressedRotationKey();
private:
	void EncodeQuat();
public:
	CompressedRotationKey();
	CompressedRotationKey& operator=(CompressedRotationKey &k);
	MAq operator MAq();
};

#endif // PROJECTS_ANIMATION_02_12_ANIMATION_SRC_ANIMKEYS_H
