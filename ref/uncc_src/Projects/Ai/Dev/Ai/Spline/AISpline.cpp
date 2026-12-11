// STATUS: NOT STARTED

#include "AISpline.h"

typedef array<MAv4,128> PositionArrayClass;

struct array<MAv4,128> {
	MAv4 elems[128];
	
	array<MAv4,128>& operator=();
	array();
	array();
	MAv4* begin();
	MAv4* begin();
	MAv4* end();
	MAv4* end();
	reverse_iterator<MAv4 *> rbegin();
	reverse_iterator<const MAv4 *> rbegin();
	reverse_iterator<MAv4 *> rend();
	reverse_iterator<const MAv4 *> rend();
	MAv4& operator[]();
	MAv4& operator[]();
	MAv4& at();
	MAv4& at();
	MAv4& front();
	MAv4& front();
	MAv4& back();
	MAv4& back();
	static size_t size(/* parameters unknown */);
	static bool empty(/* parameters unknown */);
	static size_t max_size(/* parameters unknown */);
	void swap();
	MAv4* data();
	void assign();
private:
	static void rangecheck(/* parameters unknown */);
};

typedef array<float,128> DistanceAlongSplineArrayClass;

struct array<float,128> {
	float elems[128];
	
	array<float,128>& operator=();
	array();
	array();
	float* begin();
	float* begin();
	float* end();
	float* end();
	reverse_iterator<float *> rbegin();
	reverse_iterator<const float *> rbegin();
	reverse_iterator<float *> rend();
	reverse_iterator<const float *> rend();
	float& operator[]();
	float& operator[]();
	float& at();
	float& at();
	float& front();
	float& front();
	float& back();
	float& back();
	static size_t size(/* parameters unknown */);
	static bool empty(/* parameters unknown */);
	static size_t max_size(/* parameters unknown */);
	void swap();
	float* data();
	void assign();
private:
	static void rangecheck(/* parameters unknown */);
};

LineClass *AI::Spline::theLineArray = NULL;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv3 AI::Spline::xAxis;
static MAv3 AI::Spline::yAxis;
static MAv3 AI::Spline::zAxis;
PositionArrayClass AI::Spline::PositionArray;
DistanceAlongSplineArrayClass AI::Spline::DistanceAlongSplineArray;

unsigned char AI::Spline::lineIndex(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter, float &returnLineParameter, MAv4 &returnLineStartPosition) {
	float lineStartDistance;
	float distance;
	LineClass *linePtr;
	unsigned char thisLineIndex;
	float lineEndDistance;
	LineClass *this;
	LineClass *this;
	LineClass *this;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
	LineClass *this;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
}

unsigned char AI::Spline::Class::lineIndex(float parameter, float &returnLineParameter, MAv4 &returnLineStartPosition) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
}

MAv4 AI::Spline::position(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter) {
	float lineParameter;
	MAv4 lineStartPosition;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal dummy;
}

MAv4 AI::Spline::Class::position(float parameter) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
}

MAv4 AI::Spline::Class::position(AIExtremityEnum extremity) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	LineClass *linePtr;
	MAv4 returnValue;
	unsigned char lineIndex;
	LineClass *this;
	MAreal dummy;
}

MAv4 AI::Spline::tangentDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter) {
	MAv4 &startPosition;
	unsigned char lineArraySize;
	LineClass *lineArray;
	float length;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
	float parameter;
	MAv4 lineStartPosition;
	float lineParameter;
	uint128_t t2;
	uint128_t t1;
}

MAv4 AI::Spline::Class::tangentDirectionUnit(float parameter) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
}

MAv4 AI::Spline::Class::tangentDirectionUnit(AIExtremityEnum extremity) {
	Class *this;
	AIExtremityEnum extremity;
	AIExtremityEnum extremity;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
}

MAv4 AI::Spline::normalDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter) {
	MAv4 &startPosition;
	unsigned char lineArraySize;
	LineClass *lineArray;
	float length;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
	float parameter;
	MAv4 lineStartPosition;
	float lineParameter;
	uint128_t t2;
	uint128_t t1;
}

MAv4 AI::Spline::Class::normalDirectionUnit(float parameter) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
}

MAv4 AI::Spline::Class::normalDirectionUnit(AIExtremityEnum extremity) {
	Class *this;
	AIExtremityEnum extremity;
	AIExtremityEnum extremity;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
}

