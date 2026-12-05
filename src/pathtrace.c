#include <math.h>
#include <stdlib.h>
#include "pathtrace.h"
#include "collision.h"

#define PI_F  3.14159265358979f
#define BLACK ((Vec3){0.0f, 0.0f, 0.0f})


float rand_num(float min, float max)
{
    return min + ((float)rand() / (float)RAND_MAX) * (max - min);
}

Vec3 random_ray(Vec3 n) {
    Vec3 r;
    float len2;

    do {
        r = (Vec3){
            rand_num(-1.0f, 1.0f),
            rand_num(-1.0f, 1.0f),
            rand_num(-1.0f, 1.0f)
        };

        len2 = vec3_length_squared(r);

    } while (len2 > 1.0f || len2 < 1e-6f);

    if (vec3_dot(r, n) < 0.0f) {
        r = vec3_mul(r, -1.0f);
    }

    return vec3_normalize(r);
}


static struct Pixel to_pixel(Vec3 c, float gamma) {
    const float inv_gamma = 1.0f / gamma;
    const float v[3] = {c.x, c.y, c.z};
    byte out[3];
    for (int k = 0; k < 3; k++) {
        float x = fminf(fmaxf(v[k], 0.0f), 1.0f);   // clamp to [0, 1]
        x = powf(x, inv_gamma);                      // gamma correction 
        out[k] = (byte)(x * 255.0f + 0.5f);
    }
    return (struct Pixel){out[0], out[1], out[2]};
}

Vec3 path_tracer(Vec3 e, Vec3 r, const struct Scene *S, int d, int dmax){
    if(d==dmax){
        return BLACK;
    }
    float* distance;
    const Ray ray={e, r};
    const Collision hit=first_scene_collision(&ray, S,distance );
    if(hit.object_index==NULL){
        return BLACK;
    }
    size_t o=hit.object_index;
    Vec3 r_new=random_ray(hit.normal);
    const float cos_theta = vec3_dot(r_new, hit.normal);

    const Vec3 origin = hit.point;
    const Vec3 c_i = path_tracer(origin, r_new, S, d + 1, dmax);

    const struct Color col = S->colors[o];
    const Vec3 reflectance = {col.r / 255.0f, col.g / 255.0f, col.b / 255.0f};
    const Vec3 BRDF = vec3_mul(reflectance, cos_theta / PI_F);

    const float p = 1.0f / (2.0f * PI_F);
    const Vec3 c = vec3_add(vec3_mul(vec3_cross(c_i, BRDF), 1.0f / p), S->materials->emittance);

    return c;

}


struct Image render_path_traced(const Camera *cam, const struct Scene *scene, const RenderConfig *rc) {
    const size_t width  = rc->width;
    const size_t height = rc->height;
    const size_t spp    = rc->spp > 0 ? rc->spp : 1;
    const float fov     = rc->fov * (PI_F / 180.0f);

    struct Image img = new_img(width, height);

    for (size_t i = 0; i < width; i++) {
        for (size_t j = 0; j < height; j++) {

            const Vec3 r = ray_direction(cam, i, j, width, height, fov);

            Vec3 sum = BLACK;
            for (size_t s = 0; s < spp; s++) {
                sum = vec3_add(sum, path_tracer(cam->position, r, scene, 0, (int)rc->max_depth));
            }
            const Vec3 mean = vec3_mul(sum, 1.0f / (float)spp);

            img.pixels[(height - 1 - j) * width + i] = to_pixel(mean, rc->gamma);
        }
    }

    return img;
}
