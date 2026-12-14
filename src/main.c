#include "raylib.h"
#include "menu.h"
#include "test.h"
#include "main.h"
#include "game.h"

#include "resource_dir.h"

enum
{
    SCENE_RHYTHM = 0,
    SCENE_MENU = 1,
    SCENE_COFFEE_TUTORIAL = 2,
    SCENE_COFFEE = 3,
    SCENE_WORK_TUTORIAL = 4,
    SCENE_WORK = 5,
    SCENE_SPY_TUTORIAL = 6,
    SCENE_SPY = 7,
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

void DrawDrawings(Drawing drawings[])
{
    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (drawings[i].active)
        {
            drawings[i].frameRec.x = drawings[i].currentFrame * drawings[i].frameWidth;
            Rectangle destRec = {drawings[i].position.x, drawings[i].position.y, drawings[i].frameRec.width * drawings[i].size, drawings[i].frameRec.height * drawings[i].size};
            Vector2 origin = {(float)destRec.width / 2, (float)destRec.height / 2};
            DrawTexturePro(drawings[i].texture, drawings[i].frameRec, destRec, origin, 0, WHITE);
        }
    }
}

void InitDrawings(Drawing drawings[], Vector2 position, int frames, Texture2D texture, float size)
{
    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        if (drawings[i].active)
            continue;
        drawings[i].texture = texture;
        drawings[i].position = position;
        drawings[i].size = size;
        drawings[i].frames = frames;
        drawings[i].frameWidth = (float)texture.width / frames;
        drawings[i].frameRec = (Rectangle){0, 0, drawings[i].frameWidth, (float)texture.height};
        drawings[i].currentFrame = 0;
        drawings[i].frameCounter = 0;
        drawings[i].active = true;
        break;
    }
}

void ClearDrawings(Drawing drawings[])
{
    for (int i = 0; i < MAX_DRAWINGS; i++)
    {
        drawings[i].active = false;
    }
}

void ChangeScene(Conductor *cond, int *scene, Drawing drawings[], Music music[], int *curIndex, int newIndex, int bpm, int newScene)
{
    SwitchMusic(music, curIndex, newIndex, bpm, cond);
    *scene = newScene;
    ClearDrawings(drawings);
}

static void StartCoffeeTutorial(Conductor *cond, int *scene, Drawing drawings[], Music music[], int *currentIndex, Texture2D texture[])
{
    ChangeScene(cond, scene, drawings, music, currentIndex, 2, 100, SCENE_COFFEE_TUTORIAL);
    ResetTutorial();
    InitDrawings(drawings, (Vector2){650.0f, 340.0f}, 3, texture[0], 5.0f);
    InitDrawings(drawings, (Vector2){400.0f, 550.0f}, 3, texture[1], 6.0f);
    InitDrawings(drawings, (Vector2){620.0f, 550.0f}, 3, texture[1], 6.0f);
    InitDrawings(drawings, (Vector2){180.0f, 430.0f}, 1, texture[13], 6.0f);
}

static void StartCoffee(Conductor *cond, int *scene, Drawing drawings[], Music music[], int *currentIndex, Texture2D texture[])
{
    ChangeScene(cond, scene, drawings, music, currentIndex, 3, 150, SCENE_COFFEE);
    InitDrawings(drawings, (Vector2){400.0f, 300.0f}, 1, texture[3], 4.0f);
    InitDrawings(drawings, (Vector2){650.0f, 100.0f}, 3, texture[0], 5.0f);
    InitDrawings(drawings, (Vector2){224.0f, 350.0f}, 3, texture[1], 7.0f);
    InitDrawings(drawings, (Vector2){448.0f, 350.0f}, 3, texture[1], 7.0f);
    InitDrawings(drawings, (Vector2){672.0f, 350.0f}, 3, texture[1], 7.0f);
    InitDrawings(drawings, (Vector2){480.0f, 538.0f}, 3, texture[4], 2.0f);
    for (int i = 0; i < 4; i++)
        InitDrawings(drawings, (Vector2){24.0f + i * 224.0f, 360.0f}, 2, texture[5], 1.5f);
}

static void StartWorkTutorial(Conductor *cond, int *scene, Drawing drawings[], Music music[], int *currentIndex, Texture2D texture[])
{
    ChangeScene(cond, scene, drawings, music, currentIndex, 6, 150, SCENE_WORK_TUTORIAL);
    ResetTutorial();
    InitDrawings(drawings, (Vector2){420.0f, 400.0f}, 4, texture[6], 2.0f);
    InitDrawings(drawings, (Vector2){650.0f, 380.0f}, 4, texture[14], 2.0f);
    InitDrawings(drawings, (Vector2){180.0f, 430.0f}, 1, texture[13], 6.0f);
}

