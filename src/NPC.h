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
    // Default arguments sirf yahan (header mein) likhte hain, .cpp mein dobara nahi.
    // Is se purani 3-argument wali call bhi chalti hai, aur har NPC alag speed/range le sakta hai.
    NPC(Vector3 startPos, const Entity* followTarget, const Building* worldBuilding,
        float npcSpeed = 3.5f, float npcFollowRange = 6.0f);

    void Update(float dt) override;      // player ke peechay chalta hai
    void Draw() override;
    BoundingBox GetBounds() const override;
    bool NeedsRescue() const override;   // jeetne ke liye isay exit tak pohanchana hai
};