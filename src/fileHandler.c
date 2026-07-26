#include "fileHandler.h"
#include <stdio.h>

FILE *file;
char *filename;

void init_file(char *fn) {
	filename = fn;
}

FILE *get_file(){
	if (file == NULL) {
		file = fopen(filename, "r");
	}
	return file;
}

void close_file() {
	fclose(file);
	file = NULL;
}


