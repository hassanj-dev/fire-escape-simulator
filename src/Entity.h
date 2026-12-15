// Entity.h
// Pillar: Abstraction (Phase 1) + Polymorphism (Phase 5)
#pragma once
#include "raylib.h"

class Player;   // forward declaration (InteractWith ko sirf reference chahiye)

// Abstract class: iska seedha object nahi ban sakta (Entity e; -> error).
// Sirf isse inherit kiya ja sakta hai (Player, NPC, Fire).
class Entity {
protected:                  // bachay classes dekh sakti hain, bahar wale nahi
    Vector3 position;

public:
    virtual ~Entity() = default;                  // virtual destructor (unique_ptr<Entity> ke liye zaroori)

    virtual void Update(float dt) = 0;            // pure virtual
    virtual void Draw() = 0;                      // pure virtual
    virtual BoundingBox GetBounds() const = 0;    // pure virtual

    // Phase 5: virtual lekin pure NAHI. Default body khali hai, yani "kuch nahi karo".
    // Jo bachay class player se takrati hai (Fire) wo isay override kar leti hai.
    virtual void InteractWith(Player&, float) {}

    Vector3 GetPosition() const { return position; }
};