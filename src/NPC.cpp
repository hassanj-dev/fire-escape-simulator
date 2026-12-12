// NPC.cpp
// Owner: Abdullah
#include "NPC.h"

NPC::NPC() : state(NPCState::Trapped), speed(3.0f) {}

void NPC::Update(float dt) {
    // TODO Day 2: Following state mein player ki taraf chalna
}

void NPC::Draw() {
    // TODO Day 2: cube ya capsule draw karna
}

NPCState NPC::GetState() const { return state; }

void NPC::Rescue() {
    // TODO Day 4: state = Following
}

void NPC::SetSafe() {
    // TODO Day 4: state = Safe
}