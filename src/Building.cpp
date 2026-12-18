// Building.cpp
#include "Building.h"
#include "rlgl.h"
#include "raymath.h"
#include "StaticModel.h"
#include <fstream>
#include <algorithm>
#include <cmath>
#include <queue>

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

// Mesh mein ek chaukor (4 kone, 2 triangle) jorta hai. p = kone (ulti ghari ki simt), uv = texture ke kone
static void AddQuad(Mesh& m, int& q, const Vector3 (&p)[4], const Vector2 (&uv)[4], Vector3 n, Color c)
{
    const int v = q * 4;                    // is chaukor ka pehla vertex
    for (int i = 0; i < 4; i++) {
        m.vertices[(v + i) * 3 + 0] = p[i].x;
        m.vertices[(v + i) * 3 + 1] = p[i].y;
        m.vertices[(v + i) * 3 + 2] = p[i].z;
        m.normals[(v + i) * 3 + 0]  = n.x;
        m.normals[(v + i) * 3 + 1]  = n.y;
        m.normals[(v + i) * 3 + 2]  = n.z;
        m.texcoords[(v + i) * 2 + 0] = uv[i].x;
        m.texcoords[(v + i) * 2 + 1] = uv[i].y;
        m.colors[(v + i) * 4 + 0] = c.r;
        m.colors[(v + i) * 4 + 1] = c.g;
        m.colors[(v + i) * 4 + 2] = c.b;
        m.colors[(v + i) * 4 + 3] = c.a;
    }
    const int order[6] = { 0, 1, 2, 0, 2, 3 };
    for (int i = 0; i < 6; i++) m.indices[q * 6 + i] = (unsigned short)(v + order[i]);
    q++;
}

// Ek deewar ki 5 satah (4 taraf + upar). Neeche wali nazar nahi aati.
static void AddWallToMesh(Mesh& m, int& q, const BoundingBox& w)
{
    const float x0 = w.min.x, x1 = w.max.x, y0 = w.min.y, y1 = w.max.y, z0 = w.min.z, z1 = w.max.z;
    const float ru = (x1 - x0) / TEX_WORLD;
    const float rd = (z1 - z0) / TEX_WORLD;
    const float rv = (y1 - y0) / TEX_WORLD;

    const Vector2 uvX[4] = { {0, 0}, {ru, 0}, {ru, rv}, {0, rv} };
    const Vector2 uvZ[4] = { {0, 0}, {rd, 0}, {rd, rv}, {0, rv} };

    AddQuad(m, q, { {x0, y0, z1}, {x1, y0, z1}, {x1, y1, z1}, {x0, y1, z1} }, uvX, {0, 0, 1},  WHITE);  // south
    AddQuad(m, q, { {x1, y0, z0}, {x0, y0, z0}, {x0, y1, z0}, {x1, y1, z0} }, uvX, {0, 0, -1}, WHITE);  // north
    AddQuad(m, q, { {x1, y0, z1}, {x1, y0, z0}, {x1, y1, z0}, {x1, y1, z1} }, uvZ, {1, 0, 0},  WHITE);  // east
    AddQuad(m, q, { {x0, y0, z0}, {x0, y0, z1}, {x0, y1, z1}, {x0, y1, z0} }, uvZ, {-1, 0, 0}, WHITE);  // west

    // Upar wali sath (camera upar se dekhta hai), thori gehri
    const Vector2 uvTop[4] = { {0, rd}, {0, 0}, {ru, 0}, {ru, rd} };
    AddQuad(m, q, { {x0, y1, z0}, {x0, y1, z1}, {x1, y1, z1}, {x1, y1, z0} }, uvTop, {0, 1, 0},
            { 190, 190, 190, 255 });
}

Building::Building()
    : wallTex{}, floorTex{}, texturesTried(false), wallTexLoaded(false), floorTexLoaded(false),
      wallMaterial{}, meshesBuilt(false)
{
    Clear();
    if (LoadFromFile("level1.txt"))    return;
    if (LoadFromFile("../level1.txt")) return;

    TraceLog(LOG_WARNING, "level1.txt nahi mili, purana chhota naqsha istemal ho raha hai");
    BuildFallback();
}

