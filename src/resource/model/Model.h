#pragma once

#include <string>
#include <memory>
#include <vector>

#include <glm/glm.hpp>

#include "scene/Mesh.h"
#include "resource/shader/ShaderManager.h"
#include "resource/material/Material.h"
#include "resource/model/ModelNode.h"
#include "rendering/MeshData.h"

/**
 * @class Model
 * @brief A renderable 3D model made of meshes arranged in a node hierarchy.
 *
 * The model owns a flat list of meshes and a tree of ModelNode objects that
 * describes how those meshes are positioned relative to each other. Nodes
 * reference meshes by their index in the mesh list (see ModelNode::meshIndexes).
 *
 * @note Meshes are stored as `std::shared_ptr`, so they may be shared with other owners.
 * @see ModelNode
 * @see Mesh
 */
class Model {
    /// Flat list of meshes; ModelNode::meshIndexes index into this array.
    std::vector<std::shared_ptr<Mesh>> meshes;

    /// Root of the node hierarchy; may be null if no hierarchy was set.
    std::shared_ptr<ModelNode> rootNode;

    /// Path to the file the model was loaded from.
    std::string filepath;

    /// Display name of the model.
    std::string name;

public:
    /**
     * @brief Creates a model associated with the given file.
     *
     * Stores @p path and derives the model name from it: the file name without
     * directory and extension (e.g. `"assets/fox.glb"` -> `"fox"`). Also creates
     * an empty root node named `"Root"`.
     *
     * @param path Path to the model file, using `/` as the separator.
     * @note The constructor does not load the file; meshes must be added via AddMesh().
     * @note If @p path has no `/` or no `.`, the whole path is used as the name
     *       (including the extension, if any).
     */
    explicit Model(const std::string &path);

    /**
     * @brief Adds a mesh to the model by moving it into a new shared instance.
     * @param mesh Mesh to take ownership of (moved from; left in a moved-from state).
     * @note The mesh index is its position in the list, i.e. GetMeshCount() before the call.
     */
    void AddMesh(Mesh &&mesh);

    /**
     * @brief Adds an already shared mesh to the model.
     * @param mesh Shared pointer to the mesh. A null pointer is stored as-is
     *             (such entries are skipped by Draw() and the setters).
     */
    void AddMesh(const std::shared_ptr<Mesh>& mesh);

    /**
     * @brief Draws all meshes of the model using the specified shader.
     *
     * Meshes are drawn in insertion order. Null meshes are skipped.
     *
     * @param shaderManager Manager that provides access to shaders.
     * @param shaderName    Name of the shader registered in @p shaderManager.
     * @note The node hierarchy (rootNode, ModelNode::localTransform) is not used
     *       here; every mesh is drawn with whatever transform it has itself.
     */
    void Draw(ShaderManager &shaderManager, const std::string &shaderName) const;

    /// @name Setters
    /// @{

    /**
     * @brief Assigns the same set of textures to every mesh in the model.
     * @param textures Textures to set. Null meshes are skipped.
     */
    void SetTextures(const std::vector<Texture> &textures) {
        for (auto &mesh : meshes)
            if (mesh)
                mesh->SetTextures(textures);
    }

    /**
     * @brief Assigns a material to a single mesh.
     * @param material Material to apply.
     * @param index    Index of the mesh in the mesh list.
     * @warning @p index is not bounds-checked; it must be less than GetMeshCount().
     */
    void SetMaterial(const std::shared_ptr<Material> &material, const size_t index) {
        if (index < meshes.size() && meshes[index])
            meshes[index]->SetMaterial(material);
    }

    /**
     * @brief Assigns the same material to every mesh in the model.
     * @param material Material to apply. Null meshes are skipped.
     */
    void SetMaterialForAll(const std::shared_ptr<Material> &material) {
        for (auto &mesh: meshes)
            if (mesh)
                mesh->SetMaterial(material);
    }

    void SetName(const std::string &n) /*-----------------*/ { name = n; }
    void SetFilepath(const std::string &path) /*----------*/ { filepath = path; }
    void SetRootNode(const std::shared_ptr<ModelNode> &node) { rootNode = node; }

    /// @}

    /// @name Getters
    /// @{

    [[nodiscard]] size_t GetMeshCount() /*---------------------------*/ const { return meshes.size(); }
    [[nodiscard]] const std::string &GetName() /*--------------------*/ const { return name; }
    [[nodiscard]] const std::string &GetFilepath() /*----------------*/ const { return filepath; }
    [[nodiscard]] const std::shared_ptr<ModelNode> &GetRootNode() /*-*/ const { return rootNode; }
    [[nodiscard]] const std::vector<std::shared_ptr<Mesh>> &GetMeshes() const { return meshes;}

    /**
     * @brief Safely retrieves a mesh by index.
     * @param index Index of the mesh in the mesh list.
     * @return Shared pointer to the mesh, or `nullptr` if @p index is out of range.
     */
    [[nodiscard]] std::shared_ptr<Mesh> GetMesh(const size_t index) const {
        if (index < meshes.size())
            return meshes[index];
        return nullptr;
    }

    /// @}
};