#pragma once

#include "Renderer/Mesh.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

class Model {
public:
    explicit Model(Mesh mesh) { meshes.push_back(std::move(mesh)); }
    explicit Model(std::vector<Mesh> meshes) : meshes(std::move(meshes)) {}

    const std::vector<Mesh>& getMeshes() const { return meshes; }
    bool empty() const { return meshes.empty(); }

private:
    std::vector<Mesh> meshes;
};

class ModelLoader {
public:
    // Requires an active OpenGL context.
    static std::shared_ptr<Model> load(const std::string& path);
};
