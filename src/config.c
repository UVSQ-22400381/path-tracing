#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "str_utils.h"

#define CONFIG_FILE "config.ini"

enum RCField {
  RCF_CAMPOS,
  RCF_TARGET,
  RCF_FOV,
  RCF_HEIGHT,
  RCF_WIDTH,
  RCF_SPP,
  RCF_DEPTH,
  RCF_GAMMA,
};

static RenderConfig default_config(void) {
  return (RenderConfig){
    .cam_pos  = (Vec3){0.f, 0.f, 0.f},
    .target   = (Vec3){1.f, 0.f, 0.f},
    .fov      = 60.0,
    .height   = 512,
    .width    = 512,
    .spp      = 100,
    .max_depth = 4,
    .gamma    = 1.0f,
  };
}

int match_field(char *field) {
  if (!field) return -1;

  if (strcmp(field, "cam_pos") == 0)
    return RCF_CAMPOS;
  else if (strcmp(field, "target") == 0)
    return RCF_TARGET;
  else if (strcmp(field, "fov") == 0)
    return RCF_FOV;
  else if (strcmp(field, "height") == 0)
    return RCF_HEIGHT;
  else if (strcmp(field, "width") == 0)
    return RCF_WIDTH;
  else if (strcmp(field, "sampling") == 0)
    return RCF_SPP;
  else if (strcmp(field, "depth") == 0)
    return RCF_DEPTH;
  else if (strcmp(field, "gamma") == 0)
    return RCF_GAMMA;
  else
    return -1;
}

void assign_config_value(RenderConfig *rc, char *line) {
  char* field = strtok(line, "=");
  char* remaining = strtok(NULL, " ");

  switch (match_field(field)) {
    default:
      return;

    case RCF_CAMPOS: {
      Vec3 v;
      int err = parse_vec(&v, remaining);
      if (err || (isnormal(v.x) && isnormal(v.y) && isnormal(v.z)))
        rc->cam_pos = v;
      break;
    }

    case RCF_TARGET: {
      Vec3 v;
      int err = parse_vec(&v, remaining);
      if (err || (isnormal(v.x) && isnormal(v.y) && isnormal(v.z)))
        rc->target = v;
      break;
    }

    case RCF_FOV: {
      float x;
      parse_float(&x, remaining);
      if (isnormal(x)) rc->fov = x; 
      break;
    }

    case RCF_HEIGHT: {
      size_t x;
      parse_long(&x, remaining);
      if (x > 0) rc->height = x; 
      break;
    }

    case RCF_WIDTH: {
      size_t x;
      parse_long(&x, remaining);
      if (x > 0) rc->width = x; 
      break;
    }

    case RCF_SPP: {
      size_t x;
      parse_long(&x, remaining);
      if (x > 0) rc->spp = x;
      break;
    }

    case RCF_DEPTH: {
      size_t x;
      parse_long(&x, remaining);
      if (x > 0) rc->max_depth = x;
      break;
    }
    
    case RCF_GAMMA: {
      float x;
      parse_float(&x, remaining);
      if (x != 0.0) rc->gamma = x;
      break;
    }
  }
}

RenderConfig init_config(char* path) {
  RenderConfig conf = default_config();

  FILE *f = NULL;
  if (path) f = fopen(path, "r");
  if (!f) f = fopen("./"CONFIG_FILE, "r");
  if (!f) {
    fprintf(stderr, "config file not found, using default configuration\n");
    return conf;
  }

  const size_t LINE_LENGTH = 128;
  char line[LINE_LENGTH];
  while (fgets(line, LINE_LENGTH, f)) {
    assign_config_value(&conf, line);
  }

  return conf;
}
