// ScoreManager.h
// Phase 7: Encapsulation + File I/O
#pragma once
#include <string>

class ScoreManager {
private:
    int  score;               // is game ka score
    int  highScore;           // ab tak ka sab se bara (file se aata hai)
    bool newRecord;           // kya is game ne record toda?
    std::string filePath;     // "highscore.txt"

    void Load();              // file se high score parhta hai
    void Save() const;        // file mein high score likhta hai

public:
    // explicit + default argument: ScoreManager() likhne par "highscore.txt" istemal hoti hai
    explicit ScoreManager(const std::string& path = "highscore.txt");

    void Reset();                                   // nayi game: score 0, record flag saaf
    void RecordWin(float health, float timeLeft);   // score nikalo, record ho to file mein save

    // Sirf parhne wale functions (const): bahar se score seedha nahi badal sakta
    int  GetScore() const;
    int  GetHighScore() const;
    bool IsNewRecord() const;
};