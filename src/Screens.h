// Screens.h
#pragma once

enum class ScreenAction { None, Play, Retry, Menu, Quit };

namespace Screens {
    ScreenAction DrawMenu();
    ScreenAction DrawWin(int score, int highScore, bool newRecord);
    ScreenAction DrawLose();
}