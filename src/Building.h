// Building.h
// Phase 4: Composition ("has-a") + std::vector + collision + const correctness
#pragma once
#include "raylib.h"
#include <vector>

// Building ke paas zameen hai aur deewaron ki list hai ("has-a").
// Building khud Entity nahi hai (is-a nahi), is liye inherit nahi karti.
class Building {
private:
    Vector3 floorCenter;
    Vector3 floorSize;
    std::vector<BoundingBox> walls;          // har deewar ek 3D dabba

    // Center aur size se BoundingBox (min/max) bana kar walls mein daalta hai
    void AddWall(Vector3 center, Vector3 size);

public:
    Building();

    // const: ye functions Building ko badalte nahi, sirf dekhte hain
    void Draw() const;
    bool CollidesWithWall(const BoundingBox& box) const;
    const std::vector<BoundingBox>& GetWalls() const;
};