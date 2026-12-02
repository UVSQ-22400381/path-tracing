#include <stdlib.h>
#include <math.h>
#include "defs.h"
#include "scene.h"

void free_scene(struct Scene* s) {
    free(s->shapetypes);
    free(s->colors);
    free(s->shapes);
    free(s->materials);
    s->n = 0;
    s->shapetypes = NULL;
    s->colors = NULL;
    s->shapes = NULL;
    s->materials = NULL;   
}

static int float_eq(float a, float b, float eps) {
    return fabs(a - b) <= eps;
}

static Vec3 normal_from_sphere(Vec3 pos, struct Sphere o) {
    return vec3_normalize(vec3_sub(pos, o.center));
}

static Vec3 normal_from_box(Vec3 pos, struct AABBox o) {
    if (float_eq(pos.x, o.high.x, EPS)) {
        return (Vec3){1.f, 0.f, 0.f};
    } else if (float_eq(pos.y, o.high.y, EPS)) {
        return (Vec3){0.f, 1.f, 0.f};
    } else if (float_eq(pos.z, o.high.z, EPS)) {
        return (Vec3){0.f, 0.f, 1.f};
    } else if (float_eq(pos.x, o.low.x, EPS)) {
        return (Vec3){-1.f, 0.f, 0.f};
    } else if (float_eq(pos.y, o.low.y, EPS)) {
        return (Vec3){0.f, -1.f, 0.f};
    } else if (float_eq(pos.z, o.low.z, EPS)) {
        return (Vec3){0.f, 0.f, -1.f};
    }

    // could happen if float_eq misses due to precision error
    perror("float_eq() probably failed all cases.");
    return (Vec3){NAN, NAN, NAN};
}

Vec3 get_normal(Vec3 pos, union Shape o, int s) {
    switch(s) {
        case ST_SPHERE:
            return normal_from_sphere(pos, o.sphere);
        case ST_BOX:
            return normal_from_box(pos, o.box);
        default:
            return (Vec3){NAN, NAN, NAN};
    }
    return (Vec3){NAN, NAN, NAN};
}
