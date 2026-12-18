// Scenery.h
// Tasks 31-36: building ke bahar ki duniya: zameen, road (asphalt texture), darakht, gaadiyan, firetruck.
// Sab kuch Building ki deewaron ke daayre se nikalta hai, is liye naqsha badle to ye khud adjust hota hai.
#pragma once
#include "raylib.h"

class Building;

namespace Scenery {
    void Draw(const Building& building);   // Building::Draw se PEHLE bulao (3D mode ke andar)
    void Unload();                         // CloseWindow se PEHLE bulao
}