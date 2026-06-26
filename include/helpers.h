#ifndef HELPERS_H
#define HELPERS_H

#include <linmath.h>

typedef struct {
    vec3 position;
    vec3 normal;
    vec2 TexCoords;
} Vertex;

void mat4x4_translate_vec3(mat4x4 M, vec3 v);

void vec2_set(float* M, float* T);
void vec3_set(float* M, float* T);

int *read_pbm_section(const char *filename,int sx, int sy, int ex, int ey);
#endif
