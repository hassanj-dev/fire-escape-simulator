// HUD.cpp
#include "HUD.h"
#include "Player.h"
#include "ScoreManager.h"
#include "raylib.h"
#include <cmath>

void HUD::Draw(const Player& player,
               const ScoreManager& scores,
               float timeLeft,
               const std::string& holdingText,
               int rescued,
               int total) const
{
    DrawHealthBar(player);
    DrawTimer(timeLeft);
    DrawInfo(scores, holdingText);
    DrawRescued(rescued, total);
}

// Health bar: peeche gehri patti, upar rang wali patti jo health ke hisaab se chhoti hoti hai
void HUD::DrawHealthBar(const Player& player) const {
    const int x = 10, y = 10, w = 260, h = 26;

    float maxHealth = player.GetMaxHealth();                  // const function, isliye chal sakta hai
    float fraction  = (maxHealth > 0.0f) ? player.GetHealth() / maxHealth : 0.0f;
    if (fraction < 0.0f) fraction = 0.0f;
    if (fraction > 1.0f) fraction = 1.0f;

    Color fill = RED;
    if (fraction > 0.6f)      fill = GREEN;
    else if (fraction > 0.3f) fill = ORANGE;

    DrawRectangle(x, y, w, h, DARKGRAY);                      // peeche ki patti
    DrawRectangle(x, y, (int)(w * fraction), h, fill);        // health wali patti
    DrawRectangleLines(x, y, w, h, BLACK);                    // kinara

    DrawText(TextFormat("HP %.0f / %.0f", player.GetHealth(), maxHealth), x + 8, y + 4, 18, WHITE);
}

// Timer: beech mein upar, mm:ss. 15 second se kam reh jayein to laal.
void HUD::DrawTimer(float timeLeft) const {
    int total = (int)std::ceil(timeLeft);
    if (total < 0) total = 0;

    const char* text = TextFormat("%02d:%02d", total / 60, total % 60);
    Color color = (timeLeft < 15.0f) ? RED : DARKGRAY;

    const int size = 32;
    int width = MeasureText(text, size);
    DrawText(text, (GetScreenWidth() - width) / 2, 10, size, color);
}

// Baqi maloomat: best score (upar daayen), haath mein kya hai (neeche), keys (sab se neeche)
void HUD::DrawInfo(const ScoreManager& scores, const std::string& holdingText) const {
    const char* best = TextFormat("Best: %d", scores.GetHighScore());
    int bestWidth = MeasureText(best, 22);
    DrawText(best, GetScreenWidth() - bestWidth - 10, 14, 22, DARKGRAY);

    DrawText(holdingText.c_str(), 10, GetScreenHeight() - 62, 20, DARKGRAY);
    DrawText("WASD: move   E: use item   ESC: menu",
             10, GetScreenHeight() - 30, 18, GRAY);

    // Maqsad: hamesha dikhta rehta hai
    DrawText("Goal: take ALL NPCs to the green EXIT (south-west corner)", 10, 44, 18, DARKGRAY);
}

// Rescued counter: upar daayen, Best ke neeche. Sab bach jayein to hara.
void HUD::DrawRescued(int rescued, int total) const {
    const char* text = TextFormat("Rescued: %d / %d", rescued, total);
    Color color = (total > 0 && rescued == total) ? DARKGREEN : DARKGRAY;

    int width = MeasureText(text, 22);
    DrawText(text, GetScreenWidth() - width - 10, 44, 22, color);
}