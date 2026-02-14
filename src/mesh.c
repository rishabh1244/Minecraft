#include "mesh.h"
#include <glad/glad.h>

Mesh mesh_create(float *vertices, int count) {
  Mesh mesh;
  // count is number of floats in `vertices`
  mesh.vertexCount = count / 5;

  glGenVertexArrays(1, &mesh.VAO);
  glGenBuffers(1, &mesh.VBO);

  glBindVertexArray(mesh.VAO);
  glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(float) * count, vertices,
               GL_STATIC_DRAW);

  // glVertexAttribPointer(
  // 0, 3, GL_FLOAT, GL_FALSE,
  // 3 * sizeof(float),
  // (void*)0
  // );
  // position (location = 0)
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // texture coords (location = 1)
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
  return mesh;
}

void mesh_draw(Mesh *mesh) {
    glEnable(GL_DEPTH_TEST);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glBindVertexArray(mesh->VAO);
  glDrawArrays(GL_TRIANGLES, 0, mesh->vertexCount);
}
