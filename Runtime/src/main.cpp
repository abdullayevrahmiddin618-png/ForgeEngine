#include <Forge/Forge.h>
#include "Editor/SceneSerializer.h"
#include "Scripts/PlayerScript.h"
#include <algorithm>
#include <memory>

class GameApp : public Forge::Application {
public:
    GameApp()
        : Forge::Application({ "ForgeEngine Game", 1280, 720 }),
          m_Camera(45.0f, 1280.0f / 720.0f, 0.1f, 100.0f) {}

    void OnInit() override {
        FE_INFO("Starting ForgeEngine Standalone Runtime...");
        Forge::ScriptRegistry::Register<PlayerScript>("PlayerScript");

        m_Camera.SetPosition({ 0.0f, 3.0f, 7.0f });
        m_Camera.SetRotation(-90.0f, -20.0f);
        m_SceneRenderer = std::make_unique<Forge::SceneRenderer>();

        if (!SceneSerializer::Load("scene.forge", m_Scene, m_World)) {
            FE_WARN("'scene.forge' not found. Loading fallback scene...");
            SetupFallbackScene();
        }

        for (auto& entity : m_Scene.GetEntities()) {
            if (!entity.ScriptName.empty()) {
                entity.ScriptInstance = Forge::ScriptRegistry::Create(entity.ScriptName);
                if (entity.ScriptInstance) {
                    entity.ScriptInstance->Bind(&entity, &m_Scene, &m_Camera);
                    entity.ScriptInstance->OnCreate();
                }
            }
        }
    }

    void OnUpdate(float dt) override {
        if (Forge::Input::IsKeyPressed(Forge::Key::Escape)) {
            Close();
        }

        static float physicsAcc = 0.0f;
        constexpr float fixedDt = 1.0f / 60.0f;
        float clampedDt = std::min(dt, 0.1f);

        for (auto& entity : m_Scene.GetEntities()) {
            if (entity.ScriptInstance) {
                entity.ScriptInstance->OnUpdate(clampedDt);
            }
        }

        physicsAcc += clampedDt;
        while (physicsAcc >= fixedDt) {
            Forge::PhysicsWorld::Step(m_Scene, fixedDt);
            physicsAcc -= fixedDt;
        }

        m_SceneRenderer->Render(m_Scene, m_Camera, m_World, false);
    }

    void OnImGuiRender() override {
        for (auto& entity : m_Scene.GetEntities()) {
            if (entity.ScriptInstance) {
                entity.ScriptInstance->OnGUI();
            }
        }
    }

    void OnShutdown() override {
        for (auto& entity : m_Scene.GetEntities()) {
            if (entity.ScriptInstance) {
                entity.ScriptInstance->OnDestroy();
                entity.ScriptInstance.reset();
            }
        }
        m_SceneRenderer.reset();
    }

private:
    void SetupFallbackScene() {
        auto& floor = m_Scene.CreateEntity("Floor");
        floor.Shape                  = Forge::MeshType::Plane;
        floor.TransformData.Position = { 0.0f, -0.5f, 0.0f };
        floor.TransformData.Scale    = { 14.0f, 1.0f, 14.0f };
        floor.Color                  = { 0.45f, 0.50f, 0.55f };
        floor.PhysicsEnabled         = true;
        floor.IsStatic               = true;

        auto& player = m_Scene.CreateEntity("Player");
        player.Shape                  = Forge::MeshType::Cube;
        player.TransformData.Position = { 0.0f, 1.5f, 0.0f };
        player.Color                  = { 0.25f, 0.78f, 0.96f };
        player.PhysicsEnabled         = true;
        player.ScriptName             = "PlayerScript";
    }

    Forge::Scene m_Scene;
    Forge::Camera m_Camera;
    WorldSettings m_World;
    std::unique_ptr<Forge::SceneRenderer> m_SceneRenderer;
};

int main() {
    GameApp app;
    app.Run();
    return 0;
}
