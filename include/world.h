#ifndef WORLD_H 
#define WORLD_H
#include "mat4.h"
#include "mesh.h"  
extern float vertices[] ;

struct world{
   vec3 *blocks_pos; 
};
void generate_world(float camX, float camY); 
void block_init(float HEIGHT, float WIDTH);
void world_render(mat4 *view, float postX ,float posZ);
void perlin_init(); 
#endif
