#include "unity.h"
#include "material.h"

void test_material_create(void) {
    Vec3 emittance = {1.0f, 0.5f, 0.2f};
    Vec3 reflection = {0.8f, 0.4f, 0.1f};

    Material material = material_create(emittance, reflection);

    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.0f, material.emittance.x);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.5f, material.emittance.y);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.2f, material.emittance.z);

    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.8f, material.reflection.x);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.4f, material.reflection.y);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.1f, material.reflection.z);
}
