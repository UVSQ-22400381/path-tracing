#include "ray.h"
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stddef.h>

//srand(time(NULL));

Vec3 ray_direction(const Camera *cam, size_t i, size_t j, size_t width, size_t height, float fov) {
    
    // Viewport dimensions
    float hx = 2.0f * tanf(fov / 2.0f);
    float hy = hx * (float)(height -1) / (float)(width - 1);

    
    // Viewport center
    Vec3 center = vec3_add(cam->position, cam->t);

    // Offset between two adjacent pixels
    Vec3 qx = vec3_mul(cam->b, hx / (float)(width - 1));
    Vec3 qy = vec3_mul(cam->v, hy / (float)(height - 1));

    // Bottom-left corner of the viewport
    Vec3 p11 = vec3_sub(
        vec3_sub(center, vec3_mul(cam->b, hx / 2.0f)),
        vec3_mul(cam->v, hy / 2.0f)
    );

    // Position of the pixel using zero-based indexing
    Vec3 pixel = vec3_add(
        p11,
        vec3_add(
            vec3_mul(qx, (float)i),
            vec3_mul(qy, (float)j)
        )
    );

    // Normalize the ray direction
    return vec3_normalize(vec3_sub(pixel, cam->position));
}


float rand_num(float min, float max){
    return min +((float)rand()/(float)RAND_MAX)*(max-min);
}

Vec3 rand_vec(float min, float max){
    Vec3 vec_rand;
    vec_rand.x=rand_num(min, max);
    vec_rand.y=rand_num(min, max);
    vec_rand.z=rand_num(min, max);

    return vec_rand;
}

Vec3 random_hemisphere( Vec3 normal){
    Vec3 direction=rand_vec(-1.0f, 1.0f);
    if(vec3_dot(direction,normal)<0.0f){
        direction=vec3_mul(direction,-1);
    } 
    return vec3_normalize(direction);
}


Vec3 rand_uniform_hemi( Vec3 normal){
    float u= rand_num(0.0f, 1.0f);
    float v= rand_num(0.0f, 1.0f);

    float z=u;
    float phi=2*(float)M_PI*v;
    float r=sqrt(1.0f-z*z);
    Vec3 local={ r * cosf(phi), r * sinf(phi), z};

    Vec3 auxiliary;

    if (fabsf(normal.z) < 0.999f)
        auxiliary = (Vec3){0.0f, 0.0f, 1.0f};
    else
        auxiliary = (Vec3){0.0f, 1.0f, 0.0f};

    Vec3 tangent = vec3_normalize(vec3_cross(auxiliary, normal));
    Vec3 bitangent = vec3_cross(normal, tangent);

    Vec3 direction = vec3_add(
        vec3_add(
            vec3_mul(tangent, local.x),
            vec3_mul(bitangent, local.y)
        ),
        vec3_mul(normal, local.z)
    );

    return direction;
}