MAv4 AI::Spline::binormalDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter) {
	MAv4 &startPosition;
	unsigned char lineArraySize;
	LineClass *lineArray;
	float length;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
	float parameter;
	MAv4 lineStartPosition;
	float lineParameter;
	uint128_t t2;
	uint128_t t1;
}

MAv4 AI::Spline::Class::binormalDirectionUnit(float parameter) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
}

MAv4 AI::Spline::Class::binormalDirectionUnit(AIExtremityEnum extremity) {
	Class *this;
	AIExtremityEnum extremity;
	AIExtremityEnum extremity;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
}

void AI::Spline::coordinateFrame(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, float parameter, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	float lineParameter;
	MAv4 lineStartPosition;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	LineClass *this;
	MAv4 &returnTangentDirectionUnit;
	MAv4 &returnNormalDirectionUnit;
	MAv4 &returnBinormalDirectionUnit;
	LineClass *this;
	LineClass *this;
	MAv4 &returnTangentDirectionUnit;
	MAv4 &returnNormalDirectionUnit;
	MAv4 &returnBinormalDirectionUnit;
	LineClass *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 &returnTangentDirectionUnit;
	MAv4 &returnNormalDirectionUnit;
	MAv4 &returnBinormalDirectionUnit;
}

void AI::Spline::coordinateFrame(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	LineClass *this;
	MAv4 &returnTangentDirectionUnit;
	MAv4 &returnNormalDirectionUnit;
	MAv4 &returnBinormalDirectionUnit;
	LineClass *this;
	LineClass *this;
	MAv4 &returnTangentDirectionUnit;
	MAv4 &returnNormalDirectionUnit;
	MAv4 &returnBinormalDirectionUnit;
	LineClass *this;
}

float AI::Spline::closestParameter(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float reciprocalLength, MAv4 &position, float &returnClosestDistanceSquared, MAv4 &returnClosestPosition, unsigned char &returnClosestLineIndex, float &returnClosestLineParameter, MAv4 &returnClosestLineStartPosition) {
	MAv4 &returnClosestLineStartPosition;
	MAv4 splineStartPosition;
	MAv4 lineStartPosition;
	float lineStartDistanceAlongSpline;
	unsigned char closestLineStartIndex;
	float toLineStartDistanceSquared;
	unsigned char lineIndex;
	LineClass *linePtr;
	MAv4 *lineStartPositionArrayIterator;
	MAv4 splineEndPosition;
	AIExtremityEnum extremity;
	float toExtremityDistanceSquared;
	unsigned char closestLineIndex;
	float closestLineDistanceAlongLine;
	float toLineDistanceSquared;
	MAv4 linePosition;
	MAv4 &rhs;
	MAreal result;
	LineClass *this;
	MAreal dummy;
	LineClass *this;
	MAv4 &rhs;
	MAreal result;
	LineClass *this;
	MAreal dummy;
	LineClass *this;
	MAv4 &rhs;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	float distanceAlongLine;
	LineClass *this;
	uint128_t t2;
	uint128_t t1;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	LineClass *this;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
	LineClass *this;
	size_t i;
	size_t i;
	size_t i;
	size_t i;
	size_t i;
	LineClass *this;
	size_t i;
	size_t i;
	size_t i;
	LineClass *this;
	size_t i;
	size_t i;
}

float AI::Spline::farthestParameter(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float reciprocalLength, MAv4 &position, float &returnFarthestDistanceSquared, MAv4 &returnFarthestPosition, unsigned char &returnFarthestLineIndex, float &returnFarthestLineParameter, MAv4 &returnFarthestLineStartPosition) {
	MAv4 lineStartPosition;
	float lineStartDistanceAlongSpline;
	MAv4 farthestLineStartPosition;
	MAv4 farthestLineEndPosition;
	float toFarthestLineEndDistanceSquared;
	unsigned char farthestLineIndex;
	float farthestLineEndDistanceAlongSpline;
	LineClass *linePtr;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
	unsigned char lineIndex;
	float lineEndDistanceAlongSpline;
	LineClass *this;
	MAreal dummy;
	LineClass *this;
	MAv4 &rhs;
	MAreal result;
}

