// Building.h
// Phase 4: Composition ("has-a") + std::vector + collision + const correctness
// Phase 8: exit zone (jeetne ki jagah)
#pragma once
#include "raylib.h"
#include <vector>

// Building ke paas zameen hai, deewaron ki list hai aur ek exit zone hai ("has-a").
// Building khud Entity nahi hai (is-a nahi), is liye inherit nahi karti.
class Building {
private:
    Vector3 floorCenter;
    Vector3 floorSize;
    std::vector<BoundingBox> walls;          // har deewar ek 3D dabba
    BoundingBox exitZone;                    // hara chaukor: yahan pohanchna hai

    // Center aur size se BoundingBox (min/max) bana kar walls mein daalta hai
    void AddWall(Vector3 center, Vector3 size);

public:
    Building();

    // const: ye functions Building ko badalte nahi, sirf dekhte hain
    void Draw() const;
    bool CollidesWithWall(const BoundingBox& box) const;
    bool IsInExit(Vector3 pos) const;        // kya ye point exit zone ke andar hai?
    const std::vector<BoundingBox>& GetWalls() const;
};