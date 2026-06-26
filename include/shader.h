#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

typedef struct {
    unsigned int id;

} Shader;

Shader createShader(const char* vertexPath, const char* fragmentPath);

void shaderUse(Shader shader);

#endif
