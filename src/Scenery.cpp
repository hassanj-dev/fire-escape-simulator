// Scenery.cpp
#include "Scenery.h"
#include "Building.h"
#include "StaticModel.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>
#include <vector>

// ---- Tuning: yahan se manzar badlein ----
static const float ROAD_GAP     = 2.0f;    // building aur road ke beech khali patti
static const float ROAD_WIDTH   = 8.0f;
static const float ROAD_TEX     = 8.0f;    // road ki texture itne unit par ek dafa
static const float TREE_SPACING = 6.0f;
static const float CAR_YAW      = 90.0f;   // gaadiyon ka rukh: ulta lage to -90 ya 0 / 180 likhein
static const Color GRASS        = { 86, 140, 72, 255 };

static const char* TREES[] = {
    "assets/models/nature/tree_default.glb",
    "assets/models/nature/tree_oak.glb",
    "assets/models/nature/tree_tall.glb"
};
static const char* CARS[] = {
    "assets/models/cars/sedan.glb",
    "assets/models/cars/taxi.glb",
    "assets/models/cars/suv.glb",
    "assets/models/cars/police.glb",
    "assets/models/cars/van.glb",
    "assets/models/cars/hatchback-sports.glb"
};
static const char* FIRETRUCK = "assets/models/cars/firetruck.glb";

struct Prop { const char* path; Vector3 pos; float height; float yaw; bool tree; };

static std::vector<Prop> props;
static bool  laidOut = false;
static float minX = 0, maxX = 0, minZ = 0, maxZ = 0;     // building ka daayra

static Texture2D roadTex   = {};
static bool      roadTried = false;
static bool      roadOk    = false;

// Hamesha ek jaisa "random": har run mein darakht wahi jagah rahein
static float Rand01(int i) {
    unsigned s = (unsigned)i * 2654435761u;
    s ^= s >> 15; s *= 2246822519u; s ^= s >> 13;
    return (float)(s & 0xFFFF) / 65535.0f;
}

static void Layout(const Building& b) {
    laidOut = true;
    const std::vector<BoundingBox>& walls = b.GetWalls();
    if (walls.empty()) return;

    minX = minZ = 1e9f; maxX = maxZ = -1e9f;
    for (const BoundingBox& w : walls) {
        minX = std::min(minX, w.min.x); maxX = std::max(maxX, w.max.x);
        minZ = std::min(minZ, w.min.z); maxZ = std::max(maxZ, w.max.z);
    }

    const float roadMinX = minX - ROAD_GAP - ROAD_WIDTH, roadMaxX = maxX + ROAD_GAP + ROAD_WIDTH;
    const float roadMinZ = minZ - ROAD_GAP - ROAD_WIDTH, roadMaxZ = maxZ + ROAD_GAP + ROAD_WIDTH;
    const float midN = minZ - ROAD_GAP - ROAD_WIDTH / 2.0f;   // road ki beech wali lakeer
    const float midS = maxZ + ROAD_GAP + ROAD_WIDTH / 2.0f;
    const float midW = minX - ROAD_GAP - ROAD_WIDTH / 2.0f;
    const float midE = maxX + ROAD_GAP + ROAD_WIDTH / 2.0f;

    // Firetruck: exit ke sab se qareeb wali road par, exit ke saamne
    const BoundingBox& ex = b.GetExitZone();
    const float ecx = (ex.min.x + ex.max.x) / 2.0f, ecz = (ex.min.z + ex.max.z) / 2.0f;
    const float hw = (maxX - minX) / 2.0f, hd = (maxZ - minZ) / 2.0f;
    const float cx = (maxX + minX) / 2.0f, cz = (maxZ + minZ) / 2.0f;
    Vector3 truck; float truckYaw;
    bool truckOnNS = std::fabs(ecz - cz) / hd >= std::fabs(ecx - cx) / hw;
    // Gaari darwaze ke saamne nahi, thori side par khadi (taake hara raasta khula rahe)
    if (truckOnNS) { truck = { ecx + 8.0f, 0.0f, (ecz > cz) ? midS : midN }; truckYaw = CAR_YAW; }
    else           { truck = { (ecx > cx) ? midE : midW, 0.0f, ecz + 8.0f }; truckYaw = 0.0f; }
    props.push_back({ FIRETRUCK, truck, 3.2f, truckYaw, false });

    // Gaadiyan: road par khadi, firetruck ki jagah chhod kar
    int n = 0;
    auto parkRow = [&](bool alongX, float fixed, float from, float to) {
        for (float t = from + 6.0f; t < to - 6.0f; t += 12.0f + 6.0f * Rand01(n)) {
            Vector3 p = alongX ? Vector3{ t, 0.0f, fixed + (Rand01(n + 50) - 0.5f) * 3.0f }
                               : Vector3{ fixed + (Rand01(n + 50) - 0.5f) * 3.0f, 0.0f, t };
            n++;
            if (std::fabs(p.x - truck.x) < 8.0f && std::fabs(p.z - truck.z) < 8.0f) continue;
            if (Rand01(n + 99) < 0.25f) continue;                          // kuch khali jagahein
            props.push_back({ CARS[n % 6], p, 1.6f, alongX ? CAR_YAW : 0.0f, false });
        }
    };
    parkRow(true,  midN, roadMinX, roadMaxX);
    parkRow(true,  midS, roadMinX, roadMaxX);
    parkRow(false, midW, roadMinZ, roadMaxZ);
    parkRow(false, midE, roadMinZ, roadMaxZ);

    // Darakht: road ke bahar ek patti mein
    const float tx0 = roadMinX - 5.0f, tx1 = roadMaxX + 5.0f, tz0 = roadMinZ - 5.0f, tz1 = roadMaxZ + 5.0f;
    int k = 0;
    auto tree = [&](float x, float z) {
        float r = Rand01(k * 7 + 3);
        props.push_back({ TREES[k % 3], { x + (r - 0.5f) * 3.0f, 0.0f, z + (Rand01(k * 5 + 1) - 0.5f) * 3.0f },
                          3.5f + 2.0f * Rand01(k * 3 + 2), 360.0f * r, true });
        k++;
    };
    for (float x = tx0; x <= tx1; x += TREE_SPACING) { tree(x, tz0); tree(x, tz1); }
    for (float z = tz0 + TREE_SPACING; z < tz1; z += TREE_SPACING) { tree(tx0, z); tree(tx1, z); }
}

