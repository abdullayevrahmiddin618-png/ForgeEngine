#pragma once

#include "Forge/Renderer/Texture.h"
#include <algorithm>
#include <imgui.h>
#include <memory>
#include <string>
#include <unordered_map>
#include <glm/glm.hpp>

namespace Forge {

    enum class UIAnchor {
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight,
        Center
    };

    class UICanvas {
    public:
        static void DrawRect(UIAnchor anchor, const glm::vec2& offset, const glm::vec2& size,
                             const glm::vec4& color, float rounding = 0.0f) {
            ImVec2 pos = ResolveAnchor(anchor, offset, size);
            ImDrawList* dl = ImGui::GetForegroundDrawList();
            dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), ToImU32(color), rounding);
        }

        static void DrawBar(UIAnchor anchor, const glm::vec2& offset, const glm::vec2& size,
                            float progress, const glm::vec4& fillColor,
                            const glm::vec4& bgColor = { 0.10f, 0.12f, 0.15f, 0.85f },
                            float rounding = 4.0f) {
            float p = std::clamp(progress, 0.0f, 1.0f);
            ImVec2 pos = ResolveAnchor(anchor, offset, size);
            ImDrawList* dl = ImGui::GetForegroundDrawList();
            dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), ToImU32(bgColor), rounding);
            if (p > 0.001f) {
                dl->AddRectFilled(pos, ImVec2(pos.x + size.x * p, pos.y + size.y), ToImU32(fillColor), rounding);
            }
        }

        static void DrawText(UIAnchor anchor, const glm::vec2& offset, const std::string& text,
                             const glm::vec4& color = { 1.0f, 1.0f, 1.0f, 1.0f }, float scale = 1.0f) {
            ImFont* font = ImGui::GetFont();
            float fontSize = ImGui::GetFontSize() * scale;
            ImVec2 textSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, text.c_str());
            ImVec2 pos = ResolveAnchor(anchor, offset, { textSize.x, textSize.y });

            ImDrawList* dl = ImGui::GetForegroundDrawList();
            dl->AddText(font, fontSize, ImVec2(pos.x + 1.0f, pos.y + 1.0f), IM_COL32(0, 0, 0, 170), text.c_str());
            dl->AddText(font, fontSize, pos, ToImU32(color), text.c_str());
        }

        static void DrawImage(UIAnchor anchor, const glm::vec2& offset, const glm::vec2& size,
                              const std::string& imagePath, const glm::vec4& tint = { 1.0f, 1.0f, 1.0f, 1.0f }) {
            if (imagePath.empty()) return;
            auto& cache = GetTextureCache();
            auto it = cache.find(imagePath);
            if (it == cache.end()) {
                auto tex = std::make_unique<Texture>(imagePath);
                if (tex->GetWidth() == 0) tex.reset();
                it = cache.emplace(imagePath, std::move(tex)).first;
            }
            if (!it->second) return;

            ImVec2 pos = ResolveAnchor(anchor, offset, size);
            ImDrawList* dl = ImGui::GetForegroundDrawList();
            dl->AddImage(
                static_cast<ImTextureID>(static_cast<uintptr_t>(it->second->GetRendererID())),
                pos, ImVec2(pos.x + size.x, pos.y + size.y),
                ImVec2(0, 1), ImVec2(1, 0), ToImU32(tint)
            );
        }

    private:
        static ImVec2 ResolveAnchor(UIAnchor anchor, const glm::vec2& offset, const glm::vec2& size) {
            ImGuiViewport* vp = ImGui::GetMainViewport();
            ImVec2 origin = vp->Pos;
            ImVec2 screen = vp->Size;

            switch (anchor) {
                case UIAnchor::TopLeft:
                    return ImVec2(origin.x + offset.x, origin.y + offset.y);
                case UIAnchor::TopRight:
                    return ImVec2(origin.x + screen.x - size.x - offset.x, origin.y + offset.y);
                case UIAnchor::BottomLeft:
                    return ImVec2(origin.x + offset.x, origin.y + screen.y - size.y - offset.y);
                case UIAnchor::BottomRight:
                    return ImVec2(origin.x + screen.x - size.x - offset.x, origin.y + screen.y - size.y - offset.y);
                case UIAnchor::Center:
                default:
                    return ImVec2(origin.x + (screen.x - size.x) * 0.5f + offset.x,
                                  origin.y + (screen.y - size.y) * 0.5f + offset.y);
            }
        }

        static ImU32 ToImU32(const glm::vec4& c) {
            return ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, c.w));
        }

        static std::unordered_map<std::string, std::unique_ptr<Texture>>& GetTextureCache() {
            static std::unordered_map<std::string, std::unique_ptr<Texture>> cache;
            return cache;
        }
    };

}
