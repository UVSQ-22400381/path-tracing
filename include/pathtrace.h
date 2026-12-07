#ifndef PATHTRACE_H
#define PATHTRACE_H

#include "vec3.h"
#include "scene.h"

float rand_num(float min, float max);

Vec3 random_ray(Vec3 n);

Vec3 trace_path(Vec3 e, Vec3 r, const struct Scene *S, int d, int dmax);

#endif
