// NPC.cpp
#include "NPC.h"
#include <cmath>

NPC::NPC(Vector3 startPos, const Entity* followTarget)
    : target(followTarget), speed(3.5f), followRange(6.0f), stopDistance(1.8f), following(false)
{
    position = { startPos.x, 0.5f, startPos.z };   // 1 unit unchaa cube zameen par
}

void NPC::Update(float dt) {
    if (target == nullptr) return;

    Vector3 t = target->GetPosition();
    float dx = t.x - position.x;
    float dz = t.z - position.z;
    float distance = std::sqrt(dx * dx + dz * dz);

    // Player qareeb aaye to follow shuru
    if (!following && distance < followRange) {
        following = true;
    }

    // Peechay chalo, lekin bilkul chipko mat
    if (following && distance > stopDistance) {
        position.x += (dx / distance) * speed * dt;    // (dx, dz) / distance = seedha rukh (lambai 1)
        position.z += (dz / distance) * speed * dt;
    }
}

void NPC::Draw() {
    Color body = following ? GREEN : DARKGREEN;        // follow karte waqt chamakta rang
    DrawCube(position, 0.8f, 1.0f, 0.8f, body);
    DrawCubeWires(position, 0.8f, 1.0f, 0.8f, DARKGREEN);
}

BoundingBox NPC::GetBounds() const {
    return {
        { position.x - 0.4f, position.y - 0.5f, position.z - 0.4f },
        { position.x + 0.4f, position.y + 0.5f, position.z + 0.4f }
    };
}