#include "Engine/Window.h"
#include "Renderer/Material.h"
#include "Renderer/Mesh.h"
#include "utils/images/stb_image.h"
#include <iostream>

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK,GL_LINE);
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
}

int main() {
    Window windowObj(800, 600, "My Game");
    GLFWwindow* window = windowObj.getWindow();


    float vertices1[] = {
        // positions     // colors         // texture coords
        -0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // top right
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, // bottom right
        -1.0f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom left
        -1.0f, 0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f // top left
    };

    float vertices2[] = {
        // positions     // colors         // texture coords
        1.0, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // top right
        1.0f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, // bottom right
        0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom left
        0.5f, 0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f // top left
    };


    unsigned int indices1[] = { // note that we start from 0!
        0, 1, 2,
        0, 2, 3
    };


    Shader matShader("assets/shaders/shader.vs", "assets/shaders/shader.fs");

    Material mat1(matShader, "assets/images/container.jpg", false);
    Material mat2(matShader, "assets/images/awesomeface.png", true);

    Mesh square1(vertices1, sizeof(vertices1)/sizeof(float), indices1, sizeof(indices1)/sizeof(unsigned int), mat1);
    Mesh square2(vertices2, sizeof(vertices2)/sizeof(float), indices1, sizeof(indices1)/sizeof(unsigned int), mat2);



    
    
    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Uses Program
        square1.render();
        square2.render();




        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    return 0;
}