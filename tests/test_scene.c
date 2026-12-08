#include "unity.h"
#include <stdlib.h>
#include <stdio.h>
#include "scene.h"

#define TEST_DIR "./test_scenes"

void test_scene_load_valid(void) {
    struct Scene scene = load_scene_file(TEST_DIR "/scene_valid.txt");

    // SHAPE TYPES
    TEST_ASSERT_NOT_NULL(scene.shapetypes);
    int types[5] = {0, 1, 0, 0, 1};
    TEST_ASSERT_EQUAL_INT_ARRAY(types, scene.shapetypes, 5);

    // COLORS
    TEST_ASSERT_NOT_NULL(scene.colors);

    TEST_ASSERT_EQUAL_CHAR(scene.colors[0].r, 0x11);
    TEST_ASSERT_EQUAL_CHAR(scene.colors[0].g, 0x11);
    TEST_ASSERT_EQUAL_CHAR(scene.colors[0].b, 0x11);

    TEST_ASSERT_EQUAL_CHAR(scene.colors[1].r, 0x22);
    TEST_ASSERT_EQUAL_CHAR(scene.colors[1].g, 0x22);
    TEST_ASSERT_EQUAL_CHAR(scene.colors[1].b, 0x22);

    TEST_ASSERT_EQUAL_CHAR(scene.colors[2].r, 0x33);
    TEST_ASSERT_EQUAL_CHAR(scene.colors[2].g, 0x33);
    TEST_ASSERT_EQUAL_CHAR(scene.colors[2].b, 0x33);

    TEST_ASSERT_NOT_NULL(scene.shapes);
    TEST_ASSERT(scene.n == 5);

    free_scene(&scene);
}

// NOTE:
// Need to find a way to test the invalid cases in one function
// while knowing which one fails/succeeds.

void test_scene_load_invalid_0(void) {
    struct Scene scene = load_scene_file(TEST_DIR "/scene_invalid_0.txt");
    TEST_ASSERT(scene.shapetypes == NULL);
    TEST_ASSERT(scene.shapes == NULL);
    TEST_ASSERT(scene.n == 0);
}

void test_scene_load_invalid_1(void) {
    struct Scene scene = load_scene_file(TEST_DIR "/scene_invalid_1.txt");
    TEST_ASSERT(scene.shapetypes == NULL);
    TEST_ASSERT(scene.shapes == NULL);
    TEST_ASSERT(scene.n == 0);
}

void test_scene_load_nothing(void) {
    struct Scene scene = load_scene_file(TEST_DIR "/scene_comments.txt");
    TEST_ASSERT(scene.shapetypes != NULL);
    TEST_ASSERT(scene.shapes != NULL);
    TEST_ASSERT(scene.n == 0);

    free_scene(&scene);
}

void test_normal_box(void) {
    const struct AABBox box = {
        (Vec3){0.f, 0.f, 0.f},
        (Vec3){1.f, 1.f, 1.f},
    };
    union Shape s;
    s.box = box;
    const Vec3 v_box = {0.5f, 1.f, 0.25f};
    Ray r = {0};

    const Vec3 normal = get_normal(v_box, &r, s, ST_BOX);
    TEST_ASSERT_EQUAL_FLOAT(normal.y, 1.f);
}

void test_normal_sphere(void) {
    const struct Sphere sphere = {
        (Vec3){0.f, 0.f, 0.f},
        5.f,
    };
    union Shape s;
    s.sphere = sphere;
    const Vec3 v_box = {5.f, 0.f, 0.f};
    Ray r = {0};

    const Vec3 normal = get_normal(v_box, &r, s, ST_SPHERE);
    TEST_ASSERT_EQUAL_FLOAT(normal.x, 1.f);
}

void test_scene_load_materials(void) {
    struct Scene scene = load_scene_file(TEST_DIR "/scene_valid.txt");

    TEST_ASSERT_EQUAL_size_t(5, scene.n);
    TEST_ASSERT_NOT_NULL(scene.materials);

    TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0x11 / 255.0f, scene.materials[0].reflection.x);
    TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0x22 / 255.0f, scene.materials[1].reflection.y);
    TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0x33 / 255.0f, scene.materials[2].reflection.z);
    TEST_ASSERT_FLOAT_WITHIN(1e-4f, 1.0f, scene.materials[0].emittance.x);

    free_scene(&scene);
}
