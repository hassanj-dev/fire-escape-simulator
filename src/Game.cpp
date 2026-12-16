// Game.cpp
// Phase 3: Game class + State Machine
// Phase 4: Building (composition) aur deewaron se takrao
// Phase 5: Polymorphism (Fire, NPC ek hi loop se)
// Phase 6: Items (FirstAidKit, FireExtinguisher)
// Phase 7: HUD, ScoreManager (highscore.txt), countdown timer
// Phase 8: asal jeet/haar, placeholder keys sirf DEBUG mein
// Phase 9: kai NPC, rescued counter, naqsha file se, camera player ke saath,
//          particle aag, character models, awaz, laal flash, dhundh
#include "Game.h"
#include "Screens.h"
#include "Fire.h"
#include "NPC.h"
#include "FirstAidKit.h"
#include "FireExtinguisher.h"
#include "ParticleSystem.h"
#include <algorithm>
#include <cmath>
#include <string>

static const int   SCREEN_WIDTH   = 1000;
static const int   SCREEN_HEIGHT  = 700;
static const float FIRE_SPAWN_EVERY = 8.0f;   // seconds
static const float PICKUP_RADIUS    = 1.0f;   // itne qareeb aane par item chhu liya
static const float GAME_TIME        = 150.0f; // seconds, khatam to LOSE (bara naqsha, zyada waqt)

// Camera player se is faasle par rehta hai (upar aur peechay)
static const float CAMERA_HEIGHT    = 22.0f;
static const float CAMERA_BACK      = 14.0f;

// Asraat (effects)
static const float FOG_START_DIST   = 6.0f;   // is faasle se aag ke qareeb dhundh shuru
static const float FOG_MAX_ALPHA    = 120.0f; // bilkul qareeb dhundh kitni gehri (0-255)
static const float FLASH_START      = 0.40f;  // damage par laal flash ki shiddat
static const float FLASH_FADE       = 1.2f;   // flash kitni tezi se khatam ho
static const float STEP_INTERVAL    = 0.38f;  // qadmon ki awaz ke darmiyan seconds

// true karne par testing ke liye cheat keys chalti hain: H (damage), 1 (foran jeet), 2 (foran haar)
static const bool  DEBUG_KEYS       = false;

// Member initializer list ka order wohi hona chahiye jo Game.h mein declaration ka order hai
Game::Game()
    : state(GameState::MENU), running(true), player(), building(), camera(),
      entities(), fireSpawnTimer(0.0f), items(), held(),
      scores(), hud(), timeLeft(GAME_TIME), skipScreenInput(false),
      sounds(), damageFlash(0.0f), lastHealth(100.0f), nearestFireDist(999.0f), stepTimer(0.0f)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Fire Escape Simulator");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);        // ESC window band na kare, ESC hum khud sambhalein ge

    sounds.Init();               // window ke baad (audio device ban jata hai)

    // Camera shuru mein player ki jagah par, phir UpdatePlaying isay player ke saath chalata hai
    Vector3 start = building.GetPlayerStart();
    camera.position   = {start.x, CAMERA_HEIGHT, start.z + CAMERA_BACK};
    camera.target     = {start.x, 0.0f, start.z};
    camera.up         = {0.0f, 1.0f, 0.0f};
    camera.fovy       = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

Game::~Game() {
    // Window band hone se PEHLE sab GPU/audio ki cheezein hatao
    ParticleSystem::UnloadShared();
    held.reset();                     // pehle items (extinguisher entities ko refer karta hai)
    items.clear();
    entities.clear();                 // NPC ke models yahan unload hote hain (window abhi khuli hai)
    player.UnloadVisuals();
    building.UnloadTextures();
    sounds.Unload();
    CloseWindow();
}

// ---------------------------------------------------------------------
// Main loop
// ---------------------------------------------------------------------
void Game::Run() {
    while (running && !WindowShouldClose()) {
        float dt = GetFrameTime();
        Update(dt);
        Draw();
    }
}

