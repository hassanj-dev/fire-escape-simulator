// ParticleSystem.cpp
#include "ParticleSystem.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>

// ---- Tuning: yahan se aag ka andaaz badalein ----
static const size_t MAX_PARTICLES = 120;    // ek aag ke zyada se zyada zarre
static const float  FLAME_RATE    = 22.0f;  // har second, har unit size par kitne shole
static const float  SMOKE_RATE    = 5.0f;   // har second, har unit size par kitna dhuan

// ---- Sab aagon ka mushtarka (shared) saman ----
static Texture2D softTexture   = { 0 };
static bool      textureLoaded = false;
static Camera3D  sharedCamera  = { 0 };
static bool      cameraSet     = false;

static float RandomFloat(float lo, float hi) {
    return lo + (hi - lo) * ((float)GetRandomValue(0, 1000) / 1000.0f);
}

static unsigned char ToByte(float v) {
    if (v < 0.0f) v = 0.0f;
    if (v > 255.0f) v = 255.0f;
    return (unsigned char)v;
}

static float Lerp(float a, float b, float t) { return a + (b - a) * t; }

// Naram gol texture: beech mein safed, kinare par shaffaf. Pehli dafa draw par ban jata hai
// (window khulne ke baad hi texture ban sakta hai).
static void EnsureTexture() {
    if (textureLoaded) return;
    Image img = GenImageGradientRadial(64, 64, 0.2f, WHITE, { 255, 255, 255, 0 });
    softTexture = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(softTexture, TEXTURE_FILTER_BILINEAR);
    textureLoaded = true;
}

// Shole ka rang umar ke hisaab se: peela -> narangi -> laal. age: 0 (nayi) se 1 (khatam)
static Color FlameColor(float age, float alpha) {
    float r, g, b;
    if (age < 0.35f) {
        float k = age / 0.35f;
        r = Lerp(255, 255, k); g = Lerp(240, 150, k); b = Lerp(150, 40, k);
    } else {
        float k = (age - 0.35f) / 0.65f;
        r = Lerp(255, 190, k); g = Lerp(150, 30, k);  b = Lerp(40, 10, k);
    }
    return { ToByte(r), ToByte(g), ToByte(b), ToByte(alpha * 255.0f) };
}

// ---------------------------------------------------------------------
ParticleSystem::ParticleSystem()
    : flameAccumulator(0.0f), smokeAccumulator(0.0f),
      flickerOffset(RandomFloat(0.0f, 6.28f))
{
    particles.reserve(MAX_PARTICLES);
}

// x, z aur size fireSize ke hisse mein hain. Zarre ka kinara center se 0.5 se bahar nahi jata,
// yaani damage box (size x size) ke andar hi rehta hai.
void ParticleSystem::SpawnFlame(float fireSize) {
    float lift = 0.6f + 0.2f * fireSize;               // bari aag ke shole zyada oonche jayein

    Particle p;
    p.size     = 0.5f * RandomFloat(0.8f, 1.1f);
    float spread = 0.5f - p.size / 2.0f;
    p.position = { RandomFloat(-spread, spread), 0.1f, RandomFloat(-spread, spread) };
    // Upar jate hue center ki taraf, bahar kabhi nahi
    p.velocity = { -p.position.x * 0.5f, RandomFloat(1.2f, 2.2f) * lift, -p.position.z * 0.5f };
    p.maxLife  = RandomFloat(0.5f, 1.1f);
    p.life     = p.maxLife;
    p.smoke    = false;
    particles.push_back(p);
}

void ParticleSystem::SpawnSmoke(float fireSize) {
    Particle p;
    p.size     = 0.35f * RandomFloat(0.8f, 1.2f);      // phail kar zyada se zyada 2 guna
    float spread = 0.5f - p.size;
    p.position = { RandomFloat(-spread, spread),
                   0.6f + fireSize * 0.4f,             // shoalon ke upar se shuru
                   RandomFloat(-spread, spread) };
    p.velocity = { 0.0f, RandomFloat(0.8f, 1.5f), 0.0f };
    p.maxLife  = RandomFloat(1.5f, 2.6f);
    p.life     = p.maxLife;
    p.smoke    = true;
    particles.push_back(p);
}

