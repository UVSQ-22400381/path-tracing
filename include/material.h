#ifndef MATERIAL_H
#define MATERIAL_H

#include "vec3.h"

typedef struct {
    Vec3 emittance;
    Vec3 reflection;
} Material;

/**
 * Create a material from its emission and reflection properties.
 */
Material material_create(Vec3 emittance, Vec3 reflection);

#endif