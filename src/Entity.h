// Entity.h
// Pillar: Abstraction (Phase 1) + Polymorphism (Phase 5, 6, 8)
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

    // Virtual lekin pure NAHI: default body hai, bachay class chahe to override kare.
    virtual void InteractWith(Player&, float) {}  // Fire: player ko damage deti hai

    // Phase 6: FireExtinguisher kisi bhi Entity ko kehta hai "bujh jao".
    // Default: "mujhe kuch nahi hota" (false). Fire isay override karti hai.
    virtual bool Extinguish() { return false; }   // true = kuch asal mein bujha
    virtual bool IsRemoved() const { return false; }   // true = Game is ko list se hata de

    // Phase 8: Game poochta hai "kya tumhe bachana zaroori hai?". Sirf NPC kehta hai true.
    virtual bool NeedsRescue() const { return false; }

    virtual float FireDamage() const { return 0.0f; }
    virtual void TakeBurn(float) {}
    virtual bool HasDied() const { return false; }
    Vector3 GetPosition() const { return position; }
};