// Entity.h
// Pillar: Abstraction
#pragma once
#include "raylib.h"

// Abstract class: iska seedha object nahi ban sakta (Entity e; -> error).
// Sirf isse inherit kiya ja sakta hai (Player, NPC, Fire).
class Entity {
protected:                  // bachay classes dekh sakti hain, bahar wale nahi
    Vector3 position;

public:
    virtual ~Entity() = default;                  // virtual destructor

    virtual void Update(float dt) = 0;            // pure virtual
    virtual void Draw() = 0;                      // pure virtual
    virtual BoundingBox GetBounds() const = 0;    // pure virtual

    Vector3 GetPosition() const { return position; }
};