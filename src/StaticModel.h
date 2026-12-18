// StaticModel.h
// Task 20: hilne wali animation ke bina 3D model (extinguisher, exit sign, baad mein gaadiyan, darakht).
// Har file sirf ek dafa load hoti hai (cache), aur size khud theek hota hai: aap sirf chahi hui unchai batate hain.
#pragma once
#include "raylib.h"

namespace StaticModel {
    // path: "assets/models/extinguisher.glb". base = model ke neeche ka beech ka nuqta.
    // targetHeight = model ki unchai (unit mein). yawDegrees = Y axis par ghumao.
    // true = draw ho gaya. false = file nahi mili / kharab, caller purana draw kare.
    bool Draw(const char* path, Vector3 base, float targetHeight, float yawDegrees = 0.0f, Color tint = WHITE);

    void UnloadAll();   // CloseWindow se PEHLE bulao
}