#include <glad/gl.h>
#include <GLFW/glfw3.h>

int main() {
    glfwInit();
    
    GLFWwindow* window = glfwCreateWindow(800, 600, "Prism", NULL, NULL);
    glfwMakeContextCurrent(window);

    if (!gladLoadGL(glfwGetProcAddress)) {
        return -1;
    }

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
}