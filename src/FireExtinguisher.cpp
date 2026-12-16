// FireExtinguisher.cpp
#include "FireExtinguisher.h"
#include "Player.h"

FireExtinguisher::FireExtinguisher(Vector3 pos,
                                   std::vector<std::unique_ptr<Entity>>& worldEntities,
                                   int startCharges)
    : world(worldEntities), charges(startCharges), range(5.0f)
{
    position = { pos.x, 0.0f, pos.z };
}

void FireExtinguisher::Use(Player& player) {
    if (IsUsed()) return;

    Vector3 p = player.GetPosition();
    bool putOutSomething = false;

    // POLYMORPHISM dobara: har entity ko "Extinguish" kehte hain.
    // Fire bujh jati hai (true), NPC ko kuch nahi hota (false, default).
    for (auto& e : world) {
        Vector3 q = e->GetPosition();
        float dx = q.x - p.x;
        float dz = q.z - p.z;
        if (dx * dx + dz * dz <= range * range) {
            if (e->Extinguish()) putOutSomething = true;
        }
    }

    // Charge tab hi kharch ho jab kuch asal mein bujha
    if (putOutSomething) charges--;
}

void FireExtinguisher::Draw() {
    // Laal silinder jaisa dabba
    DrawCube({ position.x, 0.5f, position.z }, 0.4f, 1.0f, 0.4f, RED);
    DrawCube({ position.x, 1.05f, position.z }, 0.25f, 0.1f, 0.25f, DARKGRAY);

    // Baqi charges ke chhote peele dabbe upar
    for (int i = 0; i < charges; i++) {
        float offset = (i - (charges - 1) / 2.0f) * 0.3f;
        DrawCube({ position.x + offset, 1.4f, position.z }, 0.2f, 0.2f, 0.2f, GOLD);
    }
}

bool FireExtinguisher::IsUsed() const {
    return charges <= 0;
}

bool FireExtinguisher::UsedOnPickup() const {
    return false;
}

std::string FireExtinguisher::Describe() const {
    return "Fire Extinguisher (" + std::to_string(charges) + " charges)";
}

int FireExtinguisher::GetCharges() const {
    return charges;
}