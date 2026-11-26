#pragma once

#include "Forge/Scene/Transform.h"
#include "Forge/Renderer/Mesh.h"
#include <cstdint>
#include <memory>
#include <string>
#include <glm/glm.hpp>

namespace Forge {

    class Script;

    struct Entity {
        uint32_t Id = 0;
        uint32_t ParentId = 0;
        std::string Name = "Entity";
        MeshType Shape = MeshType::Cube;
        Transform TransformData;
        glm::vec3 Color{ 0.8f, 0.8f, 0.8f };
        bool Visible = true;
        std::string MeshPath;
        std::string TexturePath;

        // Physics
        bool PhysicsEnabled = false;
        bool IsStatic       = false;
        bool IsTrigger      = false;
        float Bounciness    = 0.35f;
        glm::vec3 Velocity{ 0.0f, 0.0f, 0.0f };

        // Native C++ Scripting
        std::string ScriptName;
        std::shared_ptr<Script> ScriptInstance;

        // Point Light
        bool IsPointLight    = false;
        glm::vec3 LightColor { 1.0f, 0.9f, 0.7f };
        float LightIntensity = 2.0f;
        float LightRange     = 10.0f;
    };

}
