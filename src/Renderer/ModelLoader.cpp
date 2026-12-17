#include "Renderer/ModelLoader.h"

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include <iostream>

std::shared_ptr<Model> ModelLoader::load(const std::string& path) {
    Assimp::Importer importer;
    const aiScene* scene = importer.ReadFile(path,
        aiProcess_Triangulate |
        aiProcess_FlipUVs |
        aiProcess_GenSmoothNormals |
        aiProcess_JoinIdenticalVertices |
        aiProcess_PreTransformVertices);

    if (!scene || !scene->mRootNode || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE)) {
        std::cerr << "Model load failed (" << path << "): "
                  << importer.GetErrorString() << '\n';
        return nullptr;
    }

    std::vector<Mesh> meshes;
    meshes.reserve(scene->mNumMeshes);

    for (unsigned int m = 0; m < scene->mNumMeshes; ++m) {
        const aiMesh* aiMesh = scene->mMeshes[m];

        std::vector<float> vertices;
        vertices.reserve(aiMesh->mNumVertices * 8);
        for (unsigned int v = 0; v < aiMesh->mNumVertices; ++v) {
            const aiVector3D& p = aiMesh->mVertices[v];
            const aiVector3D& n = aiMesh->mNormals[v];
            const aiVector3D uv = aiMesh->HasTextureCoords(0)
                ? aiMesh->mTextureCoords[0][v]
                : aiVector3D(0.0f);

            vertices.insert(vertices.end(), {
                p.x, p.y, p.z,
                n.x, n.y, n.z,
                uv.x, uv.y
            });
        }

        std::vector<unsigned int> indices;
        indices.reserve(aiMesh->mNumFaces * 3);
        for (unsigned int f = 0; f < aiMesh->mNumFaces; ++f) {
            const aiFace& face = aiMesh->mFaces[f];
            for (unsigned int k = 0; k < face.mNumIndices; ++k)
                indices.push_back(face.mIndices[k]);
        }

        meshes.emplace_back(
            vertices.data(),
            static_cast<unsigned int>(vertices.size()),
            indices.data(),
            static_cast<unsigned int>(indices.size())
        );
    }

    return std::make_shared<Model>(std::move(meshes));
}
