// NPC.cpp
#include "NPC.h"
#include "Building.h"
#include <cmath>

// speed aur followRange private hain, sirf constructor se set hoti hain (encapsulation)
NPC::NPC(Vector3 startPos, const Entity* followTarget, const Building* worldBuilding,
         float npcSpeed, float npcFollowRange)
    : target(followTarget), building(worldBuilding),
      speed(npcSpeed), followRange(npcFollowRange), stopDistance(1.2f), following(false)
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
        float stepX = (dx / distance) * speed * dt;    // (dx, dz) / distance = seedha rukh (lambai 1)
        float stepZ = (dz / distance) * speed * dt;
        MoveWithWalls(stepX, stepZ);
    }
}

// Player ki tarah: pehle poori harkat, phir sirf X, phir sirf Z, warna wahin raho
void NPC::MoveWithWalls(float stepX, float stepZ) {
    Vector3 old = position;

    position.x = old.x + stepX;
    position.z = old.z + stepZ;
    if (building == nullptr || !building->CollidesWithWall(GetBounds())) return;

    position = { old.x + stepX, old.y, old.z };                 // sirf X
    if (!building->CollidesWithWall(GetBounds())) return;

    position = { old.x, old.y, old.z + stepZ };                 // sirf Z
    if (!building->CollidesWithWall(GetBounds())) return;

    position = old;                                             // dono band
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

bool NPC::NeedsRescue() const {
    return true;
}