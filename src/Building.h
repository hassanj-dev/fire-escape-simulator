// Building.h
// Phase 4: Composition ("has-a") + std::vector + collision + const correctness
// Phase 8: exit zone (jeetne ki jagah)
// Phase 9: naqsha text file se load hota hai (File I/O), textures (deewar, zameen)
// Phase 10: navigation grid + BFS raasta (NPC deewaron mein na atkay)
// Task 11: har map row ki deewarein alag mesh mein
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
    std::vector<BoundingBox> walls;          // har deewar ek 3D dabba (takrao ke liye)
    std::vector<int> wallRows;               // wallRows[i] = walls[i] kis map row mein hai
    BoundingBox exitZone;                    // hara chaukor: yahan pohanchna hai

    // Naqshe se milne wali shuru ki jagahein (Game inhein parhta hai)
    Vector3 playerStart;
    std::vector<Vector3> npcStarts;
    std::vector<Vector3> fireStarts;
    std::vector<Vector3> medkitStarts;
    std::vector<Vector3> extinguisherStarts;
    std::vector<Vector3> floorTiles;         // khali jagahein (nayi aag yahan lagti hai)

    // Navigation grid: zameen ke khano ki list, har khana khula (0) ya band (1).
    // BuildNavGrid() deewaron se khud nikalti hai, is liye file aur fallback dono naqshon par chalti hai.
    std::vector<char> navBlocked;
    int   navCols    = 0;
    int   navRows    = 0;
    float navOriginX = 0.0f;                 // grid ka north-west kona
    float navOriginZ = 0.0f;
    float navStep    = 1.0f;                 // ek khane ka size

    // Textures. Building window se PEHLE ban jati hai, isliye pehli Draw par load hoti hain.
    // Draw() const hai, is liye ye "mutable" hain (const function mein bhi badal sakti hain).
    mutable Texture2D wallTex;
    mutable Texture2D floorTex;
    mutable bool texturesTried;
    mutable bool wallTexLoaded;
    mutable bool floorTexLoaded;
    void EnsureTextures() const;

    // Deewaron ke mesh: ek row = ek mesh. Textures ki tarah pehli Draw par bante hain.
    mutable std::vector<Mesh> rowMeshes;
    mutable Material wallMaterial;
    mutable bool meshesBuilt;
    void EnsureWallMeshes() const;
    void UnloadWallMeshes();

    // Center aur size se BoundingBox (min/max) bana kar walls mein daalta hai
    void AddWall(Vector3 center, Vector3 size, int row);
    void Clear();                            // sab kuch khali karo
    void BuildFallback();                    // file na mile to purana chhota naqsha
    void BuildNavGrid();                     // walls se navBlocked banao
    bool NavBlocked(int c, int r) const;     // grid ke bahar bhi true (band)
    bool WorldToCell(Vector3 p, int& c, int& r) const;   // false = grid ke bahar

public:
    Building();                              // level1.txt load karta hai, warna fallback

    // File se naqsha parhta hai. true = kamyab.
    bool LoadFromFile(const std::string& path);

    // const: ye functions Building ko badalte nahi, sirf dekhte hain
    void Draw() const;
    bool CollidesWithWall(const BoundingBox& box) const;
    bool IsInExit(Vector3 pos) const;        // kya ye point exit zone ke andar hai?
    // Kya from se to tak seedhi lakeer bina kisi deewar se guzre jati hai? (upar se, x-z par)
    bool HasLineOfSight(Vector3 from, Vector3 to) const;

    // BFS se from se to tak raasta (khanon ke beech ke points). Aakhri point hamesha 'to' hota hai.
    // Khali vector = raasta nahi mila (ya to deewar mein/grid ke bahar hai).
    std::vector<Vector3> FindPath(Vector3 from, Vector3 to) const;
    const BoundingBox& GetExitZone() const;  // exit ka dabba (aag spawn exit se door rakhne ke liye)
    const std::vector<BoundingBox>& GetWalls() const;

    Vector3 GetPlayerStart() const;
    const std::vector<Vector3>& GetNpcStarts() const;
    const std::vector<Vector3>& GetFireStarts() const;
    const std::vector<Vector3>& GetMedkitStarts() const;
    const std::vector<Vector3>& GetExtinguisherStarts() const;
    const std::vector<Vector3>& GetFloorTiles() const;

    void UnloadTextures();                   // window band hone se PEHLE bulao (mesh bhi yahin free)
};