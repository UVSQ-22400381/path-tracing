#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include"montecarlo.h"


float estimate(int sample, Vec3 normal,
               float (*evaluate)(Vec3 direction)) {

    float approx = 0.0f;
    float pdf = 2.0f * (float)M_PI;

    for (int i = 0; i < sample; i++) {
        Vec3 direction = rand_uniform_hemi(normal);
        float F = evaluate(direction);
        approx += F ;
    }

    return pdf * approx / sample;
}

