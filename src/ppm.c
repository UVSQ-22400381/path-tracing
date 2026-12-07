#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "renderer.h"

struct Image new_img(size_t width, size_t height) {
  const size_t size = width * height;
  void *data = calloc(size, sizeof(struct Pixel));
  assert(data != NULL);
  struct Image new = {.width = width, .height = height, .pixels = NULL};
  new.pixels = (struct Pixel*)data;
  return new;
}

void free_image(struct Image *img) {
  free(img->pixels);
  img->pixels = NULL;
}

void format_pixel_ascii(struct Pixel p, FILE *f, bool new_line) {
  fprintf(f, new_line ? "%d %d %d\n" : "%d %d %d   ", p.r, p.g, p.b);
}

int save_img_ascii(struct Image *img, char *path) {
  FILE *f = fopen(path, "w+");
  if (!f) {
    return -1;
  }

  fprintf(f, "P3\n%zu %zu\n255\n", img->width, img->height);

  const size_t len = img->width * img->height;
  for (size_t i = 0; i < len; i++) {
    format_pixel_ascii(img->pixels[i], f, (i % img->width == (img->width - 1)));
  }

  fclose(f);
  return 0;
}
