// Screens.cpp
// Owner: Abdullah
#include "Screens.h"

void Screens::DrawCenteredText(const char* text, int y, int size, Color color) const {
    int w = MeasureText(text, size);
    DrawText(text, (GetScreenWidth() - w) / 2, y, size, color);
}

bool Screens::Button(Rectangle rect, const char* text) const {
    bool hover = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleRec(rect, hover ? SKYBLUE : LIGHTGRAY);
    DrawRectangleLinesEx(rect, 2, DARKGRAY);

    int size = 24;
    int w = MeasureText(text, size);
    DrawText(text, (int)(rect.x + (rect.width - w) / 2),
                   (int)(rect.y + (rect.height - size) / 2), size, DARKGRAY);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

ScreenAction Screens::DrawMainMenu() const {
    ClearBackground(RAYWHITE);
    DrawCenteredText("FIRE ESCAPE SIMULATOR", 100, 40, MAROON);

    float cx = GetScreenWidth() / 2.0f;
    if (Button({ cx - 100, 250, 200, 50 }, "Play")) return ScreenAction::Play;
    if (Button({ cx - 100, 320, 200, 50 }, "Quit")) return ScreenAction::Quit;
    return ScreenAction::None;
}

ScreenAction Screens::DrawWinScreen(int score, int highScore) const {
    ClearBackground(RAYWHITE);
    DrawCenteredText("YOU ESCAPED!", 80, 40, DARKGREEN);
    DrawCenteredText(TextFormat("Score: %d", score), 160, 30, DARKGRAY);
    DrawCenteredText(TextFormat("High Score: %d", highScore), 200, 30, DARKGRAY);
    if (score >= highScore && score > 0)
        DrawCenteredText("New High Score!", 245, 24, ORANGE);

    float cx = GetScreenWidth() / 2.0f;
    if (Button({ cx - 100, 300, 200, 50 }, "Play Again")) return ScreenAction::Retry;
    if (Button({ cx - 100, 370, 200, 50 }, "Main Menu"))  return ScreenAction::Menu;
    return ScreenAction::None;
}

ScreenAction Screens::DrawLoseScreen() const {
    ClearBackground(RAYWHITE);
    DrawCenteredText("YOU LOST", 100, 40, RED);
    DrawCenteredText("Health ya time khatam ho gaya", 160, 24, DARKGRAY);

    float cx = GetScreenWidth() / 2.0f;
    if (Button({ cx - 100, 250, 200, 50 }, "Retry"))     return ScreenAction::Retry;
    if (Button({ cx - 100, 320, 200, 50 }, "Main Menu")) return ScreenAction::Menu;
    return ScreenAction::None;
}