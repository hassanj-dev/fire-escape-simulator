// Building.h
// Phase 4: Composition ("has-a") + std::vector + collision + const correctness
// Phase 8: exit zone (jeetne ki jagah)
// Phase 9: naqsha text file se load hota hai (File I/O), textures (deewar, zameen)
#pragma once
#include "raylib.h"
#include <string>
#include <vector>

// Building ke paas zameen hai, deewaron ki list hai aur ek exit zone hai ("has-a").
// Building khud Entity nahi hai (is-a nahi), is liye inherit nahi karti.
class Building {
private:
    Vector3 floorCenter;
    Vector3 floorSize;
    float   gridStep;                        // zameen ke khanon ka size
    std::vector<BoundingBox> walls;          // har deewar ek 3D dabba
    BoundingBox exitZone;                    // hara chaukor: yahan pohanchna hai

    // Naqshe se milne wali shuru ki jagahein (Game inhein parhta hai)
    Vector3 playerStart;
    std::vector<Vector3> npcStarts;
    std::vector<Vector3> fireStarts;
    std::vector<Vector3> medkitStarts;
    std::vector<Vector3> extinguisherStarts;
    std::vector<Vector3> floorTiles;         // khali jagahein (nayi aag yahan lagti hai)

    // Textures. Building window se PEHLE ban jati hai, isliye pehli Draw par load hoti hain.
    // Draw() const hai, is liye ye "mutable" hain (const function mein bhi badal sakti hain).
    mutable Texture2D wallTex;
    mutable Texture2D floorTex;
    mutable bool texturesTried;
    mutable bool wallTexLoaded;
    mutable bool floorTexLoaded;
    void EnsureTextures() const;

    // Center aur size se BoundingBox (min/max) bana kar walls mein daalta hai
    void AddWall(Vector3 center, Vector3 size);
    void Clear();                            // sab kuch khali karo
    void BuildFallback();                    // file na mile to purana chhota naqsha

public:
    Building();                              // level1.txt load karta hai, warna fallback

    // File se naqsha parhta hai. true = kamyab.
    bool LoadFromFile(const std::string& path);

    // const: ye functions Building ko badalte nahi, sirf dekhte hain
    void Draw() const;
    bool CollidesWithWall(const BoundingBox& box) const;
    bool IsInExit(Vector3 pos) const;        // kya ye point exit zone ke andar hai?
    const std::vector<BoundingBox>& GetWalls() const;

    Vector3 GetPlayerStart() const;
    const std::vector<Vector3>& GetNpcStarts() const;
    const std::vector<Vector3>& GetFireStarts() const;
    const std::vector<Vector3>& GetMedkitStarts() const;
    const std::vector<Vector3>& GetExtinguisherStarts() const;
    const std::vector<Vector3>& GetFloorTiles() const;

    void UnloadTextures();                   // window band hone se PEHLE bulao
};