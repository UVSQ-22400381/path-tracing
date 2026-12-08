#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../include/scene.h"
#include "logger.h"
#include "vec3.h"
#include "str_utils.h"

struct TempScene {
    size_t n;
    union Shape *shapes;
    int *shapetypes;
    struct Color *colors;
    Material *materials;

    size_t len;
};

int init_temp(struct TempScene* tsc, size_t n) {
    if (!tsc) {
        return -1;
    }

    if (n == 0) {
        return 0;
    }

    void* mem = NULL;
    mem = malloc(sizeof(int) * n);
    if (!mem) {
        return -1;
    }
    tsc->shapetypes = mem;

    mem = malloc(sizeof(union Shape) * n);
    if (!mem) {
        free(tsc->shapetypes);
        return -1;
    }
    tsc->shapes = mem;

    mem = malloc(sizeof(struct Color) * n);
    if (!mem) {
        free(tsc->shapes);
        free(tsc->shapetypes);
        return -1;
    }
    tsc->colors = mem;

    mem = malloc(sizeof( Material) * n);
    if (!mem) {
        free(tsc->colors);
        free(tsc->shapes);
        free(tsc->shapetypes);
        return -1;
    }
    tsc->materials = mem;

    for (size_t k = 0; k < n; k++) {
        tsc->materials[k] = material_create(
            (Vec3){0.0f, 0.0f, 0.0f},
            (Vec3){0.8f, 0.8f, 0.8f}
        );
    }

    tsc->n = n;
    tsc->len = 0;
    return 0;
}

void free_temp(struct TempScene* tsc) {
    free(tsc->shapes);
    free(tsc->shapetypes);
    free(tsc->colors);
    free(tsc->materials);

    tsc->shapes = NULL;
    tsc->shapetypes = NULL;
    tsc->colors = NULL;
    tsc->materials = NULL;
    tsc->len = 0;
    tsc->n = 0;
}

int parse_color(struct Color* c, const char* str) {
    unsigned int hex;
    if (sscanf(str, "%x", &hex) != 1) {
        return -1;
    }
    c->r = (hex >> 16) & 0xFF;
    c->g = (hex >>  8) & 0xFF;
    c->b =  hex        & 0xFF;
    return 0;
}

int parse_material(Material* m, char* color, char* emit) {
    if (((m == NULL) | (color == NULL) | (emit == NULL)) != 0) return -1;
    struct Color c  = {0};
    Vec3 emittance = {0};
    int err = 0;

    err |= parse_color(&c, color);
    err |= parse_vec(&emittance, emit);

    if (err) return -1;

    const Vec3 proportions = { c.r/255.0f, c.g/255.0f, c.b/255.0f };
    m->reflection = proportions;
    m->emittance = emittance;
    
    return 0;
}

int parse_sphere(struct TempScene* tsc, char** args, int argc) {
    LOG("obj[%zu] :: sphere, argc = %d\n", tsc->len, argc);
    if (argc < 4) return -1;
    LOG("obj[%zu] :: argc OK\n", tsc->len);
    int err = 0;
    struct Sphere* sphere = &tsc->shapes[tsc->len].sphere;
    err |= parse_vec(&sphere->center, args[0]);
    err |= parse_float(&sphere->radius, args[1]);
    err |= parse_material(&tsc->materials[tsc->len], args[2], args[3]);
    // kept for retro-compatibility
    err |= parse_color(&tsc->colors[tsc->len], args[2]);

    return err;
}

int parse_aabb(struct TempScene* tsc, char** args, int argc) {
    LOG("obj[%zu] :: AABB, argc = %d\n", tsc->len, argc);
    if (argc < 4) return -1;
    LOG("obj[%zu] :: argc OK\n", tsc->len);
    int err = 0;
    struct AABBox* box = &tsc->shapes[tsc->len].box;
    err |= parse_vec(&box->low, args[0]);
    err |= parse_vec(&box->high, args[1]);
    err |= parse_material(&tsc->materials[tsc->len], args[2], args[3]);
    // kept for retro-compatibility
    err |= parse_color(&tsc->colors[tsc->len], args[2]);

    return err;
}

