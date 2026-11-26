#pragma once

#include "Forge/Scene/Scene.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>
#include <glm/glm.hpp>

namespace Forge {

    struct RaycastHit {
        bool Hit          = false;
        float Distance    = 0.0f;
        glm::vec3 Point   { 0.0f };
        glm::vec3 Normal  { 0.0f };
        Entity* HitEntity = nullptr;
    };

    class PhysicsQuery {
    public:
        static void GetAABB(const Entity& e, glm::vec3& outMin, glm::vec3& outMax) {
            glm::vec3 half = glm::abs(e.TransformData.Scale) * 0.5f;
            if (e.Shape == MeshType::Plane) half.y = 0.05f;
            outMin = e.TransformData.Position - half;
            outMax = e.TransformData.Position + half;
        }

        static bool CheckOverlap(const Entity& a, const Entity& b) {
            glm::vec3 aMin, aMax, bMin, bMax;
            GetAABB(a, aMin, aMax);
            GetAABB(b, bMin, bMax);
            return (aMin.x <= bMax.x && aMax.x >= bMin.x) &&
                   (aMin.y <= bMax.y && aMax.y >= bMin.y) &&
                   (aMin.z <= bMax.z && aMax.z >= bMin.z);
        }

        static std::vector<Entity*> GetOverlappingTriggers(Scene& scene, const Entity& target) {
            std::vector<Entity*> hits;
            for (auto& e : scene.GetEntities()) {
                if (&e == &target || !e.Visible || !e.PhysicsEnabled || !e.IsTrigger) continue;
                if (CheckOverlap(target, e)) hits.push_back(&e);
            }
            return hits;
        }

        static RaycastHit Raycast(Scene& scene, const glm::vec3& origin, const glm::vec3& direction,
                                  float maxDist = 100.0f, const Entity* ignore = nullptr, bool hitTriggers = false) {
            RaycastHit closest;
            closest.Distance = maxDist;

            float len = glm::length(direction);
            if (len < 1e-6f) return closest;
            glm::vec3 dir = direction / len;

            for (auto& e : scene.GetEntities()) {
                if (&e == ignore || !e.Visible || !e.PhysicsEnabled) continue;
                if (e.IsTrigger && !hitTriggers) continue;

                glm::vec3 bMin, bMax;
                GetAABB(e, bMin, bMax);

                float tMin = 0.0f;
                float tMax = closest.Distance;
                glm::vec3 hitNormal(0.0f);

                bool missed = false;
                for (int axis = 0; axis < 3; ++axis) {
                    if (std::abs(dir[axis]) < 1e-6f) {
                        if (origin[axis] < bMin[axis] || origin[axis] > bMax[axis]) {
                            missed = true;
                            break;
                        }
                    } else {
                        float invD = 1.0f / dir[axis];
                        float t1 = (bMin[axis] - origin[axis]) * invD;
                        float t2 = (bMax[axis] - origin[axis]) * invD;
                        float sign = -1.0f;
                        if (t1 > t2) { std::swap(t1, t2); sign = 1.0f; }

                        if (t1 > tMin) {
                            tMin = t1;
                            hitNormal = glm::vec3(0.0f);
                            hitNormal[axis] = sign;
                        }
                        tMax = std::min(tMax, t2);
                        if (tMin > tMax) { missed = true; break; }
                    }
                }

                if (!missed && tMin >= 0.0f && tMin < closest.Distance) {
                    closest.Hit       = true;
                    closest.Distance  = tMin;
                    closest.Point     = origin + dir * tMin;
                    closest.Normal    = hitNormal;
                    closest.HitEntity = &e;
                }
            }
            return closest;
        }
    };

}