void Building::Clear() {
    UnloadWallMeshes();                     // naya naqsha = purane mesh bekaar
    walls.clear();
    wallRows.clear();
    npcStarts.clear();
    fireStarts.clear();
    medkitStarts.clear();
    extinguisherStarts.clear();
    floorTiles.clear();
    navBlocked.clear();
    navCols = 0;
    navRows = 0;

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
                AddWall({ (left + right) / 2.0f, H / 2.0f, z }, { right - left, H, T }, (int)r);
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

    BuildNavGrid();

    TraceLog(LOG_INFO, "Naqsha load hua: %s (%d x %d khane)", path.c_str(), (int)cols, (int)rows.size());
    return true;
}

// Purane naqshe mein khane 1 unit ke hain: z se row number
static int FallbackRow(float z) { return (int)std::floor(z + 10.0f); }

// Purana 20 x 20 ka naqsha, sirf tab jab level1.txt na mile
void Building::BuildFallback() {
    Clear();

    floorCenter = {0.0f, -0.1f, 0.0f};
    floorSize   = {20.0f, 0.2f, 20.0f};
    gridStep    = 1.0f;

    const float H = 3.0f;
    const float T = 0.5f;
    const float y = H / 2.0f;

    AddWall({ 0.0f, y, -10.0f}, {20.5f, H, T}, FallbackRow(-10.0f));    // north
    AddWall({ 0.0f, y,  10.0f}, {20.5f, H, T}, FallbackRow(10.0f));    // south
    AddWall({-10.0f, y,  0.0f}, {T, H, 20.0f}, FallbackRow(0.0f));    // west
    AddWall({ 10.0f, y,  0.0f}, {T, H, 20.0f}, FallbackRow(0.0f));    // east
    AddWall({-3.5f, y, -3.0f}, {13.0f, H, T}, FallbackRow(-3.0f));
    AddWall({ 4.0f, y,  6.0f}, {T, H, 8.0f}, FallbackRow(6.0f));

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

    BuildNavGrid();
}

void Building::AddWall(Vector3 center, Vector3 size, int row) {
    BoundingBox box;
    box.min = { center.x - size.x / 2.0f, center.y - size.y / 2.0f, center.z - size.z / 2.0f };
    box.max = { center.x + size.x / 2.0f, center.y + size.y / 2.0f, center.z + size.z / 2.0f };
    walls.push_back(box);
    wallRows.push_back(row);
}

// Har map row ki saari deewarein ek alag mesh mein. rowMeshes[r] = row r.
// Jis row mein deewar nahi, uska mesh khali rehta hai (vertexCount = 0).
void Building::EnsureWallMeshes() const {
    if (meshesBuilt || !wallTexLoaded) return;
    meshesBuilt = true;

    int rowCount = 0;
    for (int r : wallRows) rowCount = std::max(rowCount, r + 1);
    rowMeshes.assign((size_t)rowCount, Mesh{});

    int built = 0;
    for (int r = 0; r < rowCount; r++) {
        const int count = (int)std::count(wallRows.begin(), wallRows.end(), r);
        if (count == 0) continue;

        Mesh& m = rowMeshes[(size_t)r];
        m.vertexCount   = count * 5 * 4;
        m.triangleCount = count * 5 * 2;
        m.vertices  = (float*)MemAlloc(m.vertexCount * 3 * sizeof(float));
        m.normals   = (float*)MemAlloc(m.vertexCount * 3 * sizeof(float));
        m.texcoords = (float*)MemAlloc(m.vertexCount * 2 * sizeof(float));
        m.colors    = (unsigned char*)MemAlloc(m.vertexCount * 4);
        m.indices   = (unsigned short*)MemAlloc(m.triangleCount * 3 * sizeof(unsigned short));

        int q = 0;
        for (size_t i = 0; i < walls.size(); i++) {
            if (wallRows[i] == r) AddWallToMesh(m, q, walls[i]);
        }
        UploadMesh(&m, false);              // GPU par bhejo (false = baad mein badlega nahi)
        built++;
    }

    wallMaterial = LoadMaterialDefault();
    wallMaterial.maps[MATERIAL_MAP_DIFFUSE].texture = wallTex;

    TraceLog(LOG_INFO, "Wall meshes: %d (rows: %d, walls: %d)", built, rowCount, (int)walls.size());
}

