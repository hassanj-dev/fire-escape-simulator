// CharacterModel.h
// Phase 9: asal 3D character. Player aur NPC "has-a" CharacterModel (composition).
// Model + animation load, harkat dekh kar idle/walk chunna, chehra harkat ki taraf.
// Phase 7: GetHandPosition, haath ki duniya (world) mein jagah
#pragma once
#include "raylib.h"
#include <string>

class CharacterModel {
private:
    Model           model;
    ModelAnimation* animations;
    int             animCount;
    bool            loaded;
    bool            triedLoading;     // file na mile to har frame dobara koshish na karein

    std::string path;
    float scale;
    int   idleIndex;                  // kaun si animation idle hai (file ke andar ka number)
    int   walkIndex;                  // kaun si animation walk hai

    int   currentAnim;
    float frame;
    float facingDegrees;
    Vector3 lastPos;
    bool  hasLastPos;

    void Load();

public:
    CharacterModel(const std::string& modelPath, float modelScale, int idleAnim, int walkAnim);
    ~CharacterModel();

    // Copy mana hai: ek Model ki do copies GPU memory do baar delete karengi (crash)
    CharacterModel(const CharacterModel&) = delete;
    CharacterModel& operator=(const CharacterModel&) = delete;

    // true = model draw ho gaya. false = model nahi mila, caller purana cube draw kare.
    bool Draw(Vector3 position, Color tint);

    // Mara hua character: animation ruki hui, model zameen par leta hua. true = draw ho gaya.
    bool DrawLying(Vector3 position, Color tint);

    // Dayen haath ki duniya (world) mein jagah. Draw() ke BAAD bulayein, taake chehra update ho chuka ho.
    Vector3 GetHandPosition(Vector3 position) const;

    void Unload();    // window band hone se PEHLE bulana zaroori hai
};