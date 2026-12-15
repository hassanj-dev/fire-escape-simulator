// NPC.h
// Pillar: Polymorphism (Entity ka bachay)
#pragma once
#include "Entity.h"

class NPC : public Entity {
private:
    const Entity* target;       // jis ke peechay chalna hai (const: sirf dekhta hai, badalta nahi)
    float speed;
    float followRange;          // itne qareeb aane par NPC peechay chalna shuru karta hai
    float stopDistance;         // itne qareeb pohanch kar ruk jata hai
    bool  following;            // ek baar shuru ho to chalta rehta hai

public:
    NPC(Vector3 startPos, const Entity* followTarget);

    void Update(float dt) override;      // player ke peechay chalta hai
    void Draw() override;
    BoundingBox GetBounds() const override;
};