// ---------------------------------------------------------------------
// State machine
// ---------------------------------------------------------------------
void Game::Update(float dt) {
    switch (state) {
        case GameState::MENU:
        case GameState::WIN:
        case GameState::LOSE:
            break;                       // in ka input Screens::Draw... sambhalti hain
        case GameState::PLAYING:
            UpdatePlaying(dt);
            break;
    }

    // Alarm/crackle sirf khelte waqt chalte hain
    sounds.Update(state == GameState::PLAYING, nearestFireDist);
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // Screens draw bhi karti hain aur click/key ka action bhi wapas karti hain
    ScreenAction action = ScreenAction::None;

    switch (state) {
        case GameState::MENU:
            action = Screens::DrawMenu();
            break;
        case GameState::PLAYING:
            DrawPlaying();
            break;
        case GameState::WIN:
            action = Screens::DrawWin(scores.GetScore(), scores.GetHighScore(), scores.IsNewRecord());
            break;
        case GameState::LOSE:
            action = Screens::DrawLose();
            break;
    }

    EndDrawing();

    // Agar is frame mein Update ne state badli hai (maslan playing se ESC),
    // to screen ka action ignore karo, warna menu usi frame mein Quit kar deta.
    if (skipScreenInput) {
        skipScreenInput = false;
        return;
    }

    // Action frame ke baad handle karte hain (drawing ke beech state na badle)
    switch (action) {
        case ScreenAction::Play:
        case ScreenAction::Retry:
            StartNewGame();
            state = GameState::PLAYING;
            break;
        case ScreenAction::Menu:
            state = GameState::MENU;
            break;
        case ScreenAction::Quit:
            running = false;
            break;
        case ScreenAction::None:
            break;
    }
}

void Game::StartNewGame() {
    player.Reset();                                  // health wapas shuru ki
    player.SetPosition(building.GetPlayerStart());   // shuru ki jagah naqshe (P) se
    scores.Reset();
    timeLeft        = GAME_TIME;
    fireSpawnTimer  = 0.0f;
    damageFlash     = 0.0f;
    lastHealth      = player.GetHealth();
    nearestFireDist = 999.0f;
    stepTimer       = 0.0f;

    // Pichli game ka sab kuch hata do (unique_ptr khud delete kar dete hain)
    held.reset();
    items.clear();
    entities.clear();

    // Shuru ki aag: naqshe ke F
    for (const Vector3& pos : building.GetFireStarts()) {
        entities.push_back(std::make_unique<Fire>(pos));
    }

    // NPC: naqshe ke N. Har ek ki alag speed aur followRange (3 qisam baari baari)
    int index = 0;
    for (const Vector3& pos : building.GetNpcStarts()) {
        float npcSpeed = 3.0f + 0.5f * (float)(index % 3);    // 3.0, 3.5, 4.0
        float npcRange = 5.0f + 1.5f * (float)(index % 3);    // 5.0, 6.5, 8.0
        entities.push_back(std::make_unique<NPC>(pos, &player, &building, npcSpeed, npcRange));
        index++;
    }

    // Items: naqshe ke H aur X. Extinguisher ko entities ka reference diya jata hai (& wala, pointer nahi).
    for (const Vector3& pos : building.GetMedkitStarts()) {
        items.push_back(std::make_unique<FirstAidKit>(pos));
    }
    for (const Vector3& pos : building.GetExtinguisherStarts()) {
        items.push_back(std::make_unique<FireExtinguisher>(pos, entities));
    }
}

