// ParticleSystem.h
// Phase 9: realistic fire. Fire "has-a" ParticleSystem (composition).
#pragma once
#include "raylib.h"
#include <vector>

// Ek chhota sa zarra: aag ka shola ya dhuan
struct Particle {
    Vector3 position;    // x, z: aag ke center se faasla, fireSize ke hisse mein. y: asal unchai
    Vector3 velocity;
    float   life;        // baqi zindagi (seconds)
    float   maxLife;     // shuru ki zindagi (life / maxLife se umar pata chalti hai)
    float   size;        // chaurai, fireSize ke hisse mein (0.5 = aadhi aag)
    bool    smoke;       // false = shola, true = dhuan
};

class ParticleSystem {
private:
    std::vector<Particle> particles;
    float flameAccumulator;     // kitne shole abhi paida hone baqi hain (kasar jama hota hai)
    float smokeAccumulator;
    float flickerOffset;        // har aag ka apna jhilmil, taake sab ek saath na jhilmilayein

    void SpawnFlame(float fireSize);
    void SpawnSmoke(float fireSize);

public:
    ParticleSystem();

    // emitting = false: naye zarre nahi bante, purane khatam hote jate hain
    void Update(float dt, float fireSize, bool emitting);
    void Draw(Vector3 origin, float fireSize, float alpha) const;   // alpha: bujhne ka fade

    // Sab aagon ke liye ek hi texture aur ek hi camera (static = class ka, object ka nahi)
    static void SetCamera(const Camera3D& camera);   // Game har frame draw se pehle dega
    static void UnloadShared();                      // CloseWindow se PEHLE bulao
};