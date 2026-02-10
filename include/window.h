#ifndef RENDERER_H
#define RENDERER_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>


typedef struct {
     int window_height ;
     int window_width ;
     
}window_;

void load_glad(GLFWwindow *window, int height, int width );
GLFWwindow *init_glfw_window(int x, int y, char *title) ;

#endif 
