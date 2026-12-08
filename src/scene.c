#include <stdlib.h>
#include <math.h>
#include "defs.h"
#include "ray.h"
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

static Vec3 normal_from_plane(const Ray* r, struct InfPlane o) {
    switch (o.axis) {
        case PLANE_X: {
            return (Vec3){r->origin.x > o.pos.x ? 1.0 : -1.0, 0.0, 0.0};
        }
        case PLANE_Y: {
            return (Vec3){0.0, r->origin.y > o.pos.y ? 1.0 : -1.0, 0.0};
        }
        case PLANE_Z: {
            return (Vec3){0.0, 0.0, r->origin.z > o.pos.z ? 1.0 : -1.0};
        }
        default: return (Vec3){NAN, NAN, NAN};
    }
}

Vec3 get_normal(Vec3 pos, const Ray* ray, union Shape o, int s) {
    switch(s) {
        case ST_SPHERE:
            return normal_from_sphere(pos, o.sphere);
        case ST_BOX:
            return normal_from_box(pos, o.box);
        case ST_PLANE:
            return normal_from_plane(ray, o.plane);
        case ST_NONE:
        default:
            return (Vec3){NAN, NAN, NAN};
    }
    return (Vec3){NAN, NAN, NAN};
}
