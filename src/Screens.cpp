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

// Helper: button draw karta hai, click hone par true return karta hai.
static bool Button(Rectangle rect, const char* text) {
    bool hover = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleRec(rect, hover ? SKYBLUE : LIGHTGRAY);
    DrawRectangleLinesEx(rect, 2, DARKGRAY);

    int size = 24;
    int w = MeasureText(text, size);
    DrawText(text, (int)(rect.x + (rect.width - w) / 2),
                   (int)(rect.y + (rect.height - size) / 2), size, DARKGRAY);

    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

ScreenAction Screens::DrawMenu() {
    FillScreen(DARKBLUE);
    DrawCentered("FIRE ESCAPE SIMULATOR", 120, 50, WHITE);
    DrawCentered("Click a button or press ENTER / ESC", 190, 22, GOLD);

    float cx = GetScreenWidth() / 2.0f;
    if (Button({ cx - 100, 280, 200, 50 }, "Play") || IsKeyPressed(KEY_ENTER))
        return ScreenAction::Play;
    if (Button({ cx - 100, 350, 200, 50 }, "Quit") || IsKeyPressed(KEY_ESCAPE))
        return ScreenAction::Quit;
    return ScreenAction::None;
}

ScreenAction Screens::DrawWin(int score, int highScore, bool newRecord) {
    FillScreen(DARKGREEN);
    DrawCentered("YOU ESCAPED!", 80, 56, WHITE);
    DrawCentered(TextFormat("Score: %d", score), 170, 30, RAYWHITE);
    DrawCentered(TextFormat("High Score: %d", highScore), 210, 30, RAYWHITE);
    if (newRecord)
        DrawCentered("New High Score!", 255, 24, GOLD);

    float cx = GetScreenWidth() / 2.0f;
    if (Button({ cx - 100, 310, 200, 50 }, "Play Again") || IsKeyPressed(KEY_R))
        return ScreenAction::Retry;
    if (Button({ cx - 100, 380, 200, 50 }, "Main Menu") || IsKeyPressed(KEY_ENTER))
        return ScreenAction::Menu;
    return ScreenAction::None;
}

ScreenAction Screens::DrawLose(LoseReason reason) {
    FillScreen(MAROON);
    DrawCentered("GAME OVER", 100, 56, WHITE);
    const char* message = (reason == LoseReason::Health) ? "You ran out of health!" : "Time is up!";
    DrawCentered(message, 170, 24, LIGHTGRAY);

    float cx = GetScreenWidth() / 2.0f;
    if (Button({ cx - 100, 260, 200, 50 }, "Retry") || IsKeyPressed(KEY_R))
        return ScreenAction::Retry;
    if (Button({ cx - 100, 330, 200, 50 }, "Main Menu") || IsKeyPressed(KEY_ENTER))
        return ScreenAction::Menu;
    return ScreenAction::None;
}

ScreenAction Screens::DrawPause() {
    FillScreen({ 0, 0, 0, 150 });                  // aadha kala parda, peechay ki game nazar aati rahe
    DrawCentered("PAUSED", 140, 56, WHITE);
    DrawCentered("ESC / P: resume    R: restart    M: menu", 215, 22, LIGHTGRAY);

    float cx = GetScreenWidth() / 2.0f;
    if (Button({ cx - 100, 280, 200, 50 }, "Resume") || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P))
        return ScreenAction::Resume;
    if (Button({ cx - 100, 350, 200, 50 }, "Restart") || IsKeyPressed(KEY_R))
        return ScreenAction::Retry;
    if (Button({ cx - 100, 420, 200, 50 }, "Main Menu") || IsKeyPressed(KEY_M))
        return ScreenAction::Menu;
    return ScreenAction::None;
}