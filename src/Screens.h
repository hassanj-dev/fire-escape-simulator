// Screens.h
// Owner: Abdullah
// Menu, Win aur Lose screens. Har screen ek ScreenAction wapas karti hai,
// Game loop usay apni state (Menu, Playing, Win, Lose) mein badalta hai.
#pragma once
#include "raylib.h"

enum class ScreenAction { None, Play, Quit, Retry, Menu };

class Screens {
private:
    // Button draw karta hai, click hone par true deta hai
    bool Button(Rectangle rect, const char* text) const;
    void DrawCenteredText(const char* text, int y, int size, Color color) const;

public:
    ScreenAction DrawMainMenu() const;
    ScreenAction DrawWinScreen(int score, int highScore) const;
    ScreenAction DrawLoseScreen() const;
};
