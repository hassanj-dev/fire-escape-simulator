// Building.cpp
#include "Building.h"
#include "rlgl.h"
#include <fstream>
#include <algorithm>

static const float TILE_SIZE   = 2.0f;   // naqshe ka ek khana = 2 x 2 unit (player 1 unit chaura hai, darwaza 2 unit)
static const float WALL_HEIGHT = 3.0f;   // deewar ki unchai
static const float TEX_WORLD   = 2.0f;   // texture ki ek tasveer itne unit par (chhota = zyada dohrao)

// "assets/textures/<naam>" ke saath .png ya .jpg dhoondta hai
static std::string FindImage(const char* base) {
    const char* exts[] = { ".png", ".jpg", ".jpeg" };
    for (const char* ext : exts) {
        std::string path = std::string("assets/textures/") + base + ext;
        if (FileExists(path.c_str())) return path;
    }
    return "";
}

// Seedha (upar se nazar aane wala) chaukor, texture baar baar dohrata hai (rx x rz dafa)
static void DrawTopQuad(Texture2D tex, float x0, float x1, float z0, float z1, float y,
                        float rx, float rz, Color c)
{
    rlSetTexture(tex.id);
    rlBegin(RL_QUADS);
        rlColor4ub(c.r, c.g, c.b, c.a);
        rlNormal3f(0.0f, 1.0f, 0.0f);
        rlTexCoord2f(0.0f, rz);   rlVertex3f(x0, y, z0);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x0, y, z1);
        rlTexCoord2f(rx, 0.0f);   rlVertex3f(x1, y, z1);
        rlTexCoord2f(rx, rz);     rlVertex3f(x1, y, z0);
    rlEnd();
    rlSetTexture(0);
}

// Khadi deewar ki ek taraf: neeche ke do kone (xa,za) aur (xb,zb), unchai h
static void DrawSideQuad(Texture2D tex, float xa, float za, float xb, float zb,
                         float y0, float h, float ru, float rv, Color c)
{
    rlSetTexture(tex.id);
    rlBegin(RL_QUADS);
        rlColor4ub(c.r, c.g, c.b, c.a);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(xa, y0,     za);
        rlTexCoord2f(ru,   0.0f); rlVertex3f(xb, y0,     zb);
        rlTexCoord2f(ru,   rv);   rlVertex3f(xb, y0 + h, zb);
        rlTexCoord2f(0.0f, rv);   rlVertex3f(xa, y0 + h, za);
    rlEnd();
    rlSetTexture(0);
}

Building::Building()
    : wallTex{}, floorTex{}, texturesTried(false), wallTexLoaded(false), floorTexLoaded(false)
{
    Clear();
    if (LoadFromFile("level1.txt"))    return;
    if (LoadFromFile("../level1.txt")) return;

    TraceLog(LOG_WARNING, "level1.txt nahi mili, purana chhota naqsha istemal ho raha hai");
    BuildFallback();
}

void Building::Clear() {
    walls.clear();
    npcStarts.clear();
    fireStarts.clear();
    medkitStarts.clear();
    extinguisherStarts.clear();
    floorTiles.clear();

    floorCenter = {0.0f, -0.1f, 0.0f};
    floorSize   = {20.0f, 0.2f, 20.0f};
    gridStep    = 1.0f;
    exitZone.min = {0.0f, 0.0f, 0.0f};
    exitZone.max = {0.0f, 0.0f, 0.0f};
    playerStart  = {0.0f, 0.5f, 0.0f};
}

