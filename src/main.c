#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>

#include "input.h"
#include "mesh.h"
#include "shader.h"
#include "texture.h"
#include "window.h"
#include "mat4.h"
#define HEIGHT 500
#define WIDTH 500
int main() {
  char *vertexSrc = loadShaderSource("./shaders/vertex.glsl");
  char *fragmentSrc = loadShaderSource("./shaders/fragment.glsl");

  float vertices[] = {
      0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // top right
      0.5f,  -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, // bottom right
      -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom left
      -0.5f, 0.5f,  0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f  // top left
  };
  GLFWwindow *window = init_glfw_window(HEIGHT, WIDTH, "My Window");
  Mesh square = mesh_create(vertices, (int)(sizeof(vertices) / sizeof(vertices[0])));
  Shader shader = create_shader(vertexSrc, fragmentSrc);

  unsigned int texture = load_texture("./asset/block1.png");

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  shader_use(&shader);
  // bind sampler to texture unit 0
  glUniform1i(glGetUniformLocation(shader.id, "ourTexture"), 0);
  // identity transform so geometry is visible
  float transform[16] = {
      1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
      0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f,
  };

  mat4 trans = mat4_identity();
  mat4_rotate_z(&trans, 3.1415926f );

  glUseProgram(shader.id);

  glUniformMatrix4fv(glGetUniformLocation(shader.id, "transform"), 1, GL_FALSE,
                     trans.m);

  // 1,GL_FALSE, transform);

  while (!glfwWindowShouldClose(window)) {
    glClearColor(0.2f, 0.3f, 0.3f, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    shader_use(&shader);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    mesh_draw(&square);

    processInput(window);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
}
