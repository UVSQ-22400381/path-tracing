#ifndef RENDERER_H
#define RENDERER_H

#include "config.h"
#include "scene.h"
#include <stddef.h>

typedef unsigned char byte;

struct Pixel {
  byte r, g, b;
};

struct Image {
  size_t width;
  size_t height;
  struct Pixel *pixels;
};

struct Image new_img(size_t width, size_t height);

void free_image(struct Image *img);

int save_img_ascii(struct Image *img, char *path);

struct Image render_raycast(const struct Scene* s, const struct RenderConfig* rc);
struct Image render_path_trace(const struct Scene* s, const struct RenderConfig* rc);

#endif