// ---------------------------------------------------------------------
// Naqsha file se parhna (std::ifstream)
// Row 0 = north (z manfi), column 0 = west (x manfi). Naqsha (0,0) par beech mein hota hai.
// ---------------------------------------------------------------------
bool Building::LoadFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;                       // file khuli hi nahi

    std::vector<std::string> rows;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // Windows ka \r
        if (line.empty()) continue;
        rows.push_back(line);
    }
    if (rows.empty()) return false;

    Clear();

    // Sab rows ki lambai barabar karo (chhoti row ke aage deewar laga do)
    size_t cols = 0;
    for (const std::string& r : rows) cols = std::max(cols, r.size());
    for (std::string& r : rows) r.resize(cols, '#');

    const float T = TILE_SIZE;
    const float H = WALL_HEIGHT;
    const float originX = (float)cols * T / 2.0f;
    const float originZ = (float)rows.size() * T / 2.0f;

    bool  hasPlayer = false;
    bool  hasExit   = false;
    float exitMinX = 0.0f, exitMaxX = 0.0f, exitMinZ = 0.0f, exitMaxZ = 0.0f;

    for (size_t r = 0; r < rows.size(); r++) {
        float z = ((float)r + 0.5f) * T - originZ;          // khane ka center (z)

        size_t c = 0;
        while (c < cols) {
            char ch = rows[r][c];

            // Barabar barabar ki deewarein ek hi lambi deewar bana do (kam boxes, tez takrao)
            if (ch == '#') {
                size_t start = c;
                while (c < cols && rows[r][c] == '#') c++;
                float left  = (float)start * T - originX;
                float right = (float)c * T - originX;
                AddWall({ (left + right) / 2.0f, H / 2.0f, z }, { right - left, H, T });
                continue;
            }

            float x = ((float)c + 0.5f) * T - originX;      // khane ka center (x)

            switch (ch) {
                case 'P':
                    playerStart = { x, 0.5f, z };
                    hasPlayer = true;
                    break;
                case 'N': npcStarts.push_back({ x, 0.5f, z });          break;
                case 'F': fireStarts.push_back({ x, 0.0f, z });         break;
                case 'H': medkitStarts.push_back({ x, 0.0f, z });       break;
                case 'X': extinguisherStarts.push_back({ x, 0.0f, z }); break;
                case 'E': {
                    float x0 = (float)c * T - originX;
                    float x1 = (float)(c + 1) * T - originX;
                    float z0 = (float)r * T - originZ;
                    float z1 = (float)(r + 1) * T - originZ;
                    if (!hasExit) {
                        exitMinX = x0; exitMaxX = x1; exitMinZ = z0; exitMaxZ = z1;
                        hasExit = true;
                    } else {
                        exitMinX = std::min(exitMinX, x0);
                        exitMaxX = std::max(exitMaxX, x1);
                        exitMinZ = std::min(exitMinZ, z0);
                        exitMaxZ = std::max(exitMaxZ, z1);
                    }
                    break;
                }
                default: break;                                         // '.' ya koi aur: khali zameen
            }

            // Nayi aag ke liye khali jagahein (exit aur player ki shuru wali jagah chhod kar)
            if (ch != 'E' && ch != 'P') floorTiles.push_back({ x, 0.0f, z });

            c++;
        }
    }

    if (!hasPlayer || !hasExit) {
        TraceLog(LOG_ERROR, "Naqshe mein P (player) ya E (exit) nahi hai: %s", path.c_str());
        return false;
    }

    floorCenter  = { 0.0f, -0.1f, 0.0f };
    floorSize    = { (float)cols * T, 0.2f, (float)rows.size() * T };
    gridStep     = T;
    exitZone.min = { exitMinX, 0.0f, exitMinZ };
    exitZone.max = { exitMaxX, 0.1f, exitMaxZ };

    TraceLog(LOG_INFO, "Naqsha load hua: %s (%d x %d khane)", path.c_str(), (int)cols, (int)rows.size());
    return true;
}

// Purana 20 x 20 ka naqsha, sirf tab jab level1.txt na mile
void Building::BuildFallback() {
    Clear();

    floorCenter = {0.0f, -0.1f, 0.0f};
    floorSize   = {20.0f, 0.2f, 20.0f};
    gridStep    = 1.0f;

    const float H = 3.0f;
    const float T = 0.5f;
    const float y = H / 2.0f;

    AddWall({ 0.0f, y, -10.0f}, {20.5f, H, T});    // north
    AddWall({ 0.0f, y,  10.0f}, {20.5f, H, T});    // south
    AddWall({-10.0f, y,  0.0f}, {T, H, 20.0f});    // west
    AddWall({ 10.0f, y,  0.0f}, {T, H, 20.0f});    // east
    AddWall({-3.5f, y, -3.0f}, {13.0f, H, T});
    AddWall({ 4.0f, y,  6.0f}, {T, H, 8.0f});

    exitZone.min = { -9.75f, 0.0f, 6.75f };
    exitZone.max = { -6.75f, 0.1f, 9.75f };

    playerStart = { 0.0f, 0.5f, 0.0f };
    npcStarts.push_back({ 7.0f, 0.5f, -1.0f });
    fireStarts.push_back({ -6.0f, 0.0f, 5.0f });
    fireStarts.push_back({  7.0f, 0.0f, -6.0f });
    medkitStarts.push_back({ 7.0f, 0.0f, 6.0f });
    medkitStarts.push_back({ -6.0f, 0.0f, -6.0f });
    extinguisherStarts.push_back({ 2.0f, 0.0f, 3.0f });

    for (int x = -8; x <= 8; x++) {
        for (int z = -8; z <= 8; z++) {
            floorTiles.push_back({ (float)x, 0.0f, (float)z });
        }
    }
}

void Building::AddWall(Vector3 center, Vector3 size) {
    BoundingBox box;
    box.min = { center.x - size.x / 2.0f, center.y - size.y / 2.0f, center.z - size.z / 2.0f };
    box.max = { center.x + size.x / 2.0f, center.y + size.y / 2.0f, center.z + size.z / 2.0f };
    walls.push_back(box);
}