unsigned int AI::Spline::intersectHorizontalCircle(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float reciprocalLength, MAv2 &position, float radiusSquared, float *intersectionParameterArray, MAv4 *intersectionPositionArray, unsigned int intersectionArraySize) {
	MAv4 linePosition;
	float lineDistance;
	unsigned char intersectionIndex;
	LineClass *linePtr;
	unsigned char lineIndex;
	float lineIntersectionParameterArray[2];
	unsigned int numberOfLineIntersections;
	LineClass *this;
	MAreal dummy;
	LineClass *this;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
	MAv2 &rhs;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	unsigned int lineIntersectionIndex;
	MAreal dummy;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Spline::LineClass::tangentDirectionUnit() {}

void AI::Spline::LineClass::import() {}

float AI::Spline::LineClass::reciprocalLength() {}

MAv4 AI::Spline::LineClass::directionUnit() {
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Spline::LineClass::normalDirectionUnit() {
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Spline::LineClass::binormalDirectionUnit() {
	uint128_t t1;
	uint128_t t2;
}

Class* AI::Spline::Class::Class(MAv4 &startPosition, unsigned char lineArraySize, short unsigned int lineIndex, float length, Enum curvature) {
	MAreal result;
	MAreal result;
	MAreal result;
}

void AI::Spline::Class::import(unsigned int base, LineClass *lineArray) {
	unsigned char lineIndex;
}

int AI::Spline::Class::scaledStartPositionX() {}

float AI::Spline::Class::startPositionX() {}

int AI::Spline::Class::scaledStartPositionY() {}

float AI::Spline::Class::startPositionY() {
	Class *this;
}

int AI::Spline::Class::scaledStartPositionZ() {}

float AI::Spline::Class::startPositionZ() {}

MAv4 AI::Spline::Class::startPosition() {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t1;
	uint128_t t2;
}

LineClass* AI::Spline::Class::lineArray() {}

LineClass& AI::Spline::Class::line(unsigned char index) {}

float AI::Spline::Class::reciprocalLength() {}

MAv4 AI::Spline::position(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity) {
	MAv4 returnValue;
	LineClass *linePtr;
	unsigned char lineIndex;
	LineClass *this;
	MAreal dummy;
}

MAv4 AI::Spline::someDirectionUnit(MAv4 &startPosition, unsigned char lineArraySize, LineClass *lineArray, float length, struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} lineDirectionUnitFunctionPtr, MAv4 &defaultDirectionUnit, float parameter) {
	float lineParameter;
	MAv4 lineStartPosition;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AI::Spline::someDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, struct {
	short int __delta;
	short int __index;
	union {
		MAv4 (*__pfn)();
		short int __delta2;
	} __pfn_or_delta2;
} lineDirectionUnitFunctionPtr, MAv4 &defaultDirectionUnit, AIExtremityEnum extremity) {}

MAv4 AI::Spline::tangentDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity) {
	unsigned char lineArraySize;
	LineClass *lineArray;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
	AIExtremityEnum extremity;
}

MAv4 AI::Spline::normalDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity) {
	unsigned char lineArraySize;
	LineClass *lineArray;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
	AIExtremityEnum extremity;
}

MAv4 AI::Spline::binormalDirectionUnit(unsigned char lineArraySize, LineClass *lineArray, AIExtremityEnum extremity) {
	unsigned char lineArraySize;
	LineClass *lineArray;
	struct {
		short int __delta;
		short int __index;
		union {
			MAv4 (*__pfn)();
			short int __delta2;
		} __pfn_or_delta2;
	} lineDirectionUnitFunctionPtr;
	AIExtremityEnum extremity;
}

void AI::Spline::Class::coordinateFrame(float parameter, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
}

void AI::Spline::Class::coordinateFrame(AIExtremityEnum extremity, MAv4 &returnTangentDirectionUnit, MAv4 &returnNormalDirectionUnit, MAv4 &returnBinormalDirectionUnit) {
	Class *this;
}

float AI::Spline::Class::closestParameter(MAv4 &position, float &returnClosestDistanceSquared, MAv4 &returnClosestPosition, unsigned char &returnClosestLineIndex, float &returnClosestLineParameter, MAv4 &returnClosestLineStartPosition) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	Class *this;
}

float AI::Spline::Class::farthestParameter(MAv4 &position, float &returnFarthestDistanceSquared, MAv4 &returnFarthestPosition, unsigned char &returnFarthestLineIndex, float &returnFarthestLineParameter, MAv4 &returnFarthestLineStartPosition) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	Class *this;
}

unsigned int AI::Spline::Class::intersectHorizontalCircle(MAv2 &position, float radiusSquared, float *intersectionParameterArray, MAv4 *intersectionPositionArray, unsigned int intersectionArraySize) {
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	uint128_t t2;
	uint128_t t1;
	Class *this;
	Class *this;
}

void _GLOBAL_$I$z__Projects_Ai_Dev_Ai_Spline_AISpline.cppgRaaaa() {}
