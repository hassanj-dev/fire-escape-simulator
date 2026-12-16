// NPC.h
// Pillar: Polymorphism (Entity ka bachay)
#pragma once
#include "Entity.h"

class Building;   // forward declaration: NPC.h ko sirf naam chahiye (pointer ke liye)

class NPC : public Entity {
private:
    const Entity*   target;     // jis ke peechay chalna hai (const: sirf dekhta hai)
    const Building* building;   // deewarein dekhne ke liye (const: badalta nahi, nullptr ho sakta hai)
    float speed;
    float followRange;          // itne qareeb aane par NPC peechay chalna shuru karta hai
    float stopDistance;         // itne qareeb pohanch kar ruk jata hai
    bool  following;            // ek baar shuru ho to chalta rehta hai

    void MoveWithWalls(float stepX, float stepZ);   // deewar se takraye to phisle

public:
    NPC(Vector3 startPos, const Entity* followTarget, const Building* worldBuilding);

    void Update(float dt) override;      // player ke peechay chalta hai
    void Draw() override;
    BoundingBox GetBounds() const override;
    bool NeedsRescue() const override;   // jeetne ke liye isay exit tak pohanchana hai
};