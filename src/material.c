#include "material.h"

Material material_create(Vec3 emittance, Vec3 reflection) {
    return (Material) {
        .emittance = emittance,
        .reflection = reflection
    };
}

