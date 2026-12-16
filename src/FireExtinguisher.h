// FireExtinguisher.h
// Pillars: Inheritance + Polymorphism (Item ka bachay)
#pragma once
#include "Item.h"
#include "Entity.h"
#include <vector>
#include <memory>

class FireExtinguisher : public Item {
private:
    // REFERENCE member: dunya (entities ki list) ka reference.
    // Reference hamesha kisi asal cheez ki taraf hota hai, nullptr nahi ho sakta,
    // aur baad mein kisi aur cheez ki taraf nahi ja sakta. Constructor mein set hota hai.
    std::vector<std::unique_ptr<Entity>>& world;

    int   charges;         // private: sirf Use() isay kam karta hai
    float range;           // player se itni door tak ki aag bujhti hai

public:
    FireExtinguisher(Vector3 pos,
                     std::vector<std::unique_ptr<Entity>>& worldEntities,
                     int startCharges = 3);

    void Use(Player& player) override;     // qareeb ki aag bujhao
    void Draw() override;
    bool IsUsed() const override;          // charges khatam
    bool UsedOnPickup() const override;    // false: haath mein uthate hain, E se chalate hain
    std::string Describe() const override;

    int GetCharges() const;
};