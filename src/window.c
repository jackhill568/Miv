#include "window.h"
#include <GLFW/glfw3.h>
#include <stdio.h>

GLFWwindow *window = NULL;

int init_window(){

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    window = glfwCreateWindow(800, 600, "cheese", NULL, NULL);
    if (window == NULL) {
        printf("Failed to create GLFW window");
        glfwTerminate();
		return -1;
    }
    glfwMakeContextCurrent(window);
	return 0;
}

GLFWwindow *get_window() {
	if (window == NULL) {
		init_window();
	}
	return window;
}

