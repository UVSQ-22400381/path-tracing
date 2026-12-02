#ifndef SCENE_H
#define SCENE_H

#include <stdlib.h>
#include <stdio.h>
#include "vec3.h"

enum shapetype {
    ST_SPHERE,
    ST_BOX,
};



struct AABBox {
    Vec3 low, high;
};

struct Sphere {
    Vec3 center;
    float radius;
};

union Shape {
    struct AABBox box;
    struct Sphere sphere;
};

struct Color {
    unsigned char r, g ,b;
};

struct Material {
    Vec3 reflectance;
    Vec3 emittance;
};

struct Scene {
    size_t n;
    union Shape *shapes;
    struct Color *colors;
    int *shapetypes;
    struct Material *materials; 
};

struct Scene load_scene_file(char* path);
void free_scene(struct Scene* s);

Vec3 get_normal(Vec3 pos, union Shape o, int s);

#endif
