// Player.h
// Owner: Hassan
// Pillars: Inheritance (Entity), Encapsulation (health, speed private)
#pragma once
#include "Entity.h"

class Player : public Entity {          // Player "is-a" Entity
private:
    float health;                       // private: bahar se direct nahi badal sakte
    float maxHealth;
    float speed;

public:
    Player();                           // constructor

    // Entity ke pure virtual functions ka override
    void Update(float dt) override;     // WASD movement
    void Draw() override;               // cube
    BoundingBox GetBounds() const override;

    // Position: Game deewar se takrao ke baad player ko wapas rakhne ke liye istemal karti hai
    void SetPosition(Vector3 newPosition);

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

    void Reset();
};