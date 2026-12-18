// Fire.cpp
#include "Fire.h"
#include "Player.h"
#include "Building.h"
#include <algorithm>
#include <cmath>

static const float FADE_TIME  = 0.5f;                 // bujhne par itne seconds mein ghayab
static const float DOOR_WIDTH = 2.0f;                 // darwaza = 1 khana = 2 unit
static const float SPREAD_EVERY = 10.0f;               // poori bari aag har itne seconds mein phailti hai
static const float MAX_FIRE   = DOOR_WIDTH + 0.8f;    // bari aag: 2.8 unit (khuli jagah mein)

Fire::Fire(Vector3 pos, const Building* bld, float startSize)
    : size(startSize), maxSize(MAX_FIRE), growthPerSecond(0.25f), damagePerSecond(20.0f),
      out(false), fadeLeft(FADE_TIME), spreadTimer(0.0f), building(bld)
{
    position = { pos.x, 0.0f, pos.z };     // aag zameen par tikti hai (y = 0)
}

float Fire::Height() const {
    return size * 1.2f;                      // oonche shole
}

BoundingBox Fire::BoundsForSize(float s) const {
    float half = s / 2.0f;
    return {
        { position.x - half, 0.0f,        position.z - half },
        { position.x + half, s * 0.8f,    position.z + half }
    };
}

// Barhne se PEHLE: naye size ka dabba kisi deewar se takraye to false
bool Fire::CanGrowTo(float newSize) const {
    if (!building) return true;
    return !building->CollidesWithWall(BoundsForSize(newSize));
}

void Fire::Update(float dt) {
    // Zarre hamesha update hote hain (bujhne ke baad bhi purane zarre khatam hone chahiye)
    particles.Update(dt, size, !out);

    if (out) {
        fadeLeft -= dt;
        if (fadeLeft < 0.0f) fadeLeft = 0.0f;
        return;
    }

    // Timer ki tarah barhti hai, lekin sirf agar agla size deewar se na takraye
    // Deewar ke saath wali aag bhi poori barhti hai (deewar 2 unit moti hai, damage bahar nahi jata)
    size = std::min(size + growthPerSecond * dt, maxSize);
    spreadTimer += dt;
}

// Shole: har ek lambi "zaban" 3 parton ki: bahar laal, beech narangi, andar peela.
// Additive blend se rang jama ho kar garam (chamakdar) lagte hain, aur sin() se jhilmilate hain.
void Fire::DrawFlames(float alpha) const {
    const float t = (float)GetTime();
    const int   TONGUES = 5;

    BeginBlendMode(BLEND_ADDITIVE);
    for (int i = 0; i < TONGUES; i++) {
        // i == 0: beech ka sab se lamba shola, baqi gird (size ke andar hi rehte hain)
        float ang    = (float)i * 1.2566f + position.x * 1.7f + position.z * 0.9f;
        float spread = (i == 0) ? 0.0f : size * 0.22f;
        float cx     = position.x + cosf(ang) * spread;
        float cz     = position.z + sinf(ang) * spread;

        float flicker = 0.75f + 0.25f * sinf(t * 9.0f + (float)i * 1.9f + position.x);
        float sway    = 0.12f * size * sinf(t * 5.0f + (float)i * 2.3f + position.z);
        float h       = Height() * ((i == 0) ? 1.0f : 0.65f) * flicker;
        float br      = size * ((i == 0) ? 0.20f : 0.14f);       // neeche ka radius

        Vector3 bottom = { cx, 0.04f, cz };

        // Bahar: gehra laal
        DrawCylinderEx(bottom, { cx + sway, h, cz }, br, 0.0f, 6,
                       { 200, 30, 0, (unsigned char)(120.0f * alpha) });
        // Beech: narangi
        DrawCylinderEx(bottom, { cx + sway * 0.8f, h * 0.75f, cz }, br * 0.70f, 0.0f, 6,
                       { 255, 120, 10, (unsigned char)(140.0f * alpha) });
        // Andar: garam peela
        DrawCylinderEx(bottom, { cx + sway * 0.6f, h * 0.50f, cz }, br * 0.40f, 0.0f, 6,
                       { 255, 225, 80, (unsigned char)(170.0f * alpha) });
    }
    EndBlendMode();
}

void Fire::Draw() {
    float alpha = out ? fadeLeft / FADE_TIME : 1.0f;    // 1 = poori, 0 = ghayab
    float pulse = 0.6f + 0.4f * sinf((float)GetTime() * 7.0f + position.x * 3.0f);

    // Zameen par gol, halka jala hua nishan (do parton se kinara naram lagta hai)
    DrawCylinder({ position.x, 0.02f, position.z }, size * 0.52f, size * 0.52f, 0.01f, 32,
                 { 90, 45, 20, (unsigned char)(70.0f * alpha) });
    DrawCylinder({ position.x, 0.035f, position.z }, size * 0.38f, size * 0.38f, 0.01f, 32,
                 { 200, (unsigned char)(70.0f + 50.0f * pulse), 0, (unsigned char)(150.0f * alpha) });

    DrawFlames(alpha);

    // Shole, dhuan aur chamak (ParticleSystem)
    particles.Draw(position, size, alpha);
}

BoundingBox Fire::GetBounds() const {
    return BoundsForSize(size);
}

void Fire::InteractWith(Player& player, float dt) {
    if (out) return;
    if (CheckCollisionBoxes(GetBounds(), player.GetBounds())) {
        player.TakeDamage(damagePerSecond * dt);   // damage har second ke hisaab se
    }
}

bool Fire::Extinguish() {
    if (out) return false;           // pehle hi bujh chuki hai, kuch nahi hua

    float smaller = size - 3.0f;     // ek charge se poori aag bujh jaye (max 2.8 hai)
    if (smaller <= 0.5f) out = true; // bujh gayi: size wahi rehne do taake fade nazar aaye
    else size = smaller;
    return true;
}

bool Fire::TakeSpread() {
    if (out || size < maxSize - 0.05f || spreadTimer < SPREAD_EVERY) return false;
    spreadTimer = 0.0f;
    return true;
}

bool Fire::IsRemoved() const {
    return out && fadeLeft <= 0.0f;   // fade poora hone ke baad hi hatao
}