// Building.cpp
#include "Building.h"

Building::Building() {
    // Zameen: 20 x 20. Upar ki sath y = 0 par hai, taake cube (y 0..1) us par khara ho
    floorCenter = {0.0f, -0.1f, 0.0f};
    floorSize   = {20.0f, 0.2f, 20.0f};

    const float H = 3.0f;          // deewar ki unchai
    const float T = 0.5f;          // deewar ki motai
    const float y = H / 2.0f;      // center ki unchai (deewar zameen par tikti hai)

    // Bahar ki 4 deewarein
    AddWall({ 0.0f, y, -10.0f}, {20.5f, H, T});    // north
    AddWall({ 0.0f, y,  10.0f}, {20.5f, H, T});    // south
    AddWall({-10.0f, y,  0.0f}, {T, H, 20.0f});    // west
    AddWall({ 10.0f, y,  0.0f}, {T, H, 20.0f});    // east

    // Andar ki 2 deewarein (beech mein guzarne ki jagah chhodi hai)
    AddWall({-3.5f, y, -3.0f}, {13.0f, H, T});     // x: -10 se 3 tak, z = -3
    AddWall({ 4.0f, y,  6.0f}, {T, H, 8.0f});      // z: 2 se 10 tak, x = 4

    // Exit: south-west kone mein 3 x 3 ka hissa
    exitZone.min = { -9.75f, 0.0f, 6.75f };
    exitZone.max = { -6.75f, 0.1f, 9.75f };
}

void Building::AddWall(Vector3 center, Vector3 size) {
    BoundingBox box;
    box.min = { center.x - size.x / 2.0f, center.y - size.y / 2.0f, center.z - size.z / 2.0f };
    box.max = { center.x + size.x / 2.0f, center.y + size.y / 2.0f, center.z + size.z / 2.0f };
    walls.push_back(box);
}

void Building::Draw() const {
    // Zameen
    DrawCube(floorCenter, floorSize.x, floorSize.y, floorSize.z, LIGHTGRAY);

    // Zameen par khane (grid), thora sa upar taake zameen ke saath na jhilmilaye
    for (int i = -10; i <= 10; i++) {
        DrawLine3D({(float)i, 0.01f, -10.0f}, {(float)i, 0.01f, 10.0f}, GRAY);
        DrawLine3D({-10.0f, 0.01f, (float)i}, {10.0f, 0.01f, (float)i}, GRAY);
    }

    // Exit zone: hara chaukor
    Vector3 exitCenter = { (exitZone.min.x + exitZone.max.x) / 2.0f, 0.03f,
                           (exitZone.min.z + exitZone.max.z) / 2.0f };
    float exitW = exitZone.max.x - exitZone.min.x;
    float exitD = exitZone.max.z - exitZone.min.z;
    DrawCube(exitCenter, exitW, 0.06f, exitD, GREEN);
    DrawCubeWires(exitCenter, exitW, 0.06f, exitD, DARKGREEN);

    // Deewarein: BoundingBox se wapas center aur size nikaal kar draw
    for (const BoundingBox& w : walls) {
        Vector3 center = { (w.min.x + w.max.x) / 2.0f,
                           (w.min.y + w.max.y) / 2.0f,
                           (w.min.z + w.max.z) / 2.0f };
        Vector3 size   = { w.max.x - w.min.x,
                           w.max.y - w.min.y,
                           w.max.z - w.min.z };
        DrawCube(center, size.x, size.y, size.z, BEIGE);
        DrawCubeWires(center, size.x, size.y, size.z, DARKBROWN);
    }
}

bool Building::CollidesWithWall(const BoundingBox& box) const {
    for (const BoundingBox& wall : walls) {
        if (CheckCollisionBoxes(box, wall)) return true;
    }
    return false;
}

bool Building::IsInExit(Vector3 pos) const {
    return pos.x >= exitZone.min.x && pos.x <= exitZone.max.x &&
           pos.z >= exitZone.min.z && pos.z <= exitZone.max.z;
}

const std::vector<BoundingBox>& Building::GetWalls() const {
    return walls;
}