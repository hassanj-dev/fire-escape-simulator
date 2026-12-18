// Game.h
// Phase 3: Game class + State Machine
// Phase 4: Game "has-a" Building (composition)
// Phase 5: Polymorphism: vector<unique_ptr<Entity>>
// Phase 6: Items (zameen par pade) aur held (haath mein)
// Phase 7: ScoreManager (file I/O), HUD, timer
// Phase 8: integration: jeet / haar, object ki zindagi
// Phase 9: awaz (SoundManager), laal flash, aag ke qareeb dhundh
// Phase 10: PAUSED state (ESC / P)
#pragma once
#include "raylib.h"
#include "Player.h"
#include "Building.h"
#include "Item.h"
#include "HUD.h"
#include "ScoreManager.h"
#include "SoundManager.h"
#include "Screens.h"
#include <vector>
#include <memory>

// enum class: har state ka naam GameState:: ke saath likhna paray ga (GameState::MENU)
enum class GameState { MENU, PLAYING, PAUSED, WIN, LOSE };

class Game {
private:
    // OBJECT KI ZINDAGI (lifetime) KA USOOL:
    //   C++ members ko declaration ke ULTE order mein khatam karta hai.
    //   Jo object kisi doosre ko point/refer karta hai, wo us doosre ke BAAD declare hona chahiye,
    //   taake wo pehle khatam ho aur doosra us waqt tak zinda rahe:
    //     NPC      -> player, building ko point karta hai   => entities, player/building ke baad
    //     Extinguisher -> entities ko refer karta hai       => items/held, entities ke baad
    //   Order badla to dangling pointer/reference ban sakta hai.
    GameState state;     // private: bahar se koi seedha state nahi badal sakta
    bool running;        // false hote hi loop band
    Player player;       // Game ke paas ek Player hai   (has-a)
    Building building;   // Game ke paas ek Building hai (has-a)
    Camera3D camera;

    // Polymorphism: ek hi list mein Fire aur NPC
    std::vector<std::unique_ptr<Entity>> entities;
    float fireSpawnTimer;

    // Items: zameen par pade, aur ek jo player ke haath mein hai.
    // IMPORTANT: ye entities ke BAAD declare hue hain, to Game khatam hone par pehle
    // items/held khatam hote hain, phir entities. FireExtinguisher entities ka reference
    // rakhta hai, is liye entities ko us se zyada der zinda rehna hai.
    std::vector<std::unique_ptr<Item>> items;    // zameen par
    std::unique_ptr<Item> held;                  // haath mein (khali = nullptr)

    // Phase 7
    ScoreManager scores;    // score aur high score (file se load/save, andar se private)
    HUD hud;                // screen par health bar, timer wagairah (sirf drawing)
    float timeLeft;         // baqi waqt (seconds), khatam ho to LOSE
    LoseReason loseReason = LoseReason::Health;   // Lose screen ke message ke liye

    bool skipScreenInput;   // state badalne wale frame mein screen ka input ignore karo

    // Phase 9: awaz aur screen ke asraat
    SoundManager sounds;    // awazein (file na mile to chup)
    float damageFlash;      // laal flash ki shiddat (0 = nahi)
    float lastHealth;       // pichli frame ki health (girne par flash)
    float nearestFireDist;  // sab se qareeb aag ka faasla (dhundh aur crackle ke liye)
    float stepTimer;        // qadmon ki awaz ke darmiyan waqt

    // Har frame: pehle Update (hisaab), phir Draw (tasveer)
    void Update(float dt);
    void Draw();

    void UpdatePlaying(float dt);
    void MovePlayer(float dt);   // Player ko hilao, lekin deewar se guzarne na do
    void UpdateItems();          // uthana aur E se use karna
    bool CheckWin() const;       // player aur bachaye jane wale sab exit mein?
    void RemoveFinished();       // bujhi aag aur use ho chuke items hatao
    void SpawnFire();            // naya Fire kisi khali jagah par
    void DrawPlaying();

    void StartNewGame();

public:
    Game();                      // window kholta hai
    ~Game();                     // window band karta hai

    // Game ki copy banana mana hai (window ki do copies ka koi matlab nahi,
    // aur NPC/Extinguisher ke paas Game ke members ke raaste hain jo copy se toot jate)
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void Run();                  // poora game loop
};