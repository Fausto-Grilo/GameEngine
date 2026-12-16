#include "Engine/Window.h"
#include "Renderer/Shader.h"
#include "Renderer/Texture.h"
#include "Renderer/Material.h"
#include "Renderer/PhongMaterial.h"
#include "Renderer/UnlitMaterial.h"
#include "Renderer/Mesh.h"
#include "Engine/Scene.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/Components/Camera/CameraMovement.h"
#include "OOP/Components/Renderer/MeshRenderer.h"
#include "OOP/Components/Light/Light.h"
#include "OOP/Components/InputSystem/InputSystem.h"
#include "OOP/Components/Camera/CameraMovement.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <memory>

void processInput(GLFWwindow* window, const InputSystem& input) {
    if (input.isKeyPressed(GLFW_KEY_ESCAPE))
        glfwSetWindowShouldClose(window, true);
    if (input.isKeyPressed(GLFW_KEY_L)) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    if (input.isKeyPressed(GLFW_KEY_F)) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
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

    InputSystem& input = InputSystem::getInstance();
    input.initialize(window);

    Scene scene1;

    auto addCube = [&](const char* name, const glm::vec3& position,
                       const glm::vec3& scale, const glm::vec3& rotation = glm::vec3(0.0f)) {
        GameObject& cube = scene1.createGameObject(name);
        Transform* cubeTransform = cube.getComponent<Transform>();
        cubeTransform->position = position;
        cubeTransform->scale = scale;
        cubeTransform->rotation = rotation;
        cube.addComponent<MeshRenderer>(
            Mesh(vertices, sizeof(vertices)/sizeof(float),
                 indices, sizeof(indices)/sizeof(unsigned int)),
            material
        );
    };

    // Shared surfaces reveal how directional, point, and spot lights combine.
    addCube("Floor",
            glm::vec3(0.0f, -1.5f, 0.0f),
            glm::vec3(8.0f, 0.1f, 8.0f));
    addCube("Cube Left",    glm::vec3(-2.2f, -0.45f, 0.0f), glm::vec3(1.0f), glm::vec3(-10.0f, 25.0f, 0.0f));
    addCube("Cube Center",  glm::vec3( 0.0f, -0.45f, 0.0f), glm::vec3(1.0f), glm::vec3(  5.0f, 40.0f, 0.0f));
    addCube("Cube Right",   glm::vec3( 2.2f, -0.45f, 0.0f), glm::vec3(1.0f), glm::vec3(-10.0f,-25.0f, 0.0f));
    addCube("Cube Back Left",  glm::vec3(-1.2f, -0.65f, -2.0f), glm::vec3(0.7f), glm::vec3(0.0f, 15.0f, 0.0f));
    addCube("Cube Back Right", glm::vec3( 1.2f, -0.65f, -2.0f), glm::vec3(0.7f), glm::vec3(0.0f,-15.0f, 0.0f));

    auto addLight = [&](const char* name, LightType type,
                        const glm::vec3& position, const glm::vec3& rotation,
                        const glm::vec3& color, float intensity, float range,
                        float innerCutoff = 12.5f, float outerCutoff = 17.5f) {
        GameObject& lightObject = scene1.createGameObject(name);
        Transform* transform = lightObject.getComponent<Transform>();
        transform->position = position;
        transform->rotation = rotation;
        transform->scale = glm::vec3(0.12f);
        Light* light = lightObject.addComponent<Light>();
        light->type = type;
        light->ambient = glm::vec3(0.015f);
        light->diffuse = color;
        light->specular = color;
        light->intensity = intensity;
        light->range = range;
        light->innerCutoff = innerCutoff;
        light->outerCutoff = outerCutoff;
        lightObject.addComponent<MeshRenderer>(
            Mesh(vertices, sizeof(vertices)/sizeof(float),
                 indices, sizeof(indices)/sizeof(unsigned int)),
            lightMaterial
        );
    };

    addLight("Blue Directional Light", LightType::Directional,
             glm::vec3(3.0f, 3.5f, 1.5f), glm::vec3(-45.0f, 45.0f, 0.0f),
             glm::vec3(0.35f, 0.45f, 1.0f), 0.8f, 50.0f);
    addLight("Red Point Light", LightType::Point,
             glm::vec3(-2.2f, 1.3f, 0.8f), glm::vec3(0.0f),
             glm::vec3(1.0f, 0.22f, 0.12f), 2.2f, 8.0f);
    addLight("Green Spot Light", LightType::Spot,
             glm::vec3(1.2f, 3.0f, 2.0f), glm::vec3(-51.0f, 25.0f, 0.0f),
             glm::vec3(0.2f, 1.0f, 0.35f), 2.5f, 12.0f, 17.0f, 30.0f);

    GameObject& cameraObject = scene1.createGameObject("Main Camera");

    cameraObject.getComponent<Transform>()->position = glm::vec3(0.0f, 1.2f, 6.0f);

    Camera* camera = cameraObject.addComponent<Camera>();
    cameraObject.addComponent<CameraMovement>();

    scene1.setMainCamera(camera);


    float lastFrame = 0.0f;
    scene1.start();

    while (!glfwWindowShouldClose(window)) {


        float currentFrame = glfwGetTime();

        float dt = currentFrame - lastFrame;

        lastFrame = currentFrame;

        processInput(window, input);
        glClearColor(0.01f, 0.015f, 0.025f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        scene1.update(dt);
        scene1.render();
        

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}