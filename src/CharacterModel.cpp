// CharacterModel.cpp
#include "CharacterModel.h"
#include "raymath.h"
#include <cmath>

// ---- Tuning ----
static const float ANIM_FPS      = 30.0f;    // animation ki raftaar
static const float FACING_OFFSET = 0.0f;     // model ka chehra ulta ho to 180.0f likhein
static const float MOVE_EPSILON  = 0.002f;   // is se kam harkat = ruka hua
static const float TELEPORT_DIST = 2.0f;     // is se zyada ek frame mein = reset/teleport, harkat nahi

// Haath ki jagah (item yahan draw hota hai)
static const float HAND_FORWARD = 0.35f;     // jism se aage
static const float HAND_SIDE    = 0.35f;     // dayen taraf
static const float HAND_HEIGHT  = 0.8f;      // zameen se unchai (character ka scale badle to isay badlein)

CharacterModel::CharacterModel(const std::string& modelPath, float modelScale, int idleAnim, int walkAnim)
    : model{}, animations(nullptr), animCount(0), loaded(false), triedLoading(false),
      path(modelPath), scale(modelScale), idleIndex(idleAnim), walkIndex(walkAnim),
      currentAnim(-1), frame(0.0f), facingDegrees(0.0f), lastPos{0.0f, 0.0f, 0.0f}, hasLastPos(false)
{
    // Yahan load nahi karte: Player Game ke window kholne se PEHLE ban jata hai (GL context nahi hota)
}

CharacterModel::~CharacterModel() {
    Unload();
}

void CharacterModel::Load() {
    triedLoading = true;

    if (!FileExists(path.c_str())) {
        TraceLog(LOG_WARNING, "Model nahi mila: %s (cube istemal hoga)", path.c_str());
        return;
    }

    model = LoadModel(path.c_str());
    if (model.meshCount == 0) {
        TraceLog(LOG_WARNING, "Model kharab ya khali: %s", path.c_str());
        UnloadModel(model);
        model = Model{};
        return;
    }

    animations = LoadModelAnimations(path.c_str(), &animCount);
    loaded = true;
    TraceLog(LOG_INFO, "Model load hua: %s (%d animation)", path.c_str(), animCount);
}

void CharacterModel::Unload() {
    if (!loaded) return;

    // Window band ho chuki ho to GPU ki cheezein delete nahi kar sakte (crash hota hai)
    if (IsWindowReady()) {
        if (animations != nullptr) UnloadModelAnimations(animations, animCount);
        UnloadModel(model);
    }
    animations = nullptr;
    animCount  = 0;
    model      = Model{};
    loaded     = false;
    triedLoading = false;
}

bool CharacterModel::Draw(Vector3 position, Color tint) {
    if (!loaded && !triedLoading) Load();    // pehli draw par load (tab window khuli hoti hai)
    if (!loaded) return false;

    // Harkat khud nikalte hain: pichli frame ki jagah se farq. Player/NPC ko kuch batana nahi parta.
    bool moving = false;
    if (hasLastPos) {
        float dx = position.x - lastPos.x;
        float dz = position.z - lastPos.z;
        float dist = std::sqrt(dx * dx + dz * dz);
        if (dist > MOVE_EPSILON && dist < TELEPORT_DIST) {
            moving = true;
            facingDegrees = std::atan2(dx, dz) * RAD2DEG + FACING_OFFSET;   // harkat ki taraf chehra
        }
    }
    lastPos    = position;
    hasLastPos = true;

    // Idle ya walk chuno. Badle to animation shuru se
    int wanted = moving ? walkIndex : idleIndex;
    if (wanted != currentAnim) {
        currentAnim = wanted;
        frame = 0.0f;
    }

    if (currentAnim >= 0 && currentAnim < animCount) {
        const ModelAnimation& anim = animations[currentAnim];
        if (anim.keyframeCount > 0) {
            frame += GetFrameTime() * ANIM_FPS;
            if (frame >= (float)anim.keyframeCount) frame = std::fmod(frame, (float)anim.keyframeCount);
            UpdateModelAnimation(model, anim, frame);
        }
    }

    // Entity ki position ka y 0.5 (cube ka center) hai, character ke paon zameen par (y = 0) hone chahiye
    DrawModelEx(model, { position.x, 0.0f, position.z }, { 0.0f, 1.0f, 0.0f },
                facingDegrees, { scale, scale, scale }, tint);
    return true;
}

bool CharacterModel::DrawLying(Vector3 position, Color tint) {
    if (!loaded && !triedLoading) Load();
    if (!loaded) return false;

    // Pehle idle ka pehla frame lagao (T-pose na dikhe), phir model ko aage ki taraf 90 degree gira do.
    if (idleIndex >= 0 && idleIndex < animCount && animations[idleIndex].keyframeCount > 0) {
        UpdateModelAnimation(model, animations[idleIndex], 0);
    }

    // Raylib mein rotation pehle axis par, phir scale. Pehle Y se chehra, phir X se leta do.
    // Is liye matrix khud banate hain: Y rotation * X rotation.
    Matrix rot = MatrixMultiply(MatrixRotateX(-90.0f * DEG2RAD), MatrixRotateY(facingDegrees * DEG2RAD));
    Matrix mat = MatrixMultiply(MatrixScale(scale, scale, scale), rot);
    mat = MatrixMultiply(mat, MatrixTranslate(position.x, 0.15f, position.z));

    Matrix saved = model.transform;
    model.transform = mat;
    DrawModel(model, { 0.0f, 0.0f, 0.0f }, 1.0f, tint);
    model.transform = saved;
    return true;
}

Vector3 CharacterModel::GetHandPosition(Vector3 position) const {
    float a = facingDegrees * DEG2RAD;
    Vector3 fwd   = { std::sin(a), 0.0f, std::cos(a) };    // chehra jis taraf hai
    Vector3 right = { -std::cos(a), 0.0f, std::sin(a) };   // uska dayan haath (north ki taraf chehra ho to +X)
    return {
        position.x + fwd.x * HAND_FORWARD + right.x * HAND_SIDE,
        HAND_HEIGHT,
        position.z + fwd.z * HAND_FORWARD + right.z * HAND_SIDE
    };
}