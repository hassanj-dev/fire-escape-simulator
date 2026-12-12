// Fire.cpp
// Owner: Abdullah
#include "Fire.h"

Fire::Fire(int w, int h)
    : width(w), height(h),
      cells(h, std::vector<bool>(w, false)),
      spreadTimer(0.0f), spreadInterval(3.0f) {}

void Fire::Update(float dt) {
    // TODO Day 3: timer badhao, interval par padosi cells jalao
}

void Fire::Draw() {
    // TODO Day 3: jalti cells laal/narangi draw karo
}

void Fire::Ignite(int x, int z) {
    // TODO Day 3
}

bool Fire::IsOnFire(Vector3 pos) const {
    // TODO Day 3
    return false;
}

void Fire::Extinguish(Vector3 pos) {
    // TODO Day 4
}