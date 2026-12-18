// HUD.cpp
#include "HUD.h"
#include "Player.h"
#include "ScoreManager.h"
#include "raylib.h"
#include <cmath>

// Safed text + halka kala saya: road, ghaas aur wood teeno par parha jaye
static void DrawTextShadow(const char* text, int x, int y, int size, Color color) {
    DrawText(text, x + 2, y + 2, size, { 0, 0, 0, 170 });
    DrawText(text, x, y, size, color);
}

void HUD::Draw(const Player& player,
               const ScoreManager& scores,
               float timeLeft,
               const std::string& holdingText,
               int rescued,
               int total,
               int dead) const
{
    DrawHealthBar(player);
    DrawTimer(timeLeft);
    DrawInfo(scores, holdingText);
    DrawRescued(rescued, total, dead);
}

void HUD::DrawHealthBar(const Player& player) const {
    const int x = 10, y = 10, w = 260, h = 26;

    float maxHealth = player.GetMaxHealth();
    float fraction  = (maxHealth > 0.0f) ? player.GetHealth() / maxHealth : 0.0f;
    if (fraction < 0.0f) fraction = 0.0f;
    if (fraction > 1.0f) fraction = 1.0f;

    Color fill = RED;
    if (fraction > 0.6f)      fill = GREEN;
    else if (fraction > 0.3f) fill = ORANGE;

    DrawRectangle(x, y, w, h, DARKGRAY);
    DrawRectangle(x, y, (int)(w * fraction), h, fill);
    DrawRectangleLines(x, y, w, h, BLACK);

    DrawTextShadow(TextFormat("HP %.0f / %.0f", player.GetHealth(), maxHealth), x + 8, y + 4, 18, WHITE);
}

void HUD::DrawTimer(float timeLeft) const {
    int total = (int)std::ceil(timeLeft);
    if (total < 0) total = 0;

    const char* text = TextFormat("%02d:%02d", total / 60, total % 60);
    Color color = (timeLeft < 15.0f) ? Color{ 255, 90, 90, 255 } : WHITE;

    const int size = 32;
    int width = MeasureText(text, size);
    DrawTextShadow(text, (GetScreenWidth() - width) / 2, 10, size, color);
}

void HUD::DrawInfo(const ScoreManager& scores, const std::string& holdingText) const {
    const char* best = TextFormat("Best: %d", scores.GetHighScore());
    int bestWidth = MeasureText(best, 22);
    DrawTextShadow(best, GetScreenWidth() - bestWidth - 10, 14, 22, WHITE);

    DrawTextShadow(holdingText.c_str(), 10, GetScreenHeight() - 62, 20, WHITE);
    DrawTextShadow("WASD: move   E: use item   ESC: menu",
                   10, GetScreenHeight() - 30, 18, WHITE);

    DrawTextShadow("Goal: take ALL NPCs to the green EXIT (south-east corner)", 10, 44, 18, WHITE);
}

void HUD::DrawRescued(int rescued, int total, int dead) const {
    const char* text = TextFormat("Rescued: %d / %d", rescued, total);
    Color color = (total > 0 && rescued == total) ? Color{ 90, 255, 120, 255 } : WHITE;

    int width = MeasureText(text, 22);
    DrawTextShadow(text, GetScreenWidth() - width - 10, 44, 22, color);

    if (dead > 0) {
        const char* lost = TextFormat("Lost: %d", dead);
        int lw = MeasureText(lost, 20);
        DrawTextShadow(lost, GetScreenWidth() - lw - 10, 72, 20, { 255, 110, 110, 255 });
    }
}