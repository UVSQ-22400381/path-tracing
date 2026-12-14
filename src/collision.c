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
float ray_sphere_intersection(const Ray *ray, const struct Sphere *sphere) {
    Vec3 oc = vec3_sub(ray->origin, sphere->center);
    float a = vec3_dot(ray->direction, ray->direction);
    float b = 2.0f * vec3_dot(oc, ray->direction);
    float c = vec3_dot(oc, oc) - sphere->radius * sphere->radius;
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0.0f || a==0.0f ){
       return INFINITY;
    }
    float d=sqrtf(discriminant);
    float t=(-b - d) / (2.0f * a); // Return the nearest intersection point
    if(t<0){
        t=(-b + d) / (2.0f * a);
    }
    if (t < 0) {
        return INFINITY;
    }
    return t;
}

float ray_box_intersection(const Ray *ray, const struct AABBox *box) {
    float t1, t2, tmin = -INFINITY, tmax = INFINITY;
    const Vec3 inv = {
        1.f / ray->direction.x,
        1.f / ray->direction.y,
        1.f / ray->direction.z,
    };

    t1 = (box->low.x - ray->origin.x) * inv.x;
    t2 = (box->high.x - ray->origin.x) * inv.x;
    tmin = fmaxf(tmin, fminf(t1, t2));
    tmax = fminf(tmax, fmaxf(t1, t2));

    t1 = (box->low.y - ray->origin.y) * inv.y;
    t2 = (box->high.y - ray->origin.y) * inv.y;
    tmin = fmaxf(tmin, fminf(t1, t2));
    tmax = fminf(tmax, fmaxf(t1, t2));

    t1 = (box->low.z - ray->origin.z) * inv.z;
    t2 = (box->high.z - ray->origin.z) * inv.z;
    tmin = fmaxf(tmin, fminf(t1, t2));
    tmax = fminf(tmax, fmaxf(t1, t2));

    if (tmax < fmaxf(tmin, 0.f))
        return INFINITY;

    return tmin >= 0.f ? tmin : tmax;

}

float ray_plane_intersection(const Ray* r, struct InfPlane* plane) {
    float t = 0.f;
    switch (plane->axis) {
        case PLANE_X: {
            if (fabs(r->direction.x) < 1e-6f) return INFINITY;
            t = (plane->pos.x - r->origin.x) / r->direction.x;
            break;
        }
        case PLANE_Y: {
            if (fabs(r->direction.y) < 1e-6f) return INFINITY;
            t = (plane->pos.y - r->origin.y) / r->direction.y;
            break;
        }
        case PLANE_Z: {
            if (fabs(r->direction.z) < 1e-6f) return INFINITY;
            t = (plane->pos.z - r->origin.z) / r->direction.z;
            break;
        }
        default: {
            t = INFINITY;
            break;
        }
    }
    return t > 0.f ? t : INFINITY;
}

float get_intersection(const Ray *r, const size_t o, const struct Scene *s) {
    switch (s->shapetypes[o]) {
        case ST_SPHERE:
            return ray_sphere_intersection(r, &s->shapes[o].sphere);
        case ST_BOX:
            return ray_box_intersection(r, &s->shapes[o].box);
        case ST_PLANE:
            return ray_plane_intersection(r, &s->shapes[o].plane);
        case ST_NONE:
        default:
            return INFINITY;
    }
}

Collision first_scene_collision(const Ray *ray, const struct Scene *scene, float* distance) {
    Collision result = {
        .object_index = -1,
        .point = VEC_NULL,
        .normal = VEC_NULL
    };

    float t_min = INFINITY;

    if (ray == NULL || scene == NULL) {
        return result;
    }

    for (size_t i = 0; i < scene->n; i++) {
        float t = get_intersection(ray, i, scene);

        if (!isfinite(t)) continue;

        if (t < t_min) {
            t_min = t;
            result.object_index = i;
        }
    }

    const Vec3 intersection = vec3_add(ray->origin, vec3_mul(ray->direction, t_min));
    result.point = intersection;
    result.normal = get_normal(
        intersection, ray,
        scene->shapes[result.object_index], scene->shapetypes[result.object_index]
    );
    if(distance) *distance=t_min;

    return result;
}
