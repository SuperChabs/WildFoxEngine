#include "SerializerRegistry.h"

#include "components/JointSerializer.h"
#include "components/UISerializer.h"
#include "core/logging/Logger.h"

SerializerRegistry::SerializerRegistry() {
    RegisterDefaultSerializers();
}

void SerializerRegistry::RegisterSerializer(const std::string &name, std::unique_ptr<IComponentSerializer> serializer) {
    serializers[name] = std::move(serializer);
}

IComponentSerializer *SerializerRegistry::GetSerializer(const std::string &name) const {
    auto it = serializers.find(name);
    if (it != serializers.end())
        return it->second.get();
    return nullptr;
}

json SerializerRegistry::SerializeAllComponents(ECSWorld *world, const entt::entity entity) {
    json entityData;

    for (auto &[name, serializer]: serializers) {
        if (serializer->CanSerialize(world, entity)) {
            json componentData = serializer->Serialize(world, entity);

            if (!componentData.is_null() && !componentData.empty())
                entityData[name] = componentData;
        }
    }

    return entityData;
}

entt::entity SerializerRegistry::DeserializeAllComponents(DeserializeContext ctx, entt::entity entity,
                                                          const json &entityData) {
    if (entityData.contains("mesh"))
        entity = serializers["mesh"]->Deserialize(ctx, entity, entityData["mesh"]);

    if (entityData.contains("material"))
        entity = serializers["material"]->Deserialize(ctx, entity, entityData["material"]);


    for (auto &[key, serializer] : serializers) {
        if (key == "mesh" || key == "material") continue;
        if (key.empty() || key[0] == '_')       continue;
        if (!entityData.contains(key))          continue;

        try {
            entity = serializer->Deserialize(ctx, entity, entityData[key]);
        } catch (const std::exception &e) {
            Logger::Log(LogLevel::WARNING, "Failed to deserialize component:" + key + ": " + e.what());
        }
    }

    return entity;
}

void SerializerRegistry::RegisterDefaultSerializers() {
    RegisterSerializer<TransformSerializer>("transform");
    RegisterSerializer<MeshSerializer>("mesh");
    RegisterSerializer<MaterialSerializer>("material");
    RegisterSerializer<LightSerializer>("light");
    RegisterSerializer<CameraSerializer>("camera");
    RegisterSerializer<ScriptSerializer>("script");
    RegisterSerializer<AudioSourceSerializer>("audioSource");
    RegisterSerializer<VisibilitySerializer>("visibility");
    RegisterSerializer<IconSerializer>("icon");
    RegisterSerializer<RigidBodySerializer>("rigidBody");
    RegisterSerializer<ColliderSerializer>("collider");
    RegisterSerializer<JointSerializer>("joint");
    RegisterSerializer<UISerializer>("ui");
    //RegisterSerializer<HierarchySerializer>("hierarchy");
}