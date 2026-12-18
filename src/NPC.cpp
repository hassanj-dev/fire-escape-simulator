// NPC.cpp
#include "NPC.h"
#include "Building.h"
#include <cmath>
#include <functional>

// ---- Tuning ----
static const float REPATH_INTERVAL = 0.3f;    // raasta itne second baad dobara nikalo
static const float WAYPOINT_REACHED = 0.3f;   // is se qareeb pohanch gaye to agla point
static const float SEPARATION_DIST  = 1.1f;   // is se qareeb NPC ek doosre ko dhakelte hain (jism 0.8 chaura hai)
static const float SEPARATION_SPEED = 2.5f;   // dhakelne ki raftaar (bilkul upar upar hone par)

// speed aur followRange private hain, sirf constructor se set hoti hain (encapsulation)
NPC::NPC(Vector3 startPos, const Entity* followTarget, const Building* worldBuilding,
         float npcSpeed, float npcFollowRange)
    : target(followTarget), building(worldBuilding),
      speed(npcSpeed), followRange(npcFollowRange), stopDistance(1.2f), following(false), repathTimer(0.0f),
      visual("assets/npc.glb", 1.0f, 0, 1)
{
    position = { startPos.x, 0.5f, startPos.z };   // 1 unit unchaa cube zameen par
}

void NPC::Update(float dt) {
    if (HasDied()) return;          // mara hua NPC na chalta hai na follow karta hai
    if (rescued) return;            // bach chuka, yahin rukta hai
    if (target == nullptr) return;

    // Exit zone mein pohanchte hi hamesha ke liye bach gaya
    if (building != nullptr && building->IsInExit(position)) {
        rescued = true;
        return;
    }

    Vector3 t = target->GetPosition();
    float dx = t.x - position.x;
    float dz = t.z - position.z;
    float distance = std::sqrt(dx * dx + dz * dz);

    // Player qareeb aaye to follow shuru
    if (!following && distance < followRange) {
        following = true;
    }

    // Peechay chalo, lekin bilkul chipko mat
    float stopNow = stopDistance;
    if (building != nullptr && building->IsInExit(t)) stopNow = 0.2f;   // player exit mein ho to chipak kar andar aao
    if (following && distance > stopNow) {
        // BFS ka raasta har thori der baad dobara nikalo (player chalta rehta hai)
        repathTimer -= dt;
        if (building != nullptr && repathTimer <= 0.0f) {
            path = building->FindPath(position, t);
            repathTimer = REPATH_INTERVAL;
        }

        // Pohanche huye points hatao (aakhri point nahi: wo player hai)
        while (path.size() > 1) {
            float px = path.front().x - position.x;
            float pz = path.front().z - position.z;
            if (std::sqrt(px * px + pz * pz) >= WAYPOINT_REACHED) break;
            path.erase(path.begin());
        }

        // Aakhri point player ki asal (taaza) jagah hai. Raasta na mile to purana seedha chalna.
        Vector3 goal = (path.size() > 1) ? path.front() : t;
        float gx = goal.x - position.x;
        float gz = goal.z - position.z;
        float gd = std::sqrt(gx * gx + gz * gz);

        if (gd > 0.001f) {
            float step = std::fmin(speed * dt, gd);    // point se aage na nikal jaye
            MoveWithWalls((gx / gd) * step, (gz / gd) * step);
        }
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
    // Mara hua NPC: zameen par leta hua, dhundla/grey. Health bar nahi.
    if (HasDied()) {
        if (visual.DrawLying(position, Color{ 120, 120, 120, 255 })) return;
        DrawCube({ position.x, 0.2f, position.z }, 1.0f, 0.3f, 0.8f, DARKGRAY);   // model na mile to chapta cube
        return;
    }

    DrawCube({ position.x, 1.8f, position.z }, health / 100.0f, 0.15f, 0.15f, health > 40.0f ? LIME : RED);
    // Follow karte waqt halka hara rang (tint), warna asal rang. Model na mile to purana cube.
    Color tint = following ? Color{ 170, 255, 170, 255 } : WHITE;
    if (visual.Draw(position, tint)) return;

    Color body = following ? GREEN : DARKGREEN;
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
    return !HasDied();
}

// Har qareebi NPC se "door" ka rukh jama karo. Jitna qareeb, utna zor (weight 0 se 1).
// Phir MoveWithWalls se hilao: deewar se takraye to X ya Z par phisle, warna ruk jaye.
void NPC::SeparateFrom(const std::vector<NPC*>& others, float dt) {
    if (HasDied() || rescued) return;           // mara hua ya bacha hua NPC hilta nahi

    float pushX = 0.0f;
    float pushZ = 0.0f;

    for (const NPC* o : others) {
        if (o == this || o->HasDied()) continue;

        float dx = position.x - o->position.x;  // o se hamari taraf
        float dz = position.z - o->position.z;
        float d2 = dx * dx + dz * dz;
        if (d2 >= SEPARATION_DIST * SEPARATION_DIST) continue;

        float d = std::sqrt(d2);
        if (d < 0.0001f) {
            // Bilkul ek hi jagah: rukh nahi nikal sakta, to pointer ke order se ek ko dayen aur ek ko bayen
            pushX += std::less<const NPC*>()(this, o) ? 1.0f : -1.0f;
        } else {
            float weight = 1.0f - d / SEPARATION_DIST;
            pushX += (dx / d) * weight;
            pushZ += (dz / d) * weight;
        }
    }

    float len = std::sqrt(pushX * pushX + pushZ * pushZ);
    if (len < 0.0001f) return;                  // koi qareeb nahi (ya barabar zor se cancel)
    if (len > 1.0f) { pushX /= len; pushZ /= len; }   // kai NPC se tez na bhaage

    MoveWithWalls(pushX * SEPARATION_SPEED * dt, pushZ * SEPARATION_SPEED * dt);
}