void Building::UnloadWallMeshes() {
    if (meshesBuilt && IsWindowReady()) {
        for (Mesh& m : rowMeshes) {
            if (m.vertexCount > 0) UnloadMesh(m);
        }
        MemFree(wallMaterial.maps);         // UnloadMaterial nahi: wo wallTex ko bhi unload kar deta
    }
    rowMeshes.clear();
    wallMaterial = Material{};
    meshesBuilt  = false;
}

// Pehli dafa draw par textures load hoti hain (tab window khuli hoti hai). File na ho to rang istemal hota hai.
void Building::EnsureTextures() const {
    if (texturesTried) return;
    texturesTried = true;

    // Task 13: nayi texture pehle, na mile to purani (wall.png / floor.png)
    std::string p = FindImage("wall_concrete");
    if (p.empty()) p = FindImage("wall");
    if (!p.empty()) {
        wallTex = LoadTexture(p.c_str());
        SetTextureWrap(wallTex, TEXTURE_WRAP_REPEAT);       // texture dohrane ke liye zaroori
        SetTextureFilter(wallTex, TEXTURE_FILTER_BILINEAR);
        wallTexLoaded = (wallTex.id != 0);
        TraceLog(LOG_INFO, "Wall texture: %s", p.c_str());
    }

    p = FindImage("floor_wood");
    if (p.empty()) p = FindImage("floor");
    if (!p.empty()) {
        floorTex = LoadTexture(p.c_str());
        SetTextureWrap(floorTex, TEXTURE_WRAP_REPEAT);
        SetTextureFilter(floorTex, TEXTURE_FILTER_BILINEAR);
        floorTexLoaded = (floorTex.id != 0);
        TraceLog(LOG_INFO, "Floor texture: %s", p.c_str());
    }

    TraceLog(LOG_INFO, "Textures: wall=%d floor=%d", wallTexLoaded, floorTexLoaded);
}

