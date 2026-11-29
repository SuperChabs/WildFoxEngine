#pragma once

#include <string>
#include <unordered_set>
#include <entt/entt.hpp>
#include <glm/glm.hpp>

#include "components/Hierarchy.h"
#include "core/logging/Logger.h"


class ECSWorld {
    entt::registry registry;
    uint64_t nextID = 1;

public:
    ECSWorld();

    ~ECSWorld();

    entt::entity CreateEntity(const std::string &name = "Entity");

    void DestroyEntity(entt::entity entity);

    template<typename T, typename... Args>
    decltype(auto) AddComponent(entt::entity entity, Args &&... args) {
        return registry.emplace_or_replace<T>(entity, std::forward<Args>(args)...);
    }

    template<typename T>
    decltype(auto) AddComponent(const entt::entity entity) {
        return registry.emplace_or_replace<T>(entity);
    }

    template<typename T>
    T &GetComponent(const entt::entity entity) {
        return registry.get<T>(entity);
    }

    template<typename T>
    [[nodiscard]] bool HasComponent(const entt::entity entity) const {
        return registry.all_of<T>(entity);
    }

    template<typename T>
    void RemoveComponent(const entt::entity entity) {
        if (registry.all_of<T>(entity))
            registry.remove<T>(entity);
    }

    template<typename... Components>
    auto View() {
        return registry.view<Components...>();
    }

    template<typename... Components, typename Func>
    void Each(Func &&func) {
        registry.view<Components...>().each(std::forward<Func>(func));
    }

    template<typename Func>
    void ForEachChild(const entt::entity entity, Func &&func) {
        if (!IsValid(entity))
            return;

        auto current = GetComponent<c_Hierarchy>(entity).firstChild;
        while (current != entt::null) {
            const auto next = GetComponent<c_Hierarchy>(current).nextSibling;

            func(current);

            current = next;
        }
    }

    template<typename T, auto Func, typename Instance>
    [[nodiscard]] entt::connection OnDestroy(Instance &instance) {
        return registry.on_destroy<T>().template connect<Func>(instance);
    }

    /// @brief Destroys every entity except those tagged with c_Persistent
    void Clear();

    void SetParent(entt::entity child, entt::entity newParent);
    void ClearParent(entt::entity child);

    entt::entity CreateCamera(const std::string &name = "Camera", bool setAsMain = false);

    glm::mat4 GetGlobalTransform(entt::entity entity, int depth = 0);
    entt::entity GetParent(entt::entity entity);
    entt::registry &GetRegistry() { return registry; }

    [[nodiscard]] size_t GetEntityCount() const { return registry.storage<entt::entity>()->size(); }
    [[nodiscard]] bool IsValid(const entt::entity entity) const { return registry.valid(entity); }

private:
    void Detach(entt::entity child);
};
