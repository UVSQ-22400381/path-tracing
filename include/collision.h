#ifndef COLLISION_H
#define COLLISION_H

#include "vec3.h"
#include "scene.h"
#include "ray.h"



typedef struct {
    size_t object_index;
    Vec3 point;
    Vec3 normal;
} Collision;

float ray_sphere_intersection(const Ray *ray, const struct Sphere *sphere);

float ray_box_intersection(const Ray *ray, const struct AABBox *box);

Collision first_scene_collision(const Ray *ray, const struct Scene *scene, float* distance);

#endif
