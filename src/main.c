#include "raylib.h"
#include "structures.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "resource_dir.h" // utility header for SearchAndSetResourceDir

Conductor InitConductor(Conductor c, int bpm);
void UpdateConductor(Conductor *c, float deltaTime, Music music);

int main() {
    // rand
    srand(time(NULL));

    // Tell the window to use vsync and work on high DPI displays
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

    // Create the window and OpenGL context
    InitWindow(800, 600, "Rythm Yeen (vs Doggies)");

    // initialize audio device
    InitAudioDevice();

    // Utility function from resource_dir.h to find the resources folder and set
    // it as the current working directory so we can load from it
    SearchAndSetResourceDir("resources");

    // Load a texture from the resources directory
    Texture Wulf = LoadTexture("WulfTemplate.png");

    // Load music from the resources directory
    Music music = LoadMusicStream("Train2.mp3");

    // set fps
    SetTargetFPS(60);

    // variables
    Vector2 mousePos = {100.0f, 100.0f};
    Color ballColor[4] = {DARKBLUE, DARKBLUE, DARKBLUE, DARKBLUE};
    float percentPlayed = 0.0f;
    float dt = GetFrameTime();
    int scene = 1;

    //variables
    int response = 0;
    float inputTimer = 0;

    PlayMusicStream(music);
    SetMusicPan(music, 0.5f);
    SetMusicVolume(music, 1.0f);
    ResumeMusicStream(music);

    Conductor cond = InitConductor(cond, 120);

    // game loop
    while (!WindowShouldClose()) {
        if (scene == 1 && UpdateMenu() == MENU_QUIT)
            break;
        // update -----------------------------------
        dt = GetFrameTime();

        UpdateMusicStream(music);
        UpdateConductor(&cond, dt, music);
        if (scene == 0)
            UpdateTest(&inputTimer, dt, &cond, &response);

        percentPlayed = GetMusicTimePlayed(music) / GetMusicTimeLength(music);
        if (percentPlayed > 1.0f)
            percentPlayed = 1.0f;

        // get mouse pos
        mousePos = GetMousePosition();

        //chage scene
        if(IsKeyDown(KEY_LEFT_CONTROL))
        {
            if(IsKeyDown(KEY_ONE)) scene = 1;
            if(IsKeyDown(KEY_ZERO)) scene = 0;
        }

        // drawing --------------------------------
        BeginDrawing();

        switch (scene) {
        case 0:
            DrawTest(cond, music, inputTimer, percentPlayed, response);
            break;
        case 1:
            DrawMenu();
            break;
        }

        // draw our texture to the screen
        DrawTextureV(Wulf, mousePos, WHITE);

        // end the frame and get ready for the next one  (display frame, poll
        // input, etc...)
        EndDrawing();
    }

    // unload music
    UnloadMusicStream(music);

    // (music streaming is automatically stopped)
    CloseAudioDevice();

    // unload our texture so it can be cleaned up
    UnloadTexture(Wulf);

    // destroy the window and cleanup the OpenGL context
    CloseWindow();
    return 0;
}

Conductor InitConductor(Conductor c, int bpm) {
    (void)c;
    Conductor p = {0};
    p.bpm = bpm;
    p.offset = 0.52f;
    p.beat = 0;
    p.lastBeat = 0;
    p.nextBeat = false;
    p.crotchet = 60 / (float)bpm;
    p.nextBeatTime = 3.0f * p.crotchet;
    return p;
}

void UpdateConductor(Conductor *c, float deltaTime, Music music) {
    (void)deltaTime;
    c->songPos = GetMusicTimePlayed(music) + c->offset;
    c->beat = (int)(c->songPos / c->crotchet);
    if (c->lastBeat != c->beat) {
        c->lastBeat = c->beat;
        c->nextBeat = true;
    } else {
        c->nextBeat = false;
    }

    float first = 3.0f * c->crotchet;
    float span = 4.0f * c->crotchet;
    if (c->songPos <= first) {
        c->nextBeatTime = first;
    } else {
        float mod = fmodf(c->songPos - first, span);
        c->nextBeatTime = (mod == 0.0f) ? c->songPos : c->songPos - mod + span;
    }
}