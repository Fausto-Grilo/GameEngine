#include "Engine/Window.h"
#include "Renderer/Shader.h"
#include "Renderer/Texture.h"
#include "Renderer/Material.h"
#include "Renderer/Mesh.h"
#include "Engine/Scene.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/Components/Renderer/MeshRenderer.h"
#include "OOP/Components/Light/Light.h"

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
    if (!glfwInit()) return -1;
    Window& windowObj = Window::getInstance();
    windowObj.create(800, 600, "My Game");

    GLFWwindow* window = windowObj.getNativeWindow();
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        glfwTerminate();
        return -1;
    }

    // Enable Depth
    glEnable(GL_DEPTH_TEST);


    float vertices[] = {
        // Coordinates       // Normals           // Texture Coords

        // Front face (Z+)
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,

        // Back face (Z-)
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,

        // Left face (X-)
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,

        // Right face (X+)
        0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
        0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,

        // Top face (Y+)
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f,
        0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
        0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,

        // Bottom face (Y-)
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
        0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f
    };

    unsigned int indices[] = {
        // Front
        0,  1,  2,    0,  2,  3,
        // Back
        4,  6,  5,    4,  7,  6,
        // Left
        8,  9, 10,    8, 10, 11,
        // Right
        12, 14, 13,   12, 15, 14,
        // Top
        16, 17, 18,   16, 18, 19,
        // Bottom
        20, 22, 21,   20, 23, 22
    };

    Shader shader("assets/shaders/shader.vs", "assets/shaders/shader.fs");
    Texture texture1("assets/images/container.jpg", false);
    Texture texture2("assets/images/awesomeface.png", true);
    Material material(&shader, &texture1, glm::vec3(1,1,1));
    Mesh mesh(vertices, sizeof(vertices)/sizeof(float), indices, sizeof(indices)/sizeof(unsigned int));

    Scene scene1;

    GameObject& cube = scene1.createGameObject("Cube");    
    cube.addComponent<Transform>()->rotation = glm::vec3(45);
    cube.addComponent<MeshRenderer>(
        std::move(mesh),
        std::move(material)
    );

    GameObject& lightObject = scene1.createGameObject("Main Light");
    lightObject.addComponent<Transform>()->position = glm::vec3(1.2f, 1.0f, 2.0f);
    lightObject.addComponent<Light>();

    GameObject& cameraObject = scene1.createGameObject("Main Camera");

    cameraObject.addComponent<Transform>()->position = glm::vec3(0,0,1.5);

    Camera* camera = cameraObject.addComponent<Camera>();

    scene1.setMainCamera(camera);


#pragma region view
    glm::mat4 view = glm::mat4(1.0f);
    // note that we’re translating the scene in the reverse direction
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), (float)800 /(float)600, 0.1f, 100.0f);

    glm::mat4 model = glm::mat4(1.0f);


#pragma endregion



    float lastFrame = 0.0f;
    scene1.start();

    while (!glfwWindowShouldClose(window)) {


        float currentFrame = glfwGetTime();

        float dt = currentFrame - lastFrame;

        lastFrame = currentFrame;

        processInput(window);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        
        Transform *camTransform = cameraObject.getComponent<Transform>();
        if(camTransform->position.z < 3)
            camTransform->position += glm::vec3(0,0,1) * dt;

        lightObject.getComponent<Transform>()->position += glm::vec3(1.2, glm::sin(currentFrame), 2);

        scene1.update(dt);
        scene1.render();
        

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}