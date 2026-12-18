// Player.cpp
// Owner: Hassan
#include "Player.h"
#include "Item.h"           // heldItem->IsUsed(), DrawHeld()
#include "raymath.h"        // Vector3Normalize
#include <algorithm>

// Member initializer list: members constructor ki body chalne se PEHLE
// seedhi sahi value ke saath ban jate hain. Order wohi jo Player.h mein declaration ka hai.
// CharacterModel ke aakhri do number: idle animation ka index, walk animation ka index.
Player::Player()
    : health(100.0f), maxHealth(100.0f), speed(5.0f),
      facing{0.0f, 0.0f, -1.0f},                 // shuru mein north (W ki taraf)
      heldItem(nullptr),
      visual("assets/player.glb", 1.0f, 0, 1)
{
    position = {0.0f, 0.5f, 0.0f};      // Entity ka member, body mein set hota hai
}

void Player::Update(float dt) {
    Vector3 move = {0.0f, 0.0f, 0.0f};
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) move.z -= 1.0f;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) move.z += 1.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) move.x -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) move.x += 1.0f;
    // Tirchha chalte waqt length 1.41 hoti hai, isay 1 kar do (zero vector zero hi rehta hai)
    move = Vector3Normalize(move);

    // Koi key dabi hai to rukh badlo (ruk jaye to purana rukh rehne do)
    if (move.x != 0.0f || move.z != 0.0f) facing = move;

    // Deewaron se takrao Game::MovePlayer mein handle hota hai (Phase 4)
    position.x += move.x * speed * dt;
    position.z += move.z * speed * dt;
}

void Player::Draw() {
    // Model mil gaya to wo draw hota hai, warna purana neela cube
    if (!visual.Draw(position, WHITE)) {
        DrawCube(position, 1.0f, 1.0f, 1.0f, BLUE);
        DrawCubeWires(position, 1.0f, 1.0f, 1.0f, DARKBLUE);
    }

    // Haath ka item: Draw() ke baad, taake chehra is frame ka ho
    if (heldItem != nullptr && !heldItem->IsUsed()) {
        Vector3 hand = visual.GetHandPosition(position);
        heldItem->DrawHeld(hand);
    }
}

BoundingBox Player::GetBounds() const {
    // Takrao ka dabba cube hi rehta hai (1x1x1), chahe model draw ho
    return {
        { position.x - 0.5f, position.y - 0.5f, position.z - 0.5f },   // min
        { position.x + 0.5f, position.y + 0.5f, position.z + 0.5f }    // max
    };
}

// ---------- Position ----------
void Player::SetPosition(Vector3 newPosition) {
    position = newPosition;
}

Vector3 Player::GetFacing() const { return facing; }

// ---------- Health ----------
float Player::GetHealth() const    { return health; }
float Player::GetMaxHealth() const { return maxHealth; }

// Setter hamesha value ko hadd ke andar rakhta hai (yahi encapsulation ka faida)
void Player::SetHealth(float value) {
    health = std::clamp(value, 0.0f, maxHealth);
}

void Player::TakeDamage(float amount) { SetHealth(health - amount); }
void Player::Heal(float amount)       { SetHealth(health + amount); }
bool Player::IsDead() const           { return health <= 0.0f; }

// ---------- Speed ----------
float Player::GetSpeed() const { return speed; }

void Player::SetSpeed(float value) {
    speed = (value < 0.0f) ? 0.0f : value;   // manfi raftaar nahi
}

// ---------- Haath ka item ----------
void Player::SetHeldItem(Item* item) { heldItem = item; }
void Player::ClearHeldItem()         { heldItem = nullptr; }
bool Player::HasHeldItem() const     { return heldItem != nullptr; }

void Player::Reset() {
    health = maxHealth;
    position = {0.0f, 0.5f, 0.0f};
    facing = {0.0f, 0.0f, -1.0f};
    heldItem = nullptr;
}

void Player::UnloadVisuals() {
    visual.Unload();
}