void ParticleSystem::Update(float dt, float fireSize, bool emitting) {
    if (emitting) {
        // Kasar jama karte hain: 0.3 zarra har frame nahi ban sakta, lekin 4 frame mein ek ban jata hai
        flameAccumulator += FLAME_RATE * fireSize * dt;
        smokeAccumulator += SMOKE_RATE * fireSize * dt;

        while (flameAccumulator >= 1.0f && particles.size() < MAX_PARTICLES) {
            SpawnFlame(fireSize);
            flameAccumulator -= 1.0f;
        }
        while (smokeAccumulator >= 1.0f && particles.size() < MAX_PARTICLES) {
            SpawnSmoke(fireSize);
            smokeAccumulator -= 1.0f;
        }
        // Had (cap) par pohanch gaye to jama kasar phenk do
        if (flameAccumulator > 1.0f) flameAccumulator = 0.0f;
        if (smokeAccumulator > 1.0f) smokeAccumulator = 0.0f;
    }

    // Har zarra: umar ghatao, hilao
    for (Particle& p : particles) {
        p.life -= dt;
        p.position.x += p.velocity.x * dt;
        p.position.y += p.velocity.y * dt;
        p.position.z += p.velocity.z * dt;
    }

    // Mare hue zarre hatao (erase-remove, jaise Game::RemoveFinished mein)
    particles.erase(
        std::remove_if(particles.begin(), particles.end(),
                       [](const Particle& p) { return p.life <= 0.0f; }),
        particles.end());
}

void ParticleSystem::Draw(Vector3 origin, float fireSize, float alpha) const {
    if (!cameraSet) return;
    EnsureTexture();

    // Depth mask band: zarre ek doosre ko "kaat" nahi dete (warna kinare kale dabbe jaise dikhte hain)
    rlDisableDepthMask();

    // 1) Dhuan: normal (alpha) blending, pehle draw taake shole uske upar chamkein
    BeginBlendMode(BLEND_ALPHA);
    for (const Particle& p : particles) {
        if (!p.smoke) continue;
        float t     = p.life / p.maxLife;                       // 1 = nayi, 0 = khatam
        float scale = p.size * (1.0f + (1.0f - t));             // dhuan phailta hai
        Color c = { 90, 90, 95, ToByte(110.0f * t * alpha) };
        Vector3 at = { origin.x + p.position.x * fireSize, p.position.y, origin.z + p.position.z * fireSize };
        DrawBillboard(sharedCamera, softTexture, at, scale * fireSize, c);
    }
    EndBlendMode();

    // 2) Roshni + shole: additive blending, jahan zarre milte hain wahan roshni barhti hai
    BeginBlendMode(BLEND_ADDITIVE);

    // Zameen par narangi chamak, jhilmil karti hui (sin se)
    float flicker = 0.5f + 0.5f * std::sin((float)GetTime() * 11.0f + flickerOffset);
    float glowAlpha = 45.0f + 40.0f * flicker;
    DrawBillboard(sharedCamera, softTexture, { origin.x, 0.5f, origin.z },
                  fireSize * (0.9f + 0.1f * flicker), { 255, 110, 30, ToByte(glowAlpha * alpha) });

    for (const Particle& p : particles) {
        if (p.smoke) continue;
        float t     = p.life / p.maxLife;
        float age   = 1.0f - t;
        float scale = p.size * (0.4f + 0.6f * t);               // shole chhote hote jate hain
        Vector3 at = { origin.x + p.position.x * fireSize, p.position.y, origin.z + p.position.z * fireSize };
        DrawBillboard(sharedCamera, softTexture, at, scale * fireSize, FlameColor(age, t * 0.85f * alpha));
    }
    EndBlendMode();

    rlEnableDepthMask();
}

void ParticleSystem::SetCamera(const Camera3D& camera) {
    sharedCamera = camera;
    cameraSet    = true;
}

void ParticleSystem::UnloadShared() {
    if (textureLoaded) {
        UnloadTexture(softTexture);
        textureLoaded = false;
    }
}