static void StartWork(Conductor *cond, int *scene, Drawing drawings[], Music music[], int *currentIndex, Texture2D texture[])
{
    ChangeScene(cond, scene, drawings, music, currentIndex, 4, 150, SCENE_WORK);
    InitDrawings(drawings, (Vector2){400.0f, 300.0f}, 1, texture[8], 2.0f);
    InitDrawings(drawings, (Vector2){100.0f, 410.0f}, 4, texture[6], 2.0f);
    InitDrawings(drawings, (Vector2){350.0f, 380.0f}, 4, texture[14], 2.0f);
    InitDrawings(drawings, (Vector2){350.0f, 520.0f}, 4, texture[7], 2.0f);
    InitDrawings(drawings, (Vector2){600.0f, 380.0f}, 4, texture[7], 2.0f);
    InitDrawings(drawings, (Vector2){600.0f, 520.0f}, 4, texture[7], 2.0f);
    InitDrawings(drawings, (Vector2){820.0f, 380.0f}, 4, texture[7], 2.0f);
    InitDrawings(drawings, (Vector2){820.0f, 520.0f}, 4, texture[7], 2.0f);
    cond->offset = 0.45f;
    cond->hitWindow = 0.35f;
}

static void StartSpyTutorial(Conductor *cond, int *scene, Drawing drawings[], Music music[], int *currentIndex, Texture2D texture[])
{
    ChangeScene(cond, scene, drawings, music, currentIndex, 7, 150, SCENE_SPY_TUTORIAL);
    ResetTutorial();
    InitDrawings(drawings, (Vector2){520.0f, 420.0f}, 3, texture[9], 3.0f);
    InitDrawings(drawings, (Vector2){650.0f, 500.0f}, 2, texture[11], 2.5f);
    InitDrawings(drawings, (Vector2){180.0f, 430.0f}, 1, texture[13], 6.0f);
}

static void StartSpy(Conductor *cond, int *scene, Drawing drawings[], Music music[], int *currentIndex, Texture2D texture[])
{
    ChangeScene(cond, scene, drawings, music, currentIndex, 5, 180, SCENE_SPY);
    InitDrawings(drawings, (Vector2){400.0f, 300.0f}, 1, texture[12], 2.0f);
    InitDrawings(drawings, (Vector2){370.0f, 200.0f}, 3, texture[9], 4.0f);
    InitDrawings(drawings, (Vector2){210.0f, 420.0f}, 1, texture[10], 4.0f);
    InitDrawings(drawings, (Vector2){650.0f, 451.0f}, 2, texture[11], 3.5f);
    cond->offset = 0.36f;
    cond->hitWindow = 0.4f;
}

