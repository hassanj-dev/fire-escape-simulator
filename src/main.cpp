#include "raylib.h"

int main() {
    InitWindow(1280, 720, "Fire Escape Simulator");
    SetTargetFPS(60);

    Camera3D camera = { 0 };
    camera.position = { 10.0f, 8.0f, 10.0f };
    camera.target = { 0.0f, 0.0f, 0.0f };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camera);
        DrawGrid(20, 1.0f);
        DrawCube({ 0.0f, 1.0f, 0.0f }, 2.0f, 2.0f, 2.0f, RED);
        EndMode3D();
        DrawText("Fire Escape Simulator", 20, 20, 24, DARKGRAY);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
