#ifndef PATHTRACE_H
#define PATHTRACE_H

#include "vec3.h"
#include "ray.h"
#include "raycast.h"
#include "scene.h"
#include "config.h"
#include "renderer.h"

float rand_num(float min, float max);

Vec3 random_ray(Vec3 n);

Vec3 path_tracer(Vec3 e, Vec3 r, const struct Scene *S, int d, int dmax);

struct Image render_path_traced(const struct Scene *scene, const RenderConfig *rc);

#endif
