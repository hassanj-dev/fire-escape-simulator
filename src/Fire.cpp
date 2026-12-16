// Fire.cpp
#include "Fire.h"
#include "Player.h"

Fire::Fire(Vector3 pos, float startSize)
    : size(startSize), maxSize(4.0f), growthPerSecond(0.25f), damagePerSecond(20.0f), out(false)
{
    position = { pos.x, 0.0f, pos.z };     // aag zameen par tikti hai (y = 0)
}

float Fire::Height() const {
    return size * 0.8f;
}

void Fire::Update(float dt) {
    if (out) return;

    // Timer ki tarah: har frame dt jorte hain, to aag dheere dheere phailti hai
    size += growthPerSecond * dt;
    if (size > maxSize) size = maxSize;
}

void Fire::Draw() {
    float h = Height();
    Vector3 center = { position.x, h / 2.0f, position.z };
    DrawCube(center, size, h, size, ORANGE);
    DrawCubeWires(center, size, h, size, RED);

    // Andar ka chhota laal hissa, taake aag jaisi lage
    DrawCube({ position.x, h * 0.3f, position.z }, size * 0.6f, h * 0.6f, size * 0.6f, RED);
}

BoundingBox Fire::GetBounds() const {
    float half = size / 2.0f;
    return {
        { position.x - half, 0.0f,     position.z - half },
        { position.x + half, Height(), position.z + half }
    };
}

void Fire::InteractWith(Player& player, float dt) {
    if (out) return;
    if (CheckCollisionBoxes(GetBounds(), player.GetBounds())) {
        player.TakeDamage(damagePerSecond * dt);   // damage har second ke hisaab se
    }
}

bool Fire::Extinguish() {
    if (out) return false;           // pehle hi bujh chuki hai, kuch nahi hua

    size -= 2.0f;                    // ek charge se aag chhoti ho jati hai
    if (size < 0.1f) size = 0.1f;    // size manfi na ho
    if (size <= 0.5f) out = true;    // bahut chhoti reh gayi to bujh gayi
    return true;
}

bool Fire::IsRemoved() const {
    return out;
}