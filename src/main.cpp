#include "Engine/Window.h"
#include "Renderer/Shader.h"
#include "Renderer/Texture.h"
#include "Renderer/Material.h"
#include "Renderer/Mesh.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

int main() {
    Window windowObj(800, 600, "My Game");
    GLFWwindow* window = windowObj.getWindow();
    if (!window) return -1;

    float vertices1[] = {
        // Cords            // Color         // Texture Cords
        0.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        0.0f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
       -1.0f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
       -1.0f,  0.5f, 0.0f,  1.0f, 1.0f, 0.0f,  0.0f, 1.0f
    };

    float vertices2[] = {
        // Cords            // Color         // Texture Cords
        1.0f,  0.5f, 0.0f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,
        1.0f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
        0.0f, -0.5f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
        0.0f,  0.5f, 0.0f,  1.0f, 1.0f, 0.0f,  0.0f, 1.0f
    };

    unsigned int indices[] = { 0, 1, 2,  0, 2, 3 };

    Shader shader("assets/shaders/shader.vs", "assets/shaders/shader.fs");
    Texture texture1("assets/images/container.jpg", false);
    Texture texture2("assets/images/awesomeface.png", true);
    Material material1(&shader, &texture1);
    Material material2(&shader, &texture2);
    Mesh mesh1(vertices1, 32, indices, 6);
    Mesh mesh2(vertices2, 32, indices, 6);




    while (!glfwWindowShouldClose(window)) {
        processInput(window);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        float time = (float)glfwGetTime();

        // First object
        glm::mat4 transform1 = glm::mat4(1.0f);

        transform1 = glm::rotate(
            transform1,
            time,
            glm::vec3(0.0f, 0.0f, 1.0f)
        );

        material1.bind();


        shader.setMat4("transform", transform1);
        mesh1.draw();


        // Second object
        glm::mat4 transform2 = glm::mat4(1.0f);

        transform2 = glm::scale(
            transform2,
            glm::vec3(1.0f, 1.0f, 1.0f) * glm::abs(glm::sin(time))
        );

        material2.bind();
        shader.setMat4("transform", transform2);
        mesh2.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}