// ---------------------------------------------------------------------
// PLAYING
// ---------------------------------------------------------------------
void Game::UpdatePlaying(float dt) {
    // Player ko hilao (deewaron ke saath) aur dekho wo asal mein hila ya nahi (qadmon ki awaz ke liye)
    Vector3 before = player.GetPosition();
    MovePlayer(dt);
    Vector3 p = player.GetPosition();

    float movedX = p.x - before.x;
    float movedZ = p.z - before.z;
    if (movedX * movedX + movedZ * movedZ > 0.000001f) {
        stepTimer -= dt;
        if (stepTimer <= 0.0f) {
            sounds.PlayStep();
            stepTimer = STEP_INTERVAL;
        }
    } else {
        stepTimer = 0.0f;               // ruk gaye: agla qadam foran bajega
    }

    // Camera player ke saath chalta hai (bara naqsha poora screen par nahi aata)
    camera.target   = { p.x, 0.0f, p.z };
    camera.position = { p.x, CAMERA_HEIGHT, p.z + CAMERA_BACK };

    // POLYMORPHISM: ek hi loop, har entity apna kaam kare
    for (auto& e : entities) {
        e->Update(dt);
        e->InteractWith(player, dt);     // Fire damage karti hai, NPC kuch nahi karta
    }

    // Sab se qareeb aag (dhundh aur crackle ke liye). dynamic_cast poochta hai "kya ye Fire hai?"
    nearestFireDist = 999.0f;
    for (const auto& e : entities) {
        const Fire* fire = dynamic_cast<const Fire*>(e.get());
        if (fire == nullptr) continue;

        Vector3 fp = fire->GetPosition();
        float dx = fp.x - p.x;
        float dz = fp.z - p.z;
        float dist = std::sqrt(dx * dx + dz * dz);
        if (dist < nearestFireDist) nearestFireDist = dist;
    }

    // Health gir gayi? Laal flash aur chot ki awaz
    float health = player.GetHealth();
    if (health < lastHealth - 0.01f) {
        damageFlash = FLASH_START;
        sounds.PlayHurt();
    }
    lastHealth = health;
    damageFlash -= FLASH_FADE * dt;
    if (damageFlash < 0.0f) damageFlash = 0.0f;

    UpdateItems();               // uthao aur E se use karo
    RemoveFinished();            // bujhi aag aur use ho chuke items hatao

    // Har kuch seconds baad nayi aag
    fireSpawnTimer += dt;
    if (fireSpawnTimer >= FIRE_SPAWN_EVERY) {
        fireSpawnTimer = 0.0f;
        SpawnFire();
    }

    // Countdown timer
    timeLeft -= dt;
    if (timeLeft < 0.0f) timeLeft = 0.0f;

    // Natija. Tarteeb zaroori hai: pehle haar (health 0), phir jeet, phir waqt khatam.
    if (player.IsDead()) {
        state = GameState::LOSE;
    } else if (CheckWin()) {
        scores.RecordWin(player.GetHealth(), timeLeft);   // score nikalta hai, record ho to file mein save
        state = GameState::WIN;
    } else if (timeLeft <= 0.0f) {
        state = GameState::LOSE;
    }

    // Testing ke liye cheat keys (DEBUG_KEYS = true karein)
    if (DEBUG_KEYS) {
        if (IsKeyPressed(KEY_H))   player.TakeDamage(25.0f);
        if (IsKeyPressed(KEY_ONE)) {
            scores.RecordWin(player.GetHealth(), timeLeft);
            state = GameState::WIN;
        }
        if (IsKeyPressed(KEY_TWO)) state = GameState::LOSE;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        state = GameState::MENU;
        skipScreenInput = true;
    }
}

void Game::UpdateItems() {
    Vector3 p = player.GetPosition();

    // 1) Zameen par pade items: player ne chhua?
    for (size_t i = 0; i < items.size(); i++) {
        Item& item = *items[i];            // REFERENCE: item hamesha maujood hai, nullptr nahi ho sakta

        if (item.IsUsed()) continue;

        Vector3 q = item.GetPosition();
        float dx = q.x - p.x;
        float dz = q.z - p.z;
        if (dx * dx + dz * dz > PICKUP_RADIUS * PICKUP_RADIUS) continue;   // door hai

        if (item.UsedOnPickup()) {
            item.Use(player);              // FirstAidKit: foran health barhao
        } else if (!held) {                // haath khali hai? (khali unique_ptr = false)
            held = std::move(items[i]);    // malikiyat zameen ki list se haath mein
            items.erase(items.begin() + i);
            break;                         // vector badal gaya, loop yahin band
        }
    }

    // 2) Haath wala item E se chalao. Kaun sa item hai, Game ko nahi pata (polymorphism)
    if (held && IsKeyPressed(KEY_E)) {
        sounds.PlayHiss();
        held->Use(player);
    }
}

// Jeet: player exit mein ho, aur jin entities ko bachana zaroori hai (NPC) wo bhi.
// Game ko nahi pata ke wo NPC hai, wo sirf NeedsRescue() poochta hai (polymorphism).
// Kitne bhi NPC hon, ye loop sab ko check karta hai.
bool Game::CheckWin() const {
    if (!building.IsInExit(player.GetPosition())) return false;

    for (const auto& e : entities) {
        if (e->NeedsRescue() && !building.IsInExit(e->GetPosition())) {
            return false;                  // koi bachana wala abhi bahar hai
        }
    }
    return true;
}

