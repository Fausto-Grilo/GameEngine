#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#else
#include <unistd.h>
#endif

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
#include <cstdint>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::filesystem::path getExecutableDirectory() {
#if defined(_WIN32)
    std::vector<wchar_t> path(32768);
    const DWORD length = GetModuleFileNameW(
        nullptr,
        path.data(),
        static_cast<DWORD>(path.size())
    );
    if (length == 0 || length >= path.size())
        throw std::runtime_error("Unable to resolve executable path");
    return std::filesystem::path(std::wstring(path.data(), length)).parent_path();
#elif defined(__APPLE__)
    std::uint32_t length = 0;
    _NSGetExecutablePath(nullptr, &length);
    std::vector<char> path(length);
    if (_NSGetExecutablePath(path.data(), &length) != 0)
        throw std::runtime_error("Unable to resolve executable path");
    return std::filesystem::absolute(path.data()).parent_path();
#else
    std::vector<char> path(4096);
    ssize_t length = 0;
    while ((length = readlink("/proc/self/exe", path.data(), path.size())) ==
           static_cast<ssize_t>(path.size())) {
        path.resize(path.size() * 2);
    }
    if (length < 0)
        throw std::runtime_error("Unable to resolve executable path");
    return std::filesystem::path(std::string(path.data(), length)).parent_path();
#endif
}

}

