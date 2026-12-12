// Game.cpp
// Phase 3: Game class + State Machine
#include "Game.h"
#include "Screens.h"

static const int SCREEN_WIDTH  = 1000;
static const int SCREEN_HEIGHT = 700;

Game::Game() : state(GameState::MENU), running(true), player(), camera() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Fire Escape Simulator");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);        // ESC window band na kare, ESC hum khud sambhalein ge

    camera.position   = {0.0f, 12.0f, 12.0f};
    camera.target     = {0.0f, 0.0f, 0.0f};
    camera.up         = {0.0f, 1.0f, 0.0f};
    camera.fovy       = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

Game::~Game() {
    CloseWindow();
}

// ---------------------------------------------------------------------
// Main loop (pehle main.cpp mein tha, ab class ke andar)
// ---------------------------------------------------------------------
void Game::Run() {
    while (running && !WindowShouldClose()) {
        float dt = GetFrameTime();
        Update(dt);
        Draw();
    }
}

// ---------------------------------------------------------------------
// State machine: switch se har state ka alag Update / Draw
// ---------------------------------------------------------------------
void Game::Update(float dt) {
    switch (state) {
        case GameState::MENU:    UpdateMenu();       break;
        case GameState::PLAYING: UpdatePlaying(dt);  break;
        case GameState::WIN:
        case GameState::LOSE:    UpdateEndScreen();  break;
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    switch (state) {
        case GameState::MENU:    Screens::DrawMenu(); break;
        case GameState::PLAYING: DrawPlaying();       break;
        case GameState::WIN:     Screens::DrawWin();  break;
        case GameState::LOSE:    Screens::DrawLose(); break;
    }

    EndDrawing();
}

// ---------------------------------------------------------------------
// MENU
// ---------------------------------------------------------------------
void Game::UpdateMenu() {
    if (IsKeyPressed(KEY_ENTER)) {
        StartNewGame();
        state = GameState::PLAYING;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        running = false;         // menu se ESC = game band
    }
}

void Game::StartNewGame() {
    player.Reset();              // health aur position wapas shuru ki
}

// ---------------------------------------------------------------------
// PLAYING
// ---------------------------------------------------------------------
void Game::UpdatePlaying(float dt) {
    player.Update(dt);           // WASD

    // Placeholder keys (baad mein asal game logic aayegi)
    if (IsKeyPressed(KEY_ONE)) state = GameState::WIN;
    if (IsKeyPressed(KEY_TWO)) state = GameState::LOSE;
    if (IsKeyPressed(KEY_H))   player.TakeDamage(25.0f);   // health sirf function se badalti hai

    if (player.IsDead())       state = GameState::LOSE;
    if (IsKeyPressed(KEY_ESCAPE)) state = GameState::MENU;
}

void Game::DrawPlaying() {
    BeginMode3D(camera);
        DrawGrid(20, 1.0f);
        player.Draw();
    EndMode3D();

    DrawText("WASD: move   H: damage   1: win   2: lose   ESC: menu", 10, 10, 20, DARKGRAY);
    DrawText(TextFormat("Health: %.0f / %.0f", player.GetHealth(), player.GetMaxHealth()),
             10, 40, 20, MAROON);
}

// ---------------------------------------------------------------------
// WIN / LOSE
// ---------------------------------------------------------------------
void Game::UpdateEndScreen() {
    if (IsKeyPressed(KEY_ENTER)) {
        state = GameState::MENU;
    }
}