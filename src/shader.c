
#include "shader.h"
#include <stdio.h>
#include <stdlib.h>

char* readShaderFile(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Could not open file %s\n", filename);
        return "";
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    char* buffer = malloc(size + 1);
    fread(buffer, 1, size, file);
    buffer[size] = '\0';
    fclose(file);
    return buffer;
}

void checkShaderCompile(unsigned int shader, const char* name) {
    int success;
    char infolog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infolog);
        printf("ERROR::SHADER::%s::COMPILATION_FAILED\n", name);
        printf("	---> %s \n", infolog);
    }
}

void checkProgramLink(unsigned int program) {
    int success;
    char infolog[512];

    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(program, 512, NULL, infolog);
        printf("ERROR::SHADER:LINKING_FAILED\n");
        printf("%s \n", infolog);
    }
}

Shader createShader(const char* vertexPath, const char* fragmentPath) {
    const char* vertexShaderSource = readShaderFile(vertexPath);
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    free((void*)vertexShaderSource);

    checkShaderCompile(vertexShader, "VERTEX");

    const char* fragmentShaderSource = readShaderFile(fragmentPath);
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    free((void*)fragmentShaderSource);

    checkShaderCompile(fragmentShader, "FRAGMENT");

    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    checkShaderCompile(shaderProgram, "SHADER");

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return (Shader){shaderProgram};
}

void shaderUse(Shader shader) { glUseProgram(shader.id); }
