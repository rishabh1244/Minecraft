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

#define HEIGHT 500.0f
#define WIDTH 500.0f

int main() {

  float rotate = 0.01f;
  float lastTime = 0.0f;

  char *vertexSrc = loadShaderSource("./shaders/vertex.glsl");
  char *fragmentSrc = loadShaderSource("./shaders/fragment.glsl");
  float vertices[] = {// FRONT (+Z)
                      -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 0.5f, -0.5f, 0.5f, 1.0f,
                      0.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f,

                      0.5f, 0.5f, 0.5f, 1.0f, 1.0f, -0.5f, 0.5f, 0.5f, 0.0f,
                      1.0f, -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,

                      // BACK (-Z)
                      -0.5f, -0.5f, -0.5f, 1.0f, 0.0f, -0.5f, 0.5f, -0.5f, 1.0f,
                      1.0f, 0.5f, 0.5f, -0.5f, 0.0f, 1.0f,

                      0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.5f, -0.5f, -0.5f, 0.0f,
                      0.0f, -0.5f, -0.5f, -0.5f, 1.0f, 0.0f,

                      // LEFT (-X)
                      -0.5f, 0.5f, 0.5f, 1.0f, 1.0f, -0.5f, 0.5f, -0.5f, 0.0f,
                      1.0f, -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,

                      -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -0.5f, -0.5f, 0.5f, 1.0f,
                      0.0f, -0.5f, 0.5f, 0.5f, 1.0f, 1.0f,

                      // RIGHT (+X)
                      0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.5f, -0.5f, -0.5f, 1.0f,
                      0.0f, 0.5f, 0.5f, -0.5f, 1.0f, 1.0f,

                      0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.5f, 0.5f, 0.5f, 0.0f,
                      1.0f, 0.5f, -0.5f, 0.5f, 0.0f, 0.0f,

                      // TOP (+Y)
                      -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, -0.5f, 0.5f, 0.5f, 0.0f,
                      0.0f, 0.5f, 0.5f, 0.5f, 1.0f, 0.0f,

                      0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.5f, 0.5f, -0.5f, 1.0f,
                      1.0f, -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,

                      // BOTTOM (-Y)
                      -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.5f, -0.5f, 0.5f, 0.0f,
                      0.0f, -0.5f, -0.5f, 0.5f, 1.0f, 0.0f,

                      0.5f, -0.5f, 0.5f, 0.0f, 0.0f, -0.5f, -0.5f, -0.5f, 1.0f,
                      1.0f, 0.5f, -0.5f, -0.5f, 0.0f, 1.0f};
  GLFWwindow *window = init_glfw_window(HEIGHT, WIDTH, "My Window");
  Mesh square =
      mesh_create(vertices, (int)(sizeof(vertices) / sizeof(vertices[0])));
  Shader shader = create_shader(vertexSrc, fragmentSrc);

  unsigned int texture = load_texture("./asset/dia.jpg");

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  shader_use(&shader);
  // bind sampler to texture unit 0
  glUniform1i(glGetUniformLocation(shader.id, "ourTexture"), 0);
  // identity transform so geometry is visible
  float posZ = 0.0f;
  float posX = 0.0f;
  float posY = 0.0f;

  mat4 model = mat4_identity();
  mat4 view = mat4_identity();
  mat4 proj = mat4_identity();

  float x = 4.0f;
  mat4_translate(&view, init_vec3(0.0f, 0.0f, -5.0f));

  mat4_perspective(&proj, 3.1415926f / x, WIDTH / HEIGHT, 0.1f, 100.0f);
  glUniformMatrix4fv(glGetUniformLocation(shader.id, "view"), 1, GL_FALSE,
                     view.m);

  glUniformMatrix4fv(glGetUniformLocation(shader.id, "proj"), 1, GL_FALSE,
                     proj.m);

  while (!glfwWindowShouldClose(window)) {
    // rotation

    glUniformMatrix4fv(glGetUniformLocation(shader.id, "model"), 1, GL_FALSE,
                       model.m);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
      posZ -= 0.05f; // forward
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
      posZ += 0.05f; // backward
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
      posX -= 0.05f; // forward
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
      posX += 0.05f; // backward
    } 
   if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
      posY -= 0.05f; // forward
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
      posY += 0.05f; // backward
    }

    model = mat4_identity();

    mat4_translate(&model, init_vec3(posX, posY, posZ));
    /// rotation

    glClearColor(0.2f, 0.5f, 0.5f, 1);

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
