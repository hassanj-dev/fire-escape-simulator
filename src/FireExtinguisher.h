// FireExtinguisher.h
// Pillars: Inheritance + Polymorphism (Item ka bachay)
// Fix: sirf player ke samne (cone mein) aur deewar ke bina nazar aane wali aag bujhti hai
#pragma once
#include "Item.h"
#include "Entity.h"
#include <vector>
#include <memory>

class Building;   // forward declaration (Building.h sirf .cpp mein chahiye)

class FireExtinguisher : public Item {
private:
    // REFERENCE members: dunya ka reference (hamesha maujood, nullptr nahi ho sakta)
    std::vector<std::unique_ptr<Entity>>& world;   // entities ki list
    const Building& building;                      // deewarein (line-of-sight ke liye), sirf parhna

    int   charges;         // private: sirf Use() isay kam karta hai
    float range;           // player se itni door tak ki aag bujhti hai

public:
    FireExtinguisher(Vector3 pos,
                     std::vector<std::unique_ptr<Entity>>& worldEntities,
                     const Building& bld,
                     int startCharges = 3);

    void Use(Player& player) override;     // samne ki, nazar aane wali aag bujhao
    void Draw() override;
    bool IsUsed() const override;          // charges khatam
    bool UsedOnPickup() const override;    // false: haath mein uthate hain, E se chalate hain
    std::string Describe() const override;

    int GetCharges() const;
};