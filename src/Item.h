// Item.h
// Pillar: Abstraction (Phase 1) + Polymorphism (Phase 6)
// Phase 7: DrawHeld, haath mein item draw karne ke liye
#pragma once
#include "raylib.h"
#include <string>

class Player;   // forward declaration: yahan sirf naam chahiye (Player&), poori class nahi

// Abstract class: har pickup item (FirstAidKit, FireExtinguisher) isse inherit karta hai
class Item {
protected:
    Vector3 position;                             // zameen par kahan para hai

public:
    virtual ~Item() = default;                    // virtual destructor

    virtual void Use(Player& player) = 0;         // player par asar daalo
    virtual void Draw() = 0;                      // zameen par dikhao
    virtual bool IsUsed() const = 0;              // kaam ho gaya ya nahi

    // Virtual lekin pure nahi: default jawab hai, bachay class chahe to badal de
    virtual bool UsedOnPickup() const { return true; }       // true: chhute hi foran use
    virtual std::string Describe() const { return "Item"; }  // HUD par naam

    // Haath mein draw: default mein apni position haath par le jakar Draw() hi bula leta hai,
    // is liye FirstAidKit/FireExtinguisher ko kuch badalna nahi parta. Bachay chahein to override karein.
    virtual void DrawHeld(Vector3 handPos) {
        Vector3 saved = position;
        position = handPos;
        Draw();
        position = saved;
    }

    Vector3 GetPosition() const { return position; }
};