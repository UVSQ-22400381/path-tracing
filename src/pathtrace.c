#include <math.h>
#include <stdlib.h>
#include "pathtrace.h"
#include "collision.h"

#define PI_F  3.14159265358979f
#define BLACK ((Vec3){0.0f, 0.0f, 0.0f})

static float rand_signed(void) {
    return 2.0f * ((float)rand() / (float)RAND_MAX) - 1.0f;
}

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

struct Image render_path_traced(
    const Camera *cam,
    const struct Scene *scene,
    const RenderConfig *rc
) {
    const size_t width  = rc->width;
    const size_t height = rc->height;
    const size_t spp    = rc->spp > 0 ? rc->spp : 1;
    const float fov     = rc->fov * (PI_F / 180.0f);

    struct Image img = new_img(width, height);

    for (size_t i = 0; i < width; i++) {
        for (size_t j = 0; j < height; j++) {

            Vec3 sum = BLACK;

            for (size_t s = 0; s < spp; s++) {

                // 1. Position aléatoire dans le pixel
                float rx = rand_num(0.0f, 1.0f);
                float ry = rand_num(0.0f, 1.0f);

                float px = (float)i + rx;
                float py = (float)j + ry;

                // 2. Génération du rayon primaire
                Vec3 r = ray_direction(
                    cam, px, py, width, height, fov
                );

                // 3. Tracé du chemin lumineux
                Vec3 sample = trace_ray(
                    cam->position,
                    r,
                    scene,
                    0,
                    (int)rc->max_depth
                );

                // 4. Accumulation
                sum = vec3_add(sum, sample);
            }

            // 5. Moyenne des échantillons
            Vec3 mean = vec3_mul(
                sum,
                1.0f / (float)spp
            );

            img.pixels[(height - 1 - j) * width + i] =
                to_pixel(mean, rc->gamma);
        }
    }

    return img;
}