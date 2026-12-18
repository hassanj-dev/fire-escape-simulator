// main.cpp
// Phase 3: main ab sirf Game banata hai aur chalata hai
#include "Game.h"
#include "raylib.h"

int main()
{
    // Relative paths (assets/, highscore.txt) .exe wale folder se dhoondi jayein.
    // Game banne se PEHLE, kyunke Game ka constructor files load karta hai aur window kholta hai.
    ChangeDirectory(GetApplicationDirectory());

    // MSAA (kinare smooth) aur VSync: InitWindow se pehle set karna zaroori hai
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);

    Game game;
    game.Run();
    return 0;
}