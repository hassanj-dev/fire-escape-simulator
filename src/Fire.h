// Fire.h
// Pillar: Polymorphism (Entity ka bachay)
#pragma once
#include "Entity.h"

class Fire : public Entity {
private:
    float size;                 // aag ki chaurai (x aur z), waqt ke saath barhti hai
    float maxSize;
    float growthPerSecond;
    float damagePerSecond;

    float Height() const;       // aag ki unchai size ke hisaab se

public:
    Fire(Vector3 pos, float startSize = 1.0f);

    void Update(float dt) override;                        // aag phailti hai
    void Draw() override;
    BoundingBox GetBounds() const override;
    void InteractWith(Player& player, float dt) override;  // player takraye to damage
};