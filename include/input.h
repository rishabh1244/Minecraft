#ifndef INPUT_H
#define INPUT_H

#include <GLFW/glfw3.h>
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void processInput(GLFWwindow *window);
void controls(GLFWwindow *window, float *yaw, float *pitch,
              float *posX, float *posY, float *posZ);
#endif

