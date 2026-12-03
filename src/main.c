#include "raylib.h"
#include "menu.h"
#include "test.h"
#include "rhythm.h"

#include "resource_dir.h"

enum {
    SCENE_RHYTHM = 0,
    SCENE_MENU = 1,
    SCENE_COFFEE_TUTORIAL = 2,
    SCENE_COFFEE = 3
};

void SwitchMusic(Music music[], int *currentIndex, int index, int bpm, Conductor *cond) {
    if (*currentIndex == index)
        return;
    StopMusicStream(music[*currentIndex]);
    *currentIndex = index;
    PlayMusicStream(music[*currentIndex]);
    *cond = InitConductor(bpm);
}

int main(void) {
    int scene = SCENE_MENU;
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Rythm Yeen (vs Doggies)");
    InitAudioDevice();
    SearchAndSetResourceDir("resources");

    Music music[] = {
        LoadMusicStream("Train.mp3"),
        LoadMusicStream("Train2.mp3"),
        LoadMusicStream("tutorial.mp3"),
        LoadMusicStream("CoffeMaker.mp3")
    };
    Sound fxCoffeeHint = LoadSound("CoffeHint.mp3");
    Sound fxQuickPour = LoadSound("PourFast.mp3");

    int musicCount = (int)(sizeof music / sizeof music[0]);
    int currentIndex = 0;
    Conductor cond = InitConductor(150);
    SetTargetFPS(60);
    PlayMusicStream(music[currentIndex]);

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        if (scene == SCENE_MENU && UpdateMenu() == MENU_QUIT)
            break;

        UpdateMusicStream(music[currentIndex]);
        UpdateConductor(&cond, music[currentIndex]);

        if (scene == SCENE_RHYTHM)
            UpdateTest(&cond, dt);
        else if (scene == SCENE_COFFEE_TUTORIAL)
            UpdateTutorial(&cond, dt, fxCoffeeHint, fxQuickPour);

        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ONE)) {
            SwitchMusic(music, &currentIndex, 0, 150, &cond);
            scene = SCENE_MENU;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ZERO)) {
            SwitchMusic(music, &currentIndex, 1, 120, &cond);
            scene = SCENE_RHYTHM;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_TWO)) {
            SwitchMusic(music, &currentIndex, 2, 100, &cond);
            scene = SCENE_COFFEE_TUTORIAL;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_THREE)) {
            SwitchMusic(music, &currentIndex, 3, 150, &cond);
            scene = SCENE_COFFEE;
        }

        BeginDrawing();
        if (scene == SCENE_RHYTHM)
            DrawTest(cond, music[currentIndex]);
        else if (scene == SCENE_COFFEE_TUTORIAL)
            DrawCoffeeTutorial(cond, music[currentIndex]);
        else
            DrawMenu();
        EndDrawing();
    }

    for (int i = 0; i < musicCount; i++)
        UnloadMusicStream(music[i]);
    UnloadSound(fxCoffeeHint);
    UnloadSound(fxQuickPour);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