int parse_plane(struct TempScene* tsc, char** args, int argc) {
    LOG("obj[%zu] :: Plane, argc = %d\n", tsc->len, argc);
    if (argc < 4) return -1;
    LOG("obj[%zu] :: argc OK\n", tsc->len);
    int err = 0;
    struct InfPlane* plane = &tsc->shapes[tsc->len].plane;
    err |= parse_vec(&plane->pos, args[0]);
    err |= parse_int(&plane->axis, args[1]);
    err |= parse_material(&tsc->materials[tsc->len], args[2], args[3]);
    // kept for retro-compatibility
    err |= parse_color(&tsc->colors[tsc->len], args[2]);

    return err;
}

const int MAX_WORDS = 16;

int tokenize_line(char *line, char **words) {
    int n = 0;
    char *token = strtok(line, " \n");

    while (token != NULL && n < MAX_WORDS) {
        words[n++] = token;
        LOG("[%s]", token);
        token = strtok(NULL, " \n");
    }
    LOG("\n");

    return n;
}

int add_obj(struct TempScene* tsc, char* obj) {
    LOG("obj[%zu] :: parsing: %s", tsc->len, obj);
    int ok = -1;
    if (tsc->len >= tsc->n) {
        LOG("obj[%zu] :: reached max capacity, skipping\n", tsc->len);
        return 0;
    }

    if (strlen(obj) < 2) {
        LOG("obj[%zu] !! line was empty\n", tsc->len);
        return ok;
    }

    char buf[256];
    strncpy(buf, obj, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';

    char* args[MAX_WORDS];
    int argc = tokenize_line(obj, args);
    if (!argc) {
        LOG("obj[%zu] !! tokenizing failure\n", tsc->len);
        return -1;
    }

    if (args[0][0] == 'S') {
        ok = parse_sphere(tsc, args+1, argc-1);
        if (ok == 0) {
            tsc->shapetypes[tsc->len] = ST_SPHERE;
            ++tsc->len;
        }
    }

    else if (args[0][0] == 'B') {
        ok = parse_aabb(tsc, args+1, argc-1);
        if (ok == 0) {
            tsc->shapetypes[tsc->len] = ST_BOX;
            ++tsc->len;
        }
    }

    else if (args[0][0] == 'P') {
        ok = parse_plane(tsc, args+1, argc-1);
        if (ok == 0) {
            tsc->shapetypes[tsc->len] = ST_PLANE;
            ++tsc->len;
        }
    }

    return ok;
}

#define EMPTY_SCENE (struct Scene){0}

struct Scene load_scene_file(char* path) {
    FILE *f = fopen(path, "r");
    if (!f) {
        LOG("scene file not found\n");
        return EMPTY_SCENE;
    }

    const size_t LINE_LENGTH = 256;
    char line[LINE_LENGTH];
    size_t n = 0;
    if (fgets(line, LINE_LENGTH, f)) {
        int ok = sscanf(line, "%zu", &n);
        if (ok != 1) {
            fclose(f);
            LOG("scene obj amount missing\n");
            return EMPTY_SCENE;
        }
    }

    struct TempScene tsc = {0};
    int ok = init_temp(&tsc, n);
    if (ok < 0) {
        fclose(f);
        LOG("temp_scene initialization failure\n");
        return EMPTY_SCENE;
    }

    while (fgets(line, LINE_LENGTH, f) && tsc.len < tsc.n) {
        if (line[0] == '\n' || line[0] == '#') {
            continue;
        }

        int ok = add_obj(&tsc, line);

        if (ok < 0) {
            fclose(f);
            LOG("failed to add obj[%zu]\n", tsc.len);
            free_temp(&tsc);
            return EMPTY_SCENE;
        }
    }

    fclose(f);
    return (struct Scene){
        .n = tsc.len,
        .shapetypes = tsc.shapetypes,
        .shapes = tsc.shapes,
        .colors = tsc.colors,
        .materials = tsc.materials
    };
}
