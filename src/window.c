#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "input.h"

void load_glad(GLFWwindow *window, int height, int width) {
  glfwMakeContextCurrent(window);
  gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
  glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  glViewport(0, 0, height, width);
}
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}
GLFWwindow *init_glfw_window(int x, int y, char *title) {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window = glfwCreateWindow(x, y, title, NULL, NULL);

  load_glad(window, x, y);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  return window;
}
