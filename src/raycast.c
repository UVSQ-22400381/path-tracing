#include "raycast.h"
#include "config.h"
#include "renderer.h"
#include "ray.h"
#include "collision.h"
#include "defs.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>

static const Vec3
T = { 1.f, 0.f, 0.f },
V = { 0.f, 1.f, 0.f },
B = { 0.f, 0.f, 1.f };

void free_camera(Camera* cam) {
    free(cam);
}

// rotation de la caméra autour de l'axe z
Vec3 pitch(float alpha, Vec3 v){
    const float c = cosf(alpha);
    const float s = sinf(alpha);

    Vec3 res = {
        .x = v.x * c - v.y * s,
        .y = v.x * s + v.y * c,
        .z = v.z,
    };

    return res;
}

// rotation de la caméra autour de l'axe y
Vec3 yaw(float beta, Vec3 v){
    const float c = cosf(beta);
    const float s = sinf(beta);
    
    Vec3 res = {
        .x = v.x * c + v.z * s,
        .y = v.y,
        .z = v.x * (-s) + v.z * c,
    };

    return res;
}

void rotate_cam(Camera *cam) {
    const float beta  = cam->beta;
    const float alpha = cam->alpha;

    cam->t = yaw(beta, pitch(alpha, T));
    cam->v = yaw(beta, pitch(alpha, V));
    cam->b = yaw(beta, pitch(alpha, B));
}

void cam_look_at(Camera *cam, Vec3 target) {
    Vec3 d = vec3_normalize(vec3_sub(target, cam->position));

    if (d.y > 0.9999f)  d.y = 0.9999f;
    if (d.y < -0.9999f) d.y = -0.9999f;

    cam->alpha = asinf(d.y);
    cam->beta  = atan2f(-d.z, d.x);

    rotate_cam(cam);
}

Camera* new_camera(Vec3 position, Vec3 target){
    Camera* cam = malloc(sizeof(Camera));
    if (cam == NULL) {
        perror("Erreur d'allocation");
        exit(1);
    }

    cam->position=position;

    cam->t = T;
    cam->v = V;
    cam->b = B;

    cam_look_at(cam, target);

    return cam;
}

struct Image render_raycast(const struct Scene* s, const struct RenderConfig* rc) {
    const Vec3 eye      = rc->cam_pos;
    const Vec3 target   = vec3_add(eye, rc->target);
    const Camera *cam   = new_camera(eye, target);
    const float fov     = rc->fov * (PI / 180.0);

    const size_t width = rc->width;
    const size_t height = rc->height;

    LOG("RAYCAST > Setting up viewport\n");
    Ray *viewport = calloc(width * height, sizeof(Ray));
    for (size_t i = 0; i < width; i++) {
        for (size_t j = 0; j < height; j++) {
            viewport[j * width + i] = (Ray){
                .origin     = eye,
                .direction  = ray_direction(cam, i, j, width, height, fov),
            };
        }
    }

    LOG("RAYCAST > Setting up image\n");
    struct Image img = new_img(width, height);
    for (size_t i = 0; i < width; i++) {
        for (size_t j = 0; j < height; j++) {
            struct Pixel *pixel = &img.pixels[(width - 1 - j) * width + i];
            const Collision c = first_scene_collision(
                &viewport[j * width + i],
                s,
                NULL
            );
            if (c.object_index == (size_t)-1) {
                pixel->r = 0;
                pixel->g = 0;
                pixel->b = 0;   
            }
            else {
                const struct Color col = s->colors[c.object_index];
                pixel->r = col.r;
                pixel->g = col.g;
                pixel->b = col.b;
            }
        }
    }
    free(viewport);
    return img;
}
