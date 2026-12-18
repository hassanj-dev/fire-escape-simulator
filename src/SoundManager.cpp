// SoundManager.cpp
#include "SoundManager.h"
#include <string>

// "assets/sounds/<naam>" ke saath .ogg, .wav, .mp3 baari baari dhoondta hai
static std::string FindSound(const char* base) {
    const char* exts[] = { ".ogg", ".wav", ".mp3" };
    for (const char* ext : exts) {
        std::string path = std::string("assets/sounds/") + base + ext;
        if (FileExists(path.c_str())) return path;
    }
    return "";
}

SoundManager::SoundManager()
    : alarm{}, crackle{}, hiss{}, step{}, hurt{},
      hasAlarm(false), hasCrackle(false), hasHiss(false), hasStep(false), hasHurt(false),
      audioReady(false), gameplayRunning(false), lastHurtTime(-10.0)
{
    // Yahan kuch load nahi hota: audio device window ke baad hi ban sakta hai
}

SoundManager::~SoundManager() {
    Unload();
}

void SoundManager::Init() {
    InitAudioDevice();
    audioReady = IsAudioDeviceReady();
    if (!audioReady) {
        TraceLog(LOG_WARNING, "Audio device nahi mila, game bina awaz ke chalega");
        return;
    }

    std::string p;

    p = FindSound("alarm");
    if (!p.empty()) {
        alarm = LoadMusicStream(p.c_str());
        alarm.looping = true;
        SetMusicVolume(alarm, 0.25f);
        hasAlarm = true;
    }

    p = FindSound("crackle");
    if (!p.empty()) {
        crackle = LoadMusicStream(p.c_str());
        crackle.looping = true;
        SetMusicVolume(crackle, 0.0f);          // faasle ke hisaab se Update mein badalta hai
        hasCrackle = true;
    }

    p = FindSound("hiss");
    if (!p.empty()) { hiss = LoadSound(p.c_str()); hasHiss = true; }

    p = FindSound("step");
    if (!p.empty()) { step = LoadSound(p.c_str()); SetSoundVolume(step, 0.6f); hasStep = true; }

    p = FindSound("hurt");
    if (!p.empty()) { hurt = LoadSound(p.c_str()); hasHurt = true; }

    TraceLog(LOG_INFO, "Awaz: alarm=%d crackle=%d hiss=%d step=%d hurt=%d",
             hasAlarm, hasCrackle, hasHiss, hasStep, hasHurt);
}

void SoundManager::Update(bool gameplay, float nearestFireDist) {
    if (!audioReady) return;
    if (hasHiss && IsSoundPlaying(hiss) && GetTime() >= hissStopTime) StopSound(hiss);

    // Khel shuru hote hi alarm aur crackle chalao, menu/win/lose par band
    if (gameplay && !gameplayRunning) {
        if (hasAlarm)   PlayMusicStream(alarm);
        if (hasCrackle) PlayMusicStream(crackle);
        gameplayRunning = true;
    } else if (!gameplay && gameplayRunning) {
        if (hasAlarm)   StopMusicStream(alarm);
        if (hasCrackle) StopMusicStream(crackle);
        gameplayRunning = false;
    }

    if (!gameplayRunning) return;

    // Crackle: aag jitni qareeb, utni tez awaz (12 unit se door = khamosh)
    if (hasCrackle) {
        float v = 1.0f - nearestFireDist / 12.0f;
        if (v < 0.0f) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        SetMusicVolume(crackle, v * 0.8f);
        UpdateMusicStream(crackle);
    }
    if (hasAlarm) UpdateMusicStream(alarm);
}

void SoundManager::PlayHiss() {
    if (!audioReady || !hasHiss) return;
    StopSound(hiss);
    PlaySound(hiss);
    hissStopTime = GetTime() + 0.8;
}

void SoundManager::PlayStep() {
    if (audioReady && hasStep) PlaySound(step);
}

void SoundManager::PlayHurt() {
    if (!audioReady || !hasHurt) return;
    double now = GetTime();
    if (now - lastHurtTime < 0.6) return;     // lagataar damage par har frame nahi bajta
    lastHurtTime = now;
    PlaySound(hurt);
}

void SoundManager::Unload() {
    if (!audioReady) return;

    if (hasAlarm)   UnloadMusicStream(alarm);
    if (hasCrackle) UnloadMusicStream(crackle);
    if (hasHiss)    UnloadSound(hiss);
    if (hasStep)    UnloadSound(step);
    if (hasHurt)    UnloadSound(hurt);
    hasAlarm = hasCrackle = hasHiss = hasStep = hasHurt = false;

    CloseAudioDevice();
    audioReady = false;
    gameplayRunning = false;
}