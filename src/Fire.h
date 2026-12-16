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
    bool  out;                  // bujh gayi?

    float Height() const;       // aag ki unchai size ke hisaab se

public:
    Fire(Vector3 pos, float startSize = 1.0f);

    void Update(float dt) override;                        // aag phailti hai
    void Draw() override;
    BoundingBox GetBounds() const override;
    void InteractWith(Player& player, float dt) override;  // player takraye to damage

    bool Extinguish() override;                            // extinguisher ka asar
    bool IsRemoved() const override;                       // bujh gayi to list se hat jaye
};