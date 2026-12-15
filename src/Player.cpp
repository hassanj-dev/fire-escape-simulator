// Player.cpp
// Owner: Hassan
#include "Player.h"
#include <algorithm>

// Member initializer list: members constructor ki body chalne se PEHLE
// seedhi sahi value ke saath ban jate hain.
Player::Player() : health(100.0f), maxHealth(100.0f), speed(5.0f) {
    position = {0.0f, 0.5f, 0.0f};      // Entity ka member, body mein set hota hai
}

void Player::Update(float dt) {
    Vector3 move = {0.0f, 0.0f, 0.0f};
    if (IsKeyDown(KEY_W)) move.z -= 1.0f;
    if (IsKeyDown(KEY_S)) move.z += 1.0f;
    if (IsKeyDown(KEY_A)) move.x -= 1.0f;
    if (IsKeyDown(KEY_D)) move.x += 1.0f;
    // Deewaron se takrao Game::MovePlayer mein handle hota hai (Phase 4)
    position.x += move.x * speed * dt;
    position.z += move.z * speed * dt;
}

void Player::Draw() {
    DrawCube(position, 1.0f, 1.0f, 1.0f, BLUE);
    DrawCubeWires(position, 1.0f, 1.0f, 1.0f, DARKBLUE);
}

BoundingBox Player::GetBounds() const {
    // Draw() mein cube 1x1x1 ka hai, position uska center hai
    return {
        { position.x - 0.5f, position.y - 0.5f, position.z - 0.5f },   // min
        { position.x + 0.5f, position.y + 0.5f, position.z + 0.5f }    // max
    };
}

// ---------- Position ----------
void Player::SetPosition(Vector3 newPosition) {
    position = newPosition;
}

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

void Player::Reset() {
    health = maxHealth;
    position = {0.0f, 0.5f, 0.0f};
}