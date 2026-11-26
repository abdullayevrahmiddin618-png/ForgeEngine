#pragma once

#include "Forge/Scene/Entity.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>
#include <glm/glm.hpp>

namespace Forge {

    class Scene {
    public:
        Entity& CreateEntity(const std::string& name = "Cube", uint32_t parentId = 0) {
            Entity e{ m_NextId++, parentId, name };
            m_Entities.push_back(std::move(e));
            return m_Entities.back();
        }

        Entity* FindById(uint32_t id) {
            if (id == 0) return nullptr;
            for (auto& e : m_Entities) {
                if (e.Id == id) return &e;
            }
            return nullptr;
        }

        const Entity* FindById(uint32_t id) const {
            if (id == 0) return nullptr;
            for (const auto& e : m_Entities) {
                if (e.Id == id) return &e;
            }
            return nullptr;
        }

        glm::mat4 GetWorldMatrix(const Entity& entity) const {
            glm::mat4 mat = entity.TransformData.GetModelMatrix();
            uint32_t pid = entity.ParentId;
            int guard = 0;
            while (pid != 0 && guard++ < 64) {
                const Entity* parent = FindById(pid);
                if (!parent) break;
                mat = parent->TransformData.GetModelMatrix() * mat;
                pid = parent->ParentId;
            }
            return mat;
        }

        void RemoveEntity(size_t index) {
            if (index >= m_Entities.size()) return;
            uint32_t targetId = m_Entities[index].Id;
            m_Entities.erase(m_Entities.begin() + static_cast<std::ptrdiff_t>(index));

            // Remove children recursively
            bool removed = true;
            while (removed) {
                removed = false;
                for (size_t i = 0; i < m_Entities.size(); ++i) {
                    if (m_Entities[i].ParentId != 0 && FindById(m_Entities[i].ParentId) == nullptr) {
                        m_Entities.erase(m_Entities.begin() + static_cast<std::ptrdiff_t>(i));
                        removed = true;
                        break;
                    }
                }
            }
            (void)targetId;
        }

        void SyncNextId() {
            uint32_t maxId = 0;
            for (auto& e : m_Entities) {
                if (e.Id == 0) e.Id = ++maxId;
                else maxId = std::max(maxId, e.Id);
            }
            m_NextId = maxId + 1;
        }

        std::vector<Entity>& GetEntities() { return m_Entities; }
        const std::vector<Entity>& GetEntities() const { return m_Entities; }

    private:
        std::vector<Entity> m_Entities;
        uint32_t m_NextId = 1;
    };

}
