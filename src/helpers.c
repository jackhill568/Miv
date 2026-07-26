#include "helpers.h"
#include "fileHandler.h"
#include <GLFW/glfw3.h>
#include <window.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_ZOOM 100

int zoom = 2;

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

unsigned char *read_pbm_section(int start_x, int start_y) {
	
  int sec_w, sec_h;	
  glfwGetWindowSize(get_window(), &sec_w, &sec_h);

  FILE *f = get_file();
  if (!f) {
	printf("ERROR READING FILE between: %d,%d -> %d,%d\n", start_x, start_y, start_x + sec_w, start_y + sec_h);
    return NULL;
  }

  fseek(f, 0, 0);

  while (fgetc(f) != '\n');
  int image_width, image_height;
  fscanf(f, "%d %d", &image_width, &image_height);
  while (fgetc(f) != '\n');
  int offset = ftell(f);

  unsigned char *buffer = (unsigned char *)malloc( (sec_h * sec_w) * sizeof(unsigned char));

  if (!buffer) {
	printf("Malloc ERROR READING FILE between: %d,%d -> %d,%d\n", start_x, start_y, start_x + sec_w, start_y + sec_h);
    return NULL;
  }

  int buffptr = 0;
  for (int row = 0; row < sec_h; row++) {
      fseek(f, offset + ((start_y + row) * image_width + start_x) * 2, SEEK_SET);
      for (int col = 0; col < sec_w; col++) {
          char c = fgetc(f);
		  if (col < 20 && row < 2) printf("%c ", c);
          fgetc(f);   
          buffer[buffptr++] = (c == '1') ? 255 : 0;
		  // fseek(f, (zoom - 1) * 2, SEEK_CUR);
      }
  }
  return buffer;
}

