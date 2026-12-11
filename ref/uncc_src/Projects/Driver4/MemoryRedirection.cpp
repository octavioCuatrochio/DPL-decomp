// STATUS: NOT STARTED

#include "MemoryRedirection.h"

bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void* malloc_dbg(unsigned int _size, char *_filename, int _line) {}

void free_dbg(void *p) {}

void* realloc_dbg(void *_ptr, unsigned int _size, char *_file, int _line) {
	unsigned int _size;
	char *_filename;
	int _line;
	void *p;
	void *p;
	unsigned int _size;
	char *_filename;
	int _line;
}

void* memalign_dbg(unsigned int _boundry, unsigned int _size, char *_filename, int _line) {}

void* __builtin_new(unsigned int _size) {}

void* operator new(unsigned int _size, char *_filename, int _line) {}

void* __builtin_vec_new(unsigned int _size) {}

void* operator new [](unsigned int _size, char *_filename, int _line) {}

void __builtin_delete(void *p) {}

void operator delete(void *p, char *_filename, int _line) {}

void __builtin_vec_delete(void *p) {}

void operator delete [](void *p, char *_filename, int _line) {}
