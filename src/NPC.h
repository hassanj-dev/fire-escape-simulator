// NPC.h
// Pillar: Polymorphism (Entity ka bachay)
// Phase 9: asal character model (CharacterModel, composition)
// Phase 10: BFS pathfinding (Building::FindPath), deewaron mein atakna band
// Phase 10: separation, qareeb NPC ek doosre se door hote hain (deewar ke andar nahi)
#pragma once
#include "Entity.h"
#include "CharacterModel.h"
#include <vector>

class Building;   // forward declaration: NPC.h ko sirf naam chahiye (pointer ke liye)

class NPC : public Entity {
private:
    const Entity*   target;     // jis ke peechay chalna hai (const: sirf dekhta hai)
    const Building* building;   // deewarein dekhne ke liye (const: badalta nahi, nullptr ho sakta hai)
    float speed;
    float followRange;          // itne qareeb aane par NPC peechay chalna shuru karta hai
    float stopDistance;         // itne qareeb pohanch kar ruk jata hai
    bool  following;            // ek baar shuru ho to chalta rehta hai
    std::vector<Vector3> path;  // BFS se mila raasta (aage ke points), aakhri point player hai
    float repathTimer;          // raasta har thori der baad dobara nikalte hain (player chalta rehta hai)
    float health = 100.0f;
    bool  rescued = false;      // exit tak pohanch gaya: ab yahin rukta hai aur mehfooz hai
    CharacterModel visual;      // har NPC ka apna model aur animation ki halat

    void MoveWithWalls(float stepX, float stepZ);   // deewar se takraye to phisle

public:
    // Default arguments sirf yahan (header mein) likhte hain, .cpp mein dobara nahi.
    NPC(Vector3 startPos, const Entity* followTarget, const Building* worldBuilding,
        float npcSpeed = 3.5f, float npcFollowRange = 6.0f);

    void Update(float dt) override;      // player ke peechay chalta hai
    void Draw() override;
    BoundingBox GetBounds() const override;
    void TakeBurn(float a) override { if (rescued) return; health = health > a ? health - a : 0.0f; }
    bool HasDied() const override { return health <= 0.0f; }
    // Zinda NPC ko bachana zaroori hai. Mara hua NPC ab jeetne ki shart mein shamil nahi.
    bool NeedsRescue() const override;

    // Qareeb aaye huye (zinda) NPC se door dhakelo. Harkat MoveWithWalls se hoti hai, is liye deewar ke andar nahi jata.
    // others mein khud bhi ho sakta hai, wo chhod diya jata hai.
    void SeparateFrom(const std::vector<NPC*>& others, float dt);
};