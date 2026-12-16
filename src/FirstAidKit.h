// FirstAidKit.h
// Pillars: Inheritance + Polymorphism (Item ka bachay)
#pragma once
#include "Item.h"

class FirstAidKit : public Item {
private:
    float healAmount;      // kitni health barhaye
    bool  used;            // private: sirf Use() isay true karta hai

public:
    explicit FirstAidKit(Vector3 pos, float amount = 40.0f);

    void Use(Player& player) override;     // health barhao
    void Draw() override;
    bool IsUsed() const override;
    // UsedOnPickup() override nahi kiya: Item ka default (true) kaafi hai,
    // yani chhute hi health barh jati hai.
};