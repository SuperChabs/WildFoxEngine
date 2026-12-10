#include "Model.h"

Model::Model(const std::string &path)
    : filepath(path) {
    const size_t lastSlash = path.find_last_of('/');
    const size_t lastDot = path.find_last_of('.');

    if (lastSlash != std::string::npos && lastDot != std::string::npos)
        name = path.substr(lastSlash + 1, lastDot - lastSlash - 1);
    else
        name = path;

    rootNode = std::make_shared<ModelNode>("Root");
}

void Model::AddMesh(Mesh &&mesh) {
    meshes.push_back(std::make_shared<Mesh>(std::move(mesh)));
}

void Model::AddMesh(const std::shared_ptr<Mesh>& mesh) {
    meshes.push_back(mesh);
}

void Model::Draw(ShaderManager &shaderManager, const std::string &shaderName) const {
    for (auto &mesh: meshes)
        if (mesh)
            mesh->Draw(shaderManager, shaderName);
}