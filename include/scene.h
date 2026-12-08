#ifndef SCENE_H
#define SCENE_H

#include <stdlib.h>
#include <stdio.h>
#include "ray.h"
#include "vec3.h"
#include "material.h"

enum shapetype {
    ST_NONE,
    ST_SPHERE,
    ST_BOX,
    ST_PLANE,
};

struct AABBox {
    Vec3 low, high;
};

struct Sphere {
    Vec3 center;
    float radius;
};

enum plane_axis {
    PLANE_X,
    PLANE_Y,
    PLANE_Z,
};

struct InfPlane {
    Vec3 pos;
    int axis;
};

union Shape {
    struct AABBox box;
    struct Sphere sphere;
    struct InfPlane plane;
};

struct Color {
    unsigned char r, g ,b;
};

struct Scene {
    size_t n;
    union Shape *shapes;
    struct Color *colors;
    int *shapetypes;
    Material *materials;
};

struct Scene load_scene_file(char* path);
void free_scene(struct Scene* s);

Vec3 get_normal(Vec3 pos, const Ray* ray, union Shape o, int s);

#endif
