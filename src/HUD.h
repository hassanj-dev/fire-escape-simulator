// HUD.h
// Phase 7: HUD sirf PARHTA hai (const references), badalta kuch nahi
#pragma once
#include <string>

// Forward declarations: HUD.h ko sirf in ke NAAM chahiye (reference ke liye),
// poori class HUD.cpp mein include hoti hai.
class Player;
class ScoreManager;

class HUD {
private:
    void DrawHealthBar(const Player& player) const;
    void DrawTimer(float timeLeft) const;
    void DrawInfo(const ScoreManager& scores, const std::string& holdingText) const;

public:
    // const Player&   : Player ko dekh sakta hai, badal nahi sakta (TakeDamage likhein to error)
    // const ... &     : copy nahi banti, aur kuch badalta bhi nahi
    // const (aakhir)  : HUD khud bhi is function se nahi badalta
    void Draw(const Player& player,
              const ScoreManager& scores,
              float timeLeft,
              const std::string& holdingText) const;
};