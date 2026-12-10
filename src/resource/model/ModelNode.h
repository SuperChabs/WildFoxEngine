#pragma once

#include <string>
#include <memory>
#include <utility>
#include <vector>

#include <entt/entt.hpp>
#include <glm/glm.hpp>

/**
 * @struct ModelNode
 * @brief A node in a model's scene hierarchy.
 */
struct ModelNode {
    /// Human-readable name of the node
    std::string name;

    /// Transform of the node relative to its parent.
    glm::mat4 localTransform;

    /// Indices of the meshes attached to this node.
    std::vector<int> meshIndexes;

    /// Child nodes owned by this node.
    std::vector<std::shared_ptr<ModelNode> > children;

    /// Non-owning pointer to the parent node; 'nullptr' for the root node.
    ModelNode *parent = nullptr;

    /**
     * @brief Default constructor. Creates an unnamed node with an identity transform.
     */
    ModelNode() : localTransform(1.0f) {}

    /**
     * @brief Creates a named node with the given local transform.
     * @param n         Name of the node.
     * @param transform Local transform relative to the parent (identity by default).
     */
    explicit ModelNode(std::string n, const glm::mat4 &transform = glm::mat4(1.0f))
        : name(std::move(n)), localTransform(transform) {
    }

    ModelNode(const ModelNode &) = delete;
    ModelNode operator=(const ModelNode &) = delete;

    /**
     * @brief Adds a child node and sets its parent to this node.
     * @param child Shared pointer to the child node. Must not be null.
     * @warning Passing a null pointer is undefined behavior.
     */
    void AddChild(const std::shared_ptr<ModelNode>& child) {
        child->parent = this;
        children.push_back(child);
    }

    /**
     * @brief Computes the node's transform in model space.
     *
     * Walks up the parent chain and multiplies the local transforms from the
     * root down to this node.
     *
     * @return Global transform: `parent->GetGlobalTransform() * localTransform`,
     *         or just `localTransform` for the root node.
     * @note Complexity is O(depth); the result is not cached.
     */
    [[nodiscard]] glm::mat4 GetGlobalTransform() const {
        if (parent)
            return parent->GetGlobalTransform() * localTransform;
        return localTransform;
    }

    /**
     * @brief Checks whether the node has any children.
     * @return `true` if `children` is not empty.
     */
    [[nodiscard]] bool HasChildren() const { return !children.empty(); }

    /**
     * @brief Checks whether any meshes are attached to the node.
     * @return `true` if `meshIndexes` is not empty.
     */
    [[nodiscard]] bool HasMeshes() const { return !meshIndexes.empty(); }
};