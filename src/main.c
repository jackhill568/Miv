#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include "shader.h"
#include "helpers.h"
#include <linmath.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define M_PI 3.14

float lastX = 400, lastY = 300;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

GLuint tex;
int x,y;


void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    if (window) {
    }
}

void updatePos(GLuint tex, int sx, int sy, int ex, int ey) {
	unsigned char *data = (unsigned char *)read_pbm_section("mandlebrot.pbm", sx, sy, ex, ey);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, 800, 800, 0, GL_RED, GL_UNSIGNED_BYTE, data);
	free(data);
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		y-=100;
		updatePos(tex, x, y, x + 800, y + 800);
    } 
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		x-=100;
		updatePos(tex, x, y, x + 800, y + 800);
    } 
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		x+=100;
		updatePos(tex, x, y, x + 800, y + 800);
    } 
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		y+=100;
		updatePos(tex, x, y, x + 800, y + 800);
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
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "cheese", NULL, NULL);
    if (window == NULL) {
        printf("Failed to create GLFW window");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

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
	
	x =0;
	y = 0;

	updatePos(tex, x, y, x + 800, y + 800);
	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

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
    glfwTerminate();
    return 0;
}
