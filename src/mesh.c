#include "mesh.h"
#include <glad/glad.h>

Mesh mesh_create(float *vertices, int count) {
  Mesh mesh;
  // count is number of floats in `vertices`
  mesh.vertexCount = count / 8;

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

  // glEnableVertexAttribArray(0);
  // position
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // color
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  // texcoord
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
                        (void *)(6 * sizeof(float)));
  glEnableVertexAttribArray(2);
  return mesh;
}

void mesh_draw(Mesh *mesh) {
  glBindVertexArray(mesh->VAO);
  glDrawArrays(GL_TRIANGLE_FAN, 0, mesh->vertexCount);
}