// Pehli dafa draw par textures load hoti hain (tab window khuli hoti hai). File na ho to rang istemal hota hai.
void Building::EnsureTextures() const {
    if (texturesTried) return;
    texturesTried = true;

    std::string p = FindImage("wall");
    if (!p.empty()) {
        wallTex = LoadTexture(p.c_str());
        SetTextureWrap(wallTex, TEXTURE_WRAP_REPEAT);       // texture dohrane ke liye zaroori
        SetTextureFilter(wallTex, TEXTURE_FILTER_BILINEAR);
        wallTexLoaded = (wallTex.id != 0);
    }

    p = FindImage("floor");
    if (!p.empty()) {
        floorTex = LoadTexture(p.c_str());
        SetTextureWrap(floorTex, TEXTURE_WRAP_REPEAT);
        SetTextureFilter(floorTex, TEXTURE_FILTER_BILINEAR);
        floorTexLoaded = (floorTex.id != 0);
    }

    TraceLog(LOG_INFO, "Textures: wall=%d floor=%d", wallTexLoaded, floorTexLoaded);
}

void Building::UnloadTextures() {
    if (IsWindowReady()) {
        if (wallTexLoaded)  UnloadTexture(wallTex);
        if (floorTexLoaded) UnloadTexture(floorTex);
    }
    wallTexLoaded  = false;
    floorTexLoaded = false;
    texturesTried  = false;
}

void Building::Draw() const {
    EnsureTextures();

    float halfW = floorSize.x / 2.0f;
    float halfD = floorSize.z / 2.0f;

    // Zameen
    if (floorTexLoaded) {
        DrawTopQuad(floorTex, -halfW, halfW, -halfD, halfD, 0.0f,
                    floorSize.x / TEX_WORLD, floorSize.z / TEX_WORLD, WHITE);
    } else {
        DrawCube(floorCenter, floorSize.x, floorSize.y, floorSize.z, LIGHTGRAY);

        // Zameen par khane (grid), thora sa upar taake zameen ke saath na jhilmilaye
        for (float x = -halfW; x <= halfW + 0.001f; x += gridStep) {
            DrawLine3D({x, 0.01f, -halfD}, {x, 0.01f, halfD}, GRAY);
        }
        for (float z = -halfD; z <= halfD + 0.001f; z += gridStep) {
            DrawLine3D({-halfW, 0.01f, z}, {halfW, 0.01f, z}, GRAY);
        }
    }

    // Exit zone: hara chaukor
    Vector3 exitCenter = { (exitZone.min.x + exitZone.max.x) / 2.0f, 0.03f,
                           (exitZone.min.z + exitZone.max.z) / 2.0f };
    float exitW = exitZone.max.x - exitZone.min.x;
    float exitD = exitZone.max.z - exitZone.min.z;
    DrawCube(exitCenter, exitW, 0.06f, exitD, GREEN);
    DrawCubeWires(exitCenter, exitW, 0.06f, exitD, DARKGREEN);

    // Deewarein
    if (wallTexLoaded) {
        // Pehle jama kiya hua kaam draw karo, phir culling band (taake kisi bhi taraf se nazar aaye)
        rlDrawRenderBatchActive();
        rlDisableBackfaceCulling();

        for (const BoundingBox& w : walls) {
            float sx = w.max.x - w.min.x;
            float sz = w.max.z - w.min.z;
            float h  = w.max.y - w.min.y;
            float rv = h / TEX_WORLD;

            DrawSideQuad(wallTex, w.min.x, w.max.z, w.max.x, w.max.z, w.min.y, h, sx / TEX_WORLD, rv, WHITE);  // south
            DrawSideQuad(wallTex, w.max.x, w.min.z, w.min.x, w.min.z, w.min.y, h, sx / TEX_WORLD, rv, WHITE);  // north
            DrawSideQuad(wallTex, w.max.x, w.max.z, w.max.x, w.min.z, w.min.y, h, sz / TEX_WORLD, rv, WHITE);  // east
            DrawSideQuad(wallTex, w.min.x, w.min.z, w.min.x, w.max.z, w.min.y, h, sz / TEX_WORLD, rv, WHITE);  // west

            // Upar wali sath (camera upar se dekhta hai), thori gehri
            DrawTopQuad(wallTex, w.min.x, w.max.x, w.min.z, w.max.z, w.max.y,
                        sx / TEX_WORLD, sz / TEX_WORLD, { 190, 190, 190, 255 });
        }

        rlDrawRenderBatchActive();
        rlEnableBackfaceCulling();
    } else {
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

const std::vector<BoundingBox>& Building::GetWalls() const { return walls; }

Vector3 Building::GetPlayerStart() const                         { return playerStart; }
const std::vector<Vector3>& Building::GetNpcStarts() const         { return npcStarts; }
const std::vector<Vector3>& Building::GetFireStarts() const        { return fireStarts; }
const std::vector<Vector3>& Building::GetMedkitStarts() const      { return medkitStarts; }
const std::vector<Vector3>& Building::GetExtinguisherStarts() const { return extinguisherStarts; }
const std::vector<Vector3>& Building::GetFloorTiles() const       { return floorTiles; }