#ifndef STR_UTILS_H
#define STR_UTILS_H

#include "vec3.h"
#include <stddef.h>

int parse_vec(Vec3* vec, char* str);

int parse_float(float* f, const char *str);

int parse_int(int* x, const char *str);

int parse_long(size_t* x, const char *str);

#endif
