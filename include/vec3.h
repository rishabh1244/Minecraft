#ifndef VEC3_H
#define VEC3_H

#include <math.h>

typedef struct  { 
    float x , y ,z;
}vec3;

vec3 init_vec3(float x ,float y, float z);

vec3 vec3_sub(vec3 a, vec3 b);

vec3 vec3_normalize(vec3 v);
vec3 vec3_crossProduct(vec3 v1, vec3 v2);
float vec3_dot(vec3 a, vec3 b);
#endif 

