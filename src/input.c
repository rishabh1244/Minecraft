#include "input.h"
#include "mat4.h"
#include "math.h"
#include <GLFW/glfw3.h>

#define SPEED 0.08f 
void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}
void controls(GLFWwindow *window, float *yaw, float *pitch, float *posX,
              float *posY, float *posZ) {
  vec3 front;

  front.x = cosf(*pitch) * cosf(*yaw);
  front.y = sinf(*pitch);
  front.z = cosf(*pitch) * sinf(*yaw);

  float len = sqrtf(front.x * front.x + front.y * front.y + front.z * front.z);
  front.x /= len;
  front.y /= len;
  front.z /= len;

  vec3 up = {0, 1, 0};

  vec3 right;
  right.x = front.y * up.z - front.z * up.y;
  right.y = front.z * up.x - front.x * up.z;
  right.z = front.x * up.y - front.y * up.x;

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    *posX += front.x * SPEED;
    *posY += front.y * SPEED;
    *posZ += front.z * SPEED;
  }

  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    *posX -= front.x * SPEED;
    *posY -= front.y * SPEED;
    *posZ -= front.z * SPEED;
  }

  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    *posX += right.x * SPEED;
    *posY += right.y * SPEED;
    *posZ += right.z * SPEED;
  }

  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    *posX -= right.x * SPEED;
    *posY -= right.y * SPEED;
    *posZ -= right.z * SPEED;
  }
  if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
    *yaw += SPEED / 5;
  }
  if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
    *yaw -= SPEED / 5;
  }

  if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
    *pitch += SPEED / 5;
  }
  if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
    *pitch -= SPEED / 5;
  }


}
