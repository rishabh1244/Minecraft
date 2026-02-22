#include "mat4.h"
#include <math.h>

mat4 mat4_identity(void) {
    mat4 r = {0};
    r.m[0]  = 1.0f;
    r.m[5]  = 1.0f;
    r.m[10] = 1.0f;
    r.m[15] = 1.0f;
    return r;
}
mat4* mat4_translate(mat4* r, vec3 t) {
    r->m[12] += t.x;
    r->m[13] += t.y;
    r->m[14] += t.z;
    return r;
}
mat4* mat4_scale(mat4* r, vec3 s) {
    r->m[0]  *= s.x;
    r->m[5]  *= s.y;
    r->m[10] *= s.z;
    return r;
}
mat4* mat4_rotate_y(mat4* r, float a)
{
    float c = cosf(a);
    float s = sinf(a);

    float m0 = r->m[0];
    float m4 = r->m[4];
    float m8 = r->m[8];

    float m2 = r->m[2];
    float m6 = r->m[6];
    float m10 = r->m[10];

    r->m[0]  =  m0 * c + m2 * s;
    r->m[4]  =  m4 * c + m6 * s;
    r->m[8]  =  m8 * c + m10 * s;

    r->m[2]  = -m0 * s + m2 * c;
    r->m[6]  = -m4 * s + m6 * c;
    r->m[10] = -m8 * s + m10 * c;

    return r;
}



mat4 lookAt(float eyeX, float eyeY, float eyeZ,
            float centerX, float centerY, float centerZ,
            float upX, float upY, float upZ)
{
    // Forward vector
    float fx = centerX - eyeX;
    float fy = centerY - eyeY;
    float fz = centerZ - eyeZ;

    float fl = sqrtf(fx*fx + fy*fy + fz*fz);
    fx /= fl; fy /= fl; fz /= fl;

    // Right = forward × up
    float rx = fy*upZ - fz*upY;
    float ry = fz*upX - fx*upZ;
    float rz = fx*upY - fy*upX;

    float rl = sqrtf(rx*rx + ry*ry + rz*rz);
    rx /= rl; ry /= rl; rz /= rl;

    // Recalculate up
    float ux = ry*fz - rz*fy;
    float uy = rz*fx - rx*fz;
    float uz = rx*fy - ry*fx;

    mat4 view = mat4_identity();

    view.m[0] = rx;
    view.m[1] = ux;
    view.m[2] = -fx;

    view.m[4] = ry;
    view.m[5] = uy;
    view.m[6] = -fy;

    view.m[8]  = rz;
    view.m[9]  = uz;
    view.m[10] = -fz;

    view.m[12] = -(rx*eyeX + ry*eyeY + rz*eyeZ);
    view.m[13] = -(ux*eyeX + uy*eyeY + uz*eyeZ);
    view.m[14] =  (fx*eyeX + fy*eyeY + fz*eyeZ);

    return view;
}

mat4* mat4_rotate_x(mat4* r, float a)
{
    float c = cosf(a);
    float s = sinf(a);

    float m1 = r->m[1];
    float m5 = r->m[5];
    float m9 = r->m[9];

    float m2 = r->m[2];
    float m6 = r->m[6];
    float m10 = r->m[10];

    r->m[1]  = m1 * c + m2 * -s;
    r->m[5]  = m5 * c + m6 * -s;
    r->m[9]  = m9 * c + m10 * -s;

    r->m[2]  = m1 * s + m2 * c;
    r->m[6]  = m5 * s + m6 * c;
    r->m[10] = m9 * s + m10 * c;

    return r;
}
mat4* mat4_rotate_z(mat4* r, float a) {
    float c = cosf(a);
    float s = sinf(a);

    float m0 = r->m[0];
    float m4 = r->m[4];
    float m1 = r->m[1];
    float m5 = r->m[5];

    r->m[0] =  m0 * c + m4 * s;
    r->m[4] = -m0 * s + m4 * c;
    r->m[1] =  m1 * c + m5 * s;
    r->m[5] = -m1 * s + m5 * c;

    return r;
}
mat4* mat4_mul(mat4* r, const mat4* a, const mat4* b) {
    mat4 tmp = {0};

    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            tmp.m[col * 4 + row] =
                a->m[0 * 4 + row] * b->m[col * 4 + 0] +
                a->m[1 * 4 + row] * b->m[col * 4 + 1] +
                a->m[2 * 4 + row] * b->m[col * 4 + 2] +
                a->m[3 * 4 + row] * b->m[col * 4 + 3];
        }
    }

    *r = tmp;
    return r;
}

mat4* mat4_perspective(
    mat4* r,
    float fov,
    float aspect,
    float near,
    float far
) {
    float f = 1.0f / tanf(fov * 0.5f);

    *r = (mat4){0};

    r->m[0]  = f / aspect;
    r->m[5]  = f;
    r->m[10] = (far + near) / (near - far);
    r->m[11] = -1.0f;
    r->m[14] = (2.0f * far * near) / (near - far);

    return r;
}

