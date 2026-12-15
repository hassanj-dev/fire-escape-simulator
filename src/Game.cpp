// Game.cpp
// Phase 3: Game class + State Machine
// Phase 4: Building (composition) aur deewaron se takrao
// Phase 5: Polymorphism (Fire, NPC ek hi loop se)
#include "Game.h"
#include "Screens.h"
#include "Fire.h"
#include "NPC.h"

static const int SCREEN_WIDTH  = 1000;
static const int SCREEN_HEIGHT = 700;
static const float FIRE_SPAWN_EVERY = 8.0f;   // seconds

// Member initializer list ka order wohi hona chahiye jo Game.h mein declaration ka order hai
Game::Game()
    : state(GameState::MENU), running(true), player(), building(), camera(),
      entities(), fireSpawnTimer(0.0f),
      score(0), highScore(0), newRecord(false), skipScreenInput(false)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Fire Escape Simulator");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);        // ESC window band na kare, ESC hum khud sambhalein ge

    // Camera thora door aur upar, taake poori 20x20 building nazar aaye
    camera.position   = {0.0f, 22.0f, 14.0f};
    camera.target     = {0.0f, 0.0f, 0.0f};
    camera.up         = {0.0f, 1.0f, 0.0f};
    camera.fovy       = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

Game::~Game() {
    CloseWindow();
    // entities ka vector yahan khud khatam hota hai, aur us ke saath har unique_ptr
    // apna Fire / NPC delete kar deta hai. Hamein koi delete likhna nahi paray ga.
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
            action = Screens::DrawWin(score, highScore, newRecord);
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
    player.Reset();              // health aur position wapas shuru ki
    score          = 0;
    newRecord      = false;
    fireSpawnTimer = 0.0f;

    // Pichli game ke saare Fire / NPC hata do (unique_ptr khud delete kar dete hain)
    entities.clear();

    // Shuru ki entities. make_unique<Fire>(...) ek Fire bana kar unique_ptr<Fire> deta hai,
    // jo push_back mein unique_ptr<Entity> ban jata hai.
    entities.push_back(std::make_unique<Fire>(Vector3{ -6.0f, 0.0f,  5.0f }));
    entities.push_back(std::make_unique<Fire>(Vector3{  7.0f, 0.0f, -6.0f }));
    entities.push_back(std::make_unique<NPC>(Vector3{ 7.0f, 0.5f, 6.0f }, &player));
}

// ---------------------------------------------------------------------
// PLAYING
// ---------------------------------------------------------------------
void Game::UpdatePlaying(float dt) {
    MovePlayer(dt);              // WASD, deewaron ke saath

    // POLYMORPHISM: ek hi loop. e ek Entity pointer hai, lekin Update() ke waqt
    // C++ dekhta hai ke asal object Fire hai ya NPC, aur usi ka Update chalata hai.
    for (auto& e : entities) {
        e->Update(dt);
        e->InteractWith(player, dt);     // Fire damage karti hai, NPC kuch nahi karta
    }

    // Har kuch seconds baad nayi aag. (Loop ke andar push_back nahi karte, kyunke
    // loop chalte hue vector ko barhane se iterators kharab ho jate hain.)
    fireSpawnTimer += dt;
    if (fireSpawnTimer >= FIRE_SPAWN_EVERY) {
        fireSpawnTimer = 0.0f;
        SpawnFire();
    }

    // Placeholder keys (baad mein asal game logic aayegi)
    if (IsKeyPressed(KEY_ONE)) {
        // Placeholder score: bachi hui health ke hisaab se
        score     = (int)player.GetHealth() * 10;
        newRecord = score > highScore;     // sirf ek dafa, win mein dakhil hote waqt
        if (newRecord) highScore = score;
        state = GameState::WIN;
    }
    if (IsKeyPressed(KEY_TWO)) state = GameState::LOSE;
    if (IsKeyPressed(KEY_H))   player.TakeDamage(25.0f);   // health sirf function se badalti hai

    if (player.IsDead())       state = GameState::LOSE;

    if (IsKeyPressed(KEY_ESCAPE)) {
        state = GameState::MENU;
        skipScreenInput = true;
    }
}

void Game::SpawnFire() {
    // 10 koshishein: koi aisi jagah dhoondo jo player se door ho aur deewar mein na ho
    for (int tries = 0; tries < 10; tries++) {
        Vector3 pos = { (float)GetRandomValue(-8, 8), 0.0f, (float)GetRandomValue(-8, 8) };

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
    BeginMode3D(camera);
        building.Draw();
        for (auto& e : entities) {
            e->Draw();                         // Fire ya NPC, jo bhi hai wo apni tarah draw hota hai
        }
        player.Draw();
    EndMode3D();

    DrawText("WASD: move   H: damage   1: win   2: lose   ESC: menu", 10, 10, 20, DARKGRAY);
    DrawText(TextFormat("Health: %.0f / %.0f", player.GetHealth(), player.GetMaxHealth()),
             10, 40, 20, MAROON);
    DrawText(TextFormat("Entities: %d", (int)entities.size()), 10, 70, 20, DARKGRAY);
}