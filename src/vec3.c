#include "vec3.h"

vec3 init_vec3(float x, float y, float z) { return (vec3){x, y, z}; }

vec3 vec3_sub(vec3 a, vec3 b) {
  return (vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

vec3 vec3_normalize(vec3 v) {
  float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);

  if (length == 0.0f) {
    // Avoid division by zero
    return (vec3){0.0f, 0.0f, 0.0f};
  }

  float invLen = 1.0f / length;

  return (vec3){v.x * invLen, v.y * invLen, v.z * invLen};
}
vec3 vec3_crossProduct(vec3 a, vec3 b) {
  return (vec3){a.y * b.z - a.z * b.y, -(a.x * b.z - a.z * b.x),
                a.x * b.y - b.x * a.y};
}
float vec3_dot(vec3 a, vec3 b)
{
    return a.x * b.x +
           a.y * b.y +
           a.z * b.z;
}
