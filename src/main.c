#include "raylib.h"
#include "menu.h"
#include "test.h"
#include "rhythm.h"
#include "main.h"

#include "resource_dir.h"

#define MAX_DRAWINGS 15

enum
{
    SCENE_RHYTHM = 0,
    SCENE_MENU = 1,
    SCENE_COFFEE_TUTORIAL = 2,
    SCENE_COFFEE = 3
};

void SwitchMusic(Music music[], int *currentIndex, int index, int bpm, Conductor *cond)
{
    if (*currentIndex == index)
        return;
    StopMusicStream(music[*currentIndex]);
    *currentIndex = index;
    PlayMusicStream(music[*currentIndex]);
    *cond = InitConductor(bpm);
}

void ChangeFrame(Drawing *drawings, int NewFrame)
{
    drawings->currentFrame = NewFrame;
    drawings->frameCounter = 0;
}

void DrawDrawings(Drawing drawings[])
{
    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (drawings[i].active)
        {
            drawings[i].frameRec.x = drawings[i].currentFrame * drawings[i].frameWidth;
            DrawTextureRec(drawings[i].texture, drawings[i].frameRec, drawings[i].position, WHITE);
        }
    }
}

void InitDrawings(Drawing drawings[], Vector2 position, int frames, Texture2D texture)
{
    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (drawings[i].active)
            continue;
        drawings[i].texture = texture;
        drawings[i].position = position;
        drawings[i].frames = frames;
        drawings[i].frameWidth = (float)texture.width / frames;
        drawings[i].frameRec = (Rectangle){0, 0, drawings[i].frameWidth, (float)texture.height};
        drawings[i].currentFrame = 0;
        drawings[i].frameCounter = 0;
        drawings[i].active = true;
    }
}

int main(void)
{
    int scene = SCENE_MENU;
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Rythm Yeen (vs Doggies)");
    InitAudioDevice();
    SearchAndSetResourceDir("resources");

    Music music[] = {
        LoadMusicStream("Train.mp3"),
        LoadMusicStream("Train2.mp3"),
        LoadMusicStream("tutorial.mp3"),
        LoadMusicStream("CoffeMaker.mp3")};
    Sound fxCoffeeHint = LoadSound("CoffeHint.mp3");
    Sound fxQuickPour = LoadSound("PourFast.mp3");

    int musicCount = (int)(sizeof music / sizeof music[0]);
    int currentIndex = 0;
    Conductor cond = InitConductor(150);
    SetTargetFPS(60);
    PlayMusicStream(music[currentIndex]);

    Drawing drawings[MAX_DRAWINGS];
    InitDrawings(drawings, (Vector2){100.0f, 100.0f}, 3, LoadTexture("conveyor.png"));

    while (!WindowShouldClose())
    {

        float dt = GetFrameTime();

        if (scene == SCENE_MENU && UpdateMenu() == MENU_QUIT)
            break;

        UpdateMusicStream(music[currentIndex]);
        UpdateConductor(&cond, music[currentIndex]);

        if (scene == SCENE_RHYTHM)
            UpdateTest(&cond, dt);
        else if (scene == SCENE_COFFEE_TUTORIAL)
            UpdateTutorial(&cond, dt, fxCoffeeHint, fxQuickPour);

        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ONE))
        {
            SwitchMusic(music, &currentIndex, 0, 150, &cond);
            scene = SCENE_MENU;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ZERO))
        {
            SwitchMusic(music, &currentIndex, 1, 120, &cond);
            scene = SCENE_RHYTHM;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_TWO))
        {
            SwitchMusic(music, &currentIndex, 2, 100, &cond);
            scene = SCENE_COFFEE_TUTORIAL;
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_THREE))
        {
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

        DrawDrawings(drawings);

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
