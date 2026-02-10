#ifndef MESH_H
#define MESH_H 

typedef struct {
    unsigned int VAO ;
    unsigned int VBO;

    int vertexCount;

}Mesh;


Mesh mesh_create(float * vertices , int count );
void mesh_draw(Mesh * mesh);

#endif
