 // Fire.h
// Owner: Abdullah
// Pillars: Inheritance (Entity se), Encapsulation (cells private hain)
#pragma once
#include "Entity.h"
#include <vector>

class Fire : public Entity {
private:
    int width;
    int height;
    std::vector<std::vector<bool>> cells;  // true = cell jal rahi hai
    float spreadTimer;
    float spreadInterval;                  // jaise 3.0 second

public:
    Fire(int w, int h);

    void Update(float dt) override;
    void Draw() override;

    void Ignite(int x, int z);             // map se start cells ke liye
    bool IsOnFire(Vector3 pos) const;      // is jagah aag hai?
    void Extinguish(Vector3 pos);          // Najam ke extinguisher ke liye
};