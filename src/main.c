#include "raylib.h"
#include "menu.h"
#include "test.h"
#include "rhythm.h"

#include "resource_dir.h"

enum {
    SCENE_RHYTHM = 0,
    SCENE_MENU = 1
};

int main(void) {
    int scene = SCENE_MENU;
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Rythm Yeen (vs Doggies)");
    InitAudioDevice();
    SearchAndSetResourceDir("resources");

    Music music = LoadMusicStream("Train2.mp3");
    Conductor cond = InitConductor(120);

    SetTargetFPS(60);
    PlayMusicStream(music);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (scene == SCENE_MENU && UpdateMenu() == MENU_QUIT)
            break;

        UpdateMusicStream(music);
        UpdateConductor(&cond, music);
        if (scene == SCENE_RHYTHM)
            UpdateTest(&cond, dt);

        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_ONE))
            scene = SCENE_MENU;
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_ZERO))
            scene = SCENE_RHYTHM;

        BeginDrawing();
        if (scene == SCENE_RHYTHM)
            DrawTest(cond, music);
        if (scene == SCENE_COFFEE_TUTORIAL)
            DrawCoffeeTutorial();
        else
            DrawMenu();
        EndDrawing();
    }

    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
