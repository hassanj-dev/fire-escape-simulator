// Screens.h
#pragma once

enum class ScreenAction { None, Play, Retry, Resume, Menu, Quit };

// Haar ki wajah: Lose screen is ke mutabiq message dikhati hai
enum class LoseReason { Health, Time };

namespace Screens {
    ScreenAction DrawMenu();
    ScreenAction DrawWin(int score, int highScore, bool newRecord);
    ScreenAction DrawLose(LoseReason reason);
    // Pause: peechay ruki hui game dikhti hai (Game pehle usay draw karti hai), ye us par parda aur buttons lagati hai
    ScreenAction DrawPause();
}