void processInput(GLFWwindow* window, const InputSource& input) {
    if (input.isKeyPressed(GLFW_KEY_ESCAPE))
        glfwSetWindowShouldClose(window, true);
    if (input.isKeyPressed(GLFW_KEY_L)) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    if (input.isKeyPressed(GLFW_KEY_F)) glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

int main() {
    if (!glfwInit()) return -1;
    struct GlfwTermination {
        ~GlfwTermination() {
            glfwTerminate();
        }
    } glfwTermination;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    Window& windowObj = Window::getInstance();
    windowObj.create(800, 600, "My Game");

    GLFWwindow* window = windowObj.getNativeWindow();
    if (!window)
        return -1;

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        return -1;

    std::filesystem::path assetDirectory;
    try {
        assetDirectory = getExecutableDirectory() / "assets";
    } catch (const std::exception& error) {
        std::cerr << "Failed to locate assets relative to executable: "
                  << error.what() << '\n';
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

    const std::string vertexShaderPath = (assetDirectory / "shaders" / "shader.vs").string();
    const std::string fragmentShaderPath = (assetDirectory / "shaders" / "shader.fs").string();
    const std::string lightFragmentShaderPath = (assetDirectory / "shaders" / "light.fs").string();
    Shader shader(vertexShaderPath.c_str(), fragmentShaderPath.c_str());
    Shader lightShader(vertexShaderPath.c_str(), lightFragmentShaderPath.c_str());
    if (!shader.isValid() || !lightShader.isValid()) {
        std::cerr << "ERROR::SHADER::INITIALIZATION_FAILED under "
                  << assetDirectory.string() << '\n';
        return -1;
    }
    const std::string diffuseTexturePath = (assetDirectory / "images" / "container2.png").string();
    const std::string specularTexturePath = (assetDirectory / "images" / "container2_specular.png").string();
    Texture diffuseTexture(diffuseTexturePath.c_str(), false);
    Texture specularTexture(specularTexturePath.c_str(), false);
    if (!diffuseTexture.loaded() || !specularTexture.loaded()) {
        std::cerr << "ERROR::TEXTURE::INITIALIZATION_FAILED under "
                  << assetDirectory.string() << '\n';
        return -1;
    }
    std::shared_ptr<Material> material = std::make_shared<PhongMaterial>(
        &shader,
        &diffuseTexture,
        &specularTexture
    );
    std::shared_ptr<Material> lightMaterial = std::make_shared<UnlitMaterial>(&lightShader);
    Mesh mesh(vertices, sizeof(vertices)/sizeof(float), indices, sizeof(indices)/sizeof(unsigned int));
    Mesh lightMesh(vertices, sizeof(vertices)/sizeof(float), indices, sizeof(indices)/sizeof(unsigned int));

    InputSystem input(window);

    Scene scene1;

    auto addCube = [&](const char* name, const glm::vec3& position,
                       const glm::vec3& scale, const glm::vec3& rotation = glm::vec3(0.0f)) {
        GameObject& cube = scene1.createGameObject(name);
        Transform* cubeTransform = cube.getComponent<Transform>();
        cubeTransform->setPosition(position);
        cubeTransform->setScale(scale);
        cubeTransform->setRotation(rotation);
        cube.addComponent<MeshRenderer>(
            Mesh(vertices, sizeof(vertices)/sizeof(float),
                 indices, sizeof(indices)/sizeof(unsigned int)),
            material
        );
    };

    GameObject& cube2 = scene1.createGameObject("Joca");
        Transform* cubeTransform = cube2.getComponent<Transform>();
        cubeTransform->setPosition(glm::vec3(3));
        cubeTransform->setScale(glm::vec3(4));
        cubeTransform->setRotation(glm::vec3(0));
        cube2.addComponent<MeshRenderer>(
            Mesh(vertices, sizeof(vertices)/sizeof(float),
                 indices, sizeof(indices)/sizeof(unsigned int)),
            material
        );

    // Shared surfaces reveal how directional, point, and spot lights combine.
    addCube("Floor",
            glm::vec3(0.0f, -1.5f, 0.0f),
            glm::vec3(8.0f, 0.1f, 8.0f));
    addCube("Cube Left",    glm::vec3(-2.2f, -0.45f, 0.0f), glm::vec3(1.0f), glm::vec3(-10.0f, 25.0f, 0.0f));
    addCube("Cube Center",  glm::vec3( 0.0f, -0.45f, 0.0f), glm::vec3(1.0f), glm::vec3(  5.0f, 40.0f, 0.0f));
    addCube("Cube Right",   glm::vec3( 2.2f, -0.45f, 0.0f), glm::vec3(1.0f), glm::vec3(-10.0f,-25.0f, 0.0f));
    addCube("Cube Back Left",  glm::vec3(-1.2f, -0.65f, -2.0f), glm::vec3(0.7f), glm::vec3(0.0f, 15.0f, 0.0f));
    addCube("Cube Back Right", glm::vec3( 1.2f, -0.65f, -2.0f), glm::vec3(0.7f), glm::vec3(0.0f,-15.0f, 0.0f));

    std::shared_ptr<PhongMaterial> brightCubeMaterial = std::make_shared<PhongMaterial>(
        &shader,
        nullptr,
        nullptr,
        glm::vec3(0.15f, 0.08f, 0.03f),
        64.0f,
        glm::vec3(1.0f, 0.35f, 0.05f),
        glm::vec3(1.0f)
    );

    

    auto addLight = [&](const char* name, LightType type,
                        const glm::vec3& position, const glm::vec3& rotation,
                        const glm::vec3& color, float intensity, float range,
                        float innerCutoff = 12.5f, float outerCutoff = 17.5f) {
        GameObject& lightObject = scene1.createGameObject(name);
        Transform* transform = lightObject.getComponent<Transform>();
        transform->setPosition(position);
        transform->setRotation(rotation);
        transform->setScale(glm::vec3(0.12f));
        Light* light = lightObject.addComponent<Light>();
        light->setType(type);
        light->setAmbient(glm::vec3(0.015f));
        light->setDiffuse(color);
        light->setSpecular(color);
        light->setIntensity(intensity);
        light->setRange(range);
        light->setSpotCutoffs(innerCutoff, outerCutoff);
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

    cameraObject.getComponent<Transform>()->setPosition(glm::vec3(0.0f, 1.2f, 6.0f));

    Camera* camera = cameraObject.addComponent<Camera>();
    cameraObject.addComponent<CameraMovement>(input);

    scene1.setMainCamera(camera);


    float lastFrame = 0.0f;
    scene1.start();

    bool done = false;

    while (!glfwWindowShouldClose(window)) {


        float currentFrame = glfwGetTime();

        float dt = currentFrame - lastFrame;

        lastFrame = currentFrame;

        processInput(window, input);
        glClearColor(0.01f, 0.015f, 0.025f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        for(int i = 0; i < 4; i++){
            if(i == 3 && !done){
                GameObject& newCube = scene1.createGameObject("newCube");
                Transform* newCubeTransform = newCube.getComponent<Transform>();
                newCubeTransform->setPosition(glm::vec3(3.0f, -0.25f, 1.5f));
                newCubeTransform->setScale(glm::vec3(1.4f));
                newCubeTransform->setRotation(glm::vec3(25.0f, 35.0f, 10.0f));
                newCube.addComponent<MeshRenderer>(
                    Mesh(vertices, sizeof(vertices)/sizeof(float),
                        indices, sizeof(indices)/sizeof(unsigned int)),
                    brightCubeMaterial
                );

                done = true;
            }
        }

        

        scene1.update(dt);
        scene1.render(windowObj.getAspectRatio());


        

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}