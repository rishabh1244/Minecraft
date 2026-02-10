#ifndef SHADER_H
#define SHADER_H

typedef struct{
    unsigned int id ;
}Shader;

char* loadShaderSource(const char* filepath);
Shader create_shader(const char * vertexShader, const char* fragmentShader);
void shader_use(Shader * shader);

#endif

