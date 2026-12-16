// ScoreManager.cpp
#include "ScoreManager.h"
#include <fstream>

ScoreManager::ScoreManager(const std::string& path)
    : score(0), highScore(0), newRecord(false), filePath(path)
{
    Load();      // object banate hi purana high score file se aa jata hai
}

void ScoreManager::Load() {
    std::ifstream in(filePath);        // ifstream = input file stream (file se parhna)
    if (!in) return;                   // file nahi hai (pehli baar chalaya): high score 0 hi rahe

    int value = 0;
    if (in >> value && value > 0) {    // >> se file ka number parhte hain; kharab file ho to ignore
        highScore = value;
    }
}

void ScoreManager::Save() const {
    std::ofstream out(filePath);       // ofstream = output file stream (file mein likhna)
    if (!out) return;                  // likh nahi saka (maslan folder read-only): chup chap chhor do
    out << highScore << '\n';
}

void ScoreManager::Reset() {
    score     = 0;
    newRecord = false;                 // highScore nahi chhedte, wo game ke beech bhi yaad rehta hai
}

void ScoreManager::RecordWin(float health, float timeLeft) {
    // Jitni zyada health aur jitna zyada waqt bacha, utna bara score
    score = static_cast<int>(health) * 10 + static_cast<int>(timeLeft) * 5;

    newRecord = score > highScore;
    if (newRecord) {
        highScore = score;
        Save();                        // record toot'ta hai tabhi file likhte hain
    }
}

int  ScoreManager::GetScore() const     { return score; }
int  ScoreManager::GetHighScore() const { return highScore; }
bool ScoreManager::IsNewRecord() const  { return newRecord; }