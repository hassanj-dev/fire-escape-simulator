// Player.h
// Owner: Hassan
// Pillars: Inheritance (Entity), Encapsulation (health, speed private)
// Phase 9: asal character model (CharacterModel, composition)
// Fix: player ka rukh (facing) yaad rakhta hai, extinguisher isi taraf chalta hai
// Phase 7: haath mein item (heldItem)
#pragma once
#include "Entity.h"
#include "CharacterModel.h"

class Item;                             // forward declaration: yahan sirf pointer chahiye

class Player : public Entity {          // Player "is-a" Entity
private:
    float health;                       // private: bahar se direct nahi badal sakte
    float maxHealth;
    float speed;
    Vector3 facing;                     // aakhri harkat ki simt (x-z par, length 1)
    Item* heldItem;                     // haath ka item (Player iska malik nahi, Game hai)
    CharacterModel visual;              // 3D character (file na mile to cube)

public:
    Player();                           // constructor

    // Entity ke pure virtual functions ka override
    void Update(float dt) override;     // WASD movement
    void Draw() override;               // character (ya cube) + haath ka item
    BoundingBox GetBounds() const override;

    // Position: Game deewar se takrao ke baad player ko wapas rakhne ke liye istemal karti hai
    void SetPosition(Vector3 newPosition);

    // Rukh: player jis taraf chal raha tha (ruk jaye to aakhri simt barkarar rehti hai)
    Vector3 GetFacing() const;

    // Health: getter/setter
    float GetHealth() const;
    float GetMaxHealth() const;
    void  SetHealth(float value);       // 0 aur maxHealth ke beech clamp
    void  TakeDamage(float amount);
    void  Heal(float amount);           // FirstAidKit istemal karta hai
    bool  IsDead() const;

    // Speed: getter/setter
    float GetSpeed() const;
    void  SetSpeed(float value);

    // Haath ka item: Game uthate waqt SetHeldItem bulati hai, item delete/erase se PEHLE ClearHeldItem
    void SetHeldItem(Item* item);
    void ClearHeldItem();
    bool HasHeldItem() const;

    void Reset();

    void UnloadVisuals();               // Game window band karne se pehle bulata hai
};