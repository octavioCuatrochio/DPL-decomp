// STATUS: NOT STARTED

#ifndef PROJECTS_AI_DEV_AI_SPLINE_AISPLINE_H
#define PROJECTS_AI_DEV_AI_SPLINE_AISPLINE_H

struct LineClass {
private:
	float m_orientationX;
	float m_orientationY;
	float m_orientationZ;
	float m_orientationW;
	float m_length;
	
public:
	LineClass& operator=();
	LineClass(MAq &orientation, float length);
	LineClass();
	LineClass();
	void import();
	MAq orientation();
	MAv4 directionUnit();
	float length();
	float reciprocalLength();
	MAv4 direction();
	MAv4 tangentDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 binormalDirectionUnit();
	void coordinateFrame();
};

// warning: multiple differing types with the same name (size not equal)
struct Class {
private:
	unsigned int m_startPositionXAndHiStartPositionY;
	unsigned int m_startPositionZAndLowStartPositionY;
	float m_length;
	short unsigned int m_lineIndex;
	unsigned char m_lineArraySize;
	unsigned char m_curvature;
	
public:
	Class& operator=();
	Class();
	Class();
	void import();
	int scaledStartPositionX();
	float startPositionX();
	int scaledStartPositionY();
	float startPositionY();
	int scaledStartPositionZ();
	float startPositionZ();
	MAv4 startPosition();
	unsigned char lineArraySize();
	LineClass* lineArray();
	LineClass& line(unsigned char index);
	float length();
	float reciprocalLength();
	Enum curvature();
	unsigned char lineIndex(float parameter, float &returnLineParameter, MAv4 &returnLineStartPosition);
	MAv4 position();
	MAv4 position();
private:
	MAv4 someDirectionUnit();
	MAv4 someDirectionUnit();
public:
	MAv4 tangentDirectionUnit();
	MAv4 tangentDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 normalDirectionUnit();
	MAv4 binormalDirectionUnit();
	MAv4 binormalDirectionUnit();
	void coordinateFrame();
	void coordinateFrame();
	float closestParameter();
	float farthestParameter(MAv4 &position, float &returnFarthestDistanceSquared, MAv4 &returnFarthestPosition, unsigned char &returnFarthestLineIndex, float &returnFarthestLineParameter, MAv4 &returnFarthestLineStartPosition);
	unsigned int intersectHorizontalCircle();
};

extern LineClass *AI::Spline::theLineArray;
extern void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
extern _Obj *__default_alloc_template<false, 0>::_S_free_list[16];
extern char *__default_alloc_template<false, 0>::_S_start_free;
extern char *__default_alloc_template<false, 0>::_S_end_free;
extern size_t __default_alloc_template<false, 0>::_S_heap_size;
extern Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
extern PositionArrayClass AI::Spline::PositionArray;
extern DistanceAlongSplineArrayClass AI::Spline::DistanceAlongSplineArray;

unsigned char AI::Spline::lineIndex(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter, float &returnLineParameter, MAv4 &returnLineStartPosition);
MAv4 AI::Spline::position(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter);
MAv4 AI::Spline::tangentDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter);
MAv4 AI::Spline::normalDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter);
MAv4 AI::Spline::binormalDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter);
void AI::Spline::coordinateFrame(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit);
void AI::Spline::coordinateFrame(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit);
float AI::Spline::closestParameter(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float reciprocalLength, MAv4 &position, float &returnClosestDistanceSquared, MAv4 &returnClosestPosition, unsigned char &returnClosestLineIndex, float &returnClosestLineParameter, MAv4 &returnClosestLineStartPosition);
float AI::Spline::farthestParameter(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float reciprocalLength, MAv4 &position, float &returnFarthestDistanceSquared, MAv4 &returnFarthestPosition, unsigned char &returnFarthestLineIndex, float &returnFarthestLineParameter, MAv4 &returnFarthestLineStartPosition);
unsigned int AI::Spline::intersectHorizontalCircle(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float reciprocalLength, MAv2 &position, float radiusSquared, float *intersectionParameterArray, MAv4 *intersectionPositionArray, unsigned int intersectionArraySize);
char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs);
void* __default_alloc_template<false, 0>::allocate(size_t __n);
MAv4 AI::Spline::position(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity);
MAv4 AI::Spline::someDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} lineDirectionUnitFunctionPtr, MAv4 &defaultDirectionUnit, float parameter);
MAv4 AI::Spline::someDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} lineDirectionUnitFunctionPtr, MAv4 &defaultDirectionUnit, AIExtremityEnum extremity);
MAv4 AI::Spline::tangentDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity);
MAv4 AI::Spline::normalDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity);
MAv4 AI::Spline::binormalDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity);
void _GLOBAL_$I$z__Projects_Ai_Dev_Ai_Spline_AISpline.cppgRaaaa();

#endif // PROJECTS_AI_DEV_AI_SPLINE_AISPLINE_H