void Building::UnloadTextures() {
    UnloadWallMeshes();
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
    EnsureWallMeshes();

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

    Vector3 signPos = { exitCenter.x, 2.3f, exitCenter.z };

    // Agar exit bahar ki deewar mein darwaza hai to hara raasta bahar road tak jata hai
    if (!walls.empty()) {
        float minX = 1e9f, maxX = -1e9f, minZ = 1e9f, maxZ = -1e9f;
        for (const BoundingBox& w : walls) {
            minX = std::min(minX, w.min.x); maxX = std::max(maxX, w.max.x);
            minZ = std::min(minZ, w.min.z); maxZ = std::max(maxZ, w.max.z);
        }
        const float PATH_LEN = 4.0f;
        const Color pathColor = { 40, 190, 90, 255 };
        const float eps = 0.1f;
        if (exitZone.max.z >= maxZ - eps) {          // south darwaza
            DrawCube({ exitCenter.x, 0.03f, maxZ + PATH_LEN / 2.0f }, exitW, 0.06f, PATH_LEN, pathColor);
            signPos.z = maxZ - 0.3f;
        } else if (exitZone.min.z <= minZ + eps) {   // north
            DrawCube({ exitCenter.x, 0.03f, minZ - PATH_LEN / 2.0f }, exitW, 0.06f, PATH_LEN, pathColor);
            signPos.z = minZ + 0.3f;
        } else if (exitZone.max.x >= maxX - eps) {   // east
            DrawCube({ maxX + PATH_LEN / 2.0f, 0.03f, exitCenter.z }, PATH_LEN, 0.06f, exitD, pathColor);
            signPos.x = maxX - 0.3f;
        } else if (exitZone.min.x <= minX + eps) {   // west
            DrawCube({ minX - PATH_LEN / 2.0f, 0.03f, exitCenter.z }, PATH_LEN, 0.06f, exitD, pathColor);
            signPos.x = minX + 0.3f;
        }
    }

    // Task 20: exit ka board deewar ki unchai ke andar, exit ke upar
    StaticModel::Draw("assets/models/exit_sign.glb", signPos, 0.9f);

    // Deewarein
    if (wallTexLoaded) {
        // Har row ka mesh alag draw hota hai (vertices pehle se duniya ki jagah par hain)
        for (const Mesh& m : rowMeshes) {
            if (m.vertexCount > 0) DrawMesh(m, wallMaterial, MatrixIdentity());
        }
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

// Lakeer (from -> to) ek deewar ke dabbe (x-z) se guzarti hai? "Slab" tareeqa:
// har axis par dekho lakeer dabbe mein kab dakhil aur kab bahar hoti hai.
static bool SegmentHitsBoxXZ(float fx, float fz, float dx, float dz, const BoundingBox& b) {
    float tmin = 0.0f, tmax = 1.0f;

    if (std::fabs(dx) < 1e-6f) {
        if (fx < b.min.x || fx > b.max.x) return false;      // x par samanay chalti hai, dabbe ke bahar
    } else {
        float t1 = (b.min.x - fx) / dx;
        float t2 = (b.max.x - fx) / dx;
        if (t1 > t2) std::swap(t1, t2);
        tmin = std::max(tmin, t1);
        tmax = std::min(tmax, t2);
        if (tmin > tmax) return false;
    }

    if (std::fabs(dz) < 1e-6f) {
        if (fz < b.min.z || fz > b.max.z) return false;
    } else {
        float t1 = (b.min.z - fz) / dz;
        float t2 = (b.max.z - fz) / dz;
        if (t1 > t2) std::swap(t1, t2);
        tmin = std::max(tmin, t1);
        tmax = std::min(tmax, t2);
        if (tmin > tmax) return false;
    }
    return true;
}

bool Building::HasLineOfSight(Vector3 from, Vector3 to) const {
    float dx = to.x - from.x;
    float dz = to.z - from.z;
    for (const BoundingBox& w : walls) {
        if (SegmentHitsBoxXZ(from.x, from.z, dx, dz, w)) return false;   // deewar beech mein
    }
    return true;
}

// ---------------------------------------------------------------------
// Navigation grid + BFS (Phase 10)
// ---------------------------------------------------------------------

// Zameen ko khanon mein baanto. Jis khane mein deewar aaye wo band.
// Khane ko thora sa chhota (shrink) lete hain, warna deewar ke saath chhute huye khane bhi band ho jate.
void Building::BuildNavGrid() {
    navStep    = gridStep;
    navCols    = (int)std::lround(floorSize.x / navStep);
    navRows    = (int)std::lround(floorSize.z / navStep);
    navOriginX = -floorSize.x / 2.0f;
    navOriginZ = -floorSize.z / 2.0f;
    navBlocked.assign((size_t)navCols * (size_t)navRows, 0);

    const float shrink = 0.1f;
    for (int r = 0; r < navRows; r++) {
        for (int c = 0; c < navCols; c++) {
            float x0 = navOriginX + (float)c * navStep;
            float z0 = navOriginZ + (float)r * navStep;
            BoundingBox tile;
            tile.min = { x0 + shrink,           0.1f, z0 + shrink };
            tile.max = { x0 + navStep - shrink, 2.0f, z0 + navStep - shrink };
            navBlocked[(size_t)r * navCols + c] = CollidesWithWall(tile) ? 1 : 0;
        }
    }
}

bool Building::NavBlocked(int c, int r) const {
    if (c < 0 || r < 0 || c >= navCols || r >= navRows) return true;   // bahar = deewar
    return navBlocked[(size_t)r * navCols + c] != 0;
}

bool Building::WorldToCell(Vector3 p, int& c, int& r) const {
    if (navCols <= 0 || navRows <= 0) return false;
    c = (int)std::floor((p.x - navOriginX) / navStep);
    r = (int)std::floor((p.z - navOriginZ) / navStep);
    return c >= 0 && r >= 0 && c < navCols && r < navRows;
}

// BFS (breadth-first search): start khane se lehron ki tarah phailta hai, jo khana pehle goal tak
// pohanche wahi sab se kam qadmon ka raasta hai. 8 simtein, lekin kone kaat kar (deewar ke kone se
// ragadte huye) tirchha nahi jata.
std::vector<Vector3> Building::FindPath(Vector3 from, Vector3 to) const {
    std::vector<Vector3> result;

    int sc, sr, gc, gr;
    if (!WorldToCell(from, sc, sr) || !WorldToCell(to, gc, gr)) return result;
    if (NavBlocked(gc, gr)) return result;                        // goal deewar mein
    if (sc == gc && sr == gr) { result.push_back(to); return result; }   // ek hi khana: seedha jao

    const int startIdx = sr * navCols + sc;     // start band ho (deewar se chipka) tab bhi theek: wahan se nikal jata hai
    const int goalIdx  = gr * navCols + gc;

    std::vector<int>  parent((size_t)navCols * navRows, -1);
    std::vector<char> visited((size_t)navCols * navRows, 0);
    std::queue<int>   q;
    visited[startIdx] = 1;
    q.push(startIdx);

    static const int DC[8] = { 1, -1, 0, 0,  1,  1, -1, -1 };
    static const int DR[8] = { 0,  0, 1, -1, 1, -1,  1, -1 };

    bool found = false;
    while (!q.empty() && !found) {
        int cur = q.front();
        q.pop();
        int cc = cur % navCols;
        int cr = cur / navCols;

        for (int i = 0; i < 8; i++) {
            int nc = cc + DC[i];
            int nr = cr + DR[i];
            if (NavBlocked(nc, nr)) continue;
            // Tirchhe qadam mein dono saath wale khane khule hone chahiye (kona na katay)
            if (i >= 4 && (NavBlocked(cc + DC[i], cr) || NavBlocked(cc, cr + DR[i]))) continue;

            int ni = nr * navCols + nc;
            if (visited[ni]) continue;
            visited[ni] = 1;
            parent[ni]  = cur;
            if (ni == goalIdx) { found = true; break; }
            q.push(ni);
        }
    }
    if (!found) return result;

    // Goal se start tak parent ke zariye wapas, phir ulta kar do
    std::vector<int> cells;
    for (int i = goalIdx; i != startIdx; i = parent[i]) cells.push_back(i);
    std::reverse(cells.begin(), cells.end());

    for (int idx : cells) {
        int c = idx % navCols;
        int r = idx / navCols;
        result.push_back({ navOriginX + ((float)c + 0.5f) * navStep, to.y,
                           navOriginZ + ((float)r + 0.5f) * navStep });
    }
    result.back() = to;     // aakhri point khane ka center nahi, asal jagah
    return result;
}

bool Building::IsInExit(Vector3 pos) const {
    return pos.x >= exitZone.min.x && pos.x <= exitZone.max.x &&
           pos.z >= exitZone.min.z && pos.z <= exitZone.max.z;
}

const BoundingBox& Building::GetExitZone() const { return exitZone; }

const std::vector<BoundingBox>& Building::GetWalls() const { return walls; }

Vector3 Building::GetPlayerStart() const                         { return playerStart; }
const std::vector<Vector3>& Building::GetNpcStarts() const         { return npcStarts; }
const std::vector<Vector3>& Building::GetFireStarts() const        { return fireStarts; }
const std::vector<Vector3>& Building::GetMedkitStarts() const      { return medkitStarts; }
const std::vector<Vector3>& Building::GetExtinguisherStarts() const { return extinguisherStarts; }
const std::vector<Vector3>& Building::GetFloorTiles() const       { return floorTiles; }