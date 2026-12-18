#include "Game.h"
#include "raylib.h"

int main()
{
    ChangeDirectory(GetApplicationDirectory());

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);

    Game game;                                   // window yahan khulti hai

    Image icon = LoadImage("assets/icon.png");   // naya
    SetWindowIcon(icon);                         // naya
    UnloadImage(icon);                           // naya

    game.Run();
    return 0;
}