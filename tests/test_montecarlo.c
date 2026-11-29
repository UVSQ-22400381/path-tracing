#include"unity.h"
#include"montecarlo.h"
#include <math.h>

// Test de la fonction constante F(direction) = 1
float evaluate_constant(Vec3 direction) {
    (void)direction;
    return 1.0f;
}

// Test de la fonction F(direction) = direction.z
float evaluate_z(Vec3 direction) {
    return direction.z;
}

void test_estimate_constant(void) {
    Vec3 normal = {0.0f, 0.0f, 1.0f};

    float result = estimate(100000, normal, evaluate_constant);

    TEST_ASSERT_FLOAT_WITHIN(
        0.001f,
        2.0f * (float)M_PI,
        result
    );
}

void test_estimate_cosine(void) {
    Vec3 normal = {0.0f, 0.0f, 1.0f};

    float result = estimate(100000, normal, evaluate_z);

    TEST_ASSERT_FLOAT_WITHIN(
        0.03f,
        (float)M_PI,
        result
    );
}

void test_random_direction_is_normalized(void) {
    Vec3 normal = {0.0f, 0.0f, 1.0f};

    for (int i = 0; i < 1000; i++) {
        Vec3 direction = rand_uniform_hemi(normal);

        float norm_squared = vec3_dot(direction, direction);

        TEST_ASSERT_FLOAT_WITHIN(
            0.0001f,
            1.0f,
            norm_squared
        );
    }
}