// Screens.cpp
#include "Screens.h"
#include "raylib.h"

// Helper: text ko screen ke beech (left-right) mein likhta hai.
// static = ye function sirf isi file ke andar nazar aata hai.
static void DrawCentered(const char* text, int y, int fontSize, Color color) {
    int width = MeasureText(text, fontSize);
    DrawText(text, (GetScreenWidth() - width) / 2, y, fontSize, color);
}

static void FillScreen(Color color) {
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), color);
}

void Screens::DrawMenu() {
    FillScreen(DARKBLUE);
    DrawCentered("FIRE ESCAPE SIMULATOR", 220, 50, WHITE);
    DrawCentered("Press ENTER to play", 340, 28, GOLD);
    DrawCentered("Press ESC to quit", 390, 22, LIGHTGRAY);
}

void Screens::DrawWin() {
    FillScreen(DARKGREEN);
    DrawCentered("YOU ESCAPED!", 240, 56, WHITE);
    DrawCentered("Press ENTER to go back to menu", 350, 24, LIGHTGRAY);
}

void Screens::DrawLose() {
    FillScreen(MAROON);
    DrawCentered("GAME OVER", 240, 56, WHITE);
    DrawCentered("Press ENTER to go back to menu", 350, 24, LIGHTGRAY);
}