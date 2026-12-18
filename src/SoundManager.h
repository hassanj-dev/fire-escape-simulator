// SoundManager.h
// Phase 9: awaz. Game "has-a" SoundManager (composition).
// Koi sound file na mile to wo awaz chup chap chhod di jati hai (game nahi tootta).
#pragma once
#include "raylib.h"

class SoundManager {
private:
    Music alarm;            // lagataar chalne wali awazein (Music stream)
    Music crackle;
    Sound hiss;             // chhoti ek-dafa wali awazein
    Sound step;
    Sound hurt;

    bool hasAlarm, hasCrackle, hasHiss, hasStep, hasHurt;
    bool audioReady;
    bool gameplayRunning;   // alarm/crackle abhi chal rahe hain?
    double lastHurtTime;
    double hissStopTime = 0.0;

public:
    SoundManager();
    ~SoundManager();

    // Awaz ki copy mana hai (do copies = ek hi buffer do baar delete)
    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;

    void Init();                                              // window khulne ke BAAD bulao
    void Update(bool gameplay, float nearestFireDist);        // har frame
    void PlayHiss();
    void PlayStep();
    void PlayHurt();                                          // andar cooldown hai
    void Unload();
};