// NPC.h
// Owner: Abdullah
// Pillars: Inheritance (Entity se), Encapsulation (state private hai)
#pragma once
#include "Entity.h"

enum class NPCState { Trapped, Following, Safe };

class NPC : public Entity {
private:
    NPCState state;
    float speed;

public:
    NPC();

    void Update(float dt) override;
    void Draw() override;

    NPCState GetState() const;
    void Rescue();   // Trapped -> Following (E dabane par)
    void SetSafe();  // exit zone mein pohanchne par
};