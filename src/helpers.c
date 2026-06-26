#include "helpers.h"
#include <stdio.h>
#include <stdlib.h>

void mat4x4_translate_vec3(mat4x4 M, vec3 v) {
    mat4x4_translate(M, v[0], v[1], v[2]);
}
void vec2_set(float* M, float* T) {
    M[0] = T[0];
    M[1] = T[1];
}
void vec3_set(float* M, float* T) {
    M[0] = T[0];
    M[1] = T[1];
    M[2] = T[2];
}

int *read_pbm_section(const char *filename,int sx, int sy, int ex, int ey) {
	

  FILE *f = fopen(filename, "r");
  if (!f) {
	printf("ERROR READING FILE between: %d,%d -> %d,%d\n", sx, sy, ex, ey);
    return NULL;
  }

  while (fgetc(f) != '\n');
  int image_width, image_height;
  fscanf(f, "%d %d", &image_width, &image_height);
  while (fgetc(f) != '\n');

  int offset = ftell(f);
  int size = (ex - sx) * (ey - sy); // account for whitespaces in the file
  int *buffer = malloc( size + 1); // dont want the whitespaces
  if (!buffer) {
    fclose(f);
	printf("Malloc ERROR READING FILE between: %d,%d -> %d,%d\n", sx, sy, ex, ey);
    return NULL;
  }
  char c = fgetc(f);
  if (c == ' ') {
	  fgetc(f);
  }


  int sec_h = ey - sy;
  int sec_w = ex - sx;
  int buffptr = 0;
  for (int row = 0; row < sec_h; row++) {
      fseek(f, offset + ((sy + row) * image_width + sx) * 2, SEEK_SET);
      for (int col = 0; col < sec_w; col++) {
          char c = fgetc(f);
          fgetc(f);  
          buffer[buffptr++] = (c == '1') ? 255 : 0;
      }
  }
  fclose(f);
  return buffer;
}

