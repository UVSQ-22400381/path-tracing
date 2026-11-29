#ifndef MONTECARLO_H
#define MONTECARLO_H

#include "vec3.h"
#include "ray.h"




float estimate(int sample, Vec3 normal,float (*evaluate)(Vec3 direction));









#endif