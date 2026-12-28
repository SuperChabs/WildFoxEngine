/**
 * @file UISerializer.h
 * @brief Serializes UI components
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include "scene/serializer/IComponentSerializer.h"

class UISerializer : public IComponentSerializer {
public:
    json Serialize(ECSWorld *world, entt::entity entity) override;

    entt::entity Deserialize(DeserializeContext &dcx, entt::entity entity, const json &data) override;

    bool CanSerialize(ECSWorld *world, entt::entity entity) const override;
};
