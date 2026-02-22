#define GLFW_INCLUDE_NONE
#include "input.h"
#include "mat4.h"
#include "mesh.h"
#include "shader.h"
#include "texture.h"
#include "window.h"
#include "world.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define HEIGHT 500.0f
#define WIDTH 500.0f

int main() {
  float cameraX = 0.0f;
  float cameraY = 0.0f;
  float cameraZ = 3.0f;

  GLFWwindow *window = init_glfw_window(HEIGHT, WIDTH, "Minecraft !");
  float posZ = 15.0f;
  float posX = 0.0f;
  float posY = 16.0f;

  const float radius = 10.0f;
  glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
  glActiveTexture(GL_TEXTURE0);
  glEnable(GL_DEPTH_TEST);
  glEnable(GL_CULL_FACE);
  glCullFace(GL_BACK);
  block_init(HEIGHT, WIDTH);
  float yaw = -3.1415926f / 2.0f;;
  float pitch = 0.0f;
  perlin_init();
  generate_world(posX , posY);
  while (!glfwWindowShouldClose(window)) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    processInput(window);
    controls(window, &yaw, &pitch, &posX, &posY, &posZ);
    vec3 front;

    front.x = cosf(pitch) * cosf(yaw);
    front.y = sinf(pitch);
    front.z = cosf(pitch) * sinf(yaw);

    float len =
        sqrtf(front.x * front.x + front.y * front.y + front.z * front.z);
    front.x /= len;
    front.y /= len;
    front.z /= len;

    mat4 view = lookAt(posX, posY, posZ, posX + front.x, posY + front.y,
                       posZ + front.z, 0.0f, 1.0f, 0.0f);
    world_render(&view, posX , posZ);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
}
