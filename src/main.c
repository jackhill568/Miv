#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include "shader.h"
#include "helpers.h"
#include "window.h"
#include "fileHandler.h"
#include <linmath.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define M_PI 3.14

float lastX = 400, lastY = 300;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

char *FILE_NAME;

GLuint tex;
int x,y;

#define MAX_STEP 500


void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    if (window) {
    }
}

void updatePos(GLuint tex, int sx, int sy) {
	GLFWwindow *window = get_window();
	int width, height;
	glfwGetWindowSize(window, &width, &height);

	unsigned char *data = read_pbm_section(sx, sy);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0, GL_RED, GL_UNSIGNED_BYTE, data);
	free(data);
}

void processInput(GLFWwindow* window) {

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		if (y >=MAX_STEP) y-=MAX_STEP;
		updatePos(tex, x, y);
		printf("x,y: %d,%d\n", x,y);
    } 
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		if (x>=MAX_STEP) x-=MAX_STEP;
		updatePos(tex, x, y);
		printf("x,y: %d,%d\n", x,y);
    } 
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		if (x<80000-MAX_STEP) x+=MAX_STEP;
		updatePos(tex, x, y);
		printf("x,y: %d,%d\n", x,y);
    }
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		if (y< 80000 - MAX_STEP) y+=MAX_STEP;
		updatePos(tex, x, y);
		printf("x,y: %d,%d\n", x,y);
    } 
    
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
        return;
    }
    (void)window;
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    // camera_process_mouse(xoffset, yoffset, true);
}


int main() {
	
	FILE_NAME = "mandlebrot.pbm";
	init_file(FILE_NAME);

	GLFWwindow *window = get_window();

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialize GLAD");
        return -1;
    }

    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glViewport(0, 0, 800, 600);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    Shader shader =
        createShader("shaders/vertex.glsl", "shaders/fragment.glsl");
    shaderUse(shader);

    glEnable(GL_DEPTH_TEST);

	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); 
	
	x =100;
	y = 100;
	updatePos(tex, x, y);
	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	
	int win_width, win_height;
	glfwGetWindowSize(window, &win_width, &win_height);
	glUniform2f(0, (float)win_width, (float)win_height);
	
	while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        glClearColor(0.85f, 0.85f, 0.8f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaderUse(shader);

		glBindVertexArray(vao);
		glBindTextureUnit(0, tex);
		glUniform1i(1, 0);
		glDrawArrays(GL_TRIANGLES, 0, 3);
		
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
	close_file();
    glfwTerminate();
    return 0;
}
