#pragma once

#include <nlohmann/json.hpp>

#include "resource/material/MaterialManager.h"
#include "resource/material/Material.h"

using json = nlohmann::json;

class SceneMaterialSerializer {
public:
    static json Serialize(const MaterialManager *materialManager);

    static void Deserialize(MaterialManager *materialManager, const json &data);
};