// Seedha chaukor, texture dohrata hai. Building::DrawTopQuad jaisa, wahi ghumao (upar ki taraf).
static void RoadQuad(float x0, float x1, float z0, float z1, float y) {
    if (!roadOk) { DrawCube({ (x0 + x1) / 2, y - 0.02f, (z0 + z1) / 2 }, x1 - x0, 0.04f, z1 - z0, DARKGRAY); return; }
    float rx = (x1 - x0) / ROAD_TEX, rz = (z1 - z0) / ROAD_TEX;
    rlSetTexture(roadTex.id);
    rlBegin(RL_QUADS);
        rlColor4ub(255, 255, 255, 255);
        rlNormal3f(0.0f, 1.0f, 0.0f);
        rlTexCoord2f(0.0f, rz);   rlVertex3f(x0, y, z0);
        rlTexCoord2f(0.0f, 0.0f); rlVertex3f(x0, y, z1);
        rlTexCoord2f(rx, 0.0f);   rlVertex3f(x1, y, z1);
        rlTexCoord2f(rx, rz);     rlVertex3f(x1, y, z0);
    rlEnd();
    rlSetTexture(0);
}

void Scenery::Draw(const Building& b) {
    if (!laidOut) Layout(b);
    if (props.empty()) return;

    if (!roadTried) {
        roadTried = true;
        if (FileExists("assets/textures/road_asphalt.png")) {
            roadTex = LoadTexture("assets/textures/road_asphalt.png");
            SetTextureWrap(roadTex, TEXTURE_WRAP_REPEAT);
            SetTextureFilter(roadTex, TEXTURE_FILTER_BILINEAR);
            roadOk = (roadTex.id != 0);
        }
        TraceLog(LOG_INFO, "Road texture: %d", roadOk);
    }

    // Zameen (ghaas)
    DrawPlane({ (minX + maxX) / 2.0f, -0.05f, (minZ + maxZ) / 2.0f }, { 400.0f, 400.0f }, GRASS);

    // Road: building ke gird chaar patti
    const float ix0 = minX - ROAD_GAP, ix1 = maxX + ROAD_GAP, iz0 = minZ - ROAD_GAP, iz1 = maxZ + ROAD_GAP;
    const float ox0 = ix0 - ROAD_WIDTH, ox1 = ix1 + ROAD_WIDTH, oz0 = iz0 - ROAD_WIDTH, oz1 = iz1 + ROAD_WIDTH;
    RoadQuad(ox0, ox1, oz0, iz0, 0.0f);     // north
    RoadQuad(ox0, ox1, iz1, oz1, 0.0f);     // south
    RoadQuad(ox0, ix0, iz0, iz1, 0.0f);     // west
    RoadQuad(ix1, ox1, iz0, iz1, 0.0f);     // east

    // Darakht, gaadiyan, firetruck. Jo file na mile wo chup chap chhor di jati hai.
    for (const Prop& p : props) {
        if (StaticModel::Draw(p.path, p.pos, p.height, p.yaw)) continue;
        if (!p.tree) continue;
        // Darakht ka model na khule to saada darakht: bhura tana + hare shanku
        float h = p.height;
        DrawCylinder({ p.pos.x, 0.0f, p.pos.z }, 0.25f, 0.3f, h * 0.35f, 8, { 110, 75, 45, 255 });
        DrawCylinder({ p.pos.x, h * 0.3f, p.pos.z }, 0.0f, h * 0.30f, h * 0.45f, 10, { 40, 120, 55, 255 });
        DrawCylinder({ p.pos.x, h * 0.55f, p.pos.z }, 0.0f, h * 0.22f, h * 0.40f, 10, { 55, 145, 65, 255 });
    }
}

void Scenery::Unload() {
    if (roadOk && IsWindowReady()) UnloadTexture(roadTex);
    roadOk = false;
    roadTried = false;
    laidOut = false;
    props.clear();
}