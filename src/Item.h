// Item.h
// Pillar: Abstraction
#pragma once

class Player;   // forward declaration

// Abstract class: har pickup item (FirstAidKit, FireExtinguisher) isse inherit karega
class Item {
public:
    virtual ~Item() = default;                    // virtual destructor

    virtual void Use(Player& player) = 0;         // player par asar daalo
    virtual void Draw() = 0;                      // zameen par dikhao
    virtual bool IsUsed() const = 0;              // kaam ho gaya ya nahi
};