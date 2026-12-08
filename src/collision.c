#include "collision.h"
#include "scene.h"
#include <math.h>
#include <stddef.h>

#define VEC_NULL (Vec3){NAN, NAN, NAN}

/** Calculates the intersection of a ray with a sphere.
 * @param ray The ray to test intersection with
 * @param sphere The sphere to test intersection with
 * @return The parameter t of the intersection point, or -1.0f if no intersection
 */
Vec3 ray_sphere_intersection(const Ray *ray, const struct Sphere *sphere) {
    Vec3 oc = vec3_sub(ray->origin, sphere->center);
    float a = vec3_dot(ray->direction, ray->direction);
    float b = 2.0f * vec3_dot(oc, ray->direction);
    float c = vec3_dot(oc, oc) - sphere->radius * sphere->radius;
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0.0f || a==0.0f ){
       return VEC_NULL;
    }
    float d=sqrtf(discriminant);
    float t=(-b - d) / (2.0f * a); // Return the nearest intersection point
    if(t<0){
        t=(-b + d) / (2.0f * a);
    }
    if (t < 0) {
        return VEC_NULL;
    }
    return vec3_add(ray->origin, vec3_mul(ray->direction, t));
}



Vec3 ray_box_intersection(const Ray *ray, const struct AABBox *box) {
    float tminx, tmaxx;
    float tminy, tmaxy;
    float tminz, tmaxz;

    float t_close, t_far;
    float tmp = 0.f;

    //Axe x
    if (fabs(ray->direction.x) <= 1e-6f) {
        tminx = -INFINITY;
        tmaxx = INFINITY;
    } else {
        tminx = (box->low.x - ray->origin.x) / ray->direction.x;
        tmaxx = (box->high.x - ray->origin.x) / ray->direction.x;
        if(tminx > tmaxx) {
            tmp   = tminx;
            tminx = tmaxx;
            tmaxx = tmp;
            }
        }
    
    // Axe y
    if (fabs(ray->direction.y) <= 1e-6f) {
        tminy = -INFINITY;
        tmaxy = INFINITY;
    } else {
        tminy = (box->low.y - ray->origin.y) / ray->direction.y;
        tmaxy = (box->high.y - ray->origin.y) / ray->direction.y;

        if (tminy > tmaxy) {
            tmp = tminy;
            tminy = tmaxy;
            tmaxy = tmp;
        }
    }

    //Axe z
    if (fabs(ray->direction.z) <= 1e-6f) {
        tminz = -INFINITY;
        tmaxz = INFINITY;
    } else {
        tminz = (box->low.z - ray->origin.z) / ray->direction.z;
        tmaxz = (box->high.z - ray->origin.z) / ray->direction.z;

        if (tminz > tmaxz) {
            tmp = tminz;
            tminz = tmaxz;
            tmaxz = tmp;
        }
    }

    //Inetersection
    t_close = fmaxf(tminx, fmaxf(tminy, tminz));
    t_far = fminf(tmaxx,fminf(tmaxy,tmaxz));

    //If no intersection
    if(t_close > t_far || t_far < 0.0f){
         return VEC_NULL;
    }

    if (t_close < 0.0f)
         t_close=t_far;

    return vec3_add(
        ray->origin,
        vec3_mul(ray->direction, t_close)
    );

}

Vec3 ray_plane_intersection(const Ray* r, struct InfPlane* plane) {
    float t = 0.f;
    switch (plane->axis) {
        case PLANE_X: {
            if (fabs(r->direction.x) < 1e-6f) return VEC_NULL;
            t = (plane->pos.x - r->origin.x) / r->direction.x;
            return t > 0.f ?
                vec3_add(r->origin, vec3_mul(r->direction, t)) : VEC_NULL;
        }
        case PLANE_Y: {
            if (fabs(r->direction.y) < 1e-6f) return VEC_NULL;
            t = (plane->pos.y - r->origin.y) / r->direction.y;
            return t > 0.f ?
                vec3_add(r->origin, vec3_mul(r->direction, t)) : VEC_NULL;
        }
        case PLANE_Z: {
            if (fabs(r->direction.z) < 1e-6f) return VEC_NULL;
            t = (plane->pos.z - r->origin.z) / r->direction.z;
            return t > 0.f ?
                vec3_add(r->origin, vec3_mul(r->direction, t)) : VEC_NULL;
        }
        default: return VEC_NULL;
    }
}

Vec3 get_intersection(const Ray *r, const size_t o, const struct Scene *s) {
    switch (s->shapetypes[o]) {
        case ST_SPHERE:
            return ray_sphere_intersection(r, &s->shapes[o].sphere);
        case ST_BOX:
            return ray_box_intersection(r, &s->shapes[o].box);
        case ST_PLANE:
            return ray_plane_intersection(r, &s->shapes[o].plane);
        case ST_NONE:
        default:
            return VEC_NULL;
    }
}

Collision first_scene_collision(const Ray *ray, const struct Scene *scene, float* distance) {

    // Initialize the result
    Collision result = {
        .object_index = -1,
        .point = VEC_NULL,
        .normal = VEC_NULL
    };

    if (distance) *distance = INFINITY;
    float t_min = INFINITY;

    if (ray == NULL || scene == NULL) {
        return result;
    }

    // Iterate through all objects in the scene
    for (size_t i = 0; i < scene->n; i++) {

        Vec3 intersection = get_intersection(ray, i, scene);

        // Skip invalid intersections
        if (!isfinite(intersection.x) ||
            !isfinite(intersection.y) ||
            !isfinite(intersection.z))
        {
            continue;
        }

        Vec3 diff = vec3_sub(intersection, ray->origin);
        
        float t= vec3_length_squared(diff);

        // Keep the closest intersection
        if (t < t_min) {
            t_min = t;
            result.object_index = i;
            result.point = intersection;
            result.normal = get_normal(intersection, ray, scene->shapes[i], scene->shapetypes[i]);
        }
        if(distance) *distance=t;
    }

    return result;
}
