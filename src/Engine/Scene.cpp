#include "Engine/Scene.h"
#include "OOP/Components/Renderer/MeshRenderer.h"

#include <unordered_map>

RenderContext Scene::buildRenderContext(float aspectRatio) const {
    RenderContext context;
    context.view = glm::mat4(1.0f);
    context.projection = glm::mat4(1.0f);
    context.cameraPosition = glm::vec3(0.0f);
    if (!mainCamera)
        return context;

    context.view = mainCamera->getViewMatrix();
    context.projection = mainCamera->getProjectionMatrix(aspectRatio);
    context.cameraPosition = mainCamera->getPosition();
    context.lights.reserve(std::min(
        lightGameObjects.size(),
        static_cast<std::size_t>(MaxSceneLights)
    ));

    for (auto* gameObject : lightGameObjects) {
        if (context.lights.size() >= static_cast<std::size_t>(MaxSceneLights))
            break;
        if (!gameObject->active)
            continue;

        Light* light = gameObject->getComponent<Light>();
        Transform* transform = gameObject->getComponent<Transform>();
        if (!light || !transform)
            continue;

        LightData data;
        data.type = light->getType();
        data.position = transform->getPosition();
        data.direction = transform->getForward();
        data.ambient = light->getAmbient();
        data.diffuse = light->getDiffuse();
        data.specular = light->getSpecular();
        data.intensity = light->getIntensity();
        data.range = light->getRange();
        data.innerCutoff = light->getInnerCutoff();
        data.outerCutoff = light->getOuterCutoff();
        context.lights.push_back(data);
    }

    return context;
}

void Scene::render(float aspectRatio) {
    if (!mainCamera)
        return;

    RenderContext context = buildRenderContext(aspectRatio);

    struct MaterialBatch {
        std::shared_ptr<Material> material;
        std::vector<MeshRenderer*> renderers;
    };

    std::vector<MaterialBatch> batches;
    std::unordered_map<Material*, std::size_t> batchIndices;
    for (auto& gameObject : gameObjects) {
        if (!gameObject->active)
            continue;

        MeshRenderer* renderer = gameObject->getComponent<MeshRenderer>();
        if (!renderer || !renderer->isReady())
            continue;

        Material* material = renderer->material.get();
        auto result = batchIndices.emplace(material, batches.size());
        if (result.second)
            batches.push_back({renderer->material, {}});
        batches[result.first->second].renderers.push_back(renderer);
    }

    for (const MaterialBatch& batch : batches) {
        batch.material->bind(context);
        for (MeshRenderer* renderer : batch.renderers)
            renderer->renderWithBoundMaterial(context);
    }

    for (auto& gameObject : gameObjects)
        gameObject->renderExcept<MeshRenderer>(context);
}