int main(void)
{
    Vector2 cursorPosition;
    int beatStored[50];
    int lastBeatStored = 0;

    int scene = SCENE_MENU;
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(800, 600, "Rythm Yeen (vs Doggies)");
    InitAudioDevice();
    SearchAndSetResourceDir("resources");

    Texture2D texture[20];

    texture[0] = LoadTexture("Coffeer.png");
    texture[1] = LoadTexture("conveyor.png");
    texture[2] = LoadTexture("coffee.png");
    texture[3] = LoadTexture("bg_tutorial.png");
    texture[4] = LoadTexture("yeenLever.png");
    texture[5] = LoadTexture("beat.png");
    texture[6] = LoadTexture("GeneralYeen.png");
    texture[7] = LoadTexture("WorkoutYeens.png");
    texture[8] = LoadTexture("bg_treino.png");
    texture[9] = LoadTexture("General lat.png");
    texture[10] = LoadTexture("Dogies.png");
    texture[11] = LoadTexture("yeenSpy.png");
    texture[12] = LoadTexture("bg_spy.png");
    texture[13] = LoadTexture("WulfBig.png");
    texture[14] = LoadTexture("WorkoutYeenYou.png");

    Music music[] = {LoadMusicStream("Train.mp3"),
                     LoadMusicStream("Train2.mp3"),
                     LoadMusicStream("tutorial.mp3"),
                     LoadMusicStream("CoffeMaker.mp3"),
                     LoadMusicStream("pushup.mp3"),
                     LoadMusicStream("copyeen.mp3"),
                     LoadMusicStream("Tutorial2.mp3"),
                     LoadMusicStream("Tutorial3.mp3")};

    SetMusicVolume(music[2], 1.2f);
    SetMusicVolume(music[3], 2.5f);
    SetMusicVolume(music[4], 1.2f);
    SetMusicVolume(music[6], 1.2f);

    Sound fxQuickPour = LoadSound("PourFast.mp3");
    Sound fxHip1 = LoadSound("HyenaLaugh1.wav");
    Sound fxHip2 = LoadSound("HyenaLaugh2.wav");
    Sound fxHip3 = LoadSound("HyenaLaugh3.wav");
    Sound fxBark1 = LoadSound("bark1.wav");
    Sound fxBark2 = LoadSound("bark2.wav");

    int musicCount = (int)(sizeof music / sizeof music[0]);
    int currentIndex = 0;
    Conductor cond = InitConductor(150);
    Score score = {0}
    SetTargetFPS(60);
    PlayMusicStream(music[currentIndex]);

    Drawing drawings[MAX_DRAWINGS];

    ClearDrawings(drawings);

    while (!WindowShouldClose())
    {

        float dt = GetFrameTime();

        if (scene == SCENE_MENU)
        {
            MenuAction action = UpdateMenu();
            if (action == MENU_QUIT)
                break;
            if (action == MENU_COFFEE)
                StartCoffeeTutorial(&cond, &scene, drawings, music, &currentIndex, texture);
            else if (action == MENU_WORK)
                StartWorkTutorial(&cond, &scene, drawings, music, &currentIndex, texture);
            else if (action == MENU_SPY)
                StartSpyTutorial(&cond, &scene, drawings, music, &currentIndex, texture);
        }

        UpdateMusicStream(music[currentIndex]);
        UpdateConductor(&cond, music[currentIndex]);

        if (scene == SCENE_RHYTHM)
            UpdateTest(&cond, dt);
        else if (scene == SCENE_COFFEE)
        {
            UpdateCoffee(&cond, dt, fxQuickPour);
            if (cond.beat > 120)
                ChangeScene(&cond, &scene, drawings, music, &currentIndex, 0, 150, SCENE_MENU);
        }
        else if (scene == SCENE_COFFEE_TUTORIAL)
        {
            if (UpdateTutorial(&cond, dt, TUTORIAL_COFFEE))
                StartCoffee(&cond, &scene, drawings, music, &currentIndex, texture);
        }
        else if (scene == SCENE_WORK_TUTORIAL)
        {
            if (UpdateTutorial(&cond, dt, TUTORIAL_WORK))
                StartWork(&cond, &scene, drawings, music, &currentIndex, texture);
        }
        else if (scene == SCENE_SPY_TUTORIAL)
        {
            if (UpdateTutorial(&cond, dt, TUTORIAL_SPY))
                StartSpy(&cond, &scene, drawings, music, &currentIndex, texture);
        }
        else if (scene == SCENE_WORK)
        {
            UpdateWork(&cond, dt);
            if (cond.beat > 96)
                ChangeScene(&cond, &scene, drawings, music, &currentIndex, 0, 150, SCENE_MENU);
        }
        else if (scene == SCENE_SPY)
        {
            UpdateSpy(&cond, dt, fxHip1, fxHip2, fxHip3, fxBark1, fxBark2);
            if (cond.beat > 112)
                ChangeScene(&cond, &scene, drawings, music, &currentIndex, 0, 150, SCENE_MENU);
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ONE))
        {
            ChangeScene(&cond, &scene, drawings, music, &currentIndex, 0, 150, SCENE_MENU);
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_ZERO))
        {
            ChangeScene(&cond, &scene, drawings, music, &currentIndex, 1, 120, SCENE_RHYTHM);
        }
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_TWO))
            StartCoffeeTutorial(&cond, &scene, drawings, music, &currentIndex, texture);
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_THREE))
            StartCoffee(&cond, &scene, drawings, music, &currentIndex, texture);
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_FOUR))
            StartWorkTutorial(&cond, &scene, drawings, music, &currentIndex, texture);
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_FIVE))
            StartWork(&cond, &scene, drawings, music, &currentIndex, texture);
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_SIX))
            StartSpyTutorial(&cond, &scene, drawings, music, &currentIndex, texture);
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_SEVEN))
            StartSpy(&cond, &scene, drawings, music, &currentIndex, texture);


        if(IsKeyPressed(KEY_X))
        {
            SetSoundVolume(fxHip1, 2.0f);
            PlaySound(fxHip1);
        }

        BeginDrawing();

        DrawDrawings(drawings);

        switch (scene)
        {
        case SCENE_RHYTHM:
            DrawTest(cond, music[currentIndex]);
            break;
        case SCENE_COFFEE_TUTORIAL:
            DrawCoffeeTutorial(cond, music[currentIndex], drawings, texture);
            break;
        case SCENE_COFFEE:
            DrawCoffee(cond, music[currentIndex], drawings, texture, score);
            break;
        case SCENE_WORK_TUTORIAL:
            DrawWorkTutorial(cond, music[currentIndex], drawings, texture);
            break;
        case SCENE_WORK:
            DrawWork(cond, music[currentIndex], drawings, texture);
            break;
        case SCENE_SPY_TUTORIAL:
            DrawSpyTutorial(cond, music[currentIndex], drawings, texture);
            break;
        case SCENE_SPY:
            DrawSpy(cond, music[currentIndex], drawings, texture);
            break;
        default:
            DrawMenu();
            break;
        }

        EndDrawing();
    }

    for (int i = 0; i < musicCount; i++)
        UnloadMusicStream(music[i]);
    for (int i = 0; i < musicCount; i++)
        UnloadTexture(texture[i]);
    UnloadSound(fxQuickPour);
    UnloadSound(fxHip1);
    UnloadSound(fxHip2);
    UnloadSound(fxHip3);
    UnloadSound(fxBark1);
    UnloadSound(fxBark2);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
