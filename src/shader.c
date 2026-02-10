#include "shader.h"
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>

#include "mat4.h"
char *loadShaderSource(const char *filepath) {
  FILE *file = fopen(filepath, "rb");
  if (!file) {
    fprintf(stderr, "Failed to open shader file: %s\n", filepath);
    return NULL;
  }

  // Go to end of file
  fseek(file, 0, SEEK_END);
  long length = ftell(file);
  rewind(file);

  // Allocate buffer (+1 for null terminator)
  char *buffer = (char *)malloc(length + 1);
  if (!buffer) {
    fclose(file);
    return NULL;
  }

  // Read file
  fread(buffer, 1, length, file);
  buffer[length] = '\0';

  fclose(file);
  return buffer;
}

// compiles both fragment and vertex shader
static unsigned int compile_shader(unsigned int type, const char *src) {
  unsigned int s = glCreateShader(type);
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  return s;
}

Shader create_shader(const char *vertexShader, const char *fragmentShader) {
  unsigned int vs = compile_shader(GL_VERTEX_SHADER, vertexShader);
  unsigned int fs = compile_shader(GL_FRAGMENT_SHADER, fragmentShader);

  Shader shader;
  shader.id = glCreateProgram();

  // rotate the vertexes
  // attaching both vertex and fragment shader in the shader object's id
  glAttachShader(shader.id, vs);
  glAttachShader(shader.id, fs);

  glLinkProgram(shader.id);

  glDeleteShader(vs);
  glDeleteShader(fs);

  return shader;
}

void shader_use(Shader *shader) {
  // using the same shader object to render it on screen
  // run this in the window close loop
  glUseProgram(shader->id);
}
