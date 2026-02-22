#ifndef MAT4_H
#define MAT4_H

#include "vec3.h"
    
typedef struct {
    float m[16];
}mat4;


/* creation */


mat4 mat4_identity(void);
mat4* mat4_translate(mat4* r, vec3 t);
mat4* mat4_scale(mat4* r, vec3 s);
mat4* mat4_rotate_x(mat4* r, float a);
mat4* mat4_rotate_y(mat4* r, float a);
mat4* mat4_rotate_z(mat4* r, float a);
    mat4* mat4_perspective(
    mat4* r,
    float fov,
    float aspect,
    float near,
    float far
);
mat4 lookAt(float eyeX, float eyeY, float eyeZ,
            float centerX, float centerY, float centerZ,
            float upX, float upY, float upZ);
/* operations */
mat4* mat4_mul(mat4* r, const mat4* a, const mat4* b);

#endif
