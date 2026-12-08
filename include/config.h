#ifndef CONFIG_H
#define CONFIG_H

#include "vec3.h"
#include "stddef.h"

struct RenderConfig {
  Vec3 cam_pos;
  Vec3 target;
  float fov;
  size_t height;
  size_t width;
  size_t spp;        // samples per pixel (Monte Carlo samples)
  size_t max_depth;  // maximum number of bounces per path
  float gamma;      // gamma correction
};
typedef struct RenderConfig RenderConfig;

RenderConfig init_config(char* path);

#endif
