//
// Created by Elise Li on 2026/8/16.
//

#include "InteractionSystem.h"
#include "game/Game.h"
#include "systems/Renderer/Renderer.h"
#include "systems/Renderer/CharMapping.h"
#include <algorithm>

namespace
{
    constexpr float kInteractRange = 0.15f;
}

void InteractionSystem::update(Game& game)
{
    nearbyEntity = nullptr;
    float closestDistSq = kInteractRange * kInteractRange;
    for (auto& e : game.entities)
    {
        if (e.iWidth == 0 || e.iHeight == 0) continue;
        float dx = (e.x + e.iX) - (game.player.x + game.player.cX);
        float dy = (e.y + e.iY) - (game.player.y + game.player.cY);
        float distSq = dx * dx + dy * dy;
        if (distSq < closestDistSq)
        {
            closestDistSq = distSq;
            nearbyEntity = &e;
        }
    }
}

void InteractionSystem::showKnockPrompt(Game& game) const
{
    float windowWidthPx = static_cast<float>(GetScreenWidth());
    float windowHeightPx = static_cast<float>(GetScreenHeight());
    float pxPerGameUnit = std::min(windowWidthPx, windowHeightPx) / 2 * game.kZoom;
    constexpr float promptCharSizePx = 0.05f;
    constexpr float promptCharGapPx = 0.018f;
    const std::string promptText = "knock";

    Entity* target = nearbyEntity;
    Vector2 promptScreenPos = Renderer::WorldToScreen(target->x - 0.025f, target->y - 0.07f, game.player, game.camera);
    float charSizePx = promptCharSizePx * pxPerGameUnit;
    float charGapPx = promptCharGapPx * pxPerGameUnit;
    float textWidthPx = static_cast<float>(promptText.size()) * charGapPx;
    Sprite* charsSprite = game.spriteManager.getSprite(game.charsSpriteSheetId);
    CharMapping::DrawText(*charsSprite, promptText, promptScreenPos.x - textWidthPx / 2, promptScreenPos.y, charSizePx, charGapPx);
}

void InteractionSystem::showManholeCoverPrompt(Game& game) const
{
    float windowWidthPx = static_cast<float>(GetScreenWidth());
    float windowHeightPx = static_cast<float>(GetScreenHeight());
    float pxPerGameUnit = std::min(windowWidthPx, windowHeightPx) / 2 * game.kZoom;
    constexpr float promptCharSizePx = 0.05f;
    constexpr float promptCharGapPx = 0.018f;
    const std::string promptText = "manhole cover";

    Entity* target = nearbyEntity;
    Vector2 promptScreenPos = Renderer::WorldToScreen(target->x, target->y - 0.08f, game.player, game.camera);
    float charSizePx = promptCharSizePx * pxPerGameUnit;
    float charGapPx = promptCharGapPx * pxPerGameUnit;
    float textWidthPx = static_cast<float>(promptText.size()) * charGapPx;
    Sprite* charsSprite = game.spriteManager.getSprite(game.charsSpriteSheetId);
    CharMapping::DrawText(*charsSprite, promptText, promptScreenPos.x - textWidthPx / 2, promptScreenPos.y, charSizePx, charGapPx);
}
