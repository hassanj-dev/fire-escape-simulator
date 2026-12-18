// Fire.h
// Pillar: Polymorphism (Entity ka bachay)
// Phase 9: Fire "has-a" ParticleSystem (composition)
// Fix: aag ab Building ko jaanti hai, deewar ke paar nahi barhti, max size = darwaze ki chaurai
#pragma once
#include "Entity.h"
#include "ParticleSystem.h"

class Building;   // forward declaration (poori Building.h sirf Fire.cpp mein chahiye)

class Fire : public Entity {
private:
    float size;                 // aag ki chaurai: damage box, nishan aur flames SAB isi se bante hain
    float maxSize;
    float growthPerSecond;
    float damagePerSecond;
    bool  out;                  // bujh gayi?
    float fadeLeft;             // bujhne ke baad fade ka baqi waqt (seconds)
    float spreadTimer;          // pichli phailne ke baad kitna waqt guzra
    const Building* building;   // sirf parhne ke liye: barhne se pehle deewar check
    ParticleSystem particles;   // shole aur dhuan: is aag ka apna (Fire ke saath hi khatam)

    float Height() const;                       // aag ki unchai size ke hisaab se
    BoundingBox BoundsForSize(float s) const;   // size s hone par aag ka dabba
    bool  CanGrowTo(float newSize) const;       // kya itna barhne par deewar se takrayegi?
    void  DrawFlames(float alpha) const;        // laal / narangi / peela shole

public:
    Fire(Vector3 pos, const Building* bld = nullptr, float startSize = 1.7f);

    void Update(float dt) override;                        // aag phailti hai
    void Draw() override;
    BoundingBox GetBounds() const override;
    void InteractWith(Player& player, float dt) override;  // player takraye to damage

    bool Extinguish() override;                            // extinguisher ka asar
    float FireDamage() const override { return out ? 0.0f : damagePerSecond; }
    bool TakeSpread();                                     // true = ab aas paas nayi aag banao (Game karta hai)
    bool IsRemoved() const override;                       // bujh gayi to list se hat jaye
};