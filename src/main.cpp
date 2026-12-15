#include "Engine/Window.h"
#include "Renderer/Shader.h"
#include "Renderer/Texture.h"
#include "Renderer/Material.h"
#include "Renderer/PhongMaterial.h"
#include "Renderer/UnlitMaterial.h"
#include "Renderer/Mesh.h"
#include "Engine/Scene.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/Components/Renderer/MeshRenderer.h"
#include "OOP/Components/Light/Light.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <memory>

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
    Shader lightShader("assets/shaders/shader.vs", "assets/shaders/light.fs");
    Texture diffuseTexture("assets/images/container2.png", false);
    Texture specularTexture("assets/images/container2_specular.png", false);
    std::shared_ptr<Material> material = std::make_shared<PhongMaterial>(
        &shader,
        &diffuseTexture,
        &specularTexture
    );
    std::shared_ptr<Material> lightMaterial = std::make_shared<UnlitMaterial>(&lightShader);
    Mesh mesh(vertices, sizeof(vertices)/sizeof(float), indices, sizeof(indices)/sizeof(unsigned int));
    Mesh lightMesh(vertices, sizeof(vertices)/sizeof(float), indices, sizeof(indices)/sizeof(unsigned int));

    Scene scene1;

    GameObject& cube = scene1.createGameObject("Cube");    
    Transform* cubeTransform = cube.addComponent<Transform>();
    cubeTransform->position = glm::vec3(-0.8f, -0.2f, 0.0f);
    cubeTransform->rotation = glm::vec3(-14.0f, 40.0f, 0.0f);
    cube.addComponent<MeshRenderer>(
        std::move(mesh),
        material
    );

    GameObject& lightObject = scene1.createGameObject("Main Light");
    Transform* lightTransform = lightObject.addComponent<Transform>();
    lightTransform->position = glm::vec3(1.2f, 0.8f, 0.5f);
    lightTransform->scale = glm::vec3(0.2f);
    Light* light = lightObject.addComponent<Light>();
    light->ambient = glm::vec3(0.1f);
    light->diffuse = glm::vec3(1.0f);
    light->specular = glm::vec3(1.0f);
    lightObject.addComponent<MeshRenderer>(
        std::move(lightMesh),
        lightMaterial
    );

    GameObject& cameraObject = scene1.createGameObject("Main Camera");

    cameraObject.addComponent<Transform>()->position = glm::vec3(0.0f, 0.0f, 3.0f);

    Camera* camera = cameraObject.addComponent<Camera>();

    scene1.setMainCamera(camera);


    float lastFrame = 0.0f;
    scene1.start();

    while (!glfwWindowShouldClose(window)) {


        float currentFrame = glfwGetTime();

        float dt = currentFrame - lastFrame;

        lastFrame = currentFrame;

        processInput(window);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        
        scene1.update(dt);
        scene1.render();
        

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}