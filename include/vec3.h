#ifndef VEC3_H
#define VEC3_H

typedef struct  { 
    float x , y ,z;
}vec3;

static inline vec3 init_vec3(float x ,float y, float z){
    return (vec3){x,y,z};
}

#endif 

