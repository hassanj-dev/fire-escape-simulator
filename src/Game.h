// Game.h
// Phase 3: Game class + State Machine
// Concepts: enum class, Encapsulation (state private), poora main loop class ke andar
#pragma once
#include "raylib.h"
#include "Player.h"

// enum class: har state ka naam GameState:: ke saath likhna paray ga (GameState::MENU)
enum class GameState { MENU, PLAYING, WIN, LOSE };

class Game {
private:
    GameState state;     // private: bahar se koi seedha state nahi badal sakta
    bool running;        // false hote hi loop band
    Player player;
    Camera3D camera;

    // Har frame: pehle Update (hisaab), phir Draw (tasveer)
    void Update(float dt);
    void Draw();

    // Har state ka apna Update
    void UpdateMenu();
    void UpdatePlaying(float dt);
    void UpdateEndScreen();      // WIN aur LOSE dono ke liye

    // Playing state ki drawing (Menu/Win/Lose ki drawing Screens mein hai)
    void DrawPlaying();

    void StartNewGame();

public:
    Game();                      // window kholta hai
    ~Game();                     // window band karta hai

    // Game ki copy banana mana hai (window ki do copies ka koi matlab nahi)
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void Run();                  // poora game loop
};