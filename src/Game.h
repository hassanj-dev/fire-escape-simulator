// Game.h
// Phase 3: Game class + State Machine
// Phase 4: Game "has-a" Building (composition)
// Phase 5: Polymorphism: vector<unique_ptr<Entity>>
#pragma once
#include "raylib.h"
#include "Player.h"
#include "Building.h"
#include <vector>
#include <memory>

// enum class: har state ka naam GameState:: ke saath likhna paray ga (GameState::MENU)
enum class GameState { MENU, PLAYING, WIN, LOSE };

class Game {
private:
    GameState state;     // private: bahar se koi seedha state nahi badal sakta
    bool running;        // false hote hi loop band
    Player player;       // Game ke paas ek Player hai   (has-a)
    Building building;   // Game ke paas ek Building hai (has-a)
    Camera3D camera;

    // Polymorphism: ek hi list mein Fire aur NPC (alag alag type, ek hi base pointer type)
    // unique_ptr: har object ka akela malik. Vector khatam ya clear ho to sab apne aap delete.
    std::vector<std::unique_ptr<Entity>> entities;
    float fireSpawnTimer;

    // Score ka data
    int  score;
    int  highScore;
    bool newRecord;
    bool skipScreenInput;   // state badalne wale frame mein screen ka input ignore karo

    // Har frame: pehle Update (hisaab), phir Draw (tasveer)
    void Update(float dt);
    void Draw();

    void UpdatePlaying(float dt);
    void MovePlayer(float dt);   // Player ko hilao, lekin deewar se guzarne na do
    void SpawnFire();            // naya Fire kisi khali jagah par
    void DrawPlaying();

    void StartNewGame();

public:
    Game();                      // window kholta hai
    ~Game();                     // window band karta hai

    // Game ki copy banana mana hai (window ki do copies ka koi matlab nahi,
    // aur NPC ke paas player ka pointer hai jo copy se toot jata)
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void Run();                  // poora game loop
};