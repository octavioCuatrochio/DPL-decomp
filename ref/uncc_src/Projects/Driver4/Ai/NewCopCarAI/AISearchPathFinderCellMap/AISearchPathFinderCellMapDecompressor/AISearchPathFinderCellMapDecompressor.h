// STATUS: NOT STARTED

#ifndef PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPDECOMPRESSOR_AISEARCHPATHFINDERCELLMAPDECOMPRESSOR_H
#define PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPDECOMPRESSOR_AISEARCHPATHFINDERCELLMAPDECOMPRESSOR_H

struct __sbuf {
	unsigned char *_base;
	int _size;
};

typedef long int _fpos_t;

struct __sFILE {
	unsigned char *_p;
	int _r;
	int _w;
	short int _flags;
	short int _file;
	__sbuf _bf;
	int _lbfsize;
	void *_cookie;
	int (*_read)(/* parameters unknown */);
	int (*_write)(/* parameters unknown */);
	_fpos_t (*_seek)(/* parameters unknown */);
	int (*_close)(/* parameters unknown */);
	__sbuf _ub;
	unsigned char *_up;
	int _ur;
	unsigned char _ubuf[3];
	unsigned char _nbuf[1];
	__sbuf _lb;
	int _blksize;
	int _offset;
	_reent *_data;
};

struct _reent {
	int _errno;
	__sFILE *_stdin;
	__sFILE *_stdout;
	__sFILE *_stderr;
	int _inc;
	char _emergency[25];
	int _current_category;
	char *_current_locale;
	int __sdidinit;
	void (*__cleanup)(/* parameters unknown */);
	_Bigint *_result;
	int _result_k;
	_Bigint *_p5s;
	_Bigint **_freelist;
	int _cvtlen;
	char *_cvtbuf;
	union {
		struct {
			unsigned int _rand_next;
			char *_strtok_last;
			char _asctime_buf[26];
			tm _localtime_buf;
			int _gamma_signgam;
		} _reent;
		struct {
			unsigned char *_nextf[30];
			unsigned int _nmalloc[30];
		} _unused;
	} _new;
	_atexit *_atexit;
	_atexit _atexit0;
	void (**_sig_func)(/* parameters unknown */);
	_glue __sglue;
	__sFILE __sf[3];
};

typedef __sFILE FILE;

struct CompressedMapPOD {
	short unsigned int rowOffsets_m[320];
	unsigned char data_m[20000];
	unsigned int dataSize_m;
};

struct UncompressedMapRow {
private:
	unsigned char data_m[128];
	
public:
	UncompressedMapRow& operator=();
	UncompressedMapRow();
	UncompressedMapRow();
	unsigned int readBits(unsigned int x);
	unsigned int oldReadBits();
	void writeBits(unsigned int x, unsigned int data);
	bool isIdentical(UncompressedMapRow *rhs);
	uint8 getElement(unsigned int elementIndex);
	uint32* getDataPtr();
	void read(FILE *file);
	void write(FILE *file);
	void print();
};

struct CompressedMap {
private:
	CompressedMapPOD *pPOD_m;
	unsigned char cacheTags_m[320];
	unsigned int outputOffset_m;
public:
	unsigned int regionIndex_m;
	float regionPositionXCoord_m;
	float regionPositionZCoord_m;
	
	CompressedMap& operator=();
	CompressedMap();
	CompressedMap();
	CompressedMap(CompressedMap*, int, void);
	void decompressRow(unsigned int row, UncompressedMapRow *buffer);
	void oldDecompressRow();
	void copyFromPOD(CompressedMapPOD &source);
	void copyIntoPOD(CompressedMapPOD &destination);
	void setPOD(CompressedMapPOD *inPOD);
	CompressedMapPOD* getPOD();
	uint8 getCacheInfo(unsigned int row);
	void setCacheInfo(unsigned int row, uint8 data);
	void read(FILE *file);
	void write(FILE *file);
	void print();
private:
	void emit(unsigned int value);
	bool rowsIdentical(unsigned int a, unsigned int b, unsigned int bLength);
};

struct CompressedMapManager {
private:
	UncompressedMapRow rowCache_m[256];
	CompressedMap *mapCache_m[256];
	CompressedMapPOD *podCache_m[256];
	unsigned int rowNumberCache_m[256];
	
public:
	CompressedMapManager& operator=();
	CompressedMapManager();
	CompressedMapManager();
	unsigned int readBits(CompressedMap *map, unsigned int x, unsigned int y);
private:
	unsigned int oldestLine();
	bool allocateLine(CompressedMap *map, unsigned int y, unsigned int *line);
	void invalidateMap(CompressedMap *map);
};

extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void CompressedMap::~CompressedMap(int __in_chrg);

#endif // PROJECTS_DRIVER4_AI_NEWCOPCARAI_AISEARCHPATHFINDERCELLMAP_AISEARCHPATHFINDERCELLMAPDECOMPRESSOR_AISEARCHPATHFINDERCELLMAPDECOMPRESSOR_H
