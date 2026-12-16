// FirstAidKit.cpp
#include "FirstAidKit.h"
#include "Player.h"      // yahan poori Player class chahiye, kyunke Heal() call hota hai

FirstAidKit::FirstAidKit(Vector3 pos, float amount)
    : healAmount(amount), used(false)
{
    position = { pos.x, 0.0f, pos.z };
}

void FirstAidKit::Use(Player& player) {
    if (used) return;

    // Poori health par kit zaya na ho, wo zameen par pari rahe
    if (player.GetHealth() >= player.GetMaxHealth()) return;

    player.Heal(healAmount);
    used = true;
}

void FirstAidKit::Draw() {
    Vector3 box = { position.x, 0.2f, position.z };
    DrawCube(box, 0.7f, 0.4f, 0.7f, WHITE);
    DrawCubeWires(box, 0.7f, 0.4f, 0.7f, DARKGRAY);

    // Laal "+" ka nishan upar
    DrawCube({ position.x, 0.42f, position.z }, 0.5f, 0.05f, 0.14f, RED);
    DrawCube({ position.x, 0.42f, position.z }, 0.14f, 0.05f, 0.5f, RED);
}

bool FirstAidKit::IsUsed() const {
    return used;
}