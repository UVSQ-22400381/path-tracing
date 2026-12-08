#include "vec3.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int parse_vec(Vec3* vec, char* str) {
    return sscanf(str, "%f/%f/%f",
        &vec->x, &vec->y, &vec->z
    ) == 3 ? 0 : -1;
}

int parse_float(float* f, const char *str) {
  if (!f | !str) return -1;
  char *end;
  *f = strtof(str, &end);
  if (end == str) *f = NAN;

  return end != str ? 0 : -1;
}

int parse_int(int* x, const char *str) {
  if (!str) return 0;
  int code = sscanf(str, "%d", x);

  return code != EOF ? 0 : -1;
}

int parse_long(size_t* x, const char *str) {
  if (!str) return 0;
  char *end;
  *x = strtoull(str, &end, 10);

  return end != str ? 0 : -1;
}
