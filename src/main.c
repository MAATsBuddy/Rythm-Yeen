#include "raylib.h"
#include "menu.h"
#include "test.h"
#include "rhythm.h"

#include "resource_dir.h"

enum {
    SCENE_RHYTHM = 0,
    SCENE_MENU = 1,
    SCENE_COFFEE_TUTORIAL = 2
};

int main(void) {
    int scene = SCENE_MENU;
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Rythm Yeen (vs Doggies)");
    InitAudioDevice();
    SearchAndSetResourceDir("resources");

    Music music = LoadMusicStream("Train.mp3");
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
        else if (scene == SCENE_COFFEE_TUTORIAL)
            UpdateTutorial(&cond, dt);

        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ONE)) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            music = LoadMusicStream("Train.mp3");
            cond = InitConductor(150);
            PlayMusicStream(music);
            scene = SCENE_MENU;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ZERO)) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            music = LoadMusicStream("Train2.mp3");
            cond = InitConductor(120);
            PlayMusicStream(music);
            scene = SCENE_RHYTHM;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_TWO)) {
            StopMusicStream(music);
            UnloadMusicStream(music);
            music = LoadMusicStream("tutorial.mp3");
            cond = InitConductor(100);
            PlayMusicStream(music);
            scene = SCENE_COFFEE_TUTORIAL;
        }

        BeginDrawing();
        if (scene == SCENE_RHYTHM)
            DrawTest(cond, music);
        else if (scene == SCENE_COFFEE_TUTORIAL)
            DrawCoffeeTutorial(cond, music);
        else
            DrawMenu();
        EndDrawing();
    }

    UnloadMusicStream(music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
