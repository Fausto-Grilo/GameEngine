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
#include "Renderer/PBRMaterial.h"
#include "Renderer/RayTracingMaterial.h"
#include "Renderer/UnlitMaterial.h"
#include "Renderer/Mesh.h"
#include "Renderer/ModelLoader.h"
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

#include <cmath>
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
    windowObj.create(1280, 720, "My Game");

    GLFWwindow* window = windowObj.getNativeWindow();
    if (!window)
        return -1;

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        return -1;

    glfwSwapInterval(1);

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
    const std::string lightFragmentShaderPath = (assetDirectory / "shaders" / "light.fs").string();
    const std::string pbrFragmentShaderPath = (assetDirectory / "shaders" / "pbr.fs").string();
    const std::string skyVertexShaderPath = (assetDirectory / "shaders" / "sky.vs").string();
    const std::string skyFragmentShaderPath = (assetDirectory / "shaders" / "sky.fs").string();
    const std::string rayTracingFragmentShaderPath = (assetDirectory / "shaders" / "raytrace.fs").string();
    Shader lightShader(vertexShaderPath.c_str(), lightFragmentShaderPath.c_str());
    Shader pbrShader(vertexShaderPath.c_str(), pbrFragmentShaderPath.c_str());
    Shader skyShader(skyVertexShaderPath.c_str(), skyFragmentShaderPath.c_str());
    Shader rayTracingShader(skyVertexShaderPath.c_str(), rayTracingFragmentShaderPath.c_str());
    if (!lightShader.isValid() || !pbrShader.isValid() || !skyShader.isValid() ||
        !rayTracingShader.isValid()) {
        std::cerr << "ERROR::SHADER::INITIALIZATION_FAILED under "
                  << assetDirectory.string() << '\n';
        return -1;
    }
    std::shared_ptr<Material> lightMaterial = std::make_shared<UnlitMaterial>(&lightShader);
    auto rayTracingMaterial = std::make_shared<RayTracingMaterial>(&rayTracingShader);
    auto cubeModel = std::make_shared<Model>(
        Mesh(vertices, sizeof(vertices)/sizeof(float), indices, sizeof(indices)/sizeof(unsigned int))
    );

    const std::filesystem::path backpackDirectory = assetDirectory / "objects" / "backpack";
    Texture backpackDiffuse((backpackDirectory / "diffuse.jpg").string().c_str(), true);
    Texture backpackNormal((backpackDirectory / "normal.png").string().c_str(), false);
    Texture backpackRoughness((backpackDirectory / "roughness.jpg").string().c_str(), false);
    Texture backpackAO((backpackDirectory / "ao.jpg").string().c_str(), false);
    if (!backpackDiffuse.loaded() || !backpackNormal.loaded() ||
        !backpackRoughness.loaded() || !backpackAO.loaded()) {
        std::cerr << "ERROR::TEXTURE::BACKPACK_INITIALIZATION_FAILED under "
                  << backpackDirectory.string() << '\n';
        return -1;
    }
    std::shared_ptr<Material> backpackMaterial = std::make_shared<PBRMaterial>(
        &pbrShader,
        &backpackDiffuse,
        &backpackNormal,
        &backpackRoughness,
        &backpackAO,
        0.0f,
        1.0f
    );

    auto makePbr = [&](const glm::vec3& albedo, float metallic, float roughness) {
        return std::shared_ptr<Material>(std::make_shared<PBRMaterial>(
            &pbrShader, nullptr, nullptr, nullptr, nullptr, metallic, roughness, albedo));
    };
    std::shared_ptr<Material> floorMaterial = makePbr(glm::vec3(0.05f, 0.055f, 0.07f), 0.15f, 0.28f);
    std::shared_ptr<Material> goldMaterial = makePbr(glm::vec3(1.0f, 0.72f, 0.32f), 1.0f, 0.22f);
    std::shared_ptr<Material> copperMaterial = makePbr(glm::vec3(0.95f, 0.48f, 0.32f), 1.0f, 0.30f);
    std::shared_ptr<Material> ceramicMaterial = makePbr(glm::vec3(0.88f, 0.90f, 0.94f), 0.0f, 0.38f);
    std::shared_ptr<Material> darkMetalMaterial = makePbr(glm::vec3(0.14f, 0.17f, 0.22f), 0.9f, 0.16f);

    Scene scene1;

    auto model = ModelLoader::load((backpackDirectory / "backpack.obj").string());
    if (!model) return -1;

    GameObject& backpack = scene1.createGameObject("Backpack");
    Transform* backpackTransform = backpack.getComponent<Transform>();
    backpackTransform->setScale(glm::vec3(0.5f));
    backpackTransform->setPosition(glm::vec3(0.0f, -0.58f, 0.47f));
    backpackTransform->setRotation(glm::vec3(0.0f, 20.0f, 0.0f));
    backpack.addComponent<MeshRenderer>(model, backpackMaterial);

    InputSystem input(window);

    auto addCube = [&](const char* name, const glm::vec3& position,
                       const glm::vec3& scale, const std::shared_ptr<Material>& cubeMaterial,
                       const glm::vec3& rotation = glm::vec3(0.0f)) {
        GameObject& cube = scene1.createGameObject(name);
        Transform* cubeTransform = cube.getComponent<Transform>();
        cubeTransform->setPosition(position);
        cubeTransform->setScale(scale);
        cubeTransform->setRotation(rotation);
        cube.addComponent<MeshRenderer>(cubeModel, cubeMaterial);
    };

    addCube("Floor", glm::vec3(0.0f, -1.5f, 0.0f), glm::vec3(12.0f, 0.1f, 12.0f), floorMaterial);
    addCube("Gold Cube", glm::vec3(-1.9f, -0.95f, 0.9f), glm::vec3(1.0f), goldMaterial, glm::vec3(0.0f, 22.0f, 0.0f));
    addCube("Copper Cube", glm::vec3(1.9f, -0.95f, 0.9f), glm::vec3(1.0f), copperMaterial, glm::vec3(0.0f, -28.0f, 0.0f));
    addCube("Ceramic Cube", glm::vec3(-1.45f, -1.0f, -1.45f), glm::vec3(0.9f), ceramicMaterial, glm::vec3(0.0f, 36.0f, 0.0f));
    addCube("Dark Metal Cube", glm::vec3(1.45f, -1.0f, -1.45f), glm::vec3(0.9f), darkMetalMaterial, glm::vec3(0.0f, -16.0f, 0.0f));

    auto addLight = [&](const char* name, LightType type,
                        const glm::vec3& position, const glm::vec3& rotation,
                        const glm::vec3& color, float intensity, float range,
                        float innerCutoff = 12.5f, float outerCutoff = 17.5f) -> Transform* {
        GameObject& lightObject = scene1.createGameObject(name);
        Transform* transform = lightObject.getComponent<Transform>();
        transform->setPosition(position);
        transform->setRotation(rotation);
        transform->setScale(glm::vec3(0.07f));
        Light* light = lightObject.addComponent<Light>();
        light->setType(type);
        light->setAmbient(glm::vec3(0.015f));
        light->setDiffuse(color);
        light->setSpecular(color);
        light->setIntensity(intensity);
        light->setRange(range);
        light->setSpotCutoffs(innerCutoff, outerCutoff);
        lightObject.addComponent<MeshRenderer>(cubeModel, lightMaterial);
        return transform;
    };

    addLight("Warm Key Light", LightType::Directional,
             glm::vec3(4.0f, 5.0f, 3.0f), glm::vec3(-50.0f, 35.0f, 0.0f),
             glm::vec3(1.0f, 0.94f, 0.86f), 4.0f, 50.0f);
    addLight("Cool Fill Light", LightType::Directional,
             glm::vec3(-4.0f, 3.0f, -2.0f), glm::vec3(-25.0f, -130.0f, 0.0f),
             glm::vec3(0.35f, 0.5f, 1.0f), 1.1f, 50.0f);
    Transform* warmLightTransform = addLight("Warm Point Light", LightType::Point,
             glm::vec3(-2.4f, 0.4f, 1.6f), glm::vec3(0.0f),
             glm::vec3(1.0f, 0.55f, 0.25f), 7.0f, 9.0f);
    Transform* coolLightTransform = addLight("Cool Point Light", LightType::Point,
             glm::vec3(2.4f, 0.5f, 1.4f), glm::vec3(0.0f),
             glm::vec3(0.25f, 0.75f, 1.0f), 6.0f, 9.0f);
    addLight("Rim Point Light", LightType::Point,
             glm::vec3(0.0f, 1.8f, -2.6f), glm::vec3(0.0f),
             glm::vec3(0.55f, 0.35f, 1.0f), 5.0f, 8.0f);
    addLight("Spot Light", LightType::Spot,
             glm::vec3(0.0f, 3.8f, 3.0f), glm::vec3(-52.0f, 0.0f, 0.0f),
             glm::vec3(0.85f, 1.0f, 0.9f), 9.0f, 16.0f, 12.0f, 20.0f);

    GameObject& cameraObject = scene1.createGameObject("Main Camera");
    Transform* cameraTransform = cameraObject.getComponent<Transform>();
    cameraTransform->setPosition(glm::vec3(0.0f, 2.0f, 7.0f));
    cameraTransform->setRotation(glm::vec3(-12.0f, 0.0f, 0.0f));

    Camera* camera = cameraObject.addComponent<Camera>();
    cameraObject.addComponent<CameraMovement>(input);

    scene1.setMainCamera(camera);

    GLuint skyVao = 0;
    glGenVertexArrays(1, &skyVao);

    float lastFrame = static_cast<float>(glfwGetTime());
    scene1.start();

    GameObject& floatingCube = scene1.createGameObject("Floating Gold Cube");
    Transform* floatingTransform = floatingCube.getComponent<Transform>();
    floatingTransform->setScale(glm::vec3(0.45f));
    floatingTransform->setPosition(glm::vec3(2.3f, 0.55f, 2.4f));
    floatingCube.addComponent<MeshRenderer>(cubeModel, goldMaterial);
    float floatingAngle = 0.0f;

    bool rayTracing = false;
    bool rWasPressed = false;

    while (!glfwWindowShouldClose(window)) {
        const float currentFrame = static_cast<float>(glfwGetTime());
        const float dt = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, input);
        const bool rPressed = input.isKeyPressed(GLFW_KEY_R);
        if (rPressed && !rWasPressed)
            rayTracing = !rayTracing;
        rWasPressed = rPressed;

        // Animate the two coloured point lights in orbit and the floating cube.
        const float orbit = currentFrame * 0.7f;
        warmLightTransform->setPosition(glm::vec3(
            std::cos(orbit) * 3.0f,
            0.45f + 0.2f * std::sin(currentFrame * 1.3f),
            1.2f + std::sin(orbit) * 1.1f));
        coolLightTransform->setPosition(glm::vec3(
            -std::cos(orbit) * 3.0f,
            0.5f + 0.2f * std::cos(currentFrame * 1.1f),
            1.2f - std::sin(orbit) * 1.1f));
        floatingAngle += dt * 45.0f;
        floatingTransform->setRotation(glm::vec3(20.0f, floatingAngle, 15.0f));
        floatingTransform->setPosition(glm::vec3(
            2.3f, 0.55f + 0.08f * std::sin(currentFrame * 1.8f), 2.4f));

        scene1.update(dt);

        glClearColor(0.01f, 0.012f, 0.02f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glDepthMask(GL_FALSE);
        glDisable(GL_DEPTH_TEST);
        if (rayTracing) {
            rayTracingMaterial->bind(scene1.buildRenderContext(windowObj.getAspectRatio()));
        } else {
            skyShader.use();
        }
        glBindVertexArray(skyVao);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBindVertexArray(0);
        glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);

        if (!rayTracing)
            scene1.render(windowObj.getAspectRatio());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}