void Game::RemoveFinished() {
    // Khatam charges wala item haath se hata do
    if (held && held->IsUsed()) held.reset();

    // erase-remove: lambda ek chhota naam-bina function hai jo har element par "shart" lagata hai.
    // remove_if pehle "hatane wale" elements ko aakhir mein dhakel deta hai, erase unhein kaat deta hai.
    items.erase(
        std::remove_if(items.begin(), items.end(),
                       [](const std::unique_ptr<Item>& i) { return i->IsUsed(); }),
        items.end());

    entities.erase(
        std::remove_if(entities.begin(), entities.end(),
                       [](const std::unique_ptr<Entity>& e) { return e->IsRemoved(); }),
        entities.end());
}

void Game::SpawnFire() {
    const std::vector<Vector3>& tiles = building.GetFloorTiles();
    if (tiles.empty()) return;

    // 10 koshishein: naqshe ki koi khali jagah jo player se door ho aur deewar mein na ho
    for (int tries = 0; tries < 10; tries++) {
        Vector3 pos = tiles[GetRandomValue(0, (int)tiles.size() - 1)];

        auto fire = std::make_unique<Fire>(pos);

        Vector3 p  = player.GetPosition();
        float dx   = pos.x - p.x;
        float dz   = pos.z - p.z;
        bool farFromPlayer = (dx * dx + dz * dz) > 25.0f;       // 5 unit se door

        if (farFromPlayer && !building.CollidesWithWall(fire->GetBounds())) {
            entities.push_back(std::move(fire));   // malikiyat vector ko de di
            return;
        }
        // warna fire yahin khatam, unique_ptr usay khud delete kar deta hai
    }
}

// Pehle player ko hilao. Agar deewar se takra gaya to wapas karo.
// Pehle sirf X ki harkat try karte hain, phir sirf Z ki, taake deewar ke saath
// "phisalna" (slide) ho sake aur player kone mein atka na rahe.
void Game::MovePlayer(float dt) {
    Vector3 oldPos = player.GetPosition();
    player.Update(dt);                         // Player apni marzi se hilta hai
    Vector3 newPos = player.GetPosition();

    if (!building.CollidesWithWall(player.GetBounds())) return;   // koi takrao nahi

    player.SetPosition({ newPos.x, oldPos.y, oldPos.z });         // sirf X
    if (!building.CollidesWithWall(player.GetBounds())) return;

    player.SetPosition({ oldPos.x, oldPos.y, newPos.z });         // sirf Z
    if (!building.CollidesWithWall(player.GetBounds())) return;

    player.SetPosition(oldPos);                                   // dono band: wahin raho
}

void Game::DrawPlaying() {
    ParticleSystem::SetCamera(camera);   // shole camera ki taraf mukhatib (billboard)
    BeginMode3D(camera);
        building.Draw();
        for (auto& item : items) {
            item->Draw();                      // FirstAidKit ya FireExtinguisher, apni tarah
        }
        for (auto& e : entities) {
            e->Draw();                         // Fire ya NPC, apni tarah
        }
        player.Draw();
    EndMode3D();

    // Aag ke qareeb dhundh: jitne qareeb, utna gehra dhuan sa parda
    if (nearestFireDist < FOG_START_DIST) {
        float t = 1.0f - nearestFireDist / FOG_START_DIST;       // 0 (door) se 1 (bilkul qareeb)
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                      { 40, 40, 45, (unsigned char)(FOG_MAX_ALPHA * t) });
    }

    // Damage par laal flash
    if (damageFlash > 0.0f) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                      { 220, 0, 0, (unsigned char)(255.0f * damageFlash) });
    }

    std::string holding = held ? "Holding: " + held->Describe() + "   [E] use"
                               : "Holding: nothing";

    // Bachaye gaye NPC ginti: Game ginti karta hai, HUD ko sirf do number milte hain.
    // NeedsRescue() se pata chalta hai kaun bachana hai (Game ko NPC class ka pata nahi).
    int totalToRescue = 0;
    int rescued       = 0;
    for (const auto& e : entities) {
        if (e->NeedsRescue()) {
            totalToRescue++;
            if (building.IsInExit(e->GetPosition())) rescued++;
        }
    }

    // HUD ko player aur scores sirf parhne ke liye milte hain (const reference).
    // HUD sab se aakhir mein draw hota hai taake dhundh/flash ke upar saaf nazar aaye.
    hud.Draw(player, scores, timeLeft, holding, rescued, totalToRescue);

    if (DEBUG_KEYS) {
        DrawText("[DEBUG] H: damage   1: win   2: lose", 10, 70, 18, MAROON);
    }
}