// FireExtinguisher.cpp
#include "FireExtinguisher.h"
#include "Player.h"
#include "Building.h"
#include "StaticModel.h"
#include <cmath>

static const float AIM_COS = 0.7071f;   // cos(45 darje): samne ka cone, har taraf 45 darje (kul 90)
static const char* MODEL_PATH   = "assets/models/extinguisher.glb";
static const float GROUND_HEIGHT = 1.6f; // zameen par pade extinguisher ki unchai (door se nazar aaye)
static const float HELD_HEIGHT   = 1.0f; // haath mein
static const bool  DEBUG_BOX     = false; // true: model ke gird peela dabba (jaanchne ke liye)

// Kya extinguisher is entity par asar kar sakta hai?
// Entity ke 5 nuqte (beech + 4 kone) dekhte hain, kyunke aag bari ho sakti hai (2 unit tak):
// koi ek nuqta bhi range mein ho, samne (cone) ho aur deewar ke bina nazar aaye to haan.
static bool CanHit(const Building& building, Vector3 p, Vector3 facing, const Entity& e, float range) {
    BoundingBox b = e.GetBounds();
    Vector3 c = e.GetPosition();
    Vector3 pts[5] = {
        { c.x,     0.0f, c.z     },
        { b.min.x, 0.0f, b.min.z },
        { b.max.x, 0.0f, b.min.z },
        { b.min.x, 0.0f, b.max.z },
        { b.max.x, 0.0f, b.max.z }
    };
    Vector3 from = { p.x, 0.0f, p.z };

    for (const Vector3& pt : pts) {
        float dx = pt.x - p.x;
        float dz = pt.z - p.z;
        float d2 = dx * dx + dz * dz;
        if (d2 > range * range) continue;                    // bohat door

        // Samne? (bilkul qareeb ho to simt ka farq nahi, player aag ke andar khara hai)
        if (d2 > 0.25f) {
            float dot = (dx * facing.x + dz * facing.z) / std::sqrt(d2);
            if (dot < AIM_COS) continue;                     // peeche ya side mein
        }

        if (!building.HasLineOfSight(from, pt)) continue;    // deewar beech mein

        return true;
    }
    return false;
}

FireExtinguisher::FireExtinguisher(Vector3 pos,
                                   std::vector<std::unique_ptr<Entity>>& worldEntities,
                                   const Building& bld,
                                   int startCharges)
    : world(worldEntities), building(bld), charges(startCharges), range(5.0f)
{
    position = { pos.x, 0.0f, pos.z };
}

void FireExtinguisher::Use(Player& player) {
    if (IsUsed()) return;

    Vector3 p      = player.GetPosition();
    Vector3 facing = player.GetFacing();
    bool putOutSomething = false;

    // POLYMORPHISM dobara: jo entity samne aur nazar mein ho, usay "Extinguish" kehte hain.
    // Fire bujh jati hai (true), NPC ko kuch nahi hota (false, default).
    for (auto& e : world) {
        if (!CanHit(building, p, facing, *e, range)) continue;
        if (e->Extinguish()) putOutSomething = true;
    }

    // Charge tab hi kharch ho jab kuch asal mein bujha
    if (putOutSomething) charges--;
}

void FireExtinguisher::Draw() {
    // Zameen par position.y = 0. Haath mein DrawHeld position.y = haath ki unchai (> 0) kar deta hai,
    // tab model haath ke neeche tak latakta hai.
    bool  held   = position.y > 0.1f;
    float height = held ? HELD_HEIGHT : GROUND_HEIGHT;
    float baseY  = held ? position.y - height * 0.45f : 0.0f;

    if (!StaticModel::Draw(MODEL_PATH, { position.x, baseY, position.z }, height)) {
        // Model na mile to laal silinder jaisa dabba
        DrawCube({ position.x, 0.5f, position.z }, 0.4f, 1.0f, 0.4f, RED);
        DrawCube({ position.x, 1.05f, position.z }, 0.25f, 0.1f, 0.25f, DARKGRAY);
    }

    if (DEBUG_BOX) {
        DrawCubeWires({ position.x, baseY + height / 2.0f, position.z }, 0.8f, height, 0.8f, YELLOW);
    }
    // Charges ka number HUD par "Holding: ... (N charges)" mein likha aata hai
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